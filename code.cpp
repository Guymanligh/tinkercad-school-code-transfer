#include <Servo.h>

Servo myServo;

const int pirPin = 7;     // Пин PIR-датчика движения
const int ledPin = 8;     // Пин красного светодиода
const int servoPin = 9;   // Пин сервопривода
const int tempPin = A0;   // Пин датчика температуры TMP36

void setup() {
  pinMode(pirPin, INPUT);
  pinMode(ledPin, OUTPUT);
  myServo.attach(servoPin);
  
  myServo.write(0);       // Исходное положение сервопривода (0 градусов)
  Serial.begin(9600);     // Запуск монитора порта
}

void loop() {
  // 1. Обработка датчика движения -> Красный светодиод
  int motionDetected = digitalRead(pirPin);
  
  if (motionDetected == HIGH) {
    digitalWrite(ledPin, HIGH); // Есть движение — красный светодиод горит
  } else {
    digitalWrite(ledPin, LOW);  // Движения нет — светодиод выключен
  }

  // 2. Обработка датчика температуры -> Сервопривод
  int sensorValue = analogRead(tempPin);
  float voltage = sensorValue * (5.0 / 1023.0);
  float temperatureC = (voltage - 0.5) * 100.0;

  Serial.print("Температура: ");
  Serial.print(temperatureC);
  Serial.println(" °C");

  // Если температура меньше 20 °C — поворачиваем сервопривод на 90°
  if (temperatureC < 20.0) {
    myServo.write(90);
  } else {
    myServo.write(0);
  }

  delay(200);
}
