// BOT Sense example: read all 14 sensors and find the line position
// Wiring (Arduino Uno/Nano): VCC -> 5V, GND -> GND, S0..S3 -> D4..D7, SIG -> A0
// On a 3.3V board (ESP32/STM32): power BOT Sense from 3.3V and use an analog pin for SIG

const int S_PINS[4] = {4, 5, 6, 7};
const int SIG_PIN = A0;
const int NUM_SENSORS = 14;

int minV[NUM_SENSORS];
int maxV[NUM_SENSORS];

// Select a channel on the multiplexer and read it
int readSensor(int ch) {
  for (int b = 0; b < 4; b++) {
    digitalWrite(S_PINS[b], (ch >> b) & 1);
  }
  delayMicroseconds(10);  // let the mux output settle
  return analogRead(SIG_PIN);
}

// 0 = white surface, 1000 = black line
int readCalibrated(int ch) {
  if (maxV[ch] <= minV[ch]) return 0;
  return constrain(map(readSensor(ch), minV[ch], maxV[ch], 0, 1000), 0, 1000);
}

void setup() {
  Serial.begin(115200);
  for (int b = 0; b < 4; b++) pinMode(S_PINS[b], OUTPUT);
  for (int i = 0; i < NUM_SENSORS; i++) {
    minV[i] = 4095;
    maxV[i] = 0;
  }

  Serial.println("Calibrating: sweep BOT Sense across the line for 5 seconds");
  unsigned long start = millis();
  while (millis() - start < 5000) {
    for (int i = 0; i < NUM_SENSORS; i++) {
      int v = readSensor(i);
      if (v < minV[i]) minV[i] = v;
      if (v > maxV[i]) maxV[i] = v;
    }
  }
  Serial.println("Calibration done");
}

void loop() {
  long weighted = 0;
  long total = 0;
  for (int i = 0; i < NUM_SENSORS; i++) {
    int v = readCalibrated(i);
    weighted += (long)v * i * 1000;
    total += v;
  }

  if (total > 300) {
    // 0 = far left, 6500 = centred, 13000 = far right
    long position = weighted / total;
    Serial.print("Line position: ");
    Serial.println(position);
  } else {
    Serial.println("Line lost");
  }
  delay(50);
}
