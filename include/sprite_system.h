#ifndef SPRITE_SYSTEM_H
#define SPRITE_SYSTEM_H

/**
 * @file sprite_system.h
 * @brief Sistema de sprites para el Tamagotchi GBA
 * 
 * Este módulo proporciona estructuras de datos y funciones para
 * gestionar los sprites del dinosaurio en sus diferentes fases evolutivas.
 */

// Direcciones de memoria para sprites
#define VRAM_SPRITE_BASE    0x06010000  // Character Base Block 4
#define PALETTE_RAM_OBJ     0x05000200  // Object Palette RAM

/**
 * @brief Fases evolutivas del dinosaurio
 * 
 * Representa las cinco etapas del ciclo de vida del Tamagotchi.
 * El ciclo completo es: HUEVO → BEBE → JUVENIL → ADULTO → MUERTO → HUEVO
 * 
 * Requisitos: 2.1, 2.2, 2.3, 2.4, 2.5
 */
typedef enum {
    FASE_HUEVO = 0,     // Sprite 32x32 píxeles
    FASE_BEBE = 1,      // Sprite 32x32 píxeles
    FASE_JUVENIL = 2,   // Sprite 48x48 píxeles
    FASE_ADULTO = 3,    // Sprite 64x64 píxeles
    FASE_MUERTO = 4     // Sprite tamaño variable
} FaseEvolutiva;

/**
 * @brief Información de un sprite
 * 
 * Contiene todos los datos necesarios para cargar y renderizar
 * un sprite en el GBA: tiles, paleta y dimensiones.
 * 
 * Requisitos: 2.1, 2.2, 2.3, 2.4, 2.5
 */
typedef struct {
    const unsigned char* tile_data;   // Puntero a los datos de tiles (gráficos)
    const unsigned short* palette;    // Puntero a la paleta de colores
    unsigned int tile_count;          // Número de tiles (8x8) que componen el sprite
    unsigned int width;               // Ancho del sprite en píxeles
    unsigned int height;              // Alto del sprite en píxeles
} SpriteInfo;

/**
 * @brief Carga todos los sprites en VRAM
 * 
 * Copia los tiles de todos los sprites del dinosaurio a VRAM (Character Base Block 4)
 * y carga las paletas de colores en Palette RAM. Los sprites se organizan con offsets
 * apropiados para cada fase evolutiva.
 * 
 * Requisitos: 2.1, 2.2, 2.3, 2.4, 2.5, 2.6
 */
void sprites_load_all(void);

/**
 * @brief Calcula la posición X para centrar un sprite horizontalmente
 * 
 * La pantalla del GBA tiene 240 píxeles de ancho. Para centrar un sprite,
 * calculamos: (240 - ancho_sprite) / 2
 * 
 * @param width Ancho del sprite en píxeles
 * @return Posición X para centrar el sprite
 * 
 * Requisitos: 3.1
 */
int calculate_center_x(unsigned int width);

/**
 * @brief Calcula la posición Y para centrar un sprite verticalmente
 * 
 * La pantalla del GBA tiene 160 píxeles de alto. Para centrar un sprite,
 * calculamos: (160 - alto_sprite) / 2
 * 
 * @param height Alto del sprite en píxeles
 * @return Posición Y para centrar el sprite
 * 
 * Requisitos: 3.2
 */
int calculate_center_y(unsigned int height);

/**
 * @brief Muestra un sprite centrado en pantalla
 * 
 * Configura el OAM entry 0 para mostrar el sprite de la fase especificada
 * centrado en la pantalla. Actualiza la paleta si es necesaria.
 * 
 * @param fase Fase evolutiva del sprite a mostrar
 * 
 * Requisitos: 3.1, 3.2, 3.3, 5.1, 5.2, 5.3, 5.4, 5.5, 5.6
 */
void sprite_show_centered(FaseEvolutiva fase);

/**
 * @brief Oculta el sprite actual
 * 
 * Deshabilita el OAM entry 0 para que no se muestre ningún sprite.
 * 
 * Requisitos: 5.6
 */
void sprite_hide(void);

#endif // SPRITE_SYSTEM_H
