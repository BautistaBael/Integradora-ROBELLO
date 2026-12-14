#ifndef adc_H
#define adc_H

#include <Arduino.h>   // incluir fuera de extern "C"

#ifdef __cplusplus
extern "C" {
#endif

extern uint16_t previoAdc_mv; // guarda el valor previo del ADC para el voltimetro 0 a 5V
extern uint16_t valor_tension;

extern char letra[10]; //! variable para mostrar en LCD



// Prototipos de funciones
void config_ADC(void); // Configura el ADC para muestrear en Free Running el canal ADC1 (PC1)
void ejecutar_vumetro(void); // Actualiza el valor del voltímetro en el LCD si hubo un cambio significativo
void SET_Canal_ADC(uint8_t canal); // Cambia el canal de lectura del ADC (0=PC0, 1=PC1)



#ifdef __cplusplus
}
#endif

#endif // adc_H