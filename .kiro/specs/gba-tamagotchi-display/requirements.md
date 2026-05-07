# Documento de Requisitos: Prueba de Visualización del Tamagotchi GBA

## Introducción

Este documento define los requisitos para una prueba básica de visualización del Tamagotchi de dinosaurio para Game Boy Advance. Esta prueba se enfoca exclusivamente en mostrar el dinosaurio en el centro de la pantalla sobre fondo negro y cambiar automáticamente entre las diferentes fases evolutivas cada 2 segundos.

El objetivo es verificar que los sprites se cargan y renderizan correctamente antes de implementar la lógica de juego completa.

## Glosario

- **Sistema_Visualizacion**: El subsistema responsable de mostrar gráficos en la pantalla del GBA
- **Dinosaurio**: La mascota virtual representada por sprites en diferentes etapas evolutivas
- **Fase_Evolutiva**: El estado visual del dinosaurio (Huevo, Bebé, Juvenil, Adulto, Muerto)
- **Sprite**: Imagen gráfica 2D que representa al dinosaurio
- **Pantalla_GBA**: Pantalla del Game Boy Advance con resolución de 240x160 píxeles
- **Ciclo_Evolutivo**: Secuencia completa de fases: Huevo → Bebé → Juvenil → Adulto → Muerto → Huevo

## Requisitos

### Requisito 1: Inicialización del Sistema de Video

**User Story:** Como desarrollador, quiero inicializar el sistema de video del GBA, para que la prueba pueda mostrar gráficos en pantalla.

#### Acceptance Criteria

1. WHEN el programa inicia, THE Sistema_Visualizacion SHALL configurar el modo de video apropiado para sprites
2. WHEN el programa inicia, THE Sistema_Visualizacion SHALL habilitar el sistema de sprites
3. WHEN el programa inicia, THE Sistema_Visualizacion SHALL configurar un fondo negro en toda la Pantalla_GBA

### Requisito 2: Carga de Sprites del Dinosaurio

**User Story:** Como desarrollador, quiero cargar todos los sprites del dinosaurio en memoria, para que puedan ser mostrados durante el ciclo evolutivo.

#### Acceptance Criteria

1. THE Sistema_Visualizacion SHALL cargar el sprite del huevo (32x32 píxeles) desde huevo.png
2. THE Sistema_Visualizacion SHALL cargar el sprite del bebé (32x32 píxeles) desde bebe.png
3. THE Sistema_Visualizacion SHALL cargar el sprite del juvenil (48x48 píxeles) desde juvenil.png
4. THE Sistema_Visualizacion SHALL cargar el sprite del adulto (64x64 píxeles) desde adulto.png
5. THE Sistema_Visualizacion SHALL cargar el sprite del muerto desde muerto.png
6. THE Sistema_Visualizacion SHALL cargar las paletas de colores correspondientes a cada sprite

### Requisito 3: Posicionamiento Centrado del Dinosaurio

**User Story:** Como desarrollador, quiero ver el dinosaurio centrado en la pantalla, para que la visualización sea clara y consistente.

#### Acceptance Criteria

1. THE Sistema_Visualizacion SHALL posicionar el sprite del Dinosaurio centrado horizontalmente en la Pantalla_GBA
2. THE Sistema_Visualizacion SHALL posicionar el sprite del Dinosaurio centrado verticalmente en la Pantalla_GBA
3. WHEN la Fase_Evolutiva cambia, THE Sistema_Visualizacion SHALL mantener el sprite centrado independientemente de su tamaño

### Requisito 4: Cambio Automático de Fases Evolutivas

**User Story:** Como desarrollador, quiero que el dinosaurio cambie automáticamente de fase cada 2 segundos, para que pueda verificar que todos los sprites se muestran correctamente.

#### Acceptance Criteria

1. THE Sistema_Visualizacion SHALL cambiar la Fase_Evolutiva cada 2 segundos
2. THE Sistema_Visualizacion SHALL seguir el Ciclo_Evolutivo en orden: Huevo → Bebé → Juvenil → Adulto → Muerto
3. WHEN la Fase_Evolutiva es Muerto, THE Sistema_Visualizacion SHALL cambiar a Huevo después de 2 segundos
4. THE Sistema_Visualizacion SHALL continuar el Ciclo_Evolutivo indefinidamente

### Requisito 5: Renderizado de Sprites por Fase

**User Story:** Como desarrollador, quiero que cada fase evolutiva muestre el sprite correcto, para que pueda verificar la carga y visualización de todos los assets.

#### Acceptance Criteria

1. WHEN la Fase_Evolutiva es Huevo, THE Sistema_Visualizacion SHALL renderizar el sprite de huevo (32x32 píxeles)
2. WHEN la Fase_Evolutiva es Bebé, THE Sistema_Visualizacion SHALL renderizar el sprite de bebé (32x32 píxeles)
3. WHEN la Fase_Evolutiva es Juvenil, THE Sistema_Visualizacion SHALL renderizar el sprite de juvenil (48x48 píxeles)
4. WHEN la Fase_Evolutiva es Adulto, THE Sistema_Visualizacion SHALL renderizar el sprite de adulto (64x64 píxeles)
5. WHEN la Fase_Evolutiva es Muerto, THE Sistema_Visualizacion SHALL renderizar el sprite de muerto
6. WHEN la Fase_Evolutiva cambia, THE Sistema_Visualizacion SHALL actualizar el sprite visible en pantalla

### Requisito 6: Sincronización de Actualización de Pantalla

**User Story:** Como desarrollador, quiero que las actualizaciones de pantalla estén sincronizadas con el hardware, para que no haya parpadeos o artefactos visuales.

#### Acceptance Criteria

1. THE Sistema_Visualizacion SHALL esperar el período VBlank antes de actualizar sprites en pantalla
2. THE Sistema_Visualizacion SHALL mantener una visualización estable sin parpadeos durante los cambios de fase

## Notas Técnicas

### Sprites Disponibles

Los siguientes sprites están disponibles en la carpeta `assets/`:

**Dinosaurio:**
- Huevo: 32x32 píxeles (archivo: huevo.png)
- Bebé: 32x32 píxeles (archivo: bebe.png)
- Juvenil: 48x48 píxeles (archivo: juvenil.png)
- Adulto: 64x64 píxeles (archivo: adulto.png)
- Muerto: tamaño variable (archivo: muerto.png)

### Alcance de la Prueba

Esta es una prueba de visualización básica. **NO se incluyen en esta versión:**
- Estadísticas (vida, comida, agua)
- Indicadores visuales
- Interacción del usuario
- Lógica de juego
- Sistema de cuidados

El único comportamiento es el cambio automático de sprites cada 2 segundos siguiendo el ciclo evolutivo.

### Consideraciones de Implementación

- El temporizador de 2 segundos debe ser preciso y consistente
- El fondo negro puede implementarse configurando el color de backdrop
- Los sprites deben centrarse calculando: `posición = (dimensión_pantalla - dimensión_sprite) / 2`
- Para sprites de diferentes tamaños, recalcular la posición central en cada cambio de fase
- Usar VBlank para evitar tearing visual durante los cambios de sprite
