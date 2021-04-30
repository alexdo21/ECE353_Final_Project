/*
 * lcd.c
 *
 *  Created on: Sep 11, 2020
 *      Author: Joe Krachey
 */
/*
 * Mason Berres
 */

#include "lcd.h"


/* ****************************************************************************
 * Used to configure the 5 pins that control the LCD interface on the MKII.
 *
 * CLK and MOSI will be configured as their Primary Module Function
 *
 * CS, C/D, and RST will be configured at output pins
 ******************************************************************************/
void HAL_LCD_PortInit(void)
{
    // ADD CODE 
    
    // LCD_SCK
	LCD_SCK_PORT->SEL0 |= LCD_SCK_PIN;
	LCD_SCK_PORT->SEL1 &= ~LCD_SCK_PIN;

    // LCD_MOSI
	LCD_MOSI_PORT->SEL0 |= LCD_MOSI_PIN;
	LCD_MOSI_PORT->SEL1 &= ~LCD_MOSI_PIN;

    // LCD_CS
	LCD_CS_PORT->DIR |= LCD_CS_PIN;

    // LCD_RST
	LCD_RST_PORT->DIR |= LCD_RST_PIN;

    // LCD_RS
	LCD_DC_PORT->DIR |= LCD_DC_PIN;
}

/* ****************************************************************************
 * Used to configure the eUSCIB Interface as a 3-Wire SPI Interface
 *
 ******************************************************************************/
void HAL_LCD_SpiInit(void)
{
    EUSCI_B0->CTLW0 =  EUSCI_B_CTLW0_SWRST;            // Put eUSCI state machine in reset

    // ADD CODE to define the behavior of the eUSCI_B0 as a SPI interface
    EUSCI_B0->CTLW0 = EUSCI_B_CTLW0_CKPH |
                      EUSCI_B_CTLW0_MSB |
                      EUSCI_B_CTLW0_MST |
                      EUSCI_B_CTLW0_MODE_0 |
                      EUSCI_B_CTLW0_SYNC |
                      EUSCI_B_CTLW0_SSEL__SMCLK |
                      //EUSCI_B_CTLW0_STEM |
                      EUSCI_B_CTLW0_SWRST;

    // ADD CODE to set the SPI Clock to 12MHz.
    //
    // Divide clock speed by 2 (24MHz/2) = 12 MHz
    //fBitClock = fBRCLK/(UCBRx+1).
    EUSCI_B0->BRW = 1;

    EUSCI_B0->CTLW0 &= ~EUSCI_B_CTLW0_SWRST;// Initialize USCI state machine

    // set the chip select low
    // The chip select will be held low forever!  There is only 1 device (LCD) 
    // connected to the SPI device, so we will leave it activated all the time.
    LCD_CS_PORT->OUT &= ~LCD_CS_PIN;

    // Set the DC pin high (put it in data mode)
    LCD_DC_PORT->OUT |= LCD_DC_PIN;
}

//*****************************************************************************
//
// Writes a command to the CFAF128128B-0145T.  This function implements the basic SPI
// interface to the LCD display.
//
//*****************************************************************************
void HAL_LCD_writeCommand(uint8_t command)
{
    // ADD CODE

    // Set to command mode -- DC PIN Set to 0
    LCD_DC_PORT->OUT &= ~LCD_DC_PIN;

    // Busy wait while the data is being transmitted. Check the STATW register and see if it is busy 
    while(EUSCI_B0->STATW & EUSCI_B_STATW_BBUSY);

    // Transmit data
    EUSCI_B0->TXBUF = command;

    // Busy wait while the data is being transmitted. Check the STATW register and see if it is busy
    while(EUSCI_B0->STATW & EUSCI_B_STATW_BBUSY);

    // Set back to data mode, set the DC pin high
    LCD_DC_PORT->OUT |= LCD_DC_PIN;
}


