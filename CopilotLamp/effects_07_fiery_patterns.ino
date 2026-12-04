// ============= Эффект SquareSwirl ===============
// Демонстрация 2D-размытия на матрице.
// Оригинал: Mark Kriegsman (FastLED)
void SquareSwirlRoutine() {
  // Применяем размытие к тому, что уже есть на матрице.
  // Матрица никогда не очищается, размытие само ведет к затуханию.
  uint8_t blurAmount = beatsin8(2, 10, 255);
  blur2d(leds, WIDTH, HEIGHT, blurAmount);

  // Используем две рассинхронизированные синусоиды
  uint8_t i = beatsin8(91, 2, HEIGHT - 2);
  uint8_t j = beatsin8(109, 2, WIDTH - 2);

  // Вычисляем отражения
  uint8_t ni = (WIDTH - 1) - i;
  uint8_t nj = (WIDTH - 1) - j;

  // Цвет каждой точки сдвигается со временем с разной скоростью.
  uint16_t ms = millis();
  leds[XY(i, j)] += CHSV(ms / 11, 200, 255);
  leds[XY(j, i)] += CHSV(ms / 13, 200, 255);
  leds[XY(ni, nj)] += CHSV(ms / 17, 200, 255);
  leds[XY(nj, ni)] += CHSV(ms / 29, 200, 255);
  leds[XY(i, nj)] += CHSV(ms / 37, 200, 255);
  leds[XY(j, ni)] += CHSV(ms / 41, 200, 255);
  leds[XY(ni, j)] += CHSV(ms / 43, 200, 255);
  leds[XY(nj, i)] += CHSV(ms / 47, 200, 255);
}

// =============== Эффект Lumenjer ================
// (c) SottNick

#define DIMSPEED (254U - 500U / WIDTH / HEIGHT)

void lumenjerRoutine() {
  if (loadingFlag)
  {
    loadingFlag = false;
    #if defined(USE_RANDOM_SETS_IN_APP) || defined(RANDOM_SETTINGS_IN_CYCLE_MODE)
      if (selectedSettings){
        uint8_t tmp = random8(17U); //= random8(19U);
        if (tmp > 2U) tmp += 2U;
        tmp = (uint8_t)(tmp * 5.556 + 3.);
        if (tmp > 100U) tmp = 100U;
        setModeSettings(tmp, 190U+random8(56U));
      }
    #endif //#if defined(USE_RANDOM_SETS_IN_APP) || defined(RANDOM_SETTINGS_IN_CYCLE_MODE)
    
    if (modes[currentMode].Scale > 100) modes[currentMode].Scale = 100; // чтобы не было проблем при прошивке без очистки памяти    
    if (modes[currentMode].Scale > 50) 
      curPalette = firePalettes[(uint8_t)((modes[currentMode].Scale - 50)/50.0F * ((sizeof(firePalettes)/sizeof(TProgmemRGBPalette16 *))-0.01F))];
    else
      curPalette = palette_arr[(uint8_t)(modes[currentMode].Scale/50.0F * ((sizeof(palette_arr)/sizeof(TProgmemRGBPalette16 *))-0.01F))];
    
    deltaHue = -1;
    deltaHue2 = -1;
    //hue = CENTER_X_MAJOR;
    //hue2 = CENTER_Y_MAJOR;
    dimAll(245U);
  }
  //fadeToBlackBy(leds, N_LEDS, 2);
  dimAll(DIMSPEED);

  deltaHue = random8(3) ? deltaHue : -deltaHue;
  deltaHue2 = random8(3) ? deltaHue2 : -deltaHue2;
#if (WIDTH % 2 == 0 && HEIGHT % 2 == 0)
  hue = (WIDTH + hue + (int8_t)deltaHue * (bool)random8(64)) % WIDTH;
#else
  hue = (WIDTH + hue + (int8_t)deltaHue) % WIDTH;
#endif
  hue2 = (HEIGHT + hue2 + (int8_t)deltaHue2) % HEIGHT;

  if (modes[currentMode].Scale == 100U)
    leds[XY(hue, hue2)] += CHSV(random8(), 255U, 255U);
  else
    leds[XY(hue, hue2)] += ColorFromPalette(*curPalette, step++);
}

// =============== Wine ================
//    © SlingMaster | by Alex Dovby
//               EFF_WINE
//--------------------------------------
void colorsWine() {
  uint8_t divider;
  if (loadingFlag) {
#if defined(USE_RANDOM_SETS_IN_APP) || defined(RANDOM_SETTINGS_IN_CYCLE_MODE)
    if (selectedSettings) {
      setModeSettings(20U + random8(200U), 200U);
    }
#endif
    loadingFlag = false;
    fillAll(CHSV(55U, 255U, 65U));
    deltaValue = 255U - modes[currentMode].Speed + 1U;
    deltaHue2 = 0U;
    step = deltaValue;
    deltaHue = 1U;
    hue = 55U;
    hue2 = 65U;
    pcnt = 0;
  }

  deltaHue2++;
  divider = 5 - floor((modes[currentMode].Scale - 1) / 20);

  if (hue >= 10 && hue2 < 100U) {
    hue2++;
  }
  if (hue < 10 && hue2 > 40U) {
    hue2--;
  }

  if (deltaHue == 1U) {
    if (deltaHue2 % divider == 0) {
      hue++;
    }
  } else {
    if (deltaHue2 % divider == 0) {
      hue--;
    }
  }

  for (uint8_t x = 0U; x < WIDTH; x++) {
    for (uint8_t y = HEIGHT; y > 0U; y--) {
      drawPixelXY(x, y, getPixColorXY(x, y - 1U));
    }
  }

  if (hue > 40U) {
    pcnt = random(0, WIDTH);
  } else {
    pcnt = 0;
  }

  for (uint8_t x = 0U; x < WIDTH; x++) {
    if ((x == pcnt) && (pcnt > 0)) {
      drawPixelXY(x, 0U, CHSV(hue, 150U, hue2 + 20U + random(0, 50U)));
    } else {
      drawPixelXY(x, 0U, CHSV(hue, 255U, hue2));
    }
  }

  if (hue == 0U) {
    deltaHue = 1U;
  }
  if (hue == 60U) {
    deltaHue = 0U;
  }
  step++;
}



