#include <LPC21xx.h>
#include "i2c.h"
#include "mma7660.h"
#include "delay.h"

// Register Addresses for the MMA7660 sensor
#define XOUT 0x00    // 6-bit output value for X-axis
#define YOUT 0x01    // 6-bit output value for Y-axis
#define ZOUT 0x02    // 6-bit output value for Z-axis
#define MODE 0x07    // Mode register (Controls Standby/Active states)

// Reads a single byte from a specific internal register of the MMA7660
static u8 mma_read_reg(u8 reg)
{
    u8 data;

    i2c_start();                    // Generate I2C Start condition
    i2c_write(MMA7660_ADDR << 1);   // Send Slave Address with Write bit (0)
    i2c_write(reg);                 // Send the address of the register to read

    i2c_restart();                  // Repeated Start to switch from Write to Read
    i2c_write((MMA7660_ADDR << 1) | 1); // Send Slave Address with Read bit (1)

    data = i2c_nack();              // Read the data byte and send NACK (end of read)
    i2c_stop();                     // Generate I2C Stop condition

    return data;
}

// Writes a single byte to a specific internal register
static void mma_write_reg(u8 reg, u8 value)
{
    i2c_start();                    // Open communication
    i2c_write(MMA7660_ADDR << 1);   // Target the sensor in Write mode
    i2c_write(reg);                 // Specify the target register
    i2c_write(value);               // Send the data byte
    i2c_stop();                     // Close communication
}

void mma7660_init(void)
{
    delay_ms(50);                   // Wait for sensor power-up stabilization

    mma_write_reg(MODE, 0x00);      // Set to Standby mode (required to change settings)

        delay_ms(50);

        mma_write_reg(MODE, 0x01);      // Set to Active mode to start sensing/sampling
        delay_ms(50);
}

void mma7660_read_xyz(s8 *x, s8 *y, s8 *z)
{
    // Read 6-bit raw data and perform 2's complement sign extension to 8-bit
    // Shifting left by 2 and then right by 2 preserves the sign bit for negative values
    *x = (s8)(mma_read_reg(XOUT) << 2) >> 2;
    *y = (s8)(mma_read_reg(YOUT) << 2) >> 2;
    *z = (s8)(mma_read_reg(ZOUT) << 2) >> 2;
}

