# PKMigrate — Native Nintendo 3DS Homebrew (.3dsx & .cia)
# Migrates 6 Gen 3 GBA Pokemon (PK3) directly into Gen 4 DP / Pt / HGSS Pal Park (EK4)
# Built with devkitPro 3ds-dev (libctru + citro2d + citro3d + tex3ds)
# Install toolchain: sudo dkp-pacman -S 3ds-dev && make && make cia

ifeq ($(strip $(DEVKITARM)),)
$(error "Please set DEVKITARM in your environment. export DEVKITARM=<path to>devkitARM")
endif

TOPDIR ?= $(CURDIR)

# SMDH application icon (keep the established meta/ location)
APP_ICON := $(TOPDIR)/meta/icon.png

include $(DEVKITARM)/3ds_rules

TARGET      := PKMigrate
BUILD       := build
SOURCES     := source
INCLUDES    := source build
DATA        := data
GRAPHICS    := gfx
ROMFS       := romfs

APP_TITLE        := PKMigrate
APP_DESCRIPTION  := Pal Park Simulator for Pokémon's Gen IV Titles
APP_AUTHOR       := patplaysgames
APP_ICON         := $(TOPDIR)/meta/icon.png
APP_PRODUCT_CODE := CTR-P-PKMG
APP_UNIQUE_ID    := 0xF5A41

ARCH        := -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft
CFLAGS      := -g -Wall -O2 -mword-relocations -ffunction-sections $(ARCH)
CFLAGS      += $(INCLUDE) -D__3DS__
CXXFLAGS    := $(CFLAGS) -fno-rtti -fno-exceptions -std=gnu++17
LDFLAGS     := -specs=3dsx.specs -g $(ARCH) -Wl,-Map,$(notdir $*.map)

LIBS        := -lcitro2d -lcitro3d -lctru -lm
LIBDIRS     := $(CTRULIB) $(PORTLIBS)

ifneq ($(BUILD),$(notdir $(CURDIR)))

export OUTPUT   := $(CURDIR)/$(TARGET)
export TOPDIR   := $(CURDIR)
export VPATH    := $(foreach dir,$(SOURCES),$(CURDIR)/$(dir))
export DEPSDIR  := $(CURDIR)/$(BUILD)

# Link with g++ so C++ standard library symbols resolve cleanly
export LD       := $(CXX)

# Embed RomFS (gfx/*.t3x, sfx/*.wav, bgm/lab_intro.wav) and SMDH metadata
export APP_TITLE
export APP_DESCRIPTION
export APP_AUTHOR
export APP_ICON := $(CURDIR)/meta/icon.png
export ICON     := $(CURDIR)/meta/icon.png
export _3DSXFLAGS += --smdh=$(OUTPUT).smdh --romfs=$(CURDIR)/$(ROMFS)

