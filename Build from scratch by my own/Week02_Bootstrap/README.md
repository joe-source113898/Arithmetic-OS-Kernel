# Semana 02: Bootloader mínimo y estructura de proyecto

## Entregables esperados
- Bootloader NASM que salta a 32 bits y llama a _start en C.
- Linker script inicial y árbol de directorios src/, include/.
- Objetivo Makefile para compilar y ejecutar con qemu -kernel.

## Checklist sugerido
- [ ] Código fuente actualizado y compilando.
- [ ] Evidencia de pruebas (capturas, logs, scripts).
- [ ] Documentación breve en `notes/` describiendo decisiones.
- [ ] Actualización del README principal si aplica.

## Archivos de trabajo sugeridos

- `notes/bootloader_plan.md`: Plan del bootloader y objetivos de la semana.
- `notes/memory_map.md`: Mapa de memoria con direcciones clave.
- `artifacts/bootloader.asm`: Plantilla del bootloader en ASM.
- `artifacts/kernel_entry.c`: Punto de entrada provisional en C.
- `artifacts/linker.ld`: Linker script inicial.
- `artifacts/Makefile`: Makefile base con reglas mínimas.
