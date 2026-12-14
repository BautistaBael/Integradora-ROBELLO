#ifndef funciones_auxiliares_H
#define funciones_auxiliares_H

#include <Arduino.h>   // incluir fuera de extern "C"

#ifdef __cplusplus
extern "C" {
#endif


extern float Tact; // temperatura actual medida
extern float Tdes;
extern float Terror;

#define SET_PIN(PORT, PIN) (PORT |= (1 << (PIN)))
#define CLEAR_PIN(PORT, PIN) (PORT &= ~(1 << (PIN)))


void mostrarPantalla(float Tact, float Tdes, float Terror);
void Enterizar_Nro(float num, char txt[]);
void controlTemperatura(float Tact, float Tdes, float Terror);


#ifdef __cplusplus
}
#endif

#endif // adc_H