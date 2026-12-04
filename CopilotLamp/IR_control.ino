/*
 * Логика ИК-пульта:
 *  - Одиночные нажатия — мгновенная реакция (смена эффекта, вкл/выкл, белый свет, ввод цифр).
 *  - Удержание PLUS/MINUS, SPEED+/-, 200+/100+ — плавная регулировка через накопитель + тик
 *    (см. IR_BrightnessTick/IR_SpeedTick/IR_ScaleTick). Шаг и интервал — константы ниже.
 *  - Двойное IR_RANDOM — собственный режим "Цикл" (IR_CycleActive), не конфликтует со штатным
 *    FavoritesManager (тот принудительно гасится при входе в режим).
 *  - Двойное IR_EQ — сдвиг оттенка hue += 32.
 *  - Одновременное нажатие двух кнопок не поддерживается (ограничение ИК-протокола NEC).
 */
 
#include "IR.h"
#include "EepromManager.h"   // для SaveEspMode (998/999)
#include "FavoritesManager.h"
extern bool loadingFlag;
extern ModeType modes[MODE_AMOUNT];
extern uint8_t currentMode;
extern bool ONflag;

IRrecv irrecv(IR_RECV_PIN);
decode_results results;

bool IR_Data_Ready = 0;
uint32_t IR_Code = 0;
unsigned long IR_Repeat_Timer = 0;
unsigned long IR_Digit_Enter_Timer = 0;
uint8_t Enter_Digit_Count = 0;
uint16_t Enter_Number = 0;

// Play: одиночное — случайный эффект, двойное — цикл вкл/выкл
bool IR_PLAY_WaitSecond = false;
unsigned long IR_PLAY_PressTime = 0;

// Таймауты для определения повторных нажатий и ввода чисел
#define IR_REPEAT_TIMER        500              // Таймаут для определения удержания кнопки (повтора)
#define IR_DIGIT_ENTER_TIMER   2000             // Таймаут для ввода второй цифры номера эффекта
#define IR_PLAY_DOUBLE_TIMER   400              // Таймаут для определения двойного нажатия на кнопку Play

// --- Переменные для плавной регулировки яркости ---
static int16_t  brightnessAccumulator = 0; // Накопитель для изменения яркости
static uint32_t brightnessLastUpdate = 0;  // Время последнего применения изменения
#define BRIGHTNESS_UPDATE_INTERVAL 100     // Интервал применения (мс)
#define BRIGHTNESS_STEP 5                  // Шаг изменения яркости

// --- Переменные для плавной регулировки скорости ---
static int16_t  speedAccumulator = 0;
static uint32_t speedLastUpdate = 0;
#define SPEED_UPDATE_INTERVAL 100
#define SPEED_STEP 3 // Номинально стоит 2, но если одиночные нажатия покажутся слишком «слабыми» можно поднять до 3–4

// --- Переменные для плавной регулировки масштаба ---
static int16_t  scaleAccumulator    = 0;
static uint32_t scaleLastUpdate     = 0;
#define SCALE_UPDATE_INTERVAL  100
#define SCALE_STEP             1

void IR_Init() {
  irrecv.enableIRIn();
}

void IR_BrightnessTick() {
  if (brightnessAccumulator == 0) return; // Нет накопленных изменений

  if (millis() - brightnessLastUpdate >= BRIGHTNESS_UPDATE_INTERVAL) {
    brightnessLastUpdate = millis();
    
    // Применяем изменение
    int16_t newBrightness = modes[currentMode].Brightness + brightnessAccumulator;
    newBrightness = constrain(newBrightness, 1, 255);
    
    // Если яркость изменилась, обновляем и сбрасываем накопитель
    if (newBrightness != modes[currentMode].Brightness) {
      modes[currentMode].Brightness = newBrightness;
      FastLED.setBrightness(modes[currentMode].Brightness);
      settChanged = true; // Помечаем, что настройки изменились для сохранения в EEPROM
    }
    
    // Сбрасываем накопитель после применения
    brightnessAccumulator = 0;
  }
}

void IR_SpeedTick() {
  if (speedAccumulator == 0) return;
  if (millis() - speedLastUpdate < SPEED_UPDATE_INTERVAL) return;
  speedLastUpdate = millis();

  int16_t newSpeed = modes[currentMode].Speed + speedAccumulator;
  newSpeed = constrain(newSpeed, 1, 255);
  if (newSpeed != modes[currentMode].Speed) {
    modes[currentMode].Speed = newSpeed;
    loadingFlag = true;       // скорость почти всегда требует перезапуска эффекта
    settChanged = true;
  }
  speedAccumulator = 0;
}

