#pragma once

#include <RTClib.h>
#include <PxMatrix.h>
#include "fonts/Font12x6.h"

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
    
    display.clearDisplay();
    display.setFont(&Font12x6);
    // 
    // display.setTextColor(myGreen);
    // display.setCursor(1, 8); // Adjust Y for your font
    // display.print("10");
    // display.setCursor(7, 8); // Adjust Y for your font
    // display.print("1");
    // display.setCursor(17, 8); // Adjust Y for your font
    // display.print("0");
    // display.setCursor(24, 8); // Adjust Y for your font
    // display.print("6");
    display.setTextColor(myGreen);
    display.setCursor(1, 12);
    display.print(HourStr);
    display.setTextColor(myGreen);
    display.setCursor(18, 12);
    display.print(MinStr);

    if (now.second() % 2 == 0)
    {
        display.setTextColor(myRed);
        display.print(":");
    }
    else
    {
        display.setTextColor(myBlack);
        display.print(":");
    }

}