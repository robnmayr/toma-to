// #include <U8g2lib.h>
#include "TimerSettingScreen.h"
#include "../config/config.h"
#include "../assets/fonts/Bubble8pt7b.h"
#include "../assets/fonts/TitleFont20pt7b.h"

TimerSettingScreen::TimerSettingScreen(ScreenManager* manager) : manager(manager) {
}

void TimerSettingScreen::enter() {
  // Sleep-Verhalten steuern: Aktivieren, wenn Timer nicht läuft
  manager->enableSleep(true);

  // Gespeicherte Timer-Einstellungen laden
  PreferencesManager::loadTimerSettings(minutes, intervalle);

  // Vollständige Aktualisierung beim Betreten des Screens
  needsFullRefresh = true;
}

void TimerSettingScreen::exit() {
  // Wird aufgerufen, wenn der Timer-Screen verlassen wird
  // Timer-Einstellungen beim Verlassen speichern (Sicherheit)
  PreferencesManager::saveTimerSettings(minutes, intervalle);
}

void TimerSettingScreen::draw(GxEPD2_BW<GxEPD2_DRIVER_CLASS, GxEPD2_DRIVER_CLASS::HEIGHT>& display) {
  if (needsFullRefresh) {
    // Vollständige Aktualisierung bei Screenwechsel
    display.setFullWindow();
    needsFullRefresh = false;
  } else {
    // Teilweise Aktualisierung für Wertänderungen
    display.setPartialWindow(0, 0, display.width(), display.height());
  }

  display.firstPage();
  do {
    display.fillScreen(GxEPD_WHITE);
    display.setTextColor(GxEPD_BLACK);

    // Avatar 
    AvatarDrawer::drawAvatarAtBottom(display, currentAvatar);

    // Battery-Icon
    IconDrawer::drawIconInCorner(display, manager->getBatteryIcon(), 1, 2); // 1 = oben rechts

    // Screen-Title
    display.setFont(nullptr);
    display.setTextSize(1);
    const char* title = "Timer einstellen";
    display.setCursor(2, 6);
    display.print(title);

    // UI-Line
    display.fillRect(2, 20, display.width() - 4, 2, GxEPD_BLACK);

    // Hauptrechteck für Minuten und Intervalle bei (13, 27) mit Maßen 150x40 (5px höher)
    int mainRectX = 13;
    int mainRectY = 27; // 32 - 5 = 27
    int mainRectW = 150;
    int mainRectH = 40;
    
    // Rechteck zeichnen
    display.drawRect(mainRectX, mainRectY, mainRectW, mainRectH, GxEPD_BLACK);
    display.drawRect(mainRectX - 1, mainRectY - 1, mainRectW + 2, mainRectH + 2, GxEPD_BLACK); // doppelte Umrandung
    
    // Trennstrich bei (117, 30) mit Maßen 2x34 (5px höher)
    display.fillRect(117, 30, 2, 34, GxEPD_BLACK);
    
    // Minuten links vom Strich anzeigen
    display.setFont(nullptr); // Standard-Font verwenden
    display.setTextSize(3); // Größe 3 (eine Stufe größer)
    display.setTextColor(GxEPD_BLACK); // Immer schwarzer Text
    
    char minStr[8];
    sprintf(minStr, "%02d:00", minutes); // Format: 00:00
    
    int16_t tbx, tby; uint16_t tbw, tbh;
    display.getTextBounds(minStr, 0, 0, &tbx, &tby, &tbw, &tbh);
    int minX = mainRectX + (104 - tbw) / 2; // Zentriert in linker Hälfte
    int minY = mainRectY + 10;
    
    display.setCursor(minX, minY);
    display.print(minStr);
    
    // Unterstrich für Minuten wenn ausgewählt
    if (currentSetting == 0) {
      int underlineY = minY + 23; 
      int underlineX = minX;
      int underlineW = tbw - 3;
      display.fillRect(underlineX, underlineY, underlineW, 2, GxEPD_BLACK); // 2px dick
    }
    
    // Intervalle rechts vom Strich mit "x" davor
    char intStr[5];
    sprintf(intStr, "x%d", intervalle);
    
    display.getTextBounds(intStr, 0, 0, &tbx, &tby, &tbw, &tbh);
    int intX = 119 + (44 - tbw) / 2; // Zentriert in rechter Hälfte
    int intY = mainRectY + 10;
    
    display.setCursor(intX, intY);
    display.print(intStr);
    
    // Unterstrich für Intervalle wenn ausgewählt
    if (currentSetting == 1) {
      int underlineY = intY + 23; 
      int underlineX = intX;
      int underlineW = tbw;
      display.fillRect(underlineX, underlineY, underlineW, 2, GxEPD_BLACK); // 2px dick
    }
    
    // Pausenzeit-Rechteck bei (41, 67) mit Maßen 94x24 (5px höher)
    int pauseRectX = 41;
    int pauseRectY = 67;
    int pauseRectW = 94;
    int pauseRectH = 24;
    
    display.drawRect(pauseRectX, pauseRectY, pauseRectW, pauseRectH, GxEPD_BLACK);
    display.drawRect(pauseRectX - 1, pauseRectY - 1, pauseRectW + 2, pauseRectH + 2, GxEPD_BLACK);
    
    // Pausenzeit berechnen und anzeigen (kleinere Schrift)
    display.setTextSize(2); // Pausenzeit bleibt bei Größe 2
    int pauseMinutes = minutes / 5;
    char pauseStr[8];
    sprintf(pauseStr, "%02d:00", pauseMinutes); // Format: 00:00
    
    display.getTextBounds(pauseStr, 0, 0, &tbx, &tby, &tbw, &tbh);
    int pauseX = pauseRectX + (pauseRectW - tbw) / 2;
    int pauseY = pauseRectY + 5;
    display.setCursor(pauseX, pauseY);
    display.print(pauseStr);
    
  } while (display.nextPage());
}

