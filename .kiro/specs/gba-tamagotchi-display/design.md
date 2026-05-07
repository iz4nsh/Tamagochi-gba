# Documento de Diseño: Prueba de Visualización del Tamagotchi GBA

## Visión General

Este documento describe el diseño técnico para una prueba de visualización básica del Tamagotchi de dinosaurio en Game Boy Advance. La prueba muestra sprites del dinosaurio centrados en pantalla con fondo negro, cambiando automáticamente cada 2 segundos entre las cinco fases evolutivas: Huevo → Bebé → Juvenil → Adulto → Muerto → (repetir).

### Objetivos del Diseño

1. **Simplicidad**: Implementación mínima enfocada exclusivamente en visualización
2. **Verificación de Assets**: Confirmar que todos los sprites se cargan y renderizan correctamente
3. **Sincronización de Hardware**: Uso apropiado de VBlank para evitar artefactos visuales
4. **Centrado Dinámico**: Ajuste automático de posición según el tamaño de cada sprite

### Alcance

**Incluido:**
- Inicialización del sistema de video GBA
- Carga de sprites y paletas desde assets
- Renderizado centrado de sprites
- Temporizador de 2 segundos para cambio de fase
- Ciclo automático entre fases evolutivas

**Excluido:**
- Lógica de juego (estadísticas, cuidados, interacción)
- Indicadores visuales (vida, comida, agua)
- Entrada del usuario
- Sistema de guardado/carga
- Animaciones complejas

## Arquitectura

### Arquitectura del Sistema GBA

El Game Boy Advance utiliza una arquitectura de hardware específica para gráficos:

```
┌─────────────────────────────────────────────────────────┐
│                    Programa Principal                    │
│                      (main.c)                           │
└────────────┬────────────────────────────┬───────────────┘
             │                            │
             ▼                            ▼
┌────────────────────────┐   ┌──────────────────────────┐
│   Sistema de Video     │   │   Sistema de Tiempo      │
│   (video_system.c)     │   │   (timer_system.c)       │
└────────┬───────────────┘   └──────────┬───────────────┘
         │                              │
         ▼                              ▼
┌─────────────────────────────────────────────────────────┐
│              Hardware GBA (Registros MMIO)              │
│  • Video Controller (0x04000000)                        │
│  • OAM (Object Attribute Memory)                        │
│  • VRAM (Video RAM)                                     │
│  • Palette RAM                                          │
│  • Timer Registers                                      │
└─────────────────────────────────────────────────────────┘
```

### Modelo de Datos

```
Estado del Sistema
├── Fase Evolutiva Actual (enum: 0-4)
├── Contador de Frames (para temporizador)
├── Datos de Sprites en VRAM
│   ├── Tile data (gráficos)
│   └── Palette data (colores)
└── Atributos OAM (posición, tamaño, tile)
```

### Flujo de Ejecución

```mermaid
graph TD
    A[Inicio] --> B[Inicializar Video]
    B --> C[Cargar Sprites en VRAM]
    C --> D[Configurar OAM para Huevo]
    D --> E[Loop Principal]
    E --> F[Esperar VBlank]
    F --> G[Incrementar Contador]
    G --> H{¿Han pasado 2 segundos?}
    H -->|No| E
    H -->|Sí| I[Cambiar a Siguiente Fase]
    I --> J[Actualizar OAM]
    J --> K[Resetear Contador]
    K --> E
```

## Componentes e Interfaces

### 1. Sistema de Video (video_system)

**Responsabilidad:** Inicializar y configurar el hardware de video del GBA.

**Interfaz:**
```c
// Inicializa el sistema de video en modo sprite
void video_init(void);

// Configura el fondo negro
void video_set_black_background(void);

// Espera el período VBlank
void video_wait_vblank(void);
```

**Detalles de Implementación:**
- Configura el registro `REG_DISPCNT` para habilitar modo 0 y sprites
- Establece el color de backdrop a negro (0x0000)
- Usa el registro `REG_VCOUNT` para detectar VBlank (línea 160)

### 2. Sistema de Sprites (sprite_system)

**Responsabilidad:** Cargar, gestionar y renderizar sprites del dinosaurio.

