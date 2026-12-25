# Sensor ultrasónico HC-SR04 con Arduino: medir distancias

Programa para Arduino Uno que mide la distancia a un objeto con un sensor ultrasónico HC-SR04 y la muestra en el Monitor Serie en centímetros. No usa librerías: envía el pulso de disparo por Trig y mide con `pulseIn()` cuánto tiempo permanece Echo en HIGH. Hace el promedio de 3 mediciones para reducir saltos y avisa cuando no llega eco.

Guía completa con la explicación del funcionamiento, la fórmula de la distancia, una alarma de proximidad con LED y buzzer y los errores más comunes:
https://miscosasdeelectronica.blogspot.com/2026/10/blog-post_19.html

## Materiales

- Arduino Uno (también sirve Nano o Mega)
- Sensor ultrasónico HC-SR04
- Protoboard y cables jumper

## Conexiones

| HC-SR04 | Arduino Uno | Función |
|---|---|---|
| VCC | 5V | Alimentación del sensor (5 V) |
| GND | GND | Tierra |
| Trig | Pin digital 9 | Entrada: recibe el pulso de disparo de 10 µs |
| Echo | Pin digital 10 | Salida: pulso cuya duración es proporcional a la distancia |

![Diagrama de conexión del HC-SR04 con Arduino Uno](diagrama-hc-sr04-arduino.png)

## Cómo se calcula la distancia

El sensor emite un ultrasonido de 40 kHz y mide cuánto tarda en volver el eco. Como el sonido va hasta el objeto y vuelve, se divide entre 2:

```
distancia (cm) = tiempo (µs) × 0,0343 / 2
```

0,0343 cm/µs es la velocidad del sonido en el aire a unos 20 °C. Por ejemplo, un eco de 1000 µs corresponde a unos 17,2 cm.

## Uso

1. Abre `hc_sr04_distancia/hc_sr04_distancia.ino` en el IDE de Arduino.
2. Selecciona la placa Arduino Uno y el puerto, y sube el programa.
3. Abre el Monitor Serie a 9600 baudios. Verás líneas como:

```
Distancia: 17.2 cm
```

Si no llega eco (objeto fuera de rango, demasiado inclinado o ausente), muestra:

```
Sin eco: fuera de rango o sin objeto delante
```

Compilado con arduino-cli 1.6.1 para Arduino Uno (arduino:avr 1.8.8): 4142 bytes (12 %) de memoria de programa y 200 bytes (9 %) de memoria dinámica. No se probó en una placa física.

## Datos del sensor

Según la hoja de datos del HC-SR04: alimentación de 5 V, rango de medición de 2 cm a 400 cm, ángulo de medición de unos 15° y más de 60 ms entre mediciones. `pulseIn()` se usa con un límite de 30 ms para que el programa no se quede esperando si no hay eco.

## Si las lecturas fallan

- Comprueba que Trig y Echo no estén intercambiados.
- Revisa que VCC y GND no estén invertidos.
- Las superficies blandas, inclinadas o muy pequeñas devuelven poco eco.
- No midas más rápido de una vez cada 60 ms.









































