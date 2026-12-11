# GTS2 for PS4 — Estado del port

## Estado actual
Este repositorio es un prototipo de reconstrucción independiente. No contiene el juego original ni un port jugable.

- [x] Repositorio GitHub conectado y escritura habilitada.
- [x] Núcleo de simulación C++ mínimo incorporado.
- [x] CI de host ejecutada con compilación y pruebas aprobadas.
- [x] Objeto freestanding compilado con el triple OpenOrbis `x86_64-pc-freebsd12-elf` en GitHub Actions.
- [ ] Enlazar el prototipo con las bibliotecas y el CRT de OpenOrbis.
- [ ] Generar y validar EBOOT.BIN/SELF.
- [ ] Integrar el catálogo completo de camiones y recursos 3D.
- [ ] Renderizador, mundo, controles DualShock 4, audio, menús y guardado.
- [ ] Crear y validar GP4 y PKG.

## Prototipo disponible
El código de `src/vehicle.cpp` es una implementación compacta independiente de dinámica longitudinal y giro. Sus parámetros de masa, par, relaciones de transmisión, resistencia y adherencia son aproximados y no deben presentarse como valores internos verificados del juego.

La geometría de referencia del T800 (distancia entre ejes 5,42 m; vía delantera 2,45 m; 6 ruedas/3 ejes) procede del análisis previo de los prefabs. El prototipo actual no carga esos prefabs ni sus mallas.

## Límite técnico
El XAPK Android ARM64/Unity IL2CPP no se transforma directamente en un PKG PS4. Hace falta reconstruir una aplicación nativa, portar o recrear los sistemas y adaptar los recursos.

La prueba de target genera un objeto ELF x86-64, pero todavía no es un ejecutable Orbis, SELF, PKG ni un juego funcional en consola. El flujo de enlazado y conversión a EBOOT está en validación automática.
