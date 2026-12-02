// IconDrawer.h
#ifndef ICON_DRAWER_H
#define ICON_DRAWER_H

#include <GxEPD2_BW.h>
#include "../assets/Icons.h"

class IconDrawer {
public:
  // Methode zum Zeichnen eines bestimmten Icons an einer bestimmten Position
  static void drawIcon(GxEPD2_BW<GxEPD2_DRIVER_CLASS, GxEPD2_DRIVER_CLASS::HEIGHT>& display, 
                       IconType type, 
                       int16_t x, 
                       int16_t y) {
    // Überprüfe, ob der Icon-Typ gültig ist
    if (type >= ICON_COUNT) return;
    
    // Pointer auf die Bitmap-Daten
    // const uint8_t* bitmap = (const uint8_t*)pgm_read_dword(&iconBitmaps[type]);
    
    // Pointer auf  die Bitmap-Daten und Größe abrufen
    const uint8_t* bitmap = getIconBitmap(type);
    uint16_t width = getIconWidth(type);
    uint16_t height = getIconHeight(type);

    // Zeichne das Bitmap auf dem Display
    // display.drawBitmap(x, y, bitmap, ICON_WIDTH, ICON_HEIGHT, GxEPD_BLACK);
    display.drawBitmap(x, y, bitmap, width, height, GxEPD_BLACK);
  }
  
  // Methode zum Zeichnen eines Icons mit angepasster Größe
  // static void drawIconScaled(GxEPD2_BW<GxEPD2_DRIVER_CLASS, GxEPD2_DRIVER_CLASS::HEIGHT>& display, 
  //                           IconType type, 
  //                           int16_t x, 
  //                           int16_t y,
  //                           uint16_t width,
  //                           uint16_t height) {
  //   // Überprüfe, ob der Icon-Typ gültig ist
  //   if (type >= ICON_COUNT) return;
    
  //   // Pointer auf die Bitmap-Daten
  //   const uint8_t* bitmap = (const uint8_t*)pgm_read_dword(&iconBitmaps[type]);
    
  //   // Für einfache Skalierung ohne Anti-Aliasing
  //   // Dies ist eine einfache Implementierung, die für E-Ink-Displays ausreicht
  //   display.drawBitmap(x, y, bitmap, ICON_WIDTH, ICON_HEIGHT, GxEPD_BLACK, width, height);
  // }
  
  // Methode zum Zeichnen eines Icons in einer der vier Ecken des Displays
  static void drawIconInCorner(GxEPD2_BW<GxEPD2_DRIVER_CLASS, GxEPD2_DRIVER_CLASS::HEIGHT>& display, 
                              IconType type,
                              uint8_t corner,
                              uint8_t padding = 5) {
    
    // Überprüfe, ob der Icon-Typ gültig ist
    if (type >= ICON_COUNT) return;
    
    // Icon-Größe abrufen
    uint16_t width = getIconWidth(type);
    uint16_t height = getIconHeight(type);
    
    int16_t x, y;
    
    switch (corner) {
      case 0: // Oben links
        x = padding;
        y = padding;
        break;
      case 1: // Oben rechts
        x = display.width() - width - padding;
        y = padding;
        break;
      case 2: // Unten links
        x = padding;
        y = display.height() - height - padding;
        break;
      case 3: // Unten rechts
        x = display.width() - width - padding;
        y = display.height() - height - padding;
        break;
      default:
        x = 0;
        y = 0;
    }
    
    drawIcon(display, type, x, y);
  }

  // Lautsprecher-Icon basierend auf der Lautstärke zeichnen
  static void drawSpeakerIcon(GxEPD2_BW<GxEPD2_DRIVER_CLASS, GxEPD2_DRIVER_CLASS::HEIGHT>& display, 
                             int volume, 
                             int maxVolume,
                             int16_t x, 
                             int16_t y) {
    IconType iconType = getSpeakerIconForVolume(volume, maxVolume);
    drawIcon(display, iconType, x, y);
  }

};

#endif // ICON_DRAWER_H