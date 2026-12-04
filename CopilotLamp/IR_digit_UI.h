#ifndef IR_DIGIT_UI_H
#define IR_DIGIT_UI_H

#include <FastLED.h>
#include "Constants.h"

// Показать одну цифру по центру матрицы (неблокирующе).
void IR_DigitUI_Show(uint8_t digit, uint16_t ms = 900U);

// Показать две цифры вертикально (для двузначного ввода).
void IR_DigitUI_ShowPair(uint8_t first, uint8_t second, uint16_t ms = 900U);

// Показать первые две цифры в верхнем ряду, последнюю — в нижнем.
void IR_DigitUI_ShowTriple(uint8_t first, uint8_t second, uint8_t third,
                           uint16_t ms = 900U);

// Вызывать каждый цикл из loop() (см. ниже — вместо IR_Receive_Handle()).
// Рисует цифру и делает FastLED.show(), только пока показ активен.
void IR_DigitUI_Tick();

// true, если сейчас идёт показ цифры (эффект нужно пропустить в этом цикле).
bool IR_DigitUI_IsActive();

#endif
