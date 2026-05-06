#ifndef PHASE_MANAGER_H
#define PHASE_MANAGER_H

#include "sprite_system.h"

/**
 * @file phase_manager.h
 * @brief Gestor de fases evolutivas del Tamagotchi
 * 
 * Este módulo controla el ciclo evolutivo del dinosaurio,
 * gestionando la transición entre las diferentes fases:
 * HUEVO → BEBE → JUVENIL → ADULTO → MUERTO → HUEVO (ciclo)
 * 
 * Requisitos: 4.2, 4.3, 5.1, 5.2, 5.3, 5.4, 5.5
 */

/**
 * @brief Inicializa el gestor de fases
 * 
 * Establece la fase actual a FASE_HUEVO, que es el estado
 * inicial del ciclo evolutivo del Tamagotchi.
 * 
 * Requisitos: 4.2
 */
void phase_init(void);

/**
 * @brief Obtiene la fase evolutiva actual
 * 
 * @return La fase evolutiva actual del dinosaurio
 * 
 * Requisitos: 5.1, 5.2, 5.3, 5.4, 5.5
 */
FaseEvolutiva phase_get_current(void);

/**
 * @brief Avanza a la siguiente fase en el ciclo evolutivo
 * 
 * Incrementa la fase actual y aplica módulo 5 para ciclar
 * automáticamente de FASE_MUERTO de vuelta a FASE_HUEVO.
 * 
 * Secuencia: HUEVO(0) → BEBE(1) → JUVENIL(2) → ADULTO(3) → MUERTO(4) → HUEVO(0)
 * 
 * Requisitos: 4.2, 4.3
 */
void phase_next(void);

#endif // PHASE_MANAGER_H
