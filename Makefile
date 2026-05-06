#---------------------------------------------------------------------------------
# Makefile para Tamagotchi GBA - Prueba de Visualización
#---------------------------------------------------------------------------------

#---------------------------------------------------------------------------------
# Configuración de devkitARM
#---------------------------------------------------------------------------------
ifeq ($(strip $(DEVKITARM)),)
$(error "Por favor configura DEVKITARM en tu entorno. export DEVKITARM=<path to>devkitARM")
endif

include $(DEVKITARM)/gba_rules

#---------------------------------------------------------------------------------
# Configuración del proyecto
#---------------------------------------------------------------------------------
TARGET      := tamagotchi
BUILD       := build
SOURCES     := src
INCLUDES    := include
GRAPHICS    := assets

#---------------------------------------------------------------------------------
# Opciones de compilación
#---------------------------------------------------------------------------------
ARCH        := -mthumb-interwork -mthumb

CFLAGS      := -g -Wall -O2 \
               $(ARCH) \
               -I$(CURDIR)/$(INCLUDES) \
               -I$(CURDIR)/$(BUILD)/assets \
               -IC:/devkitPro/libgba/include \
               -ffunction-sections -fdata-sections

LDFLAGS     := -g $(ARCH) -Wl,-Map,$(BUILD)/$(TARGET).map -specs=gba.specs

#---------------------------------------------------------------------------------
# Librerías necesarias
#---------------------------------------------------------------------------------
LIBS        := -lgba

LIBPATHS    := -LC:/devkitPro/libgba/lib

#---------------------------------------------------------------------------------
# Archivos fuente
#---------------------------------------------------------------------------------
CFILES      := $(wildcard $(SOURCES)/*.c)
OFILES      := $(patsubst $(SOURCES)/%.c,$(BUILD)/%.o,$(CFILES))

# Archivos de sprites generados
SPRITE_CFILES := $(BUILD)/assets/huevo.c $(BUILD)/assets/bebe.c \
                 $(BUILD)/assets/juvenil.c $(BUILD)/assets/adulto.c \
                 $(BUILD)/assets/muerto.c
SPRITE_OFILES := $(patsubst $(BUILD)/assets/%.c,$(BUILD)/assets/%.o,$(SPRITE_CFILES))
SPRITE_HEADERS := $(BUILD)/assets/huevo.h $(BUILD)/assets/bebe.h \
                  $(BUILD)/assets/juvenil.h $(BUILD)/assets/adulto.h \
                  $(BUILD)/assets/muerto.h

# Archivos de fondos generados
BG_CFILES := $(BUILD)/assets/fondo.c
BG_OFILES := $(patsubst $(BUILD)/assets/%.c,$(BUILD)/assets/%.o,$(BG_CFILES))
BG_HEADERS := $(BUILD)/assets/fondo.h

# Todos los archivos objeto
ALL_OFILES := $(OFILES) $(SPRITE_OFILES) $(BG_OFILES)

#---------------------------------------------------------------------------------
# Reglas principales
#---------------------------------------------------------------------------------
.PHONY: all clean convert-sprites convert-backgrounds

all: $(BUILD) $(BUILD)/$(TARGET).gba

$(BUILD):
	@mkdir -p $@
	@mkdir -p $(BUILD)/assets

$(BUILD)/$(TARGET).gba: $(BUILD)/$(TARGET).elf
	@echo Creando ROM $(notdir $@)...
	@$(OBJCOPY) -O binary $< $@
	@gbafix $@

$(BUILD)/$(TARGET).elf: $(ALL_OFILES)
	@echo Enlazando $(notdir $@)...
	@$(CC) $(LDFLAGS) $(ALL_OFILES) $(LIBPATHS) $(LIBS) -o $@

# Los archivos objeto dependen de los sprites convertidos
$(BUILD)/%.o: $(SOURCES)/%.c $(SPRITE_HEADERS) $(BG_HEADERS)
	@echo Compilando $(notdir $<)...
	@$(CC) $(CFLAGS) -c $< -o $@

# Compilar archivos de sprites
$(BUILD)/assets/%.o: $(BUILD)/assets/%.c
	@echo Compilando sprite $(notdir $<)...
	@$(CC) $(CFLAGS) -c $< -o $@

# Regla para generar los sprites
$(SPRITE_HEADERS): convert-sprites

# Regla para generar los fondos
$(BG_HEADERS): convert-backgrounds

#---------------------------------------------------------------------------------
clean:
	@echo Limpiando...
	@rm -fr $(BUILD) $(TARGET).elf $(TARGET).gba

#---------------------------------------------------------------------------------
# Conversión de sprites PNG a formato GBA usando grit
#---------------------------------------------------------------------------------
convert-sprites:
	@echo Convirtiendo sprites PNG a formato GBA...
	@mkdir -p $(BUILD)/assets
	@grit $(GRAPHICS)/huevo.png -ftc -gB8 -gT8 -m! -gTFF00FF -pT0 -o$(BUILD)/assets/huevo
	@grit $(GRAPHICS)/bebe.png -ftc -gB8 -gT8 -m! -gTFF00FF -pT0 -o$(BUILD)/assets/bebe
	@grit $(GRAPHICS)/juvenil.png -ftc -gB8 -gT8 -m! -gTFF00FF -pT0 -o$(BUILD)/assets/juvenil
	@grit $(GRAPHICS)/adulto.png -ftc -gB8 -gT8 -m! -gTFF00FF -pT0 -o$(BUILD)/assets/adulto
	@grit $(GRAPHICS)/muerto.png -ftc -gB8 -gT8 -m! -gTFF00FF -pT0 -o$(BUILD)/assets/muerto
	@echo Conversión de sprites completada.

#---------------------------------------------------------------------------------
# Conversión de fondos PNG a formato GBA usando grit
#---------------------------------------------------------------------------------
convert-backgrounds:
	@echo Convirtiendo fondos PNG a formato GBA...
	@mkdir -p $(BUILD)/assets
	@grit $(GRAPHICS)/fondo.png -ftc -gB8 -mRtf -m! -o$(BUILD)/assets/fondo
	@echo Conversión de fondos completada.
