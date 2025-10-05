#include <Arduino.h>
#include <PxMatrix.h>
#include <RTClib.h>
#include "Clock_1.h"

#define P_LAT 26
#define P_A 19
#define P_B 23
#define P_OE 16

hw_timer_t *timer = NULL;
portMUX_TYPE timerMux = portMUX_INITIALIZER_UNLOCKED;

PxMATRIX display(32, 16, P_LAT, P_OE, P_A, P_B);
RTC_DS3231 rtc;

// Colors
uint16_t myGreen = display.color565(0, 255, 0);
uint16_t myRed = display.color565(255, 0, 0);
uint16_t myBlack = display.color565(0, 0, 0);


void IRAM_ATTR display_updater()
{
  portENTER_CRITICAL_ISR(&timerMux);
  display.display(60);
  portEXIT_CRITICAL_ISR(&timerMux);
}

void display_update_enable(bool is_enable)
{
  if (is_enable)
  {
    timer = timerBegin(0, 80, true);
    timerAttachInterrupt(timer, &display_updater, true);
    timerAlarmWrite(timer, 4000, true);
    timerAlarmEnable(timer);
  }
  else
  {
    timerDetachInterrupt(timer);
    timerAlarmDisable(timer);
  }
}
void setup()
{
  Serial.begin(115200);
  if (!rtc.begin()) {
    Serial.println("Couldn't find RTC");
    while (1);
  }
  if (rtc.lostPower()) {
    Serial.println("RTC lost power, setting time!");
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }
  display.begin(4);
  display.setScanPattern(ZAGZIG);
  display.clearDisplay();
  display.setBrightness(100);
  display_update_enable(true);
}

void loop()
{
  showClock_1();

}