#include "core.h"
#include "reg_manip.h"

/*
*********************************************************************************************

    Tools for drawing to the display.

*********************************************************************************************
*/
void set_pixel(uint8_t x, uint8_t y, uint8_t on){
    (void) x; (void) y; (void) on;
    // TODO: Add gates for out of bounds/incorrect params
    // TODO: Adds a pixel with from 6,64 to the frame buffer.
}

void flush_buffer(){
    // TODO: push buffer to the I2C
    const uint8_t start_bytes[] = { 0x00, 0x8D, 0x14, 0xAF, 0xA4 }; 
    uint8_t size = sizeof(start_bytes);
    send_bytes(size, start_bytes);

    for (uint8_t page = 0; page < 6; page++){
        const uint8_t addr_bytes[] = { 0x00, (uint8_t)(0xB0 | page), 0x00, 0x12 };
        uint8_t addr_size = sizeof(addr_bytes);
        send_bytes(addr_size, addr_bytes);

        uint8_t page_data[65];
        page_data[0] = 0x40;
        for (uint8_t col = 0; col < 64; col++){
            page_data[1 + col] = frame_buffer[page * 64 + col];
        }
        uint8_t page_data_size = sizeof(page_data);
        send_bytes(page_data_size, page_data);
    }

}

void clear_buffer(){
    for (int i = 0; i < 384; i++) frame_buffer[i] = 0;
}

void draw_char(uint8_t char_num, uint8_t x, uint8_t y){
    (void) char_num; (void) x; (void) y;
    // TODO: uses set_pixel() in a loop
}

void draw_string(char characters[], uint8_t x, uint8_t y){
    (void) characters; (void) x; (void) y;
    // TODO: Loop over characters using draw_char for each.
}


/*
*********************************************************************************************

    Random note generation.

*********************************************************************************************
*/
const char *note_names[15] = {"A", "A#", "Bb", "B", "C", "C#", "Db", "D", "D#", "Eb", "E", "F", "F#", "Gb", "G"};
const char* enum_to_string(NOTES note){
    return note_names[note];
}
NOTES generate_note(){
    return (NOTES)(rng_next() % 15);
}


/*
*********************************************************************************************

    Functionality options selected through the main menu.

*********************************************************************************************
*/

void note_test(Settings* settings){
    (void)settings;
    NOTES note;
    const char* note_string;

    for (;;){
        uint8_t now_button3 = check_button(2);
        if (now_button3 == 0 && prev_button3 == 1){
            exit_prog = 1;
        }
        prev_button3 = now_button3;

        note = generate_note();
        note_string = enum_to_string(note);
        (void) note_string;
        // TODO: draw_string(note_string, x, y)

        if(exit_prog == 1){
            exit_prog = 0;
            return;
        }
    }
}

void chord_progression(Settings* settings){
    for (;;){
        uint8_t now_button3 = check_button(2);
        if (now_button3 == 0 && prev_button3 == 1){
            exit_prog = 1;
        }
        prev_button3 = now_button3;

        uint8_t speed = settings->prog_speed;
        uint8_t progression_length = (uint8_t)(rng_next() % settings->chords_per_prog);
        (void)speed;
        (void)progression_length;

        while(exit_prog != 1){
            if (now_button3 == 0 && prev_button3 == 1){
                exit_prog = 1;
            }
            // Draw current progression chord
            // sleep(speed);
        }

        if(exit_prog == 1){
            exit_prog = 0;
            return;
        }
    }
}

void set_settings(Settings* settings){ 
    (void)settings;
    for (;;){
        uint8_t now_button3 = check_button(2);
        if (now_button3 == 0 && prev_button3 == 1){
            exit_prog = 1;
        }
        prev_button3 = now_button3;
        // Display current setting 1, let button 1 change, button 2 move to next setting.
        // setting 2, 3, ...

        if(exit_prog == 1){
            exit_prog = 0;
            return;
        }
    } 
}