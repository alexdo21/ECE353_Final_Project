/*
 * game.c
 *
 *  Created on: Apr 27, 2021
 *      Author: masonberres
 */

#include <game.h>

/*
 * game.c contains functions useful for determining brick breaker game behavior like
 * collision detection, ball movement, ball velocity calculation, etc...
 */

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
 * Returns true if the coordinate collides with a brick
 */
bool is_brick(uint8_t x, uint8_t block_id) {
    return x % TILE_WIDTH == 0 && block_id;
}

/*
 * Returns true if the coordinate collides with a wall
 */
bool is_wall(uint8_t x) {
    return x == 0 || x == 120;
}

/*
 * Updates the ball's velocity after a collision
 * Also sets the ball's initial velocity
 */
void update_ball_velocity(ball_t *ball, collision_t *collision)
{
    // game start
    if (collision == NULL) {
        // initial ball movement
        ball->ball_vel_x = -1;
        ball->ball_vel_y = -1;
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

/*
 * Updates the ball's position based on its velocity every game 'tick'
 */
void update_ball_position(ball_t *ball) {
    ball->ball_x += ball->ball_vel_x;
    ball->ball_y += ball->ball_vel_y;
}

/*
 * Determines if there was a collision between the ball and paddle
 */
void calcCollision_paddle(ball_t *ball, paddle_t *paddle, collision_t *collision) {
    collision->is_collision = false;
    collision->is_brick = false;
    collision->is_bottom = false;
    // Check ball touching top side of the paddle between the two end coordinates of the paddle
    if(ball->ball_y + 10 == paddle->y && paddle->x <= ball->ball_x && ball->ball_x <= (paddle->x + 10*(paddle->length + 2))) {
        collision->is_collision = true;
        collision->tile_x = ball->ball_x /10;
        collision->tile_y = paddle->y /10;
        collision->new_ball_vel_y = -ball->ball_vel_y;
    }
}

/*
 * Determines if there was a collision between the ball and wall or brick
 * if there was a collision, detects which brick/wall tile the collision was with
 * and which side of the brick/wall the collision was on so the function can also set the new
 * ball velocity by reflecting it on the axis of collision
 */
void calcCollision(uint8_t ball_x, uint8_t ball_y, int8_t ball_vel_x, int8_t ball_vel_y, level_t *level, collision_t *collision) {

    collision->is_collision = false;
    collision->is_brick = false;
    collision->is_bottom = false;

    // Check wall collisions first
    if(is_wall(ball_x)) {
        collision->is_collision = true;
        collision->is_brick = false;
        collision->new_ball_vel_x = -ball_vel_x;
        collision->new_ball_vel_y = ball_vel_y;
        return;
    } else if(is_wall(ball_y)) {
        collision->is_collision = true;
        collision->is_brick = false;
        collision->is_bottom = ball_y == 120; // indicate bottom wall was hit = game lost
        collision->new_ball_vel_x = ball_vel_x;
        collision->new_ball_vel_y = -ball_vel_y;
        return;
    }

    // Check brick collisions next
    // Get tiles the 4 corners of the ball overlaps with
    uint8_t tile_x_tl = (ball_x)/10;
    uint8_t tile_y_tl = (ball_y)/10;

    uint8_t tile_x_bl = (ball_x)/10;
    uint8_t tile_y_bl = (ball_y+TILE_HEIGHT)/10;

    uint8_t tile_x_tr = (ball_x+TILE_WIDTH)/10;
    uint8_t tile_y_tr = (ball_y)/10;

    uint8_t tile_x_br = (ball_x+TILE_WIDTH)/10;
    uint8_t tile_y_br = (ball_y+TILE_HEIGHT)/10;

    // Check if any of those overlapping tiles are bricks
    if(level->level_data[tile_y_tl * 13 + tile_x_tl]) {
        // Collision with tile in upper left corner
        collision->is_collision = true;
        collision->is_brick = true;
        collision->tile_x = tile_x_tl;
        collision->tile_y = tile_y_tl;
        collision->new_ball_vel_x = ball_x % 10 == 9 ? -ball_vel_x : ball_vel_x; // right side collision
        collision->new_ball_vel_y = ball_y % 10 == 9 ? -ball_vel_y : ball_vel_y; // bottom side collision
    } else if(level->level_data[tile_y_bl * 13 + tile_x_bl]) {
        // Collision with tile in lower left corner
        collision->is_collision = true;
        collision->is_brick = true;
        collision->tile_x = tile_x_bl;
        collision->tile_y = tile_y_bl;
        collision->new_ball_vel_x = ball_x % 10 == 9 ? -ball_vel_x : ball_vel_x; // right side collision
        collision->new_ball_vel_y = ball_y % 10 == 1 ? -ball_vel_y : ball_vel_y; // top side collision
    } else if(level->level_data[tile_y_tr * 13 + tile_x_tr]) {
        // Collision with tile in upper right corner
        collision->is_collision = true;
        collision->is_brick = true;
        collision->tile_x = tile_x_tr;
        collision->tile_y = tile_y_tr;
        collision->new_ball_vel_x = ball_x % 10 == 1 ? -ball_vel_x : ball_vel_x; // left side collision
        collision->new_ball_vel_y = ball_y % 10 == 9 ? -ball_vel_y : ball_vel_y; // bottom side collision
    } else if(level->level_data[tile_y_br * 13 + tile_x_br]) {
        // Collision with tile in lower right corner
        collision->is_collision = true;
        collision->is_brick = true;
        collision->tile_x = tile_x_br;
        collision->tile_y = tile_y_br;
        collision->new_ball_vel_x = ball_x % 10 == 1 ? -ball_vel_x : ball_vel_x; // left side collision
        collision->new_ball_vel_y = ball_y % 10 == 1 ? -ball_vel_y : ball_vel_y; // top side collision
    }
}