// ============== Oil Paints ==============
void OilPaints() {
  uint8_t divider;
  uint8_t entry_point;
  uint16_t value;
  uint16_t max_val;
  if (loadingFlag) {
#if defined(USE_RANDOM_SETS_IN_APP) || defined(RANDOM_SETTINGS_IN_CYCLE_MODE)
    if (selectedSettings) {
      setModeSettings(1U + random8(252U), 1 + random8(219U));
    }
#endif
    loadingFlag = false;
    FastLED.clear();
    deltaValue = 255U - modes[currentMode].Speed + 1U;
    step = deltaValue;
    hue = floor(21.25 * (random8(11) + 1));
    deltaHue = hue - 22;
    deltaHue2 = 80;
    max_val = constrain(pow(2, WIDTH), 1U, 65535U);
  }
  if (step >= deltaValue) { step = 0U; }
  if (step % CENTER_Y_MINOR == 0) {
    divider = floor((modes[currentMode].Scale - 1) / 10);
    deltaHue = hue;
    hue += 6 * divider;
    hue2 = 255;
    deltaHue2 = 80 - floor(log(modes[currentMode].Brightness) * 6);
    entry_point = random8(WIDTH);
    trackingObjectHue[entry_point] = hue;
    drawPixelXY(entry_point,  HEIGHT - 2, CHSV(hue, 255U, 255U));
    if (custom_eff == 1) {
      drawPixelXY(entry_point + 1,  HEIGHT - 3, CHSV(hue + 30, 255U, 255U));
    }
  }
  if (random8(3) == 1) {
    for (uint8_t x = 1U; x < WIDTH; x++) {
      if (trackingObjectHue[x] == hue) {
        trackingObjectHue[x - 1] = hue;
        break;
      }
    }
  } else {
    for (uint8_t x = WIDTH - 1; x > 0U ; x--) {
      if (trackingObjectHue[x] == hue) {
        trackingObjectHue[x + 1] = hue;
        break;
      }
    }
  }
  for (uint8_t x = 0U; x < WIDTH; x++) {
    drawPixelXY(x,  HEIGHT - 1, CHSV(trackingObjectHue[x], 255U, (trackingObjectHue[x] == hue) ? hue2 : deltaHue2));
  }
  if ( hue2 > (deltaHue2 + 16)) { hue2 -= 16U; }
  value = random16(max_val);
  for (uint8_t x = 0U; x < WIDTH; x++) {
    if ( bitRead(value, x ) == 0) {
      for (uint8_t y = 0U; y < HEIGHT - 1; y++) {
        drawPixelXY(x, y, getPixColorXY(x, y + 1U));
      }
    }
  }
  step++;
}

// ============== Watercolor ==============
void SmearPaint(uint8_t obj[trackingOBJECT_MAX_COUNT]) {
  uint8_t divider;
  int temp;
  static const uint32_t colors[6][8] PROGMEM = {
    {0x2F0000,  0xFF4040, 0x6F0000, 0xAF0000, 0xff5f00, CRGB::Red, 0x480000, 0xFF0030},
    {0x002F00, CRGB::LawnGreen, 0x006F00, 0x00AF00, CRGB::DarkMagenta, 0x00FF00, 0x004800, 0x00FF30},
    {0x002F1F, CRGB::DarkCyan, 0x00FF7F, 0x007FFF, 0x20FF5F, CRGB::Cyan, 0x004848, 0x7FCFCF },
    {0x00002F, 0x5030FF, 0x00006F, 0x0000AF, CRGB::DarkCyan, 0x0000FF, 0x000048, 0x5F5FFF},
    {0x2F002F, 0xFF4040, 0x6F004A, 0xFF0030, CRGB::DarkMagenta, CRGB::Magenta, 0x480048, 0x3F00FF},
    {CRGB::Blue, CRGB::Red, CRGB::Gold, CRGB::Green, CRGB::DarkCyan, CRGB::DarkMagenta, 0x000000, 0xFF7F00 }
  };
  if (trackingObjectHue[5] == 1) {
    obj[1]++;
    if (obj[1] >= obj[2]) {
      trackingObjectHue[5] = 0;
      obj[3]--;
      if (step % 2 == 0) { obj[1]++; } else { obj[1]--; }
      obj[0]--;
    }
  } else {
    obj[1]--;
    if (obj[1] <= (obj[2] - obj[0])) {
      trackingObjectHue[5] = 1;
      obj[3]--;
      if (obj[0] >= 1) {
        temp = obj[0] - 1;
        if (temp < 0) { temp = 0; }
        obj[0] = temp;
        obj[1]++;
      }
    }
  }
  if (obj[3] == 255) { deltaHue = 255; }
  divider = floor((modes[currentMode].Scale - 1) / 16.7);
  if ( (obj[1] >= WIDTH) || (obj[3] == obj[4]) ) { deltaHue = 255; }
  drawPixelXY(obj[1], obj[3], colors[divider][hue]);
}

void Watercolor() {
  if (loadingFlag) {
#if defined(USE_RANDOM_SETS_IN_APP) || defined(RANDOM_SETTINGS_IN_CYCLE_MODE)
    if (selectedSettings) {
      setModeSettings(1U + random8(252U), 1 + random8(250U));
    }
#endif
    loadingFlag = false;
    FastLED.clear();
    deltaValue = 255U - modes[currentMode].Speed + 1U;
    step = deltaValue;
    hue = 0;
    deltaHue = 255;
    trackingObjectHue[1] = floor(WIDTH * 0.25);
    trackingObjectHue[3] = floor(HEIGHT * 0.25);
  }
  if (step >= deltaValue) { step = 0U; }
  if (deltaHue == 255) {
    trackingObjectHue[0] = 4 + random8(floor(WIDTH * 0.25));
    trackingObjectHue[1] = random8(WIDTH - trackingObjectHue[0]);
    int temp =  trackingObjectHue[1] + trackingObjectHue[0];
    if (temp >= (WIDTH - 1)) {
      temp = WIDTH - 1;
      if (trackingObjectHue[1] > 1) { trackingObjectHue[1]--; } else { trackingObjectHue[1]++; }
    }
    trackingObjectHue[2] = temp;
    trackingObjectHue[3] = 3 + random8(HEIGHT - 4);
    temp = trackingObjectHue[3] - random8(3) - 3;
    if (temp <= 0) { temp = 0; }
    trackingObjectHue[4] = temp;
    trackingObjectHue[5] = 1;
    hue = random8(8);
    hue2 = 255;
    deltaHue = 0;
  }
  SmearPaint(trackingObjectHue);
  if (step % 2 == 0) { blurScreen(beatsin8(1U, 1U, 6U)); }
  step++;
}

