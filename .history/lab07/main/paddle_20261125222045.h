#ifndef PADDLE_H_
#define PADDLE_H_

#include <stdbool.h>
#include "lcd.h"

// Keep each paddle's position in its own structure, like lab06 missiles.
typedef struct {
    bool type_user;
    float x_pos;
    coord_t y_pos;
} paddle_t;

void paddle_init(paddle_t *paddle, bool type_user);
void paddle_tick(paddle_t *paddle, coord_t ball_x);

#endif // PADDLE_H_
