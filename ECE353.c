#include "ECE353.h"
/*
 * Author: Cy Schlueter
 *
 */

void launchpad_init_led1(void) {
    P1->DIR |= BIT0;
    //turn off LED as default
    P1->OUT &= ~BIT0;
}

void launchpad_button1_init(void) {
    P1->DIR &= ~BIT1;
    //enable resistor
    P1->REN |= BIT1;
    //choose pullup
    P1->OUT |= BIT1;
}

void launchpad_led1(bool on) {
    if (on) {
        P1->OUT |= BIT0;
    } else {
        P1->OUT &= ~BIT0;
    }
}

//returns true if button on
bool launchpad_button1(void) {
    if ((P1->IN & BIT1) == 0) {
        return true;
    } else {
        return false;
    }
}

void launchpad_rgb_init(void) {
     P2->DIR |= BIT0;
     P2->DIR |= BIT1;
     P2->DIR |= BIT2;
     //start them turned off
     P2->OUT &= ~BIT0;
     P2->OUT &= ~BIT1;
     P2->OUT &= ~BIT2;
}

void launchpad_rgb_set(bool red, bool green, bool blue) {
    if (red) P2->OUT |= BIT0;
        else P2->OUT &= ~BIT0;

    if (green) P2->OUT |= BIT1;
        else P2->OUT &= ~BIT1;

    if (blue) P2->OUT |= BIT2;
        else P2->OUT &= ~BIT2;
}

bool launchpad_rgb_get_red(void) {
    if (P2->OUT | BIT0) return true;
    else return false;
}

bool launchpad_rgb_get_green(void) {
    if (P2->OUT | BIT1) return true;
    else return false;
}

bool launchpad_rgb_get_blue(void) {
    if (P2->OUT | BIT2) return true;
    else return false;
}

void launchpad_button2_init(void) {
    P1->DIR &= ~BIT4;
    P1->REN |= BIT4;    //enable pullUP resistor
    P1->OUT |= BIT4;
}

//returns true if button on
bool launchpad_button2(void) {
    if ((P1->IN & BIT4) ==0) {
        return true;
    } else return false;
}

//wait for a given number of ticks. THIS ONE IS BUG FREE
void ece353_T32_wait(uint32_t ticks) {

    //stop timer
    TIMER32_1->CONTROL = 0;

    //set timer to be 32-bit, one-shot
    //these macros refer to the bits that control oneshot and size functionality
    TIMER32_1->CONTROL = TIMER32_CONTROL_ONESHOT | TIMER32_CONTROL_SIZE;

    //set load register
    TIMER32_1->LOAD = ticks;

    //start timer
    TIMER32_1->CONTROL |= TIMER32_CONTROL_ENABLE;

    //wait until it reaches 0
    while(1) {
           if (TIMER32_1->VALUE == 0) break;
    }
}

//like it says. this busy waits for 100ms
void ece353_T32_1_wait_100mS(void) {
    //configure timer as 16 bit
    //stop timer
     TIMER32_1->CONTROL = 0;
     TIMER32_1->CONTROL = TIMER32_CONTROL_ONESHOT;
     TIMER32_1->CONTROL |= TIMER32_CONTROL_PRESCALE_1; //prescale to divide by 4

     //load with proper number to wait 100ms
     TIMER32_1->LOAD = 18750;

     //start timer
     TIMER32_1->CONTROL |= TIMER32_CONTROL_ENABLE;

     while(1) {
         if (!TIMER32_1->VALUE) break;
     }
}


//returns once button1 has been pressed for 5 seconds
void launchpad_button1_wait_for_press(void) {
    int i;
    while(1) {
        if (launchpad_button1()) {
            for (i=0; i < 50; i++) {
              ece353_T32_1_wait_100mS();
              if (!launchpad_button1()) break;
            }
            return;

        } else {
            //do nothing until button is pressed
        }
    }
}

void ece353_MKII_S1_Init(void) {
    //configure as input
    P5->DIR &= ~BIT1;
}

void ece353_MKII_S2_Init(void) {
    //configure as input
     P3->DIR &= ~BIT5;
}

bool ece353_MKII_S1(void) {
    if (P5->IN & BIT1) return false;  //S1 is active LOW
    else return true;
}

bool ece353_MKII_S2(void) {
    if (P3->IN & BIT5) return false;  //S2 is active LOW
    else return true;
}