// ============== Octopus ==============
void Octopus() {
  if (loadingFlag) {
#if defined(USE_RANDOM_SETS_IN_APP) || defined(RANDOM_SETTINGS_IN_CYCLE_MODE)
    if (selectedSettings) {
      setModeSettings(random(10U, 101U), random(150U, 255U));
    }
#endif
    loadingFlag = false;
    for (int8_t x = -CENTER_X_MAJOR; x < CENTER_X_MAJOR + (WIDTH % 2); x++) {
      for (int8_t y = -CENTER_Y_MAJOR; y < CENTER_Y_MAJOR + (HEIGHT % 2); y++) {
        noise3d[0][x + CENTER_X_MAJOR][y + CENTER_Y_MAJOR] = (atan2(x, y) / PI) * 128 + 127;
        noise3d[1][x + CENTER_X_MAJOR][y + CENTER_Y_MAJOR] = hypot(x, y);
      }
    }
  }
  uint8_t legs = modes[currentMode].Scale / 10;
  uint16_t color_speed;
  step = modes[currentMode].Scale % 10;
  if (step < 5) color_speed = scale / (3 - step/2);
  else color_speed = scale * (step/2 - 1);
  scale ++;
  for (uint8_t x = 0; x < WIDTH; x++) {
    for (uint8_t y = 0; y < HEIGHT; y++) {
      byte angle = noise3d[0][x][y];
      byte radius = noise3d[1][x][y];
      leds[XY(x, y)] = CHSV(color_speed - radius * (255 / WIDTH), 255,sin8(sin8((angle*4-(radius * (255 / WIDTH)))/4+scale) + radius * (255 / WIDTH) - scale*2 + angle * legs));
    }
  }
}

// ============== FlowerRuta ==============
void FlowerRuta() {
  if (loadingFlag) {
#if defined(USE_RANDOM_SETS_IN_APP) || defined(RANDOM_SETTINGS_IN_CYCLE_MODE)
    if (selectedSettings) {
      setModeSettings(random8(11U, 69U), random8(150U, 255U));
    }
#endif
    loadingFlag = false;
    FastLED.clear();
    for (int8_t x = -CENTER_X_MAJOR; x < CENTER_X_MAJOR; x++) {
      for (int8_t y = -CENTER_Y_MAJOR; y < CENTER_Y_MAJOR; y++) {
        noise3d[0][x + CENTER_X_MAJOR][y + CENTER_Y_MAJOR] = (atan2(x, y) / PI) * 128 + 127;
        noise3d[1][x + CENTER_X_MAJOR][y + CENTER_Y_MAJOR] = hypot(x, y);
      }
    }
  }
  uint8_t Petals = modes[currentMode].Scale / 10;
  uint16_t color_speed;
  step = modes[currentMode].Scale % 10;
  if (step < 5) color_speed = scale / (3 - step/2);
  else color_speed = scale * (step/2 - 1);
  scale ++;
  for (uint8_t x = 0; x < WIDTH; x++) {
    for (uint8_t y = 0; y < HEIGHT; y++) {
      byte angle = noise3d[0][x][y];
      byte radius = noise3d[1][x][y];
      leds[XY(x, y)] = CHSV(color_speed + radius * (255 / WIDTH), 255, sin8(sin8(scale + angle * Petals + ( radius * (255 / WIDTH))) + scale * 4 + sin8(scale * 4 - radius * (255 / WIDTH)) + angle * Petals));
    }
  }
}

// ============== Tornado ==============
const byte OFFSET_TORNADO = 1U;
const uint8_t H_TORNADO = HEIGHT - OFFSET_TORNADO;
void Tornado() {
  if (loadingFlag) {
#if defined(USE_RANDOM_SETS_IN_APP) || defined(RANDOM_SETTINGS_IN_CYCLE_MODE)
    if (selectedSettings) {
      setModeSettings(random8(100U, 255U), random8(20U, 100U));
    }
#endif
    loadingFlag = 0;
    for (int8_t x = -CENTER_X_MAJOR; x < CENTER_X_MAJOR; x++) {
      for (int8_t y = -OFFSET_TORNADO; y < H_TORNADO; y++) {
        noise3d[0][x + CENTER_X_MAJOR][y + OFFSET_TORNADO] = 128 * (atan2(y, x) / PI);
        noise3d[1][x + CENTER_X_MAJOR][y + OFFSET_TORNADO] = hypot(x, y);
      }
    }
  }
  scale += modes[currentMode].Speed / 10;
  for (uint8_t x = 0; x < WIDTH; x++) {
    for (uint8_t y = 0; y < HEIGHT; y++) {
      byte angle = noise3d[0][x][y];
      byte radius = noise3d[1][x][y];
      leds[XY(x, y)] = CHSV((angle * modes[currentMode].Scale / 10) - scale + (radius * modes[currentMode].Scale / 10), min(((uint16_t)y*512U/(uint16_t)HEIGHT),255U), (y < (HEIGHT/8) ? 255 - (((HEIGHT/8) - y) * 16) : 255));
    }
  }
}

// ============== Serpentine ==============
void Serpentine() {
  const byte PADDING = HEIGHT * 0.25;
  const byte BR_INTERWAL = 64 / HEIGHT;
  const byte DELTA = WIDTH  * 0.25;
  if (loadingFlag) {
#if defined(USE_RANDOM_SETS_IN_APP) || defined(RANDOM_SETTINGS_IN_CYCLE_MODE)
    if (selectedSettings) {
      setModeSettings(random8(4, 50), random8(4, 254U));
    }
#endif
    loadingFlag = false;
    deltaValue = 0;
    hue = 0;
    FastLED.clear();
  }
  byte step1 = map8(modes[currentMode].Speed, 10U, 60U);
  uint16_t ms = millis();
  double freq = 3000;
  float mn = 255.0 / 13.8;
  byte fade = 180 - abs(128 - step);
  fadeToBlackBy(leds, NUM_LEDS, fade);
  for (uint16_t y = 0; y < HEIGHT; y++) {
    uint32_t yy = y * 256;
    uint32_t x1 = beatsin16(step1, WIDTH, (HEIGHT - 1) * 256, WIDTH, y * freq + 32768) / 2;
    CRGB col1 = CHSV(ms / 29 + y * 256 / (HEIGHT - 1) + 128, 255, 255 - (HEIGHT - y) * BR_INTERWAL);
    CRGB col2 = CHSV(ms / 29 + y * 256 / (HEIGHT - 1), 255, 255 - (HEIGHT - y) * BR_INTERWAL);
    wu_pixel( x1 + hue * DELTA, yy - PADDING * (255 - hue), &col1);
    wu_pixel(((WIDTH - 1) * 256 - (x1 + hue * DELTA)), yy - PADDING * hue, &col2);
  }
  step++;
  if (step % 64) {
    if (deltaValue == 0) {
      hue++;
      if (hue >= 255) { deltaValue = 1; }
    } else {
      hue--;
      if (hue < 1) { deltaValue = 0; }
    }
  }
}

