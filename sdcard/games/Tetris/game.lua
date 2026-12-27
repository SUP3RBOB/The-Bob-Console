local block_size = 10
local block_size_half = 5
local grid_column_count = 10
local grid_row_count = 20
local grid_width = grid_column_count * block_size
local grid_height = grid_row_count * block_size
local grid_x = 110
local grid_y = 20
local grid = {}
local game_timer = 0
local max_game_speed = get_delta_time()
local game_speed = 1.6
local current_game_speed = game_speed
local current_piece = nil
local block_sprite = load_sprite("block.bmp")
local next_piece = nil
local main_menu = true
local game_over = false
local paused = false
local background_music = -1

local piece_types = {
    O = 1,
    I = 2,
    S = 3,
    Z = 4,
    L = 5,
    J = 6,
    T = 7
}

local piece_rotations = {
    {}, -- O Piece
    {   -- I Piece
        {{x = -1, y = 0}, {x = -2, y = 0},{x = 1, y = 0}},
        {{x = 0, y = -1}, {x = 0, y = 1},{x = 0, y = 2}}
    },
    {   -- S Piece
        {{x = 1, y = 0}, {x = -1, y = 1},{x = 0, y = 1}},
        {{x = 1, y = 0}, {x = 0, y = -1},{x = 1, y = 1}}
    },
    {   -- Z Piece
        {{x = -1, y = 0}, {x = 0, y = 1},{x = 1, y = 1}},
        {{x = 0, y = 1}, {x = 1, y = 0},{x = 1, y = -1}}
    },
    {   -- L Piece
        {{x = -1, y = 0}, {x = 1, y = 0},{x = -1, y = 1}},
        {{x = 0, y = -1}, {x = 0, y = 1},{x = -1, y = -1}},
        {{x = 1, y = 0}, {x = -1, y = 0},{x = 1, y = -1}},
        {{x = 0, y = -1}, {x = 0, y = 1},{x = 1, y = 1}}
    },
    {   -- J Piece
        {{x = -1, y = 0}, {x = 1, y = 0},{x = 1, y = 1}},
        {{x = 0, y = 1}, {x = 0, y = -1},{x = -1, y = 1}},
        {{x = -1, y = 0}, {x = 1, y = 0},{x = -1, y = -1}},
        {{x = 0, y = 1}, {x = 0, y = -1},{x = 1, y = -1}}
    },
    {   -- T Piece
        {{x = -1, y = 0}, {x = 0, y = 1},{x = 1, y = 0}},
        {{x = 0, y = 1}, {x = 0, y = -1},{x = -1, y = 0}},
        {{x = -1, y = 0}, {x = 0, y = -1},{x = 1, y = 0}},
        {{x = 0, y = 1}, {x = 0, y = -1},{x = 1, y = 0}}
    }
}

local grid_clear_result = {
    line_clear_count = 0,
    rows_to_clear = {},
    drop_rows = {},
    drop_sizes = {}
}

local clear_animation = {
    running = false,
    timer = 0,
    speed = 0.04,
    left = 5,
    right = 6
}

local das = {
    move_speed = 0.1,
    duration = 0.2667,
    current_speed = 0.1,
    timer = 0,
    can_move = true,
    delayed = false
}

local game = {
    level = 0,
    score = 0,
    lines = 0,
    lines_for_next_level = 0
}

local points_per_clear = {
    40,
    100,
    300,
    1200
}

Block = {}
Block.__index = Block

function Block:new(x, y, colour)
    local block = {
        x = x,
        y = y,
        colour = colour
    }
    setmetatable(block, self)
    return block
end

function Block:set_position(x, y)
    self.x = x
    self.y = y
end

Piece = {}
Piece.__index = Piece

function Piece:new()
    local piece = {
        type = 1,
        pivot = 1,
        rotation = 1,
        blocks = {
            Block:new(0, 0, 0xFFFF),
            Block:new(0, 0, 0xFFFF),
            Block:new(0, 0, 0xFFFF),
            Block:new(0, 0, 0xFFFF)
        }
    }
    setmetatable(piece, self)
    return piece
end

function Piece:translate(x)
    for _, block in pairs(self.blocks) do
        local tx = block.x + x
        if not is_cell_free(tx, block.y) then
            return false
        end
    end

    for _, block in pairs(self.blocks) do
        block.x = block.x + x
    end

    return true
end

function Piece:apply_gravity()
    for _, block in pairs(self.blocks) do
        block.y = block.y + 1
    end
end

