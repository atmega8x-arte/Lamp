#ifndef IR_CONTROL_H
#define IR_CONTROL_H
#include "Constants.h"
#include <IRremoteESP8266.h>
#include <IRrecv.h>
#include <IRutils.h>
#include <FastLED.h>   // для CRGB в прототипе showWarning

#define IR_RECV_PIN 5

// --- КОДЫ КНОПОК ПУЛЬТА ---
#define IR_ON_OFF     0xFF629D
#define IR_NEXT       0xFFE21D
#define IR_PREV       0xFFA25D
#define IR_SPEED_DOWN 0xFF22DD
#define IR_SPEED_UP   0xFF02FD
#define IR_RANDOM     0xFFC23D
#define IR_EQ         0xFF906F
#define IR_PLUS       0xFFA857
#define IR_MINUS      0xFFE01F
#define IR_100PLUS    0xFF9867
#define IR_200PLUS    0xFFB04F

#define IR_0 0xFF6897
#define IR_1 0xFF30CF
#define IR_2 0xFF18E7
#define IR_3 0xFF7A85
#define IR_4 0xFF10EF
#define IR_5 0xFF38C7
#define IR_6 0xFF5AA5
#define IR_7 0xFF42BD
#define IR_8 0xFF4AB5
#define IR_9 0xFF52AD
// --------------------------

extern IRrecv irrecv;
extern decode_results results;
extern void togglePower(bool newState);
// Переменные состояния (определены в IR_control.ino)
extern bool IR_Data_Ready;
extern uint32_t IR_Code;
extern unsigned long IR_Repeat_Timer;
extern unsigned long IR_Digit_Enter_Timer;
extern uint8_t Enter_Digit_Count;
extern uint16_t Enter_Number;
extern uint8_t hue;   // из effects.ino (для смены палитры/оттенка)
extern uint8_t espMode;

// Функции, реализованные в IR_control.ino
void IR_Init();
void IR_ShowIpAddress();
void IR_Receive_Handle();
void IR_Receive_Button_Handle();
void IR_Random_Effect();
void IR_Digit_Handle(uint8_t digit);
void IR_BrightnessTick();
void IR_SpeedTick();
void IR_ScaleTick();

// Из прошивки gunner47
extern void changePower();
extern void showWarning(CRGB color, uint32_t duration, uint16_t blinkHalfPeriod);

#include "IR_digit_UI.h"

#endif