// ============== Scanner ==============
void Scanner() {
  static byte i;
  static bool v_scanner = HEIGHT >= WIDTH;
  if (loadingFlag) {
#if defined(USE_RANDOM_SETS_IN_APP) || defined(RANDOM_SETTINGS_IN_CYCLE_MODE)
    if (selectedSettings) {
      setModeSettings(random8(0, 100), random8(128, 255U));
    }
    deltaValue = 0;
#endif
    loadingFlag = false;
    hue = modes[currentMode].Scale * 2.55;
    deltaHue = modes[currentMode].Scale;
    i = 5;
    FastLED.clear();
  }
  if (step % 2U == 0U) {
    if (deltaValue == 0U) { i++; } else { i--; }
    if (deltaHue == 0U) { hue++; }
  }
  if (i > 250) { i = 0; deltaValue = 0; }
  fadeToBlackBy(leds, NUM_LEDS, v_scanner ? 50 : 30);
  if (v_scanner) {
    if (i >= HEIGHT - 1) { deltaValue = 1; }
    for (uint16_t x = 0; x < WIDTH; x++) {
      leds[XY(x, i)] = CHSV(hue, 255U, 180U);
      if ((x == i / 2.0) & (i % 2U == 0U)) {
        if (deltaValue == 0U) {
          drawPixelXYF(random(WIDTH) - (random8(2U) ? 1.5 : 1), i * 0.9, CHSV(hue, 16U, 255U) );
        } else {
          drawPixelXYF(random(WIDTH) - 1.5, i * 1.1, CHSV(hue, 16U, 255U) );
        }
      }
    }
  } else {
    if (i >= WIDTH - 1) { deltaValue = 1; }
    for (uint16_t y = 0; y < HEIGHT; y++) {
      leds[XY(i, y)] = CHSV(hue, 255U, 180U);
      if ((y == i / 2.0) & (i % 2U == 0U)) {
        if (deltaValue == 0U) {
          drawPixelXYF(i * 0.9, random(HEIGHT) - (random8(2U) ? 1.5 : 1), CHSV(hue, 16U, 255U) );
        } else {
          drawPixelXYF( i * 1.1, random(HEIGHT) - 1.5, CHSV(hue, 16U, 255U) );
        }
      }
    }
  }
  step++;
}

// ============== NightCity ==============
void NightCity() {
  const byte PADDING = HEIGHT * 0.13;
  if (loadingFlag) {
#if defined(USE_RANDOM_SETS_IN_APP) || defined(RANDOM_SETTINGS_IN_CYCLE_MODE)
    if (selectedSettings) {
      setModeSettings(50, random8(2, 254U));
    }
#endif
    loadingFlag = false;
    hue = 64;
    for (uint16_t i = 0; i < WIDTH; i++) {
      noise3d[0][i][0] = PADDING + 2;
      noise3d[0][i][1] = PADDING + 3;
    }
    FastLED.clear();
  }
  byte xx = random8(WIDTH);
  byte yy = random8(HEIGHT);
  byte fade = 80;
  fadeToBlackBy(leds, NUM_LEDS, fade);
  for (uint16_t y = 0; y < HEIGHT; y++) {
    for (uint16_t x = 0; x < WIDTH; x++) {
      if (y > PADDING) {
        if (x % 6U == 0U) {
          leds[XY(x, noise3d[0][x][1])] = CHSV(160, 255U, 255U);
        } else {
          bool flag = (modes[currentMode].Scale > 50U) ? true : x % 2U == 0U;
          if (flag & (y % 2U == 0U)) {
            if ((x == xx) & (y == yy)) {
              if (noise3d[0][x][y] == 0) {
                noise3d[0][x][y] = random8(1, 5);
                if (modes[currentMode].Speed > 80) { noise3d[0][random8(WIDTH)][random8(PADDING + 1, HEIGHT - 1)] = 6; }
                if (modes[currentMode].Speed > 160) { noise3d[0][random8(WIDTH)][random8(PADDING + 1, HEIGHT - 1)] = 6; }
              } else { noise3d[0][x][y] = 0; }
            }
            if (modes[currentMode].Speed > 250) { noise3d[0][x][y] = 2; }
            if (noise3d[0][x][y] > 0) {
              if (noise3d[0][x][y] == 1U) { leds[XY(x, y)] = CHSV(32U, 200U, 255U); }
              else { leds[XY(x, y)] =  CHSV(128U, 32U, 255U); }
            }
          }
        }
      } else {
        if (y == PADDING) { leds[XY(x, y)] = CHSV(hue, 255U, 255U); }
        else { leds[XY(x, y)] = CHSV(96U, 128U, 80U + y * 32); }
      }
    }
  }
  if (step % 4U == 0U) {
    for (uint16_t i = 0; i < WIDTH; i++) {
      if (i % 6U == 0U) {
        if (noise3d[0][i][0] > noise3d[0][i][1]) noise3d[0][i][1]++;
        if (noise3d[0][i][0] < noise3d[0][i][1]) noise3d[0][i][1]--;
      }
    }
  }
  if (step % 128U == 0U ) {
    for (uint16_t i = 0; i < WIDTH; i++) {
      if (i % 6U == 0U) {
        byte target_floor = random8(PADDING + 1, HEIGHT - 1);
        if (target_floor % 2U) target_floor++;
        noise3d[0][i][0] = target_floor;
      }
    }
  }
  hue++;
  step++;
}

// ============== Avrora ==============
void Avrora() {
  const byte PADDING = HEIGHT * 0.25;
  const float BR_INTERWAL = WIDTH / HEIGHT;
  if (loadingFlag) {
#if defined(USE_RANDOM_SETS_IN_APP) || defined(RANDOM_SETTINGS_IN_CYCLE_MODE)
    if (selectedSettings) {
      setModeSettings(50, random8(2, 254U));
    }
#endif
    loadingFlag = false;
    deltaValue = 0;
    hue = 0;
    FastLED.clear();
  }
  byte step1 = map8(modes[currentMode].Speed, 10U, 60U);
  uint16_t ms = millis();
  double freq = 3000;
  float mn = 255.0 / 13.8;
  const byte fade = 30;
  fadeToBlackBy(leds, NUM_LEDS, fade);
  for (uint16_t y = 0; y < HEIGHT; y++) {
    uint32_t yy = y * 256;
    uint32_t x1 = beatsin16(step1, WIDTH, (HEIGHT - 1) * 256, WIDTH, y * freq + 32768) / 1.5;
    byte cur_color = ms / 29 + y * 256 / HEIGHT;
    CRGB color = CHSV(cur_color, 255, 255 - y * HEIGHT / 8);
    byte br = constrain(255 - y * HEIGHT / 5, 0, 200);
    CRGB color2 = CHSV(cur_color - 32, 255 - y * HEIGHT / 4, br);
    wu_pixel( x1 + hue + PADDING * hue / 2, yy, &color);
    wu_pixel(((WIDTH - 1) * 256 - (x1 + hue)), yy - PADDING * hue, &color2);
  }
  step++;
  if (step % 64) {
    if (deltaValue == 1) {
      hue++;
      if (hue >= 255) { deltaValue = 0; }
    } else {
      hue--;
      if (hue < 1) { deltaValue = 1; }
    }
  }
}

