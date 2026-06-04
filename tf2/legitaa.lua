-- baby.tech Legit Anti-Aim LUA Script
client.log("Initializing legit AA script...")

local function get_settings()
    local enabled = menu.add_checkbox("Enable Legit AA", true)
    local flip_fake = menu.add_checkbox("Flip Fake Angle (180)", false)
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

    -- Don't run anti-aim while attacking
    local buttons = cmd.get_buttons()
    local in_attack = (buttons & 1) ~= 0
    local in_attack2 = (buttons & 2048) ~= 0
    if in_attack or in_attack2 then
        return
    end

    -- Get original clean look direction (looking forward)
    local pitch, yaw, roll = localplayer.angles()
    if not pitch or not yaw or not roll then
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

    -- Apply angles
    -- We add a tiny epsilon (0.001) to force the C++ hook's modification check to succeed,
    -- ensuring G::vFakeAngles and G::vRealAngles update correctly on every single tick.
    if next_sendpacket then
        yaw = yaw + 90.001 -- Real angle
    else
        if opt.flip_fake then
            yaw = yaw + 180.001 -- Flipped Fake angle
        else
            yaw = yaw + 0.001 -- Forward Fake angle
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

    -- Draw Head Box ESP (Green = Fake desync, Red = Real head)
    if opt.show_head_esp then
        draw.head_box(true, 0, 255, 0, 255)
        draw.head_box(false, 255, 0, 0, 255)
    end
end

client.register_callback("create_move", on_create_move)
client.register_callback("paint", on_paint)
