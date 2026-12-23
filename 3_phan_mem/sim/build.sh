#!/bin/bash
# Biên dịch một chương trình thử thành ELF cho Mega (dùng để kiểm tra trên máy, không thay Arduino IDE).
# Cần: apt install arduino-core-avr gcc-avr avr-libc simavr libsimavr-dev libelf-dev
# Dùng: ./build.sh bai3_test_encoder -> build/bai3_test_encoder.elf
set -e
cd "$(dirname "$0")"; S=$1; B=build/$S; mkdir -p "$B"
A=/usr/share/arduino/hardware/arduino/avr; L=../libraries/ConLacHW/src
F="-mmcu=atmega2560 -DF_CPU=16000000L -DARDUINO=10819 -DARDUINO_AVR_MEGA2560 -DARDUINO_ARCH_AVR -Os -w -ffunction-sections -fdata-sections -flto -I$A/cores/arduino -I$A/variants/mega -I$L"
X="$F -std=gnu++11 -fno-exceptions -fpermissive -fno-threadsafe-statics"
[ -f build/core/core.a ] || { mkdir -p build/core
  for f in $A/cores/arduino/*.c;   do avr-gcc $F -std=gnu11 -c "$f" -o build/core/$(basename "$f").o; done
  for f in $A/cores/arduino/*.cpp; do avr-g++ $X -c "$f" -o build/core/$(basename "$f").o; done
  avr-gcc-ar rcs build/core/core.a build/core/*.o; }
for f in $L/*.cpp; do avr-g++ $X -c "$f" -o "$B/$(basename "$f").o"; done
avr-g++ $X -x c++ -include Arduino.h -c "../tests/$S/$S.ino" -o "$B/$S.o"
avr-g++ $F -fuse-linker-plugin -Wl,--gc-sections "$B"/*.o build/core/core.a -lm -o "build/$S.elf"
avr-size "build/$S.elf" | tail -1
