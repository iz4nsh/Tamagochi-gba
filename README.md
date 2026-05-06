# Tamagotchi GBA - Prueba de Visualización

Prueba básica de visualización para Game Boy Advance que muestra sprites del dinosaurio Tamagotchi centrados en pantalla con fondo negro. Los sprites cambian automáticamente cada 2 segundos siguiendo el ciclo evolutivo.

## Requisitos

### Herramientas de Desarrollo

- **devkitARM**: Toolchain para desarrollo GBA
- **libgba**: Biblioteca de desarrollo para GBA
- **grit**: Herramienta de conversión de gráficos

### Instalación de devkitPro (Windows)

1. Descargar el instalador desde: https://github.com/devkitPro/installer/releases
2. Ejecutar el instalador y seleccionar "GBA Development"
3. Configurar la variable de entorno `DEVKITARM`:
   ```
   DEVKITARM=C:\devkitPro\devkitARM
   DEVKITPRO=C:\devkitPro
   ```

## Estructura del Proyecto

```
.
├── assets/          # Sprites PNG originales
├── src/             # Código fuente C
├── include/         # Archivos de cabecera
├── build/           # Archivos compilados (generado)
├── Makefile         # Script de compilación
└── README.md        # Este archivo
```

## Compilación

Para compilar el proyecto:

```bash
make
```

Esto generará:
- `tamagotchi.elf`: Ejecutable en formato ELF
- `tamagotchi.gba`: ROM para Game Boy Advance

Para limpiar los archivos compilados:

```bash
make clean
```

## Ejecución

### En Emulador

Se recomienda usar uno de estos emuladores:

- **mGBA**: https://mgba.io/
- **VBA-M**: https://vba-m.com/

Abrir el archivo `tamagotchi.gba` con el emulador.

### En Hardware Real

Flashear `tamagotchi.gba` en un cartucho de desarrollo compatible.

## Comportamiento Esperado

1. Pantalla con fondo negro
2. Sprite del dinosaurio centrado
3. Cambio automático cada 2 segundos:
   - Huevo (32x32) → Bebé (32x32) → Juvenil (48x48) → Adulto (64x64) → Muerto → Huevo...

## Sprites Disponibles

- `huevo.png`: 32x32 píxeles
- `bebe.png`: 32x32 píxeles
- `juvenil.png`: 48x48 píxeles
- `adulto.png`: 64x64 píxeles
- `muerto.png`: Tamaño variable

## Notas Técnicas

- **Modo de video**: Modo 0 con sprites habilitados
- **Formato de sprites**: 256 colores, tiles de 8x8
- **Sincronización**: VBlank para evitar tearing
- **Temporizador**: 120 frames = 2 segundos (60 FPS)
