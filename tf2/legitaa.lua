-- baby.tech Legit Anti-Aim LUA Script
client.log("Initializing legit AA script...")

local function get_settings()
    local enabled = menu.add_checkbox("Enable Legit AA", true)
    local flip_fake = menu.add_checkbox("Flip Fake (Right)", false)
    local show_head_esp = menu.add_checkbox("Draw Head ESP", true)
    return {
        enabled = enabled,
        flip_fake = flip_fake,
        show_head_esp = show_head_esp
    }
end

local function normalize_angle(angle)
    while angle > 180.0 do angle = angle - 360.0 end
    while angle < -180.0 do angle = angle + 360.0 end
    return angle
end

-- CreateMove callback: Runs on packet generation
local function on_create_move()
    local opt = get_settings()
    if not opt.enabled then
        return
    end

    if not engine.is_in_game() or not engine.is_connected() or not localplayer.alive() then
        return
    end

    -- Get original clean look direction (looking forward)
    local pitch, yaw, roll = cmd.get_viewangles()
    if not pitch or not yaw or not roll then
        return
    end

    -- Don't run anti-aim while attacking or shortly after attacking to prevent flicking
    local buttons = cmd.get_buttons()
    local in_attack = (buttons & 1) ~= 0 or (buttons & 2048) ~= 0

    if not _G.aa_disable_ticks then
        _G.aa_disable_ticks = 0
    end

    if in_attack then
        _G.aa_disable_ticks = 25 -- Keep anti-aim disabled for 25 ticks after shooting
    end

    if _G.aa_disable_ticks > 0 then
        _G.aa_disable_ticks = _G.aa_disable_ticks - 1
        -- Align both real and fake angles forward (0 offset) to disable fake/desync visually
        yaw = yaw + 0.001
        cmd.set_viewangles(pitch, normalize_angle(yaw), roll)
        return
    end

    -- 1. Flip sendpacket every tick when sending
    local next_sendpacket = cmd.get_sendpacket()
    if not _G.aa_choke_tick then
        _G.aa_choke_tick = 0
    end

    if next_sendpacket then
        _G.aa_choke_tick = _G.aa_choke_tick + 1
        if _G.aa_choke_tick % 2 == 0 then
            next_sendpacket = false
        else
            next_sendpacket = true
        end
        cmd.set_sendpacket(next_sendpacket)
    end

    -- Apply swapped angles
    -- We add a tiny epsilon (0.001) to force the C++ hook's modification check to succeed,
    -- ensuring G::vFakeAngles and G::vRealAngles update correctly on every single tick.
    if next_sendpacket then
        -- Real angle (serverside): forward (0 offset, follows camera)
        yaw = yaw + 0.001
    else
        -- Fake angle (clientside): 90 degrees offset (locked relative to camera)
        if opt.flip_fake then
            yaw = yaw - 90.001 -- Right
        else
            yaw = yaw + 90.001 -- Left
        end
    end

    cmd.set_viewangles(pitch, normalize_angle(yaw), roll)
end

-- Paint callback: Drawing 3D head ESP
local function on_paint()
    local opt = get_settings()
    if not opt.enabled then
        return
    end

    if not engine.is_in_game() or not engine.is_connected() or not localplayer.alive() then
        return
    end

    -- Draw Head Box ESP
    if opt.show_head_esp then
        draw.head_box(true, 0, 255, 0, 255)
        draw.head_box(false, 255, 0, 0, 255)
    end
end

client.register_callback("create_move", on_create_move)
client.register_callback("paint", on_paint)
