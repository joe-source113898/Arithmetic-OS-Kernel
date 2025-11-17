#!/usr/bin/env bash
set -e
commands=(i686-elf-gcc i686-elf-ld i686-elf-objcopy i686-elf-as i686-elf-grub-mkrescue qemu-system-i386 nasm)
missing=0
for cmd in "${commands[@]}"; do
    if ! command -v "$cmd" >/dev/null 2>&1; then
        echo "[FAIL] $cmd no encontrado"
        missing=1
    else
        echo "[ OK ] $cmd -> $(command -v "$cmd")"
    fi
done
if [ $missing -eq 0 ]; then
    echo "Entorno listo."
else
    echo "Faltan dependencias." >&2
    exit 1
fi
