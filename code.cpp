#include <Servo.h>

Servo myServo;

const int pirPin = 7;     // Пин PIR-датчика движения
const int ledPin = 8;     // Пин светодиода
const int servoPin = 9;   // Пин сервопривода
const int tempPin = A0;   // Пин датчика температуры TMP36

void setup() {
  pinMode(pirPin, INPUT);
  pinMode(ledPin, OUTPUT);
  myServo.attach(servoPin);
  
  myServo.write(0);       // Исходное положение сервопривода (0 градусов)
  Serial.begin(9600);     // Запуск монитора порта для проверки температуры
}

void loop() {
  // 1. Считываем температуру с датчика TMP36
  int sensorValue = analogRead(tempPin);
  float voltage = sensorValue * (5.0 / 1023.0);
  float temperatureC = (voltage - 0.5) * 100.0;

  Serial.print("Температура: ");
  Serial.print(temperatureC);
  Serial.println(" °C");

  // 2. Считываем сигнал с датчика движения
  int motionDetected = digitalRead(pirPin);

  // Логика работы: если есть движение ИЛИ температура выше 30 °C
  if (motionDetected == HIGH || temperatureC > 30.0) {
    digitalWrite(ledPin, HIGH); // Включаем светодиод
    myServo.write(90);          // Поворачиваем сервопривод на 90 градусов
  } else {
    digitalWrite(ledPin, LOW);  // Выключаем светодиод
    myServo.write(0);           // Возвращаем сервопривод в исходное положение
  }

  delay(200); // Небольшая задержка для стабильности
}
