local TILE_SIZE <const> = 20
local TILE_SIZE_HALF <const> = TILE_SIZE // 2
local GRID_WIDTH = SCREEN_WIDTH // TILE_SIZE
local GRID_HEIGHT = SCREEN_HEIGHT // TILE_SIZE

local SPRITES <const> = {
    SNAKE_HEAD = load_sprite("snake_head.bmp"),
    SNAKE_BODY = load_sprite("snake_body.bmp"),
    FRUIT = load_sprite("fruit.bmp"),
    BACKGROUND = load_sprite("background.bmp"),
    TITLE = load_sprite("title.bmp")
}

local Game = {
    timer = 0,
    speed = 0.25,
    started = false,
    over = false,
    score = 0,
    highscore = 0
}

local Snake = {
    can_move = true,
    move_speed = 4,
    head_direction = 0,

    velocity = {
        x = 1,
        y = 0,
    },

    body = {
        { x = 8, y = 6 }
    },
}

local Fruit = {
    x = 0,
    y = 0,
}

function Snake:get_inputs()
    if not self.can_move then
        return
    end

    if is_button_pressed(BUTTON_RIGHT) then
        if self.velocity.y == 1 or self.velocity.y == -1 then
            self.velocity.x = 1
            self.velocity.y = 0
            self.head_direction = 0
            self.can_move = false
        end
    end

    if is_button_pressed(BUTTON_UP) then
        if self.velocity.x == 1 or self.velocity.x == -1 then
            self.velocity.x = 0
            self.velocity.y = -1
            self.head_direction = 270
            self.can_move = false
        end
    end

    if is_button_pressed(BUTTON_LEFT) then
        if self.velocity.y == 1 or self.velocity.y == -1 then
            self.velocity.x = -1
            self.velocity.y = 0
            self.head_direction = 180
            self.can_move = false
        end
    end

    if is_button_pressed(BUTTON_DOWN) then
        if self.velocity.x == 1 or self.velocity.x == -1 then
            self.velocity.x = 0
            self.velocity.y = 1
            self.head_direction = 90
            self.can_move = false
        end
    end
end

function Snake:move()
    if not self.can_move then
        sound_play("move.wav", 0.65)
    end

    for i = #self.body, 2, -1 do
        self.body[i].x = self.body[i - 1].x
        self.body[i].y = self.body[i - 1].y
    end

    self.body[1].x = self.body[1].x + self.velocity.x
    self.body[1].y = self.body[1].y + self.velocity.y

    self.can_move = true
end

function Snake:draw()
    for i = 2, #self.body do
        draw_sprite(self.body[i].x * TILE_SIZE + TILE_SIZE_HALF, self.body[i].y * TILE_SIZE + TILE_SIZE_HALF, SPRITES.SNAKE_BODY, 1, 1, 0, 0xFFFF)
    end

    draw_sprite(self.body[1].x * TILE_SIZE + TILE_SIZE_HALF, self.body[1].y * TILE_SIZE + TILE_SIZE_HALF, SPRITES.SNAKE_HEAD, 1, 1, self.head_direction, 0xFFFF)
end

function Fruit:jump_to_random_position()
    local random_x = 0
    local random_y = 0
    local spot_found = false

    while not spot_found do
        random_x = math.random(0, GRID_WIDTH - 1)
        random_y = math.random(0, GRID_HEIGHT - 1)

        local collision = false
        for _, part in ipairs(Snake.body) do
            if part.x == random_x and part.y == random_y then
                collision = true
                break
            end
        end

        if not collision then
            spot_found = true
        end
    end

    self.x = random_x
    self.y = random_y
end

function Fruit:draw()
    draw_sprite(Fruit.x * TILE_SIZE + TILE_SIZE_HALF, Fruit.y * TILE_SIZE + TILE_SIZE_HALF, SPRITES.FRUIT, 1, 1, 0, 0xFFFF)
end

