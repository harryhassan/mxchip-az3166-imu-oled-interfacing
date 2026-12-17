#include <Arduino.h>
#include <Wire.h>
#include <OledDisplay.h>

#define LSM6DSL_ADDR 0x6A
#define REG_WHO_AM_I 0x0F
#define REG_CTRL1_XL 0x10
#define REG_OUTX_L_XL 0x28

#ifndef LED_RED
#define LED_RED 20
#endif
#ifndef LED_GREEN
#define LED_GREEN 19
#endif
#ifndef LED_BLUE
#define LED_BLUE 39
#endif

const unsigned long SAMPLE_INTERVAL_MS = 200;
int motionThreshold = 2000;
int shakeThreshold = 7000;

int16_t prevAx = 0, prevAy = 0, prevAz = 0;
bool hasPrevReading = false;
bool isMotionDetected = false;
unsigned long motionCount = 0;
unsigned long lastSampleTime = 0;
const char* currentMotionType = "None";

void initRgbLed() {
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_BLUE, OUTPUT);

  digitalWrite(LED_RED, HIGH);
  digitalWrite(LED_GREEN, HIGH);
  digitalWrite(LED_BLUE, HIGH);
}

void setRgbColor(bool redOn, bool greenOn, bool blueOn) {
  digitalWrite(LED_RED, redOn ? LOW : HIGH);
  digitalWrite(LED_GREEN, greenOn ? LOW : HIGH);
  digitalWrite(LED_BLUE, blueOn ? LOW : HIGH);
}

bool initAccelerometer() {
  Wire.beginTransmission(LSM6DSL_ADDR);
  Wire.write(REG_WHO_AM_I);
  Wire.endTransmission(false);
  Wire.requestFrom(LSM6DSL_ADDR, 1);

  if (!Wire.available()) {
    return false;
  }

  uint8_t whoAmI = Wire.read();
  Serial.print("WHO_AM_I = 0x");
  if (whoAmI < 0x10) {
    Serial.print("0");
  }
  Serial.println(whoAmI, 16);
  if (whoAmI != 0x6A) {
    return false;
  }

  Wire.beginTransmission(LSM6DSL_ADDR);
  Wire.write(REG_CTRL1_XL);
  Wire.write(0b01000000);
  Wire.endTransmission();

  return true;
}

bool readAccelerometer(int16_t &ax, int16_t &ay, int16_t &az) {
  Wire.beginTransmission(LSM6DSL_ADDR);
  Wire.write(REG_OUTX_L_XL);
  Wire.endTransmission(false);
  Wire.requestFrom(LSM6DSL_ADDR, 6);

  if (Wire.available() == 6) {
    ax = Wire.read() | (Wire.read() << 8);
    ay = Wire.read() | (Wire.read() << 8);
    az = Wire.read() | (Wire.read() << 8);
    return true;
  }
  return false;
}

const char* classifyMotion(int32_t dx, int32_t dy, int32_t dz) {
  int32_t maxDelta = dx;
  if (dy > maxDelta) maxDelta = dy;
  if (dz > maxDelta) maxDelta = dz;

  int activeAxes = 0;
  if (dx > motionThreshold) activeAxes++;
  if (dy > motionThreshold) activeAxes++;
  if (dz > motionThreshold) activeAxes++;

  if (maxDelta >= shakeThreshold || activeAxes >= 3) {
    return "Shake";
  }
  if (dx >= dy && dx >= dz) {
    return "Tilt X";
  }
  if (dy >= dx && dy >= dz) {
    return "Tilt Y";
  }
  return "Lift/Drop Z";
}

void updateDisplayAndLed(bool motion, const char* motionType, unsigned long count) {
  Screen.clean();
  if (motion) {
    setRgbColor(true, false, false);
    Screen.print(0, "Motion Detected");
    Screen.print(1, motionType);
  } else {
    setRgbColor(false, true, false);
    Screen.print(0, "Stable");
    Screen.print(1, motionType);
  }

  char lineBuf[32];
  snprintf(lineBuf, sizeof(lineBuf), "Count: %lu", count);
  Screen.print(2, lineBuf);
}

void printSerialStatus(bool motion, const char* motionType, unsigned long count) {
  Serial.print(motion ? "Motion Detected" : "Stable");
  Serial.print(" [");
  Serial.print(motionType);
  Serial.print("] | Count: ");
  Serial.println(count);
}

void setup() {
  Serial.begin(115200);
  Wire.begin();
  delay(500);

  initRgbLed();
  Screen.init();
  Screen.clean();
  Screen.print(0, "Initializing...");

  if (!initAccelerometer()) {
    Serial.println("LSM6DSL not responding!");
    Screen.clean();
    Screen.print(0, "IMU Error!");
    while (1) {
      delay(500);
    }
  }

  Serial.println("LSM6DSL ready. Monitoring motion...");
  isMotionDetected = false;
  updateDisplayAndLed(false, currentMotionType, motionCount);
  printSerialStatus(false, currentMotionType, motionCount);
}

void loop() {
  unsigned long now = millis();
  if (now - lastSampleTime < SAMPLE_INTERVAL_MS) {
    return;
  }
  lastSampleTime = now;

  int16_t ax, ay, az;
  if (!readAccelerometer(ax, ay, az)) {
    Serial.println("Failed to read accelerometer.");
    return;
  }

  if (!hasPrevReading) {
    prevAx = ax;
    prevAy = ay;
    prevAz = az;
    hasPrevReading = true;
    return;
  }

  int32_t dx = abs((int32_t)ax - (int32_t)prevAx);
  int32_t dy = abs((int32_t)ay - (int32_t)prevAy);
  int32_t dz = abs((int32_t)az - (int32_t)prevAz);

  bool exceeded = (dx > motionThreshold) || (dy > motionThreshold) || (dz > motionThreshold);

  if (exceeded) {
    const char* detectedType = classifyMotion(dx, dy, dz);

    if (!isMotionDetected) {
      motionCount++;
      currentMotionType = detectedType;
      isMotionDetected = true;
      updateDisplayAndLed(true, currentMotionType, motionCount);

      Serial.print("Motion Detected [");
      Serial.print(currentMotionType);
      Serial.print("] | Count: ");
      Serial.println(motionCount);
    } else if (strcmp(detectedType, currentMotionType) != 0) {
      currentMotionType = detectedType;
      updateDisplayAndLed(true, currentMotionType, motionCount);

      Serial.print("Motion Type Changed -> ");
      Serial.println(currentMotionType);
    }
  } else if (isMotionDetected) {
    isMotionDetected = false;
    updateDisplayAndLed(false, currentMotionType, motionCount);
    printSerialStatus(false, currentMotionType, motionCount);
  }

  prevAx = ax;
  prevAy = ay;
  prevAz = az;
}