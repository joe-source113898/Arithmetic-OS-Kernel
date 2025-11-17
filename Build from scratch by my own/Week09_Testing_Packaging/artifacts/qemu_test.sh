#!/usr/bin/env bash
# Script para ejecutar QEMU en modo headless y capturar la salida
set -e
KERNEL=../../build/kernel.iso
if [ ! -f "$KERNEL" ]; then
  echo "Genera la ISO antes de correr este script" >&2
  exit 1
fi
qemu-system-i386 -cdrom "$KERNEL" -boot d -serial file:artifacts/qemu-output.log -display none -accel tcg
