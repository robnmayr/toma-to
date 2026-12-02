// DisplayWrapper.h
#ifndef DISPLAY_WRAPPER_H
#define DISPLAY_WRAPPER_H

#include <GxEPD2_BW.h>

// Definieren des konkreten Display-Typs
using EPD_TYPE = GxEPD2_270_GDEY027T91;

class DisplayWrapper {
private:
  GxEPD2_BW<EPD_TYPE, 176>* display;

public:
  DisplayWrapper(GxEPD2_BW<EPD_TYPE, 176>* disp) : display(disp) {}

  // GxEPD2-spezifische Methoden
  void setFullWindow() { display->setFullWindow(); }
  void firstPage() { display->firstPage(); }
  bool nextPage() { return display->nextPage(); }
  
  // Adafruit_GFX-Methoden
  void fillScreen(uint16_t color) { display->fillScreen(color); }
  void setTextColor(uint16_t color) { display->setTextColor(color); }
  void setTextSize(uint8_t size) { display->setTextSize(size); }
  void setCursor(int16_t x, int16_t y) { display->setCursor(x, y); }
  void print(const char* text) { display->print(text); }
  void print(int value) { display->print(value); }
  void println(const char* text) { display->println(text); }
  
  // Weitere hilfreiche Methoden
  void getTextBounds(const char* str, int16_t x, int16_t y, int16_t* x1, int16_t* y1, uint16_t* w, uint16_t* h) {
    display->getTextBounds(str, x, y, x1, y1, w, h);
  }
  
  // Fügen Sie hier weitere benötigte Methoden hinzu
};

#endif // DISPLAY_WRAPPER_H