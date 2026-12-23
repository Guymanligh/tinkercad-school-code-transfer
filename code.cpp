const int motionSensor = 2;
const int lightSensor = A0;
const int tempSensor = A1;

const int lamp = 9;
const int fan = 10;

void setup() {
  pinMode(motionSensor, INPUT);
  pinMode(lamp, OUTPUT);
  pinMode(fan, OUTPUT);

  Serial.begin(9600);
}

void loop() {
  int motion = digitalRead(motionSensor);
  int light = analogRead(lightSensor);

  int tempValue = analogRead(tempSensor);
  float voltage = tempValue * (5.0 / 1023.0);
  float temperature = (voltage - 0.5) * 100.0;

  // Автоматическое освещение
  if (motion == HIGH && light < 500) {
    digitalWrite(lamp, HIGH);
  } else {
    digitalWrite(lamp, LOW);
  }

  // Автоматическая вентиляция
  if (temperature > 28) {
    digitalWrite(fan, HIGH);
  } else {
    digitalWrite(fan, LOW);
  }

  Serial.print("Temperature: ");
  Serial.println(temperature);

  delay(500);
}
