#include <stdio.h>
#include <inttypes.h>
#include "game.h"
#include "ball.h"
#include "paddle.h"
#include "config.h"









static paddle_t player, enemy;
static ball_t ball;
static uint32_t player_score, enemy_score;

void game_init(void)
{
    paddle_init(&player, true);
    paddle_init(&enemy, false);
    ball_init(&ball);
    
    player_score = 0;
    enemy_score = 0;
}

// Update the objects and check for a point, like lab06 game_tick.
void game_tick(void)
{
    if (ball_player_scored(&ball)) {
        player_score++;
        ball_init(&ball);
    } else if (ball_enemy_scored(&ball)) {
        enemy_score++;
        ball_init(&ball);
    }

    paddle_tick(&player, (coord_t)ball.x_pos);
    paddle_tick(&enemy, (coord_t)ball.x_pos);
    ball_tick(&ball, &player, &enemy);

    char score[48];
    snprintf(score, sizeof(score), "Player: %" PRIu32 "  Opponent: %" PRIu32,
        player_score, enemy_score);
    lcd_drawString(4, 2, score, CONFIG_COLOR_STATUS);
}
