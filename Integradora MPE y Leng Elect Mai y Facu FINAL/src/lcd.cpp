#include "lcd.h"

// RMAX como static para que no sea visible en otros TUs
static int RMAX = 400;

void retardo(unsigned long r)
{
    delayMicroseconds(r);
}

void lcdinit2(unsigned char lineas)
{
    int i;
    pinMode(D4, OUTPUT);
    pinMode(D5, OUTPUT);
    pinMode(D6, OUTPUT);
    pinMode(D7, OUTPUT);
    pinMode(rs, OUTPUT);
    pinMode(en, OUTPUT);

    lcdcontrol2(0x2);

    if (lineas == 1) lcdcontrol2(0x24);
    if (lineas == 2) lcdcontrol2(0x28);

    lcdcontrol2(0x0C);
    lcdcontrol2(0x06);
    lcdcontrol2(0x80);

    for (i = 0; i < 80; ++i) {
        lcddato2(' ');
        retardo(3000);
    }
}

void lcdcontrol2(unsigned char d)
{
    unsigned char d1;
    digitalWrite(rs, LOW);
    digitalWrite(en, HIGH);

    d1 = (d >> 4) & 0x0F;
    digitalWrite(D4, (d1 & 1) ? HIGH : LOW);
    digitalWrite(D5, (d1 & 2) ? HIGH : LOW);
    digitalWrite(D6, (d1 & 4) ? HIGH : LOW);
    digitalWrite(D7, (d1 & 8) ? HIGH : LOW);

    retardo(RMAX);
    digitalWrite(en, LOW);
    retardo(RMAX);
    digitalWrite(en, HIGH);

    d1 = d & 0x0F;
    digitalWrite(D4, (d1 & 1) ? HIGH : LOW);
    digitalWrite(D5, (d1 & 2) ? HIGH : LOW);
    digitalWrite(D6, (d1 & 4) ? HIGH : LOW);
    digitalWrite(D7, (d1 & 8) ? HIGH : LOW);

    retardo(RMAX);
    digitalWrite(en, LOW);
    retardo(RMAX);
}

void lcddato2(unsigned char d)
{
    unsigned char d1;
    digitalWrite(rs, HIGH);
    digitalWrite(en, HIGH);

    d1 = (d >> 4) & 0x0F;
    digitalWrite(D4, (d1 & 1) ? HIGH : LOW);
    digitalWrite(D5, (d1 & 2) ? HIGH : LOW);
    digitalWrite(D6, (d1 & 4) ? HIGH : LOW);
    digitalWrite(D7, (d1 & 8) ? HIGH : LOW);

    retardo(RMAX);
    digitalWrite(en, LOW);
    retardo(RMAX);
    digitalWrite(en, HIGH);

    d1 = d & 0x0F;
    digitalWrite(D4, (d1 & 1) ? HIGH : LOW);
    digitalWrite(D5, (d1 & 2) ? HIGH : LOW);
    digitalWrite(D6, (d1 & 4) ? HIGH : LOW);
    digitalWrite(D7, (d1 & 8) ? HIGH : LOW);

    retardo(RMAX);
    digitalWrite(en, LOW);
    retardo(RMAX);
}

void lcdgotoxy2(unsigned char x, unsigned char y)
{
    unsigned char dir = 0;
    if ((x > 0) && (y > 0))
        dir = (0x40 * (y - 1)) | (0x80 + x - 1);
    lcdcontrol2(dir);
}

void lcdwritestr2(const char *str)
{
    unsigned char c = 0;
    while (str[c] != '\0') {
        lcddato2((unsigned char)str[c]);
        c++;
    }
}