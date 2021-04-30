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

/*
 * Represents a potential collision between the ball and another object in the level
 */
typedef struct {
    bool is_collision; // true if result is a collision
    bool is_brick;     // true if collision was with a brick (only valid if is_collision = true), false if collision with a wall
    bool is_bottom;    // true if collision was with bottom wall (only valid if is_collision = true and is_brick = false)
    int8_t tile_x;     // tile x coordinate the collision occurred at
    int8_t tile_y;     // tile y coordinate the collision occurred at
    int8_t new_ball_vel_x; // new ball x velocity after collision
    int8_t new_ball_vel_y; // new ball y velocity after collision
} collision_t;

/*
 * Extra math functions
 */
extern int min(int val1, int val2);
extern int max(int val1, int val2);
extern int clamp(int val, int min_val, int max_val);
extern bool inRange(int val, int min_val, int max_val);

extern void update_ball_position(ball_t *ball);
extern void update_ball_velocity(ball_t *ball, collision_t *collision);

/*
 * Collision detection
 */
extern void calcCollision_paddle(ball_t *ball, paddle_t *paddle, collision_t *collision);
extern void calcCollision(uint8_t ball_x, uint8_t ball_y, int8_t ball_vel_x, int8_t ball_vel_y, level_t *level, collision_t *collision);

#endif /* GAME_H_ */
