local bird = {
    x = SCREEN_WIDTH / 2,
    y = SCREEN_HEIGHT / 2,
    velocity = 0,
    jump_strength = 7,
    rotation = 0,
    min_angle = -25,
    max_angle = 70,
    rotation_speed = 25
}

local bird_sprites = {
    load_sprite("bird_0.bmp"),
    load_sprite("bird_1.bmp"),
    load_sprite("bird_2.bmp")
}
local bird_animation_timer = 0
local bird_animation_speed = 0.1
local bird_animation_frame = 1

local gravity = 0.6
local max_fall_speed = 15

local pipe_template = {
    x = 0,
    y = 0,
    body_height = 0,
    body_y = 0,
    mask_height = 0
}
local pipes = {}
local pipe_speed = 3
local pipe_timer = 0
local pipe_spawn_rate = 1.5
local min_pipe_y = 16
local max_pipe_y = SCREEN_HEIGHT - 128
local pipe_head_sprite = load_sprite("pipe_head.bmp")
local pipe_head_width_half = 24 --Half the width of the pipe head
local pipe_head_height_half = 16 --Half the height of the pipe head
local pipe_body_sprite = load_sprite("pipe_body.bmp")
local pipe_body_width = 44

local bird_mask = {
    x = bird.x - 17,
    y = 0,
    width = 34,
    height = 22
}

local main_menu = true
local game_started = false
local is_game_over = false
local score = 0
local highscore = 0

local score_colliders = {}
local score_collider_template = {
    x = 0,
    y = 0
}
local score_collider_height = 80

function setup()
    if file_exists("highscore.txt") then
        local highscore_file = file_open("highscore.txt")
        local highscore_import = tonumber(file_read_all(highscore_file))
        if highscore_import ~= nil then
            highscore = highscore_import
        end
        file_close(highscore_file)
    end

    math.randomseed(get_random_seed())
end

function loop()
    if not game_started and is_button_pressed(BUTTON_A) then
        restart()
        main_menu = false
        game_started = true
    end

    if game_started then
        bird_jump()
        rotate_bird()
        spawn_pipes()
        move_pipes()
        check_collisions()
    end
    
    if not main_menu then
        apply_bird_velocity()
    end

    animate_bird()
    
    draw()
end

function bird_jump()
    if is_button_pressed(BUTTON_A) then
        bird.velocity = -bird.jump_strength
        sound_play("bird.wav", 0.5)
    end
end

function apply_bird_velocity()
    bird.velocity = bird.velocity + gravity
    if bird.velocity > max_fall_speed then
        bird.velocity = max_fall_speed
    end

    bird.y = bird.y + bird.velocity
end

function rotate_bird()
    bird.rotation = math.max(bird.min_angle, math.min(bird.max_angle, bird.velocity * bird.rotation_speed))
end

function animate_bird()
    bird_animation_timer = bird_animation_timer + get_delta_time()
    if bird_animation_timer >= bird_animation_speed then
        bird_animation_frame = bird_animation_frame + 1
        if bird_animation_frame > #bird_sprites then
            bird_animation_frame = 1
        end

        bird_animation_timer = 0
    end
end

function draw()
    draw_fill_screen(0x8F9F)
    draw_pipes()
    draw_sprite(bird.x, bird.y, bird_sprites[bird_animation_frame], 2, 2, bird.rotation, 0xFFFF)
    
    if game_started then
        draw_text(144, 24, tostring(score), 4, 0xFFFF)
    else
        if is_game_over then
            draw_text(58, 32, "Game Over", 4, 0xF800)
            draw_text(112, 96, "Score: " .. score, 2, 0xFFFF)
            draw_text(92, 128, "Highscore: " .. highscore, 2, 0xFFFF)
            draw_text(32, 192, "Press A to start again", 2, 0xF800)
        else
            draw_text(29, 32, "Flappy Bird", 4, 0xFFFF)
            draw_text(64, 160, "Press A to start", 2, 0xFFFF)
            draw_text(92, 216, "Highscore: " .. highscore, 2, 0xFFFF)
        end
    end
end

