/**
 * @file background_system.c
 * @brief Implementación del sistema de fondos para el Tamagotchi GBA
 * Usa Modo 0 con tiles (método original de GBA)
 */

#include <gba.h>
#include <string.h>
#include "background_system.h"

// Incluir los datos del fondo generados por grit
#include "../build/assets/fondo.h"

void background_init(void) {
    // Cargar paleta
    memcpy(BG_PALETTE, fondoPal, fondoPalLen);
    
    // Cargar tiles en charblock 1
    memcpy((void*)0x06004000, fondoTiles, fondoTilesLen);
    
    // Limpiar el screenblock 16 completamente (32x32 tiles = 2048 bytes)
    u16* map_dest = (u16*)0x06008000;
    memset(map_dest, 0, 2048);
    
    // Cargar mapa en screenblock 16
    // El mapa es 30x20 tiles (240x160 pixels / 8x8 tiles)
    // Necesitamos copiarlo fila por fila a un screenblock de 32x32
    const u16* map_src = fondoMap;
    
    // Copiar las 20 filas de 30 tiles cada una
    for (int row = 0; row < 20; row++) {
        memcpy(&map_dest[row * 32], &map_src[row * 30], 30 * sizeof(u16));
    }
    
    // Configurar BG0
    REG_BG0CNT = BG_PRIORITY(3) | BG_TILE_BASE(1) | BG_MAP_BASE(16) | BG_256_COLOR | BG_SIZE_0;
    
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;
}
