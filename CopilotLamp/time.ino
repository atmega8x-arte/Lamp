#ifdef USE_NTP

#define RESOLVE_INTERVAL      (15UL * 1000UL)                             // интервал проверки подключения к интернету в миллисекундах (15 секунд)
                                                                          // при старте ESP пытается получить точное время от сервера времени в интрнете
                                                                          // эта попытка длится RESOLVE_TIMEOUT
                                                                          // если при этом отсутствует подключение к интернету (но есть WiFi подключение),
                                                                          // модуль будет подвисать на RESOLVE_TIMEOUT каждое срабатывание таймера, т.е., 1,5 секунды
                                                                          // чтобы избежать этого, будем пытаться узнать состояние подключения 1 раз в RESOLVE_INTERVAL (15 секунд)
                                                                          // попытки будут продолжаться до первой успешной синхронизации времени
                                                                          // до этого момента функции, которым требуется точное время, работать не будут
                                                                          // интервал последующих синхронизаций времени определяён в NTP_INTERVAL (30-60 минут)
                                                                          // при ошибках повторной синхронизации уже установленное время сохраняется
#define RESOLVE_TIMEOUT       (1500UL)                                    // таймаут ожидания подключения к интернету в миллисекундах (1,5 секунды)
uint32_t lastResolveTryMoment = 0UL;
IPAddress ntpServerIp = {0, 0, 0, 0};

#endif

#if defined(USE_NTP) || defined(USE_MANUAL_TIME_SETTING) || defined(GET_TIME_FROM_PHONE)

void timeTick()
{
  {
    if (timeTimer.isReady())
    {
      #ifdef USE_NTP
if (espMode == 1U){      
      if (!timeSynched)
      {
        if (millis() - lastResolveTryMoment >= RESOLVE_INTERVAL || lastResolveTryMoment == 0)
        {
          resolveNtpServerAddress(ntpServerAddressResolved);              // пытаемся получить IP адрес сервера времени (тест интернет подключения) до тех пор, пока время не будет успешно синхронизировано
          lastResolveTryMoment = millis();
        }
        if (!ntpServerAddressResolved)
        {
          return;                                                         // без доступа к NTP пока не удаётся получить время
        }
      }

#ifdef PHONE_N_MANUAL_TIME_PRIORITY
if (stillUseNTP)// && ntpServerAddressResolved) хз, нужно ли это проверять. по-моему, resolveNtpServerAddress вообще никому не нужен и используется, как ping
#endif      
//    if (!timeSynched || millis() > ntpTimeLastSync + NTP_INTERVAL) // uint32_t ntpTimeLastSync
//    {// если прошло более NTP_INTERVAL, значит, можно попытаться получить время с сервера точного времени один разок
      if (timeClient.update()){
         #ifdef WARNING_IF_NO_TIME
           noTimeClear();
         #endif
         timeSynched = true;
         #if defined(USE_MANUAL_TIME_SETTING) || defined(GET_TIME_FROM_PHONE) // если ручное время тоже поддерживается, сохраняем туда реальное на случай отвалившегося NTP
           manualTimeShift = localTimeZone.toLocal(timeClient.getEpochTime()) - millis() / 1000UL;
         #endif
         #ifdef PHONE_N_MANUAL_TIME_PRIORITY
           stillUseNTP = false;
         #endif
      }
//    }//if (!timeSynched || millis() > ntpTimeLastSync + NTP_INTERVAL)
}
      #endif //USE_NTP
      
      if (!timeSynched)                                                   // время пока не синхронизировано
      {
        return;                                                           // время пока не синхронизировано
      }

      //time_t currentLocalTime = localTimeZone.toLocal(timeClient.getEpochTime());
      time_t currentLocalTime = getCurrentLocalTime();
      
      thisTime = hour(currentLocalTime) * 60 + minute(currentLocalTime);

      #ifdef PRINT_TIME
      #if (PRINT_TIME != 0U) 
      printTime(thisTime, false, ONflag);                                 // проверка текущего времени и его вывод (если заказан и если текущее время соответстует заказанному расписанию вывода)
      #endif
      #endif

    }
  }
}