void ece353_MKII_Buzzer_Init(uint16_t ticks_period) {
    //first set as output and sel1sel0 to be 01 to choose secondary function of P2.7
    //P2.7 can function as TA0.4
    P2->DIR |= BIT7;
    P2->SEL1 &= ~BIT7;
    P2->SEL0 |= BIT7;

    //turn of TA0
    TIMER_A0->CTL = 0;



    TIMER_A0->CCR[0] = ticks_period - 1;

    //configure buzzer duty cycle to 50%
    TIMER_A0->CCR[4] = (ticks_period/2) - 1;

    //set timer output mode to set/reset
    TIMER_A0->CCTL[4] = TIMER_A_CCTLN_OUTMOD_7;

    //set master clock as the clock for our timer
    TIMER_A0->CTL = TIMER_A_CTL_SSEL__SMCLK;

}

void ece353_MKII_Buzzer_On(void) {
    //clear current mode control bits
    TIMER_A0->CTL &= ~TIMER_A_CTL_MC_MASK;

    //set mode control to UP and clear current count
    TIMER_A0->CTL |= TIMER_A_CTL_MC__UP | TIMER_A_CTL_CLR;
}

void ece353_MKII_Buzzer_Off(void) {
    //simply turn the timer off by entering STOP mode
    TIMER_A0->CTL &= ~TIMER_A_CTL_MC_MASK;
}

bool ece353_MKII_Buzzer_Run_Status(void) {
    //buzzer is off only if timer is in stop mode
    if ((TIMER_A0->CTL & TIMER_A_CTL_MC_MASK) == TIMER_A_CTL_MC__STOP) return false;
    else return true;
}

//*****************************************************************************
//*****************************************************************************
// ICE 04 - PWMing MKII tri-color LED.
//*****************************************************************************
//*****************************************************************************

/*****************************************************
 * Initialize the 3 GPIO pins that control the RGB
 * LED on the MKII.
 *
 * Parameters
 *      None
 * Returns
 *      None
 *****************************************************/
void ece353_MKII_RGB_IO_Init(bool en_primary_function)
{
    // RED      : P2.6
    // GREEN    : P2.4
    // BLUE     : P5.6

    //set r g and b as outputs
    P2->DIR |= BIT4 | BIT6;
    P5->DIR |= BIT6;


    //set the select register to make rgb driven by TimerA0 rather than gpio
    if(en_primary_function)
    {
        P2->SEL1 &= ~(BIT4 | BIT6);
        P2->SEL0 |= BIT4 | BIT6;
        P5->SEL1 &= ~(BIT6);
        P5->SEL0 |= BIT6;

    }

}

void ece353_MKII_RGB_SET(bool red, bool green, bool blue) {
    if (red) {
        P2->OUT |= BIT6;
    } else {
        P2->OUT &= ~BIT6;
    }

    if (green) {
        P2->OUT |= BIT4;
    } else {
        P2->OUT &= ~BIT4;
    }

    if (blue) {
        P5->OUT |= BIT6;
    } else {
        P5->OUT &= ~BIT6;
    }
}

/*****************************************************
 * Sets the PWM levels for the MKII RGBLED
 *
 * Parameters
 *      ticks_period    :   Period of PWM Pulse
 *      red_num         :   RED RGB Number
 *      green_num       :   GREEN RGB Number
 *      blue_num        :   BLUE RGB Number
 * Returns
 *      None
 *****************************************************/
void ece353_MKII_RGB_PWM(
        uint16_t ticks_period,
        uint16_t red_num,
        uint16_t green_num,
        uint16_t blue_num
)
{
    // This code converts the HTML color codes into a
    // number of clock ticks used to generate the duty cyle of
    // the PWM signal.
    uint16_t ticks_red_on = (red_num * ticks_period)/255;
    uint16_t ticks_green_on = (green_num * ticks_period)/255;
    uint16_t ticks_blue_on = (blue_num * ticks_period)/255;

    // Initialze the IO pins used to control the
    // tri-color LED.
    ece353_MKII_RGB_IO_Init(true);

    // Turn off the timer peripherals
    TIMER_A0->CTL = 0;
    TIMER_A2->CTL = 0;

    // Set the period for both TimerA peripherals.
    TIMER_A0->CCR[0] = ticks_period -1;
    TIMER_A2->CCR[0] = ticks_period -1;


    // Configure RED GREEN and BLUE PWM duty cycle
    TIMER_A0->CCR[1] = ticks_green_on;
    TIMER_A0->CCR[3] = ticks_red_on;
    TIMER_A2->CCR[1] = ticks_blue_on;

    // Set the OUT MODE to be mode 7 for each
    // PWM output
    TIMER_A0->CCTL[1] |= TIMER_A_CCTLN_OUTMOD_7;
    TIMER_A0->CCTL[3] |= TIMER_A_CCTLN_OUTMOD_7;
    TIMER_A2->CCTL[1] |= TIMER_A_CCTLN_OUTMOD_7;

    // Turn the first TimerA peripheral
    TIMER_A0->CTL |= TIMER_A_CTL_TASSEL_2; //use master clock
    TIMER_A0->CTL |= TIMER_A_CTL_MC_1;

    // Turn the second TimerA peripheral
    TIMER_A2->CTL |= TIMER_A_CTL_TASSEL_2; //use master clock
    TIMER_A2->CTL |= TIMER_A_CTL_MC_1;

}

