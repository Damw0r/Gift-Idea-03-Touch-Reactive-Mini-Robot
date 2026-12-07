/*
  Gift Idea 03 — Touch-Reactive 8Bit Robot
  ESP32-C3 SuperMini + SSD1306 OLED + TTP223 + two-pin passive buzzer

  Connections:
    OLED SDA  -> GPIO8   OLED SCL -> GPIO9
    TTP223 OUT -> GPIO3
    Passive piezo + -> GPIO4, piezo - -> GND
    OLED VCC/TTP223 VCC -> 3V3, all GND -> GND

  This is an original example implementation for the photographed build,
  not a copy of the original MakerWorld designer's firmware.
  Arduino-ESP32 core 2.x and 3.x supported by the LEDC compatibility layer.
*/
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <esp_arduino_version.h>

constexpr uint8_t PIN_OLED_SDA = 8;
constexpr uint8_t PIN_OLED_SCL = 9;
constexpr uint8_t PIN_TOUCH    = 3;
constexpr uint8_t PIN_BUZZER   = 4;
constexpr uint8_t TOUCH_ACTIVE_LEVEL = HIGH;
constexpr uint8_t OLED_WIDTH = 128;
constexpr uint8_t OLED_HEIGHT = 64;
constexpr uint8_t BUZZER_CHANNEL = 0; // Used only with Arduino-ESP32 2.x

Adafruit_SSD1306 oled(OLED_WIDTH, OLED_HEIGHT, &Wire, -1);
enum Face : uint8_t { NEUTRAL, HAPPY, ANGRY, SLEEPY, HEARTS, FACE_COUNT };
Face face = NEUTRAL;

bool previousRawTouch = false;
bool stableTouch = false;
uint32_t rawChangedAt = 0;
constexpr uint32_t DEBOUNCE_MS = 45;

uint32_t beepStopAt = 0;
bool beepRunning = false;
bool buzzerAvailable = false;
uint32_t nextBlinkAt = 2500;
uint32_t blinkStopAt = 0;
uint32_t lastDrawAt = 0;

bool attachBuzzer() {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  return ledcAttach(PIN_BUZZER, 2000, 8);
#else
  const double actual = ledcSetup(BUZZER_CHANNEL, 2000, 8);
  ledcAttachPin(PIN_BUZZER, BUZZER_CHANNEL);
  return actual > 0;
#endif
}

void setBuzzerFrequency(uint32_t frequency) {
  if (!buzzerAvailable) return;
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWriteTone(PIN_BUZZER, frequency);
#else
  ledcWriteTone(BUZZER_CHANNEL, frequency);
#endif
}

void beep(uint32_t frequency, uint32_t durationMs) {
  setBuzzerFrequency(frequency);
  beepRunning = buzzerAvailable;
  beepStopAt = millis() + durationMs;
}

void updateBuzzer(uint32_t now) {
  if (beepRunning && (int32_t)(now - beepStopAt) >= 0) {
    setBuzzerFrequency(0);
    beepRunning = false;
  }
}

void drawHeart(int x, int y, int s) {
  // Original five-by-five pixel heart, magnified by s.
  const char *pixels[5] = {
    "01110", "11111", "11111", "01110", "00100"
  };
  for (int row = 0; row < 5; ++row)
    for (int col = 0; col < 5; ++col)
      if (pixels[row][col] == '1')
        oled.fillRect(x + col * s, y + row * s, s, s, SSD1306_WHITE);
}

