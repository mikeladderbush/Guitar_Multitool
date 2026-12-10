#ifndef CORE_HEADER_H
#define CORE_HEADER_H

#include <stdint.h>
#include <stdlib.h>

extern uint8_t frame_buffer[384];
extern uint8_t exit_prog;
extern uint8_t prev_button3;

/*
*********************************************************************************************

    Tools for drawing to the display.

*********************************************************************************************
*/
void set_pixel(uint8_t x, uint8_t y, uint8_t on);
void flush_buffer();
void clear_buffer();
void draw_char(uint8_t char_num, uint8_t x, uint8_t y);
void draw_string(char characters[], uint8_t x, uint8_t y);

/*
*********************************************************************************************

    Random note generation.

*********************************************************************************************
*/
typedef enum { A, A_SHARP, B_FLAT, B, C, C_SHARP, D_FLAT, D, D_SHARP, E_FLAT, E, F, F_SHARP, G_FLAT, G} NOTES;
extern const char *note_names[15];
const char* enum_to_string(NOTES note);
NOTES generate_note();

typedef struct {

    uint8_t note_speed;
    uint8_t prog_speed;
    uint8_t chords_per_prog;

} Settings;


void note_test(Settings* settings);
void chord_progression(Settings* settings);
void set_settings(Settings* settings);

#endif