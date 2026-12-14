#include <Arduino.h> 
#include "funciones_auxiliares.h"
#include "lcd.h"
#include <stdio.h>
#include "adc.h"
#include "logica_e.h"
#include "timer0.h"
#include "fserieatmega.h"
char V1[10];

void procesarSerial() {
    if (Serial.available()) {
        char comando = Serial.read();

        if (comando == 'M') {
            // leer consigna
            float nuevoTdes = Serial.parseFloat();
            Tdes = nuevoTdes;
        }
        else if (comando == 'P') {
            // leer tolerancia
            float nuevoTerr = Serial.parseFloat();
            Terror = nuevoTerr;
        }
        else if (comando == 'S') {
            // enviar datos: 6 bytes
            uint16_t adcVal = valorAdc;
            uint16_t tdesVal = (uint16_t)(Tdes * 10);
            uint16_t terrVal = (uint16_t)(Terror * 10);

            Serial.write((adcVal >> 8) & 0xFF);
            Serial.write(adcVal & 0xFF);
            Serial.write((tdesVal >> 8) & 0xFF);
            Serial.write(tdesVal & 0xFF);
            Serial.write((terrVal >> 8) & 0xFF);
            Serial.write(terrVal & 0xFF);
        }
    }
}

int main(void)
{
    init();
    lcdinit2(2);
    config_TIMER0();
    config_ADC();
    sei();

    DDRB |= (1 << PB0) | (1 << PB1);

    Serial.begin(1000000);   // igual que en Code::Blocks

    while (1)
    {
        evaluar_estado();
        ejecutar_modo();

        float Tact = (valorAdc * 200.0f) / 1023.0f;

        mostrarPantalla(Tact, Tdes, Terror);
        controlTemperatura(Tact, Tdes, Terror);

        procesarSerial();   // <-- integración con PC
    }
}



// Proximo paso: incrementa/decrementar valores de Tdes y Terror con los botones
// mediante la red resistiva del TP2 
//! Animos! Falta menos! :D LOGRADO!