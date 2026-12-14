#ifndef TIMER0_H
#define TIMER0_H

#include <Arduino.h>   // incluir fuera de extern "C"

#ifdef __cplusplus
extern "C" {
#endif

extern volatile uint64_t total_ms;   // usar 32 bits suele ser suficiente y ocupa menos
extern volatile uint64_t tiempoF;

void config_TIMER0(void); // Configura el Timer0 para generar una interrupción cada 1 ms

#ifdef __cplusplus
}
#endif

#endif // TIMER0_H