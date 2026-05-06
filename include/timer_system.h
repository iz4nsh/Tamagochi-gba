#ifndef TIMER_SYSTEM_H
#define TIMER_SYSTEM_H

#include <stdbool.h>

/**
 * @file timer_system.h
 * @brief Sistema de temporización basado en frames para el Tamagotchi GBA
 * 
 * Este módulo proporciona funciones para medir el tiempo transcurrido
 * contando frames. El GBA corre a ~60 FPS (59.73 Hz), por lo que
 * 120 frames equivalen aproximadamente a 2 segundos.
 */

/**
 * @brief Inicializa el sistema de tiempo
 * 
 * Resetea el contador de frames a 0. Debe llamarse una vez
 * al inicio del programa antes de usar otras funciones del timer.
 * 
 * Requisitos: 4.1, 6.1
 */
void timer_init(void);

/**
 * @brief Actualiza el contador de frames
 * 
 * Incrementa el contador de frames en 1. Debe llamarse una vez
 * por frame, típicamente después de video_wait_vblank().
 * 
 * Requisitos: 4.1, 6.1
 */
void timer_update(void);

/**
 * @brief Verifica si han transcurrido 2 segundos
 * 
 * Retorna true si el contador de frames ha alcanzado o superado
 * 120 frames (aproximadamente 2 segundos a 60 FPS).
 * 
 * @return true si han pasado 2 segundos, false en caso contrario
 * 
 * Requisitos: 4.1, 6.1
 */
bool timer_elapsed_2_seconds(void);

/**
 * @brief Resetea el temporizador
 * 
 * Reinicia el contador de frames a 0. Debe llamarse después de
 * detectar que han pasado 2 segundos para comenzar un nuevo ciclo.
 * 
 * Requisitos: 4.1, 6.1
 */
void timer_reset(void);

#endif // TIMER_SYSTEM_H
