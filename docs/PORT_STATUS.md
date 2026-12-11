# GTS2 para PS4 — estado del proyecto

## Hitos confirmados en el repositorio
- Núcleo C++ de simulación con pruebas automatizadas de host.
- Compilación cruzada OpenOrbis del ejecutable PS4 y generación de EBOOT/SELF.
- Pipeline de empaquetado PKG y validación estructural.
- Tablero 2D nativo experimental.
- Lectura DualShock 4: acelerador/freno sostenidos, freno de estacionamiento, dirección sostenida, cambios por pulsación y encendido del motor.
- Modelo de vehículo: ocho marchas aproximadas, neutro, reversa, par según RPM, embrague simplificado, resistencia aerodinámica, rodadura, límite de tracción, frenado, dirección cinemática, odómetro, consumo, temperatura y daño experimental.
- Pruebas de host verifican aceleración, giro, consumo, frenado, reversa, repostaje, reparación y validación del paso temporal.

## Lo que no está terminado
- No existe todavía un renderizador 3D de camión.
- No hay mundo abierto, carreteras, tráfico, suspensión por rueda ni colisiones.
- No hay cabina funcional, audio, economía completa, garaje, progresión ni guardado.
- El PKG no ha sido probado en una PS4 física.
- Los valores de simulación son aproximaciones y no reproducen la física exacta de GTS2.

## Próxima secuencia técnica
1. Integrar un backend 3D nativo de PS4 (Piglet/OpenGL ES o una solución GNM probada).
2. Renderizar geometría procedural del camión y una cámara de seguimiento.
3. Construir un patio de pruebas y una carretera con límites y colisiones.
4. Añadir suspensión, transferencia de carga, diferenciales y caja alta/baja.
5. Añadir cabina, instrumentos, audio, menú, garaje, combustible, mantenimiento y guardado.
6. Optimizar, empaquetar y validar en hardware real.

## Límite técnico y procedencia
Este proyecto es una recreación independiente inspirada en Grand Truck Simulator 2. El XAPK Android ARM64/Unity IL2CPP no es el proyecto fuente de Unity y no se convierte directamente en un PKG de PS4. No se deben redistribuir recursos extraídos del juego original sin autorización. La geometría de referencia del T800 mencionada en notas previas (batalla 5,42 m y vía delantera 2,45 m) es una referencia aproximada, no una licencia para copiar sus assets.
