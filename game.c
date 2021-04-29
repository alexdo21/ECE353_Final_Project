/*
 * game.c
 *
 *  Created on: Apr 27, 2021
 *      Author: masonberres
 */

#include <game.h>

/*
 * Returns the minimum of two integers
 */
int min(int val1, int val2) {
    return (val1 > val2 ) ? val2 : val1;
}

/*
 * Returns the maximum of two integers
 */
int max(int val1, int val2) {
    return (val1 > val2 ) ? val1 : val2;
}

/*
 * Clamps the input value to a minimum and maximum range (inclusive)
 */
int clamp(int val, int min_val, int max_val) {
    return max(min_val, min(val, max_val));
}

/*
 * Returns whether or not a value is in the specified range (inclusive)
 */
bool inRange(int val, int min_val, int max_val) {
    return min_val <= val && val <= max_val;
}

/*
 * Returns true if a tile boundary collision occurred at the input screen coordinate
 */
bool is_brick(uint8_t x, uint8_t block_id) {
    return x % TILE_WIDTH == 0 && block_id;
}

bool is_wall(uint8_t x) {
    return x == 0 || x == 130;
}

void update_ball_velocity(ball_t *ball, collision_t *collision)
{
    // game start
    if (collision == NULL) {
        // initial ball movement
        ball->ball_vel_x = 10;
        ball->ball_vel_y = 10;
    }
    // brick
    else if (collision->is_brick) {
        // TODO adjust ball velocity when brick collision
        ball->ball_vel_x = collision->new_ball_vel_x;
        ball->ball_vel_y = collision->new_ball_vel_y;
    }
    // wall
    else {
        // TODO adjust ball velocity when wall collision
        ball->ball_vel_x = collision->new_ball_vel_x;
        ball->ball_vel_y = collision->new_ball_vel_y;
    }
}

