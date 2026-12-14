#include <Arduino.h>
#include "funciones_auxiliares.h"
#include "lcd.h"
#include <stdio.h>
#include "adc.h"

float Tact, Tdes = 22.0, Terror = 1.5;

void Enterizar_Nro(float num, char txt[])
{
    if (num < 0)
        num = 0;
    if (num > 99.9f)
        num = 99.9f; // protección

    int entero = (int)num;                // parte entera
    int dec = (int)((num - entero) * 10); // un decimal exacto

    // corregir decimales negativos por ruido flotante
    if (dec < 0)
        dec = 0;
    if (dec > 9)
        dec = 9;

    txt[0] = (entero / 10) + '0';
    txt[1] = (entero % 10) + '0';
    txt[2] = '.';
    txt[3] = dec + '0';
    txt[4] = '\0';
}

void mostrarPantalla(float Tact, float Tdes, float Terror)
{
    static uint8_t primero = 1;
    static float last_Tact = -1000, last_Tdes = -1000, last_Terror = -1000;

    char b1[6], b2[6], b3[6];

    Enterizar_Nro(Tact, b1);
    Enterizar_Nro(Tdes, b2);
    Enterizar_Nro(Terror, b3);

    // ====== SOLO LA PRIMER VEZ: TITULOS ======
    if (primero)
    {
        lcdgotoxy2(1, 1);
        lcdwritestr2("Tact");
        lcdgotoxy2(6, 1);
        lcdwritestr2("Tdes");
        lcdgotoxy2(11, 1);
        lcdwritestr2("Terr");
        primero = 0;
    }

    // ====== TACT ======
    if (Tact != last_Tact)
    {
        lcdgotoxy2(1, 2);
        lcdwritestr2("     "); 
        lcdgotoxy2(1, 2);
        lcdwritestr2(b1);
        last_Tact = Tact;
    }

    // ====== TDES ======
    if (Tdes != last_Tdes)
    {
        lcdgotoxy2(6, 2);
        lcdwritestr2("     ");
        lcdgotoxy2(6, 2);
        lcdwritestr2(b2);
        last_Tdes = Tdes;
    }

    // ====== TERROR ======
    if (Terror != last_Terror)
    {
        lcdgotoxy2(11, 2);
        lcdwritestr2("     ");
        lcdgotoxy2(11, 2);
        lcdwritestr2(b3);
        last_Terror = Terror;
    }
}

void controlTemperatura(float Tact, float Tdes, float Terror) // Logica de control de las temperaturas
{
    if (Tact < (Tdes - Terror))
    {
        // demasiado frío → calefactor ON, ventilador OFF
        SET_PIN(PORTB, PB1);
        CLEAR_PIN(PORTB, PB0);
    }
    else if (Tact > (Tdes + Terror))
    {
        // demasiado caliente → ventilador ON, calefactor OFF
        SET_PIN(PORTB, PB0);
        CLEAR_PIN(PORTB, PB1);
    }
    else
    {
        // dentro del rango → ambos OFF
        CLEAR_PIN(PORTB, PB0);
        CLEAR_PIN(PORTB, PB1);
    }
}
