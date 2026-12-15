
#include <LPC21XX.h>

#include "delay.h"
#include "can.h"
#include "can_defines.h"
#include "type.h"
#include "lcd.h"
#include "lcd_defines.h"
#include "indicator.h"
#include "i2c.h"
#include "mma7660.h"


// Global variable to store received CAN frame
CANF rxF;


int main()
{
    // Initialize CAN1 peripheral
    can1_init();

    // Initialize external interrupts used for accident/airbag-related interrupt handling
    ext_int_init();

    // Initialize I2C communication required for communication with MMA7660
    i2c_init();

    // Initialize LCD
    lcd_init();

    // Display project information
    lcd_cmd(GOTO_LINE_1_POS_0);
    lcd_str("VEHICLE MONITOR");

    // Initialize MMA7660 accelerometer
    mma7660_init();

    // Display receiver status
    lcd_cmd(GOTO_LINE_2_POS_0);
    lcd_str("CAN RECEIVER");

    delay_ms(1000);

    // Infinite loop
    while(1)
    {
        // Continuously check accelerometer detect accident conditions
        airbag_trigger();

        // Check whether CAN1 has received a message
        if(can1_rx(&rxF))
        {
            // Check received CAN identifier
            // CAN ID 2 is assigned for fuel information
            if(rxF.ID == 2)
            {
                // Move LCD cursor to second line
                lcd_cmd(GOTO_LINE_2_POS_0+9);

                // Display fuel percentage
                lcd_str("FUEL: ");

                // Read fuel percentage from received CAN data
                lcd_int(rxF.DATA2);

                // Display percentage symbol
                lcd_data('%');

                // Clear remaining LCD characters
                lcd_str("    ");
							
							  //delay_ms(2000);
            }
        }
    }
}
