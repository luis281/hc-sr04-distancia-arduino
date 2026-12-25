/*
  Sensor ultrasónico HC-SR04 con Arduino Uno: medición de distancia sin librerías.

  Conexiones:
    HC-SR04 VCC  -> 5V
    HC-SR04 GND  -> GND
    HC-SR04 Trig -> pin digital 9
    HC-SR04 Echo -> pin digital 10

  Guía completa:
  https://miscosasdeelectronica.blogspot.com/2026/10/blog-post_19.html
*/

const byte PIN_TRIG = 9;
const byte PIN_ECHO = 10;

// Velocidad del sonido en el aire a unos 20 °C: 343 m/s = 0,0343 cm/µs.
const float CM_POR_US = 0.0343;

// Tiempo máximo de espera del eco: 30 ms (más de 400 cm de ida y vuelta).
const unsigned long TIEMPO_MAX_US = 30000UL;

void setup() {
  Serial.begin(9600);
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  digitalWrite(PIN_TRIG, LOW);
}

// Devuelve la distancia en cm, o -1 si no llega eco.
float medirDistanciaCm() {
  // Pulso de disparo de 10 µs en Trig.
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);

  // pulseIn mide cuánto tiempo permanece Echo en HIGH.
  unsigned long tiempo = pulseIn(PIN_ECHO, HIGH, TIEMPO_MAX_US);
  if (tiempo == 0) {
    return -1.0;
  }
  // El sonido va y vuelve, por eso se divide entre 2.
  return tiempo * CM_POR_US / 2.0;
}

void loop() {
  // Promedio de 3 mediciones para reducir saltos.
  float suma = 0;
  byte validas = 0;
  for (byte i = 0; i < 3; i++) {
    float d = medirDistanciaCm();
    if (d > 0) {
      suma += d;
      validas++;
    }
    delay(70);  // más de 60 ms entre mediciones, como recomienda el fabricante
  }

  if (validas == 0) {
    Serial.println(F("Sin eco: fuera de rango o sin objeto delante"));
  } else {
    float distancia = suma / validas;
    Serial.print(F("Distancia: "));
    Serial.print(distancia, 1);
    Serial.println(F(" cm"));
  }
}



























































