/*
 * font.h
 *
 *  Created on: Apr 28, 2021
 *      Author: masonberres
 */

#ifndef FONT_H_
#define FONT_H_

#include <stdint.h>
#include <string.h>

/*
 * Font character descriptor for font table
 */
typedef struct {
    uint8_t width;  // width of the character in bytes
    uint16_t offset;// offset of character's bitmap in the font bitmap table
} FONT_CHAR_INFO;

FONT_CHAR_INFO char_to_descriptor(char c);

/* Font data for Microsoft Sans Serif 8pt */
extern const uint8_t microsoftSansSerif_8ptBitmaps[];
extern const FONT_CHAR_INFO microsoftSansSerif_8ptDescriptors[];

#endif /* FONT_H_ */
