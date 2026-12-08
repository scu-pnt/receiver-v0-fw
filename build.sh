rm -f bin/*

arm-none-eabi-gcc -mcpu=cortex-m0plus -c main.c -o bin/main.o -Wall -Wextra -Wpedantic -g
arm-none-eabi-gcc -T link.ld -nostdlib bin/main.o -o bin/fw.elf
arm-none-eabi-objcopy -O binary bin/fw.elf bin/fw.bin