CFILES      := $(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.c)))
CPPFILES    := $(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.cpp)))
T3SFILES    := $(foreach dir,$(GRAPHICS),$(notdir $(wildcard $(dir)/*.t3s)))
export T3XFILES := $(foreach f,$(T3SFILES),$(CURDIR)/$(ROMFS)/gfx/$(f:.t3s=.t3x))
export T3HFILES := $(foreach f,$(T3SFILES),$(CURDIR)/$(BUILD)/$(f:.t3s=.h))

export OFILES := $(CPPFILES:.cpp=.o) $(CFILES:.c=.o)
export INCLUDE := $(foreach dir,$(INCLUDES),-I$(CURDIR)/$(dir)) $(foreach dir,$(LIBDIRS),-I$(dir)/include)
export LIBPATHS := $(foreach dir,$(LIBDIRS),-L$(dir)/lib)

.PHONY: $(BUILD) gfx_atlas clean all cia

all: $(BUILD)

gfx_atlas:
	@mkdir -p $(ROMFS)/gfx $(BUILD)
	@echo "Packing 3DS startup spritesheet via tex3ds..."
	tex3ds -i gfx/startup.t3s -H $(BUILD)/startup.h -o $(ROMFS)/gfx/startup.t3x
	@echo "Packing HD 800x480 Prof. PJ Laboratory backdrop via tex3ds..."
	tex3ds -i gfx/lab_bg.t3s -H $(BUILD)/lab_bg.h -o $(ROMFS)/gfx/lab_bg.t3x
	@echo "Packing Lab Intro UI chrome spritesheet via tex3ds..."
	tex3ds -i gfx/lab_intro.t3s -H $(BUILD)/lab_intro.h -o $(ROMFS)/gfx/lab_intro.t3x
	@echo "Packing 12 Prof. PJ 212x212 expression portraits via tex3ds..."
	tex3ds -i gfx/lab_portraits.t3s -H $(BUILD)/lab_portraits.h -o $(ROMFS)/gfx/lab_portraits.t3x
	@echo "Packing 3DS Pal Park Box Picker UI buttons, slots & signal ring via tex3ds..."
	tex3ds -i gfx/box_picker.t3s -H $(BUILD)/box_picker.h -o $(ROMFS)/gfx/box_picker.t3x
	@echo "Packing all 421 Gen 1-3 Pokemon mini-sprites (40x30) via tex3ds..."
	tex3ds -i gfx/pokemon_sprites.t3s -H $(BUILD)/pokemon_sprites.h -o $(ROMFS)/gfx/pokemon_sprites.t3x
	@echo "Packing GBA/NDS game boxarts, banners & transfer UI sprites via tex3ds..."
	tex3ds -i gfx/boxart.t3s -H $(BUILD)/boxart.h -o $(ROMFS)/gfx/boxart.t3x

$(BUILD): gfx_atlas
	@mkdir -p $@
	@echo "Checking PKMigrate SMDH icon..."
	@echo "APP_ICON=$(APP_ICON)"
	@test -f "$(APP_ICON)" || (echo "ERROR: Missing icon: $(APP_ICON)" && exit 1)
	@python3 -c "import struct; p='$(APP_ICON)'; f=open(p,'rb'); d=f.read(24); assert d[:8] == b'\x89PNG\r\n\x1a\n', 'Invalid PNG signature'; w,h=struct.unpack('>II',d[16:24]); print(f'PNG verified: {w}x{h}')"
	@$(MAKE) --no-print-directory -C $(BUILD) -f $(CURDIR)/Makefile

cia: all
	@echo "Preparing 3DS HOME Menu banner, audio jingle & 48x48 icon..."
	@mkdir -p $(BUILD)/meta
	@cp meta/icon.png $(BUILD)/meta/icon.png
	@if [ -f meta/banner.wav ]; then \
		cp meta/banner.wav $(BUILD)/meta/banner.wav; \
	else \
		python3 -c "import wave,struct; w=wave.open('$(BUILD)/meta/banner.wav','wb'); w.setnchannels(2); w.setsampwidth(2); w.setframerate(22050); w.writeframes(struct.pack('<hh',0,0)*4410); w.close()"; \
	fi
	@if [ -f meta/banner.cgfx ]; then \
		echo "Packaging animated 3D floating CGFX banner (meta/banner.cgfx)..."; \
		cp meta/banner.cgfx $(BUILD)/meta/banner.cgfx; \
		bannertool makebanner -ci $(BUILD)/meta/banner.cgfx -a $(BUILD)/meta/banner.wav -o $(BUILD)/meta/banner.bnr; \
	else \
		echo "Packaging 2D PNG banner fallback (meta/banner.png)..."; \
		test -f meta/banner.png || (echo "ERROR: Missing both meta/banner.cgfx and meta/banner.png" && exit 1); \
		cp meta/banner.png $(BUILD)/meta/banner.png; \
		bannertool makebanner -i $(BUILD)/meta/banner.png -a $(BUILD)/meta/banner.wav -o $(BUILD)/meta/banner.bnr; \
	fi
	bannertool makesmdh -s "$(APP_TITLE)" -l "$(APP_DESCRIPTION)" -p "$(APP_AUTHOR)" -i $(BUILD)/meta/icon.png -o $(BUILD)/meta/icon.icn
	@echo "Building $(TARGET).cia with RomFS (configured via meta/PKMigrate.rsf)..."
	makerom -f cia -o $(TARGET).cia -elf $(TARGET).elf -rsf meta/PKMigrate.rsf -banner $(BUILD)/meta/banner.bnr -icon $(BUILD)/meta/icon.icn -exefslogo

clean:
	@echo clean ...
	@rm -fr $(BUILD) $(ROMFS)/gfx/*.t3x $(TARGET).3dsx $(TARGET).elf $(TARGET).smdh $(TARGET).cia

else

DEPENDS := $(OFILES:.o=.d)

$(OUTPUT).3dsx : $(OUTPUT).elf $(OUTPUT).smdh
$(OUTPUT).elf  : $(OFILES)

-include $(DEPENDS)

endif
