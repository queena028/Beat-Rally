#include <Arduino_RouterBridge.h>
#include <Arduino_LED_Matrix.h>

ArduinoLEDMatrix matrix;
uint8_t pixels[8][13];
unsigned long lastFrame;
bool active = false;
bool waitingLight = false;

bool rally(String bits) {
  if (bits.length() != sizeof(pixels)) return false;
  for (int row = 0; row < 8; row++) {
    for (int col = 0; col < 13; col++) {
      pixels[row][col] = bits[row * 13 + col] == '1';
    }
  }
  pixels[0][0] = 1;
  matrix.renderBitmap(pixels, 8, 13);
  lastFrame = millis();
  active = true;
  return true;
}

void setup() {
  matrix.begin();
  Bridge.begin();
  Bridge.provide_safe("rally", rally);
}

void loop() {
  Bridge.update();
  if (active && millis() - lastFrame > 2000) {
    memset(pixels, 0, sizeof(pixels));
    active = false;
    waitingLight = false;
    matrix.clear();
  }
  if (!active) {
    bool blink = millis() % 1200 < 600;
    if (blink != waitingLight) {
      waitingLight = blink;
      pixels[0][0] = blink;
      matrix.renderBitmap(pixels, 8, 13);
    }
  }
  delay(1);
}
