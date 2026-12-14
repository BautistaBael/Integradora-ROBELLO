#include "timer0.h"
#include "adc.h"
// ============================================================================

// Variables globales para contabilizar el tiempo (cada tick ≈ 1 ms según OCR0A)
volatile uint64_t total_ms = 0;
volatile uint64_t tiempoF = 0;

// ============================================================================
//                      CONFIGURACIÓN DEL TIMER 0 (CTC)
// ============================================================================
// Configuración del TIMER0 en modo CTC (1 ms por tick)
void config_TIMER0(void)
{
    TCCR0A = (1 << WGM01);  // Activa el bit CTC (Clear Timer on Compare Match)
    OCR0A = 62;             // Valor de comparación → interrupción cada 1 ms
    TCCR0B = (1 << CS02);   // Prescaler ÷256 → genera interrupciones cada 1 ms
    TIMSK0 = (1 << OCIE0A); // Habilita la interrupción por compare match
}

// Rutina de interrupción del TIMER0
ISR(TIMER0_COMPA_vect)
{
    total_ms++;
}