// ============== RainbowSpot ==============
void RainbowSpot() {
  const uint8_t STEP = 255 / CENTER_X_MINOR;
  float distance;
  if (loadingFlag) {
#if defined(USE_RANDOM_SETS_IN_APP) || defined(RANDOM_SETTINGS_IN_CYCLE_MODE)
    if (selectedSettings) {
      setModeSettings(random8(100), random8(2, 254U));
    }
#endif
    loadingFlag = false;
    deltaValue = modes[currentMode].Scale;
    hue = 96;
    emitterY = 0;
    FastLED.clear();
  }
  float radius = abs(128 - step) / 127.0 * max(CENTER_X_MINOR, CENTER_Y_MINOR);
  for (uint8_t x = 0; x < WIDTH; x++) {
    for (uint8_t y = 0; y < HEIGHT; y++) {
      distance = sqrt(pow(x - CENTER_X_MINOR - 1, 2) + pow(y - CENTER_Y_MINOR - emitterY, 2));
      hue = step + distance * radius;
      deltaHue = 200 - STEP * distance * 0.25;
      if (distance < radius) {
        if (modes[currentMode].Scale > 50) {
          if (x % 2 & y % 2) { drawPixelXYF(x, y - CENTER_Y_MINOR / 2 + emitterY, CHSV(hue, 255, 64)); }
          else { leds[XY(x, y)] = CHSV(hue + 32, 255 - distance, deltaHue); }
        } else { leds[XY(x, y)] = CHSV(hue, 255 - distance, 255); }
      } else {
        if (modes[currentMode].Scale > 75) { leds[XY(x, y)] = CHSV(hue + 96, 255, deltaHue); }
        else { leds[XY(x, y)] = CHSV(hue, 255, deltaHue); }
      }
    }
  }
  if (modes[currentMode].Scale > 50) {
    if (emitterY > pcnt) { emitterY -= 0.25; }
    else {
      if (emitterY < pcnt) { emitterY += 0.25; }
      else { pcnt = random8(CENTER_Y_MINOR); }
    }
  } else { emitterY = 0; }
  blurScreen(48);
  step++;
}

// ============== Fountain ==============
void Fountain() {
  uint8_t const gamma[6] = {0, 96, 128, 160, 240, 112};
  const byte PADDING = roundf((float)HEIGHT / 8.0F);
  byte br;
  if (loadingFlag) {
#if defined(USE_RANDOM_SETS_IN_APP) || defined(RANDOM_SETTINGS_IN_CYCLE_MODE)
    if (selectedSettings) {
      setModeSettings(random8(100), random8(2, 254U));
    }
#endif
    loadingFlag = false;
    deltaValue = modes[currentMode].Scale / 20;
    emitterY = 0;
    FastLED.clear();
  }
  float radius = abs(128 - step) / 127.0 * CENTER_Y_MINOR;
  for (uint8_t y = 0; y < HEIGHT; y++) {
    for (uint8_t x = 0; x < WIDTH; x++) {
      if (x % 2 == 0) {
        br = constrain(255 / (emitterY + 1) * y, 48, 255);
        if ((x % 4) == 0) {
          hue = gamma[deltaValue];
          if (y == byte(emitterY - radius) + random8(1, 4)) {
            if (step % 2 == 0) { drawPixelXYF(x, y + 0.5, CHSV(hue, 200, 255)); }
            else { drawPixelXY(x, y, CHSV(hue, 200, 255)); }
          } else { drawPixelXY(x, y, CHSV(hue, 255, (y > emitterY - radius / 2) ? 0 : br)); }
        } else {
          hue = gamma[deltaValue + 1];
          if (y == byte(emitterY * 0.70 + radius + random8(3))) { drawPixelXYF(x, y - 0.5, CHSV(hue - radius, 160, 255)); }
          else {
            byte delta = emitterY * 0.70 + radius;
            drawPixelXY(x, y, CHSV(hue - radius, 255,  ( y > delta) ? 0 : br));
          }
        }
      } else {
        if (pcnt > PADDING + 2) drawPixelXY(x, y, CRGB::Black);
      }
    }
  }
  if ((emitterY <= PADDING * 2) | (emitterY > HEIGHT - PADDING - 1)) blurScreen(32);
  if (emitterY > pcnt) {
    emitterY -= 0.5;
    if (abs(pcnt - emitterY ) < PADDING) { if (emitterY > pcnt) emitterY -= 0.5; }
  } else {
    if (emitterY < pcnt) { emitterY += 3; }
    else { pcnt = random8(2, HEIGHT - PADDING - 1); }
  }
  step++;
}

// ============== RainbowRings ==============
float codeEff(double t, double i, double x, double y) {
  hue = 255U; hue2 = 0U;
  return sin16((t - sqrt3((x - CENTER_X_MAJOR) * (x - CENTER_X_MAJOR) + (y - CENTER_Y_MAJOR) * (y - CENTER_Y_MAJOR))) * 8192.0) / 32767.0;
}
void drawFrame(double t, double x, double y) {
  static uint32_t t_count;
  static byte scaleXY = 8;
  double i = (y * WIDTH) + x;
  double frame = constrain(codeEff(t, i, x, y), -1, 1) * 255;
  uint16_t tt = floor(i);
  byte xx;
  byte yy;
  byte angle;
  byte radius;
  if (frame > 0) {
    if (modes[currentMode].Scale > 70) {
      if (modes[currentMode].Scale > 90) { drawPixelXY(x, y, CRGB(frame / 4, frame / 2, frame / 2)); }
      else { drawPixelXY(x, y, CRGB(frame / 2, frame / 2, frame / 4)); }
    } else { drawPixelXY(x, y, CRGB::Black); }
  } else {
    if (frame < 0) {
      switch (deltaHue2) {
        case 0: hue = step + y * x; break;
        case 1: hue = 64 + (y + x) * abs(128 - step) / CENTER_Y_MAJOR; break;
        case 2: hue = y * x + abs(y - CENTER_Y_MAJOR) * 4; break;
        case 3:
          xx = (byte)x; yy = (byte)y;
          angle = noise3d[0][xx][yy];
          radius = noise3d[1][xx][yy];
          if ((xx == 0) & (yy == 0))  t_count += 8;
          hue = (angle * scaleXY) + (radius * scaleXY) + t_count;
          break;
        default: hue = step + y * x; break;
      }
      drawPixelXY(x, y, CHSV( hue, frame * -1, frame * -1));
    } else { drawPixelXY(x, y, CRGB::Black); }
  }
}
void RainbowRings() {
  if (loadingFlag) {
#if defined(USE_RANDOM_SETS_IN_APP) || defined(RANDOM_SETTINGS_IN_CYCLE_MODE)
    if (selectedSettings) {
      setModeSettings(random8(100U), random8(255U));
    }
#endif
    loadingFlag = false;
    deltaHue = 0;
    FPSdelay = 1;
    deltaHue2 = modes[currentMode].Scale / 22;
    hue = 255U; hue2 = 0U;
    for (int8_t x = -CENTER_X_MAJOR; x < CENTER_X_MAJOR; x++) {
      for (int8_t y = CENTER_X_MAJOR; y < HEIGHT; y++) {
        noise3d[0][x + CENTER_X_MAJOR][y] = 128 * (atan2(y, x) / PI);
        noise3d[1][x + CENTER_X_MAJOR][y] = hypot(x, y);
      }
    }
  }
  unsigned long milli = millis();
  double t = milli / 1000.0;
  for ( double x = 0; x < WIDTH; x++) {
    for (double y = 0; y < HEIGHT; y++) {
      drawFrame(t, x, y);
    }
  }
  step++;
}

