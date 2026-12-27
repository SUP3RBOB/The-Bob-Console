require_script("json.lua")
require_script("scheduler.lua")

local SPRITES <const> = {
    PADDLE = load_sprite("paddle.bmp"),
    BALL = load_sprite("ball.bmp"),
    BRICK = load_sprite("brick.bmp"),
    TITLE = load_sprite("title.bmp"),
}

local BRICK <const> = {
    WIDTH = 30,
    HEIGHT = 15,
    WIDTH_HALF = 15,
    HEIGHT_HALF = 7
}

local BRICK_SPRITES <const> = {
    0,
    30,
    60,
    90,
    120
}

local LEVEL_ORIGIN <const> = {
    X = 16,
    Y = 16
}

local Paddle = {
    position = {
        x = 120,
        y = SCREEN_HEIGHT - 6,
    },

    mask = {
        x = 0,
        y = 0,
        width = 48,
        height = 12,
        width_half = 24,
        height_half = 6
    },

    velocity = 0,
    move_speed = 6.5,

    x_bounds = {
        min = 40,
        max = 200
    },
}

local Ball = {
    moving = false,

    position = {
        x = 120,
        y = SCREEN_HEIGHT - 24,
    },

    velocity = {
        x = 0,
        y = 0,
    },

    mask = {
        x = 0,
        y = 0,
        width = 6,
        height = 6,
        width_half = 3,
        height_half = 3
    },

    base_speed = 6.5,
    additional_speed = 0,
    max_bounce_angle = math.pi / 3, -- Radians
}

local Walls = {
    {
        x = 0,
        y = 16,
        width = 16,
        height = SCREEN_HEIGHT - 16
    },
    {
        x = 16,
        y = 0,
        width = 208,
        height = 16
    },
    {
        x = 224,
        y = 16,
        width = 16,
        height = SCREEN_HEIGHT - 16
    },
}

local CurrentLevel = {

}

local Game = {
    main_menu = true,
    menu_selection = 1,
    level_select_menu = false,
    level_selection = 1,
    in_game = false,
    pause_menu = false,
    pause_menu_selection = 1,
    level_completed = false,
    over = false,
    level = 1,
    lives = 3,
    unbroken_bricks = 0
}

local scheduler = Scheduler:new()

local function bool_to_number(value)
    return value and 1 or 0
end

local function aabb(ax, ay, aw, ah, bx, by, bw, bh)
    return ax < bx + bw
        and ax + aw > bx
        and ay < by + bh
        and ay + ah > by
end

local function sign(value)
    return value > 0 and 1 or value < 0 and -1 or 0
end

local function clamp(value, min, max)
    return math.min(math.max(value, min), max)
end

local function wrap(value, min, max)
    if value % 1 == 0 then
        while value > max or value < min do
            if value > max then
                value = value + min - max - 1
            elseif value < min then
                value = value + max - min + 1
            end
        end

        return value
    else
        local v_old = value + 1
        while value ~= v_old do
            v_old = value
            if value < min then
                value = max - (min - value)
            elseif value > max then
                value = min + (value - max)
            end
        end

        return value
    end
end

function Paddle:move()
    local axis = bool_to_number(is_button_held(BUTTON_RIGHT)) - bool_to_number(is_button_held(BUTTON_LEFT))
    self.velocity = axis * self.move_speed

    self.position.x = self.position.x + self.velocity
    self.position.x = clamp(self.position.x, self.x_bounds.min, self.x_bounds.max)

    self.mask.x = self.position.x - self.mask.width_half
    self.mask.y = self.position.y - self.mask.height_half
end

function Paddle:draw()
    draw_sprite(self.position.x, self.position.y, SPRITES.PADDLE, 1, 1, 0, 0xFFFF)
end

function Ball:start()
    self.position.x = Paddle.position.x
    self.position.y = SCREEN_HEIGHT - 24
    
    if is_button_pressed(BUTTON_A) then
        self.velocity.x = 1 / math.sqrt(2)
        self.velocity.y = -1 / math.sqrt(2)
        self.moving = true
    end
end

