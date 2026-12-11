CC = arm-none-eabi-gcc

CFLAGS = -mcpu=cortex-m3 \
		-mthumb \
		-ffreestanding \
		-fno-builtin \
		-Wall \
		-Wextra \
		-g

LDFLAGS = -nostdlib \
		-T linker.ld \
		-Wl,-Map=build/firmware.map \
		-Wl,--build-id=none

SRC = src/main.c startup/startup.c

TARGET = build/firmware.elf

all: $(TARGET)

$(TARGET): $(SRC) linker.ld
	mkdir -p build
	$(CC) $(CFLAGS) $(SRC) $(LDFLAGS) -o $(TARGET)

clean:
	rm -rf build

.PHONY: all clean