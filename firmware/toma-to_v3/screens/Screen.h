#ifndef SCREEN_H
#define SCREEN_H

#include <GxEPD2_BW.h>
#include "../config/config.h"

class Screen {
public:
  virtual ~Screen() {}
  
  // Wird aufgerufen, wenn zu diesem Screen gewechselt wird
  virtual void enter() = 0;
  
  // Wird aufgerufen, wenn der Screen verlassen wird
  virtual void exit() = 0;
  
  // Rendering des Screens - jetzt direkt mit dem GxEPD2_BW Objekt
  virtual void draw(GxEPD2_BW<GxEPD2_DRIVER_CLASS, GxEPD2_DRIVER_CLASS::HEIGHT>& display) = 0;
  
  // Ereignishandler
  virtual void onRotaryClockwise() = 0;
  virtual void onRotaryCounterClockwise() = 0;
  virtual void onButtonClick() = 0;
  virtual void onButtonDoubleClick() = 0;
  virtual void onButtonLongPress() = 0;
  
  // Aktualisierung (falls nötig)
  virtual void update() = 0;
};

#endif // SCREEN_H