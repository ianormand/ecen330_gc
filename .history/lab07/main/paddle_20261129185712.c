#include "paddle.h"
#include "joy.h"
#include "config.h"





void paddle_init(paddle_t *paddle, bool type_user)
{
    paddle->type_user = type_user;
    paddle->x_pos = (LCD_W - CONFIG_PADDLE_WIDTH) / 2.0f;

    if (paddle->type_user)
    {
        paddle->y_pos = LCD_H - CONFIG_PADDLE_HEIGHT - CONFIG_PADDLE_MARGIN;
    } else {
        paddle->y_pos = CONFIG_PADDLE_MARGIN;
    }
}

// Update the paddle and draw it into the frame buffer.
void paddle_tick(paddle_t *paddle, coord_t ball_x)
{
    if (paddle->type_user) {
        int32_t dx, dy;
        joy_get_displacement(&dx, &dy);
        // ignores small movements frmo the joystick
        if (dx > JOY_MAX_DISP / 10 || dx < -JOY_MAX_DISP / 10) {
            if (dx > JOY_MAX_DISP) dx = JOY_MAX_DISP;
            if (dx < -JOY_MAX_DISP) dx = -JOY_MAX_DISP;
            paddle->x_pos += (float)dx / JOY_MAX_DISP *
                CONFIG_PLAYER_SPEED * CONFIG_GAME_TIMER_PERIOD;
        }
    } else { // its the enemy paddle
        float difference = ball_x -
            (paddle->x_pos + CONFIG_PADDLE_WIDTH / 2.0f);
        float step = CONFIG_ENEMY_SPEED * CONFIG_GAME_TIMER_PERIOD;
        if (difference > step) {
            difference = step;
        }
        if (difference < -step){
            difference = -step;
        }
        paddle->x_pos += difference;
    }



    //make sure paddles dont go off screen
    if (paddle->x_pos < 0){
        paddle->x_pos = 0;
    } 
    if (paddle->x_pos > LCD_W - CONFIG_PADDLE_WIDTH)
    {        
        paddle->x_pos = LCD_W - CONFIG_PADDLE_WIDTH;
    }
    if (paddle->type_user) {
        lcd_fillRect((coord_t)paddle->x_pos, paddle->y_pos, CONFIG_PADDLE_WIDTH, CONFIG_PADDLE_HEIGHT, CONFIG_COLOR_PLAYER);
    } else {
        lcd_fillRect((coord_t)paddle->x_pos, paddle->y_pos, CONFIG_PADDLE_WIDTH, CONFIG_PADDLE_HEIGHT, CONFIG_COLOR_ENEMY);
    }
}