#ifdef USE_NTP
void resolveNtpServerAddress(bool &ntpServerAddressResolved)              // функция проверки подключения к интернету
{
  if (ntpServerAddressResolved)
  {
    return;
  }

  //WiFi.hostByName(NTP_ADDRESS, ntpServerIp, RESOLVE_TIMEOUT);
  //if (ntpServerIp[0] <= 0)
  if (!WiFi.hostByName(NTP_ADDRESS, ntpServerIp, RESOLVE_TIMEOUT) || ntpServerIp[0] == 0 || ntpServerIp == IPAddress(255U, 255U, 255U, 255U))
  {
    #ifdef GENERAL_DEBUG
    if (ntpServerAddressResolved)
    {
      LOG.println(F("Подключение к интернету отсутствует"));
    }
    #endif

    ntpServerAddressResolved = false;
  }
  else
  {
    #ifdef GENERAL_DEBUG
    if (!ntpServerAddressResolved)
    {
      LOG.println(F("Подключение к интернету установлено"));
    }
    #endif

    ntpServerAddressResolved = true;
  }
}
#endif

void getFormattedTime(char *buf)
{
  //time_t currentLocalTime = localTimeZone.toLocal(timeClient.getEpochTime());
  time_t currentLocalTime = getCurrentLocalTime();
  sprintf_P(buf, PSTR("%02u:%02u:%02u"), hour(currentLocalTime), minute(currentLocalTime), second(currentLocalTime));
}

#endif

time_t getCurrentLocalTime()
{
  #if defined(USE_NTP) || defined(USE_MANUAL_TIME_SETTING) || defined(GET_TIME_FROM_PHONE)
    #if defined(USE_MANUAL_TIME_SETTING) || defined(GET_TIME_FROM_PHONE)
      static uint32_t milliscorrector;
    #endif

    if (timeSynched)
    {
      #if defined(USE_NTP) && defined(USE_MANUAL_TIME_SETTING) || defined(USE_NTP) && defined(GET_TIME_FROM_PHONE)
        if (milliscorrector > millis()
          #ifdef GET_TIME_FROM_PHONE
            && manualTimeShift + millis() / 1000UL < phoneTimeLastSync
          #endif
        ){
          manualTimeShift += 4294967; // защищаем время от переполнения millis()
          #ifdef GET_TIME_FROM_PHONE
            phoneTimeLastSync += 4294967; // а это, чтобы через 49 дней всё не заглючило
          #endif
        }
        milliscorrector = millis();
   
        if (ntpServerAddressResolved)
          return localTimeZone.toLocal(timeClient.getEpochTime());
        else    
          return millis() / 1000UL + manualTimeShift;
      #endif

      #if !defined(USE_NTP) && defined(USE_MANUAL_TIME_SETTING) || !defined(USE_NTP) && defined(GET_TIME_FROM_PHONE)
        if (milliscorrector > millis()
          #ifdef GET_TIME_FROM_PHONE
            && manualTimeShift + millis() / 1000UL < phoneTimeLastSync
          #endif
        ){
          manualTimeShift += 4294967; // защищаем время от переполнения millis()
          #ifdef GET_TIME_FROM_PHONE
            phoneTimeLastSync += 4294967; // а это, чтобы через 49 дней всё не заглючило
          #endif
        }
        milliscorrector = millis();
        return millis() / 1000UL + manualTimeShift;
      #endif

      #if defined(USE_NTP) && !defined(USE_MANUAL_TIME_SETTING) || defined(USE_NTP) && !defined(GET_TIME_FROM_PHONE)
        return localTimeZone.toLocal(timeClient.getEpochTime());
      #endif
    }
      else
  #endif
        return millis() / 1000UL;
}
