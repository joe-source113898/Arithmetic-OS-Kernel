# Plan de entregables semanales

Resumen de carpetas y entregables esperados para desarrollar el kernel desde cero.

## Semana 01 – Fundamentos de arquitectura y entorno

Entregables clave:
- Resumen de estudio (modo real vs protegido, IDT, GDT, paging).
- Script toolchain-check.sh verificando presencia de i686-elf-gcc, ld, objcopy, qemu.
- Anotaciones de entorno (versiones, variables de entorno, comandos de instalación).

Estructura sugerida:

- `Week01_Fundamentals/README.md` – Resumen y checklist.
- `Week01_Fundamentals/notes/` – apuntes breves o diagramas.
- `Week01_Fundamentals/artifacts/` – binarios, scripts y capturas.

---

## Semana 02 – Bootloader mínimo y estructura de proyecto

Entregables clave:
- Bootloader NASM que salta a 32 bits y llama a _start en C.
- Linker script inicial y árbol de directorios src/, include/.
- Objetivo Makefile para compilar y ejecutar con qemu -kernel.

Estructura sugerida:

- `Week02_Bootstrap/README.md` – Resumen y checklist.
- `Week02_Bootstrap/notes/` – apuntes breves o diagramas.
- `Week02_Bootstrap/artifacts/` – binarios, scripts y capturas.

---

## Semana 03 – Integración Multiboot y consola VGA

Entregables clave:
- Encabezado Multiboot válido incluido en el ELF.
- Librería VGA texto con console_write/printf mínimo.
- ISO arrancable vía GRUB con mensaje de bienvenida.

Estructura sugerida:

- `Week03_Multiboot_Console/README.md` – Resumen y checklist.
- `Week03_Multiboot_Console/notes/` – apuntes breves o diagramas.
- `Week03_Multiboot_Console/artifacts/` – binarios, scripts y capturas.

---

## Semana 04 – GDT/IDT e ISR básicas

Entregables clave:
- Implementación de GDT con segmentos planos.
- IDT con handlers para excepciones 0-31 y mensajes de diagnóstico.
- Documentación de pruebas (forzar #DE, #GP).

Estructura sugerida:

- `Week04_GDT_IDT/README.md` – Resumen y checklist.
- `Week04_GDT_IDT/notes/` – apuntes breves o diagramas.
- `Week04_GDT_IDT/artifacts/` – binarios, scripts y capturas.

---

## Semana 05 – PIC, PIT e interrupciones externas

Entregables clave:
- Remapeo del PIC y máscara de IRQs.
- Configuración del PIT a 100 Hz y contador global.
- Demo que muestra ticks y maneja IRQ espurias.

Estructura sugerida:

- `Week05_PIC_PIT/README.md` – Resumen y checklist.
- `Week05_PIC_PIT/notes/` – apuntes breves o diagramas.
- `Week05_PIC_PIT/artifacts/` – binarios, scripts y capturas.

---

## Semana 06 – Scheduler cooperativo

Entregables clave:
- Estructura TCB con stacks dedicados.
- Scheduler round-robin accionado por PIT.
- Demo con al menos dos hilos alternando mensajes.

Estructura sugerida:

- `Week06_Scheduler/README.md` – Resumen y checklist.
- `Week06_Scheduler/notes/` – apuntes breves o diagramas.
- `Week06_Scheduler/artifacts/` – binarios, scripts y capturas.

---

## Semana 07 – Driver PS/2 y utilidades básicas

Entregables clave:
- Driver PS/2 con buffer circular y soporte Shift/Backspace.
- Refuerzo de librería string/stdarg freestanding.
- Pruebas de entrada que muestren eco en consola.

Estructura sugerida:

- `Week07_Keyboard_Drivers/README.md` – Resumen y checklist.
- `Week07_Keyboard_Drivers/notes/` – apuntes breves o diagramas.
- `Week07_Keyboard_Drivers/artifacts/` – binarios, scripts y capturas.

---

## Semana 08 – Shell aritmética e interacción

Entregables clave:
- Parser de expresiones numéricas con validación.
- Shell interactiva con prompt y manejo de errores.
- Registro de casos de prueba (sumas/restas válidas e inválidas).

Estructura sugerida:

- `Week08_Arithmetic_Shell/README.md` – Resumen y checklist.
- `Week08_Arithmetic_Shell/notes/` – apuntes breves o diagramas.
- `Week08_Arithmetic_Shell/artifacts/` – binarios, scripts y capturas.

---

## Semana 09 – Empaquetado, pruebas y automatización

Entregables clave:
- Objetivo make test que arranque QEMU headless e inyecte scancodes.
- Documentación README actualizada con pasos de build/run.
- ISO final empaquetada junto con script de generación.

Estructura sugerida:

- `Week09_Testing_Packaging/README.md` – Resumen y checklist.
- `Week09_Testing_Packaging/notes/` – apuntes breves o diagramas.
- `Week09_Testing_Packaging/artifacts/` – binarios, scripts y capturas.

---

## Semana 10 – Pruebas en hardware y roadmap futuro

Entregables clave:
- Proceso para volcar ISO a USB y probar en HP Mini.
- Checklist de BIOS/UEFI y problemas comunes.
- Roadmap de siguientes hitos (memoria, drivers adicionales).

Estructura sugerida:

- `Week10_Hardware_Plan/README.md` – Resumen y checklist.
- `Week10_Hardware_Plan/notes/` – apuntes breves o diagramas.
- `Week10_Hardware_Plan/artifacts/` – binarios, scripts y capturas.

---

