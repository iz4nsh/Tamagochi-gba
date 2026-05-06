/**
 * @file main.c
 * @brief Programa principal de la prueba de visualización del Tamagotchi GBA
 * 
 * Este programa muestra sprites del dinosaurio Tamagotchi centrados en pantalla
 * con fondo personalizado, cambiando automáticamente cada 2 segundos entre las cinco
 * fases evolutivas: Huevo → Bebé → Juvenil → Adulto → Muerto → (repetir).
 * 
 * Requisitos: 1.1, 1.2, 1.3, 2.1-2.6, 3.1, 3.2, 4.1, 4.2, 4.3, 5.6, 6.1, 6.2
 */

#include "video_system.h"
#include "sprite_system.h"
#include "timer_system.h"
#include "phase_manager.h"
#include "background_system.h"

/**
 * @brief Punto de entrada del programa
 * 
 * Inicializa todos los subsistemas (video, sprites, timer, fases) y ejecuta
 * el loop principal que actualiza el sprite cada 2 segundos siguiendo el
 * ciclo evolutivo del dinosaurio.
 * 
 * @return 0 (nunca alcanzado debido al loop infinito)
 */
int main(void) {
    // Inicialización del sistema de video
    video_init();
    
    // Inicializar fondo
    background_init();
    
    // Carga de sprites en VRAM
    sprites_load_all();
    
    // Inicialización de subsistemas
    timer_init();
    phase_init();
    
    // Mostrar sprite inicial (Huevo)
    sprite_show_centered(phase_get_current());
    
    // Loop principal
    while(1) {
        // Esperar VBlank para sincronización
        video_wait_vblank();
        
        // Actualizar temporizador
        timer_update();
        
        // Verificar si han pasado 2 segundos
        if (timer_elapsed_2_seconds()) {
            // Ocultar sprite actual
            sprite_hide();
            
            // Avanzar a la siguiente fase
            phase_next();
            
            // Mostrar nuevo sprite centrado
            sprite_show_centered(phase_get_current());
            
            // Resetear temporizador
            timer_reset();
        }
    }
    
    return 0;
}
