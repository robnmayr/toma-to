#ifndef SCREEN_MANAGER_H
#define SCREEN_MANAGER_H

#include "../screens/Screen.h"
#include "../config/config.h"
#include "../assets/Icons.h"
#include <GxEPD2_BW.h>

// Forward-Deklaration für DFPlayer
class DFRobotDFPlayerMini;

class ScreenManager {
private:
  GxEPD2_BW<GxEPD2_DRIVER_CLASS, GxEPD2_DRIVER_CLASS::HEIGHT>* display;
  Screen* screens[SCREEN_COUNT];
  ScreenType currentScreen;
  bool needsRedraw;

  // Sleep-Management
  unsigned long lastActivityTime;
  bool sleepEnabled;

  // Sound und DFPlayer Management
  int volume = 5; // Lautstärke (0-9)
  bool dfPlayerInitialized = false;
  int savedTimerMinutes = 25;
  bool isPlayingSound = false;
  unsigned long soundStartTime = 0;

  // Batterie-Überwachung
  float batteryVoltage;
  uint32_t lastBatteryCheck;
  const uint32_t BATTERY_CHECK_INTERVAL = 10000;

public:
  ScreenManager(GxEPD2_BW<GxEPD2_DRIVER_CLASS, GxEPD2_DRIVER_CLASS::HEIGHT>* display);
  ~ScreenManager();

  void registerScreen(ScreenType type, Screen* screen);
  void switchToScreen(ScreenType type);
  void drawCurrentScreen();
  void updateCurrentScreen();
  
  // Event-Handler
  void onRotaryClockwise();
  void onRotaryCounterClockwise();
  void onButtonClick();
  void onButtonDoubleClick();
  void onButtonLongPress();

  // Sleep-Management
  void updateActivityTimer();
  void checkInactivity();
  void goToSleep();
  void wakeUp();

  void enableSleep(bool enable) { sleepEnabled = enable; }
  bool isSleepEnabled() const { return sleepEnabled; }
  unsigned long getLastActivityTime() const { return lastActivityTime; }

  // Sound / Data
  void initDFPlayer();
  void playSound(int soundNumber);
  void checkSoundStatus();
  void setVolume(int newVolume);
  int getVolume() const { return volume; }

  // Batterie-Überwachung
  void checkBattery();
  float getBatteryVoltage() const { return batteryVoltage; }
  IconType getBatteryIcon() const;
  
  // Getter und Setter
  ScreenType getCurrentScreenType() const { return currentScreen; }
  Screen* getScreenByType(ScreenType type) { 
    return (type < SCREEN_COUNT) ? screens[type] : nullptr; 
  }
  int getSavedTimerMinutes() const { return savedTimerMinutes; }
  void setSavedTimerMinutes(int minutes) { savedTimerMinutes = minutes; }
  bool isDFPlayerInitialized() const { return dfPlayerInitialized; }
  void setNeedsRedraw(bool value) { needsRedraw = value; }
};

#endif // SCREEN_MANAGER_H