// ============== EffectStars ==============
void drawStar(float xlocl, float ylocl, float biggy, float little, int16_t points, float dangle, uint8_t koler) {
  float radius2 = 255.0 / points;
  for (int i = 0; i < points; i++) {
    DrawLine(xlocl + ((little * (sin8(i * radius2 + radius2 / 2 - dangle) - 128.0)) / 128), ylocl + ((little * (cos8(i * radius2 + radius2 / 2 - dangle) - 128.0)) / 128), xlocl + ((biggy * (sin8(i * radius2 - dangle) - 128.0)) / 128), ylocl + ((biggy * (cos8(i * radius2 - dangle) - 128.0)) / 128), ColorFromPalette(*curPalette, koler));
    DrawLine(xlocl + ((little * (sin8(i * radius2 - radius2 / 2 - dangle) - 128.0)) / 128), ylocl + ((little * (cos8(i * radius2 - radius2 / 2 - dangle) - 128.0)) / 128), xlocl + ((biggy * (sin8(i * radius2 - dangle) - 128.0)) / 128), ylocl + ((biggy * (cos8(i * radius2 - dangle) - 128.0)) / 128), ColorFromPalette(*curPalette, koler));
  }
}
void EffectStars() {
#define STARS_NUM (8U)
#define STAR_BLENDER (128U)
#define CENTER_DRIFT_SPEED (6U)
  static uint8_t spd;
  static uint8_t points[STARS_NUM];
  static float color[STARS_NUM] ;
  static int delay_arr[STARS_NUM];
  static float counter;
  static float driftx;
  static float  drifty;
  static float cangle;
  static float  sangle;
  static uint8_t stars_count;
  static uint8_t blur;
  if (loadingFlag) {
#if defined(USE_RANDOM_SETS_IN_APP) || defined(RANDOM_SETTINGS_IN_CYCLE_MODE)
    if (selectedSettings) {
      setModeSettings(random8(100U), random8(80U, 255U));
    }
#endif
    loadingFlag = false;
    counter = 0.0;
    driftx = (float)WIDTH / 2.0;
    drifty = (float)HEIGHT / 2.0;
    cangle = (float)(sin8(random8(25, 220)) - 128.0f) / 128.0f;
    sangle = (float)(sin8(random8(25, 220)) - 128.0f) / 128.0f;
    spd = modes[currentMode].Speed;
    blur = modes[currentMode].Scale / 2;
    stars_count = WIDTH / 2U;
    if (stars_count > STARS_NUM) stars_count = STARS_NUM;
    for (uint8_t num = 0; num < stars_count; num++) {
      points[num] = map(modes[currentMode].Scale, 1, 255, 3U, 7U);
      delay_arr[num] = spd / 5 + (num << 2) + 2U;
      color[num] = random8();
    }
  }
  fadeToBlackBy(leds, NUM_LEDS, 165);
  float speedFactor = ((float)spd / 380.0 + 0.05);
  counter += speedFactor;
  if (driftx > (WIDTH - spirocenterX / 2U)) cangle = 0 - fabs(cangle);
  if (driftx < spirocenterX / 2U) cangle = fabs(cangle);
  if ((uint16_t)counter % CENTER_DRIFT_SPEED == 0) driftx = driftx + (cangle * speedFactor);
  if (drifty > ( HEIGHT - spirocenterY / 2U)) sangle = 0 - fabs(sangle);
  if (drifty < spirocenterY / 2U) sangle = fabs(sangle);
  if ((uint16_t)counter % CENTER_DRIFT_SPEED == 0) drifty = drifty + (sangle * speedFactor);
  for (uint8_t num = 0; num < stars_count; num++) {
    if (counter >= delay_arr[num]) {
      if (counter - delay_arr[num] <= WIDTH + 5) {
        drawStar(driftx, drifty, 2 * (counter - delay_arr[num]), (counter - delay_arr[num]), points[num], STAR_BLENDER + color[num], color[num]);
        color[num] += speedFactor;
      } else {
        delay_arr[num] = counter + (stars_count << 1) + 1U;
      }
    }
  }
  blur2d(leds, WIDTH, HEIGHT, blur);
}

// ============== Spindle ==============
void Spindle() {
  static bool dark;
  if (loadingFlag) {
#if defined(USE_RANDOM_SETS_IN_APP) || defined(RANDOM_SETTINGS_IN_CYCLE_MODE)
    if (selectedSettings) {
      setModeSettings(random8(1U, 100U), random8(100U, 255U));
    }
#endif
    loadingFlag = false;
    hue = random8(8) * 32;
    hue2 = 255U;
    dark = modes[currentMode].Scale < 76U;
  }
  if  (modes[currentMode].Scale < 81) { blurScreen(128U); }
  else if  (modes[currentMode].Scale < 86) { blurScreen(96U); }
  else if  (modes[currentMode].Scale < 91) { blurScreen(64U); }
  else if  (modes[currentMode].Scale < 96) { blurScreen(32U); }
  for (uint8_t y = 0U ; y < HEIGHT; y++) {
    for (uint8_t x = 0U ; x < WIDTH - 1; x++) {
      hue2--;
      if (dark) {
        drawPixelXY(WIDTH - 1, y, CHSV(hue, 255, hue2));
      } else {
        drawPixelXY(WIDTH - 1, y, CHSV(hue, 64 + hue2 / 2, 255 - hue2 / 4));
      }
      drawPixelXY(x, y,  getPixColorXY(x + 1,  y));
    }
  }
  if (modes[currentMode].Scale < 56) { return; }
  if (modes[currentMode].Scale < 61) { hue += 1; }
  else if (modes[currentMode].Scale < 66) { hue += 2; }
  else if (modes[currentMode].Scale < 71) { hue += 3; }
  else if (modes[currentMode].Scale < 76) { hue += 4; }
  else { hue += 3; }
}

