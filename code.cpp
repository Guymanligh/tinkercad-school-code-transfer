#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Адрес I2C для LCD 16x2 в Tinkercad обычно 0x27 (реже 0x3F)
LiquidCrystal_I2C lcd(0x27, 16, 2);

const int gasPin = A0;       // Аналоговый пин датчика газа
const int buzzerPin = 13;    // Пин пищалки
const int gasThreshold = 300; // Порог срабатывания (подберите под вашу симуляцию)

void setup() {
  pinMode(buzzerPin, OUTPUT);
  Serial.begin(9600);

  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Gas sensor ready");
  delay(1000);
  lcd.clear();
}

void loop() {
  int gasValue = analogRead(gasPin);

  Serial.print("Gas value: ");
  Serial.println(gasValue);

  if (gasValue >= gasThreshold) {
    // Газ обнаружен: пищит и выводит надпись
    tone(buzzerPin, 1200);

    lcd.setCursor(0, 0);
    lcd.print("GAS DETECTED!   "); // Пробелы затирают старые символы
    lcd.setCursor(0, 1);
    lcd.print("Value: ");
    lcd.print(gasValue);
    lcd.print("      ");
  } else {
    // Газа нет: тишина и надпись "Gas isn't detected"
    noTone(buzzerPin);

    lcd.setCursor(0, 0);
    lcd.print("Gas isn't       ");
    lcd.setCursor(0, 1);
    lcd.print("detected        ");
  }

  delay(250);
}
