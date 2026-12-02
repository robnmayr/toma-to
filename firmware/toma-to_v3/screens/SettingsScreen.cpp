#include "SettingsScreen.h"
#include "../config/config.h"
#include "../assets/fonts/TitleFont20pt7b.h"

SettingsScreen::SettingsScreen(ScreenManager* manager) : manager(manager) {
}

void SettingsScreen::enter() {
  // Beim Betreten des Settings-Screens die aktuelle Lautstärke übernehmen
  volume = manager->getVolume();
  tempTimer = manager->getSavedTimerMinutes();
  needsFullRefresh = true;

  // Sleep-Verhalten steuern: Aktivieren, wenn Timer nicht läuft
  manager->enableSleep(true);
}

void SettingsScreen::exit() {
  // Beim Verlassen die Lautstärke global speichern
  manager->setVolume(volume);
}

void SettingsScreen::draw(GxEPD2_BW<GxEPD2_DRIVER_CLASS, GxEPD2_DRIVER_CLASS::HEIGHT>& display) {
  if (needsFullRefresh) {
    display.setFullWindow();
    needsFullRefresh = false;
  } else {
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
    const char* title = "Lautstaerke einstellen";
    display.setCursor(2, 6);
    display.print(title);

    // UI-Line
    display.fillRect(2, 20, display.width() - 4, 2, GxEPD_BLACK);
    
    // Soundbar
    drawSoundbar(display);
    
  } while (display.nextPage());
}

void SettingsScreen::onRotaryClockwise() {
  // Lautstärke verringern (invertierte Richtung)
  volume--;
  if (volume < 0) volume = 0;
  
  // DFPlayer-Lautstärke aktualisieren
  manager->setVolume(volume);
  
  // Sound abspielen für Feedback
  // if (volume > 0) {
  //   manager->playSound(SOUND_CLICK);
  // }
}

void SettingsScreen::onRotaryCounterClockwise() {
  // Lautstärke erhöhen (invertierte Richtung)
  volume++;
  if (volume > MAX_VOLUME_LEVEL) volume = MAX_VOLUME_LEVEL;
  
  // DFPlayer-Lautstärke aktualisieren
  manager->setVolume(volume);
  
  // Sound abspielen für Feedback
  // if (volume > 0) {
  //   manager->playSound(SOUND_CLICK);
  // }
}

void SettingsScreen::onButtonClick() {
  // Zurück zum TimerSettingScreen
  manager->playSound(SOUND_CLICK);
  manager->switchToScreen(SCREEN_TIMER_SETTING);
}

void SettingsScreen::onButtonDoubleClick() {}

void SettingsScreen::onButtonLongPress() {}

void SettingsScreen::update() {}

void SettingsScreen::drawSoundbar(GxEPD2_BW<GxEPD2_DRIVER_CLASS, GxEPD2_DRIVER_CLASS::HEIGHT>& display) {
  // Lautsprecher-Icon basierend auf der Lautstärke zeichnen
  IconDrawer::drawSpeakerIcon(display, volume, MAX_VOLUME_LEVEL, 2, 49);

  // Lautstärkebalken zeichnen
  int barX = 33;
  int barY = 49;
  int barWidth = 139;
  int barHeight = 15;
  display.drawRect(barX, barY, barWidth, barHeight, GxEPD_BLACK);
  display.drawRect(barX, barY - 1, barWidth, 1, GxEPD_BLACK);
  display.drawRect(barX - 1, barY, 1, barHeight, GxEPD_BLACK);
  display.drawRect(barX, barY + barHeight, barWidth, 1, GxEPD_BLACK);
  display.drawRect(barX + barWidth, barY, 1, barHeight, GxEPD_BLACK);
  
  // Berechne den verfügbaren Innenraum für die Segmente
  int innerX = barX + 2; // 3px Abstand vom äußeren Rand (2px Rahmen + 1px Lücke)
  int innerY = barY + 2;

  // Gefüllten Teil in einzelne Balken mit 1px Abstand zeichnen
  int numSegments = MAX_VOLUME_LEVEL; // Anzahl der Segmente = maximale Lautstärke
  int segmentWidth = 14; // Breite jedes Segments, minus Abstand
  int segmentHeight = 11;
  int filledSegments = volume; // Anzahl der gefüllten Segmente

  // Zeichne die einzelnen Segmente
  for (int i = 0; i < numSegments; i++) {
    int segmentX = innerX + i * (segmentWidth + 1); // +1 für den Abstand zwischen Segmenten
    
    if (i < filledSegments) {
      // Gefülltes Segment
      display.fillRect(segmentX, innerY, segmentWidth, segmentHeight, GxEPD_BLACK);
    } else {
      // Leere Segmente mit Umriss zeichnen
      display.drawRect(segmentX + 1, innerY + 1, segmentWidth - 2, segmentHeight - 2, GxEPD_BLACK);
      display.drawRect(segmentX, innerY, segmentWidth, segmentHeight, GxEPD_BLACK);
    }
  }
}
