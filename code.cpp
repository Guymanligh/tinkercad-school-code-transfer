#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>
#include <Servo.h>

// Адрес LCD в Tinkercad обычно 0x20 (если экран пустой, поменяйте на 0x27)
LiquidCrystal_I2C lcd(0x20, 16, 2);
Servo doorServo;

// Настройка клавиатуры 4x4
const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {9, 8, 7, 6}; // R1, R2, R3, R4
byte colPins[COLS] = {5, 4, 3, 2}; // C1, C2, C3, C4
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// Пины датчиков и исполнительных устройств
const int SERVO_PIN = 10;
const int BUZZER_PIN = 11;
const int PIR_PIN = 12;
const int TRIG_PIN = 13;
const int ECHO_PIN = A1;
const int GAS_PIN = A0;
const int LED_RED = A2;
const int LED_GREEN = A3;

// Настройки безопасности
const String CORRECT_PIN = "1234";
const int GAS_THRESHOLD = 450;   // Порог срабатывания газа
const int DIST_THRESHOLD = 50;   // Порог расстояния в см

String inputPin = "";
int wrongAttempts = 0;

enum SystemState { DISARMED, ARMED, ALARM };
SystemState state = DISARMED;
String alarmReason = "";

// Таймеры для неблокирующей работы (без delay)
unsigned long lastSensorCheck = 0;
unsigned long lastSirenToggle = 0;
bool sirenState = false;

void setup() {
  lcd.init();
  lcd.backlight();

  doorServo.attach(SERVO_PIN);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(PIR_PIN, INPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);

  setDisarmed();
}

void loop() {
  char key = keypad.getKey();
  if (key) {
    handleKey(key);
  }

  unsigned long now = millis();

  // Опрос датчиков каждые 250 мс
  if (now - lastSensorCheck >= 250) {
    lastSensorCheck = now;
    checkSensors();
  }

  // Работа сирены при тревоге
  if (state == ALARM) {
    if (now - lastSirenToggle >= 200) {
      lastSirenToggle = now;
      sirenState = !sirenState;
      if (sirenState) {
        tone(BUZZER_PIN, 1200);
        digitalWrite(LED_RED, HIGH);
      } else {
        tone(BUZZER_PIN, 700);
        digitalWrite(LED_RED, LOW);
      }
    }
  }
}

void handleKey(char key) {
  tone(BUZZER_PIN, 1800, 40); // Короткий писк при нажатии

  if (key == '*') {
    if (state == DISARMED) {
      setArmed();
    } else {
      inputPin = "";
      updateLcd();
    }
    return;
  }

  if (key == '#') {
    if (inputPin == CORRECT_PIN) {
      wrongAttempts = 0;
      setDisarmed();
    } else {
      wrongAttempts++;
      lcd.setCursor(0, 1);
      lcd.print("WRONG PIN!      ");
      tone(BUZZER_PIN, 250, 300);
      if (wrongAttempts >= 3 && state == ARMED) {
        triggerAlarm("3x WRONG PIN");
      }
    }
    inputPin = "";
    return;
  }

  if (inputPin.length() < 4 && key >= '0' && key <= '9') {
    inputPin += key;
    lcd.setCursor(0, 1);
    lcd.print("PIN: ");
    for (int i = 0; i < inputPin.length(); i++) {
      lcd.print('*');
    }
    lcd.print("       ");
  }
}

void checkSensors() {
  int gasVal = analogRead(GAS_PIN);

  // Газ проверяем ВСЕГДА
  if (gasVal > GAS_THRESHOLD) {
    if (state != ALARM || alarmReason != "GAS LEAK!") {
      doorServo.write(90); // Аварийное проветривание / открытие
      triggerAlarm("GAS LEAK!");
    }
    return;
  }

  // Движение и ультразвук только на охране
  if (state == ARMED) {
    int motion = digitalRead(PIR_PIN);
    long distance = getDistanceCm();

    if (motion == HIGH) {
      triggerAlarm("MOTION DETECTED");
    } else if (distance > 0 && distance < DIST_THRESHOLD) {
      triggerAlarm("DOOR BREACH!");
    }
  }
}

long getDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH, 20000);
  if (duration == 0) return 999;
  return duration * 0.034 / 2;
}

void setDisarmed() {
  state = DISARMED;
  noTone(BUZZER_PIN);
  digitalWrite(LED_GREEN, HIGH);
  digitalWrite(LED_RED, LOW);
  doorServo.write(90);
  inputPin = "";
  updateLcd();
}

void setArmed() {
  state = ARMED;
  noTone(BUZZER_PIN);
  digitalWrite(LED_GREEN, LOW);
  digitalWrite(LED_RED, HIGH);
  doorServo.write(0);
  inputPin = "";
  updateLcd();
}

void triggerAlarm(String reason) {
  state = ALARM;
  alarmReason = reason;
  digitalWrite(LED_GREEN, LOW);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("ALARM! " + reason);
  lcd.setCursor(0, 1);
  lcd.print("ENTER PIN + #");
}

void updateLcd() {
  lcd.clear();
  lcd.setCursor(0, 0);
  if (state == DISARMED) {
    lcd.print("STATUS: DISARMED");
    lcd.setCursor(0, 1);
    lcd.print("Press * to ARM");
  } else if (state == ARMED) {
    lcd.print("STATUS: ARMED");
    lcd.setCursor(0, 1);
    lcd.print("Enter PIN + #");
  }
}