// ============== Swirl ==============
void Swirl() {
  if (modes[currentMode].Scale > 50) Spindle();
  else {
    uint8_t divider = 0;
    uint8_t lastHue = 0;
    static const uint32_t colors[5][6] PROGMEM = {
      {CRGB::Blue, CRGB::DarkRed, CRGB::Aqua, CRGB::Magenta, CRGB::Gold, CRGB::Green },
      {CRGB::Yellow, CRGB::LemonChiffon, CRGB::LightYellow, CRGB::Gold, CRGB::Chocolate, CRGB::Goldenrod},
      {CRGB::Green, CRGB::DarkGreen, CRGB::LawnGreen, CRGB::SpringGreen, CRGB::Cyan, CRGB::Black },
      {CRGB::Blue, CRGB::DarkBlue, CRGB::MidnightBlue, CRGB::MediumSeaGreen, CRGB::MediumBlue, CRGB:: DeepSkyBlue },
      {CRGB::Magenta, CRGB::Red, CRGB::DarkMagenta, CRGB::IndianRed, CRGB::Gold, CRGB::MediumVioletRed }
    };
    uint32_t color;
    if (loadingFlag) {
#if defined(USE_RANDOM_SETS_IN_APP) || defined(RANDOM_SETTINGS_IN_CYCLE_MODE)
      if (selectedSettings) {
        setModeSettings(50U + random8(190U), 250U);
      }
#endif
      loadingFlag = false;
      FastLED.clear();
      deltaValue = 255U - modes[currentMode].Speed + 1U;
      step = deltaValue;
      deltaHue2 = 0U;
      deltaHue = 0U;
      hue2 = 0U;
    }
    if (step >= deltaValue) { step = 0U; }
    divider = floor((modes[currentMode].Scale - 1) / 20);
    color = colors[divider][hue];
    drawPixelXY(hue2, deltaHue2, color);
    hue2++;
    if (custom_eff == 1) {
      deltaHue2++;
    } else {
      if (hue2 % 2 == 0) { deltaHue2++; }
    }
    if  (hue2 > WIDTH) { hue2 = 0U; }
    if (deltaHue2 >= HEIGHT) {
      deltaHue2 = 0U;
      hue2 = random8(WIDTH - 2);
      hue = random8(6);
      if (lastHue == hue) {
        hue = hue + 1;
        if (hue >= 6) { hue = 0; }
      }
      lastHue = hue;
    }
    blurScreen(4U + random8(8));
    step++;
  }
}

// ============== Arrows ==============
int8_t arrow_x[4], arrow_y[4], stop_x[4], stop_y[4];
uint8_t arrow_direction;
uint8_t arrow_mode, arrow_mode_orig;
bool arrow_complete, arrow_change_mode;
uint8_t arrow_hue[4];
uint8_t arrow_play_mode_count[6];
uint8_t arrow_play_mode_count_orig[6];

void arrowSetup_mode1() {
  if ((arrow_direction & 0x01) > 0) {
    arrow_hue[0] = random8();
    arrow_x[0] = 0;
    arrow_y[0] = HEIGHT / 2;
    stop_x [0] = WIDTH + 7;
    stop_y [0] = 0;
  }
  if ((arrow_direction & 0x02) > 0) {
    arrow_hue[1] = random8();
    arrow_y[1] = 0;
    arrow_x[1] = WIDTH / 2;
    stop_y [1] = HEIGHT + 7;
    stop_x [1] = 0;
  }
  if ((arrow_direction & 0x04) > 0) {
    arrow_hue[2] = random8();
    arrow_x[2] = WIDTH - 1;
    arrow_y[2] = HEIGHT / 2;
    stop_x [2] = -7;
    stop_y [2] = 0;
  }
  if ((arrow_direction & 0x08) > 0) {
    arrow_hue[3] = random8();
    arrow_y[3] = HEIGHT - 1;
    arrow_x[3] = WIDTH / 2;
    stop_y [3] = -7;
    stop_x [3] = 0;
  }
}

void arrowSetup_mode2() {
  if ((arrow_direction & 0x01) > 0) {
    arrow_hue[0] = random8();
    arrow_x[0] = 0;
    arrow_y[0] = HEIGHT / 2;
    stop_x [0] = WIDTH / 2 - 1;
    stop_y [0] = 0;
  }
  if ((arrow_direction & 0x02) > 0) {
    arrow_hue[1] = random8();
    arrow_y[1] = 0;
    arrow_x[1] = WIDTH / 2;
    stop_y [1] = HEIGHT / 2 - 1;
    stop_x [1] = 0;
  }
  if ((arrow_direction & 0x04) > 0) {
    arrow_hue[2] = random8();
    arrow_x[2] = WIDTH - 1;
    arrow_y[2] = HEIGHT / 2;
    stop_x [2] = WIDTH / 2;
    stop_y [2] = 0;
  }
  if ((arrow_direction & 0x08) > 0) {
    arrow_hue[3] = random8();
    arrow_y[3] = HEIGHT - 1;
    arrow_x[3] = WIDTH / 2;
    stop_y [3] = HEIGHT / 2;
    stop_x [3] = 0;
  }
}

void arrowSetup_mode4() {
  if ((arrow_direction & 0x01) > 0) {
    arrow_hue[0] = random8();
    arrow_x[0] = 0;
    arrow_y[0] = (HEIGHT / 3) * 2;
    stop_x [0] = WIDTH + 7;
    stop_y [0] = 0;
  }
  if ((arrow_direction & 0x02) > 0) {
    arrow_hue[1] = random8();
    arrow_y[1] = 0;
    arrow_x[1] = (WIDTH / 3) * 2;
    stop_y [1] = HEIGHT + 7;
    stop_x [1] = 0;
  }
  if ((arrow_direction & 0x04) > 0) {
    arrow_hue[2] = random8();
    arrow_x[2] = WIDTH - 1;
    arrow_y[2] = HEIGHT / 3;
    stop_x [2] = -7;
    stop_y [2] = 0;
  }
  if ((arrow_direction & 0x08) > 0) {
    arrow_hue[3] = random8();
    arrow_y[3] = HEIGHT - 1;
    arrow_x[3] = WIDTH / 3;
    stop_y [3] = -7;
    stop_x [3] = 0;
  }
}

void arrowSetupForMode(uint8_t mode, bool change) {
  switch (mode) {
    case 1:
      if (change) arrow_direction = 1;
      arrowSetup_mode1();
      break;
    case 2:
      if (change) arrow_direction = 5;
      arrowSetup_mode2();
      break;
    case 3:
      if (change) arrow_direction = 15;
      arrowSetup_mode2();
      break;
    case 4:
      if (change) arrow_direction = 5;
      arrowSetup_mode4();
      break;
    case 5:
      if (change) arrow_direction = 15;
      arrowSetup_mode4();
      break;
  }
}

