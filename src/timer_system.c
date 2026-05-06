/**
 * @file timer_system.c
 * @brief Implementación del sistema de temporización basado en frames
 * 
 * Este módulo implementa un temporizador simple que cuenta frames
 * para medir intervalos de tiempo. A 60 FPS, 120 frames = 2 segundos.
 */

#include "timer_system.h"

// Constantes
#define FRAMES_PER_2_SECONDS 120  // 60 FPS * 2 segundos = 120 frames

// Estado interno del temporizador
static unsigned int frame_counter = 0;

/**
 * @brief Inicializa el sistema de tiempo
 * 
 * Resetea el contador de frames a 0.
 * 
 * Requisitos: 4.1, 6.1
 */
void timer_init(void) {
    frame_counter = 0;
}

/**
 * @brief Actualiza el contador de frames
 * 
 * Incrementa el contador de frames en 1. Esta función debe ser
 * llamada una vez por frame en el loop principal.
 * 
 * Requisitos: 4.1, 6.1
 */
void timer_update(void) {
    frame_counter++;
}

/**
 * @brief Verifica si han transcurrido 2 segundos
 * 
 * Compara el contador de frames con el umbral de 120 frames.
 * 
 * @return true si frame_counter >= 120, false en caso contrario
 * 
 * Requisitos: 4.1, 6.1
 */
bool timer_elapsed_2_seconds(void) {
    return frame_counter >= FRAMES_PER_2_SECONDS;
}

/**
 * @brief Resetea el temporizador
 * 
 * Reinicia el contador de frames a 0 para comenzar un nuevo
 * ciclo de medición.
 * 
 * Requisitos: 4.1, 6.1
 */
void timer_reset(void) {
    frame_counter = 0;
}
