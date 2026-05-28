#ifndef __ECE353_H__
#define __ECE353_H__

#include <stdint.h>
#include <stdbool.h>
#include "msp.h"


//initialize WHITE LED1 on LAUNCHPAD
void launchpad_init_led1(void);

//initialize button 1 on the LAUNCHPAD
void launchpad_button1_init(void);

//turns led1 on or off
void launchpad_led1(bool on);

//returns true if button1 is on
bool launchpad_button1(void);

//initialize RGB LED on the LAUNCHPAD
void launchpad_rgb_init(void);

//sets each color of the rgb to be on or off
void launchpad_rgb_set(bool red, bool green, bool blue);

bool launchpad_rgb_get_red(void);

bool launchpad_rgb_get_green(void);

bool launchpad_rgb_get_blue(void);

//configures everything to set up button2 on the LAUNCHPAD
void launchpad_button2_init(void);

//returns true if buttton1 is on and false if its off
bool launchpad_button2(void);

//wait a given number of ticks by using MSP's internal timer registers
void ece353_T32_wait(uint32_t ticks);

//waits for 100ms. Assumes MCU is running at 3MHz and pre-scalar is set to 4
void ece353_T32_1_wait_100mS(void);

//waits a given amount of milliseconds. Assume sclk at 24MHz
void ece353_T32_1_wait(uint32_t ms);

//returns once button1 has been pressed continuously for 5 seconds
void launchpad_button1_wait_for_press(void);

//initialize hardware to control S1 on the MKII
void ece353_MKII_S1_Init(void);

//initialize hardware to control S2 on the MKII
void ece353_MKII_S2_Init(void);

//returns true if MKII.S1 is currently pressed
bool ece353_MKII_S1(void);

//returns true if MKII.S2 is currently pressed
bool ece353_MKII_S2(void);

//sets PWM period of the buzzer. Duty cycle automatically 50%
void ece353_MKII_Buzzer_Init(uint16_t ticks_period);

//turns the buzzer on
void ece353_MKII_Buzzer_On(void);

//turns the buzzer off
void ece353_MKII_Buzzer_Off(void);

//checks buzzer run status
//returns true if TimerA0 is on, false if TimerA0 is off
bool ece353_MKII_Buzzer_Run_Status(void);

//initialize the 3 gpio pins that control the rgb led on the MKII
//if en_primary_function is true, enable the primary function
void ece353_MKII_RGB_IO_Init(bool en_primary_function);

//set the rgb on the MKII based on these boolean values
void ece353_MKII_RGB_SET(bool red, bool green, bool blue);

//sets pwm levels for MKII rgbled
//ticks_period is the period, other arguments control duty cycle for each color
void ece353_MKII_RGB_PWM(
        uint16_t ticks_period,
        uint16_t ticks_red_on,
        uint16_t ticks_green_on,
        uint16_t ticks_blue_on
);

//waits a certain number of milliseconds before providing an interrupt
void ece353_T32_1_Interrupt_Ms(uint16_t ms);

void ece353_ADC14_PS2_X(void);

//configure ADC14 joystick to work in both X and Y directions
void ece353_ADC14_PS2_XY(void);

void ece353_ADC14_PS2_XY_COMP(void);

void ece353_ADC14_Accel_Init(void);


#endif