void arrowsRoutine() {
  if (loadingFlag) {
    loadingFlag = false;
    FastLED.clear();
    arrow_complete = false;
    arrow_mode = (arrow_mode_orig == 0 || arrow_mode_orig > 5) ? random8(1,5) : arrow_mode_orig;
    arrow_play_mode_count_orig[0] = 0;
    arrow_play_mode_count_orig[1] = 4;
    arrow_play_mode_count_orig[2] = 4;
    arrow_play_mode_count_orig[3] = 4;
    arrow_play_mode_count_orig[4] = 4;
    arrow_play_mode_count_orig[5] = 4;
    for (uint8_t i=0; i<6; i++) {
      arrow_play_mode_count[i] = arrow_play_mode_count_orig[i];
    }
    arrowSetupForMode(arrow_mode, true);
  }
  dimAll(160);
  CHSV color;
  if ((arrow_direction & 0x01) > 0) {
    color = CHSV(arrow_hue[0], 255, modes[currentMode].Brightness);
    for (int8_t x = 0; x <= 4; x++) {
      for (int8_t y = 0; y <= x; y++) {
        if (arrow_x[0] - x >= 0 && arrow_x[0] - x <= stop_x[0]) {
          CHSV clr = (x < 4 || (x == 4 && y < 2)) ? color : CHSV(0,0,0);
          drawPixelXY(arrow_x[0] - x, arrow_y[0] - y, clr);
          drawPixelXY(arrow_x[0] - x, arrow_y[0] + y, clr);
        }
      }
    }
    arrow_x[0]++;
  }
  if ((arrow_direction & 0x02) > 0) {
    color = CHSV(arrow_hue[1], 255, modes[currentMode].Brightness);
    for (int8_t y = 0; y <= 4; y++) {
      for (int8_t x = 0; x <= y; x++) {
        if (arrow_y[1] - y >= 0 && arrow_y[1] - y <= stop_y[1]) {
          CHSV clr = (y < 4 || (y == 4 && x < 2)) ? color : CHSV(0,0,0);
          drawPixelXY(arrow_x[1] - x, arrow_y[1] - y, clr);
          drawPixelXY(arrow_x[1] + x, arrow_y[1] - y, clr);
        }
      }
    }
    arrow_y[1]++;
  }
  if ((arrow_direction & 0x04) > 0) {
    color = CHSV(arrow_hue[2], 255, modes[currentMode].Brightness);
    for (int8_t x = 0; x <= 4; x++) {
      for (int8_t y = 0; y <= x; y++) {
        if (arrow_x[2] + x >= stop_x[2] && arrow_x[2] + x < WIDTH) {
          CHSV clr = (x < 4 || (x == 4 && y < 2)) ? color : CHSV(0,0,0);
          drawPixelXY(arrow_x[2] + x, arrow_y[2] - y, clr);
          drawPixelXY(arrow_x[2] + x, arrow_y[2] + y, clr);
        }
      }
    }
    arrow_x[2]--;
  }
  if ((arrow_direction & 0x08) > 0) {
    color = CHSV(arrow_hue[3], 255, modes[currentMode].Brightness);
    for (int8_t y = 0; y <= 4; y++) {
      for (int8_t x = 0; x <= y; x++) {
        if (arrow_y[3] + y >= stop_y[3] && arrow_y[3] + y < HEIGHT) {
          CHSV clr = (y < 4 || (y == 4 && x < 2)) ? color : CHSV(0,0,0);
          drawPixelXY(arrow_x[3] - x, arrow_y[3] + y, clr);
          drawPixelXY(arrow_x[3] + x, arrow_y[3] + y, clr);
        }
      }
    }
    arrow_y[3]--;
  }
  switch (arrow_mode) {
    case 1:
      arrow_complete = false;
      switch (arrow_direction) {
        case 1: arrow_complete = arrow_x[0] > stop_x[0]; break;
        case 2: arrow_complete = arrow_y[1] > stop_y[1]; break;
        case 4: arrow_complete = arrow_x[2] < stop_x[2]; break;
        case 8: arrow_complete = arrow_y[3] < stop_y[3]; break;
      }
      arrow_change_mode = false;
      if (arrow_complete) {
        arrow_direction = (arrow_direction << 1) & 0x0F;
        if (arrow_direction == 0) arrow_direction = 1;
        if (arrow_mode_orig == 0) {
          arrow_play_mode_count[1]--;
          if (arrow_play_mode_count[1] == 0) {
            arrow_play_mode_count[1] = arrow_play_mode_count_orig[1];
            arrow_mode = random8(1,5);
            arrow_change_mode = true;
          }
        }
        arrowSetupForMode(arrow_mode, arrow_change_mode);
      }
      break;
    case 2:
      arrow_complete = false;
      switch (arrow_direction) {
        case 5: arrow_complete = arrow_x[0] > stop_x[0]; break;
        case 10: arrow_complete = arrow_y[1] > stop_y[1]; break;
      }
      arrow_change_mode = false;
      if (arrow_complete) {
        arrow_direction = arrow_direction == 5 ? 10 : 5;
        if (arrow_mode_orig == 0) {
          arrow_play_mode_count[2]--;
          if (arrow_play_mode_count[2] == 0) {
            arrow_play_mode_count[2] = arrow_play_mode_count_orig[2];
            arrow_mode = random8(1,5);
            arrow_change_mode = true;
          }
        }
        arrowSetupForMode(arrow_mode, arrow_change_mode);
      }
      break;
    case 3:
      if (WIDTH >= HEIGHT)
        arrow_complete = arrow_x[0] > stop_x[0];
      else
        arrow_complete = arrow_y[1] > stop_y[1];
      arrow_change_mode = false;
      if (arrow_complete) {
        if (arrow_mode_orig == 0) {
          arrow_play_mode_count[3]--;
          if (arrow_play_mode_count[3] == 0) {
            arrow_play_mode_count[3] = arrow_play_mode_count_orig[3];
            arrow_mode = random8(1,5);
            arrow_change_mode = true;
          }
        }
        arrowSetupForMode(arrow_mode, arrow_change_mode);
      }
      break;
    case 4:
      switch (arrow_direction) {
        case 5: arrow_complete = arrow_x[0] > stop_x[0]; break;
        case 10: arrow_complete = arrow_y[1] > stop_y[1]; break;
      }
      arrow_change_mode = false;
      if (arrow_complete) {
        arrow_direction = arrow_direction == 5 ? 10 : 5;
        if (arrow_mode_orig == 0) {
          arrow_play_mode_count[4]--;
          if (arrow_play_mode_count[4] == 0) {
            arrow_play_mode_count[4] = arrow_play_mode_count_orig[4];
            arrow_mode = random8(1,5);
            arrow_change_mode = true;
          }
        }
        arrowSetupForMode(arrow_mode, arrow_change_mode);
      }
      break;
    case 5:
      if (WIDTH >= HEIGHT)
        arrow_complete = arrow_x[0] > stop_x[0];
      else
        arrow_complete = arrow_y[1] > stop_y[1];
      arrow_change_mode = false;
      if (arrow_complete) {
        if (arrow_mode_orig == 0) {
          arrow_play_mode_count[5]--;
          if (arrow_play_mode_count[5] == 0) {
            arrow_play_mode_count[5] = arrow_play_mode_count_orig[5];
            arrow_mode = random8(1,5);
            arrow_change_mode = true;
          }
        }
        arrowSetupForMode(arrow_mode, arrow_change_mode);
      }
      break;
  }
}

