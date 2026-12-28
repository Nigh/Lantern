REV := 009bdec7ed77c9b782a258c064c227e15ec19498
CMSIS := sdk/Libraries/CMSIS
DEVICE := $(CMSIS)/Device/PY32F0xx
LD_SCRIPT := sdk/Libraries/LDScripts/py32f002ax5.ld

export PATH := $(HOME)/Apps/gcc-arm/bin:$(HOME)/.local/bin:$(PATH)
PYOCD ?= uvx pyocd@0.47.0
PACK := sdk/Misc/Puya.PY32F0xx_DFP.1.1.7.pack

.PHONY: all test flash flash-openocd
all: build/lantern.bin

flash: build/lantern.elf
	$(PYOCD) load --pack $(PACK) -t py32f002ax5 -f 1000000 -e sector $<

flash-openocd: build/lantern.bin build/loader.bin
	openocd -f daplink.cfg -c "flash_lantern; shutdown"

build/loader.bin: sdk/$(REV) | build
	arm-none-eabi-objcopy -O binary -j PrgCode -j PrgData \
		sdk/Misc/Flash/JLinkDevices/Puya/PY32/PY32F002A_24.FLM $@

sdk/$(REV):
	git init -q sdk
	git -C sdk fetch --depth=1 https://github.com/IOsetting/py32f0-template.git $(REV)
	git -C sdk checkout -q --detach $(REV)
	touch $@

build:
	mkdir -p $@

build/lantern.elf: main.c dimming.h sdk/$(REV) | build
	arm-none-eabi-gcc -mcpu=cortex-m0plus -mthumb -Os -Wall -Wextra \
		-DPY32F002Ax5 -I$(CMSIS)/Core/Include -I$(DEVICE)/Include \
		-ffunction-sections -fdata-sections -Wl,--gc-sections --specs=nosys.specs \
		-T$(LD_SCRIPT) $(DEVICE)/Source/gcc/startup_py32f002a.s \
		$(DEVICE)/Source/system_py32f0xx.c main.c -o $@

build/lantern.bin: build/lantern.elf
	arm-none-eabi-objcopy -O binary $< $@

test: | build
	$(CC) -Wall -Wextra test_dimming.c -o build/test_dimming
	./build/test_dimming
