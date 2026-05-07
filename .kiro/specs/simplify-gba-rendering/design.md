# Simplify GBA Rendering - Bugfix Design

## Overview

The background system assumes a 240x160 (30x20 tiles) image and copies the tilemap row-by-row into a 32-wide screenblock. The image is now 256x256 (32x32 tiles), so the tilemap is already 32 tiles wide and can be copied with a single `memcpy`. Additionally, grit's `-m!` flag suppresses map generation entirely, so no tilemap data exists at compile time.

The sprite system wraps every OAM operation in helper functions and a `SpriteInfo` struct table, despite all sprites being identical in format (64x64, 8bpp, square). This adds indirection without benefit. The fix replaces all of this with direct register writes and hardcoded constants — old-school GBA style.

## Glossary

- **Bug_Condition (C)**: The background is 256x256 pixels and the code uses row-by-row copy logic assuming 30-tile-wide rows; grit flags suppress map generation
- **Property (P)**: Background tilemap is copied completely with a single memcpy; sprites use direct OAM writes with hardcoded 64x64 8bpp values
- **Preservation**: Video mode, sprite centering formula, phase cycling timing, palette loading behavior, and BG0 register configuration remain unchanged
- **background_init()**: Function in `src/background_system.c` that loads BG tiles, palette, and tilemap into VRAM
- **sprite_show_centered()**: Function in `src/sprite_system.c` that configures OAM entry 0 to display a sprite
- **Charblock**: 16KB block of tile VRAM (charblock 0 = 0x06000000, charblock 1 = 0x06004000, charblock 4 = 0x06010000)
- **Screenblock**: 2KB block for tilemap data (screenblock N = 0x06000000 + N*0x800)
- **OAM**: Object Attribute Memory at 0x07000000, 128 entries of 8 bytes each

## Bug Details

### Bug Condition

The bug manifests in two areas:

1. **Background**: The tilemap copy logic assumes 30 tiles per row (240px wide image) and copies 20 rows into a 32-wide screenblock. With a 256x256 image (32x32 tiles), the generated map is already 32 tiles wide and 32 rows tall — a flat 2048-byte block that maps 1:1 to the screenblock. The row-by-row copy produces a corrupted display.

2. **Grit flags**: The `-m!` flag explicitly suppresses tilemap generation, so `fondoMap` and `fondoMapLen` don't exist or are empty. Without map data, the background cannot display correctly regardless of copy logic.

3. **Sprites**: The `SpriteInfo` struct, `get_oam_shape()`, `get_oam_size()`, and `get_tile_index()` functions add unnecessary complexity. All sprites are 64x64 8bpp — these values are constants.

**Formal Specification:**
```
FUNCTION isBugCondition(input)
  INPUT: input of type RenderingConfig
  OUTPUT: boolean
  
  RETURN (input.bgWidth = 256 AND input.bgHeight = 256
          AND backgroundUsesRowByRowCopy())
         OR (gritFlagsSuppressMapGeneration())
         OR (spriteSystemUsesIndirectHelpers())
END FUNCTION
```

### Examples

- **Background corruption**: 256x256 fondo.png is converted without map generation (`-m!`). Even if map existed, row-by-row copy of 30 tiles into 32-wide screenblock misaligns every row after the first.
- **Missing map data**: `fondoMap` symbol is either undefined or zero-length because grit was told not to generate it.
- **Sprite indirection**: Calling `get_tile_index(FASE_BEBE)` computes `(1 + 64) * 2 = 130` — correct but unnecessarily complex when all sprites are 64 tiles apart and the pattern is trivially `(1 + fase*64) * 2`.
- **Struct waste**: `sprite_table[i].width` is always 64, `sprite_table[i].height` is always 64, making the struct pointless.

## Expected Behavior

### Preservation Requirements

**Unchanged Behaviors:**
- `video_init()` continues to set Mode 0 | BG0_ENABLE | OBJ_ENABLE | OBJ_1D_MAP
- Sprite centering: x = (240-64)/2 = 88, y = ((160-64)/2) + 20 = 68
- Phase cycling every 2 seconds: Huevo → Bebé → Juvenil → Adulto → Muerto → repeat
- OBJ palette updated on each phase change with palette[0] = 0x0000 (transparent)
- BG0 configured with priority 3, 256-color mode, BG_SIZE_0 (256x256)
- Timer system and phase manager completely untouched
- `sprite_hide()` disables OAM entry 0 with ATTR0_DISABLED

