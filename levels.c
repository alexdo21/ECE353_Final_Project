/*
 * levels.c
 *
 *  Created on: Apr 26, 2021
 *      Author: masonberres
 */

#include "levels.h"

/* Empty level template
0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,

// Block types layout
0,0,0,0,0,0,0,0,0,0,0,0,0,
0,1,1,0,2,2,0,3,3,0,4,4,0,
0,1,1,0,2,2,0,3,3,0,4,4,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,
0,5,0,6,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,
*/

/*
 * A brick breaker level is represented as a 13x13 grid of tiles that represent the different brick types
 * Each index in the grid represents the brick id of a certain tile
 *
 * The levels are volatile and the original tile information is overwritten as the level is played
 * A device reset is required to replay any level after it is started
 *
 * 0 = air/background tile - this tile has no collision and no appearance other than the default color palette for the level
 * 1 = basic solid brick   - this tile is the basic brick in the game, it has medium durability and no special abilities when broken
 * 2 = decorated solid brick - this tile is similar to the basic brick, except with fancier appearance
 * 3 = reinforced solid brick - this tile is similar to the basic brick, except reinforced with higher durability
 * 4 = fence brick - this tile has a wire fence appearance and low durability
 * 5 = explosive barrel - this tile appears as a wooden barrel and explodes upon contact, breaking blocks around it
 * 6 = gold coin - this tile appears as a gold coin that is collected upon contact, unlike other blocks it doesn't affect the trajectory of the ball when hit

 */
/*
 * Tile map for level 0 (tutorial)
 */
uint8_t level0_data[LEVEL_SIZE] = {
   0,0,0,0,0,0,0,0,0,0,0,0,0,
   0,0,0,0,0,0,0,0,0,0,0,0,0,
   0,0,0,0,0,0,0,0,0,0,0,0,0,
   0,0,0,0,1,3,3,3,1,0,0,0,0,
   0,0,0,0,2,6,5,6,2,0,0,0,0,
   0,0,0,0,1,3,3,3,1,0,0,0,0,
   0,0,0,0,0,0,0,0,0,0,0,0,0,
   0,0,0,0,0,0,0,0,0,0,0,0,0,
   0,0,0,0,0,0,0,0,0,0,0,0,0,
   0,0,0,0,0,0,0,0,0,0,0,0,0,
   0,0,0,0,0,0,0,0,0,0,0,0,0,
   0,0,0,0,0,0,0,0,0,0,0,0,0,
   0,0,0,0,0,0,0,0,0,0,0,0,0,
};

/*
 * Tile map for level 1
 */
uint8_t level1_data[LEVEL_SIZE] = {
   0,0,0,0,0,0,0,0,0,0,0,0,0,
   0,1,1,0,2,2,0,3,3,0,4,4,0,
   0,1,1,0,2,2,0,3,3,0,4,4,0,
   0,0,0,0,0,0,0,0,0,0,0,0,0,
   0,5,0,6,0,0,0,0,0,0,0,0,0,
   0,0,0,0,0,0,0,0,0,0,0,0,0,
   0,0,0,0,0,0,0,0,0,0,0,0,0,
   0,0,0,0,0,0,0,0,0,0,0,0,0,
   0,0,0,0,0,0,0,0,0,0,0,0,0,
   0,0,0,0,0,0,0,0,0,0,0,0,0,
   0,0,0,0,0,0,0,0,0,0,0,0,0,
   0,0,0,0,0,0,0,0,0,0,0,0,0,
   0,0,0,0,0,0,0,0,0,0,0,0,0,
};

/*
 * Tile map for level 2
 */
uint8_t level2_data[LEVEL_SIZE] = {
   0,0,0,0,0,0,0,0,0,0,0,0,0,
   0,1,1,0,2,2,0,3,3,0,4,4,0,
   0,1,1,0,2,2,0,3,3,0,4,4,0,
   0,0,0,0,0,0,0,0,0,0,0,0,0,
   0,5,0,6,0,0,0,0,0,0,0,0,0,
   0,0,0,0,0,0,0,0,0,0,0,0,0,
   0,0,0,0,0,0,0,0,0,0,0,0,0,
   0,0,0,0,0,0,0,0,0,0,0,0,0,
   0,0,0,0,0,0,0,0,0,0,0,0,0,
   0,0,0,0,0,0,0,0,0,0,0,0,0,
   0,0,0,0,0,0,0,0,0,0,0,0,0,
   0,0,0,0,0,0,0,0,0,0,0,0,0,
   0,0,0,0,0,0,0,0,0,0,0,0,0,
};

/*
 * Tile map for level 3
 */
uint8_t level3_data[LEVEL_SIZE] = {
   0,0,0,0,0,0,0,0,0,0,0,0,0,
   0,1,1,0,2,2,0,3,3,0,4,4,0,
   0,1,1,0,2,2,0,3,3,0,4,4,0,
   0,0,0,0,0,0,0,0,0,0,0,0,0,
   0,5,0,6,0,0,0,0,0,0,0,0,0,
   0,0,0,0,0,0,0,0,0,0,0,0,0,
   0,0,0,0,0,0,0,0,0,0,0,0,0,
   0,0,0,0,0,0,0,0,0,0,0,0,0,
   0,0,0,0,0,0,0,0,0,0,0,0,0,
   0,0,0,0,0,0,0,0,0,0,0,0,0,
   0,0,0,0,0,0,0,0,0,0,0,0,0,
   0,0,0,0,0,0,0,0,0,0,0,0,0,
   0,0,0,0,0,0,0,0,0,0,0,0,0,
};

live_tile_t live_level_data[LEVEL_SIZE];


/*
 * The game consists of 4 levels of increasing difficulty and different color styles
 * The first level is a basic tutorial level for demonstration purposes
 */
const level_t levels[] = {
    {
        .level_data = &level0_data[0],
        .brick_count = 15,
        .level_name = "TUTORIAL",
        .default_colors = &red_palette,
        .custom_colors = {NULL, NULL, NULL, NULL, &metal_palette, &wood_palette, &coin_palette}
    },
    {
        .level_data = &level1_data[0],
        .brick_count = 18,
        .level_name = "EASY",
        .default_colors = &blue_palette,
        .custom_colors = {NULL, NULL, NULL, NULL, &metal_palette, &wood_palette, &coin_palette}
    },
    {
        .level_data = &level2_data[0],
        .brick_count = 18,
        .level_name = "MEDIUM",
        .default_colors = &purple_palette,
        .custom_colors = {NULL, NULL, NULL, NULL, &metal_palette, &wood_palette, &coin_palette}
    },
    {
        .level_data = &level3_data[0],
        .brick_count = 18,
        .level_name = "HARD",
        .default_colors = &orange_palette,
        .custom_colors = {NULL, NULL, NULL, NULL, &metal_palette, &wood_palette, &metal_palette}
    }
};


/*
 * Copies the static tile data for the level into a live level array so the game can track which blocks are broken
 */
void level_live_copy(level_t *level, live_level_t *live_level) {
    int i;
    live_level->bricks_remaining = level->brick_count;
    live_level->tile_state = &live_level_data;
    for(i = 0; i < LEVEL_SIZE; i++) {
        live_tile_t live_tile;
        tile_live_copy(&(bricks[level->level_data[i]]), &live_level_data[i]);
    }
}
