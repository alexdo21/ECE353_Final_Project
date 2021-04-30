/*
 * task_main_menu.c
 *
 *  Created on: Apr 28, 2021
 *      Author: masonberres
 */
#include <task_main_menu.h>

#define GAME_QUEUE_LENGTH 1

TaskHandle_t Task_Main_Menu_Handle;
QueueHandle_t Queue_Game_Start;
QueueHandle_t Queue_Game_Result;

/*
**  Image data for up/down arrows
*/

const uint8_t upBitmap[] =
{
    0x00, 0x00, //
    0x08, 0x00, //     #
    0x1C, 0x00, //    ###
    0x3E, 0x00, //   #####
    0x7F, 0x00, //  #######
    0xFF, 0x80, // #########
    0xFF, 0x80, // #########
    0x00, 0x00, //
};

const uint8_t downBitmap[] =
{
    0x00, 0x00, //
    0xFF, 0x80, // #########
    0xFF, 0x80, // #########
    0x7F, 0x00, //  #######
    0x3E, 0x00, //   #####
    0x1C, 0x00, //    ###
    0x08, 0x00, //     #
    0x00, 0x00, //
};

/* Bitmap sizes for arrow */
const uint8_t arrowWidthPixels = 9;
const uint8_t arrowHeightPixels = 8;


/*****************************************************
 * Returns if Button S1 is currently pressed.
 *
 * Parameters
 *
 * Returns
 *      true    :   Button S1 is pressed
 *      false   :   Button S1 is NOT pressed
 *****************************************************/
bool MKII_S1_Pressed(void) {
    return (P5->IN & BIT1) == 0;
}

/*****************************************************
 * Returns if Button S2 is currently pressed.
 *
 * Parameters
 *
 * Returns
 *      true    :   Button S2 is pressed
 *      false   :   Button S2 is NOT pressed
 *****************************************************/
bool MKII_S2_Pressed(void) {
    return (P3->IN & BIT5) == 0;
}

/*****************************************************
 * Initialize hardware resources used to control Button S1
 *****************************************************/
void MKII_S1_Init(bool en_interrupt)
{
    // Configure the pin as an input
    P5->DIR &= ~BIT1; // set button 1 as input
    P5->REN |= BIT1;  // enable internal resistor
    P5->OUT |= BIT1;  // pull up resistor

    if(en_interrupt) {
        // Set the interrupt even to be a High to Low transition
        P5->IES |= BIT1;

        // Enable interrupts in the peripheral
        P5->IE |= BIT1;

        // Enable interrupts in the NVIC
        __enable_irq();

        // Enable the IO Port interrupts in the NVIC
        NVIC_EnableIRQ(PORT5_IRQn);

        // Set the priority of the IO Port interrupt to 0
        NVIC_SetPriority(PORT5_IRQn, 0);
    }
}

/*****************************************************
 * Initialize hardware resources used to control Button S2
 *****************************************************/
void MKII_S2_Init(bool en_interrupt)
{
    // Configure the pin as an input
    P3->DIR &= ~BIT5; // set button 1 as input
    P3->REN |= BIT5;  // enable internal resistor
    P3->OUT |= BIT5;  // pull up resistor

    if(en_interrupt) {
        // Set the interrupt even to be a High to Low transition
        P3->IES |= BIT5;

        // Enable interrupts in the peripheral
        P3->IE |= BIT5;

        // Enable interrupts in the NVIC
        __enable_irq();

        // Enable the IO Port interrupts in the NVIC
        NVIC_EnableIRQ(PORT3_IRQn);

        // Set the priority of the IO Port interrupt to 0
        NVIC_SetPriority(PORT3_IRQn, 0);
    }
}

/*
 * Draws a mini thumbnail of a level using the actual tile data
 * Each tile is compressed down to a 2x2 tile (instead of the full 10x10)
 * Tile color is assigned the tile's primary color
 */
