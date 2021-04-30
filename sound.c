/*
 * music.c
 *
 * Author: Mason Berres berres2@wisc.edu
 *
 */

#include "main.h"
#include "sound.h"

/*
 * Brick Breaker Sound Effects
 */

/*
 * Sound when ball contacts the paddle
 */
Note_t paddle_sound[] =
{
     // 100 hz
    {30000,ONE_SIXTEENTH,false},  // Tone, Time, Delay
};

/*
 * Sound when ball contacts a normal brick
 */
Note_t brick_sound[] =
{
     // 50 hz
    {60000,ONE_SIXTEENTH,false},  // Tone, Time, Delay
};

/*
 * Sound when ball contacts a coin
 */
Note_t coin_sound[] =
{
    {3826,ONE_EIGTH,false},  // Tone, Time, Delay
    {1913,ONE_EIGTH,false}
};

/*
 * Sound when ball contacts explosive barrel
 */
Note_t explosion_sound[] =
{
     // 50 hz
    {50000,ONE_EIGTH,false},  // Tone, Time, Delay
    {20000,ONE_EIGTH,false},  // Tone, Time, Delay
    {60000,ONE_HALF,false},  // Tone, Time, Delay
};

/*
 * List of the possible sound effects that a tile can use
 */
Msg_Sound tile_sounds[] = {
    {
         .sound = &brick_sound[0],
         .sound_length = 1
    },
    {
         .sound = &coin_sound[0],
         .sound_length = 2
    },
    {
         .sound =  &explosion_sound[0],
         .sound_length = 3
    },
};


/*
 * Initialize the MKII buzzer hardware
 */
void ece353_MKII_BUZR_Init(bool en_primary) {
    // Buzzer = P2.7
    P2->DIR |= BIT7;

    // enable PWM timer connection
    if(en_primary) {
        P2->SEL1 &= ~BIT7;
        P2->SEL0 |= BIT7;
    }
}

/*
 * Sets the sound frequency of the buzzer
 * ticks = 24000000/8/frequency in hz
 */
void ece353_MKII_BUZR_set_period(uint32_t ticks_period) {

    // Set the period for TimerA peripheral
    TIMER_A0->CCR[0] = ticks_period - 1;

    // Configure PWM duty cycle
    TIMER_A0->CCR[4] = (int) ticks_period/64; // 50% duty

    // Set the OUT MODE to be mode 7 for each
    // PWM output
    TIMER_A0->CCTL[4] = TIMER_A_CCTLN_OUTMOD_7;

    // Sel system clock
    // clock is relevant to period, not enable/disable timer
    TIMER_A0->CTL = TIMER_A_CTL_SSEL__SMCLK;
    TIMER_A0->CTL |= TIMER_A_CTL_ID_3; // clock divider (by 8) to allow buzzer to produce lower frequencies

}

/*
 * Enables or disabled the buzzer
 */
void ece353_MKII_BUZR_en(bool enabled) {

    // Turn on/off the TimerA peripheral
    if(enabled) {
        TIMER_A0->CTL |= TIMER_A_CTL_MC__UP | TIMER_A_CTL_CLR;
    } else {
        TIMER_A0->CTL = 0;
    }
}


//***************************************************************
// This function returns how long an individual  notes is played
//***************************************************************
uint32_t music_get_time_delay(measure_time_t time)
{
    uint32_t time_return = 0;

    time_return  = MEASURE_DURATION * MEASURE_RATIO;

    switch(time)
    {
        case ONE_QUARTER:
        {
            time_return  = time_return / 4;
            break;
        }
        case ONE_HALF:
        {
            time_return  = time_return / 2;
            break;
        }
        case ONE_EIGTH:
        {
            time_return  = time_return / 8;
            break;
        }
        case ONE_SIXTEENTH:
        {
            time_return  = time_return / 16;
            break;
        }
        case THREE_EIGTH:
        {
            time_return = time_return * 3;
            time_return  = time_return / 8;
            break;
        }
        default:
        {
            break;
        }
    }

    return time_return - DELAY_AMOUNT;

}


//***************************************************************************
// Plays a single note of the song based on note_index.  After
// the note is played, there is an optional delay in between
// notes.
//
// Examples
// Song[note_index].period       -- Used to determine the period of the
//                                  PWM pulse.
//
// Song[note_index].time         -- 1/4 or 1/2 time note.  Call
//                                  music_get_time_delay() to determine how
//                                  long to play the note
//
// Song[note_index].delay        -- If true, add a period of silence for
//                                  DELAY_AMOUNT
//
//                                  If false, return without delaying.
//*************************************************************************
void play_note(Note_t *note)
{
    // Play note
    ece353_MKII_BUZR_set_period(note->period);
    ece353_MKII_BUZR_en(true);

    // for desired amount of time
    vTaskDelay(music_get_time_delay(note->time));

    ece353_MKII_BUZR_en(false); // turn off buzzer once note is finished

    // delay only if note requires delay
    if(note->delay) {
        vTaskDelay(DELAY_AMOUNT);
    }
}


//***************************************************************
// Plays the song (loop through, playing each note) 
// and then returns
//***************************************************************
void play_sound(Note_t *sound, int size)
{
    int i = 0;
    for(i = 0; i < size; i++) {
        play_note(&sound[i]);
    }
}