//configures Timer32_1 to generate periodic interrupt with period of ms
void ece353_T32_1_Interrupt_Ms(uint16_t ms) {

    //calculate what load register should hold
    uint32_t ticks = ((SystemCoreClock * ms) / 1000) -1;

    //stop the timer
    TIMER32_1->CONTROL = 0;

    //set load register
    TIMER32_1->LOAD = ticks;

   __enable_irq();
   NVIC_EnableIRQ(T32_INT1_IRQn);
   NVIC_SetPriority(T32_INT1_IRQn, 0);    //lower value means higher priority

    TIMER32_1->CONTROL = TIMER32_CONTROL_ENABLE //turn it on
                       | TIMER32_CONTROL_MODE    //periodic mode
                       | TIMER32_CONTROL_SIZE    //32 bit timer
                       | TIMER32_CONTROL_IE;     //enable interrupts
}

void ece353_ADC14_PS2_X(void) {
    //configure P6 (A15) as an analog input pin
    P6->SEL0 |= BIT0;
    P6->SEL1 |= BIT0;

    //set sample time to be 16 ADC cycles
    ADC14->CTL0 = ADC14_CTL0_SHP | ADC14_CTL0_SHT02;

    //use sampling timer with 12-bit conversion results
    ADC14->CTL1 = ADC14_CTL1_RES_2;

    //configure memory control register so we associate correct analog
    //channel with MEM[0]
    ADC14->MCTL[0] = ADC14_MCTLN_INCH_15;

    //enable interrupts after the conversion of MEM[0] completes
    ADC14->IER0 = ADC14_IER0_IE0;

    //enable ADC interrupt
    NVIC_EnableIRQ(ADC14_IRQn);

    //turn ADC on
    ADC14->CTL0 |= ADC14_CTL0_ON;
}

//*****************************************************************************
//*****************************************************************************
// ICE 06 - ADC14
//*****************************************************************************

/******************************************************************************
 * Configure the IO pins for BOTH the X and Y directions of the analog
 * joystick.  The X direction should be configured to place the results in
 * MEM[0].  The Y direction should be configured to place the results in MEM[1].
 *
 * After BOTH analog signals have finished being converted, a SINGLE interrupt
 * should be generated.
 *
 * Parameters
 *      None
 * Returns
 *      None
 ******************************************************************************/
void ece353_ADC14_PS2_XY(void)
{
    // Configure the X direction as an analog input pin.
    P6->SEL0 |= BIT0;
    P6->SEL1 |= BIT0;
    // Configure the Y direction as an analog input pin.
    P4->SEL0 |= BIT4;
    P4->SEL1 |= BIT4;
    // Configure CTL0 to sample 16-times in pulsed sample mode.
    // NEW -- Indicate that this is a sequence-of-channels.
    ADC14->CTL0 = ADC14_CTL0_SHT02 | ADC14_CTL0_CONSEQ_1 | ADC14_CTL0_SHP;

    // Configure ADC to return 12-bit values
    ADC14->CTL1 = ADC14_CTL1_RES_2;
    // Associate the X direction analog signal with MEM[0]
    ADC14->MCTL[0] = ADC14_MCTLN_INCH_15;
    // Associate the Y direction analog signal with MEM[1]
    ADC14->MCTL[1] = ADC14_MCTLN_INCH_9;
    // NEW -- Make sure to indicate this is the end of a sequence.
    ADC14->MCTL[1] |= ADC14_MCTLN_EOS;
    // Enable interrupts in the ADC AFTER a value is written into MEM[1].
    ADC14->IER0 = ADC14_IER0_IE1;

    // NEW: This is not the same as what is demonstrated in the example
    // coding video.

    // Enable ADC Interrupt in the NVIC
    NVIC_EnableIRQ(ADC14_IRQn);
    // Turn ADC ON
    ADC14->CTL0 |= ADC14_CTL0_ON;

}