**Interfaz:**
```c
// Tipos de fase evolutiva
typedef enum {
    FASE_HUEVO = 0,
    FASE_BEBE = 1,
    FASE_JUVENIL = 2,
    FASE_ADULTO = 3,
    FASE_MUERTO = 4
} FaseEvolutiva;

// Información de un sprite
typedef struct {
    const unsigned char* tile_data;  // Datos de tiles
    const unsigned short* palette;    // Paleta de colores
    unsigned int tile_count;          // Número de tiles
    unsigned int width;               // Ancho en píxeles
    unsigned int height;              // Alto en píxeles
} SpriteInfo;

// Carga todos los sprites en VRAM
void sprites_load_all(void);

// Muestra un sprite centrado en pantalla
void sprite_show_centered(FaseEvolutiva fase);

// Oculta el sprite actual
void sprite_hide(void);
```

**Detalles de Implementación:**
- Los sprites se cargan en VRAM comenzando en `0x06010000` (Character Base Block 4)
- Las paletas se cargan en Palette RAM en `0x05000200` (Object Palette)
- Cada fase tiene su propio offset en VRAM para los tiles
- El centrado se calcula como: `pos = (dimension_pantalla - dimension_sprite) / 2`

**Tamaños de Sprites:**
- Huevo: 32x32 (4x4 tiles de 8x8) → OAM size = 1 (32x32)
- Bebé: 32x32 (4x4 tiles) → OAM size = 1 (32x32)
- Juvenil: 48x48 (6x6 tiles) → OAM size = 2 (64x64, con área vacía)
- Adulto: 64x64 (8x8 tiles) → OAM size = 3 (64x64)
- Muerto: Variable → Se ajusta al tamaño más cercano

### 3. Sistema de Tiempo (timer_system)

**Responsabilidad:** Gestionar el temporizador de 2 segundos para cambio de fase.

**Interfaz:**
```c
// Inicializa el sistema de tiempo
void timer_init(void);

// Actualiza el contador de frames (llamar cada VBlank)
void timer_update(void);

// Verifica si han pasado 2 segundos
bool timer_elapsed_2_seconds(void);

// Resetea el temporizador
void timer_reset(void);
```

**Detalles de Implementación:**
- El GBA corre a ~60 FPS (59.73 Hz exactamente)
- 2 segundos = 120 frames
- Contador simple que se incrementa en cada VBlank
- Cuando alcanza 120, retorna `true` y se resetea

### 4. Gestor de Fases (phase_manager)

**Responsabilidad:** Controlar el ciclo evolutivo y los cambios de fase.

**Interfaz:**
```c
// Inicializa el gestor en fase Huevo
void phase_init(void);

// Avanza a la siguiente fase en el ciclo
void phase_next(void);

// Obtiene la fase actual
FaseEvolutiva phase_get_current(void);
```

**Detalles de Implementación:**
- Mantiene un estado interno con la fase actual (0-4)
- `phase_next()` incrementa y aplica módulo 5 para ciclar
- Secuencia: 0 → 1 → 2 → 3 → 4 → 0 → ...

### 5. Programa Principal (main)

**Responsabilidad:** Orquestar todos los componentes en el loop principal.

**Pseudocódigo:**
```c
int main(void) {
    // Inicialización
    video_init();
    video_set_black_background();
    sprites_load_all();
    timer_init();
    phase_init();
    
    // Mostrar sprite inicial (Huevo)
    sprite_show_centered(phase_get_current());
    
    // Loop principal
    while(1) {
        video_wait_vblank();
        timer_update();
        
        if (timer_elapsed_2_seconds()) {
            sprite_hide();
            phase_next();
            sprite_show_centered(phase_get_current());
            timer_reset();
        }
    }
    
    return 0;
}
```

## Modelos de Datos

### Estructura OAM (Object Attribute Memory)

Cada sprite en GBA se define con 3 atributos de 16 bits:

```c
typedef struct {
    uint16_t attr0;  // Y position, shape, size, mode
    uint16_t attr1;  // X position, size, flip
    uint16_t attr2;  // Tile index, palette, priority
    uint16_t pad;    // Padding (no usado)
} OAMEntry;
```

**Attr0 (bits):**
- 0-7: Posición Y
- 8-9: Modo de objeto (0 = normal)
- 10-11: Modo gráfico (0 = normal)
- 12: Mosaico (0 = deshabilitado)
- 13: Profundidad de color (1 = 256 colores)
- 14-15: Forma (0 = cuadrado)

**Attr1 (bits):**
- 0-8: Posición X
- 9-13: No usado
- 14-15: Tamaño (depende de la forma)

**Attr2 (bits):**
- 0-9: Índice de tile base
- 10-11: Prioridad (0 = más alta)
- 12-15: Banco de paleta

### Tabla de Tamaños OAM