//*****************************************************************************
//
// Writes a data to the CFAF128128B-0145T.  This function implements the basic SPI
// interface to the LCD display.
//
//*****************************************************************************
void HAL_LCD_writeData(uint8_t data)
{
    // ADD CODE

    // Busy wait while the data is being transmitted. Check the STATW register and see if it is busy
    while(EUSCI_B0->STATW & EUSCI_B_STATW_BBUSY);

    // Transmit data
    EUSCI_B0->TXBUF = data;

    // Busy wait while the data is being transmitted. Check the STATW register and see if it is busy
    while(EUSCI_B0->STATW & EUSCI_B_STATW_BBUSY);
}

//*****************************************************************************
// Code adapted from TI LCD driver library
//*****************************************************************************
void Crystalfontz128x128_SetDrawFrame(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1)
{

    // ADD CODE
    // Write the CM_CASET command followed by the 4 bytes of data
    // used to set the Column start and end rows.
    HAL_LCD_writeCommand(CM_CASET);
    HAL_LCD_writeData((uint8_t) (x0 & 0xFF00)); // upper 8 bits of start x
    HAL_LCD_writeData((uint8_t) (x0 & 0x00FF)); // lower 8 bits of start x
    HAL_LCD_writeData((uint8_t) (x1 & 0xFF00)); // upper 8 bits of end x
    HAL_LCD_writeData((uint8_t) (x1 & 0x00FF)); // lower 8 bits of end x

    // ADD CODE
    // Write the CM_RASET command followed by the 4 bytes of data
    // used to set the Row start and end rows.
    HAL_LCD_writeCommand(CM_RASET);
    HAL_LCD_writeData((uint8_t) (y0 & 0xFF00)); // upper 8 bits of start x
    HAL_LCD_writeData((uint8_t) (y0 & 0x00FF)); // lower 8 bits of start x
    HAL_LCD_writeData((uint8_t) (y1 & 0xFF00)); // upper 8 bits of end x
    HAL_LCD_writeData((uint8_t) (y1 & 0x00FF)); // lower 8 bits of end x
}


//*****************************************************************************
// Code adapted from TI LCD driver library
//
//! Initializes the display driver.
//!
//! This function initializes the ST7735 display controller on the panel,
//! preparing it to display data.
//!
//! \return None.
//
//*****************************************************************************
void Crystalfontz128x128_Init(void)
{
    int i;
    int j;
    uint8_t upper8  = 0x00;
    uint8_t lower8  = 0x00;

    HAL_LCD_PortInit();
    HAL_LCD_SpiInit();


    LCD_RST_PORT->OUT &= ~LCD_RST_PIN;
    HAL_LCD_delay(50);

    LCD_RST_PORT->OUT |= LCD_RST_PIN;
    HAL_LCD_delay(120);

    HAL_LCD_writeCommand(CM_SLPOUT);
    HAL_LCD_delay(200);

    HAL_LCD_writeCommand(CM_GAMSET);
    HAL_LCD_writeData(0x04);

    HAL_LCD_writeCommand(CM_SETPWCTR);
    HAL_LCD_writeData(0x0A);
    HAL_LCD_writeData(0x14);

    HAL_LCD_writeCommand(CM_SETSTBA);
    HAL_LCD_writeData(0x0A);
    HAL_LCD_writeData(0x00);

    HAL_LCD_writeCommand(CM_COLMOD);
    HAL_LCD_writeData(0x05);
    HAL_LCD_delay(10);

    HAL_LCD_writeCommand(CM_MADCTL);
    HAL_LCD_writeData(CM_MADCTL_MX | CM_MADCTL_MY | CM_MADCTL_BGR);

    HAL_LCD_writeCommand(CM_NORON);


    Crystalfontz128x128_SetDrawFrame(0, 0, LCD_HORIZONTAL_MAX, LCD_VERTICAL_MAX);
    HAL_LCD_writeCommand(CM_RAMWR);

    for (i = 0; i < LCD_VERTICAL_MAX; i++)
    {

        for(j=0; j < LCD_HORIZONTAL_MAX; j++)
        {
            HAL_LCD_writeData(upper8);
            HAL_LCD_writeData(lower8);
        }
    }



    HAL_LCD_delay(10);

    HAL_LCD_writeCommand(CM_DISPON);

    HAL_LCD_writeCommand(CM_MADCTL);
    HAL_LCD_writeData(CM_MADCTL_MX | CM_MADCTL_MY | CM_MADCTL_BGR);
}