function Piece:rotate(direction)
    if #piece_rotations[self.type] <= 0 then
        return
    end

    local next_rotation = self.rotation + direction
    if next_rotation < 1 then
        next_rotation = #piece_rotations[self.type]
    elseif next_rotation > #piece_rotations[self.type] then
        next_rotation = 1
    end

    local ri = 1
    for i = 1, #self.blocks do
        if i ~= self.pivot then
            local rx = self.blocks[self.pivot].x + piece_rotations[self.type][next_rotation][ri].x
            local ry = self.blocks[self.pivot].y + piece_rotations[self.type][next_rotation][ri].y
            
            if not is_cell_free(rx, ry) then
                return
            end

            ri = ri + 1
        end
    end

    self.rotation = next_rotation

    ri = 1
    for i, block in ipairs(self.blocks) do
        if i ~= self.pivot then
            local rx = self.blocks[self.pivot].x + piece_rotations[self.type][self.rotation][ri].x
            local ry = self.blocks[self.pivot].y + piece_rotations[self.type][self.rotation][ri].y

            block:set_position(rx, ry)

            ri = ri + 1
        end
    end
end

function Piece:can_be_placed()
    for _, block in pairs(self.blocks) do
        if not is_cell_free(block.x, block.y + 1) then
            return true
        end
    end

    return false
end

function Piece:add_to_grid()
    for _, block in pairs(self.blocks) do
        grid[block.x][block.y] = block.colour
    end
end

function Piece:draw()
    for _, block in pairs(self.blocks) do
        draw_block(block.x, block.y, block.colour)
    end
end

function setup()
    math.randomseed(get_random_seed())
end

function loop()
    if not is_sound_playing(background_music) then
        background_music = sound_play("background_music.wav", 0.3)
    end

    if can_pause() then
        paused = not paused
    end

    if game_over and is_button_pressed(BUTTON_START) then
        restart_game()
    end

    if main_menu and is_button_pressed(BUTTON_START) then
        create_grid()
        current_piece = generate_piece()
        next_piece = generate_piece()
        main_menu = false
    end

    if clear_animation.running and not paused then
        clear_row_animation()
    end

    if can_run_gameplay() then
        if is_button_held(BUTTON_LEFT) and das.can_move then
            if current_piece:translate(-1) then
                sound_play("piece_move.wav", 0.8)
            end
            
        end

        if is_button_held(BUTTON_RIGHT) and das.can_move then
            if current_piece:translate(1) then
                sound_play("piece_move.wav", 0.8)
            end
        end

        if is_button_held(BUTTON_LEFT) or is_button_held(BUTTON_RIGHT) then
            update_das()
        else
            reset_das()
        end

        if is_button_pressed(BUTTON_A) then
            current_piece:rotate(1)
            sound_play("piece_rotate.wav", 0.8)
        end

        if is_button_pressed(BUTTON_B) then
            current_piece:rotate(-1)
            sound_play("piece_rotate.wav", 0.8)
        end

        if is_button_held(BUTTON_DOWN) then
            current_game_speed = max_game_speed
        else
            current_game_speed = game_speed
        end

        game_timer = game_timer + get_delta_time()
        if game_timer >= current_game_speed then
            if current_piece:can_be_placed() then
                current_piece:add_to_grid()
                sound_play("piece_place.wav", 0.8)
                current_piece = nil
                clear_rows()
                if grid_clear_result.line_clear_count > 0 then
                    clear_animation.left = 5
                    clear_animation.right = 6
                    clear_animation.running = true
                    if grid_clear_result.line_clear_count >= 4 then
                        sound_play("line_clear_tetris.wav", 0.5)
                    else
                        sound_play("line_clear.wav", 0.5)
                    end
                else
                    current_piece = create_piece(next_piece.type)
                    next_piece = generate_piece()

                    for _, block in pairs(current_piece.blocks) do
                        if not is_cell_free(block.x, block.y) then
                            end_game()
                            break
                        end
                    end
                end
            else
                current_piece:apply_gravity()
            end

            game_timer = 0
        end
    end

    draw()
end

function draw()
    draw_fill_screen(0x0000)

    if main_menu then
        draw_main_menu()
        return
    end

    if paused then
        draw_pause_menu()
        return
    end

    if game_over then
        draw_game_over()
        return
    end

    draw_text(10, 20, "Level: " .. game.level, 1, 0xFFFF)
    draw_text(10, 32, "Lines: " .. game.lines, 1, 0xFFFF)
    draw_text(10, 56, "Score:", 1, 0xFFFF)
    draw_text(10, 68, tostring(game.score), 1, 0xFFFF)

    if current_piece ~= nil then
        current_piece:draw()
    end

    if next_piece ~= nil then
        draw_next_piece()
    end

    draw_grid()
end

function draw_block(x, y, colour)
    local dx = grid_x + ((x - 1) * block_size) + block_size_half
    local dy = grid_y + ((y - 1) * block_size) + block_size_half
    --draw_rectangle(dx, dy, block_size, block_size, colour)
    draw_sprite(dx, dy, block_sprite, 1, 1, 0, colour)
end

