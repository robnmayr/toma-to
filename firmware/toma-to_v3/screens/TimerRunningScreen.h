#ifndef TIMER_RUNNING_SCREEN_H
#define TIMER_RUNNING_SCREEN_H

#include "Screen.h"
#include "../managers/ScreenManager.h"
#include "../drawers/AvatarDrawer.h"
#include "../drawers/IconDrawer.h"

// Timer-Modi enum
enum TimerMode {
  TIMER_MODE_FOCUS,
  TIMER_MODE_BREAK
};

class TimerRunningScreen : public Screen {
private:
  ScreenManager* manager;
  
  // Timer-Konfiguration
  int totalMinutes = 25; // Fokuszeit in Minuten
  int pauseMinutes = 5;  // Pausenzeit in Minuten (wird berechnet)
  int totalIntervalle = 4; // Gesamtanzahl Intervalle
  
  // Timer-Zustand
  TimerMode currentMode = TIMER_MODE_FOCUS; // Aktueller Modus (Fokus/Pause)
  int currentIntervall = 0; // Aktuelles Intervall (0-basiert)
  unsigned long startTime = 0; // Startzeit in Millisekunden
  unsigned long pausedElapsedSeconds = 0; // Gespeicherte verstrichene Zeit bei Pause
  bool isRunning = true; // Timer läuft
  
  // UI-Zustand
  bool needsFullRefresh = true; // Vollständiges Display-Update nötig?
  bool showCancelDialog = false;
  int selectedDialogButton = 0; // 0 = Abbrechen, 1 = Bestätigen
  bool wasRunningBeforeDialog = false;
  
  // Weitere UI-Elemente
  AvatarType currentAvatar = AVATAR_HAPPY;

  // Private Hilfsfunktionen
  void switchToNextPhase(); // Wechsel zwischen Fokus und Pause
  int getCurrentPhaseDuration() const; // Dauer der aktuellen Phase in Sekunden
  bool isAllIntervalsComplete() const; // Prüft ob alle Intervalle abgeschlossen sind

public:
  TimerRunningScreen(ScreenManager* manager);
  virtual ~TimerRunningScreen() {}
  
  virtual void enter() override;
  virtual void exit() override;
  virtual void draw(GxEPD2_BW<GxEPD2_DRIVER_CLASS, GxEPD2_DRIVER_CLASS::HEIGHT>& display) override;
  virtual void onRotaryClockwise() override;
  virtual void onRotaryCounterClockwise() override;
  virtual void onButtonClick() override;
  virtual void onButtonDoubleClick() override;
  virtual void onButtonLongPress() override;
  virtual void update() override;

  // Dialog-Funktionen
  void drawCancelDialog(GxEPD2_BW<GxEPD2_DRIVER_CLASS, GxEPD2_DRIVER_CLASS::HEIGHT>& display);
  
  // Timer-Funktionen
  void setTotalMinutes(int minutes);
  void setIntervalle(int anzahl);
  void setCurrentIntervall(int current); // Für Kompatibilität beibehalten
  
  // Neue Timer-Konfiguration
  void setupTimer(int fokusMinuten, int intervalle);
};

#endif // TIMER_RUNNING_SCREEN_H