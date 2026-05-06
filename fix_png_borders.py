#!/usr/bin/env python3
"""
Script para limpiar SOLO los bordes semi-transparentes de los PNGs
Mantiene el contenido principal intacto
"""

try:
    from PIL import Image
    import os
except ImportError:
    print("ERROR: Necesitas instalar Pillow")
    print("Ejecuta: pip install Pillow")
    exit(1)

def fix_png_borders(input_path, output_path=None, alpha_threshold=128):
    """
    Limpia los bordes semi-transparentes de un PNG
    - Píxeles con alpha < threshold → completamente transparentes (0,0,0,0)
    - Píxeles con alpha >= threshold → completamente opacos (r,g,b,255)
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
            
            if a < alpha_threshold:
                # Píxel semi-transparente o transparente → hacerlo completamente transparente
                pixels[x, y] = (0, 0, 0, 0)
                modified_count += 1
            elif a < 255:
                # Píxel casi opaco → hacerlo completamente opaco
                pixels[x, y] = (r, g, b, 255)
                modified_count += 1
    
    # Guardar
    img.save(output_path, "PNG")
    print(f"✓ {os.path.basename(input_path)}: {modified_count} píxeles limpiados")
    return modified_count

# Procesar todos los sprites
sprites = ["huevo", "bebe", "juvenil", "adulto", "muerto"]

print("=" * 60)
print("Limpiando bordes semi-transparentes de sprites...")
print("Threshold: alpha < 128 = transparente, alpha >= 128 = opaco")
print("=" * 60)

total_modified = 0
for sprite in sprites:
    input_file = f"assets/{sprite}.png"
    if os.path.exists(input_file):
        count = fix_png_borders(input_file, alpha_threshold=128)
        total_modified += count
    else:
        print(f"✗ No encontrado: {input_file}")

print("=" * 60)
print(f"Total: {total_modified} píxeles modificados")
print("\nAhora ejecuta:")
print("  make convert-sprites")
print("  make")
print("=" * 60)
