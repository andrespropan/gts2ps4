# GTS2 para PS4 — estado del proyecto

## Hitos confirmados en el repositorio
- Núcleo C++ de simulación con pruebas automatizadas de host.
- Compilación cruzada OpenOrbis del ejecutable PS4 y generación de EBOOT/SELF.
- Pipeline de empaquetado PKG y validación estructural.
- Tablero 2D de telemetría y renderizador 3D por software.
- Escena 3D procedural con perspectiva, búfer de profundidad, tractor, remolque, carretera, marcas viales y barreras.
- La carretera se transforma con posición y giro del vehículo para simular seguimiento del mundo.
- Lectura DualShock 4: acelerador/freno sostenidos, freno de estacionamiento, dirección sostenida, cambios por pulsación y encendido del motor.
- Modelo de vehículo: ocho marchas aproximadas, neutro, reversa, par según RPM, embrague simplificado, resistencia aerodinámica, rodadura, límite de tracción, frenado, dirección cinemática, odómetro, consumo, temperatura y daño experimental.
- Pruebas de host verifican aceleración, giro, consumo, frenado, reversa, repostaje, reparación y validación del paso temporal.

## Lo que no está terminado
- La geometría 3D es procedural y sencilla; no hay modelos/texturas originales ni cabina interior.
- El renderizador es por CPU y necesita medición/optimización en hardware.
- No hay suspensión física por rueda, colisiones completas, tráfico ni mapas variados.
- No hay audio, menús completos, economía, garaje ni guardado.
- El PKG no ha sido probado en una PS4 física.
- Los valores de simulación son aproximaciones y no reproducen la física exacta de GTS2.

## Próxima secuencia técnica
1. Probar el PKG actual en una PS4 real y corregir cualquier fallo de arranque/rendimiento.
2. Optimizar el rasterizador o migrar la escena a Piglet/OpenGL ES/GNM con un backend comprobado.
3. Añadir suspensión, transferencia de carga, diferenciales, caja alta/baja y colisiones.
4. Añadir interior de cabina, instrumentos, audio y animación de ruedas.
5. Construir patio/garaje, carreteras, tráfico, contratos, economía, combustible, mantenimiento y guardado.
6. Optimizar, empaquetar y validar cada versión en hardware real.

## Límite técnico y procedencia
Este proyecto es una recreación independiente inspirada en Grand Truck Simulator 2. El XAPK Android ARM64/Unity IL2CPP no es el proyecto fuente de Unity y no se convierte directamente en un PKG de PS4. No se deben redistribuir recursos extraídos del juego original sin autorización. La geometría de referencia del T800 mencionada en notas previas (batalla 5,42 m y vía delantera 2,45 m) es una referencia aproximada, no una licencia para copiar sus assets.
