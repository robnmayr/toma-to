#include "SleepScreen.h"
#include "../config/config.h"

SleepScreen::SleepScreen(ScreenManager* manager) : manager(manager) {}

void SleepScreen::enter() {
  // Wird aufgerufen, wenn zum Sleep Screen gewechselt wird
  manager->playSound(SOUND_ASLEEP);
}

void SleepScreen::exit() {
  manager->playSound(SOUND_AWAKE);
}

void SleepScreen::draw(GxEPD2_BW<GxEPD2_DRIVER_CLASS, GxEPD2_DRIVER_CLASS::HEIGHT>& display) {
  display.setFullWindow();
  display.firstPage();
  do {
    display.fillScreen(GxEPD_WHITE);
    display.setTextColor(GxEPD_BLACK);
    display.setTextSize(2);

    // Avatar 
    AvatarDrawer::drawAvatarAtBottom(display, currentAvatar);
    
  } while (display.nextPage());
}

void SleepScreen::onRotaryClockwise() {}

void SleepScreen::onRotaryCounterClockwise() {}

void SleepScreen::onButtonClick() {
  // Bei Knopfdruck wechseln wir zum Wakeup-Screen
  manager->wakeUp();
}

void SleepScreen::onButtonDoubleClick() {}

void SleepScreen::onButtonLongPress() {}

void SleepScreen::update() {}