function spawn_pipes()
    pipe_timer = pipe_timer + get_delta_time()
    if pipe_timer >= pipe_spawn_rate then
        local top = copy_table(pipe_template)
        local bottom = copy_table(pipe_template)

        top.x = SCREEN_WIDTH + pipe_head_width_half
        top.y = math.random(min_pipe_y, max_pipe_y)
        top.body_height = top.y - pipe_head_height_half
        top.body_y = math.floor(top.body_height / 2)
        top.mask_height = (pipe_head_height_half * 2) + top.body_height
        bottom.x = SCREEN_WIDTH + pipe_head_width_half
        bottom.y = top.y + 112
        bottom.body_height = SCREEN_HEIGHT - bottom.y - pipe_head_height_half
        bottom.body_y = bottom.y + pipe_head_height_half + math.floor(bottom.body_height / 2)
        bottom.mask_height = (pipe_head_height_half * 2) + bottom.body_height

        local score_collider = copy_table(score_collider_template)
        score_collider.x = top.x
        score_collider.y = top.y + pipe_head_height_half

        table.insert(pipes, top)
        table.insert(pipes, bottom)
        table.insert(score_colliders, score_collider)

        pipe_timer = 0
    end
end

function move_pipes()
    local pipe_out_of_bounds = false
    local sc_out_of_bounds = false

    for i, v in ipairs(pipes) do
        v.x = v.x - pipe_speed

        if v.x < -pipe_head_width_half then
            pipe_out_of_bounds = true
        end
    end

    for i, v in ipairs(score_colliders) do
        v.x = v.x - pipe_speed
        
        if v.x < -pipe_head_width_half then
            sc_out_of_bounds = true
        end
    end

    if pipe_out_of_bounds then
        table.remove(pipes, 1)
        table.remove(pipes, 1)
    end

    if sc_out_of_bounds then
        table.remove(score_colliders, 1)
    end
end

function draw_pipes()
    for i, v in ipairs(pipes) do
        local y_scale = 2
        if i % 2 == 0 then
            y_scale = y_scale * -1
        end
        
        draw_sprite(v.x, v.body_y, pipe_body_sprite, 2, v.body_height, 0, 0xFFFF)
        draw_sprite(v.x, v.y, pipe_head_sprite, 2, y_scale, 0, 0xFFFF)
    end
end

function check_collisions()
    local pipe_collision = false
    local score_collision = false
    bird_mask.y = bird.y - 11

    for i, v in ipairs(pipes) do
        local pipe_mask_x = v.x - pipe_head_width_half + 4
        local pipe_mask_y = 0
        if v.body_y < v.y then
            pipe_mask_y = v.body_y - math.floor(v.body_height / 2)
        else
            pipe_mask_y = v.y - pipe_head_height_half
        end

        if aabb(bird_mask.x, bird_mask.y, bird_mask.width, bird_mask.height, pipe_mask_x, pipe_mask_y, pipe_body_width - 2, v.mask_height) then
            pipe_collision = true
            break
        end
    end

    for i, v in ipairs(score_colliders) do
        if aabb(bird_mask.x, bird_mask.y, bird_mask.width, bird_mask.height, v.x, v.y, 1, score_collider_height) then
            score_collision = true
            break
        end
    end

    if not pipe_collision then
        if bird.y < 0 or bird.y > SCREEN_HEIGHT then
            pipe_collision = true
        end
    end

    if score_collision then
        score = score + 1
        table.remove(score_colliders, 1)
        sound_play("score.wav", 0.5)
    end

    if pipe_collision then
        game_over()
    end
end

function aabb(ax, ay, aw, ah, bx, by, bw, bh)
    return ax < bx + bw
        and ax + aw > bx
        and ay < by + bh
        and ay + ah > by
end

function game_over()
    sound_play("hit.wav", 0.5)
    sound_play("death.wav", 0.5)
    game_started = false
    is_game_over = true
    -- if score > highscore then
    --     highscore = score
    --     if file_exists("highscore.txt") then
    --         file_remove("highscore.txt")
    --     end
    --     local highscore_file = file_open("highscore.txt", FILE_WRITE)
    --     file_write(highscore_file, tostring(highscore))
    --     file_close(highscore_file)
    -- end
end

function restart()
    pipes = {}
    score_colliders = {}
    bird.y = SCREEN_HEIGHT / 2
    score = 0
    is_game_over = false
end

function copy_table(original)
    local copy = {}
    for k, v in pairs(original) do
        copy[k] = v
    end
    return copy
end