| Fase     | Píxeles | Tiles | Shape | Size | Attr0[14-15] | Attr1[14-15] |
|----------|---------|-------|-------|------|--------------|--------------|
| Huevo    | 32x32   | 4x4   | 0     | 1    | 00           | 01           |
| Bebé     | 32x32   | 4x4   | 0     | 1    | 00           | 01           |
| Juvenil  | 48x48   | 6x6   | 0     | 2    | 00           | 10           |
| Adulto   | 64x64   | 8x8   | 0     | 3    | 00           | 11           |
| Muerto   | Variable| Var   | 0     | TBD  | 00           | TBD          |

### Mapa de Memoria VRAM

```
VRAM Layout (Character Base Block 4):
0x06010000 - 0x06010FFF: Tiles Huevo (32x32 = 16 tiles = 512 bytes)
0x06011000 - 0x06011FFF: Tiles Bebé (32x32 = 16 tiles = 512 bytes)
0x06012000 - 0x06012FFF: Tiles Juvenil (48x48 = 36 tiles = 1152 bytes)
0x06013000 - 0x06013FFF: Tiles Adulto (64x64 = 64 tiles = 2048 bytes)
0x06014000 - 0x06014FFF: Tiles Muerto (tamaño variable)

Palette RAM:
0x05000200 - 0x050003FF: Paletas de objetos (256 colores x 5 fases)
```

### Estructura de Estado Global

```c
typedef struct {
    FaseEvolutiva fase_actual;
    uint32_t frame_counter;
    bool sprite_visible;
} GameState;

static GameState g_state = {
    .fase_actual = FASE_HUEVO,
    .frame_counter = 0,
    .sprite_visible = false
};
```

## Propiedades de Corrección

Antes de escribir las propiedades de corrección, debo analizar si este proyecto es adecuado para property-based testing (PBT).

**Análisis de Aplicabilidad de PBT:**

Este proyecto es una aplicación de visualización para hardware embebido (GBA) que:
- Interactúa directamente con registros de hardware (MMIO)
- Realiza operaciones de renderizado gráfico
- Depende de sincronización de hardware (VBlank)
- No tiene funciones puras con entrada/salida clara
- Es principalmente código de configuración y side-effects

**Conclusión:** Property-based testing NO es apropiado para este proyecto porque:
1. **No hay funciones puras**: Todo el código interactúa con hardware mediante side-effects
2. **Renderizado gráfico**: La salida es visual, no verificable mediante propiedades
3. **Hardware embebido**: Las operaciones dependen del estado del hardware GBA
4. **Configuración declarativa**: La mayoría del código configura registros, no transforma datos

**Estrategia de Testing Alternativa:**
- **Tests de integración**: Verificar en emulador o hardware real que los sprites aparecen
- **Tests visuales**: Capturas de pantalla para regresión visual
- **Tests unitarios**: Para funciones de cálculo (centrado, conversión de coordenadas)
- **Tests de hardware**: Verificar que los registros se configuran correctamente

Por lo tanto, **omitiré la sección de Propiedades de Corrección** y me enfocaré en una estrategia de testing apropiada para hardware embebido.

## Manejo de Errores

### Estrategia General

Dado que este es código embebido sin sistema operativo, el manejo de errores es limitado:

1. **Validación en tiempo de compilación**: Usar tipos y constantes para prevenir errores
2. **Aserciones de desarrollo**: Verificaciones que se pueden deshabilitar en producción
3. **Estados seguros por defecto**: Inicializar todo a valores conocidos
4. **Recuperación silenciosa**: Continuar ejecución en caso de problemas menores

### Casos de Error Específicos

#### 1. Sprites No Encontrados o Corruptos

**Problema:** Los datos de sprites no se cargan correctamente.

**Detección:**
- Verificar que los punteros de datos no sean NULL
- Comprobar checksums si están disponibles

**Manejo:**
```c
if (sprite_data == NULL) {
    // Usar sprite de fallback (cuadrado simple)
    use_fallback_sprite();
}
```

#### 2. Tamaño de Sprite Inválido

**Problema:** Un sprite tiene dimensiones que no coinciden con los tamaños OAM soportados.

**Detección:**
- Validar dimensiones contra tabla de tamaños OAM

**Manejo:**
```c
// Redondear al tamaño OAM más cercano
OAMSize get_nearest_oam_size(int width, int height) {
    if (width <= 32 && height <= 32) return SIZE_32x32;
    if (width <= 64 && height <= 64) return SIZE_64x64;
    return SIZE_64x64; // Máximo soportado
}
```

