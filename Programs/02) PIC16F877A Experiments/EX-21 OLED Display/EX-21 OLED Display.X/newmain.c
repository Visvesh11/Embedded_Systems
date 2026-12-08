
// PIC16F877A Configuration Bit Settings

// 'C' source line config statements

// CONFIG
#pragma config FOSC = HS        // Oscillator Selection bits (HS oscillator)
#pragma config WDTE = OFF       // Watchdog Timer Enable bit (WDT disabled)
#pragma config PWRTE = OFF      // Power-up Timer Enable bit (PWRT disabled)
#pragma config BOREN = OFF      // Brown-out Reset Enable bit (BOR disabled)
#pragma config LVP = ON        // Low-Voltage (Single-Supply) In-Circuit Serial Programming Enable bit (RB3 is digital I/O, HV on MCLR must be used for programming)
#pragma config CPD = OFF        // Data EEPROM Memory Code Protection bit (Data EEPROM code protection off)
#pragma config WRT = OFF        // Flash Program Memory Write Enable bits (Write protection off; all program memory may be written to by EECON control)
#pragma config CP = OFF         // Flash Program Memory Code Protection bit (Code protection off)

// #pragma config statements should precede project file includes.
// Use project enums instead of #define for ON and OFF.
#include <xc.h>

// Function to initialize I2C
void I2C_Init()
{
    TRISC3 = 1; // Set SDA and SCL pins as inputs
    TRISC4 = 1;
    SSPCON = 0x28; // Enable I2C Master mode, clock = FOSC/(4 * (SSPADD + 1))
    SSPADD = 0x3f; // For 100kHz clock with 4MHz Fosc
    SSPEN = 1; // Enable I2C
}

// Function to write data to OLED display
void OLED_Write_Data(unsigned char data)
{
    while(SSPIF == 0); // Wait for SSP interrupt flag
    SSPIF = 0; // Clear SSP interrupt flag
    SSPBUF = data; // Write data to SSP buffer
}

// Function to write a command to OLED display
void OLED_Write_Command(unsigned char command)
{
    unsigned char control_byte = 0x00; // Control byte for command
    OLED_Write_Data(control_byte);
    OLED_Write_Data(command);
}

// Function to initialize OLED display
void OLED_Init()
{
    OLED_Write_Command(0xAE); // Display OFF
    OLED_Write_Command(0xD5); // Set display clock divide ratio/oscillator frequency
    OLED_Write_Command(0x80); // Set divide ratio to 1, oscillator frequency to default
    OLED_Write_Command(0xA8); // Set multiplex ratio
    OLED_Write_Command(0x3F); // 64 COM lines
    OLED_Write_Command(0xD3); // Set display offset
    OLED_Write_Command(0x00); // No offset
    OLED_Write_Command(0x40); // Set display start line
    OLED_Write_Command(0x8D); // Charge pump
    OLED_Write_Command(0x14); // Enable charge pump
    OLED_Write_Command(0x20); // Set memory mode
    OLED_Write_Command(0x00); // Horizontal addressing mode
    OLED_Write_Command(0xA1); // Segment remap
    OLED_Write_Command(0xC8); // Com scan direction
    OLED_Write_Command(0xDA); // Set COM pins hardware configuration
    OLED_Write_Command(0x12);
    OLED_Write_Command(0x81); // Set contrast control
    OLED_Write_Command(0xCF); // Set contrast to 255
    OLED_Write_Command(0xD9); // Set pre-charge period
    OLED_Write_Command(0xF1); // Phase 1 period of 15 DCLK, Phase 2 period of 1 DCLK
    OLED_Write_Command(0xDB); // Set VCOMH deselect level
    OLED_Write_Command(0x40); // Set VCOMH to 0.77*Vcc
    OLED_Write_Command(0xA4); // Set entire display ON
    OLED_Write_Command(0xA6); // Set normal display mode
    OLED_Write_Command(0xAF); // Display ON
}

// Function to write a character to OLED display
void OLED_Write_Char(unsigned char ch)
{
    unsigned char i;
    for(i = 0; i < 8; i++)
        OLED_Write_Data(font[ch - 32][i]);
}

// Function to write a string to OLED display
void OLED_Write_String(char *str)
{
    while(*str)
        OLED_Write_Char(*str++);
}

void main()
{
    I2C_Init(); // Initialize I2C
    OLED_Init(); // Initialize OLED display
    
    while(1)
    {
        OLED_Write_Command(0x21); // Set column address
        OLED_Write_Command(0x00); // Column start address
        OLED_Write_Command(0x7F); // Column end address
        OLED_Write_Command(0x22); // Set page address
        OLED_Write_Command(0x00); // Page start address
        OLED_Write_Command(0x07); // Page end address
        
        OLED_Write_String("I.Visvesh"); // Write name to OLED display
        
        __delay_ms(1000); // Delay for visibility
    }
}