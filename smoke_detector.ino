#define IR_SENSOR   A5
#define LED_PIN     6
#define BUZZER_PIN  8

// Buzzer sound
const int BUZZER_FREQ = 2000;

int detectionThreshold = 500;

// Small gap
const int HYSTERESIS = 20;

bool alarmOn = false;

// Average several readings to smooth out noise
int readSensor() {
  long total = 0;
  for (int i = 0; i < 10; i++) {
    total += analogRead(IR_SENSOR);
    delay(2);
  }
  return total / 10;
}

void setAlarm(bool on) {
  if (on) {
    digitalWrite(LED_PIN, HIGH);
    tone(BUZZER_PIN, BUZZER_FREQ);
  } else {
    digitalWrite(LED_PIN, LOW);
    noTone(BUZZER_PIN);
  }
}

void setup() {
  pinMode(IR_SENSOR, INPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  setAlarm(false);

  Serial.begin(9600);
  Serial.println("Smoke Detection System Started");

  // Short startup beep to confirm the buzzer works
  tone(BUZZER_PIN, BUZZER_FREQ, 200);
  delay(300);
}

void loop() {
  int sensorValue = readSensor();

  Serial.print("IR Sensor Value: ");
  Serial.print(sensorValue);

  bool wasOn = alarmOn;

  if (!alarmOn && sensorValue < detectionThreshold) {
    alarmOn = true;
  } else if (alarmOn && sensorValue > detectionThreshold + HYSTERESIS) {
    alarmOn = false;
  }

  // Only change the buzzer when the state changes (keeps the tone clean)
  if (alarmOn != wasOn) {
    setAlarm(alarmOn);
  }

  if (alarmOn) {
    Serial.println("  -> WARNING! Detection Alert!");
  } else {
    Serial.println("  -> Normal Condition");
  }

  delay(200);
}