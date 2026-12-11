# GTS2 for PS4 — Estado del port

## Estado verificado

- [x] Repositorio GitHub conectado y escritura habilitada.
- [x] Núcleo C++ mínimo de dinámica vehicular incorporado.
- [x] CI de host con compilación y pruebas aprobadas.
- [x] Objeto de prueba para arquitectura x86-64/FreeBSD emitido.
- [x] Primer ELF Orbis enlazado y convertido a `EBOOT.BIN` mediante OpenOrbis.
- [x] Artefacto de la prueba de arranque descargado e inspeccionado: contiene ELF, OELF y EBOOT.
- [ ] Probar el EBOOT en una PS4 real con GoldHEN.
- [ ] Enlazar y ejecutar el núcleo C++ de dinámica vehicular en el EBOOT (workflow actualizado; validación en curso).
- [ ] Generar GP4 y PKG instalable.
- [ ] Renderizador 3D, mundo, camiones, controles DualShock 4, audio, menús y guardado.

## Qué se logró con OpenOrbis

La ejecución de GitHub Actions `48876717419` terminó con éxito. El artefacto `gts2-orbis-boot-probe` contiene:

- `gts2_boot_probe.elf` — ELF x86-64 enlazado.
- `gts2_boot_probe.oelf` — ELF en formato Orbis.
- `eboot.bin` — EBOOT generado por `create-fself`.

El archivo EBOOT mide 69.456 bytes. Es un programa nativo mínimo que imprime un mensaje y queda en espera; **no es GTS2 y todavía no se ha probado en una consola**. Esta evidencia confirma que la cadena de herramientas puede producir un EBOOT, no que el juego esté portado.

## Núcleo de simulación

`src/vehicle.cpp` implementa una simulación experimental de aceleración, frenado, RPM, giro y consumo. Sus parámetros de masa, par, relaciones de transmisión, resistencia y adherencia son aproximados; no son datos internos verificados del juego.

La geometría de referencia del T800 (distancia entre ejes 5,42 m; vía delantera 2,45 m; configuración de 6 ruedas/3 ejes) procede del análisis previo de prefabs. El prototipo no carga las mallas ni los prefabs originales.

## Límite técnico

El XAPK Android ARM64/Unity IL2CPP no se convierte directamente en un PKG de PS4. Hace falta reconstruir una aplicación nativa y adaptar o recrear los sistemas y recursos. El EBOOT de prueba no incluye el juego original, su motor Unity, sus mapas, sus modelos ni sus menús.
