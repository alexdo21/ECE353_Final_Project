/*
 * music.h
 *
 * Author: Mason Berres berres2@wisc.edu
 *
 */

#ifndef SOUND_H_
#define SOUND_H_

#include "main.h"
#include "msp.h"

//*****************************************************************************
// You will need to determine the number of SMCLKs it will
// take for the following notes and thier associated frequencies.
//
// Assume that your MCU is running at 24MHz.
// clks = 24MHz / freq
//*****************************************************************************
#define NOTE_A5        27272 // 880 Hz
#define NOTE_A5S       25751 // 932 Hz
#define NOTE_B5        24291 // 988 Hz
#define NOTE_C6        22944 // 1046 Hz
#define NOTE_C6S       21641 // 1109 Hz
#define NOTE_D6        20425 // 1175 Hz
#define NOTE_D6S       19277 // 1245 Hz
#define NOTE_E6        18195 // 1319 Hz
#define NOTE_F6        17179 // 1397 Hz
#define NOTE_F6S       16216 // 1480 Hz
#define NOTE_G6        15306 // 1568 Hz
#define NOTE_G6S       14449 // 1661 Hz
#define NOTE_A6        13636 // 1760 Hz
#define NOTE_A6S       12868 // 1865 Hz
#define NOTE_B6        12145 // 1976 Hz
#define NOTE_C7        11466 // 2093 Hz
#define NOTE_C7S       10825 // 2217 Hz
#define NOTE_D7        10217 // 2349 Hz
#define NOTE_D7S       9642 // 2489 Hz
#define NOTE_E7        9101 // 2637 Hz
#define NOTE_F7        8589 // 2794 Hz
#define NOTE_F7S       8108 // 2960 Hz
#define NOTE_G7        7653 // 3136 Hz
#define NOTE_G7S       7224 // 3322 Hz

//*****************************************************************************
// DO NOT MODIFY ANYTHING BELOW
//*****************************************************************************
#define MEASURE_DURATION 500    // 500 milliseconds
#define MEASURE_RATIO           2    // 2/4 time
#define DELAY_AMOUNT       10    // 10  milliseconds

typedef enum measure_time_t {
    ONE_QUARTER,
    ONE_HALF,
    ONE_EIGTH,
    ONE_SIXTEENTH,
    THREE_EIGTH
} measure_time_t;

typedef struct{
    uint32_t period;
    measure_time_t time;
    bool delay;
} Note_t;

/*
 * Represents a sound for the task to play
 */
typedef struct {
    Note_t *sound;     // pointer to sound effect to play (array of notes)
    int sound_length;  // number of notes in the sound/array
} Msg_Sound;

/*
 * Sound Effects
 */
extern Note_t brick_sound[];
extern Note_t coin_sound[];
extern Note_t explosion_sound[];
extern Msg_Sound tile_sounds[];

void ece353_MKII_BUZR_Init(bool en_primary);

void ece353_MKII_BUZR_set_period(uint32_t ticks_period);

void ece353_MKII_BUZR_en(bool enabled);

//***************************************************************
//***************************************************************
void play_sound(Note_t *sound, int size);

#endif /* SOUND_H_ */