//turn on the LED colors determined by these bools
void ece353_MKII_RGB_LED(bool red, bool green, bool blue)
{

}


#define VOLT_0P85 1056      // 0.85 /(3.3/4096)
#define VOLT_2P50 3103      // 2.50 /(3.3/4096)

/******************************************************************************
 * Configure the IO pins for the X direction of the analog
 * joystick.  The X direction should be configured to place the results in
 * MEM[0].
 *
 * The ADC14 should be configured to generate interrupts using the Window
 * comparator.  The HI0 threshold should be set to 2.5V.  The LO0 threshold
 * should be set to 0.85V.
 *
 * Parameters
 *      None
 * Returns
 *      None
 ******************************************************************************/
void ece353_ADC14_PS2_XY_COMP(void)
{
    // Configure the X direction as an analog input pin.
    P6->DIR &= ~BIT0;  //configure as input

    P6->SEL1  |= BIT0;
    P6->SEL0 &= ~BIT0;    //give pin it's secondary purpose

    ADC14->CTL0 &= ~ADC14_CTL0_ENC; //this bit must be 0 to modify certain configurations
    // Configure CTL0 to sample 16-times in pulsed sample mode.
    // Indicate that this is a sequence of samples.
    ADC14->CTL0 = ADC14_CTL0_SHT0_2 | ADC14_CTL0_SHP;

    // Configure CTL1 to return 12-bit values
    ADC14->CTL1 = ADC14_CTL1_RES_2;

    // Set up the HI0 Window
    ADC14->CTL1  &= ~ADC14_CTL1_DF;
     ADC14->HI0 = 3103;
    // Set up the LO0 Window
     ADC14->LO0 = 1056;

    // Associate the X direction analog signal with MEM[0], indicate the end of sequence,
    // turn on the window comparator
     ADC14->MCTL[0] = ADC14_MCTLN_INCH_15 | ADC14_MCTLN_EOS | ADC14_MCTLN_WINC;
     ADC14->MCTL[0] &= ~ADC14_MCTLN_WINCTH;

    // Enable interrupts when either the HI or LO thresholds of the window
    // comparator has been exceeded.  Disable all other interrupts
     ADC14->IER0 = 0;
     ADC14->IER1 = 0;
     ADC14->IER1 = ADC14_IER1_HIIE | ADC14_IER1_LOIE; //  | ADC14_IER1_INIE;

    // ADC14->CTL0 |= ADC14_CTL0_ENC; //enable adc conversion

    // Enable ADC Interrupt
    NVIC_EnableIRQ(ADC14_IRQn);
    // Turn ADC ON
    ADC14->CTL0 |= ADC14_CTL0_ON;
}

void ece353_ADC14_Accel_Init(void){
// Configure the X direction as an analog input pin.
        P6->SEL0 |= BIT1; //BIT1:x, 4.0:Y, 4.2:Z
        P6->SEL1 |= BIT1;
        // Configure the Y direction as an analog input pin.
        P4->SEL0 |= BIT0; //BIT6
        P4->SEL1 |= BIT0;
        // Configure CTL0 to sample 16-times in pulsed sample mode.
        // Indicate that this is a sequence of channels.
        ADC14->CTL0 = ADC14_CTL0_SHT02 | ADC14_CTL0_CONSEQ_1 | ADC14_CTL0_SHP;
        // Configure CTL1 to return 12-bit values
        ADC14->CTL1 = ADC14_CTL1_RES__12BIT;
        // Associate the X direction analog signal with MEM[0]
        ADC14->MCTL[0] = ADC14_MCTLN_INCH_14; //inch 14, 13, 11: X, Y, Z
        // Associate the Y direction analog signal with MEM[1]
        ADC14->MCTL[1] = ADC14_MCTLN_INCH_13;
        // Indicate the end of sequence
        ADC14->MCTL[1] |= ADC14_MCTLN_EOS;
        // Enable interrupts in the ADC AFTER a value is written into MEM[1].
        ADC14->IER0 =  ADC14_IER0_IE1;
        // Enable ADC Interrupt
        NVIC_EnableIRQ(ADC14_IRQn);
        NVIC_SetPriority(ADC14_IRQn, 3);
        // Turn ADC ON
        ADC14->CTL0 |= ADC14_CTL0_ON;
}













