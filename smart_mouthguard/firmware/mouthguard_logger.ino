#include "HX711.h"

// pins
#define HX711_DOUT 26
#define HX711_SCK  25

const int FSR_PINS[] = {34, 35, 32}; // left, right, incisor
const int N_FSR = 3;

const unsigned long DT_MS = 20;
unsigned long last_ms = 0;

HX711 scale;
float k = 1.0;

void print_header() {
  Serial.println("t_ms,loadcell,fsr_left,fsr_right,fsr_incisor");
}

void sample_and_print(unsigned long t) {
  float lc = scale.get_units(1);

  Serial.print(t);
  Serial.print(",");
  Serial.print(lc, 2);

  for (int i = 0; i < N_FSR; i++) {
    Serial.print(",");
    Serial.print(analogRead(FSR_PINS[i]));
  }
  Serial.println();
}

void handle_cmd() {
  if (!Serial.available()) return;

  char c = Serial.read();
  if (c == 't') {
    scale.tare();
  } else if (c == 's') {
    k = Serial.parseFloat();
    scale.set_scale(k);
  }
}

void setup() {
  Serial.begin(115200);
  delay(300);

  scale.begin(HX711_DOUT, HX711_SCK);
  scale.set_scale();
  scale.tare();

  print_header();
}

void loop() {
  handle_cmd();

  unsigned long now = millis();
  if (now - last_ms >= DT_MS) {
    last_ms = now;
    sample_and_print(now);
  }
}
