/*
 * color_palettes.c
 *
 *  Created on: Apr 27, 2021
 *      Author: masonberres
 */

#include "color_palettes.h"

/*
 * Color palettes enable efficiently drawing in full RGB565 instead of basic single bit depth bitmaps
 * Color palettes are applied to a bitmap during the drawing process
 *
 * Color palettes are a more memory efficient way to store color information instead
 * of storing it directly in the bitmap pixels, since colors can be reused
 * in bitmap = 200 bytes/tile , in color palette = 100 bytes/tile (+ further savings if repeating tiles of different colors)
 * All colors are in the RGB565 format
 */

/*
 * Color palette for wood objects with metal highlights (screws, reinforcement, etc...)
 */
const ColorPalette wood_palette = {
    .bg_color = 0x0000,
    .accent_color = 0x8A22,
    .primary_color = 0xCB60,
    .highlight_color = 0x8C71,
    .reflection_color = 0xFFFF
};

/*
 * Color palette for metal objects so they appear like steel with bright reflections
 */
const ColorPalette metal_palette = {
    .bg_color = 0x0000,
    .accent_color = 0x7BEF,
    .primary_color = 0xAD55,
    .highlight_color = 0x8C71,
    .reflection_color = 0xFFFF
};

/*
 * Color palette for gold coins
 */
const ColorPalette coin_palette = {
    .bg_color = 0x0000,
    .accent_color = 0xFFFF,
    .primary_color = 0xDDA0,
    .highlight_color = 0xFFE0,
    .reflection_color = 0xFFFF
};

/*
 * Color palette for explosion
 */
const ColorPalette explosion_palette = {
    .bg_color = 0xE160,
    .accent_color = 0xFB60,
    .primary_color = 0xFFE0,
    .highlight_color = 0xFE28,
    .reflection_color = 0xFFFF
};

/*
 * Color palette for levels with a red theme
 */
const ColorPalette red_palette = {
    .bg_color = 0x0000,
    .accent_color = 0xA000,
    .primary_color = 0xF800,
    .highlight_color = 0xFCD3,
    .reflection_color = 0xFFFF
};

/*
 * Color palette for levels with a blue theme
 */
const ColorPalette blue_palette = {
    .bg_color = 0xC75F,
    .accent_color = 0x0010,
    .primary_color = 0x001F,
    .highlight_color = 0x7BDF,
    .reflection_color = 0xFFFF
};

/*
 * Color palette for levels with a purple theme
 */
const ColorPalette purple_palette = {
    .bg_color = 0x1807,
    .accent_color = 0x580C,
    .primary_color = 0xE01C,
    .highlight_color = 0xDC1F,
    .reflection_color = 0xFFFF
};

/*
 * Color palette for levels with an orange theme
 */
const ColorPalette orange_palette = {
    .bg_color = 0xE160,
    .accent_color = 0xA9A0,
    .primary_color = 0xFC00,
    .highlight_color = 0xFA60,
    .reflection_color = 0xB1A0
};
