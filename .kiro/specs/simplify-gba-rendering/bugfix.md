# Bugfix Requirements Document

## Introduction

El fondo del proyecto se ha cambiado de 240x160 píxeles (30x20 tiles) a 256x256 píxeles (32x32 tiles). El código actual de `background_system.c` asume el tamaño anterior y copia el mapa fila por fila (30 tiles por fila a un screenblock de 32), lo cual es incorrecto y produce un fondo corrupto con la nueva imagen. Además, las flags de grit suprimen la generación del mapa (`-m!`), lo que impide que se genere el tilemap necesario.

El código de sprites (`sprite_system.c`) contiene abstracciones innecesarias (funciones auxiliares para shape, size, tile index) cuando todos los sprites son 64x64 y 8bpp. Se requiere simplificar a manipulación directa de registros, como se hacía originalmente en GBA.

## Bug Analysis

### Current Behavior (Defect)

1.1 WHEN the background image is 256x256 pixels (32x32 tiles) THEN the system copies only 20 rows of 30 tiles each using row-by-row memcpy, producing a corrupted/misaligned background display

1.2 WHEN grit converts the background with flags `-mRtf -m!` THEN the system suppresses map generation, so no tilemap data is available for a proper tiled background

1.3 WHEN displaying sprites THEN the system uses unnecessary helper functions (get_oam_shape, get_oam_size, get_tile_index) that add indirection without benefit since all sprites are 64x64 8bpp

1.4 WHEN loading sprites THEN the system uses a SpriteInfo struct table with redundant fields (width/height always 64, tile_count always identical) adding unnecessary complexity

### Expected Behavior (Correct)

2.1 WHEN the background image is 256x256 pixels (32x32 tiles) THEN the system SHALL copy the entire 32x32 tilemap directly with a single memcpy (2048 bytes) without row-by-row logic

2.2 WHEN grit converts the background THEN the system SHALL generate the tilemap (removing `-m!` flag) so that tile and map data are both available for loading

2.3 WHEN displaying sprites THEN the system SHALL configure OAM attributes directly with hardcoded 64x64 size and 8bpp values, without helper function indirection

2.4 WHEN loading sprites THEN the system SHALL use direct memcpy calls with explicit tile data pointers and sizes, without intermediate struct tables or computed offsets beyond what is strictly necessary

### Unchanged Behavior (Regression Prevention)

3.1 WHEN the system initializes video THEN the system SHALL CONTINUE TO use Mode 0 with BG0_ENABLE, OBJ_ENABLE, and OBJ_1D_MAP

3.2 WHEN displaying a sprite THEN the system SHALL CONTINUE TO center it on the 240x160 screen using the same centering formula

3.3 WHEN cycling through evolutionary phases THEN the system SHALL CONTINUE TO change sprites every 2 seconds in the order Huevo → Bebé → Juvenil → Adulto → Muerto → repeat

3.4 WHEN loading sprite palettes THEN the system SHALL CONTINUE TO update the OBJ palette on each phase change and set palette index 0 to transparent black (0x0000)

3.5 WHEN configuring BG0 THEN the system SHALL CONTINUE TO use 256-color mode, priority 3, and appropriate charblock/screenblock configuration

---

## Bug Condition (Formal)

```pascal
FUNCTION isBugCondition(X)
  INPUT: X of type BackgroundImage
  OUTPUT: boolean
  
  // The bug triggers when the background is 256x256 (32x32 tiles)
  // but the code assumes 240x160 (30x20 tiles)
  RETURN X.width = 256 AND X.height = 256
END FUNCTION
```

```pascal
// Property: Fix Checking - Background renders correctly with 256x256 image
FOR ALL X WHERE isBugCondition(X) DO
  result ← background_init'(X)
  ASSERT tilemap_copied_completely(result) AND display_correct(result)
END FOR
```

```pascal
// Property: Preservation Checking - Sprite behavior unchanged
FOR ALL X WHERE NOT isBugCondition(X) DO
  ASSERT F(X) = F'(X)
END FOR
```