/*******************************************************************************
* Function Name: lcd_draw_rectangle
********************************************************************************
* Summary: draws a filled rectangle centered at the coordinates set by x, y
* Returns:
*  Nothing
*******************************************************************************/
void lcd_draw_rectangle(
  uint16_t x,
  uint16_t y,
  uint16_t width_pixels,
  uint16_t height_pixels,
  uint16_t fColor
)
{
    uint16_t i,j;
    uint16_t x0;
    uint16_t x1;
    uint16_t y0;
    uint16_t y1;

    // Set the left Col to be the center point minus half the width
    x0 = x - (width_pixels/2);

    // Set the Right Col to be the center point plus half the width
    x1 = x + (width_pixels/2);

    // Account for a width that is an even number
    if( (width_pixels & 0x01) == 0x00)
    {
        x1--;
    }

    // Set the upper Row to be the center point minus half the height
    y0 = y  - (height_pixels/2);

    // Set the upper Row to be the center point minus half the height
    y1 = y  + (height_pixels/2) ;

    // Account for a height that is an  number
    if( (height_pixels & 0x01) == 0x00)
    {
        y1--;
    }

    // Set the boundry of the image to draw
    Crystalfontz128x128_SetDrawFrame(x0, y0, x1, y1);

    // Inform the LCD we are going to send image data
    HAL_LCD_writeCommand(CM_RAMWR);

    // Write out the image data
    for(i = 0; i < height_pixels; i++)
    {
        for(j=0; j < width_pixels; j++)
        {
            HAL_LCD_writeData(fColor >> 8);
            HAL_LCD_writeData(fColor);
        }
    }

}

/*******************************************************************************
* Function Name: lcd_draw_image
********************************************************************************
* Summary: Prints an image centered at the coordinates set by x, y
* Returns:
*  Nothing
*******************************************************************************/
void lcd_draw_image(
  uint16_t x,
  uint16_t y,
  uint16_t image_width_pixels,
  uint16_t image_height_pixels,
  const uint8_t *image,
  uint16_t fColor,
  uint16_t bColor
)
{
  uint16_t i,j;
  uint8_t data;
  uint16_t byte_index;
  uint16_t bytes_per_row;
  uint16_t x0;
  uint16_t x1;
  uint16_t y0;
  uint16_t y1;

  x0 = x - (image_width_pixels/2);
  x1 = x + (image_width_pixels/2);
  if( (image_width_pixels & 0x01) == 0x00)
  {
    x1--;
  }

  y0 = y  - (image_height_pixels/2);
  y1 = y  + (image_height_pixels/2) ;
  if( (image_height_pixels & 0x01) == 0x00)
  {
    y1--;
  }

  Crystalfontz128x128_SetDrawFrame(x0, y0, x1, y1);
  HAL_LCD_writeCommand(CM_RAMWR);
  //lcd_set_pos(x0, x1, y0, y1);

  bytes_per_row = image_width_pixels / 8;
  if( (image_width_pixels % 8) != 0)
  {
    bytes_per_row++;
  }

  for (i=0;i< image_height_pixels ;i++)
  {
        for(j= 0; j < image_width_pixels; j++)
        {
            if( (j %8) == 0)
            {
              byte_index = (i*bytes_per_row) + j/8;
              data = image[byte_index];
            }
            if ( data & 0x80)
            {
                HAL_LCD_writeData(fColor >> 8);
                HAL_LCD_writeData(fColor);
            }
            else
            {
                HAL_LCD_writeData(bColor >> 8);
                HAL_LCD_writeData(bColor);
            }
            data  = data << 1;
        }
  }
}

/*
 * Draws a tile at the specified tile coordinates with the specified color palette
 * IMAGE IS DRAWN IN FULL RGB565
 * x,y are the left,top of the image
 * image is mirrored across vertical axis if mirrored = true
 */