void IR_ScaleTick() {
  if (scaleAccumulator == 0) return;
  if (millis() - scaleLastUpdate < SCALE_UPDATE_INTERVAL) return;
  scaleLastUpdate = millis();

  int16_t newScale = modes[currentMode].Scale + scaleAccumulator;
  newScale = constrain(newScale, 1, 100);
  if (newScale != modes[currentMode].Scale) {
    modes[currentMode].Scale = newScale;
    loadingFlag = true;       // масштаб тоже обычно требует перезапуска
    settChanged = true;
  }
  scaleAccumulator = 0;
}
// Случайный эффект без повтора текущего
void IR_Random_Effect() {
  if (MODE_AMOUNT <= 1) return;
  uint8_t newMode;
  do {
    newMode = random(0, MODE_AMOUNT);
  } while (newMode == currentMode); // Гарантируем, что новый эффект не будет совпадать с текущим
  currentMode = newMode;
  loadingFlag = true;
}

static void IR_Select_Effect(uint16_t effectNumber) {
  if (effectNumber >= MODE_AMOUNT) return;

  currentMode = (uint8_t)effectNumber;
  FastLED.setBrightness(modes[currentMode].Brightness);
  loadingFlag = true;
  settChanged = true;
  eepromTimeout = millis();
}

static void IR_Set_Wifi_Mode(uint8_t mode) {
  espMode = mode;
  EepromManager::SaveEspMode(&espMode);
  ESP.restart();
}

void IR_ShowIpAddress() {
  const IPAddress address = (espMode == 0U) ? WiFi.softAPIP() : WiFi.localIP();
  const String ipText = address.toString();
  loadingFlag = true;

  #if defined(MOSFET_PIN) && defined(MOSFET_LEVEL)
  digitalWrite(MOSFET_PIN, MOSFET_LEVEL);
  #endif

  while (!fillString(ipText.c_str(), CRGB::White, false)) {
    delay(1);
    ESP.wdtFeed();
  }

  #if defined(MOSFET_PIN) && defined(MOSFET_LEVEL)
  digitalWrite(MOSFET_PIN, ONflag ? MOSFET_LEVEL : !MOSFET_LEVEL);
  #endif

  loadingFlag = true;
}

void IR_Receive_Handle() {

  if (irrecv.decode(&results)) {
    if (results.value == 0xFFFFFFFF || results.repeat) {
      if (millis() - IR_Repeat_Timer > IR_REPEAT_TIMER) {
        IR_Data_Ready = 2;
      }
    } else {
      static uint32_t lastCodeTime = 0;
  static uint32_t lastCode = 0;
  if ((uint32_t)results.value == lastCode && millis() - lastCodeTime < 600) {
    irrecv.resume();
    return;  // игнорируем повторный код в течение 600 мс
  }
  lastCode = (uint32_t)results.value;
  lastCodeTime = millis();
      IR_Code = (uint32_t)results.value;
      IR_Repeat_Timer = millis();
      IR_Data_Ready = 1;
    }
    irrecv.resume();
  }

  // --- Таймаут ввода второй цифры ---
  // Одно- и двузначные номера применяются после таймаута ввода.
  if (Enter_Digit_Count != 0 &&
      millis() - IR_Digit_Enter_Timer > IR_DIGIT_ENTER_TIMER) {
    uint16_t enteredNumber = Enter_Number;
    Enter_Digit_Count = 0;
    Enter_Number = 0;
    IR_Select_Effect(enteredNumber);
  }

  // Обработка одиночного нажатия Play (если не последовало второго)
  if (IR_PLAY_WaitSecond && (millis() - IR_PLAY_PressTime > IR_PLAY_DOUBLE_TIMER)) {
    IR_PLAY_WaitSecond = false;
    IR_Random_Effect();                // Включаем случайный эффект
    }
}

