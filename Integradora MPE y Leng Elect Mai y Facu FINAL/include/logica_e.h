// MEF 

#ifndef logica_e_H  
#define logica_e_H

#ifdef __cplusplus
extern "C" {

#endif
#include <Arduino.h>

typedef enum {
    MODO_NULO,   // 0 → estado inicial, no hace nada
    MODO_A,      // 1
    MODO_B,      // 2
    MODO_C,      // 3
    MODO_D       // 4
} MODOS;

// Prototipo de funciones 
extern uint16_t valor_tension;
extern uint64_t tempoD;

extern uint16_t valorAdc; // Recibe el valor de ADC del canal A1 
extern uint16_t lectura_PC0; // Recibe el valor de ADC del canal A0

void ejecutar_modo(void);
void detectar_modo(uint16_t recibir);
void evaluar_estado(void);



#ifdef __cplusplus
}
#endif
#endif