void calcCollision(uint8_t ball_x, uint8_t ball_y, int8_t ball_vel_x, int8_t ball_vel_y, level_t *level, collision_t *collision) {

    collision->is_collision = false;
    collision->is_brick = false;
    collision->is_bottom = false;

    if(ball_vel_x < 0) {
        // Check left side
        int8_t tile_x = (int8_t)(ball_x/10.0) - 1;
        int8_t tile_y = roundf(ball_y/10.0);

        if(is_wall(ball_x) || is_brick(ball_x, level->level_data[tile_y * 13 + tile_x])) {
            collision->is_collision = true;
            collision->is_brick = !is_wall(ball_x);
            collision->tile_x = tile_x;
            collision->tile_y = tile_y;
            collision->new_ball_vel_x = -ball_vel_x;
            collision->new_ball_vel_y = ball_vel_y;
        }
    } else {
        // Check right side
        int8_t tile_x = (ball_x+TILE_WIDTH)/10.0;
        int8_t tile_y = roundf(ball_y/10.0);

        if(is_wall(ball_x) || is_brick(ball_x, level->level_data[tile_y * 13 + tile_x])) {
            collision->is_collision = true;
            collision->is_brick = !is_wall(ball_x);
            collision->tile_x = tile_x;
            collision->tile_y = tile_y;
            collision->new_ball_vel_x = -ball_vel_x;
            collision->new_ball_vel_y = ball_vel_y;
        }
    }

    if (ball_vel_y < 0) {
        // Check top side
        int8_t tile_x = roundf(ball_x/10.0);
        int8_t tile_y = (int8_t)(ball_y/10.0) - 1;

        if(is_wall(ball_y) || is_brick(ball_y, level->level_data[tile_y * 13 + tile_x])) {
            collision->is_collision = true;
            collision->is_brick = !is_wall(ball_y);
            collision->tile_x = tile_x;
            collision->tile_y = tile_y;
            collision->new_ball_vel_x = ball_vel_x;
            collision->new_ball_vel_y = -ball_vel_y;
        }
    } else {
        // Check bottom side
        int8_t tile_x = roundf(ball_x/10.0);
        int8_t tile_y = (ball_y+TILE_HEIGHT)/10.0;

        if(is_wall(ball_y) || is_brick(ball_y, level->level_data[tile_y * 13 + tile_x])) {
            bool wall = is_wall(ball_y);
            collision->is_collision = true;
            collision->is_brick = !wall;
            collision->is_bottom = wall; // indicate bottom wall was hit = game lost
            collision->tile_x = tile_x;
            collision->tile_y = tile_y;
            collision->new_ball_vel_x = ball_vel_x;
            collision->new_ball_vel_y = -ball_vel_y;
        }
    }

    /*if(ball_vel_x > 0 && ball_vel_y > 0) {
        if(isCollision(ball_x+TILE_WIDTH)) {         // right side collision
            collision->is_collision = true;
            collision->tile_x = (ball_x+TILE_WIDTH)/10.0;
            collision->tile_y = roundf(ball_y/10.0);
            collision->new_ball_vel_x = -ball_vel_x;
            collision->new_ball_vel_y = ball_vel_y;
        } else if(isCollision(ball_y+TILE_HEIGHT)) { // bottom side collision
            collision->is_collision = true;
            collision->tile_x = roundf(ball_x/10.0);
            collision->tile_y = (ball_y+TILE_HEIGHT)/10.0;
            collision->new_ball_vel_x = ball_vel_x;
            collision->new_ball_vel_y = -ball_vel_y;
        }
    } else if(ball_vel_x > 0 && ball_vel_y < 0) {
        if(isCollision(ball_x+TILE_WIDTH)) {         // right side collision
            collision->is_collision = true;
            collision->tile_x = (ball_x+TILE_WIDTH)/10.0;
            collision->tile_y = roundf(ball_y/10.0);
            collision->new_ball_vel_x = -ball_vel_x;
            collision->new_ball_vel_y = ball_vel_y;
        } else if(isCollision(ball_y)) {  // top side collision
            collision->is_collision = true;
            collision->tile_x = roundf(ball_x/10.0);
            collision->tile_y = (int8_t)(ball_y/10.0) - 1;
            collision->new_ball_vel_x = ball_vel_x;
            collision->new_ball_vel_y = -ball_vel_y;
        }
    } else if(ball_vel_x < 0 && ball_vel_y < 0) {
        if(isCollision(ball_x)) {  // left side collision
            collision->is_collision = true;
            collision->tile_x = (int8_t)(ball_x/10.0) - 1;
            collision->tile_y = roundf(ball_y/10.0);
            collision->new_ball_vel_x = -ball_vel_x;
            collision->new_ball_vel_y = ball_vel_y;
        } else if(isCollision(ball_y)) {  // top side collision
            collision->is_collision = true;
            collision->tile_x = roundf(ball_x/10.0);
            collision->tile_y = (int8_t)(ball_y/10.0) - 1;
            collision->new_ball_vel_x = ball_vel_x;
            collision->new_ball_vel_y = -ball_vel_y;
        }
    } else if(ball_vel_x < 0 && ball_vel_y > 0) {
        if(isCollision(ball_x)) {  // left side collision
            collision->is_collision = true;
            collision->tile_x = (int8_t)(ball_x/10.0) - 1;
            collision->tile_y = roundf(ball_y/10.0);
            collision->new_ball_vel_x = -ball_vel_x;
            collision->new_ball_vel_y = ball_vel_y;
        } else if(isCollision(ball_y+TILE_HEIGHT)) { // bottom side collision
            collision->is_collision = true;
            collision->tile_x = roundf(ball_x/10.0);
            collision->tile_y = (ball_y+TILE_HEIGHT)/10.0;
            collision->new_ball_vel_x = ball_vel_x;
            collision->new_ball_vel_y = -ball_vel_y;
        }
    }

    // Actually check level to see if collision occurred with either the wall or a brick, override collision as false if neither actually occur
    if(collision->is_collision && inRange(collision->tile_x, 0, 12) && inRange(collision->tile_y, 0, 12) && level->level_data[collision->tile_y * 13 + collision->tile_x] == 0) {
        collision->is_collision = false;
    }*/
}
