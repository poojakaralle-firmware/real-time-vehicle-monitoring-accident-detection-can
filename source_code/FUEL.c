#include<LPC21xx.h>
#include"type.h"
#include"delay.h"
#include"fuel_defines.h"

void adc_init(void)
{
    // Clear bits 22-29 in PINSEL1 to reset pin functions for P0.27 to P0.30
    PINSEL1 &=~(0xff << 22);

    // Configure P0.27 as AIN0 and P0.28 as AIN1 (Analog Input mode)
    PINSEL1 |= (AIN0_0_27) | (AIN1_0_28);

    // Set ADC clock frequency and power up the ADC module (PDN bit)
    ADCR |= (CLK_DIV << CLK_DIV_BITS) | (1 << PDN_BIT);
}

void read_adc_value(u32 ch_no, u32 *dVal, f32 *eAr)
{
    // Clear the channel selection bits (0-7) before selecting a new channel
    ADCR &= 0xffffff00;

    // Select the desired ADC channel and trigger the start of conversion
    ADCR |= (1 << ch_no) | (1 << CONV_START_BITS);

    // Short hardware delay to allow the conversion circuitry to stabilize
    delay_us(3);

    // Poll the DONE bit in the ADDR register until conversion is complete
    while(((ADDR >> DONE_BIT) & 1) == 0);

    // Stop the conversion process to save power/reset logic
    ADCR &=~ (1 << CONV_START_BITS);

    // Extract the 10-bit digital result (0-1023) from the result bits
    *dVal = ((ADDR >> RESULT_BITS) & 1023);

    // Map the 10-bit digital value back to a voltage (0V - 3.3V range)
    *eAr = (*dVal * (3.3 / 1023));
}