function Ball:move()
    local speed = self.base_speed + self.additional_speed
    
    -- X Axis
    self.position.x = self.position.x + self.velocity.x * speed
    self:update_mask()
    

    if self:wall_collision(self.mask.x, self.mask.y) then
        local reverse_x_velocity = sign(self.velocity.x) * -1
        while self:wall_collision(self.mask.x, self.mask.y) do
            self.position.x = self.position.x + reverse_x_velocity
            self:update_mask()
        end

        self.velocity.x = -self.velocity.x
    end

    if self:brick_collision(self.mask.x, self.mask.y) then
        local brick = self:get_touching_brick(self.mask.x, self.mask.y)
        local reverse_x_velocity = sign(self.velocity.x) * -1
        while self:brick_collision(self.mask.x , self.mask.y) do
            self.position.x = self.position.x + reverse_x_velocity
            self:update_mask()
        end

        self.velocity.x = -self.velocity.x
        if brick ~= nil then
            break_brick(brick)
        end
    end

    if self:paddle_collision(self.mask.x, self.mask.y) then
        local reverse_x_velocity = sign(self.velocity.x) * -1
        while self:paddle_collision(self.mask.x, self.mask.y) do
            self.position.x = self.position.x + reverse_x_velocity
            self:update_mask()
        end
        
        self.velocity.x = -self.velocity.x
        self.velocity.y = math.abs(self.velocity.y)
    end
    
    -- Y Axis
    self.position.y = self.position.y + self.velocity.y * speed
    self:update_mask()

    if self:wall_collision(self.mask.x, self.mask.y) then
        local reverse_y_velocity = sign(self.velocity.y) * -1
        while self:wall_collision(self.mask.x, self.mask.y) do
            self.position.y = self.position.y + reverse_y_velocity
            self:update_mask()
        end

        self.velocity.y = -self.velocity.y
    end

    if self:brick_collision(self.mask.x, self.mask.y) then
        local brick = self:get_touching_brick(self.mask.x, self.mask.y)
        local reverse_y_velocity = sign(self.velocity.y) * -1
        while self:brick_collision(self.mask.x, self.mask.y) do
            self.position.y = self.position.y + reverse_y_velocity
            self:update_mask()
        end

        self.velocity.y = -self.velocity.y
        if brick ~= nil then
            break_brick(brick)
        end
    end

    if self:paddle_collision(self.mask.x, self.mask.y) then
        local reverse_y_velocity = sign(self.velocity.y) * -1
        while self:paddle_collision(self.mask.x, self.mask.y) do
            self.position.y = self.position.y + reverse_y_velocity
            self:update_mask()
        end

        local delta_x = self.position.x - Paddle.position.x
        local normalized_x = delta_x / Paddle.mask.width_half
        local angle = normalized_x * self.max_bounce_angle
        self.velocity.x = math.sin(angle)
        self.velocity.y = -math.cos(angle)
        local additive_speed = math.abs(normalized_x)
        if Paddle.velocity ~= 0 then
            additive_speed = additive_speed * 1.5
        end
        self.additional_speed = additive_speed
    end

    if self.position.y > SCREEN_HEIGHT then
        self.moving = false
        Game.lives = Game.lives - 1
        if Game.lives <= 0 then
            Game.over = true
        end
    end
end

function Ball:update_mask()
    self.mask.x = self.position.x - self.mask.width_half
    self.mask.y = self.position.y - self.mask.height_half
end

function Ball:wall_collision(x, y)
    for _, wall in ipairs(Walls) do
        if aabb(x, y, self.mask.width, self.mask.height, wall.x, wall.y, wall.width, wall.height) then
            return true
        end
    end

    return false
end

function Ball:brick_collision(x, y)
    for _, brick in ipairs(CurrentLevel) do
        if brick.stage <= 0 then
            goto continue
        end

        if aabb(x, y, self.mask.width, self.mask.height, brick.x, brick.y, BRICK.WIDTH, BRICK.HEIGHT) then
            return true
        end

        ::continue::
    end

    return false
end

function Ball:paddle_collision(x, y)
    if aabb(x, y, self.mask.width, self.mask.height, Paddle.mask.x, Paddle.mask.y, Paddle.mask.width, Paddle.mask.height) then
        return true
    end

    return false
end

function Ball:get_touching_brick(x, y)
    for _, brick in ipairs(CurrentLevel) do
        if brick.stage <= 0 then
            goto continue
        end

        if aabb(x, y, self.mask.width, self.mask.height, brick.x, brick.y, BRICK.WIDTH, BRICK.HEIGHT) then
            return brick
        end

        ::continue::
    end

    return nil
end

function break_brick(brick)
    if brick.stage > 0 and brick.stage < 5 then
        brick.stage = brick.stage - 1
    end

    if brick.stage == 0 then
        Game.unbroken_bricks = Game.unbroken_bricks - 1

        if Game.unbroken_bricks <= 0 then
            level_complete()
        end
    end
end

function draw_level()
    for _, brick in ipairs(CurrentLevel) do
        if brick.stage <= 0 then
            goto continue
        end

        draw_sprite_part(brick.x + BRICK.WIDTH_HALF, brick.y + BRICK.HEIGHT_HALF, SPRITES.BRICK, BRICK_SPRITES[brick.stage], 0, BRICK.WIDTH, BRICK.HEIGHT, 1, 1, 0, 0xFFFF)
        
        ::continue::
    end
