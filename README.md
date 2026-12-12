# GTS2 → PS4 — recreación independiente

Proyecto experimental para construir un simulador de camiones nativo para PS4, inspirado en sistemas observables de Grand Truck Simulator 2. **No es el juego original ni contiene su código fuente Unity.**

## Estado real

- [x] Núcleo C++ de dinámica vehicular.
- [x] Transmisión manual aproximada de 8 marchas, neutro y reversa.
- [x] Aceleración, curva de par, embrague, frenado y freno de estacionamiento.
- [x] Límite de tracción, dirección cinemática, posición y odómetro.
- [x] Consumo de combustible, temperatura, daño, repostaje y reparación.
- [x] Pruebas automatizadas del núcleo y economía en CI.
- [x] Pipeline OpenOrbis que genera ELF/SELF y PKG de prueba.
- [x] Lectura DualShock 4 con detección de pulsación y controles sostenidos.
- [x] Embrague manual en R1 y cambios condicionados a mantenerlo.
- [x] Pausa que congela la física y bloquea acciones de carrera.
- [x] Renderizador 3D por software con perspectiva, profundidad, carretera, vegetación y edificios rurales.
- [x] Camión tractor y remolque reconstruidos con geometría procedural.
- [x] Ruedas con llantas, bujes, pernos y animación según odómetro y sentido de marcha.
- [x] Cuatro cámaras: persecución, capó, vista elevada y cabina interior.
- [x] Tráfico en movimiento en ambos sentidos, con velocidades individuales, variación de ritmo, cambios laterales suaves y luces de freno.
- [x] Colisiones calculadas contra las mismas trayectorias que dibuja el renderizador.
- [x] Reloj del tráfico persistente y guardado versionado GTS2SAVE4, compatible con GTS2SAVE3, GTS2SAVE2 y guardados antiguos; también conserva contratos activos.
- [x] Articulación básica del remolque y lectura visual de su ángulo.
- [x] Encargos seleccionables de 5 km, 15 km y 30 km con recompensas crecientes y penalización por daños.
- [x] Economía de prototipo: saldo, repostaje y reparación.
- [x] Guardado versionado del saldo, entregas y estado del camión (posición, velocidad, marcha, combustible, temperatura, daños y reloj de tráfico), compatible con partidas antiguas.
- [x] Instrumentación digital para velocidad, RPM, marcha, combustible, temperatura y saldo.
- [x] Colisiones básicas con tráfico procedural: reducen velocidad y registran daño.\n- [x] Ciclo visual de día/noche de 8 minutos, con cielo, terreno y carretera que cambian de iluminación.
- [x] Faros del camión y haz frontal visible durante la noche.
- [x] Clima procedural con lluvia, humedad residual y pérdida de adherencia sobre asfalto mojado.
- [x] Guardado y restauración de contratos activos: distancia, progreso, daño inicial y recompensa.
- [x] Respuesta visual de suspensión: cabeceo al acelerar/frenar y balanceo al girar.
- [ ] Mapas y carreteras variadas.
- [x] Cabina de conducción en primera persona con volante, tablero, asiento, pilares y techo.
- [ ] Modelos y texturas fieles al original, sombras avanzadas.
- [ ] Audio, menús completos, garaje visual y selección de rutas.
- [ ] Validación del paquete en una PS4 física.

## Controles actuales

- R2: acelerar.
- L2: frenar.
- L1: freno de estacionamiento.
- R1: mantener como embrague y para autorizar cambios de marcha.
- Cruceta arriba/abajo + R1: subir/bajar marcha (1–8, neutro y reversa).
- Cruceta izquierda/derecha: dirección.
- Touchpad: cambiar cámara (persecución/capó/elevada/cabina).
- L3/R3: seleccionar contrato corto/medio/largo antes de aceptarlo.
- Options: pausar o reanudar; el progreso se guarda automáticamente cada 5 segundos.
- Círculo: encender/apagar motor.
- X: aceptar el contrato seleccionado.
- Triángulo: comprar hasta 20 L de combustible (₡850/L de juego).
- Cuadrado: reparar hasta 25 % de daño (₡30.000 por unidad de daño).

## Compilar y probar el núcleo en PC/CI

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel 2
ctest --test-dir build --output-on-failure
./build/gts2_sim
```

## Compilación PS4

El workflow `.github/workflows/ps4-elf.yml` usa OpenOrbis para compilar el ejecutable nativo y generar un PKG de prototipo. El renderizador actual dibuja geometría procedural mediante rasterización por CPU; no usa todavía un motor GPU ni assets originales. Que el workflow termine correctamente no demuestra compatibilidad en hardware: falta instalarlo y probarlo en una PS4 real.

## Límite técnico

El XAPK Android entregado es una aplicación compilada ARM64/Unity IL2CPP, no el proyecto fuente de Unity. No se puede convertir directamente a PKG de PS4. Sin el proyecto original, sus assets fuente y derechos de uso, este repositorio desarrolla una recreación independiente. Los parámetros físicos actuales son aproximados, no datos internos confirmados del juego original.
