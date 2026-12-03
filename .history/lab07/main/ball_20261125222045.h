#ifndef BALL_H_
#define BALL_H_

#include "paddle.h"

typedef enum {
    BALL_MOVING,
    BALL_PLAYER_SCORED,
    BALL_ENEMY_SCORED
} ball_state_t;

typedef struct {
    ball_state_t currentState;
    float x_pos, y_pos;
    float x_velocity, y_velocity;
} ball_t;

void ball_init(ball_t *ball);
void ball_tick(ball_t *ball, const paddle_t *player, const paddle_t *enemy);

#endif // BALL_H_
