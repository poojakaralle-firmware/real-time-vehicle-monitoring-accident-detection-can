#include <LPC21XX.h>
#include "delay.h"
#include "i2c.h"
#include "mma7660.h"
#include"lcd.h"
#include"lcd_defines.h"

#define LED 16           // Define Pin 16 as the Airbag status LED
#define THRESHOLD 10     // Sensitivity limit; higher values require harder impacts to trigger

// Store previous sensor readings to calculate the rate of change (acceleration)
s8 prev_x = 0, prev_y = 0, prev_z = 0;

// Helper function to calculate the absolute value (removes negative signs)
int abs_val(int v)
{
    return (v < 0) ? -v : v;
}

void airbag_trigger(void)
{
    s8 x, y, z;          // Variables to hold current X, Y, Z axis data
    int delta;           // Total magnitude of change across all axes

    IODIR1 |= 1 << LED;  // Set LED pin as output
    IOCLR1 = 1 << LED;   // Ensure LED is OFF initially (assuming active-high)

    // Retrieve current 3-axis acceleration data from the MMA7660 via I2C
    mma7660_read_xyz(&x, &y, &z);

    // Calculate total change by summing the absolute differences of each axis
    delta = abs_val(x - prev_x)
          + abs_val(y - prev_y)
          + abs_val(z - prev_z);

    // If the sudden change exceeds our limit, trigger the airbag response
    if(delta > THRESHOLD)
    {
        IOPIN1 ^= 1 << LED;             // Toggle the LED to indicate deployment
        lcd_cmd(GOTO_LINE_1_POS_0 + 6); // Move LCD cursor to line 1, position 6
        lcd_str("AIR_BAG");             // Print warning message on the display
    }

    // Save current readings to be used as 'previous' values in the next loop iteration
    prev_x = x;
    prev_y = y;
    prev_z = z;

    // Small delay to control the sampling rate (20Hz sampling)
    delay_ms(50);
}

