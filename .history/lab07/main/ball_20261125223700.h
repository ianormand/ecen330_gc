#ifndef BALL_H_
#define BALL_H_
#include "paddle.h"




typedef struct {
    int32_t currentState;
    float x_pos, y_pos;
    float x_velocity, y_velocity;
} ball_t;

void ball_init(ball_t *ball);
void ball_tick(ball_t *ball, const paddle_t *player, const paddle_t *enemy);

bool ball_player_scored(const ball_t *ball);
bool ball_enemy_scored(const ball_t *ball);

#endif
