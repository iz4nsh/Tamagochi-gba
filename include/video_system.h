#ifndef VIDEO_SYSTEM_H
#define VIDEO_SYSTEM_H

/**
 * @file video_system.h
 * @brief Sistema de video para Game Boy Advance
 * 
 * Este módulo proporciona funciones para inicializar y configurar
 * el sistema de video del GBA, incluyendo configuración de modos,
 * colores de fondo y sincronización VBlank.
 */

/**
 * @brief Inicializa el sistema de video del GBA
 * 
 * Configura el registro REG_DISPCNT para habilitar:
 * - Modo 0 (tile mode con 4 backgrounds)
 * - Sistema de sprites (OBJ layer)
 * - 1D sprite mapping
 * 
 * Requisitos: 1.1, 1.2
 */
void video_init(void);

/**
 * @brief Establece el color de fondo (backdrop) a negro
 * 
 * Configura el color de backdrop (el color que se muestra cuando
 * no hay ningún background o sprite visible) a negro (0x0000).
 * 
 * Requisitos: 1.3
 */
void video_set_black_background(void);

/**
 * @brief Espera hasta el período VBlank
 * 
 * Bloquea la ejecución hasta que el registro REG_VCOUNT alcance
 * la línea 160, indicando el inicio del período de blanking vertical.
 * Este es el momento seguro para actualizar VRAM, OAM y paletas
 * sin causar artefactos visuales.
 * 
 * Requisitos: 6.1
 */
void video_wait_vblank(void);

#endif // VIDEO_SYSTEM_H
