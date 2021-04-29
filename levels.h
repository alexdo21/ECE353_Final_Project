/*
 * levels.h
 *
 *  Created on: Apr 26, 2021
 *      Author: masonberres
 */

#ifndef LEVELS_H_
#define LEVELS_H_

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <color_palettes.h>
#include <tiles.h>

#define LEVEL_SIZE 169 // 13x13 tiles
#define LEVEL_COUNT 4 // number of levels in the game

/*
 * Represents a static brick breaker level to be played
 * Brick data is overwritten by playing the level!!! Must be reset to replay same level
 */
typedef struct {
    uint8_t *level_data;                  // pointer to 1d array (actually represents a 2d array in row major order) that contains the block data for the level
    const uint8_t brick_count;            // number of bricks in the level that must be broken to win
    const char *level_name;               // human readable name for the level
    const ColorPalette *default_colors;   // default color palette for the level
    const ColorPalette *custom_colors[7]; // override color palette for certain blocks, each array index corresponds to brick id (array index in tile array)
} level_t;

/*
 * Represents a live brick breaker level, used to control gameplay
 */
typedef struct {
    live_tile_t *tile_state;              // holds live tile data for a level (durability remaining, damaged status)
    uint8_t bricks_remaining;             // holds the number of bricks remaining in the level
} live_level_t;

extern const level_t levels[LEVEL_COUNT];

extern void level_live_copy(level_t *level, live_level_t *live_level);

#endif /* LEVELS_H_ */
