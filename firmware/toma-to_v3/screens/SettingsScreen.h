#ifndef SETTINGS_SCREEN_H
#define SETTINGS_SCREEN_H

#include "Screen.h"
#include "../managers/ScreenManager.h"
#include "../drawers/AvatarDrawer.h"
#include "../drawers/IconDrawer.h"

class SettingsScreen : public Screen {
private:
  ScreenManager* manager;
  int volume = 5; // Standard-Lautstärke (0-9)
  int tempTimer = 25; // Temporär gespeicherte Timer-Einstellung
  bool needsFullRefresh = true;
  AvatarType currentAvatar = AVATAR_HAPPY;

public:
  SettingsScreen(ScreenManager* manager);
  virtual ~SettingsScreen() {}
  
  virtual void enter() override;
  virtual void exit() override;
  virtual void draw(GxEPD2_BW<GxEPD2_DRIVER_CLASS, GxEPD2_DRIVER_CLASS::HEIGHT>& display) override;
  virtual void onRotaryClockwise() override;
  virtual void onRotaryCounterClockwise() override;
  virtual void onButtonClick() override;
  virtual void onButtonDoubleClick() override;
  virtual void onButtonLongPress() override;
  virtual void update() override;
  virtual void drawSoundbar(GxEPD2_BW<GxEPD2_DRIVER_CLASS, GxEPD2_DRIVER_CLASS::HEIGHT>& display);
};

#endif // SETTINGS_SCREEN_H