function draw_grid()
    for x = 1, grid_column_count do
        for y = 1, grid_row_count do
            if grid[x][y] ~= nil then
                draw_block(x, y, grid[x][y])
            end
        end
    end

    draw_line(grid_x, grid_y, grid_x + grid_width, grid_y, 0xFFFF);
    draw_line(grid_x, grid_y + grid_height, grid_x + grid_width, grid_y + grid_height, 0xFFFF);
    draw_line(grid_x, grid_y, grid_x, grid_y + grid_height, 0xFFFF);
    draw_line(grid_x + grid_width, grid_y, grid_x + grid_width, grid_y + grid_height, 0xFFFF);
end

function draw_next_piece()
    for _, block in pairs(next_piece.blocks) do
        draw_block(block.x + 8, block.y, block.colour)
    end
end

function draw_pause_menu()
    draw_fill_screen(0x7BEF)
    draw_text(32, 64, "Game Paused", 4, 0xFFFF)
end

function draw_main_menu()
    draw_text(91, 64, "TETRIS", 4, 0xFFFF)
    draw_text(48, 160, "Press START to play", 2, 0xFFFF)
end

function draw_game_over()
    draw_text(56, 80, "Game Over", 4, 0xF800)
    draw_text(12, 188, "Press START to play again", 2, 0xFFFF)
    draw_text(10, 20, "Level: " .. game.level, 1, 0xFFFF)
    draw_text(10, 32, "Lines: " .. game.lines, 1, 0xFFFF)
    draw_text(10, 56, "Score:", 1, 0xFFFF)
    draw_text(10, 68, tostring(game.score), 1, 0xFFFF)
end

function create_grid()
    for x = 1, grid_column_count do
        grid[x] = {}
        for y = 1, grid_row_count do
            grid[x][y] = nil
        end
    end
end

function create_piece(piece_type)
    local piece = Piece:new()
    piece.type = piece_type

    if piece_type == piece_types.O then
        piece.blocks[1] = Block:new(5, 1, 0xEF60)
        piece.blocks[2] = Block:new(6, 1, 0xEF60)
        piece.blocks[3] = Block:new(5, 2, 0xEF60)
        piece.blocks[4] = Block:new(6, 2, 0xEF60)
        piece.pivot = 1
    elseif piece_type == piece_types.I then
        piece.blocks[1] = Block:new(4, 1, 0x077D)
        piece.blocks[2] = Block:new(5, 1, 0x077D)
        piece.blocks[3] = Block:new(6, 1, 0x077D)
        piece.blocks[4] = Block:new(7, 1, 0x077D)
        piece.pivot = 3
    elseif piece_type == piece_types.S then
        piece.blocks[1] = Block:new(6, 1, 0x0760)
        piece.blocks[2] = Block:new(7, 1, 0x0760)
        piece.blocks[3] = Block:new(5, 2, 0x0760)
        piece.blocks[4] = Block:new(6, 2, 0x0760)
        piece.pivot = 1
    elseif piece_type == piece_types.Z then
        piece.blocks[1] = Block:new(5, 1, 0xE800)
        piece.blocks[2] = Block:new(6, 1, 0xE800)
        piece.blocks[3] = Block:new(6, 2, 0xE800)
        piece.blocks[4] = Block:new(7, 2, 0xE800)
        piece.pivot = 2
    elseif piece_type == piece_types.L then
        piece.blocks[1] = Block:new(5, 1, 0xED00)
        piece.blocks[2] = Block:new(6, 1, 0xED00)
        piece.blocks[3] = Block:new(7, 1, 0xED00)
        piece.blocks[4] = Block:new(5, 2, 0xED00)
        piece.pivot = 2
    elseif piece_type == piece_types.J then
        piece.blocks[1] = Block:new(5, 1, 0x001D)
        piece.blocks[2] = Block:new(6, 1, 0x001D)
        piece.blocks[3] = Block:new(7, 1, 0x001D)
        piece.blocks[4] = Block:new(7, 2, 0x001D)
        piece.pivot = 2
    elseif piece_type == piece_types.T then
        piece.blocks[1] = Block:new(5, 1, 0x981D)
        piece.blocks[2] = Block:new(6, 1, 0x981D)
        piece.blocks[3] = Block:new(7, 1, 0x981D)
        piece.blocks[4] = Block:new(6, 2, 0x981D)
        piece.pivot = 2
    end

    return piece
end

function generate_piece()
    local random_type = math.random(1, 7)
    return create_piece(random_type)
end

function is_cell_free(x, y)
    if x < 1 or x > grid_column_count or y > grid_row_count then
        return false
    end

    return grid[x][y] == nil
end

function is_row_full(row)
    if row < 1 or row > grid_row_count then
        return false
    end

    for x = 1, grid_column_count do
        if is_cell_free(x, row) then
            return false
        end
    end
    
    return true