void TimerSettingScreen::onRotaryClockwise() {
  if (currentSetting == 0) {
    // Fokuszeit verringern
    minutes -= 5;
    if (minutes < 5) minutes = 5; // Minimum 5 Minuten
  } else {
    // Intervalle verringern
    intervalle--;
    if (intervalle < 1) intervalle = 1; // Minimum 1 Intervall
  }
  PreferencesManager::saveTimerSettings(minutes, intervalle);
}

void TimerSettingScreen::onRotaryCounterClockwise() {
  if (currentSetting == 0) {
    // Fokuszeit erhöhen
    minutes += 5;
    if (minutes > 60) minutes = 60; // Maximum 60 Minuten
  } else {
    // Intervalle erhöhen
    intervalle++;
    if (intervalle > 8) intervalle = 8; // Maximum 8 Intervalle
  }
  PreferencesManager::saveTimerSettings(minutes, intervalle);
}

void TimerSettingScreen::onButtonClick() {
  // Timer starten, wechsel auch TimerRunningScreen
  manager->playSound(SOUND_SUCCESS);
  manager->switchToScreen(SCREEN_TIMER_RUNNING);
}

void TimerSettingScreen::onButtonDoubleClick() {
  // Doppelclick wechselt zwischen Minuten und Intervallen
  // manager->playSound(SOUND_CLICK);
  // currentSetting = (currentSetting + 1) % 2; // Wechsel zwischen 0 und 1
}

void TimerSettingScreen::onButtonLongPress() {
  // Wechsel zwischen Intervall- und Fokus-Einstellung
  manager->playSound(SOUND_CLICK);
  currentSetting = (currentSetting + 1) % 2;

  // Zum Settings-Screen (Lautstärke) wechseln
  // manager->playSound(SOUND_CLICK);
  // manager->switchToScreen(SCREEN_SETTINGS);
}

void TimerSettingScreen::update() {}