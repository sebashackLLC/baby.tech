-- baby.tech Premium Binds LUA Script
client.log("Initializing baby.tech premium binds script...")

-- Coordinates and dimensions for the Binds panel
local binds_x = 100
local binds_y = 400

-- Drag state tracking
local dragged_id = -1
local drag_offset_x = 0
local drag_offset_y = 0

-- Bind List Configuration (matching baby.tech features)
local binds = {
    { type = "Hold",   name = "aimbot",           key = 0,   key_name = "none",     active = false },
    { type = "Hold",   name = "doubletap",        key = 0,   key_name = "none",     active = false },
    { type = "Hold",   name = "warp",             key = 0,   key_name = "none",     active = false },
    { type = "Hold",   name = "crit force",       key = 0,   key_name = "none",     active = false },
    { type = "Toggle", name = "antiaim",          key = 0,   key_name = "none",     active = false },
    { type = "Toggle", name = "thirdperson",      key = 0,   key_name = "none",     active = false },
    { type = "Hold",   name = "autopeak",         key = 0,   key_name = "none",     active = false },
    { type = "Hold",   name = "fakeduck",         key = 0,   key_name = "none",     active = false },
    { type = "Hold",   name = "triggerbot",       key = 0,   key_name = "none",     active = false },
}

-- Update binds dynamically from C++ cheat configuration
local function update_binds()
    for _, bind in ipairs(binds) do
        local info = client.get_bind_info(bind.name)
        if info then
            bind.active = info.active
            bind.key_name = info.key_name
            bind.type = info.mode
            bind.key = info.key
        else
            bind.active = false
            bind.key_name = "none"
            bind.type = "Hold"
            bind.key = 0
        end
    end
end

-- Settings menu for toggles/visibility
local function get_settings()
    local show_panel = menu.add_checkbox("Enable Binds List", true)
    local scale = menu.add_slider_float("Binds Scale", 0.5, 2.0, 1.0)
    local opacity = menu.add_slider_int("Binds Opacity", 0, 255, 160)
    local show_head_esp = menu.add_checkbox("Draw Head ESP", true)
    return {
        show = show_panel,
        scale = scale,
        opacity = opacity,
        show_head_esp = show_head_esp
    }
end

-- Handle dragging panel
local function handle_dragging(x, y, w, h)
    local mouse_x, mouse_y = client.mouse_pos()
    local menu_open = client.is_menu_open()

    if not menu_open then
        if dragged_id == 1 then
            dragged_id = -1
        end
        return x, y
    end

    local is_hovered = (mouse_x >= x and mouse_x <= x + w and mouse_y >= y and mouse_y <= y + h)
    local lbutton_down = client.key_down(1)

    if lbutton_down then
        if dragged_id == -1 and is_hovered then
            dragged_id = 1
            drag_offset_x = mouse_x - x
            drag_offset_y = mouse_y - y
        end
    else
        if dragged_id == 1 then
            dragged_id = -1
        end
    end

    if dragged_id == 1 then
        x = mouse_x - drag_offset_x
        y = mouse_y - drag_offset_y
    end

    return x, y
end

-- Paint callback: Drawing custom UI
local function on_paint()
    if not engine.is_in_game() or not engine.is_connected() or not localplayer.alive() then
        return
    end

    -- Update active binds state dynamically from cheat engine config
    update_binds()

    local opt = get_settings()

    -- Draw Head Box ESP (Green = Fake desync, Red = Real head)
    if opt.show_head_esp then
        draw.head_box(true, 0, 255, 0, 255)
        draw.head_box(false, 255, 0, 0, 255)
    end

    if not opt.show then
        return
    end

    local ar, ag, ab = client.menu_accent()
    local scale = opt.scale or 1.0
    local alpha = opt.opacity or 160

    -- Dynamic layout sizes based on Binds Scale
    local binds_w = math.floor(200 * scale)
    local row_h = math.floor(13 * scale)
    local header_h = math.floor(20 * scale)
    local bottom_padding = math.floor(2 * scale)
    local binds_h = header_h + (#binds * row_h) + bottom_padding
    
    -- Corner radius for rounded corners (subtle)
    local r = math.floor(3 * scale)
    if r < 1 then r = 1 end

    -- Handle Dragging
    binds_x, binds_y = handle_dragging(binds_x, binds_y, binds_w, binds_h)

    -- Draw low opacity rounded background and border using native C++ Engine API functions
    draw.filled_rounded_rect(binds_x, binds_y, binds_w, binds_h, r, 0, 0, 0, alpha)
    draw.outlined_rounded_rect(binds_x, binds_y, binds_w, binds_h, r, 40, 40, 40, alpha)

    -- Header Title
    draw.text("Binds", binds_x + math.floor(6 * scale), binds_y + math.floor(2 * scale), 255, 255, 255, 255, "esp")

    -- Horizontal Line Under Header (drawn inside border bounds)
    draw.line(binds_x + r, binds_y + math.floor(17 * scale), binds_x + binds_w - r, binds_y + math.floor(17 * scale), ar, ag, ab, alpha)

    -- Draw Binds Grid Snugly
    local start_y = binds_y + header_h
    for i, bind in ipairs(binds) do
        local cur_y = start_y + (i - 1) * row_h

        -- Column 1: Bind Mode (Hold/Toggle)
        draw.text(bind.type, binds_x + math.floor(6 * scale), cur_y, 140, 140, 140, alpha, "esp_small")

        -- Column 2: Description
        draw.text(bind.name, binds_x + math.floor(42 * scale), cur_y, 220, 220, 220, alpha, "esp_small")

        -- Column 3: Key bound
        draw.text(bind.key_name, binds_x + math.floor(136 * scale), cur_y, 140, 140, 140, alpha, "esp_small")

        -- Column 4: Status (On/Off)
        if bind.active then
            local text_on = "On"
            local sw, sh = draw.text_size(text_on, "esp_small")
            draw.text(text_on, binds_x + binds_w - math.floor(6 * scale) - sw, cur_y, ar, ag, ab, alpha, "esp_small")
        else
            local text_off = "Off"
            local sw, sh = draw.text_size(text_off, "esp_small")
            draw.text(text_off, binds_x + binds_w - math.floor(6 * scale) - sw, cur_y, 140, 140, 140, alpha, "esp_small")
        end
    end
end

-- CreateMove callback: Updates binds activity
local function on_create_move()
    update_binds()
end

client.register_callback("paint", on_paint)
client.register_callback("create_move", on_create_move)
