#include<LPC21XX.h>
#include"delay.h"
#include"can.h"
#include"can_defines.h"
#include"type.h"
#include"lcd.h"
#include"lcd_defines.h"

#define TX_LED 18

// ISR for External Interrupt 0 (EINT0) - Triggered when a specific button/event occurs
void eint0_isr(void) __irq
{
        CANF txF; // Create a CAN frame structure instance

        IODIR0 |= 1 << TX_LED; // Cfg the LED pin is set as an output

        txF.ID = 1;            // Set Message Identifier to 1
        txF.bfv.RTR = 0;       // Set as a Data Frame
        txF.DATA1 = 0x01;      // Load payload data (Command 1)
        txF.bfv.DLC = 1;       // Define Data Length as 1 bytes

        can1_tx(txF);          // Transmit the frame via CAN1
        IOPIN0 ^= 1 << TX_LED; // Toggle LED to provide visual feedback of transmission

    lcd_cmd(GOTO_LINE_2_POS_0); // Move LCD cursor to start of second line
    lcd_str(">      ");         // Display a visual indicator (Right arrow) on LCD

        EXTINT = 1<<0;   // Clear the EINT0 interrupt flag to allow future interrupts
        VICVectAddr = 0; // Update priority hardware to signal end of interrupt execution
}

// ISR for External Interrupt 2 (EINT2) - Typically used for a second control input
void eint2_isr(void) __irq
{
        CANF txF;

        IODIR0 |= 1 << TX_LED;

        txF.ID = 1;
        txF.bfv.RTR = 0;
        txF.DATA1 = 0x02;      // Load payload data (Command 2)
        txF.bfv.DLC = 2;

        can1_tx(txF);          // Transmit the frame via CAN1
        IOPIN0 ^= 1 << TX_LED; // Toggle LED status

        lcd_cmd(GOTO_LINE_2_POS_0);
    lcd_str("<      ");         // Display a visual indicator (Left arrow) on LCD

        EXTINT = 1<<2;         // Clear the EINT2 interrupt flag
        VICVectAddr = 0;       // Acknowledge interrupt completion to the VIC
}

void ext_int_init(void)
{
    // Configure P0.1 as EINT0 and P0.7 as EINT2 using Pin Select Register
        PINSEL0 |= EINT0_0_1 | EINT2_0_7;

    // Enable the specific interrupt channels in the Vectored Interrupt Controller
        VICIntEnable = 1 << EINT0_VIC_CHNO | 1 << EINT2_VIC_CHNO;

    // Slot 0: Assign EINT0 to the highest priority interrupt slot and enable it
        VICVectCntl0 = (1 << 5) | EINT0_VIC_CHNO;
        VICVectAddr0 = (s32) eint0_isr; // Map the ISR function address to Slot 0

    // Slot 1: Assign EINT2 to the next priority interrupt slot
        VICVectCntl1 = (1 << 5) | EINT2_VIC_CHNO;
        VICVectAddr1 = (s32) eint2_isr; // Map the ISR function address to Slot 1

    // Set EINT0 and EINT2 to be Edge-Triggered instead of Level-Triggered
        EXTMODE = 1 << 0 | 1 << 2;

        // Note: EXTPOLLAR is 0 by default, meaning interrupts trigger on the Falling Edge
}


