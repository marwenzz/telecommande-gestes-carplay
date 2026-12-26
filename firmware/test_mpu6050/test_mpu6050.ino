// Test du capteur : affiche X, Y, Z
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>

Adafruit_MPU6050 mpu;

void setup() {
  Serial.begin(115200);
  delay(1000);
  Wire.begin(D10, D5);  // SDA = D10, SCL = D5

  while (!mpu.begin()) {
    Serial.println("MPU6050 introuvable, verifie les fils");
    delay(1000);
  }
  Serial.println("MPU6050 OK !");
}

void loop() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  Serial.print("X: ");
  Serial.print(a.acceleration.x);
  Serial.print("  Y: ");
  Serial.print(a.acceleration.y);
  Serial.print("  Z: ");
  Serial.println(a.acceleration.z);

  delay(200);
}
