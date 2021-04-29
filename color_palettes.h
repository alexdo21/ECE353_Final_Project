/*
 * color_palettes.h
 *
 *  Created on: Apr 27, 2021
 *      Author: masonberres
 */

#ifndef COLOR_PALETTES_H_
#define COLOR_PALETTES_H_

#include <stdint.h>

typedef struct {
    uint16_t bg_color;
    uint16_t accent_color;
    uint16_t primary_color;
    uint16_t highlight_color;
    uint16_t reflection_color;
} ColorPalette;

extern const ColorPalette wood_palette;
extern const ColorPalette metal_palette;
extern const ColorPalette coin_palette;
extern const ColorPalette red_palette;
extern const ColorPalette blue_palette;
extern const ColorPalette purple_palette;
extern const ColorPalette orange_palette;
extern const ColorPalette explosion_palette;

#endif /* COLOR_PALETTES_H_ */
