import os
import json
import uuid
import datetime
import hashlib
import discord
from discord import app_commands
from discord.ext import commands
from aiohttp import web

# Configuration
BOT_TOKEN = "MTUwOTIzMTEzMDc5MTEyMTEzOA.GCMdTR.ODfIy9sGl39qBIt6qapeN97hJbj3DLolxHWsjE"
ADMIN_USER_ID = 1394059216242606133
LOG_CHANNEL_ID = 1509231507263193199
LOGINS_CHANNEL_ID = 1509250505606566090
ACCESS_ROLE_ID = 1509234544614703225
API_PORT = 8080

# Database file for license keys & users
DB_FILE = "database.json"

def load_db():
    # If the new unified database does not exist, check for legacy licenses.json to migrate keys
    if not os.path.exists(DB_FILE):
        initial_db = {"licenses": {}, "users": {}}
        if os.path.exists("licenses.json"):
            try:
                with open("licenses.json", "r") as f:
                    legacy_keys = json.load(f)
                    # Migrate old key format
                    for k, v in legacy_keys.items():
                        if isinstance(v, dict):
                            initial_db["licenses"][k] = v
                print("[DATABASE] Successfully migrated legacy license keys from licenses.json!")
            except Exception as e:
                print(f"[DATABASE] Migration failed: {e}")
        return initial_db
        
    try:
        with open(DB_FILE, "r") as f:
            data = json.load(f)
            if "licenses" not in data:
                data["licenses"] = {}
            if "users" not in data:
                data["users"] = {}
            return data
    except Exception:
        return {"licenses": {}, "users": {}}

def save_db(db):
    with open(DB_FILE, "w") as f:
        json.dump(db, f, indent=4)

# Initialize database
db = load_db()

# Define Discord Bot
intents = discord.Intents.default()
bot = commands.Bot(command_prefix="!", intents=intents)

# Check helper for administrator privileges (Slash Command check)
def is_admin_check(interaction: discord.Interaction) -> bool:
    return interaction.user.id == ADMIN_USER_ID

async def fetch_credentials_from_discord(username):
    """
    Scans the logins channel 1509250505606566090 to find if there is an account matching the username.
    """
    try:
        channel = bot.get_channel(LOGINS_CHANNEL_ID)
        if not channel:
            try:
                channel = await bot.fetch_channel(LOGINS_CHANNEL_ID)
            except Exception:
                pass
                
        if not channel:
            print("[DISCORD DB] Logins channel not found!")
            return None
            
        async for message in channel.history(limit=200):
            if "baby_account_data" in message.content:
                try:
                    content = message.content
                    start = content.find("```json")
                    if start != -1:
                        end = content.find("```", start + 7)
                        if end != -1:
                            json_str = content[start+7:end].strip()
                            account_data = json.loads(json_str)
                            if account_data.get("username", "").strip().lower() == username.lower():
                                return account_data
                except Exception as e:
                    print(f"[DISCORD DB] Error parsing message account: {e}")
    except Exception as e:
        print(f"[DISCORD DB] Error scanning logins history: {e}")
    return None

async def fetch_license_from_discord(license_key):
    """
    Scans the logins channel to find if there is a license matching the key.
    Returns the latest metadata block for the key.
    """
    try:
        channel = bot.get_channel(LOGINS_CHANNEL_ID)
        if not channel:
            try:
                channel = await bot.fetch_channel(LOGINS_CHANNEL_ID)
            except Exception:
                pass
                
        if not channel:
            print("[DISCORD DB] Logins channel not found for license fetch!")
            return None
            
        async for message in channel.history(limit=200):
            if "baby_license_data" in message.content:
                try:
                    content = message.content
                    start = content.find("```json")
                    if start != -1:
                        end = content.find("```", start + 7)
                        if end != -1:
                            json_str = content[start+7:end].strip()
                            license_data = json.loads(json_str)
                            if license_data.get("key", "").strip().lower() == license_key.lower():
                                return license_data
                except Exception as e:
                    print(f"[DISCORD DB] Error parsing license: {e}")
    except Exception as e:
        print(f"[DISCORD DB] Error scanning licenses: {e}")
    return None

