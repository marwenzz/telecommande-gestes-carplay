// Telecommande a gestes - version vraie carte (XIAO ESP32-C3 + MPU6050)
// Penche a droite -> musique suivante, penche a gauche -> musique precedente

#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>

Adafruit_MPU6050 mpu;
bool pret = true;  // memoire : true = pret a accepter un geste

void setup() {
  Serial.begin(115200);
  delay(1000);
  Wire.begin(D10, D5);  // SDA = D10, SCL = D5 (D4 est morte sur ma carte)

  while (!mpu.begin()) {
    Serial.println("MPU6050 introuvable, verifie les fils");
    delay(1000);
  }
  Serial.println("MPU6050 OK ! Penche le capteur a droite ou a gauche");
}

void loop() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  // Penche a droite
  if (pret == true && a.acceleration.x > 5) {
    Serial.println("Musique suivante");
    pret = false;
  }

  // Penche a gauche
  if (pret == true && a.acceleration.x < -5) {
    Serial.println("Musique precedente");
    pret = false;
  }

  // Revenu au centre : pret pour un nouveau geste
  if (a.acceleration.x > -5 && a.acceleration.x < 5) {
    pret = true;
  }

  delay(50);
}
