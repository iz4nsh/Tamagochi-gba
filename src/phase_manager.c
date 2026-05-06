/**
 * @file phase_manager.c
 * @brief Implementación del gestor de fases evolutivas
 * 
 * Mantiene el estado global de la fase actual del Tamagotchi
 * y proporciona funciones para inicializar, consultar y avanzar
 * en el ciclo evolutivo.
 * 
 * Requisitos: 4.2, 4.3, 5.1, 5.2, 5.3, 5.4, 5.5
 */

#include "phase_manager.h"

/**
 * @brief Estado global: fase evolutiva actual
 * 
 * Mantiene la fase actual del dinosaurio. Se inicializa a FASE_HUEVO
 * y cicla a través de las 5 fases evolutivas.
 */
static FaseEvolutiva fase_actual = FASE_HUEVO;

void phase_init(void) {
    // Inicializar la fase actual al estado inicial: Huevo
    fase_actual = FASE_HUEVO;
}

FaseEvolutiva phase_get_current(void) {
    // Retornar la fase actual
    return fase_actual;
}

void phase_next(void) {
    // Avanzar a la siguiente fase con módulo 5 para ciclar
    // HUEVO(0) → BEBE(1) → JUVENIL(2) → ADULTO(3) → MUERTO(4) → HUEVO(0)
    fase_actual = (fase_actual + 1) % 5;
}