void draw_level_thumbnail(level_t *level, bool is_night) {
    int i,j;

    int sx = 98;
    int sy = 98;

    int x = 0;
    int y = 0;

    lcd_draw_rectangle(110, 110, 28, 28, is_night ? 0xFFFF : 0x0000);

    for(i = 0; i < 13; i++) {
        for(j = 0; j < 13; j++) {
            uint8_t brick_id = level->level_data[i * 13 + j];
            tile_t brick = bricks[brick_id];
            ColorPalette *brick_colors = level->custom_colors[brick_id] == NULL ? level->default_colors : level->custom_colors[brick_id];

            uint16_t bg_color = level->default_colors->bg_color;
            uint16_t primary_color = brick_colors->primary_color;

            if(brick_id) {
                lcd_draw_rectangle(sx+x, sy+y, 2, 2, primary_color);
            } else {
                lcd_draw_rectangle(sx+x, sy+y, 2, 2, bg_color);
            }
            x += 2;
        }
        x = 0;
        y += 2;
    }
}

/*
 * Draws the entire main menu for the currently selected level
 * Also displays win/lose text if returning from a previous game
 */
void draw_menu(bool is_night, bool level_cleared, Game_Msg_t *game_msg, char *selected_level_text) {
    // Draw background
    lcd_draw_rectangle(65, 66, 130, 130, is_night ? 0x0000 : 0xFFFF);
    // Draw title
    lcd_draw_text("BRICK", 46, 20, is_night ? 0xFFFF : 0x0000, is_night ? 0x0000 : 0xFFFF, 0);   //   BRICK
    lcd_draw_text("BREAKER", 38, 36, is_night ? 0xFFFF : 0x0000, is_night ? 0x0000 : 0xFFFF, 0); //  BREAKER
    // Draw level info
    lcd_draw_text("LEVEL:", 10, 98, is_night ? 0xFFFF : 0x0000, is_night ? 0x0000 : 0xFFFF, 0);
    lcd_draw_rectangle(30, 117, 82, 10, is_night ? 0x0000 : 0xFFFF); // clear level name
    lcd_draw_text(levels[game_msg->level].level_name, 10, 112, is_night ? 0xFFFF : 0x0000, is_night ? 0x0000 : 0xFFFF, 0); // print level name
    lcd_draw_text(selected_level_text, 60, 98, is_night ? 0xFFFF : 0x0000, is_night ? 0x0000 : 0xFFFF, 0); // print level number
    draw_level_thumbnail(&levels[game_msg->level], is_night); // draw preview of level

    // Draw game result
    if(level_cleared) {
        lcd_draw_text(game_msg->result == WIN ? "YOU WIN!" : "YOU LOSE!", 34, 60, game_msg->result == WIN ? 0x7D80 : 0xF800, is_night ? 0x0000 : 0xFFFF, 0);
    }

    // Draw indicator arrows
    draw_arrow_indicators(is_night, game_msg->level != 0, game_msg->level != LEVEL_COUNT - 1, false);
}

/*
 * Draws animated bricks to the left and right of the title
 */
void draw_brick_animation(int anim_count, bool is_night) {
    if(anim_count != 0 && anim_count % 10 == 0) {
        //xQueueSendToBack(Queue_Sound, sound_msg, 0); // ignore sound if queue is full
    }
    if(anim_count < 20) {
        lcd_draw_tile(2, 2, TILE_WIDTH, TILE_WIDTH, anim_count < 10 ? bricks[1].img : bricks[1].img_damaged, false, false, 0x0000, 0xA000, 0xF800, 0xFCD3, 0xFFFF);
        lcd_draw_tile(2, 10, TILE_WIDTH, TILE_WIDTH, anim_count < 10 ? bricks[1].img : bricks[1].img_damaged, false, false, 0x0000, 0xA000, 0xF800, 0xFCD3, 0xFFFF);
    } else {
        lcd_draw_rectangle(26, 26, 10, 10, is_night ? 0x0000 : 0xFFFF);
        lcd_draw_rectangle(106, 26, 10, 10, is_night ? 0x0000 : 0xFFFF);
    }
}

/*
 * Draws animated arrows to indicate scrolling through levels
 */
