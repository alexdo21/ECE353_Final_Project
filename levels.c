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
uint8_t level0_data[LEVEL_SIZE] = {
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


const level_t levels[] = {
    {
        .level_data = &level0_data[0],
        .brick_count = 18,
        .level_name = "Level 0 Easy",
        .default_colors = &red_palette,
        .custom_colors = {NULL, NULL, NULL, NULL, &metal_palette, &wood_palette, &coin_palette}
    }
};


/*
 * Copies the static tile data for the level into a live level array so the game can track which blocks are broken
 */
void level_live_copy(level_t *level, live_level_t *live_level) {
    //live_level_t live_level;
    int i;
    live_level->bricks_remaining = level->brick_count;
    live_level->tile_state = &live_level_data;
    for(i = 0; i < LEVEL_SIZE; i++) {
        live_tile_t live_tile;
        tile_live_copy(&(bricks[level->level_data[i]]), &live_level_data[i]);
        //live_level->tile_state[i] = live_tile;
    }
}
