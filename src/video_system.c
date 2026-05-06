/**
 * @file video_system.c
 * @brief Implementación del sistema de video para GBA
 */

#include <gba.h>
#include "video_system.h"

/**
 * @brief Inicializa el sistema de video del GBA
 * 
 * Configura REG_DISPCNT con:
 * - MODE_0: Modo de tiles con 4 backgrounds disponibles
 * - OBJ_ENABLE: Habilita el sistema de sprites (objetos)
 * - OBJ_1D_MAP: Mapeo 1D de sprites (tiles secuenciales)
 * 
 * El modo 0 es el modo estándar de tiles que permite usar sprites
 * y backgrounds simultáneamente.
 */
void video_init(void) {
    // Configurar Modo 0: tile-based (método original de GBA)
    SetMode(MODE_0 | OBJ_ENABLE | OBJ_1D_MAP | BG0_ENABLE);
}

/**
 * @brief Establece el color de fondo a negro
 * 
 * El backdrop color es el color que se muestra cuando no hay
 * ningún background o sprite visible en un píxel dado.
 * 
 * En formato RGB555 del GBA:
 * - 0x0000 = Negro (R=0, G=0, B=0)
 */
void video_set_black_background(void) {
    // Establecer el backdrop color (BG_PALETTE[0]) a negro
    BG_PALETTE[0] = 0x0000;
}

/**
 * @brief Espera hasta el período VBlank
 * 
 * El VBlank (Vertical Blanking) es el período entre frames donde
 * es seguro actualizar VRAM, OAM y paletas sin causar tearing
 * o artefactos visuales.
 * 
 * El GBA tiene 160 líneas visibles (0-159) y el VBlank comienza
 * en la línea 160. Esta función espera hasta que REG_VCOUNT
 * alcance el valor 160.
 * 
 * Nota: libgba proporciona VBlankIntrWait() que es más eficiente
 * (usa interrupciones), pero para esta implementación simple
 * usamos busy-waiting con REG_VCOUNT.
 */
void video_wait_vblank(void) {
    // Esperar hasta que salga del VBlank si ya está en él
    while (REG_VCOUNT >= 160);
    
    // Esperar hasta que comience el VBlank (línea 160)
    while (REG_VCOUNT < 160);
}

