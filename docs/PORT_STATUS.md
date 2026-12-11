# GTS2 for PS4 — estado del proyecto

## Lo que existe y está verificado
- Núcleo C++ de dinámica vehicular con pruebas automatizadas de host.
- Pipeline GitHub Actions que compila y empaqueta un prototipo Orbis/PKG.
- Renderizado actual de PS4: tablero 2D experimental, no un mundo 3D.
- Controles DualShock 4 en etapa inicial; no verificados en hardware real.

## Sistemas del vehículo en desarrollo
- [x] Aceleración, resistencia aerodinámica y rodadura.
- [x] Transmisión manual de 8 marchas, neutro y reversa.
- [x] Curva de par aproximada y acoplamiento de embrague simplificado.
- [x] Frenado, freno de estacionamiento y límite de tracción.
- [x] Dirección cinemática, odómetro y posición.
- [x] Consumo de combustible y operación de repostaje.
- [x] Temperatura de motor y variable de daño experimental.
- [ ] Suspensión independiente por eje y transferencia de carga.
- [ ] Diferenciales, bloqueo, caja alta/baja y relación de ejes seleccionable.
- [ ] Desgaste de neumáticos, daños por colisión y mantenimiento persistente.

## Próximas etapas
1. Validar cada cambio del núcleo con CI.
2. Sustituir el tablero 2D por una escena 3D nativa con cámara y geometría de camión.
3. Añadir patio de pruebas, carretera, límites y colisiones.
4. Integrar cabina, instrumentos, audio y menús.
5. Añadir garaje, economía, combustible, reparaciones y guardado.
6. Optimizar, empaquetar y probar en una PS4 real.

## Límites
Este repositorio es una recreación independiente inspirada en sistemas de Grand Truck Simulator 2. No contiene el código fuente original ni sus recursos Unity. El XAPK Android compilado no se convierte directamente a PS4. Los parámetros físicos actuales son aproximaciones y no equivalen a datos internos confirmados del juego. Un PKG generado por CI no demuestra compatibilidad real hasta probarlo en una consola.
