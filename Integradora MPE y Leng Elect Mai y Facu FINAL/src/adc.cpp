
// ============================================================================// ============================================================================
//                                   INCLUDES
// ============================================================================
#include <Arduino.h>
#include "adc.h"
#include "lcd.h"
#include "logica_e.h"
// ============================================================================
//                            VARIABLES GLOBALES
// ============================================================================

uint16_t previoAdc_mv = 0; // guarda el valor previo del ADC para el voltimetro 0 a 5V


char letra[10]; //! variable para mostrar en LCD




// Variables para la alternacion de canales (PC0 y PC1)
// Variables internas de la lógica de interrupción
volatile uint8_t canal_actual = 0;   // 0 → PC0, 1 → PC1
volatile bool dato_anterior = false; // Para descartar lecturas con valores antiguos

// ============================================================================

// ============================================================================
//                 CONFIGURACIÓN DEL CONVERSOR ANALÓGICO (ADC)
// ============================================================================
// Configura el ADC en modo free-running y habilita interrupción al completar
void config_ADC(void)
{
    // Referencia AVcc, canal inicial PC0
    ADMUX = (1 << REFS0);
    SET_Canal_ADC(0);

    // Habilito ADC, interrupción al finalizar, Free‐Running, prescaler 128
    ADCSRA = (1 << ADEN) | (1 << ADIE) | (1 << ADATE) |
             (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);

    // Arranco la primera conversión
    ADCSRA |= (1 << ADSC);
}

// Cambia el canal de lectura del ADC (en A0 si canal=0 o en A1 si canal=1)
void SET_Canal_ADC(uint8_t canal)
{
    ADMUX = (ADMUX & 0xF0) | (canal & 0x0F);
}
// ============================================================================
//                  RUTINA DE INTERRUPCIÓN DEL CONVERSOR ADC
// ============================================================================
// Se ingresa a esta rutina si se completó una conversión ADC
ISR(ADC_vect)
{
    
    // Tras cambiar de canal, el primer resultado es basura → lo descartamos
    if (dato_anterior == true)
    {
        dato_anterior = false; // Ahora sí: el próximo valor será válido
    }
    else
    {
        // Guardar lectura del ADC en la variable correspondiente
        if (canal_actual == 0) // canal_actual = 0 → lectura de botones
        {
            lectura_PC0 = ADC;
        }
        else // canal_actual = 1 → lectura del potenciómetro
        {
            valorAdc = ADC;
        }

        // Cambiar de canal para la próxima conversión
        canal_actual ^= 1;           // Oscila entre 0 ↔ 1
        SET_Canal_ADC(canal_actual); // Configura ADMUX en A0 o A1

        dato_anterior = true; // El siguiente dato será descartado por seguridad
    }
}
// ============================================================================

void ejecutar_vumetro(void) //? Muestra en la fila de arriba el valor del ADC en mV
{
    if (previoAdc_mv != valorAdc)
    {
        previoAdc_mv = valorAdc;

        valor_tension = (valorAdc * 100.0f) / 1023.0f;
        
        // Valor en TEMPERATURA
        lcdgotoxy2(10, 1);                   // Posiciona el cursor en la fila 1, columna 10
        lcdwritestr2("      ");              // Para borrar el valor anterior
        lcdgotoxy2(10, 1);                   // Posiciona el cursor en la fila 1, columna 10
        sprintf(letra, "%d", valor_tension); // Convierte el valor numérico a caracter para interpretarlo en el LCD
        lcdwritestr2(letra);                 // Muestra el valor del contador en el LCD
    }
}
// ============================================================================