function is_any_button_pressed()
    if is_button_pressed(BUTTON_UP)
        or is_button_pressed(BUTTON_RIGHT)
        or is_button_pressed(BUTTON_DOWN)
        or is_button_pressed(BUTTON_LEFT)
        or is_button_pressed(BUTTON_A)
        or is_button_pressed(BUTTON_B)
        or is_button_pressed(BUTTON_X)
        or is_button_pressed(BUTTON_Y)
        or is_button_pressed(BUTTON_SELECT)
        or is_button_pressed(BUTTON_START) then
            return true
        end

    return false
end

function check_collisions()
    if Snake.body[1].x == Fruit.x and Snake.body[1].y == Fruit.y then
        Fruit:jump_to_random_position()

        table.insert(Snake.body, {
            x = Snake.body[#Snake.body].x - Snake.velocity.x,
            y = Snake.body[#Snake.body].y - Snake.velocity.y,
        })

        Game.score = Game.score + 1
        sound_play("eat.wav", 0.7)
    end

    if Snake.body[1].x < 0 or Snake.body[1].y < 0 or Snake.body[1].x >= GRID_WIDTH or Snake.body[1].y >= GRID_HEIGHT then
        Game.over = true
        save_highscore()
        sound_play("gameover.wav", 0.8)
    end

    for i = 2, #Snake.body do
        if Snake.body[i].x == Snake.body[1].x and Snake.body[i].y == Snake.body[1].y then
            Game.over = true
            save_highscore()
            sound_play("gameover.wav", 0.7)
            break
        end
    end
end

function reset_game()
    Snake.body = {
        { x = 8, y = 6 }
    }

    Snake.velocity.x = 1
    Snake.velocity.y = 0
    Snake.head_direction = 0

    Fruit:jump_to_random_position()
    Game.score = 0
end

function save_highscore()
    if Game.score > Game.highscore then
        Game.highscore = Game.score
        
        if file_exists("highscore.txt") then
            file_remove("highscore.txt")
        end

        local file = file_open("highscore.txt")
        file_write(file, tostring(Game.highscore))
        file_close(file)
    end
end

function draw_background()
    for y = 0, GRID_HEIGHT - 1 do
        for x = 0, GRID_WIDTH - 1 do
            draw_sprite(x * TILE_SIZE + TILE_SIZE_HALF, y * TILE_SIZE + TILE_SIZE_HALF, SPRITES.BACKGROUND, 1, 1, 0, 0xFFFF)
        end
    end
end

function draw()
    draw_fill_screen(0x0000)
    draw_background()
    Fruit:draw()
    Snake:draw()

    draw_text(6, 6, "Score: "..Game.score, 1, 0xFFFF)
    draw_text(6, 18, "Highscore: "..Game.highscore, 1, 0xFFFF)
end

function title_screen()
    if is_any_button_pressed() then
        Game.started = true
        Fruit:jump_to_random_position()
        return
    end

    draw_background()
    draw_sprite(SCREEN_WIDTH // 2, 80, SPRITES.TITLE, 1, 1, 0, 0xFFFF)
    draw_text(18, SCREEN_HEIGHT - 100, "Press any button", 3, 0xFFFF)
    draw_text(90, SCREEN_HEIGHT - 64, "to start", 3, 0xFFFF)
    draw_text(4, 6, "Highscore: "..Game.highscore, 1, 0xFFFF)
end

function game_over()
    if is_any_button_pressed() then
        Game.over = false
        reset_game()
        return
    end

    draw()
    draw_text(54, 48, "GAME OVER", 4, 0xF800)
    draw_text(18, SCREEN_HEIGHT - 100, "Press any button", 3, 0xFFFF)
    draw_text(71, SCREEN_HEIGHT - 64, "to restart", 3, 0xFFFF)
end

function setup()
    math.randomseed(get_random_seed())

    if file_exists("highscore.txt") then
        local file = file_open("highscore.txt")
        local contents = file_read_all(file)

        Game.highscore = tonumber(contents)
        file_close(file)
    end
end

function loop()
    if Game.over then
        game_over()
        return
    end

    if Game.started then
        Snake:get_inputs()

        Game.timer = Game.timer + get_delta_time()
        if Game.timer >= Game.speed then
            Snake:move()
            check_collisions()
            Game.timer = 0
            draw()
        end
    else
        title_screen()
    end
    
end