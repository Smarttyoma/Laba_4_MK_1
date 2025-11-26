@echo off
echo Компиляция проекта STM32...

"C:\Program Files (x86)\GNU Arm Embedded Toolchain\bin\arm-none-eabi-gcc.exe" -mcpu=cortex-m3 -mthumb -Os -g -Wall -ffunction-sections -fdata-sections -Wl,--gc-sections -Tstm32f103c8t6.ld main.c -o output.elf

"C:\Program Files (x86)\GNU Arm Embedded Toolchain\bin\arm-none-eabi-objcopy.exe" -O binary output.elf output.bin

echo Готово! Файл output.bin создан.
pause