void IR_Receive_Button_Handle() {
  switch (IR_Code) {
    case IR_ON_OFF:
  if (IR_Data_Ready != 2) {
    togglePower(!ONflag);
    loadingFlag = true;
  }
  break;

    case IR_NEXT: // Следующий эффект
      if (IR_Data_Ready != 2) {
        currentMode = (currentMode + 1) % MODE_AMOUNT;
        loadingFlag = true;
      }
      break;

    case IR_PREV: // Предыдущий эффект
      if (IR_Data_Ready != 2) {
        currentMode = (currentMode == 0) ? (MODE_AMOUNT - 1) : (currentMode - 1);
        loadingFlag = true;
      }
      break;

    case IR_RANDOM: // Одиночное - случайный эффект, двойное - вкл/выкл штатный режим "Цикл"
  if (IR_Data_Ready == 1) {
    if (!IR_PLAY_WaitSecond) {
      IR_PLAY_WaitSecond = true;
      IR_PLAY_PressTime = millis();
    } else {
      if (millis() - IR_PLAY_PressTime < IR_PLAY_DOUBLE_TIMER) {
        IR_PLAY_WaitSecond = false;
        FavoritesManager::FavoritesRunning = !FavoritesManager::FavoritesRunning;
        if (FavoritesManager::FavoritesRunning) {
          FavoritesManager::nextModeAt = 0;  // первый эффект выберется в HandleFavorites()
          showWarning(CRGB::Green, 1000U, 250U);
        } else {
          FavoritesManager::nextModeAt = 0;
          showWarning(CRGB::Red, 1000U, 250U);
        }
      } else {
        IR_PLAY_PressTime = millis();
      }
    }
  }
  break;

    case IR_EQ: // Одиночное - добавить/удалить текущий эффект в избранное
  if (IR_Data_Ready != 2) {  // реагируем только на одиночное нажатие, удержание игнорируем
    if (FavoritesManager::FavoriteModes[currentMode] == 0) {
      FavoritesManager::FavoriteModes[currentMode] = 1;
      showWarning(CRGB::Blue, 300U, 100U);   // синяя вспышка - добавлен в избранное
    } else {
      FavoritesManager::FavoriteModes[currentMode] = 0;
      showWarning(CRGB::Red, 300U, 100U);    // красная вспышка - удалён из избранного
    }
    settChanged = true;  // пометить для сохранения в EEPROM (через HandleEepromTick)
  }
  break;

    case IR_PLUS: // Яркость +
      // Убираем проверку на повтор, чтобы реагировать на удержание
      // modes[currentMode].Brightness = constrain(modes[currentMode].Brightness + 5, 1, 255);
      // FastLED.setBrightness(modes[currentMode].Brightness);
      // Вместо этого накапливаем изменение
      brightnessAccumulator += BRIGHTNESS_STEP;
      break;

    case IR_MINUS: // Яркость -
      // Аналогично
      brightnessAccumulator -= BRIGHTNESS_STEP;
      break;

    case IR_SPEED_DOWN: // Скорость -
      speedAccumulator -= SPEED_STEP;
      break;

    case IR_SPEED_UP: // Скорость +
      speedAccumulator += SPEED_STEP;
      break;

    case IR_100PLUS: // Масштаб -
      scaleAccumulator -= SCALE_STEP;
      break;

    case IR_200PLUS: // Масштаб +
      scaleAccumulator += SCALE_STEP;
      break;

    // --- Цифровые кнопки для прямого ввода номера эффекта ---
    case IR_0: if (IR_Data_Ready != 2) IR_Digit_Handle(0); break;
    case IR_1: if (IR_Data_Ready != 2) IR_Digit_Handle(1); break;
    case IR_2: if (IR_Data_Ready != 2) IR_Digit_Handle(2); break;
    case IR_3: if (IR_Data_Ready != 2) IR_Digit_Handle(3); break;
    case IR_4: if (IR_Data_Ready != 2) IR_Digit_Handle(4); break;
    case IR_5: if (IR_Data_Ready != 2) IR_Digit_Handle(5); break;
    case IR_6: if (IR_Data_Ready != 2) IR_Digit_Handle(6); break;
    case IR_7: if (IR_Data_Ready != 2) IR_Digit_Handle(7); break;
    case IR_8: if (IR_Data_Ready != 2) IR_Digit_Handle(8); break;
    case IR_9: if (IR_Data_Ready != 2) IR_Digit_Handle(9); break;

    default:
      break;
  }
}

// После второй цифры оставляем окно для трёхзначного номера.
void IR_Digit_Handle(uint8_t digit) {
  if (Enter_Digit_Count == 0) {
    Enter_Digit_Count    = 1;
    IR_Digit_Enter_Timer = millis();
    Enter_Number         = digit;

    IR_DigitUI_Show(digit);
    return;
  }

  Enter_Number = Enter_Number * 10U + digit;
  IR_Digit_Enter_Timer = millis();

  if (Enter_Digit_Count == 1) {
    Enter_Digit_Count = 2;
    IR_DigitUI_ShowPair((uint8_t)(Enter_Number / 10U), digit);
    return;
  }

  uint16_t enteredNumber = Enter_Number;
  Enter_Digit_Count = 0;
  Enter_Number = 0;

  if (enteredNumber == 997U) {
    IR_ShowIpAddress();
    return;
  }

  IR_DigitUI_ShowTriple((uint8_t)(enteredNumber / 100U),
                        (uint8_t)(enteredNumber / 10U % 10U),
                        (uint8_t)(enteredNumber % 10U));

  if (enteredNumber == 998U) {
    IR_Set_Wifi_Mode(0U);
    return;
  }
  if (enteredNumber == 999U) {
    IR_Set_Wifi_Mode(1U);
    return;
  }

  IR_Select_Effect(enteredNumber);
}