#### 3. Desbordamiento de VRAM

**Problema:** Los sprites ocupan más espacio del disponible en VRAM.

**Detección:**
- Calcular espacio total requerido antes de cargar
- Verificar que no exceda el límite de Character Base Block

**Manejo:**
```c
#define VRAM_SPRITE_SIZE 0x8000  // 32KB disponibles

if (total_sprite_size > VRAM_SPRITE_SIZE) {
    // Reducir calidad o usar compresión
    load_compressed_sprites();
}
```

#### 4. Sincronización VBlank Perdida

**Problema:** El código no alcanza a completar antes del siguiente frame.

**Detección:**
- Monitorear si `REG_VCOUNT` pasa de VBlank antes de terminar

**Manejo:**
```c
void safe_sprite_update(void) {
    video_wait_vblank();
    
    // Actualización crítica
    update_oam_entry();
    
    // Verificar que seguimos en VBlank
    if (REG_VCOUNT < 160) {
        // Salimos de VBlank, esperar al siguiente
        video_wait_vblank();
    }
}
```

#### 5. Contador de Frames Desbordado

**Problema:** El contador de frames podría desbordarse después de mucho tiempo.

**Detección:**
- Usar tipos de datos suficientemente grandes
- Resetear periódicamente

**Manejo:**
```c
void timer_update(void) {
    g_state.frame_counter++;
    
    // Resetear cada 2 segundos para evitar overflow
    if (g_state.frame_counter >= 120) {
        g_state.frame_counter = 0;
    }
}
```

### Debugging en Hardware Embebido

**Técnicas disponibles:**

1. **Emuladores con debugger**: mGBA, VBA-M con soporte de breakpoints
2. **Logging visual**: Usar sprites o colores de fondo para indicar estados
3. **Assertions condicionales**:
```c
#ifdef DEBUG
#define ASSERT(cond) if(!(cond)) { while(1); }  // Infinite loop
#else
#define ASSERT(cond)
#endif
```

4. **Indicadores de estado**: Cambiar color de fondo brevemente para señalar eventos

## Estrategia de Testing

### Enfoque de Testing para Hardware Embebido

Dado que property-based testing no es apropiado para este proyecto, utilizaremos una estrategia de testing específica para hardware embebido:

### 1. Tests Unitarios (Funciones de Cálculo)

**Objetivo:** Verificar funciones puras que no dependen del hardware.

**Herramientas:** Unity Test Framework o similar

**Casos de Test:**

```c
// Test: Cálculo de posición centrada
void test_calculate_centered_position(void) {
    // 32x32 sprite en pantalla 240x160
    int x = calculate_center_x(32);
    int y = calculate_center_y(32);
    
    TEST_ASSERT_EQUAL(104, x);  // (240-32)/2 = 104
    TEST_ASSERT_EQUAL(64, y);   // (160-32)/2 = 64
}

// Test: Cálculo para diferentes tamaños
void test_center_different_sizes(void) {
    TEST_ASSERT_EQUAL(88, calculate_center_x(64));   // (240-64)/2
    TEST_ASSERT_EQUAL(96, calculate_center_x(48));   // (240-48)/2
}

// Test: Avance de fase
void test_phase_cycle(void) {
    phase_init();
    TEST_ASSERT_EQUAL(FASE_HUEVO, phase_get_current());
    
    phase_next();
    TEST_ASSERT_EQUAL(FASE_BEBE, phase_get_current());
    
    // ... continuar hasta MUERTO
    
    phase_next();  // Debe volver a HUEVO
    TEST_ASSERT_EQUAL(FASE_HUEVO, phase_get_current());
}

// Test: Temporizador
void test_timer_2_seconds(void) {
    timer_init();
    
    for (int i = 0; i < 119; i++) {
        timer_update();
        TEST_ASSERT_FALSE(timer_elapsed_2_seconds());
    }
    
    timer_update();  // Frame 120
    TEST_ASSERT_TRUE(timer_elapsed_2_seconds());
}

// Test: Selección de tamaño OAM
void test_oam_size_selection(void) {
    TEST_ASSERT_EQUAL(SIZE_32x32, get_oam_size(FASE_HUEVO));
    TEST_ASSERT_EQUAL(SIZE_32x32, get_oam_size(FASE_BEBE));
    TEST_ASSERT_EQUAL(SIZE_64x64, get_oam_size(FASE_JUVENIL));
    TEST_ASSERT_EQUAL(SIZE_64x64, get_oam_size(FASE_ADULTO));
}
```

