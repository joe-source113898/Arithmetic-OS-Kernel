# Semana 04: GDT/IDT e ISR básicas

## Entregables esperados
- Implementación de GDT con segmentos planos.
- IDT con handlers para excepciones 0-31 y mensajes de diagnóstico.
- Documentación de pruebas (forzar #DE, #GP).

## Checklist sugerido
- [ ] Código fuente actualizado y compilando.
- [ ] Evidencia de pruebas (capturas, logs, scripts).
- [ ] Documentación breve en `notes/` describiendo decisiones.
- [ ] Actualización del README principal si aplica.

## Archivos de trabajo sugeridos

- `notes/gdt_idt_notes.md`: Detalles técnicos de GDT e IDT.
- `notes/fault_tests.md`: Casos de prueba de excepciones.
- `artifacts/gdt.c`: Fuente recomendado para la GDT.
- `artifacts/gdt_flush.S`: Rutina de recarga de GDT.
- `artifacts/idt.c`: Definición de la tabla IDT.
- `artifacts/isr_stubs.S`: Stubs de ISR para excepciones.
