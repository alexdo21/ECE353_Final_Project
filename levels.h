/*
 * levels.h
 *
 *  Created on: Apr 26, 2021
 *      Author: masonberres
 */

#ifndef LEVELS_H_
#define LEVELS_H_

#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <color_palettes.h>

typedef struct {
    const uint8_t *level_data;
    const char *level_name;
    const ColorPalette *default_colors;
    const ColorPalette *custom_colors[6];
} level_t;

extern const level_t levels[1];

#endif /* LEVELS_H_ */
