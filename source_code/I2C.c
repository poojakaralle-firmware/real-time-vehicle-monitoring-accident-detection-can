#include<LPC21xx.h>
#include"delay.h"
#include"type.h"
#include"defines.h"
#include"i2c_defines.h"
#include"mma7660.h"

void i2c_init(void)
{
        // Configure P0.2 as SCL and P0.3 as SDA for I2C communication
        PINSEL0 |= (SCL_0_2 | SDA_0_3);

        // Set I2C bit rate by defining High and Low duty cycles of the clock
        I2SCLH = DIVIDER;
        I2SCLL = DIVIDER;

        // Power up and enable the I2C hardware block
        I2CONSET = 1 << I2EN_BIT;
}

void i2c_start(void)
{
        // Trigger a START condition on the bus
        I2CONSET = 1 << STA_BIT;

        // Wait for the SI (Interrupt) flag to confirm START was successfully sent
        while(READBIT(I2CONSET,SI_BIT)==0);

        // Clear the START bit to prevent repeated start conditions
        I2CONCLR = 1 << STAC_BIT;
}

void i2c_restart(void)
{
        // Re-issue START bit for a Repeated Start (used for switching Read/Write modes)
        I2CONSET = 1 << STA_BIT;

        // Clear SI flag to proceed with the hardware state machine
        I2CONCLR = 1 << SIC_BIT;

        // Wait for hardware confirmation of the Repeated Start
        while(READBIT(I2CONSET , SI_BIT) == 0);

        // Clean up the START control bit
        I2CONCLR = 1 << STAC_BIT;
}

void i2c_stop(void)
{
        // Generate a STOP condition to release the I2C bus
        I2CONSET = 1 << STO_BIT;

        // Clear SI flag to actually execute the stop sequence
        I2CONCLR = 1 << SIC_BIT;
}

void i2c_write(u8 dat)
{
        // Load the 8-bit data (or slave address) into the data register
        I2DAT = dat;

        // Clear SI bit to initiate the physical shifting of data onto the bus
        I2CONCLR = 1 << SIC_BIT;

        // Wait until the byte is fully transmitted and ACK/NACK is received
        while(READBIT(I2CONSET,SI_BIT) == 0);
}

u8 i2c_nack(void)
{
        // Clear SI bit to start receiving a byte; AA is not set, so NACK is sent after
        I2CONCLR  = 1 << SIC_BIT;

        // Wait for the hardware to finish receiving the byte
        while(READBIT(I2CONSET ,SI_BIT) == 0);

        // Return the byte received from the slave
        return I2DAT;
}

u8 i2c_mack(void)
{
        // Enable Assert Acknowledge (AA) to automatically send an ACK after receiving
        I2CONSET = 1 << AA_BIT;

        // Clear SI bit to trigger the data reception
        I2CONCLR = 1 << SIC_BIT;

        // Wait for the full byte to be shifted in
        while(READBIT(I2CONSET,SI_BIT) == 0);

        // Clear AA bit to reset the acknowledge logic for the next operation
        I2CONCLR = 1 << AAC_BIT;

        // Return the received data
        return I2DAT;
}

