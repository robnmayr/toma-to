#ifndef TIMER_SCREEN_H
#define TIMER_SCREEN_H

#include "Screen.h"
#include "../managers/ScreenManager.h"
#include "../drawers/AvatarDrawer.h"
#include "../drawers/IconDrawer.h"

class TimerSettingScreen : public Screen {
private:
  ScreenManager* manager;
  int minutes = 25; // Standard für Pomodoro
  int intervalle = 4; // Standard 4 Intervalle (4x Fokus + 4x Pause)
  int currentSetting = 0; // 0 = Minuten, 1 = Intervalle
  bool needsFullRefresh = true;
  AvatarType currentAvatar = AVATAR_HAPPY;

public:
  TimerSettingScreen(ScreenManager* manager);
  virtual ~TimerSettingScreen() {}
  
  virtual void enter() override;
  virtual void exit() override;
  virtual void draw(GxEPD2_BW<GxEPD2_DRIVER_CLASS, GxEPD2_DRIVER_CLASS::HEIGHT>& display) override;
  virtual void onRotaryClockwise() override;
  virtual void onRotaryCounterClockwise() override;
  virtual void onButtonClick() override;
  virtual void onButtonDoubleClick();
  virtual void onButtonLongPress() override;
  virtual void update() override;
  void setAvatar(AvatarType type) {
    currentAvatar = type;
  }

  // Getter / Setter für eingestellte Zeit und Intervalle
  int getMinutes() const { return minutes; }
  void setMinutes(int newMinutes) { minutes = newMinutes; }
  int getIntervalle() const { return intervalle; }
  void setIntervalle(int newIntervalle) { intervalle = newIntervalle; }
};

#endif // TIMER_SCREEN_H