**Scope:**
All inputs that do NOT involve background tilemap loading or sprite OAM configuration should be completely unaffected by this fix. This includes:
- VBlank synchronization
- Timer counting and 2-second detection
- Phase state machine transitions
- Main loop structure

## Hypothesized Root Cause

Based on the bug description, the issues are:

1. **Incorrect grit flags for background**: The `-m!` flag suppresses map generation. Without it, grit would produce `fondoMap` and `fondoMapLen` containing the 32x32 tilemap. The `-mRtf` flag is also incorrect for a simple 256x256 tiled background — standard `-mR8` (regular map, 8-bit screenblock entries) or just default map generation is needed.

2. **Row-by-row copy logic assumes wrong dimensions**: The code copies 20 rows of 30 tiles. A 256x256 image produces a 32x32 map (2048 bytes / 1024 entries). The entire map can be copied flat since the screenblock is also 32 tiles wide.

3. **Unnecessary sprite abstraction**: The `SpriteInfo` struct and helper functions were designed for variable-size sprites. Since all sprites are now 64x64 8bpp, these abstractions serve no purpose and obscure the actual hardware interaction.

4. **Header file pollution**: `sprite_system.h` exports `SpriteInfo`, `calculate_center_x()`, and `calculate_center_y()` which are implementation details that should not be public, or in the simplified version, don't exist at all.

## Correctness Properties

Property 1: Bug Condition - Background tilemap loads correctly with single memcpy

_For any_ 256x256 background image where grit generates both tile data and map data, the fixed `background_init()` function SHALL copy the entire tilemap (2048 bytes) to the screenblock with a single memcpy call, and the background SHALL display without corruption or misalignment.

**Validates: Requirements 2.1, 2.2**

Property 2: Bug Condition - Sprites render with direct OAM writes

_For any_ sprite phase (0-4), the fixed `sprite_show_centered()` function SHALL write OAM attributes directly using hardcoded ATTR0_SQUARE, ATTR1_SIZE_64, ATTR0_COLOR_256 values and a computed tile index of `(1 + fase*64) * 2`, without using helper functions or struct lookups.

**Validates: Requirements 2.3, 2.4**

Property 3: Preservation - Visual output identical

_For any_ input where the bug condition does NOT hold (timer updates, phase transitions, VBlank sync, palette loading), the fixed code SHALL produce exactly the same behavior as the original code, preserving all existing functionality for non-rendering-logic operations.

**Validates: Requirements 3.1, 3.2, 3.3, 3.4, 3.5**

## Fix Implementation

### Changes Required

Assuming our root cause analysis is correct:

**File**: `Makefile`

**Section**: `convert-backgrounds`

**Specific Changes**:
1. **Remove `-m!` flag**: Allow grit to generate the tilemap
2. **Use correct flags**: `-ftc -gB8 -mR8 -pn256` — 8bpp tiles, regular tilemap, 256-color palette. The exact flags: `-ftc -gB8 -mR8 -o$(BUILD)/assets/fondo`

---

**File**: `src/background_system.c`

**Function**: `background_init()`

**Specific Changes**:
1. **Remove row-by-row copy loop**: Delete the `for (row = 0; row < 20; row++)` loop
2. **Remove memset**: No need to clear the screenblock first since we copy all 2048 bytes
3. **Single memcpy for tilemap**: `memcpy((void*)MAP_BASE_ADR(16), fondoMap, fondoMapLen)`
4. **Keep everything else**: Palette copy, tile copy to charblock 1, BG0CNT register config unchanged

---

**File**: `src/sprite_system.c`

**Specific Changes**:
1. **Remove `SpriteInfo` struct and `sprite_table`**: No longer needed
2. **Remove `get_oam_shape()`**: Always ATTR0_SQUARE
3. **Remove `get_oam_size()`**: Always ATTR1_SIZE_64
4. **Remove `get_tile_index()`**: Replace with inline computation `(1 + fase * 64) * 2`
5. **Remove `calculate_center_x()` and `calculate_center_y()`**: Hardcode x=88, y=68
6. **Simplify `sprites_load_all()`**: Direct memcpy calls without struct indirection, keep sequential loading at tile offsets
7. **Simplify `sprite_show_centered()`**: Direct OAM register writes with constants, palette array for lookup

