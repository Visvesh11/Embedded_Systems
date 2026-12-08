#ifndef  LCD_H
#define LCD_H

#include <xc.h>
void lcd_init();
void cmd(unsigned char a);
void dat(unsigned char b);
void show(unsigned char *s);

#endif	