end

function Ball:draw()
    if not self.moving then
        draw_line(self.position.x, self.position.y, self.position.x + 16, self.position.y - 16, 0xFFFF)
    end

    draw_sprite(self.position.x, self.position.y, SPRITES.BALL, 1, 1, 0, 0xFFFF)
end

function level_complete()
    Game.level_completed = true
    Ball.velocity.x = 0
    Ball.velocity.y = 0
    scheduler:start(function ()
        wait_for_seconds(3)
        Game.level_completed = false
        if Game.level < 16 then
            Game.level = Game.level + 1
            load_level(Game.level)
        else
            Game.level_select_menu = true
            Game.level_selection = 1
            Game.in_game = false
            CurrentLevel = {}
        end
    end)
end

function load_level(level)
    if level > 0 and level <= 16 then
        local file = file_open("levels/level_"..level..".json")
        local level_string = file_read_all(file)
        file_close(file)
        CurrentLevel = json.decode(level_string)
        Ball.moving = false
    end

    Game.unbroken_bricks = 0
    for _, brick in ipairs(CurrentLevel) do
        if brick.stage > 0 and brick.stage < 5 then
            Game.unbroken_bricks = Game.unbroken_bricks + 1
        end
    end

    Game.lives = 3
end

function draw()
    draw_fill_screen(0x8C71)
    draw_rectangle(16, 16, 208, 224, 0xC658)
    draw_level()
    Paddle:draw()
    Ball:draw()

    -- for _, w in ipairs(Walls) do
    --     draw_rectangle(w.x, w.y, w.width, w.height, 0xF800)
    -- end

    draw_text(234, 32, "Level: "..Game.level, 1, 0x0000)
    draw_text(234, 58, "Lives: "..Game.lives, 1, 0x0000)
    draw_text(234, 82, "Bricks\nRemaining: "..Game.unbroken_bricks, 1, 0x0000)

    if Game.pause_menu then
        pause_menu()
    end

    if Game.over then
        game_over_menu()
    end

    if Game.level_completed then
        draw_level_complete_dialog()
    end
end

