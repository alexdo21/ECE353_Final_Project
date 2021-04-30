/*
 * tiles.h
 *
 *  Created on: Apr 26, 2021
 *      Author: masonberres
 */

#ifndef TILES_H_
#define TILES_H_

#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

#define TILE_WIDTH  10
#define TILE_HEIGHT 10

typedef uint8_t image_t[TILE_HEIGHT][TILE_WIDTH];
typedef uint8_t big_image_t[TILE_HEIGHT*3][TILE_WIDTH*3];

/*
 * Represents a powerup applied to a tile when broken
 */
typedef enum {
    NONE,
    COIN,
    TNT
} Powerup;

/*
 * Represents a static tile used to determine level design and game behavior
 */
typedef struct {
    image_t *img;           // tile standard bitmap
    image_t *img_damaged;   // optional tile damaged bitmap (NULL if not used)
    bool collision_enabled; // true if tile affects the ball trajectory when hit
    bool damaged;           // true if tile is in the damaged state (always false for static tile)
    uint8_t durability;     // number of hits the tile can take before breaking
    uint8_t value;          // (unimplemented) number of points gained for breaking the tile
    Powerup powerup;        // optional powerup applied when tile is broken
    uint8_t sfx_index;      // index into sound effect list for when tile is hit
} tile_t;

/*
 * Represents a live tile used in gameplay
 */
typedef struct {
    const tile_t *base_tile; // pointer to original static tile
    bool damaged;            // true if tile is currently damaged
    uint8_t durability;      // number of hitpoints remaining for the tile
} live_tile_t;

/*
 * Represents a paddle object
 */
typedef struct {
    image_t *img_body;  // bitmap for paddle body
    image_t *img_end;   // bitmap for paddle left end (mirrored for right end)
    uint8_t x;          // current x screen position for the paddle
    uint8_t y;          // current y screen position for the paddle
    uint8_t length;     // current length of the paddle body in tiles
    int8_t velocity;    // current velocity of the paddle (x direction)
} paddle_t;

/*
 * Represents a ball
 */
typedef struct {
    image_t *img;       // bitmap for ball
    uint8_t ball_x;     // ball's current x screen coordinate
    uint8_t ball_y;     // ball's current y screen coordinate
    int8_t ball_vel_x; // ball's current x velocity
    int8_t ball_vel_y; // ball's current y velocity
} ball_t;

extern const uint8_t small_explosion[10][10];
extern const uint8_t big_explosion[30][30];
extern const tile_t bricks[];
extern const paddle_t paddles[];
extern const ball_t balls[];

extern void tile_live_copy(const tile_t *tile, live_tile_t *live_tile);

#endif /* TILES_H_ */
