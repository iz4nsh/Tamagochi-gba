#!/usr/bin/env python3
"""
Script para eliminar COMPLETAMENTE los bordes semi-transparentes
Hace que SOLO los píxeles completamente opacos (alpha=255) sean visibles
"""

try:
    from PIL import Image
    import os
except ImportError:
    print("ERROR: Necesitas instalar Pillow")
    print("Ejecuta: pip install Pillow")
    exit(1)

def fix_sprite_borders_aggressive(input_path, output_path=None):
    """
    Elimina todos los píxeles que no sean completamente opacos
    - alpha < 255 → completamente transparente (0,0,0,0)
    - alpha == 255 → mantener como está
    """
    if output_path is None:
        output_path = input_path
    
    # Abrir imagen
    img = Image.open(input_path).convert("RGBA")
    pixels = img.load()
    width, height = img.size
    
    modified_count = 0
    
    # Procesar cada píxel
    for y in range(height):
        for x in range(width):
            r, g, b, a = pixels[x, y]
            
            # Si NO es completamente opaco, hacerlo completamente transparente
            if a < 255:
                pixels[x, y] = (0, 0, 0, 0)
                modified_count += 1
    
    # Guardar
    img.save(output_path, "PNG")
    print(f"✓ {os.path.basename(input_path)}: {modified_count} píxeles limpiados")
    return modified_count

# Procesar todos los sprites
sprites = ["huevo", "bebe", "juvenil", "adulto", "muerto"]

print("=" * 60)
print("Eliminando bordes semi-transparentes (modo agresivo)")
print("Solo píxeles con alpha=255 serán visibles")
print("=" * 60)

total_modified = 0
for sprite in sprites:
    input_file = f"assets/{sprite}.png"
    if os.path.exists(input_file):
        count = fix_sprite_borders_aggressive(input_file)
        total_modified += count
    else:
        print(f"✗ No encontrado: {input_file}")

print("=" * 60)
print(f"Total: {total_modified} píxeles modificados")
print("\nAhora ejecuta:")
print("  make convert-sprites")
print("  make")
print("=" * 60)
