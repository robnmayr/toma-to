#ifndef SLEEP_SCREEN_H
#define SLEEP_SCREEN_H

#include "Screen.h"
#include "../managers/ScreenManager.h"
#include "../drawers/AvatarDrawer.h"

class SleepScreen : public Screen {
private:
  ScreenManager* manager;
  AvatarType currentAvatar = AVATAR_SLEEP;

public:
  SleepScreen(ScreenManager* manager);
  virtual ~SleepScreen() {}
  
  virtual void enter() override;
  virtual void exit() override;
  virtual void draw(GxEPD2_BW<GxEPD2_DRIVER_CLASS, GxEPD2_DRIVER_CLASS::HEIGHT>& display) override;
  virtual void onRotaryClockwise() override;
  virtual void onRotaryCounterClockwise() override;
  virtual void onButtonClick() override;
  virtual void onButtonDoubleClick() override;
  virtual void onButtonLongPress() override;
  virtual void update() override;
  void setAvatar(AvatarType type) {
    currentAvatar = type;
  }
};

#endif // SLEEP_SCREEN_H