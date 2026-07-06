#include <Arduino.h>
#include <USB.h>
#include <USBHIDMouse.h>

constexpr uint8_t BUTTON_PIN = 0;
constexpr uint8_t LED_PIN = 15;
constexpr uint16_t MOVE_PIXELS = 300;
constexpr uint8_t SMOOTH_STEPS = 60;
constexpr uint32_t MIN_MOVE_INTERVAL_MS = 10000;
constexpr uint32_t MAX_MOVE_INTERVAL_MS = 30000;
constexpr uint32_t LED_BLINK_MS = 1000;
constexpr uint32_t STEP_INTERVAL_MS = 8;

USBHIDMouse Mouse;

bool paused = false;
bool buttonPressed = false;
bool ledOn = false;
uint32_t lastMoveTime = 0;
uint32_t lastLedToggle = 0;
uint32_t lastStepTime = 0;
bool moveInProgress = false;
int16_t moveDx = 0;
int16_t moveDy = 0;
uint8_t moveStepCount = 0;

void startRandomMove() {
  const float angle = random(0, 360) * PI / 180.0f;
  const float stepX = cos(angle) * (float)MOVE_PIXELS / (float)SMOOTH_STEPS;
  const float stepY = sin(angle) * (float)MOVE_PIXELS / (float)SMOOTH_STEPS;

  moveDx = (int)stepX;
  moveDy = (int)stepY;
  moveStepCount = SMOOTH_STEPS;
  moveInProgress = true;
  lastStepTime = millis();
}

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  USB.begin();
  Mouse.begin();
  randomSeed(analogRead(0));

  delay(1000);
}

void loop() {
  const uint32_t now = millis();

  const bool buttonState = (digitalRead(BUTTON_PIN) == LOW);
  if (buttonState && !buttonPressed) {
    buttonPressed = true;
    paused = !paused;
  } else if (!buttonState && buttonPressed) {
    buttonPressed = false;
  }

  if (!paused) {
    if (now - lastLedToggle >= LED_BLINK_MS) {
      lastLedToggle = now;
      ledOn = !ledOn;
      digitalWrite(LED_PIN, ledOn ? HIGH : LOW);
    }

    if (!moveInProgress && now - lastMoveTime >= random(MIN_MOVE_INTERVAL_MS, MAX_MOVE_INTERVAL_MS + 1)) {
      lastMoveTime = now;
      startRandomMove();
    }

    if (moveInProgress && now - lastStepTime >= STEP_INTERVAL_MS) {
      lastStepTime = now;
      Mouse.move(moveDx, moveDy, 0);
      moveStepCount--;
      if (moveStepCount == 0) {
        moveInProgress = false;
      }
    }
  } else {
    digitalWrite(LED_PIN, LOW);
    ledOn = false;
  }

  delay(10);
}
