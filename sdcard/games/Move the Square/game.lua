local square = {
    x = SCREEN_WIDTH // 2,
    y = SCREEN_HEIGHT // 2,
    size = 32,
    half_size = 16
}

function loop()
    if is_touching_screen() then
        square.x, square.y = get_touch_xy()
    end

    draw_fill_screen(0xFFFF)
    draw_rectangle(square.x - square.half_size, square.y - square.half_size, square.size, square.size, 0xF800)
end