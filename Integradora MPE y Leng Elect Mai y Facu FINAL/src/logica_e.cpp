
// ============================================================================
//                           INCLUSIONES DE CABECERA
// ============================================================================
#include <Arduino.h>
#include "timer0.h"
#include "adc.h"
#include "funciones_auxiliares.h"
#include "lcd.h"
#include "logica_e.h"
#

// ============================================================================
//                        DECLARACIÓN DE VARIABLES GLOBALES
// ============================================================================

MODOS modo_actual = MODO_NULO;  //! arranca en modo nulo

uint16_t lectura_PC0 = 0; //! Recibe el valor de ADC del canal A0
uint16_t valorAdc = 0;    //! Valor actual del ADC (PC1)


uint16_t valor_tension = 0;  // Valor del ADC en mV para modo D
uint16_t valorAdc_latch = 0; // Valor ADC "latched" en modo A (al presionar)
uint16_t valorAdc_8b = 0;    // Valor del ADC en 8 bits para modo B


uint64_t tempoD = 0;         // Control de tiempo para lectura analógica (cada 10ms)

// ============================================================================
//                            FUNCIONES PRINCIPALES
// ============================================================================

// Permite asignarle un modo según el valor leído en PC0 (rango aproximado de valores)
void detectar_modo(uint16_t recibir)
{
    if (recibir >= 490 && recibir <= 530)   // BA
        modo_actual = MODO_A;
    else if (recibir >= 300 && recibir <= 340)  // Bb
        modo_actual = MODO_B;
    else if (recibir >= 220 && recibir <= 250)  // Bc
        modo_actual = MODO_C;
    else if (recibir >= 160 && recibir <= 190)  // Bd
        modo_actual = MODO_D;
    else
        modo_actual = MODO_NULO;  // ningún botón → estado nulo
}


MODOS modo_anterior; // Latch para detectar cambios de modo


// Permite asignar un modo dependiendo del valor leído por el ADC en A0 cada 10ms
void evaluar_estado(void)
{
    if ((total_ms - tempoD) > 10)
    {
        tempoD = total_ms;
        detectar_modo(lectura_PC0);
    }
}

// Ejecuta la lógica del modo actual (cada case = configuración específica)
//static uint8_t ultimo_modo_leido = 0;
void ejecutar_modo(void)
{
    static uint64_t ultimo_tiempo = 0;

    if ((total_ms - ultimo_tiempo) > 200) // cada 200 ms
    {
        ultimo_tiempo = total_ms;

        switch (modo_actual)
        {
            case MODO_NULO:
                // No hacer nada
                break;

            case MODO_A:
                SET_PIN(PORTB, PB4);
                Tdes += 0.1f;
                break;

            case MODO_B:
                CLEAR_PIN(PORTB, PB4);
                if (Tdes > 0.1f) Tdes -= 0.1f;
                break;

            case MODO_C:
                SET_PIN(PORTB, PB4);
                Terror += 0.1f;
                break;

            case MODO_D:
                SET_PIN(PORTB, PB4);
                if (Terror > 0.1f) Terror -= 0.1f;
                break;
        }
    }
}




