#ifndef REG_MANIP_HEADER_H
#define REG_MANIP_HEADER_H

#include <stdint.h>
#include <stddef.h>

extern uint32_t rng_state;

/*
*********************************************************************************************

        Button initialization.
        PB6 and PB9 are I2C1_SCL and I2C1_SDA respectively.


*********************************************************************************************
*/
void init_buttons();


/*
*********************************************************************************************

    Initialization and sampling of ADC for randomness.

*********************************************************************************************
*/
void seed_rng();
uint32_t rng_next(void);


/*
*********************************************************************************************

    Tools for drawing to the display.

*********************************************************************************************
*/
void start_disp_comm(uint8_t size);
void send_bytes(uint8_t size, const uint8_t bytes[]);
void init_display_conn();
void init_display_test();


/*
*********************************************************************************************

    Button Checks and manipulations.

*********************************************************************************************
*/
uint8_t check_button(uint8_t button_num);

#endif