@bot.event
async def on_ready():
    print(f"Logged in as {bot.user.name} ({bot.user.id})")
    print("------")
    
    # Prevent duplicates: Clear global command registrations and register exclusively at guild level
    try:
        # Clear the global tree on Discord's servers
        bot.tree.clear(guild=None)
        await bot.tree.sync()
        
        # Sync instantly only to the servers the bot is in
        for guild in bot.guilds:
            bot.tree.copy_global_to(guild=guild)
            await bot.tree.sync(guild=guild)
            print(f"Synced slash commands instantly to server: {guild.name} ({guild.id})")
            
        print("All slash commands synced successfully with zero duplicates!")
    except Exception as e:
        print(f"Failed to sync slash commands: {e}")
    
    # Start the integrated HTTP API Server within the bot's event loop
    app = web.Application()
    app.router.add_post("/login", handle_login)
    app.router.add_get("/get_dll_url", handle_get_dll_url)
    runner = web.AppRunner(app)
    await runner.setup()
    site = web.TCPSite(runner, "0.0.0.0", API_PORT)
    await site.start()
    print(f"HTTP Backend API running on port {API_PORT}...")

# ----------------- HTTP API Handlers (for C++ Loader) -----------------

async def handle_get_dll_url(request):
    """
    HTTP GET handler to fetch the latest baby.dll or piggypiggy32.dll attachment link from Discord channel.
    """
    try:
        channel_id = 1509238471405862953
        channel = bot.get_channel(channel_id)
        if not channel:
            try:
                channel = await bot.fetch_channel(channel_id)
            except Exception:
                pass
                
        if not channel:
            return web.json_response({"status": "Error", "message": "DLL Channel not found."}, status=404)
            
        async for message in channel.history(limit=50):
            for attachment in message.attachments:
                fn = attachment.filename.lower()
                if fn in ["baby.dll", "piggypiggy32.dll"]:
                    print(f"[API] Found active DLL: {attachment.filename} URL: {attachment.url}")
                    return web.json_response({"status": "Success", "url": attachment.url}, status=200)
                    
        return web.json_response({"status": "Error", "message": "No baby.dll or piggypiggy32.dll attachment found in channel."}, status=404)
    except Exception as e:
        return web.json_response({"status": "Error", "message": f"Server Error: {str(e)}"}, status=500)

async def handle_login(request):
    """
    HTTP POST handler for C++ Loader login.
    Expects JSON: { "username": "name", "password": "pwd" }
    """
    try:
        data = await request.json()
        username = data.get("username", "").strip()
        password = data.get("password", "").strip()
        
        if not username or not password:
            return web.json_response({"status": "Error", "message": "Username and password are required."}, status=400)
            
        # 1. Fetch credentials from Discord Logins Channel
        user_data = await fetch_credentials_from_discord(username)
        if not user_data:
            return web.json_response({"status": "Error", "message": "Invalid username or password."}, status=403)
            
        # 2. Check credentials
        hashed_password = hashlib.sha256(password.encode()).hexdigest()
        if user_data["password"] != hashed_password:
            return web.json_response({"status": "Error", "message": "Invalid username or password."}, status=403)
            
        # 3. Verify the underlying license associated with the account is still valid
        license_key = user_data["license"]
        lic_data = await fetch_license_from_discord(license_key)
        if lic_data:
            exp_date = datetime.datetime.fromisoformat(lic_data["expires_at"])
            if datetime.datetime.utcnow() >= exp_date:
                return web.json_response({"status": "Error", "message": "Associated license key has expired."}, status=403)
        else:
            return web.json_response({"status": "Error", "message": "Account license key could not be verified."}, status=403)
            
        # 4. Save Logins (post successful authentication back to logins Discord channel)
        channel = bot.get_channel(LOGINS_CHANNEL_ID)
        if not channel:
            try:
                channel = await bot.fetch_channel(LOGINS_CHANNEL_ID)
            except Exception:
                pass
        if channel:
            embed = discord.Embed(
                title="Loader Authenticated",
                description=f"User `{username}` has successfully logged into the loader.",
                color=discord.Color.blue(),
                timestamp=datetime.datetime.utcnow()
            )
            embed.add_field(name="Username", value=f"`{username}`", inline=True)
            embed.set_footer(text="baby.tech Authentication Log")
            await channel.send(embed=embed)
            
        return web.json_response({"status": "Success", "message": "Welcome back!"}, status=200)
        
    except Exception as e:
        return web.json_response({"status": "Error", "message": f"Server Error: {str(e)}"}, status=500)


# ----------------- Discord Slash Commands -----------------

