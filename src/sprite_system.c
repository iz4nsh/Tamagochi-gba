/**
 * @file sprite_system.c
 * @brief Implementación del sistema de sprites para el Tamagotchi GBA
 * 
 * Basado en: https://kylehalladay.com/blog/tutorial/gba/2017/04/04/GBA-By-Example-2.html
 */

#include <gba.h>
#include <string.h>
#include "sprite_system.h"

// Incluir los datos de sprites generados por grit
#include "../build/assets/huevo.h"
#include "../build/assets/bebe.h"
#include "../build/assets/juvenil.h"
#include "../build/assets/adulto.h"
#include "../build/assets/muerto.h"

// Direcciones de memoria
#define MEM_TILE        ((TileBlock*)0x06000000)
#define MEM_OBJ_PALETTE ((u16*)0x05000200)
#define MEM_OAM         ((volatile OBJATTR*)0x07000000)

// Tipo para bloques de tiles
typedef u32 Tile[16];
typedef Tile TileBlock[256];

/**
 * @brief Tabla de información de sprites
 */
static const SpriteInfo sprite_table[5] = {
    {
        .tile_data = (const unsigned char*)huevoTiles,
        .palette = huevoPal,
        .tile_count = huevoTilesLen / 64,
        .width = 64,
        .height = 64
    },
    {
        .tile_data = (const unsigned char*)bebeTiles,
        .palette = bebePal,
        .tile_count = bebeTilesLen / 64,
        .width = 64,
        .height = 64
    },
    {
        .tile_data = (const unsigned char*)juvenilTiles,
        .palette = juvenilPal,
        .tile_count = juvenilTilesLen / 64,
        .width = 64,
        .height = 64
    },
    {
        .tile_data = (const unsigned char*)adultoTiles,
        .palette = adultoPal,
        .tile_count = adultoTilesLen / 64,
        .width = 64,
        .height = 64
    },
    {
        .tile_data = (const unsigned char*)muertoTiles,
        .palette = muertoPal,
        .tile_count = muertoTilesLen / 64,
        .width = 64,
        .height = 64
    }
};

/**
 * @brief Carga todos los sprites en VRAM
 * 
 * En mapeo 1D, los tiles se almacenan secuencialmente.
 * Usamos el tile block 4 (primero disponible para sprites).
 */
void sprites_load_all(void) {
    // Cargar todos los tiles secuencialmente en el tile block 4
    // Empezamos en [4][1] para evitar artefactos
    unsigned int tile_offset = 1;
    
    // Cargar Huevo
    memcpy(&MEM_TILE[4][tile_offset], sprite_table[FASE_HUEVO].tile_data, huevoTilesLen);
    tile_offset += sprite_table[FASE_HUEVO].tile_count;
    
    // Cargar Bebé
    memcpy(&MEM_TILE[4][tile_offset], sprite_table[FASE_BEBE].tile_data, bebeTilesLen);
    tile_offset += sprite_table[FASE_BEBE].tile_count;
    
    // Cargar Juvenil
    memcpy(&MEM_TILE[4][tile_offset], sprite_table[FASE_JUVENIL].tile_data, juvenilTilesLen);
    tile_offset += sprite_table[FASE_JUVENIL].tile_count;
    
    // Cargar Adulto
    memcpy(&MEM_TILE[4][tile_offset], sprite_table[FASE_ADULTO].tile_data, adultoTilesLen);
    tile_offset += sprite_table[FASE_ADULTO].tile_count;
    
    // Cargar Muerto
    memcpy(&MEM_TILE[4][tile_offset], sprite_table[FASE_MUERTO].tile_data, muertoTilesLen);
    
    // Cargar paleta inicial (Huevo)
    memcpy(MEM_OBJ_PALETTE, sprite_table[FASE_HUEVO].palette, huevoPalLen);
}

int calculate_center_x(unsigned int width) {
    return (240 - width) / 2;
}

int calculate_center_y(unsigned int height) {
    // Centrar verticalmente y bajar 20 píxeles adicionales
    return ((160 - height) / 2) + 20;
}

/**
 * @brief Obtiene el tamaño OAM apropiado para una fase
 */
static u16 get_oam_size(FaseEvolutiva fase) {
    // Todos los sprites son 64x64 ahora
    return ATTR1_SIZE_64;
}

/**
 * @brief Obtiene el tile index base para una fase
 * 
 * En mapeo 1D con 8bpp, cada tile ocupa 2 índices.
 * Todos los sprites son 64x64 = 64 tiles cada uno.
 */
static unsigned int get_tile_index(FaseEvolutiva fase) {
    unsigned int base = 1;  // Empezamos en tile 1
    
    switch (fase) {
        case FASE_HUEVO:
            return base * 2;  // x2 porque 8bpp
        case FASE_BEBE:
            return (base + 64) * 2;  // Después de 64 tiles del huevo
        case FASE_JUVENIL:
            return (base + 128) * 2;  // Después de huevo + bebé
        case FASE_ADULTO:
            return (base + 192) * 2;  // Después de huevo + bebé + juvenil
        case FASE_MUERTO:
            return (base + 256) * 2;  // Después de todos los anteriores
        default:
            return base * 2;
    }
}

/**
 * @brief Obtiene el shape OAM (forma del sprite)
 */
static u16 get_oam_shape(FaseEvolutiva fase) {
    // Todos nuestros sprites son cuadrados
    return ATTR0_SQUARE;
}

void sprite_show_centered(FaseEvolutiva fase) {
    const SpriteInfo* sprite = &sprite_table[fase];
    
    // Calcular posición centrada
    int x = calculate_center_x(sprite->width);
    int y = calculate_center_y(sprite->height);
    
    // Obtener atributos
    u16 shape = get_oam_shape(fase);
    u16 size = get_oam_size(fase);
    unsigned int tile_index = get_tile_index(fase);
    
    // Configurar OAM entry 0
    volatile OBJATTR* obj = &MEM_OAM[0];
    
    // ATTR0: Y position + 8bpp + shape
    obj->attr0 = y | ATTR0_COLOR_256 | shape;
    
    // ATTR1: X position + size
    obj->attr1 = x | size;
    
    // ATTR2: Tile index + priority 0
    obj->attr2 = tile_index | ATTR2_PRIORITY(0);
    
    // Actualizar paleta
    memcpy(MEM_OBJ_PALETTE, sprite->palette, 256 * 2);
    
    // FORZAR: Palette index 0 = negro transparente
    MEM_OBJ_PALETTE[0] = 0x0000;
}

void sprite_hide(void) {
    // Deshabilitar OAM entry 0
    MEM_OAM[0].attr0 = ATTR0_DISABLED;
}
