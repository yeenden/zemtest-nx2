#!/bin/bash
set -e
cd "$(dirname "$0")"

# Recreate release inputs locally. No generated files are needed in Git.
mkdir -p assets
python3 icon.py
python3 sound.py
python3 art.py
if [ "$1" = assets ]; then exit 0; fi

: "${DEVKITPRO:=/opt/devkitpro}"
export DEVKITPRO PATH="$DEVKITPRO/devkitA64/bin:$DEVKITPRO/tools/bin:$PATH"
nacptool --create "ZemTest" "${ZEMTEST_AUTHOR:-ZemTest}" "0.6.0" ZemTest.nacp
# Older nacptool releases fill only the first twelve language slots.
for index in 12 13 14 15; do
  dd if=ZemTest.nacp of=ZemTest.nacp bs=768 count=1 seek="$index" conv=notrunc 2>/dev/null
done
extra=(-Wl,--gc-sections,--wrap=fsdevUnmountAll,--wrap=fsExit,--wrap=_write_r)
if [ "${PADDLES_VIA_SL_SR:-0}" = 1 ]; then extra+=(-DPADDLES_VIA_SL_SR); fi
if [ "$1" = gl ];then
 source "$DEVKITPRO/switch2vars.sh"
 extra+=(-Wl,--wrap=fopen,--wrap=open,--wrap=_open_r)
 for op in opendir stat lstat access readlink realpath mkdir unlink rmdir rename mkstemps; do
  extra+=("-Wl,--wrap=$op")
 done
 aarch64-none-elf-gcc "${extra[@]}" $CFLAGS $CPPFLAGS -DGL_BUILD source/main.c source/runtime.c $LDFLAGS -specs=$DEVKITPRO/libounce/switch.specs -lEGL -lGLESv2 -lz -lnx -lm -o ZemTest-GL.elf
 elf2nro ZemTest-GL.elf ZemTest-GL.nro --icon=assets/icon.jpg --nacp=ZemTest.nacp
else
 aarch64-none-elf-gcc "${extra[@]}" -O2 -mcpu=cortex-a57 -mtp=soft -fPIE -D__SWITCH__ -I$DEVKITPRO/libnx/include -I$DEVKITPRO/portlibs/switch/include -specs=$DEVKITPRO/libnx/switch.specs source/main.c source/runtime.c -L$DEVKITPRO/libnx/lib -L$DEVKITPRO/portlibs/switch/lib -lz -lnx -lm -o ZemTest-Lichii.elf
 elf2nro ZemTest-Lichii.elf ZemTest-Lichii.nro --icon=assets/icon.jpg --nacp=ZemTest.nacp
fi