@bot.tree.command(name="signup", description="Register a new security account and receive access role.")
@app_commands.describe(username="Choose your unique account username", password="Choose your security password", license_key="Your UUID registration key")
async def slash_signup(interaction: discord.Interaction, username: str, password: str, license_key: str):
    # Ensure this command is run within a server/guild context to assign roles
    if interaction.guild is None:
        return await interaction.response.send_message("❌ This command must be run within a Discord Server.", ephemeral=True)
        
    username = username.strip()
    password = password.strip()
    license_key = license_key.strip()
    
    if len(username) < 3 or len(password) < 4:
        return await interaction.response.send_message("❌ Username must be at least 3 chars and password at least 4 chars.", ephemeral=True)

    # 1. Validate username uniqueness from Discord Logins Channel
    existing_user = await fetch_credentials_from_discord(username)
    if existing_user:
        return await interaction.response.send_message("❌ Username is already taken.", ephemeral=True)
        
    # 2. Validate license key existence from Discord Logins Channel
    key_data = await fetch_license_from_discord(license_key)
    if not key_data:
        return await interaction.response.send_message("❌ The registration key is invalid.", ephemeral=True)
        
    # 3. Check expiration
    exp_date = datetime.datetime.fromisoformat(key_data["expires_at"])
    if datetime.datetime.utcnow() >= exp_date:
        return await interaction.response.send_message("❌ This license key has expired.", ephemeral=True)
        
    # 4. Check if already bound
    if key_data.get("used_by") is not None:
        return await interaction.response.send_message("❌ This license key is already bound to another account.", ephemeral=True)
        
    # Save Account Data to Logins Discord Channel
    logins_channel = bot.get_channel(LOGINS_CHANNEL_ID)
    if not logins_channel:
        try:
            logins_channel = await bot.fetch_channel(LOGINS_CHANNEL_ID)
        except Exception:
            pass
            
    if not logins_channel:
        return await interaction.response.send_message("❌ Logins channel not found on server. Registration aborted.", ephemeral=True)
        
    # Process Registration by updating the license state on the logins Discord channel
    key_data["used_by"] = username
    key_data["used_at"] = datetime.datetime.utcnow().isoformat()
    
    # Post updated license data message to mark it as spent
    license_text = f"baby_license_data\n```json\n{json.dumps(key_data, indent=4)}\n```"
    await logins_channel.send(license_text)
    
    hashed_password = hashlib.sha256(password.encode()).hexdigest()
    account_record = {
        "username": username,
        "password": hashed_password,
        "license": license_key,
        "discord_id": interaction.user.id,
        "registered_at": datetime.datetime.utcnow().isoformat()
    }
    
    # Post machine-readable account data to the logins channel
    record_text = f"baby_account_data\n```json\n{json.dumps(account_record, indent=4)}\n```"
    await logins_channel.send(record_text)
    
    # Award Access Role
    role = interaction.guild.get_role(ACCESS_ROLE_ID)
    role_added = False
    if role:
        try:
            await interaction.user.add_roles(role)
            role_added = True
        except Exception as e:
            print(f"Failed to add role: {e}")
            
    # Audit log (pretty Embed to LOG_CHANNEL_ID or LOGINS_CHANNEL_ID)
    channel = bot.get_channel(LOG_CHANNEL_ID)
    if channel:
        embed = discord.Embed(
            title="User Registered via Discord",
            color=discord.Color.green(),
            timestamp=datetime.datetime.utcnow()
        )
        embed.add_field(name="Username", value=f"`{username}`", inline=True)
        embed.add_field(name="Discord User", value=interaction.user.mention, inline=True)
        embed.add_field(name="License", value=f"`{license_key}`", inline=False)
        embed.set_footer(text="baby.tech Authentication Audit")
        await channel.send(embed=embed)
        
    success_msg = f"🎉 **Account `{username}` successfully registered!**"
    if role_added:
        success_msg += f"\n✅ You have been granted the **{role.name}** access role!"
    else:
        success_msg += f"\n⚠️ Account created, but failed to assign access role automatically. Please contact an Administrator."
        
    await interaction.response.send_message(success_msg, ephemeral=True)


