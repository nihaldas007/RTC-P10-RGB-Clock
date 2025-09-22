#pragma once

#include <RTClib.h>
#include <PxMatrix.h>
#include "fonts/Font5x7.h"

extern PxMATRIX display;
extern uint16_t myGreen, myRed, myBlack;

extern RTC_DS3231 rtc;

inline void showClock_1()
{
    static int lastSec = -1;
    DateTime now = rtc.now();

    if (now.second() == lastSec)
        return;
    lastSec = now.second();

    // Format hour in 12-hour format
    int hour12 = now.hour() % 12;
    if (hour12 == 0)
        hour12 = 12;

    char HourStr[3];
    snprintf(HourStr, sizeof(HourStr), "%02d", hour12);
    char MinStr[3];
    snprintf(MinStr, sizeof(MinStr), "%02d", now.minute());

    display.setFont(&Font01);
    display.clearDisplay();
    display.setTextColor(myGreen);
    display.setCursor(0, 8); // Adjust Y for your font
    display.print("0");
    // display.setCursor(12, 8); // Adjust Y for your font
    // display.print("0");
    // display.setCursor(18, 8); // Adjust Y for your font
    // display.print("0");
    // display.setCursor(27, 8); // Adjust Y for your font
    // display.print("0");

    // if (now.second() % 2 == 0)
    // {
    //     display.setTextColor(myRed);
    //     display.print(":");
    // }
    // else
    // {
    //     display.setTextColor(myBlack);
    //     display.print(":");
    // }
    // display.setTextColor(myGreen);
    // display.print(MinStr);
}