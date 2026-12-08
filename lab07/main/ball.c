#include <math.h>
#include <stdint.h>
#include "ball.h"
#include "config.h"

typedef enum {
    BALL_MOVING,
    BALL_PLAYER_SCORED,
    BALL_ENEMY_SCORED
} ball_state_t;




bool ball_player_scored(const ball_t *ball)
{
    return ball->currentState == BALL_PLAYER_SCORED;
}

bool ball_enemy_scored(const ball_t *ball)
{
    return ball->currentState == BALL_ENEMY_SCORED;
}


void ball_init(ball_t *ball)
{
    ball->currentState = BALL_MOVING;
    
    ball->x_pos =LCD_W/2.0f;
    ball->y_pos = LCD_H/2.0f;

    ball->x_velocity = CONFIG_BALL_SPEED *0.6f;
    ball->y_velocity =CONFIG_BALL_SPEED * 0.8f;

}

void ball_tick(ball_t *ball, const paddle_t *player, const paddle_t *enemy)
{

    // Switch for transitions
    switch (ball->currentState) {
        case BALL_MOVING:
            if (ball->y_pos + CONFIG_BALL_RADIUS < 0) {
                ball->currentState = BALL_PLAYER_SCORED;
            } else if (ball->y_pos -CONFIG_BALL_RADIUS >= LCD_H) 
            {
                ball->currentState = BALL_ENEMY_SCORED;
            }
            break;
        
            //game.c will reset these
        case BALL_PLAYER_SCORED:
            break;
        case BALL_ENEMY_SCORED:
            break;
    }


    // Switch for actions
    switch (ball->currentState) {
        //doesnt need to do anything for scoring because the score is already implemented in game.c
        case BALL_PLAYER_SCORED:
        case BALL_ENEMY_SCORED:
            break;

        case BALL_MOVING: {

            uint32_t steps = (uint32_t)(CONFIG_BALL_MAX_SPEED * CONFIG_GAME_TIMER_PERIOD / CONFIG_BALL_RADIUS) + 1;
            float period = CONFIG_GAME_TIMER_PERIOD / steps;
            
            for (uint32_t i = 0; i < steps; i++) {
                float old_x = ball->x_pos;
                float old_y = ball->y_pos;
                ball->x_pos += ball->x_velocity * period;
                ball->y_pos +=ball->y_velocity * period;

                // bounce off the walls
                if (ball->x_pos < CONFIG_BALL_RADIUS) {
                    ball->x_pos = 2 * CONFIG_BALL_RADIUS - ball->x_pos;
                    ball->x_velocity = fabsf(ball->x_velocity);
                } else if (ball->x_pos > LCD_W - 1 - CONFIG_BALL_RADIUS) {
                    ball->x_pos = 2 * (LCD_W - 1 - CONFIG_BALL_RADIUS) - ball->x_pos;
                    ball->x_velocity = -fabsf(ball->x_velocity);
                }

                const paddle_t *paddle;

                if (ball->y_velocity > 0) 
                {
                    paddle = player;
                } else 
                {
                    paddle = enemy;
                }

                float face;
                bool crossed;
                if (paddle->type_user) {
                    face = paddle->y_pos - CONFIG_BALL_RADIUS;
                    crossed = old_y <= face && ball->y_pos >= face;
                } else 
                {
                    face = paddle->y_pos + CONFIG_PADDLE_HEIGHT + CONFIG_BALL_RADIUS;
                    crossed = old_y >= face && ball->y_pos <= face;
                }

                if (crossed) {
                    float fraction = (face - old_y) / (ball->y_pos - old_y);
                    float hit_x = old_x + fraction * (ball->x_pos - old_x);
                    if (hit_x + CONFIG_BALL_RADIUS >= paddle->x_pos &&
                        hit_x - CONFIG_BALL_RADIUS <= paddle->x_pos + CONFIG_PADDLE_WIDTH) {
                        // Normalize the hit from -1 at the left edge to +1 at the right edge.
                        float half_width = CONFIG_PADDLE_WIDTH / 2.0f;
                        float offset = (hit_x - (paddle->x_pos + half_width)) / half_width;
                        offset = fmaxf(-1.0f, fminf(1.0f, offset));
                        float speed = CONFIG_BALL_SPEED + fabsf(offset) *
                                      (CONFIG_BALL_MAX_SPEED - CONFIG_BALL_SPEED);
                        float horizontal = 0.8f * offset;
                        ball->x_pos = hit_x;
                        ball->y_pos = face;
                        ball->x_velocity = speed * horizontal;
                        ball->y_velocity = copysignf(speed * sqrtf(1.0f - horizontal * horizontal),
                                                     -ball->y_velocity);
                    }
                }

                if (ball->y_pos + CONFIG_BALL_RADIUS < 0) {
                    break;
                } else if (ball->y_pos - CONFIG_BALL_RADIUS >= LCD_H) {
                    break;
                }
            }
            break;
        }
    }

    


    if (ball->currentState == BALL_MOVING)
        lcd_fillCircle((coord_t)ball->x_pos, (coord_t)ball->y_pos, CONFIG_BALL_RADIUS, CONFIG_COLOR_BALL);
}
