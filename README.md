# GTS2 → PS4 (proyecto experimental)

Este repositorio documenta una reconstrucción independiente y experimental inspirada en los sistemas observados en Grand Truck Simulator 2. **No contiene el juego original ni un port jugable.**

## Estado actual

- [x] Repositorio conectado y escritura habilitada.
- [x] Núcleo de simulación C++ mínimo incorporado.
- [x] Compilación y prueba de host en GitHub Actions.
- [x] Prueba separada de compilación de objeto para el target PS4 añadida a CI.
- [ ] Integrar el núcleo completo y el catálogo de camiones reconstruido.
- [ ] Integrar recursos 3D y un renderizador para PS4.
- [ ] Añadir controles DualShock 4, audio, menús, guardado y mundo.
- [ ] Enlazar un ejecutable Orbis/SELF.
- [ ] Crear y validar un paquete PKG instalable.

## Compilación de host

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel 2
ctest --test-dir build --output-on-failure
./build/gts2_sim
```

## Honestidad técnica

La prueba `ps4_probe.cpp` solo comprueba que el compilador puede emitir un objeto ELF x86-64 con el triple de destino PS4. No enlaza un ejecutable Orbis, no genera EBOOT.BIN/SELF/GP4/PKG y no demuestra que el código funcione en una consola.

Los parámetros de masa, par, relaciones, resistencia y adherencia del prototipo son valores provisionales. La geometría del T800 (distancia entre ejes 5,42 m y vía delantera 2,45 m) procede del análisis previo de los prefabs; no convierte el prototipo en una simulación fiel del juego original.

El XAPK Android no se convierte directamente en un PKG de PS4. Se necesita reconstruir una aplicación nativa y adaptar los recursos y sistemas compatibles.
