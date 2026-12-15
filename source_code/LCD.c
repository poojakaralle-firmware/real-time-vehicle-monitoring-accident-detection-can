#include<LPC21xx.h>
#include"delay.h"
#include"type.h"
#include"defines.h"
#include"lcd.h"
#include"lcd_defines.h"

void lcd_init(void)
{
  // Configure Data pins (8-bit) and Control pins (RS, RW, EN) as Output
  IODIR0|=(0xff << LCD_DATA)|(1<<RS)|(1<<RW)|(1<<EN);

  // Power-on delay: LCD needs time to stabilize internally
  delay_ms(20);

  // Software Reset sequence for 8-bit mode (Standard Hitachi HD44780 procedure)
  lcd_cmd(0x30);
  delay_ms(8);
  lcd_cmd(0x30);
  delay_ms(1);
  lcd_cmd(0x30);
  delay_ms(1);

  lcd_cmd(0x38); // Function Set: 8-bit mode, 2-line display, 5x7 dots
  lcd_cmd(0x10); // Shift cursor to the left
  lcd_cmd(0x01); // Clear display screen
  lcd_cmd(0x06); // Entry Mode: Increment cursor (Move right)
  lcd_cmd(0x0f); // Display ON, Cursor ON, Blinking ON
  lcd_cmd(GOTO_LINE_1_POS_0); // Set cursor to starting position
}

void lcd_disp(u8 val)
{
        IOCLR0=1<<RW;               // Set RW to 0 for Write operation
        WRITEBYTE(IOPIN0,LCD_DATA,val); // Place 8-bit data/command onto the bus

        IOSET0=1<<EN;               // High-to-Low pulse on Enable pin to latch data
        delay_us(2);                // Maintain pulse width (min 450ns required)
        IOCLR0=1<<EN;
        delay_ms(2);                // Execution time for most LCD instructions
}

void lcd_cmd(u8 cmd)
{
        IOCLR0=1<<RS;               // RS=0: Select Instruction Register (Command mode)
        lcd_disp(cmd);
}

void lcd_char(s8 dat)
{
        IOSET0=1<<RS;               // RS=1: Select Data Register (Character mode)
        lcd_disp(dat);
}

void lcd_str(s8 *ptr)
{
        while(*ptr)                 // Loop until null terminator is reached
        {
                lcd_char(*ptr++);       // Send current character and move to next memory address
        }
}

void lcd_int(s32 num)
{
        s8 a[10], i=0;

        if(num==0)
                lcd_char('0');          // Handle zero explicitly
        else
        {
                if(num<0)               // Handle negative numbers
                {
                        lcd_char('-');
                        num=-num;
                }
                while(num)              // Extract digits in reverse order
                {
                        a[i++]=num%10+48;   // Convert digit to ASCII
                        num/=10;
                }
                --i;
                for(;i>=0;i--)          // Print digits in correct left-to-right order
                        lcd_char(a[i]);
        }
}

void lcd_f32(f32 num, u32 nDP)
{
        s32 n, i;
        if(num < 0 )                // Sign handling
        {
                lcd_char('-');
                num = -num;
        }

        n = num;                    // Extract integer part
        lcd_int(n);
        lcd_char('.');              // Decimal separator

        for(i = 0; i <= nDP ; i++)  // Extract fractional part based on requested precision
        {
                num = (num - n) * 10;
                n = num;
                lcd_char(n + 48);       // Print current fractional digit
        }
}

void WriteToCGRAM(void)
{
        s8 i, a[]={0x00,0x1f,0x11,0x11,0x11,0x1f,0x00,0x00}; // Bit pattern for custom char

        lcd_cmd(0x40);              // Set CGRAM address (0x40 is the start of CGRAM)

        for(i=0; i<8; i++)          // Store 8 rows of the custom pixel pattern
                lcd_char(a[i]);
}

void lcd_hex(u8 data)
{
        u8 up, low;
        up = (data >> 4) & 0x0f;    // Extract high nibble
        low = data & 0x0f;          // Extract low nibble

        // Convert nibbles to ASCII (0-9 or A-F)
        if(up < 10) lcd_char(up + '0'); else lcd_char(up - 10 + 'A');
        if(low < 10) lcd_char(low + '0'); else lcd_char(low - 10 + 'A');
}

void lcd_hex_data(u32 value)
{
        lcd_str("0x");              // Hex prefix
        lcd_hex((value >> 24) & 0xff); // Send Most Significant Byte
        lcd_hex((value >> 16) & 0xff);
        lcd_hex((value >> 8) & 0xff);
        lcd_hex(value & 0xff);         // Send Least Significant Byte
}

