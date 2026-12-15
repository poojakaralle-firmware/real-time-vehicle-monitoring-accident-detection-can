#include<LPC21XX.h>    // Standard header for NXP LPC21xx ARM7 microcontrollers
#include"type.h"      // Custom data types (e.g., u8, u32)
#include"delay.h"      // Delay function prototypes
#include"can_defines.h" // Bit-mask definitions (e.g., RM_BIT, RD1_PIN_0_25)
#include"can.h"        // CAN structure and function declarations

void can1_init(void)
{
        PINSEL1 |= (RD1_PIN_0_25);
        // Configure P0.25 function to CAN1 Receiver Data pin(RD1)
        C1MOD |= 1 << RM_BIT;
        // Enter Reset Mode to allow register configuration
        AFMR &= ~(1 << ACCOFF_BIT);
        //Enable Acceptance Filter block
        AFMR |= 1 << ACCBP_BIT;
        //Set Acceptance filter to Bypass filter mode to accept all incoming messages (FullCAN mode)
        C1BTR = BTR_LVAL;
        //Set Baud rate, Sync Jump Width, and Sampling points
        C1MOD &= ~(1 << RM_BIT);
        //Exit Reset Mode to start CAN communication
}

void can1_tx(CANF txF)
{
        while(((C1GSR >> TBS1_BIT) & 1) == 0);
        // Wait until Transmit Buffer 1 is released/empty/free
        C1TID1 = txF.ID;
        // Load the 11-bit or 29-bit identifier into the TX register
        C1TFI1 = ((txF.bfv.RTR << RTR_BIT) | (txF.bfv.DLC << DLC_BIT));
        // Set Frame Information: defines if it's a Remote Frame (RTR) and the Data Length (DLC)

        if(txF.bfv.RTR != 1)    //If not a Remote Request, load the payload data
        {
                C1TDA1 = txF.DATA1; // Load first 4 bytes of data
                C1TDB1 = txF.DATA2; // Load remaining 4 bytes of data
        }

        //Command the controller to select Transmission Buffer1 and initiate Transmission
        C1CMR |= ((1 << STB1_BIT) | (1 << TR_BIT));

        // Wait until Transmission is completed successfully
        while(((C1GSR >> TCS1_BIT) & 1) == 0);
}

u8 can1_rx(CANF *rxF)
{
        // Check the Receiver Buffer Status; if bit is 0, no message has arrived
        if(((C1GSR >> RBS_BIT) & 1) == 0)
        {
                return 0; // Return 0 to indicate no data received (non-blocking)
        }

        rxF->ID = C1RID; // Read received CAN ID

        // Extract the RTR bit from the Frame Status register
        rxF->bfv.RTR = ((C1RFS >> RTR_BIT) & 1);

        // Extract the 4-bit Data Length Code (values 0-8)
        rxF->bfv.DLC = ((C1RFS >> DLC_BIT) & 15);

        if(rxF->bfv.RTR == 0) // If it is a Data Frame, copy the received bytes
        {
                rxF->DATA1 = C1RDA; // Read first 4 bytes from RX FIFO
                rxF->DATA2 = C1RDB; // Read remaining 4 bytes from RX FIFO
        }

        // Release the Receive Buffer (ready for next message)
                C1CMR |= (1 << RRB_BIT);

        return 1; // Return 1 to signal successful data retrieval
}