void draw_arrow_indicators(bool is_night, bool up, bool down, bool animate) {
    if(up) {
        lcd_draw_image(82, 104, arrowWidthPixels, arrowHeightPixels, &upBitmap, is_night ? 0xFFFF : 0x0000, is_night ? 0x0000 : 0xFFFF);
    } else {
        lcd_draw_rectangle(82, 104, 10, 8, is_night ? 0x0000 : 0xFFFF);
    }
    if(down) {
        lcd_draw_image(82, animate ? 115 : 114, arrowWidthPixels, arrowHeightPixels, &downBitmap, is_night ? 0xFFFF : 0x0000, is_night ? 0x0000 : 0xFFFF);
    } else {
        lcd_draw_rectangle(82, 114, 10, 10, is_night ? 0x0000 : 0xFFFF);
    }
}


/*
 * Initialize the button and LCD hardware and communication queues required for the main menu task
 */
void Task_Main_Menu_Init(void)
{
    Queue_Game_Start = xQueueCreate(GAME_QUEUE_LENGTH,sizeof(Game_Msg_t));
    Queue_Game_Result = xQueueCreate(GAME_QUEUE_LENGTH,sizeof(Game_Msg_t));

    // initialize the MKII Buttons and LCD
    MKII_S1_Init(false);
    MKII_S2_Init(false);
    Crystalfontz128x128_Init();
}

/*
 * Runs the main menu for the brick breaker game
 */
void Task_Main_Menu(void *pvParameters) {

    char selected_level_text[2]; // char + \0 char

    BaseType_t level_cleared = pdFALSE;

    Msg_Light_Sensor ls_msg;
    Game_Msg_t game_msg;
    //Msg_Sound sound_msg = {.sound = &brick_sound[0], .sound_length = 1};

    game_msg.level = 0;
    game_msg.result = WIN;
    sprintf(selected_level_text, "%d", game_msg.level + 1);

    int cleared_count = 0;

    int anim_count = 0;

    bool is_night = false;
    bool is_night_prev = false;

    bool debounce = false;

    while(1) {
        draw_menu(is_night, level_cleared == pdTRUE, &game_msg, selected_level_text);

        // Queue receive serves as a convenient debounce for the button since it's only called every ~100ms
        while(!MKII_S1_Pressed()) {
            xQueueReceive(Queue_Light_Sensor, &ls_msg, portMAX_DELAY);

            is_night = (ls_msg.smoothed_lux < 50.0);

            if(is_night != is_night_prev) {
                draw_menu(is_night, level_cleared == pdTRUE, &game_msg, selected_level_text);
            }
            // Select next level on button S2 pressed
            if(MKII_S2_Pressed()) {
                if(!debounce) { // force user to release button
                    debounce = true;
                    game_msg.level = (game_msg.level + 1) % LEVEL_COUNT; // cycle through available levels
                    sprintf(selected_level_text, "%d", game_msg.level + 1); // update level number text

                    // Update level info
                    lcd_draw_rectangle(30, 117, 82, 10, is_night ? 0x0000 : 0xFFFF); // clear level name
                    lcd_draw_text(levels[game_msg.level].level_name, 10, 112, is_night ? 0xFFFF : 0x0000, is_night ? 0x0000 : 0xFFFF, 0); // update level name
                    lcd_draw_text(selected_level_text, 60, 98, is_night ? 0xFFFF : 0x0000, is_night ? 0x0000 : 0xFFFF, 0); // update level number
                    draw_level_thumbnail(&levels[game_msg.level], is_night); // update preview of level

                    // Animate down arrow
                    draw_arrow_indicators(is_night, game_msg.level != 0, game_msg.level != LEVEL_COUNT - 1, true);
                }
            } else if(debounce) {
                debounce = false;
                draw_arrow_indicators(is_night, game_msg.level != 0, game_msg.level != LEVEL_COUNT - 1, false);
            }

            draw_brick_animation(anim_count, is_night);

            anim_count = (anim_count + 1) % 30; // loop animation every 3 seconds
            is_night_prev = is_night;

            //vTaskDelay(pdMS_TO_TICKS(100));
        }

        // Start a new game with the specified level
        xQueueSendToBack(Queue_Game_Start, &game_msg, portMAX_DELAY);

        // Wait for game to finish and return to main menu
        level_cleared = xQueueReceive(Queue_Game_Result, &game_msg, portMAX_DELAY);

        //vTaskSuspend(Task_Main_Menu_Handle);

        //while(1);
    }

}
