# Plan de Implementación: Prueba de Visualización del Tamagotchi GBA

## Visión General

Este plan implementa una prueba de visualización básica para Game Boy Advance que muestra sprites del dinosaurio Tamagotchi centrados en pantalla con fondo negro. Los sprites cambian automáticamente cada 2 segundos siguiendo el ciclo evolutivo: Huevo → Bebé → Juvenil → Adulto → Muerto → (repetir).

**Lenguaje de implementación:** C  
**Plataforma:** Game Boy Advance con devkitARM + libgba  
**Sprites disponibles:** /assets (huevo.png, bebe.png, juvenil.png, adulto.png, muerto.png)

## Tareas

- [x] 1. Configurar estructura del proyecto y herramientas de compilación
  - Crear Makefile para compilar con devkitARM
  - Configurar flags de compilación para GBA (-mthumb-interwork, -mthumb)
  - Definir reglas para conversión de assets PNG a formato GBA
  - Crear estructura de directorios: src/, include/, build/
  - _Requisitos: 1.1, 1.2_

- [x] 2. Convertir sprites PNG a formato GBA
  - Usar grit o herramienta similar para convertir huevo.png, bebe.png, juvenil.png, adulto.png, muerto.png
  - Generar archivos .c y .h con datos de tiles y paletas
  - Configurar formato: 256 colores, tiles de 8x8
  - Verificar que los tamaños coinciden: huevo (32x32), bebe (32x32), juvenil (48x48), adulto (64x64)
  - _Requisitos: 2.1, 2.2, 2.3, 2.4, 2.5, 2.6_

- [x] 3. Implementar sistema de video (video_system.c/h)
  - [x] 3.1 Crear funciones de inicialización del sistema de video
    - Implementar `video_init()`: configurar REG_DISPCNT para modo 0 con sprites habilitados
    - Implementar `video_set_black_background()`: establecer backdrop color a 0x0000
    - Implementar `video_wait_vblank()`: esperar usando REG_VCOUNT hasta línea 160
    - _Requisitos: 1.1, 1.2, 1.3, 6.1_

  - [ ]* 3.2 Escribir tests unitarios para funciones de video
    - Verificar que video_init configura REG_DISPCNT correctamente
    - Verificar que video_set_black_background establece color negro
    - _Requisitos: 1.1, 1.2, 1.3_

- [x] 4. Implementar sistema de sprites (sprite_system.c/h)
  - [x] 4.1 Definir estructuras de datos para sprites
    - Crear enum `FaseEvolutiva` con valores: FASE_HUEVO, FASE_BEBE, FASE_JUVENIL, FASE_ADULTO, FASE_MUERTO
    - Crear struct `SpriteInfo` con campos: tile_data, palette, tile_count, width, height
    - Definir constantes para direcciones de memoria: VRAM base (0x06010000), Palette RAM (0x05000200)
    - _Requisitos: 2.1, 2.2, 2.3, 2.4, 2.5_

  - [x] 4.2 Implementar carga de sprites en VRAM
    - Implementar `sprites_load_all()`: copiar tiles de todos los sprites a VRAM
    - Cargar paletas de colores en Palette RAM
    - Organizar sprites en Character Base Block 4 con offsets apropiados
    - _Requisitos: 2.1, 2.2, 2.3, 2.4, 2.5, 2.6_

  - [x] 4.3 Implementar funciones de renderizado de sprites
    - Implementar `calculate_center_x(width)`: retornar (240 - width) / 2
    - Implementar `calculate_center_y(height)`: retornar (160 - height) / 2
    - Implementar `get_oam_size(fase)`: retornar tamaño OAM apropiado según fase
    - Implementar `sprite_show_centered(fase)`: configurar OAM entry 0 con sprite centrado
    - Implementar `sprite_hide()`: deshabilitar OAM entry 0
    - _Requisitos: 3.1, 3.2, 3.3, 5.1, 5.2, 5.3, 5.4, 5.5, 5.6_

  - [ ]* 4.4 Escribir tests unitarios para cálculos de centrado
    - Test: sprite 32x32 debe centrarse en (104, 64)
    - Test: sprite 64x64 debe centrarse en (88, 48)
    - Test: sprite 48x48 debe centrarse en (96, 56)
    - Test: get_oam_size retorna tamaños correctos para cada fase
    - _Requisitos: 3.1, 3.2, 3.3_

- [x] 5. Checkpoint - Verificar carga y renderizado de sprites
  - Compilar y ejecutar en emulador (mGBA o VBA-M)
  - Verificar que aparece el sprite de huevo centrado en pantalla con fondo negro
  - Asegurarse de que no hay errores de compilación o warnings
  - Preguntar al usuario si hay problemas antes de continuar

