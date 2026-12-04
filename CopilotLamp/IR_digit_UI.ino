#include "IR_digit_UI.h"

// --- Шрифт 5x7 (столбцовый) ---
// bit0 = верхний ряд. Ширина 5.
// Проверенные HEX-коды, нарисованные по столбцам.
static const uint8_t digitFont5x7[10][5] PROGMEM = {
  { 0x3E, 0x41, 0x41, 0x41, 0x3E }, // 0
  { 0x00, 0x42, 0x7F, 0x40, 0x00 }, // 1
  { 0x62, 0x51, 0x49, 0x45, 0x42 }, // 2
  { 0x42, 0x41, 0x49, 0x49, 0x36 }, // 3
  { 0x0C, 0x0A, 0x09, 0x7F, 0x08 }, // 4
  { 0x4F, 0x49, 0x49, 0x49, 0x71 }, // 5
  { 0x3E, 0x49, 0x49, 0x49, 0x30 }, // 6
  { 0x01, 0x71, 0x09, 0x05, 0x03 }, // 7
  { 0x36, 0x49, 0x49, 0x49, 0x36 }, // 8
  { 0x06, 0x49, 0x49, 0x29, 0x1E }  // 9
};

#define DIGIT_W  5   // ширина цифры
#define DIGIT_H  7   // высота цифры
#define DIGIT_GAP 1  // зазор между цифрами

// --- состояние неблокирующего показа ---
static bool     digitShowActive = false;
static uint8_t  digitA          = 0;
static uint8_t  digitB          = 0;
static uint8_t  digitC          = 0;
static bool     showPair        = false;
static bool     showTriple      = false;
static uint32_t digitShowStart  = 0;
static uint16_t digitShowMs     = 900U;

// Рисование одной цифры в координатах (x, yTop) — ЛЕВЫЙ ВЕРХНИЙ угол
// в "экранной" системе (сверху = 0). Цвет всегда белый.
static void drawDigit5x7(int8_t x, int8_t yTop, uint8_t d) {
  if (d > 9) return;
  for (uint8_t col = 0; col < DIGIT_W; col++) {
    uint8_t bits = pgm_read_byte(&digitFont5x7[d][col]);
    for (uint8_t row = 0; row < DIGIT_H; row++) {
      if (bits & (1 << row)) {                  // bit0 — верхний ряд
        int16_t px = x + col;
        int16_t yScreen = yTop + row;           // экранная Y (сверху = 0)
        int16_t py = (int16_t)HEIGHT - 1 - yScreen; // матричная Y (снизу = 0)
        if (px >= 0 && px < (int16_t)WIDTH && py >= 0 && py < (int16_t)HEIGHT) {
          leds[XY((uint8_t)px, (uint8_t)py)] = CRGB::White;
        }
      }
    }
  }
}

static void renderDigits() {
  FastLED.clear();

  if (!showPair && !showTriple) {
    // ---------- ОДНА ЦИФРА ----------
    int8_t cx   = (int8_t)((WIDTH  - DIGIT_W) / 2);
    int8_t yTop = (int8_t)((HEIGHT - DIGIT_H) / 2);
    if (cx   < 0) cx   = 0;
    if (yTop < 0) yTop = 0;
    drawDigit5x7(cx, yTop, digitA);
  } else if (showTriple) {
    const int8_t totalH = DIGIT_H + DIGIT_GAP + DIGIT_H;
    int8_t startY = (int8_t)((HEIGHT - totalH) / 2);
    if (startY < 0) startY = 0;

    int8_t topX = (int8_t)((WIDTH - (DIGIT_W * 2 + DIGIT_GAP)) / 2);
    if (topX < 0) topX = 0;
    int8_t bottomX = (int8_t)((WIDTH - DIGIT_W) / 2);
    if (bottomX < 0) bottomX = 0;

    drawDigit5x7(topX, startY, digitA);
    drawDigit5x7(topX + DIGIT_W + DIGIT_GAP, startY, digitB);
    drawDigit5x7(bottomX, startY + DIGIT_H + DIGIT_GAP, digitC);
  } else {
    // ---------- ДВЕ ЦИФРЫ В СТОЛБИК ----------
    const int8_t totalH = DIGIT_H + DIGIT_GAP + DIGIT_H; // 15
    int8_t startY = (int8_t)((HEIGHT - totalH) / 2);
    if (startY < 0) startY = 0;

    int8_t cx = (int8_t)((WIDTH - DIGIT_W) / 2);
    if (cx < 0) cx = 0;

    drawDigit5x7(cx, startY,                          digitA);
    drawDigit5x7(cx, startY + DIGIT_H + DIGIT_GAP,    digitB);
  }

  FastLED.show();
}

void IR_DigitUI_Show(uint8_t digit, uint16_t ms) {
  digitA          = digit;
  showPair        = false;
  showTriple      = false;
  digitShowMs     = ms;
  digitShowStart  = millis();
  digitShowActive = true;
  renderDigits();
}

void IR_DigitUI_ShowPair(uint8_t first, uint8_t second, uint16_t ms) {
  digitA          = first;
  digitB          = second;
  showPair        = true;
  showTriple      = false;
  digitShowMs     = ms;
  digitShowStart  = millis();
  digitShowActive = true;
  renderDigits();
}

void IR_DigitUI_ShowTriple(uint8_t first, uint8_t second, uint8_t third,
                           uint16_t ms) {
  digitA          = first;
  digitB          = second;
  digitC          = third;
  showPair        = false;
  showTriple      = true;
  digitShowMs     = ms;
  digitShowStart  = millis();
  digitShowActive = true;
  renderDigits();
}

bool IR_DigitUI_IsActive() {
  return digitShowActive;
}

void IR_DigitUI_Tick() {
  if (!digitShowActive) return;

  if (millis() - digitShowStart >= digitShowMs) {
    digitShowActive = false;
    extern bool loadingFlag;
    loadingFlag = true;
    return;
  }

}