---

**File**: `include/sprite_system.h`

**Specific Changes**:
1. **Remove `SpriteInfo` typedef**: No longer exists
2. **Remove `calculate_center_x()` declaration**: Now internal constant
3. **Remove `calculate_center_y()` declaration**: Now internal constant
4. **Keep**: `FaseEvolutiva` enum, `sprites_load_all()`, `sprite_show_centered()`, `sprite_hide()` declarations
5. **Remove** VRAM_SPRITE_BASE and PALETTE_RAM_OBJ defines (use libgba constants directly)

## Testing Strategy

### Validation Approach

The testing strategy follows a two-phase approach: first, verify the build succeeds and the ROM produces correct output, then verify preservation of timing and phase behavior.

Since this is bare-metal GBA code without a test framework, validation is done through:
1. Successful compilation (no undefined symbols, correct grit output)
2. Visual verification in emulator (mGBA)
3. Code review of register values against GBA hardware documentation

### Exploratory Bug Condition Checking

**Goal**: Confirm the current code fails to build or produces incorrect output with the 256x256 background.

**Test Plan**: Attempt to build the project with current grit flags and verify that either `fondoMap`/`fondoMapLen` are missing (link error) or the background displays incorrectly.

**Test Cases**:
1. **Build test**: `make clean && make` — expect linker error or missing map data due to `-m!`
2. **Visual test**: If build succeeds, run in mGBA — expect corrupted/misaligned background
3. **Code inspection**: Verify row-by-row copy produces wrong offsets for 32-wide source data

**Expected Counterexamples**:
- `fondoMap` undefined or zero-length due to `-m!` flag
- If map existed, rows would be offset by 2 tiles each (30 vs 32 stride mismatch)

### Fix Checking

**Goal**: Verify that for all inputs where the bug condition holds, the fixed code produces correct rendering.

**Pseudocode:**
```
FOR ALL input WHERE isBugCondition(input) DO
  result := make_clean_and_build()
  ASSERT result.success = true
  ASSERT fondoMapLen = 2048
  ASSERT background_displays_correctly_in_emulator()
  ASSERT sprites_display_at_correct_position(88, 68)
END FOR
```

### Preservation Checking

**Goal**: Verify that for all inputs where the bug condition does NOT hold, the fixed code produces the same result as the original.

**Pseudocode:**
```
FOR ALL input WHERE NOT isBugCondition(input) DO
  ASSERT video_mode_unchanged()        // Mode 0 | BG0 | OBJ | OBJ_1D
  ASSERT phase_timing_unchanged()      // 2-second cycles
  ASSERT sprite_centering_unchanged()  // x=88, y=68 for 64x64
  ASSERT palette_behavior_unchanged()  // Update on phase change, [0]=0x0000
END FOR
```

**Testing Approach**: Manual verification is appropriate here because:
- GBA code runs on bare metal without OS or test framework support
- Property-based testing would require a GBA emulator harness
- The changes are mechanical simplifications with deterministic output
- Visual inspection in mGBA confirms correct behavior

**Test Cases**:
1. **Phase cycling preservation**: Run ROM in mGBA, verify sprites change every ~2 seconds
2. **Centering preservation**: Verify sprite appears at (88, 68) — same position as before
3. **Palette preservation**: Verify no color artifacts, transparent background around sprites
4. **BG0 config preservation**: Verify background renders behind sprites at priority 3

### Unit Tests

- Verify `make clean && make` compiles without errors or warnings
- Verify generated `fondo.h` contains `fondoMap`, `fondoMapLen`, `fondoTiles`, `fondoTilesLen`, `fondoPal`, `fondoPalLen`
- Verify `fondoMapLen` equals 2048 (32×32 tiles × 2 bytes each = 2048)
- Verify sprite tile data symbols are still generated correctly

### Property-Based Tests

- Not applicable for bare-metal GBA code without emulator harness
- Equivalent validation: exhaustive code review of all 5 phase transitions in emulator

### Integration Tests

- Full ROM test in mGBA: boot → see background → see huevo sprite centered → wait 2s → see bebé → continue cycle
- Verify no visual glitches during phase transitions
- Verify background remains static while sprites change
- Verify ROM size is reasonable (no bloated/missing assets)