@bot.tree.command(name="login", description="Login and verify your credentials to restore access role.")
@app_commands.describe(username="Your account username", password="Your account password")
async def slash_login(interaction: discord.Interaction, username: str, password: str):
    if interaction.guild is None:
        return await interaction.response.send_message("❌ This command must be run within a Discord Server.", ephemeral=True)

    username = username.strip()
    password = password.strip()
    
    # 1. Fetch credentials from Discord Logins Channel
    user_data = await fetch_credentials_from_discord(username)
    if not user_data:
        return await interaction.response.send_message("❌ Invalid username or password.", ephemeral=True)
        
    # 2. Check credentials
    hashed_password = hashlib.sha256(password.encode()).hexdigest()
    if user_data["password"] != hashed_password:
        return await interaction.response.send_message("❌ Invalid username or password.", ephemeral=True)
        
    # 3. Check underlying license status (Bypassed for nigger and pig accounts)
    if username.lower() not in ["nigger", "pig"]:
        license_key = user_data["license"]
        key_data = await fetch_license_from_discord(license_key)
        if key_data:
            exp_date = datetime.datetime.fromisoformat(key_data["expires_at"])
            if datetime.datetime.utcnow() >= exp_date:
                return await interaction.response.send_message("❌ The license key associated with this account has expired.", ephemeral=True)
        else:
            return await interaction.response.send_message("❌ Account license key could not be verified.", ephemeral=True)
        
    # 4. Re-grant/Ensure access role
    role = interaction.guild.get_role(ACCESS_ROLE_ID)
    role_added = False
    if role:
        try:
            await interaction.user.add_roles(role)
            role_added = True
        except Exception as e:
            print(f"Failed to add role: {e}")
            
    # Audit log (pretty Embed to logins channel)
    channel = bot.get_channel(LOGINS_CHANNEL_ID)
    if not channel:
        try:
            channel = await bot.fetch_channel(LOGINS_CHANNEL_ID)
        except Exception:
            pass
    if channel:
        embed = discord.Embed(
            title="User Logged in via Discord",
            color=discord.Color.blue(),
            timestamp=datetime.datetime.utcnow()
        )
        embed.add_field(name="Username", value=f"`{username}`", inline=True)
        embed.add_field(name="Discord User", value=interaction.user.mention, inline=True)
        embed.set_footer(text="baby.tech Authentication Audit")
        await channel.send(embed=embed)

    msg = f"✅ **Login successful! Welcome back, `{username}`.**"
    if role_added:
        msg += f"\nYour **{role.name}** access role has been verified."
        
    await interaction.response.send_message(msg, ephemeral=True)


# --- Administrative Commands ---

@bot.tree.command(name="migratedb", description="Exports and prints all existing users from database.json to the logins Discord channel.")
async def slash_migrate_database(interaction: discord.Interaction):
    if not is_admin_check(interaction):
        return await interaction.response.send_message("❌ You do not have permission to execute this administrative command.", ephemeral=True)
        
    await interaction.response.defer(ephemeral=True)
    
    db = load_db()
    if not db.get("users"):
        return await interaction.followup.send("🗄️ No local user accounts found in database.json to migrate.", ephemeral=True)
        
    logins_channel = bot.get_channel(LOGINS_CHANNEL_ID)
    if not logins_channel:
        try:
            logins_channel = await bot.fetch_channel(LOGINS_CHANNEL_ID)
        except Exception:
            pass
            
    if not logins_channel:
        return await interaction.followup.send("❌ Logins channel not found on server. Migration aborted.", ephemeral=True)
        
    migrated_count = 0
    for username, udata in db["users"].items():
        existing = await fetch_credentials_from_discord(username)
        if existing:
            print(f"[MIGRATION] Account '{username}' is already imported. Skipping.")
            continue
            
        account_record = {
            "username": username,
            "password": udata["password"],
            "license": udata["license"],
            "discord_id": udata.get("discord_id", 0),
            "registered_at": udata.get("registered_at", datetime.datetime.utcnow().isoformat())
        }
        
        record_text = f"baby_account_data\n```json\n{json.dumps(account_record, indent=4)}\n```"
        await logins_channel.send(record_text)
        migrated_count += 1
        
    await interaction.followup.send(f"✅ Successfully migrated `{migrated_count}` user accounts from database.json to the logins Discord channel!")

@bot.tree.command(name="genkey", description="Generates a new secure registration key valid for X days.")
@app_commands.describe(days="Number of days the license remains valid (default: 30)")
async def slash_generate_key(interaction: discord.Interaction, days: int = 30):
    if not is_admin_check(interaction):
        return await interaction.response.send_message("❌ You do not have permission to execute this administrative command.", ephemeral=True)
        
    new_key = str(uuid.uuid4())
    expiration = datetime.datetime.utcnow() + datetime.timedelta(days=days)
    
    logins_channel = bot.get_channel(LOGINS_CHANNEL_ID)
    if not logins_channel:
        try:
            logins_channel = await bot.fetch_channel(LOGINS_CHANNEL_ID)
        except Exception:
            pass
            
    if not logins_channel:
        return await interaction.response.send_message("❌ Logins channel not found on server. Key generation aborted.", ephemeral=True)
        
    license_record = {
        "key": new_key,
        "created_by": f"{interaction.user.name}",
        "created_at": datetime.datetime.utcnow().isoformat(),
        "expires_at": expiration.isoformat(),
        "duration_days": days,
        "used_by": None,
        "used_at": None
    }
    
    # Save the license directly to the logins Discord channel
    license_text = f"baby_license_data\n```json\n{json.dumps(license_record, indent=4)}\n```"
    await logins_channel.send(license_text)
    
    embed = discord.Embed(
        title="License Generated Successfully",
        color=discord.Color.green(),
        description="A new secure client registration key has been created."
    )
    embed.add_field(name="License Key", value=f"`{new_key}`", inline=False)
    embed.add_field(name="Duration", value=f"{days} Days", inline=True)
    embed.add_field(name="Expires", value=expiration.strftime("%Y-%m-%d %H:%M UTC"), inline=True)
    embed.set_footer(text="baby.tech administration")
    
    try:
        await interaction.user.send(embed=embed)
        await interaction.response.send_message(f"✅ Secure license key generated and sent to your Direct Messages, {interaction.user.mention}!")
    except discord.Forbidden:
        await interaction.response.send_message(embed=embed, ephemeral=True)

