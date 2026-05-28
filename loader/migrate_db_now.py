import discord
import json
import asyncio
import sys

BOT_TOKEN = "MTUwOTIzMTEzMDc5MTEyMTEzOA.GCMdTR.ODfIy9sGl39qBIt6qapeN97hJbj3DLolxHWsjE"
LOGINS_CHANNEL_ID = 1509250505606566090

intents = discord.Intents.default()
client = discord.Client(intents=intents)

@client.event
async def on_ready():
    print(f"Logged in as {client.user}!")
    channel = client.get_channel(LOGINS_CHANNEL_ID)
    if not channel:
        try:
            channel = await client.fetch_channel(LOGINS_CHANNEL_ID)
        except Exception as e:
            print(f"Error fetching channel: {e}")
            await client.close()
            sys.exit(1)
    
    try:
        with open("database.json", "r") as f:
            db = json.load(f)
    except Exception as e:
        print(f"Error loading database.json: {e}")
        await client.close()
        sys.exit(1)
        
    users = db.get("users", {})
    if not users:
        print("No users in database.json to migrate.")
        await client.close()
        sys.exit(0)
        
    for username, udata in users.items():
        account_record = {
            "username": username,
            "password": udata["password"],
            "license": udata["license"],
            "discord_id": udata.get("discord_id", 0),
            "registered_at": udata.get("registered_at", "")
        }
        record_text = f"baby_account_data\n```json\n{json.dumps(account_record, indent=4)}\n```"
        await channel.send(record_text)
        print(f"Migrated {username} successfully!")
        await asyncio.sleep(1)
        
    print("Migration complete!")
    await client.close()

try:
    client.run(BOT_TOKEN)
except Exception as e:
    print(f"Error running client: {e}")
