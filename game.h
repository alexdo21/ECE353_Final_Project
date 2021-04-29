/*
 * game.h
 *
 *  Created on: Apr 27, 2021
 *      Author: masonberres
 */

#ifndef GAME_H_
#define GAME_H_

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <math.h>
#include "tiles.h"
#include "levels.h"

typedef struct {
    bool is_collision;
    bool is_brick;
    bool is_bottom;
    int8_t tile_x;
    int8_t tile_y;
    int8_t new_ball_vel_x;
    int8_t new_ball_vel_y;
} collision_t;

/*
 * Extra math functions
 */
extern int min(int val1, int val2);
extern int max(int val1, int val2);
extern int clamp(int val, int min_val, int max_val);
extern bool inRange(int val, int min_val, int max_val);

extern void update_ball_velocity(ball_t *ball, collision_t *collision);

/*
 * Collision detection
 */
extern bool isCollision(uint8_t x);
extern void calcCollision(uint8_t ball_x, uint8_t ball_y, int8_t ball_vel_x, int8_t ball_vel_y, level_t *level, collision_t *collision);

#endif /* GAME_H_ */
