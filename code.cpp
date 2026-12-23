int pir = 2;
int ldr = A0;
int tmp = A1;

int lamp = 9;
int fan = 10;

void setup() {
  pinMode(pir, INPUT);
  pinMode(lamp, OUTPUT);
  pinMode(fan, OUTPUT);

  Serial.begin(9600);
}

void loop() {
  int motion = digitalRead(pir);
  int light = analogRead(ldr);

  int sensorValue = analogRead(tmp);

  float voltage = sensorValue * 5.0 / 1023.0;
  float temperature = (voltage - 0.5) * 100.0;

  // Свет включается при движении и темноте
  if (motion == HIGH && light < 500) {
    digitalWrite(lamp, HIGH);
  } else {
    digitalWrite(lamp, LOW);
  }

  // Вентилятор включается при температуре выше 28
  if (temperature > 28) {
    digitalWrite(fan, HIGH);
  } else {
    digitalWrite(fan, LOW);
  }

  Serial.print("Motion: ");
  Serial.print(motion);

  Serial.print(" Light: ");
  Serial.print(light);

  Serial.print(" Temperature: ");
  Serial.println(temperature);

  delay(500);
}