- [x] 6. Implementar sistema de tiempo (timer_system.c/h)
  - [x] 6.1 Crear sistema de conteo de frames
    - Implementar `timer_init()`: inicializar contador a 0
    - Implementar `timer_update()`: incrementar contador de frames
    - Implementar `timer_elapsed_2_seconds()`: retornar true si contador >= 120 frames
    - Implementar `timer_reset()`: resetear contador a 0
    - _Requisitos: 4.1, 6.1_

  - [ ]* 6.2 Escribir tests unitarios para temporizador
    - Test: timer_elapsed_2_seconds retorna false antes de 120 frames
    - Test: timer_elapsed_2_seconds retorna true en frame 120
    - Test: timer_reset reinicia el contador correctamente
    - _Requisitos: 4.1_

- [x] 7. Implementar gestor de fases (phase_manager.c/h)
  - [x] 7.1 Crear lógica de ciclo evolutivo
    - Implementar `phase_init()`: inicializar fase actual a FASE_HUEVO
    - Implementar `phase_get_current()`: retornar fase actual
    - Implementar `phase_next()`: avanzar a siguiente fase con módulo 5 para ciclar
    - Mantener estado global con fase actual
    - _Requisitos: 4.2, 4.3, 5.1, 5.2, 5.3, 5.4, 5.5_

  - [ ]* 7.2 Escribir tests unitarios para gestor de fases
    - Test: phase_init establece fase a FASE_HUEVO
    - Test: phase_next avanza correctamente: HUEVO → BEBE → JUVENIL → ADULTO → MUERTO
    - Test: phase_next cicla de MUERTO a HUEVO
    - _Requisitos: 4.2, 4.3_

- [x] 8. Implementar programa principal (main.c)
  - [x] 8.1 Crear función main con inicialización
    - Llamar a video_init() y video_set_black_background()
    - Llamar a sprites_load_all()
    - Llamar a timer_init() y phase_init()
    - Mostrar sprite inicial con sprite_show_centered(phase_get_current())
    - _Requisitos: 1.1, 1.2, 1.3, 2.1, 2.2, 2.3, 2.4, 2.5, 2.6, 3.1, 3.2_

  - [x] 8.2 Implementar loop principal
    - Esperar VBlank con video_wait_vblank()
    - Actualizar temporizador con timer_update()
    - Si han pasado 2 segundos: ocultar sprite, avanzar fase, mostrar nuevo sprite, resetear timer
    - Loop infinito (while(1))
    - _Requisitos: 4.1, 4.2, 4.3, 5.6, 6.1, 6.2_

- [x] 9. Checkpoint - Verificar ciclo completo de fases
  - Compilar y ejecutar en emulador
  - Verificar que los sprites cambian cada 2 segundos
  - Verificar el orden: Huevo → Bebé → Juvenil → Adulto → Muerto → Huevo
  - Verificar que todos los sprites están centrados correctamente
  - Verificar que no hay parpadeos o artefactos visuales
  - Preguntar al usuario si hay problemas antes de continuar

- [x] 10. Optimización y pulido
  - [x] 10.1 Optimizar sincronización VBlank
    - Asegurar que todas las actualizaciones OAM ocurren durante VBlank
    - Verificar que no hay tearing visual
    - _Requisitos: 6.1, 6.2_

  - [x] 10.2 Agregar manejo de errores básico
    - Validar que los punteros de sprites no son NULL
    - Agregar assertions para debugging (condicionales con #ifdef DEBUG)
    - _Requisitos: 2.1, 2.2, 2.3, 2.4, 2.5_

  - [ ]* 10.3 Escribir tests de integración para emulador
    - Script Lua para mGBA que verifica cambios de fase cada 2 segundos
    - Capturar y comparar posiciones OAM para verificar centrado
    - Verificar que el ciclo completo funciona durante 10 segundos
    - _Requisitos: 4.1, 4.2, 4.3, 5.6, 6.1, 6.2_

- [x] 11. Documentación y entrega
  - [x] 11.1 Crear README con instrucciones de compilación
    - Documentar dependencias: devkitARM, libgba, grit
    - Instrucciones de compilación: `make`
    - Instrucciones de ejecución en emulador
    - _Requisitos: Todos_

  - [x] 11.2 Agregar comentarios en el código
    - Documentar funciones públicas con comentarios de cabecera
    - Explicar secciones críticas (configuración OAM, cálculos de centrado)
    - _Requisitos: Todos_

- [x] 12. Checkpoint final - Verificación completa
  - Compilar sin warnings ni errores
  - Ejecutar en emulador y verificar funcionamiento correcto
  - Verificar que todos los requisitos están implementados
  - (Opcional) Probar en hardware GBA real si está disponible
  - Asegurarse de que todos los tests pasan (si se implementaron)

## Notas

- Las tareas marcadas con `*` son opcionales y pueden omitirse para un MVP más rápido
- Cada tarea referencia requisitos específicos para trazabilidad
- Los checkpoints aseguran validación incremental del progreso
- Los tests unitarios validan funciones de cálculo puras
- Los tests de integración validan el comportamiento completo en emulador
- El proyecto usa C estándar compatible con devkitARM para GBA
- La sincronización VBlank es crítica para evitar artefactos visuales
