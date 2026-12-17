#include <Arduino.h>
#include <OledDisplay.h>

#define RED_LED   20
#define GREEN_LED 19
#define BLUE_LED  39

static void setRgbState(bool r, bool g, bool b, const char* label) {
  digitalWrite(RED_LED,   r ? HIGH : LOW);
  digitalWrite(GREEN_LED, g ? HIGH : LOW);
  digitalWrite(BLUE_LED,  b ? HIGH : LOW);

  Screen.clean();
  Screen.print(0, label);
  Serial.println(label);
}

void setup() {
  Serial.begin(115200);
  delay(200);

  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BLUE_LED, OUTPUT);

  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(BLUE_LED, LOW);

  Screen.init();
  Serial.println("RGB Sequence Started");
}

void loop() {
  setRgbState(true,  false, false, "Red");
  delay(1000);

  setRgbState(false, true,  false, "Green");
  delay(1000);

  setRgbState(false, false, true,  "Blue");
  delay(1000);

  setRgbState(true,  true,  true,  "White");
  delay(1000);

  setRgbState(false, false, false, "Waiting");
  delay(3000);
}