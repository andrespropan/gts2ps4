# GTS2 → PS4 — recreación independiente

Proyecto experimental para construir un simulador de camiones nativo para PS4, inspirado en sistemas observables de Grand Truck Simulator 2. **No es el juego original ni contiene su código fuente Unity.**

## Estado real

- [x] Núcleo C++ de dinámica vehicular.
- [x] Transmisión manual aproximada de 8 marchas, neutro y reversa.
- [x] Aceleración, curva de par, embrague simplificado, frenado y freno de estacionamiento.
- [x] Límite de tracción, dirección cinemática, posición y odómetro.
- [x] Consumo de combustible, temperatura, daño experimental, repostaje y reparación.
- [x] Pruebas automatizadas del núcleo en CI.
- [x] Pipeline OpenOrbis que genera ELF/SELF y PKG de prueba.
- [x] Lectura DualShock 4 con detección de pulsación y controles sostenidos.\n- [x] Embrague manual en R1 y cambios condicionados a mantenerlo.\n- [x] Pausa que congela la física y bloquea acciones de carrera.
- [x] Renderizador 3D por software: perspectiva, profundidad, carretera, vegetación y edificios rurales procedurales.
- [x] Ruedas cilíndricas con llantas, bujes y pernos; parrilla, luces, espejos y paneles laterales del remolque.
- [x] Articulación básica del remolque en la física y lectura visual de su ángulo en el HUD.
- [ ] Validación del paquete en una PS4 física.
- [ ] Modelos 3D fieles al original, texturas, sombras avanzadas y cabina interior.\n- [x] Animación de ruedas según el odómetro y sentido de marcha.\n- [x] Tres cámaras: persecución, capó y vista elevada.\n- [x] Tráfico procedural visible en ambos carriles.
- [ ] Suspensión avanzada, colisiones físicas con tráfico, mapas y carreteras variadas.
- [x] Encargos seleccionables: 5 km, 15 km y 30 km con recompensas crecientes y penalización por daños.
- [x] Economía de prototipo: saldo, repostaje y reparación en taller.
- [x] Guardado local del saldo y entregas en `/data/gts2ps4_save.txt`.
- [x] Instrumentación digital para velocidad, RPM, marcha, combustible, temperatura y saldo.
- [ ] Audio, menús completos, garaje visual y selección de rutas.

## Controles actuales del prototipo

- R2: acelerar.
- L2: frenar.
- L1: freno de estacionamiento.\n- R1: mantener como embrague y para autorizar cambios de marcha.\n- Touchpad: cambiar cámara (persecución/capó/elevada).\n- Options: pausar o reanudar.
- Cruceta izquierda/derecha: dirección.
- Cruceta arriba/abajo: subir/bajar marcha (1–8, neutro y reversa).
- Círculo: encender/apagar motor.
- X: aceptar un encargo de entrega de 5 km.
- Triángulo: comprar 20 L de combustible (₡850/L de juego).
- Cuadrado: reparar hasta 25 % de daño (₡30.000 por unidad de daño).

## Compilar y probar el núcleo en PC/CI

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel 2
ctest --test-dir build --output-on-failure
./build/gts2_sim
```

## Compilación PS4

El workflow `.github/workflows/ps4-elf.yml` usa OpenOrbis para compilar el ejecutable nativo y generar un PKG de prototipo. El renderizador 3D actual dibuja geometría procedural mediante rasterización por CPU; no usa todavía un motor GPU ni assets originales. Que el workflow termine correctamente no demuestra compatibilidad en hardware: falta instalarlo y probarlo en una PS4 real.

## Límite técnico

El XAPK Android entregado es una aplicación compilada ARM64/Unity IL2CPP, no el proyecto fuente de Unity. No se puede convertir directamente a PKG de PS4. Sin el proyecto original, sus assets fuente y derechos de uso, este repositorio desarrolla una recreación independiente. Los parámetros físicos actuales son aproximados, no datos internos confirmados del juego original.