void lcd_draw_tile(
  uint8_t coly,
  uint8_t colx,
  uint8_t tile_width,
  uint8_t tile_height,
  image_t *image,
  bool mirror_h,
  bool mirror_v,
  uint16_t bg_color,
  uint16_t accent_color,
  uint16_t primary_color,
  uint16_t highlight_color,
  uint16_t reflection_color
)
{
  uint8_t x;
  uint8_t y;

  x = (colx) * TILE_HEIGHT; // convert tile index to screen coordinates
  y = (coly) * TILE_WIDTH;  // convert tile index to screen coordinates

  lcd_draw_tile_abs(y, x, tile_width, tile_height, image, mirror_h, mirror_v, bg_color, accent_color, primary_color, highlight_color, reflection_color);
}

/*
 * Draws a tile at the specified screen coordinates with the specified color palette
 * IMAGE IS DRAWN IN FULL RGB565
 * x,y are the left,top of the image
 * image is mirrored across vertical axis if mirrored = true
 */
void lcd_draw_tile_abs(
  uint8_t y,
  uint8_t x,
  uint8_t tile_width,
  uint8_t tile_height,
  image_t *image,
  bool mirror_h,
  bool mirror_v,
  uint16_t bg_color,
  uint16_t accent_color,
  uint16_t primary_color,
  uint16_t highlight_color,
  uint16_t reflection_color
)
{
  uint16_t i,j;

  Crystalfontz128x128_SetDrawFrame(x+1, y+1, x+tile_height, y+tile_width);
  HAL_LCD_writeCommand(CM_RAMWR);

  for (i = 0; i < tile_height; i++) {
        for(j = 0; j < tile_width; j++) {
            uint8_t pixel = (*image)[mirror_v ? tile_width - i - 1 : i][mirror_h ? tile_width - j - 1 : j];

            switch(pixel) {
                case 0x0:
                    HAL_LCD_writeData(bg_color >> 8);
                    HAL_LCD_writeData(bg_color);
                    break;
                case 0x1:
                    HAL_LCD_writeData(accent_color >> 8);
                    HAL_LCD_writeData(accent_color);
                    break;
                case 0x2:
                    HAL_LCD_writeData(primary_color >> 8);
                    HAL_LCD_writeData(primary_color);
                    break;
                case 0x3:
                    HAL_LCD_writeData(highlight_color >> 8);
                    HAL_LCD_writeData(highlight_color);
                    break;
                case 0x4:
                    HAL_LCD_writeData(reflection_color >> 8);
                    HAL_LCD_writeData(reflection_color);
                    break;
                default:
                    HAL_LCD_writeData(0xF0);
                    HAL_LCD_writeData(0xF0);
                    break;
            }
        }
  }
}

/*
 * Draws a big 30x30 tile at the specified tile coordinates with the specified color palette
 * IMAGE IS DRAWN IN FULL RGB565
 * x,y are the left,top of the image
 * image is mirrored across vertical axis if mirrored = true
 */
void lcd_draw_big_tile(
  uint8_t coly,
  uint8_t colx,
  uint8_t tile_width,
  uint8_t tile_height,
  big_image_t *image,
  bool mirrored,
  uint16_t bg_color,
  uint16_t accent_color,
  uint16_t primary_color,
  uint16_t highlight_color,
  uint16_t reflection_color
)
{
  uint8_t x;
  uint8_t y;

  x = (colx) * TILE_HEIGHT; // convert tile index to screen coordinates
  y = (coly) * TILE_WIDTH;  // convert tile index to screen coordinates

  lcd_draw_big_tile_abs(y, x, tile_width, tile_height, image, mirrored, bg_color, accent_color, primary_color, highlight_color, reflection_color);
}

/*
 * Draws a big 30x30 tile at the specified screen coordinates with the specified color palette
 * IMAGE IS DRAWN IN FULL RGB565
 * x,y are the left,top of the image
 * image is mirrored across vertical axis if mirrored = true
 */
