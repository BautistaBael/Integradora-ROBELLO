#ifndef LCD_H
#define LCD_H

#include <Arduino.h>

#ifndef D4
#define D4 2
#endif
#ifndef D5
#define D5 3
#endif
#ifndef D6
#define D6 4
#endif
#ifndef D7
#define D7 5
#endif
#ifndef rs
#define rs 6
#endif
#ifndef en
#define en 7
#endif

// Prototipos públicos
void lcdinit2(unsigned char lineas);
void lcdcontrol2(unsigned char d);
void lcddato2(unsigned char d);
void lcdwritestr2(const char *str);           // aceptar const char *
void lcdgotoxy2(unsigned char x, unsigned char y);
void retardo(unsigned long r);

#endif // LCD_H