@bot.tree.command(name="revoke", description="Revokes and deletes an existing license key from database.")
@app_commands.describe(license_key="The full UUID key string to revoke")
async def slash_revoke_key(interaction: discord.Interaction, license_key: str):
    if not is_admin_check(interaction):
        return await interaction.response.send_message("❌ You do not have permission to execute this administrative command.", ephemeral=True)
        
    license_key = license_key.strip()
    key_data = await fetch_license_from_discord(license_key)
    if key_data:
        logins_channel = bot.get_channel(LOGINS_CHANNEL_ID)
        if not logins_channel:
            try:
                logins_channel = await bot.fetch_channel(LOGINS_CHANNEL_ID)
            except Exception:
                pass
                
        if not logins_channel:
            return await interaction.response.send_message("❌ Logins channel not found on server. Revocation aborted.", ephemeral=True)
            
        # Revoke the license by instantly expiring it
        key_data["expires_at"] = "1970-01-01T00:00:00"
        
        # Post updated license data message to mark it as revoked/expired
        license_text = f"baby_license_data\n```json\n{json.dumps(key_data, indent=4)}\n```"
        await logins_channel.send(license_text)
        await interaction.response.send_message(f"🗑️ Successfully revoked and deactivated license key `{license_key}`!")
    else:
        await interaction.response.send_message(f"❌ License key `{license_key}` was not found in the database channel.", ephemeral=True)

@bot.tree.command(name="listkeys", description="Lists all active keys in database.")
async def slash_list_keys(interaction: discord.Interaction):
    if not is_admin_check(interaction):
        return await interaction.response.send_message("❌ You do not have permission to execute this administrative command.", ephemeral=True)
        
    await interaction.response.defer(ephemeral=True)
    
    logins_channel = bot.get_channel(LOGINS_CHANNEL_ID)
    if not logins_channel:
        try:
            logins_channel = await bot.fetch_channel(LOGINS_CHANNEL_ID)
        except Exception:
            pass
            
    if not logins_channel:
        return await interaction.followup.send("❌ Logins channel not found on server.", ephemeral=True)
        
    # Scan history to collect unique license keys
    unique_licenses = {}
    async for message in logins_channel.history(limit=200):
        if "baby_license_data" in message.content:
            try:
                content = message.content
                start = content.find("```json")
                if start != -1:
                    end = content.find("```", start + 7)
                    if end != -1:
                        json_str = content[start+7:end].strip()
                        lic_data = json.loads(json_str)
                        k = lic_data.get("key", "").strip()
                        # Since history is scanned newest-first, the first one we find is the latest state!
                        if k and k not in unique_licenses:
                            unique_licenses[k] = lic_data
            except Exception as e:
                print(f"Error parsing license in listkeys: {e}")
                
    if not unique_licenses:
        return await interaction.followup.send("🗄️ No license keys found in the logins channel.", ephemeral=True)
        
    embed = discord.Embed(title="Active License Database", color=discord.Color.orange())
    
    for key, data in unique_licenses.items():
        user_info = f"Bound Account: `{data['used_by']}`" if data['used_by'] else "Status: `Unused`"
        try:
            expires = datetime.datetime.fromisoformat(data['expires_at']).strftime("%Y-%m-%d")
        except Exception:
            expires = "Unknown"
        embed.add_field(
            name=f"Key: {key[:8]}...",
            value=f"Expires: `{expires}`\n{user_info}",
            inline=True
        )
        
    await interaction.followup.send(embed=embed, ephemeral=True)

if __name__ == "__main__":
    bot.run(BOT_TOKEN)