void lcd_draw_big_tile_abs(
  uint8_t y,
  uint8_t x,
  uint8_t tile_width,
  uint8_t tile_height,
  big_image_t *image,
  bool mirrored,
  uint16_t bg_color,
  uint16_t accent_color,
  uint16_t primary_color,
  uint16_t highlight_color,
  uint16_t reflection_color
)
{
  uint16_t i,j;

  Crystalfontz128x128_SetDrawFrame(x+1, y+1, x+tile_height, y+tile_width);
  HAL_LCD_writeCommand(CM_RAMWR);

  for (i = 0; i < tile_height; i++) {
        for(j = 0; j < tile_width; j++) {
            uint8_t pixel = (*image)[i][mirrored ? tile_width - j - 1 : j];

            switch(pixel) {
                case 0x0:
                    HAL_LCD_writeData(bg_color >> 8);
                    HAL_LCD_writeData(bg_color);
                    break;
                case 0x1:
                    HAL_LCD_writeData(accent_color >> 8);
                    HAL_LCD_writeData(accent_color);
                    break;
                case 0x2:
                    HAL_LCD_writeData(primary_color >> 8);
                    HAL_LCD_writeData(primary_color);
                    break;
                case 0x3:
                    HAL_LCD_writeData(highlight_color >> 8);
                    HAL_LCD_writeData(highlight_color);
                    break;
                case 0x4:
                    HAL_LCD_writeData(reflection_color >> 8);
                    HAL_LCD_writeData(reflection_color);
                    break;
                default:
                    HAL_LCD_writeData(0xF0);
                    HAL_LCD_writeData(0xF0);
                    break;
            }
        }
  }
}

/*
 * Draws a solid background tile at the specified tile coordinates (NOT screen coordinates)
 */
void lcd_draw_bg_tile(
  uint8_t coly,
  uint8_t colx,
  uint8_t tile_width,
  uint8_t tile_height,
  uint16_t bg_color
)
{
  uint16_t i,j;
  uint8_t x;
  uint8_t y;

  x = (colx) * TILE_HEIGHT;
  y = (coly) * TILE_WIDTH;

  Crystalfontz128x128_SetDrawFrame(x+1, y+1, x+tile_height, y+tile_width);
  HAL_LCD_writeCommand(CM_RAMWR);

  for (i = 0; i < tile_width; i++) {
        for(j = 0; j < tile_height; j++) {
            HAL_LCD_writeData(bg_color >> 8);
            HAL_LCD_writeData(bg_color);
        }
  }
}

/*
 * Renders a string of text on the LCD in the font/size specified in font.c
 * x,y specify the left,top coordinates to start drawing the text at
 * kerning specifies spacing between characters (not working)
 */
void lcd_draw_text(char *string, uint8_t x, uint8_t y, uint16_t fColor, uint16_t bColor, uint8_t kerning) {
    uint16_t i,j,k;
    uint8_t data;

    int str_len = strlen(string);

    uint8_t c_x = x;
    uint8_t c_y = y;

    for(i = 0; i < str_len; i++) {
        // get next char in string and load its font descriptor from the font table
        char c = string[i];
        FONT_CHAR_INFO fci = char_to_descriptor(c);

        // Prepare LCD buffer for writing next char bitmap
        Crystalfontz128x128_SetDrawFrame(c_x, c_y, c_x + 7, c_y+9);
        HAL_LCD_writeCommand(CM_RAMWR);

        for(j = 0; j < 10; j++)
        {
              data = fci.width == 0 ? 0x00 : microsoftSansSerif_8ptBitmaps[fci.offset + j]; // load bitmap data for row in char bitmap, using space for any missing characters
              for(k = 0; k < 8; k++)
              {
                  if ( data & 0x80)
                  {
                      HAL_LCD_writeData(fColor >> 8);
                      HAL_LCD_writeData(fColor);
                  }
                  else
                  {
                      HAL_LCD_writeData(bColor >> 8);
                      HAL_LCD_writeData(bColor);
                  }
                  data = data << 1;
              }
        }

        c_x += 8; // move right to next char position
    }
}



