// AvatarDrawer.h
#ifndef AVATAR_DRAWER_H
#define AVATAR_DRAWER_H

#include <GxEPD2_BW.h>
#include "../assets/Avatars.h"

class AvatarDrawer {
public:
  // Methode zum Zeichnen eines bestimmten Avatars an einer bestimmten Position
  static void drawAvatar(GxEPD2_BW<GxEPD2_DRIVER_CLASS, GxEPD2_DRIVER_CLASS::HEIGHT>& display, 
                         AvatarType type, 
                         int16_t x, 
                         int16_t y) {
    // Überprüfe, ob der Avatar-Typ gültig ist
    if (type >= AVATAR_COUNT) return;
    
    // Pointer auf die Bitmap-Daten
    const uint8_t* bitmap = (const uint8_t*)pgm_read_dword(&avatarBitmaps[type]);
    
    // Zeichne das Bitmap auf dem Display
    display.drawBitmap(x, y, bitmap, AVATAR_WIDTH, AVATAR_HEIGHT, GxEPD_BLACK);
  }
  
  // Methode zum Zeichnen eines Avatars am unteren Rand des Displays
  static void drawAvatarAtBottom(GxEPD2_BW<GxEPD2_DRIVER_CLASS, GxEPD2_DRIVER_CLASS::HEIGHT>& display, 
                                AvatarType type) {
    // Berechne Position für zentrierten Avatar am unteren Rand
    int16_t x = (display.width() - AVATAR_WIDTH) / 2;
    int16_t y = display.height() - AVATAR_HEIGHT - 10; // 10 Pixel Abstand zum Rand
    
    drawAvatar(display, type, x, y);
  }
};

#endif // AVATAR_DRAWER_H