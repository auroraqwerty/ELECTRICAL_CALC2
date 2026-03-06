# ELECTRICAL_CALC2

Calculadora de potencia instantánea para corriente alterna (monofásica y trifásica).  
Backend de línea de comandos que genera puntos (tiempo, potencia) en formato JSON.

## Caracteristicas

- Potencia instantanea para sistemas monofasicos y trifasicos balanceados.
- Configuracion: tension pico, corriente pico, angulo de fase, frecuencia, rango de tiempo.
- Salida JSON con metadatos y arreglo de puntos.
- Factor de potencia y potencias media, activa, reactiva y aparente.

## Compilacion

```bash
mkdir build && cd build
cmake ..
cmake --build .