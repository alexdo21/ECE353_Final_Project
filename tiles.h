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

typedef enum {
    NONE,
    COIN,
    TNT
} Powerup;

typedef struct {
    image_t *img;
    image_t *img_damaged;
    bool collision_enabled;
    bool damaged;
    uint8_t durability;
    Powerup powerup;
    //SoundEffect sound_effect;
} tile_t;

typedef struct {
    image_t *img_body;
    image_t *img_end;
} paddle_t;

extern const tile_t bricks[];
extern const paddle_t paddles[];
extern const image_t *balls[];

#endif /* TILES_H_ */