end

function clear_row(row)
    for x = 1, grid_column_count do
        grid[x][row] = nil
    end
end

function drop_rows(cleared_row, row_count)
    for y = cleared_row, 1, -1 do
        for x = 1, grid_column_count do
            if y - row_count < 1 then
                return;
            end

            grid[x][y] = grid[x][y - row_count]
            grid[x][y - row_count] = nil
        end
    end
end

function clear_rows()
    grid_clear_result.line_clear_count = 0
    grid_clear_result.rows_to_clear = {}
    grid_clear_result.drop_rows = {}
    grid_clear_result.drop_sizes = {}

    local previous_cleared_row = 1
    for y = 1, grid_row_count do
        if is_row_full(y) then
            --clear_row(y) -- Instant row clear (no animation)
            table.insert(grid_clear_result.rows_to_clear, y)
            grid_clear_result.line_clear_count = grid_clear_result.line_clear_count + 1

            if y - previous_cleared_row == 1 then
                if #grid_clear_result.drop_sizes ~= 0 and #grid_clear_result.drop_rows ~= 0 then
                    grid_clear_result.drop_rows[#grid_clear_result.drop_rows] = y
                    grid_clear_result.drop_sizes[#grid_clear_result.drop_sizes] = grid_clear_result.drop_sizes
                    [#grid_clear_result.drop_sizes] + 1
                end
            else
                table.insert(grid_clear_result.drop_rows, y)
                table.insert(grid_clear_result.drop_sizes, 1)
            end

            previous_cleared_row = y
        end
    end
end

function clear_row_animation()
    clear_animation.timer = clear_animation.timer + get_delta_time()
    if clear_animation.timer >= clear_animation.speed then
        if clear_animation.left > 0 then
            for i = 1, #grid_clear_result.rows_to_clear do
                local row = grid_clear_result.rows_to_clear[i]
                grid[clear_animation.left][row] = nil
                grid[clear_animation.right][row] = nil
            end
        end

        clear_animation.left = clear_animation.left - 1
        clear_animation.right = clear_animation.right + 1
        clear_animation.timer = 0
    end
    
    if clear_animation.left < 0 then
        for i = 1, #grid_clear_result.drop_rows do
            drop_rows(grid_clear_result.drop_rows[i], grid_clear_result.drop_sizes[i])
        end

        clear_animation.running = false

        add_score(grid_clear_result.line_clear_count)
        game.lines = game.lines + grid_clear_result.line_clear_count
        game.lines_for_next_level = game.lines_for_next_level + grid_clear_result.line_clear_count
        if game.lines_for_next_level >= 10 then
            next_level()
            game.lines_for_next_level = game.lines_for_next_level - 10
        end
        
        current_piece = create_piece(next_piece.type)
        next_piece = generate_piece()
    end
end

function update_das()
    das.timer = das.timer + get_delta_time()
    local wait_time = 0
    if das.delayed then
        wait_time = das.move_speed
    else
        wait_time = das.duration
    end
    das.can_move = das.timer >= wait_time

    if das.can_move then
        das.timer = 0
        das.can_move = true
        das.delayed = true
    end
end

function reset_das()
    das.timer = 0
    das.can_move = true
    das.delayed = false
end

function next_level()
    game.level = game.level + 1
    game_speed = get_level_speed()
end

function add_score(lines)
    lines = math.min(lines, 4)
    game.score = game.score + points_per_clear[lines] * (game.level + 1)
end

function get_level_speed()
    if game.level == 0 then return 1.6
    elseif game.level == 1 then return 1.4
    elseif game.level == 2 then return 1.3
    elseif game.level == 3 then return 1.1
    elseif game.level == 4 then return 0.93
    elseif game.level == 5 then return 0.77
    elseif game.level == 6 then return 0.6
    elseif game.level == 7 then return 0.43
    elseif game.level == 8 then return 0.27
    elseif game.level == 9 then return 0.2
    elseif game.level >= 10 and game.level <= 12 then return 0.17
    elseif game.level >= 13 and game.level <= 15 then return 0.13
    elseif game.level >= 16 and game.level <= 18 then return 0.1
    elseif game.level >= 19 and game.level <= 28 then return 0.06
    elseif game.level >= 29 then return 0.03
    end
end

function end_game()
    game_over = true
end

function restart_game()
    game.level = 0
    game.score = 0
    game.lines = 0
    game.lines_for_next_level = 0
    game_speed = get_level_speed()
    create_grid()
    next_piece = generate_piece()
    current_piece = generate_piece()
    game_over = false
end

function can_run_gameplay()
    return not main_menu and not clear_animation.running and not paused and not game_over and current_piece ~= nil and next_piece ~= nil
end

function can_pause()
    return not main_menu and not game_over and is_button_pressed(BUTTON_START)
end