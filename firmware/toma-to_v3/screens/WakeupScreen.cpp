#include "WakeupScreen.h"
#include "../config/config.h"

WakeupScreen::WakeupScreen(ScreenManager* manager) : manager(manager) {}

void WakeupScreen::enter() {
  // Zeit des Betretens speichern
  entryTime = millis();
  // manager->playSound(SOUND_AWAKE);
}

void WakeupScreen::exit() {}

void WakeupScreen::draw(GxEPD2_BW<GxEPD2_DRIVER_CLASS, GxEPD2_DRIVER_CLASS::HEIGHT>& display) {
  display.setFullWindow();
  display.firstPage();
  do {
    display.fillScreen(GxEPD_WHITE);
    display.setTextColor(GxEPD_BLACK);
    display.setTextSize(3);

    // Avatar
    AvatarDrawer::drawAvatarAtBottom(display, currentAvatar);
  } while (display.nextPage());
}

void WakeupScreen::onRotaryClockwise() {}

void WakeupScreen::onRotaryCounterClockwise() {}

void WakeupScreen::onButtonClick() {}

void WakeupScreen::onButtonDoubleClick() {}

void WakeupScreen::onButtonLongPress() {}

void WakeupScreen::update() {
  // Nach der festgelegten Zeit automatisch zum Timer-Screen wechseln
  if (millis() - entryTime > displayDuration) {
    manager->switchToScreen(SCREEN_TIMER_SETTING);
  }
}