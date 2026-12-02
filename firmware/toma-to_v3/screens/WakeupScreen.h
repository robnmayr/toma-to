#ifndef WAKEUP_SCREEN_H
#define WAKEUP_SCREEN_H

#include "Screen.h"
#include "../managers/ScreenManager.h"
#include "../drawers/AvatarDrawer.h"

class WakeupScreen : public Screen {
private:
  ScreenManager* manager;
  unsigned long entryTime;
  const unsigned long displayDuration = 2000; 
  AvatarType currentAvatar = AVATAR_WAKEUP;

public:
  WakeupScreen(ScreenManager* manager);
  virtual ~WakeupScreen() {}
  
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

#endif // WAKEUP_SCREEN_H