void drawFace(bool blink) {
  oled.clearDisplay();
  if (blink) {
    oled.drawFastHLine(17, 33, 34, SSD1306_WHITE);
    oled.drawFastHLine(77, 33, 34, SSD1306_WHITE);
    oled.display();
    return;
  }

  switch (face) {
    case NEUTRAL:
      oled.fillRoundRect(23, 17, 28, 30, 9, SSD1306_WHITE);
      oled.fillRoundRect(77, 17, 28, 30, 9, SSD1306_WHITE);
      oled.fillCircle(39, 32, 6, SSD1306_BLACK);
      oled.fillCircle(93, 32, 6, SSD1306_BLACK);
      break;
    case HAPPY:
      // Smiling, curved eyes
      oled.drawLine(22, 37, 34, 24, SSD1306_WHITE);
      oled.drawLine(34, 24, 46, 37, SSD1306_WHITE);
      oled.drawLine(82, 37, 94, 24, SSD1306_WHITE);
      oled.drawLine(94, 24, 106, 37, SSD1306_WHITE);
      oled.drawLine(21, 38, 34, 25, SSD1306_WHITE);
      oled.drawLine(81, 38, 94, 25, SSD1306_WHITE);
      break;
    case ANGRY:
      oled.fillRoundRect(25, 25, 27, 22, 6, SSD1306_WHITE);
      oled.fillRoundRect(76, 25, 27, 22, 6, SSD1306_WHITE);
      oled.fillCircle(40, 35, 6, SSD1306_BLACK);
      oled.fillCircle(89, 35, 6, SSD1306_BLACK);
      oled.drawLine(20, 15, 50, 28, SSD1306_BLACK);
      oled.drawLine(78, 28, 108, 15, SSD1306_BLACK);
      oled.drawLine(20, 15, 50, 28, SSD1306_WHITE);
      oled.drawLine(78, 28, 108, 15, SSD1306_WHITE);
      break;
    case SLEEPY:
      oled.fillRoundRect(23, 24, 28, 16, 6, SSD1306_WHITE);
      oled.fillRoundRect(77, 24, 28, 16, 6, SSD1306_WHITE);
      oled.fillRect(23, 24, 28, 9, SSD1306_BLACK);
      oled.fillRect(77, 24, 28, 9, SSD1306_BLACK);
      oled.drawFastHLine(22, 32, 31, SSD1306_WHITE);
      oled.drawFastHLine(76, 32, 31, SSD1306_WHITE);
      break;
    case HEARTS:
      drawHeart(22, 18, 6);
      drawHeart(79, 18, 6);
      break;
    default:
      break;
  }
  oled.display();
}

void nextExpression(uint32_t now) {
  face = static_cast<Face>((static_cast<uint8_t>(face) + 1) % FACE_COUNT);
  const uint16_t notes[FACE_COUNT] = { 750, 1050, 420, 620, 1450 };
  beep(notes[static_cast<uint8_t>(face)], 100);
  blinkStopAt = 0;
  nextBlinkAt = now + 2600;
  drawFace(false);
}

void updateTouch(uint32_t now) {
  const bool raw = digitalRead(PIN_TOUCH) == TOUCH_ACTIVE_LEVEL;
  if (raw != previousRawTouch) {
    previousRawTouch = raw;
    rawChangedAt = now;
  }
  if (now - rawChangedAt >= DEBOUNCE_MS && raw != stableTouch) {
    stableTouch = raw;
    if (stableTouch) nextExpression(now); // One change per touch, not repeated while held.
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_TOUCH, INPUT); // TTP223 drives OUT high/low.
  pinMode(PIN_BUZZER, OUTPUT);
  digitalWrite(PIN_BUZZER, LOW);

  Wire.begin(PIN_OLED_SDA, PIN_OLED_SCL);
  Wire.setClock(100000);
  const bool oledOK = oled.begin(SSD1306_SWITCHCAPVCC, 0x3C) ||
                      oled.begin(SSD1306_SWITCHCAPVCC, 0x3D);
  if (!oledOK) {
    Serial.println("OLED not found: check pins/address, SSD1306 vs SH1106");
    while (true) delay(500);
  }

  buzzerAvailable = attachBuzzer();
  if (!buzzerAvailable) Serial.println("Warning: buzzer PWM unavailable");
  oled.clearDisplay();
  drawFace(false);
  beep(800, 85);
  nextBlinkAt = millis() + 2800;
}

void loop() {
  const uint32_t now = millis();
  updateTouch(now);
  updateBuzzer(now);
  if ((int32_t)(now - nextBlinkAt) >= 0) {
    blinkStopAt = now + 110;
    nextBlinkAt = now + 3200;
  }
  if (now - lastDrawAt >= 40) {
    lastDrawAt = now;
    const bool blink = blinkStopAt != 0 && (int32_t)(now - blinkStopAt) < 0;
    drawFace(blink);
  }
}
