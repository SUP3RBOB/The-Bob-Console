local autorun = ""

local game_directories = {}
local game_names = {}
local selected_game = 1
local scroll = 0
local games_in_view <const> = 8
local rect_height <const> = SCREEN_HEIGHT / games_in_view

local function split(str, sep)
    local fields = {}
    sep = sep or "%s+"
    local pattern = string.format("([^%s]+)", sep)

    for field in string.gmatch(str, pattern) do
        table.insert(fields, field)
    end

    return fields
end

local function clamp(value, min, max)
    return math.min(math.max(value, min), max)
end

function setup()
    local loaded_games = get_all_games()
    for i = 1, #loaded_games do
        local game_entry = split(loaded_games[i], "\n")
        table.insert(game_directories, game_entry[1])
        table.insert(game_names, game_entry[2])
    end

    for i = 1, #game_names do
        if game_names[i] == autorun then
            set_game(game_directories[i])
            return
        end
    end
end

function loop()
    if #game_names > 0 then
        if is_button_pressed(BUTTON_UP) then
            selected_game = selected_game - 1
            if selected_game <= 0 then
                selected_game = #game_names
                scroll = math.max(#game_names - games_in_view, 0)
            elseif selected_game == scroll then
                scroll = scroll - 1
            end
        elseif is_button_pressed(BUTTON_DOWN) then
            selected_game = selected_game + 1
            if selected_game > #game_names then
                selected_game = 1
                scroll = 0
            elseif selected_game == games_in_view + scroll + 1 then
                scroll = scroll + 1
            end
        elseif is_button_pressed(BUTTON_START) then
            set_game(game_directories[selected_game])
        end

        draw_menu()
    else
        draw_text(10, 10, "No games found on SD card", 2, 0xFFFF)
    end
end

function draw_menu()
    draw_fill_screen(0x6B6D)

    local rect_count = math.min(#game_names, games_in_view)
    for i = 1, rect_count do
        local y <const> = math.floor(SCREEN_HEIGHT * ((i - 1) / games_in_view))

        if i == selected_game - scroll then
            draw_rectangle(0, y, SCREEN_WIDTH, rect_height, 0XAD75)
        end
        
        local rect_middle <const> = y + rect_height // 2
        draw_text(10, rect_middle, game_names[i + scroll], 2, 0x0000, 1, SCREEN_WIDTH - 10, TEXT_ALIGN_LEFT, TEXT_ALIGN_MIDDLE)
    end

    local scrollbar_x <const> = SCREEN_WIDTH - 16
    local scrollbar_y <const> = (SCREEN_HEIGHT - rect_height) * (scroll / (#game_names - games_in_view))
    local scrollbar_height = SCREEN_HEIGHT
    
    if #game_names > games_in_view then
        scrollbar_height = rect_height
    end

    draw_rectangle(scrollbar_x, 0, 16, SCREEN_HEIGHT, 0x528A)
    draw_rectangle(scrollbar_x, scrollbar_y, 16, scrollbar_height, 0x39E7)
end