function main_menu()
    draw_fill_screen(0x8C71)

    local x = SCREEN_WIDTH // 2 - 64
    local y = SCREEN_HEIGHT
    local width = 128
    local height = 32
    local outline_x = x - 4
    local outline_y = y

    local press = bool_to_number(is_button_pressed(BUTTON_DOWN)) - bool_to_number(is_button_pressed(BUTTON_UP))
    Game.menu_selection = Game.menu_selection + press
    Game.menu_selection = wrap(Game.menu_selection, 1, 2)

    if is_button_pressed(BUTTON_A) then
        if Game.menu_selection == 1 then
            Game.in_game = true
            Game.level = 1
            load_level(Game.level)
        elseif Game.menu_selection == 2 then
            Game.level_select_menu = true
        end

        Game.main_menu = false
    end

    if Game.menu_selection == 1 then
        outline_y = y - 100
    elseif Game.menu_selection == 2 then
        outline_y = y - 52
    end

    draw_rectangle(outline_x, outline_y, width + 8, height + 8, 0x0000)
    
    draw_rectangle(x, y - 96, width, height, 0xC658)
    draw_rectangle(x, y - 48, width, height, 0xC658)

    draw_text(x + 40, y - 87, "PLAY", 2, 0x0000)
    draw_text(x + 29, y - 36, "LEVEL SELECT", 1, 0x0000)

    draw_sprite(SCREEN_WIDTH // 2, 68, SPRITES.TITLE, 1, 1, 0, 0xFFFF)
end

function level_selection_menu()
    draw_fill_screen(0x8C71)
    draw_text(68, 12, "Level Selection", 2, 0x0000)

    local x_axis = bool_to_number(is_button_pressed(BUTTON_RIGHT)) - bool_to_number(is_button_pressed(BUTTON_LEFT))
    local y_axis = bool_to_number(is_button_pressed(BUTTON_DOWN)) - bool_to_number(is_button_pressed(BUTTON_UP))
    Game.level_selection = Game.level_selection + x_axis
    Game.level_selection = Game.level_selection + y_axis * 4
    Game.level_selection = clamp(Game.level_selection, 1, 16)

    local sx = (Game.level_selection - 1) % 4 * 80 + 24
    local sy = (Game.level_selection - 1) // 4 * 48 + 48
    draw_rectangle(sx - 4, sy - 4, 40, 40, 0x0000)

    local l = 1
    for y = 0, 3 do
        for x = 0, 3 do
            local ux = x * 80 + 24
            local uy = y * 48 + 48
            draw_rectangle(ux, uy, 32, 32, 0xC658)
            local level_string = tostring(l)
            if level_string:len() == 1 then
                ux = ux + 7
            end
            draw_text(ux + 4, uy + 9, level_string, 2, 0x0000)
            l = l + 1
        end
    end

    if is_button_pressed(BUTTON_A) then
        Game.level = Game.level_selection
        Game.in_game = true
        Game.level_select_menu = false
        load_level(Game.level)
    end

    if is_button_pressed(BUTTON_B) then
        Game.main_menu = true
        Game.level_select_menu = false
    end
end

function pause_menu()
    local size = 128
    local x = SCREEN_WIDTH // 2 - size // 2
    local y = SCREEN_HEIGHT // 2 - size // 2
    draw_rectangle(x, y, size, size, 0x5AEB)
    draw_text(x + 32, y + 16, "GAME PAUSED", 1, 0xFFFF)

    local press = bool_to_number(is_button_pressed(BUTTON_DOWN)) - bool_to_number(is_button_pressed(BUTTON_UP))
    Game.pause_menu_selection = Game.pause_menu_selection + press
    Game.pause_menu_selection = wrap(Game.pause_menu_selection, 1, 2)

    local sy = y + 38
    if Game.pause_menu_selection == 2 then
        sy = y + 80
    end

    if is_button_pressed(BUTTON_A) then
        if Game.pause_menu_selection == 1 then
            Game.pause_menu = false
        elseif Game.pause_menu_selection == 2 then
            Game.in_game = false
            Game.pause_menu = false
            Game.pause_menu_selection = 1
            Game.main_menu = true
            Game.menu_selection = 1
            CurrentLevel = {}
        end
    end

    draw_rectangle(x + 12, sy, 104, 36, 0xFFFF)
    draw_rectangle(x + 16, y + 42, 96, 28, 0x8C71)
    draw_rectangle(x + 16, y + 84, 96, 28, 0x8C71)
    draw_text(x + 46, y + 52, "Resume", 1, 0xFFFF)
    draw_text(x + 38, y + 94, "Main Menu", 1, 0xFFFF)
end

function game_over_menu()
    local size = 128
    local x = SCREEN_WIDTH // 2 - size // 2
    local y = SCREEN_HEIGHT // 2 - size // 2
    draw_rectangle(x, y, size, size, 0x5AEB)
    draw_text(x + 38, y + 16, "GAME OVER", 1, 0xF800)

    local press = bool_to_number(is_button_pressed(BUTTON_DOWN)) - bool_to_number(is_button_pressed(BUTTON_UP))
    Game.pause_menu_selection = Game.pause_menu_selection + press
    Game.pause_menu_selection = wrap(Game.pause_menu_selection, 1, 2)

    local sy = y + 38
    if Game.pause_menu_selection == 2 then
        sy = y + 80
    end

    if is_button_pressed(BUTTON_A) then
        if Game.pause_menu_selection == 1 then
            load_level(Game.level)
        elseif Game.pause_menu_selection == 2 then
            Game.in_game = false
            Game.main_menu = true
            Game.menu_selection = 1
            CurrentLevel = {}
        end

        Game.over = false
        Game.pause_menu = false
        Game.pause_menu_selection = 1
    end

    draw_rectangle(x + 12, sy, 104, 36, 0xFFFF)
    draw_rectangle(x + 16, y + 42, 96, 28, 0x8C71)
    draw_rectangle(x + 16, y + 84, 96, 28, 0x8C71)
    draw_text(x + 43, y + 52, "Restart", 1, 0xFFFF)
    draw_text(x + 38, y + 94, "Main Menu", 1, 0xFFFF)
end

function draw_level_complete_dialog()
    local width = 128
    local height = 80
    local x = SCREEN_WIDTH // 2 - width // 2
    local y = SCREEN_HEIGHT // 2 - height // 2
    draw_rectangle(x, y, width, height, 0x5AEB)
    draw_text(x + 38, y + 18, "Level", 2, 0xFFFF)
    draw_text(x + 13, y + 42, "Complete!", 2, 0xFFFF)
end

function loop()
    if Game.main_menu then
        main_menu()
    elseif Game.level_select_menu then
        level_selection_menu()
    elseif Game.in_game then
        if not Game.over then
            if not Game.pause_menu then
                Paddle:move()

                if not Ball.moving then
                    Ball:start()
                else
                    Ball:move()
                end
            end

            if is_button_pressed(BUTTON_START) and not Game.level_completed then
                Game.pause_menu = not Game.pause_menu
            end
        end
        
        draw()
    end

    scheduler:update(get_delta_time())
end