**Cobertura esperada:**
- Cálculos de posición: 100%
- Lógica de ciclo de fases: 100%
- Temporizador: 100%
- Selección de tamaños: 100%

### 2. Tests de Integración (Emulador)

**Objetivo:** Verificar que el programa funciona correctamente en un emulador GBA.

**Herramientas:** mGBA con scripting Lua o VBA-M

**Casos de Test:**

1. **Test de Inicialización:**
   - Verificar que `REG_DISPCNT` tiene los bits correctos
   - Verificar que el backdrop es negro (0x0000)
   - Verificar que OAM está inicializado

2. **Test de Carga de Sprites:**
   - Verificar que VRAM contiene datos no-cero después de cargar
   - Verificar que Palette RAM contiene colores válidos
   - Verificar que cada fase tiene datos en su offset correcto

3. **Test de Ciclo Completo:**
   - Ejecutar durante 10 segundos (5 ciclos completos)
   - Capturar pantalla en cada fase
   - Verificar que el sprite cambia cada 2 segundos

4. **Test de Centrado:**
   - Capturar posición OAM en cada fase
   - Verificar que X e Y corresponden al centro calculado

**Script de Test Ejemplo (Lua para mGBA):**
```lua
-- Test: Verificar cambio de fase cada 2 segundos
local frames = 0
local phase_changes = 0
local last_tile_index = -1

console:log("Iniciando test de ciclo de fases...")

while frames < 600 do  -- 10 segundos
    emu:frame()
    frames = frames + 1
    
    if frames % 120 == 0 then  -- Cada 2 segundos
        local oam_attr2 = memory.read16(0x07000004)  -- OAM entry 0, attr2
        local tile_index = oam_attr2 & 0x3FF
        
        if tile_index ~= last_tile_index then
            phase_changes = phase_changes + 1
            console:log(string.format("Cambio de fase detectado en frame %d", frames))
            last_tile_index = tile_index
        end
    end
end

assert(phase_changes == 5, "Deberían haber 5 cambios de fase en 10 segundos")
console:log("Test PASADO: Ciclo de fases funciona correctamente")
```

### 3. Tests Visuales (Regresión Visual)

**Objetivo:** Detectar cambios no intencionados en la apariencia visual.

**Herramientas:** Capturas de pantalla + comparación de imágenes

**Proceso:**
1. Ejecutar en emulador con estado determinista
2. Capturar pantalla en frames específicos (0, 120, 240, 360, 480)
3. Comparar con imágenes de referencia (golden images)
4. Reportar diferencias superiores al umbral (ej: 1% de píxeles diferentes)

**Casos de Test:**
- Frame 0: Sprite de Huevo centrado
- Frame 120: Sprite de Bebé centrado
- Frame 240: Sprite de Juvenil centrado
- Frame 360: Sprite de Adulto centrado
- Frame 480: Sprite de Muerto centrado

### 4. Tests de Hardware Real (Opcional)

**Objetivo:** Verificar funcionamiento en hardware GBA real.

**Método:**
- Flashear ROM en cartucho de desarrollo
- Verificación manual de:
  - Sprites visibles y centrados
  - Cambio cada 2 segundos
  - Sin parpadeos o artefactos
  - Ciclo continuo sin cuelgues

### 5. Tests de Rendimiento

**Objetivo:** Asegurar que el código corre dentro del presupuesto de tiempo de VBlank.

**Métricas:**
- Tiempo de actualización OAM: < 1000 ciclos
- Tiempo de cambio de fase: < 5000 ciclos
- Uso de VRAM: < 32KB
- Uso de RAM: < 256KB

**Herramientas:** Profiler de emulador o contadores de ciclos

### Resumen de Estrategia de Testing

| Tipo de Test | Herramienta | Cobertura | Frecuencia |
|--------------|-------------|-----------|------------|
| Unitarios | Unity/CUnit | Funciones puras | Cada commit |
| Integración | mGBA + Lua | Comportamiento completo | Cada PR |
| Visuales | Capturas + diff | Apariencia | Cada release |
| Hardware | Manual | Funcionamiento real | Pre-release |
| Rendimiento | Profiler | Presupuesto de tiempo | Semanal |

**Criterios de Aceptación:**
- ✅ Todos los tests unitarios pasan
- ✅ Tests de integración confirman ciclo de 2 segundos
- ✅ Tests visuales muestran sprites centrados sin artefactos
- ✅ Rendimiento dentro de presupuesto de VBlank
- ✅ (Opcional) Verificación en hardware real exitosa

