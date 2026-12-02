#include "TimerRunningScreen.h"
#include "../config/config.h"
#include "../assets/fonts/TitleFont20pt7b.h"
#include <Fonts/FreeMonoBold18pt7b.h>

TimerRunningScreen::TimerRunningScreen(ScreenManager* manager) : manager(manager) {
}

void TimerRunningScreen::enter() {
  // Timer starten
  startTime = millis();
  isRunning = true;
  currentMode = TIMER_MODE_FOCUS; // Immer mit Fokuszeit beginnen
  currentIntervall = 1; // Erstes Intervall
  pausedElapsedSeconds = 0;
  
  // Sleep-Verhalten steuern: Deaktivieren, wenn Timer läuft
  manager->enableSleep(false);

  // Vollständige Aktualisierung beim Betreten des Screens
  needsFullRefresh = true;
}

void TimerRunningScreen::exit() {
  // Timer stoppen beim Verlassen
  isRunning = false;

  // Sleep wieder aktivieren
  manager->enableSleep(true);
}

void TimerRunningScreen::draw(GxEPD2_BW<GxEPD2_DRIVER_CLASS, GxEPD2_DRIVER_CLASS::HEIGHT>& display) {
  // Berechne verbleibende Zeit
  unsigned long elapsedSeconds = 0;
  if (isRunning) {
    elapsedSeconds = (millis() - startTime) / 1000;
  } else {
    elapsedSeconds = pausedElapsedSeconds;
  }
  
  // Aktuelle Phasendauer holen
  int currentPhaseDurationSeconds = getCurrentPhaseDuration();
  
  // Prüfen, ob die aktuelle Phase abgelaufen ist
  if (elapsedSeconds >= currentPhaseDurationSeconds) {
    // Prüfen, ob alle Intervalle bereits abgeschlossen sind
    if (isAllIntervalsComplete()) {
      // Timer komplett abgelaufen - direkt hier anzeigen
      display.setFullWindow();
      display.firstPage();

      // Sound abspielen
      manager->playSound(SOUND_SUCCESS);

      do {
        display.fillScreen(GxEPD_WHITE);
        display.setTextColor(GxEPD_BLACK);
        display.setFont(&FreeMonoBold18pt7b);

        // Battery-Icon
        IconDrawer::drawIconInCorner(display, manager->getBatteryIcon(), 1, 2); 

        // Screen-Title
        display.setFont(nullptr);
        display.setTextSize(1);
        const char* title = "Timer";
        display.setCursor(2, 6);
        display.print(title);

        // UI-Line
        display.fillRect(2, 20, display.width() - 4, 2, GxEPD_BLACK);

        // Text "Alle Intervalle abgeschlossen!" zentrieren
        String completionText = "Fokus-Session";
        String completionText2 = "abgeschlossen!";

        display.setFont(nullptr);
        display.setTextSize(2);
        
        int16_t tbx, tby; uint16_t tbw, tbh;
        display.getTextBounds(completionText, 0, 0, &tbx, &tby, &tbw, &tbh);
        int x1 = (display.width() - tbw) / 2;
        int y1 = 35;
        display.setCursor(x1, y1);
        display.println(completionText);
        
        display.getTextBounds(completionText2, 0, 0, &tbx, &tby, &tbw, &tbh);
        int x2 = (display.width() - tbw) / 2;
        int y2 = y1 + tbh + 10;
        display.setCursor(x2, y2);
        display.println(completionText2);

        // Avatar 
        AvatarDrawer::drawAvatarAtBottom(display, currentAvatar);

      } while (display.nextPage());
      
      // Inactivity Reset
      manager->updateActivityTimer();
      
      // Kurze Pause und dann zum Einstellungsbildschirm wechseln
      delay(2000);
      manager->switchToScreen(SCREEN_TIMER_SETTING);
      return;
    } else {
      // Automatischer Phasenwechsel
      switchToNextPhase();
      return; // draw() wird durch switchToNextPhase() erneut aufgerufen
    }
  }
  
  // Berechne Minuten und Sekunden für aktuelle Phase
  unsigned long remainingSeconds = currentPhaseDurationSeconds - elapsedSeconds;
  int minutes = remainingSeconds / 60;
  int seconds = remainingSeconds % 60;
  
  if (needsFullRefresh) {
    // Vollständige Aktualisierung bei Screenwechsel
    display.setFullWindow();
    needsFullRefresh = false;
  } else {
    // Teilweise Aktualisierung für die Timer-Anzeige
    display.setPartialWindow(0, 0, display.width(), display.height());
  }
  
  display.firstPage();
  do {
    
    display.fillScreen(GxEPD_WHITE);
    display.setTextColor(GxEPD_BLACK);
    
    // Berechne Kreismittelpunkt und Radius
    int centerX = display.width() / 2;
    int centerY = display.height() / 2;
    int radius = min(display.width(), display.height()) / 3; // Radius des Kreises
    
    // Definiere die Parameter für Balken und Rand
    int progressBarWidth = 6;             // Breite des Fortschrittsbalkens
    int borderWidth = 2;                  // Breite des Randes
    int paddingWidth = 2;                 // Abstand zwischen Balken und Rand
    
    // Berechne die Radien für die verschiedenen Kreise
    int outerRadius = radius;                                     // Äußerer Radius (für den äußeren Rand)
    int outerInnerRadius = outerRadius - borderWidth;              // Innere Kante des äußeren Rands
    int outerProgressRadius = outerInnerRadius - paddingWidth;     // Äußerer Radius des Fortschrittsbalkens
    int innerProgressRadius = outerProgressRadius - progressBarWidth; // Innerer Radius des Fortschrittsbalkens
    int innerOuterRadius = innerProgressRadius - paddingWidth;     // Äußerer Radius des inneren Rands
    int innerRadius = innerOuterRadius - borderWidth;              // Innerer Radius des inneren Rands
    
    // Berechne den Fortschritt (0-270 Grad) für die aktuelle Phase
    float progress = (float)remainingSeconds / currentPhaseDurationSeconds;
    
    // Winkeleinstellungen
    float startAngle = 135.0;             // Grad - Startwinkel
    float maxAngleDegrees = 270.0;        // Maximaler Winkel in Grad
    float currentEndAngle = startAngle + (progress * maxAngleDegrees);
    
    // Begrenze den Endwinkel
    if (currentEndAngle > 405) currentEndAngle = 405;
    
    // Konvertiere in Radians für die Berechnungen
    float startRad = startAngle * PI / 180.0;
    float staticEndRad = (startAngle + maxAngleDegrees) * PI / 180.0;
    float endRad = currentEndAngle * PI / 180.0;
    
    // 1. Zeichne den äußeren Rand (vollständiger 270-Grad-Bogen)
    for (float angle = startRad; angle <= staticEndRad; angle += PI / 360) {
      for (int t = 0; t < borderWidth; t++) {
        int x = centerX + (outerRadius - t) * cos(angle);
        int y = centerY + (outerRadius - t) * sin(angle);
        display.drawPixel(x, y, GxEPD_BLACK);
      }
    }
    
    // 2. Zeichne den inneren Rand (vollständiger 270-Grad-Bogen)
    for (float angle = startRad; angle <= staticEndRad; angle += PI / 360) {
      for (int t = 0; t < borderWidth; t++) {
        int x = centerX + (innerOuterRadius - t) * cos(angle);
        int y = centerY + (innerOuterRadius - t) * sin(angle);
        display.drawPixel(x, y, GxEPD_BLACK);
      }
    }
    
    // 3. Verbinde äußeren und inneren Rand an den Endpunkten
    // Verbindung am Startpunkt (mit borderWidth Breite)
    for (int w = 0; w < borderWidth+2; w++) {
      float angle = startRad + (w * 0.005); // Leicht versetzt für die Breite
      for (int r = innerRadius; r <= outerRadius; r++) {
        int x = centerX + r * cos(angle);
        int y = centerY + r * sin(angle);
        display.drawPixel(x, y, GxEPD_BLACK);
      }
    }
    
    // Verbindung am Endpunkt (mit borderWidth Breite)
    for (int w = 0; w < borderWidth+2; w++) {
      float angle = staticEndRad - (w * 0.005); // Leicht versetzt für die Breite
      for (int r = innerRadius; r <= outerRadius; r++) {
        int x = centerX + r * cos(angle);
        int y = centerY + r * sin(angle);
        display.drawPixel(x, y, GxEPD_BLACK);
      }
    }
    
    // 4. Zeichne den Fortschrittsbalken (nur wenn Progress > 0)
    if (progress > 0) {
      // Zeichne den Fortschrittsbalken
      for (float angle = startRad; angle < endRad; angle += PI / 360) {
        for (int t = 0; t < progressBarWidth; t++) {
          int x = centerX + (outerProgressRadius - t) * cos(angle);
          int y = centerY + (outerProgressRadius - t) * sin(angle);
          display.drawPixel(x, y, GxEPD_BLACK);
        }
      }
    }
    
    // Inhaltsanzeige je nach Zustand des Timers
    if (isRunning) {
      // Timer läuft - Zeige verbleibende Zeit an
      
      // Minuten anzeigen - größer
      display.setFont(&titleFont20pt7b);
      char minStr[3];
      sprintf(minStr, "%02d", minutes);
      
      int16_t tbx, tby; uint16_t tbw, tbh;
      display.getTextBounds(minStr, 0, 0, &tbx, &tby, &tbw, &tbh);
      int minX = centerX - tbw / 2;
      int minY = centerY - 5; // Positioniere Minuten etwas über der Mitte
      display.setCursor(minX, minY);
      display.print(minStr);
      
      // Sekunden anzeigen - kleiner
      display.setFont(nullptr); // Standard-Font für kleinere Sekunden
      display.setTextSize(2); // Etwas größer als Standard, aber kleiner als Minuten
      char secStr[3];
      sprintf(secStr, "%02d", seconds);
      
      display.getTextBounds(secStr, 0, 0, &tbx, &tby, &tbw, &tbh);
      int secX = centerX - tbw / 2;
      int secY = centerY + 15; // Positioniere Sekunden unter den Minuten
      display.setCursor(secX, secY);
      display.print(secStr);
    } else {
      // Timer pausiert - Zeige Stopp-Symbol an
      
      // Größe des Quadrats und der Streifen festlegen
      int squareSize = 30; // Größe des schwarzen Quadrats
      int stripeWidth = 6; // Breite der weißen Streifen
      int stripeSpace = 4; // Abstand zwischen den Streifen
      
      // Position des Quadrats berechnen
      int squareX = centerX - squareSize / 2;
      int squareY = centerY - squareSize / 2;
      
      // Schwarzes Quadrat zeichnen
      display.fillRect(squareX, squareY, squareSize, squareSize, GxEPD_BLACK);
      
      // Position der weißen Streifen berechnen
      int stripe1X = centerX - stripeWidth - stripeSpace/2;
      int stripe2X = centerX + stripeSpace/2;
      int stripeY = squareY + 5; // Mit etwas Abstand vom Rand
      int stripeHeight = squareSize - 10; // Etwas kürzer als das Quadrat
      
      // Weiße Streifen zeichnen
      display.fillRect(stripe1X, stripeY, stripeWidth, stripeHeight, GxEPD_WHITE);
      display.fillRect(stripe2X, stripeY, stripeWidth, stripeHeight, GxEPD_WHITE);
    }

    // Intervall-Fortschrittsanzeige
    if (totalIntervalle > 0) {
      // Definiere Parameter für Intervallkreise
      int circleOuterDiameter = 16;  // Außendurchmesser der Kreise
      int circleLineWidth = 3;       // Breite der Kreislinie
      int circleSpacing = 9;         // Abstand zwischen den Kreisen
      int lineWidth = 2;             // Breite der Verbindungslinie
      int innerCircleDiameter = 8;   // Durchmesser der inneren gefüllten Kreise
      
      // Berechne Gesamtbreite aller Kreise mit Abständen
      int totalWidth = (totalIntervalle * circleOuterDiameter) + ((totalIntervalle - 1) * circleSpacing);
      
      // Startposition (zentriert unter dem Fortschrittskreis)
      int startX = (display.width() - totalWidth) / 2;
      int startY = centerY + radius + 15;
      
      // Zeichne alle Kreise und Verbindungslinien
      for (int i = 0; i < totalIntervalle; i++) {
        int circleX = startX + (i * (circleOuterDiameter + circleSpacing));
        int circleCenterX = circleX + circleOuterDiameter / 2;
        int circleCenterY = startY + circleOuterDiameter / 2;
        
        // Zeichne den äußeren Kreis
        for (float angle = 0; angle < 2 * PI; angle += PI / 180) {
          for (int t = 0; t < circleLineWidth; t++) {
            int radius = (circleOuterDiameter / 2) - t;
            int x = circleCenterX + radius * cos(angle);
            int y = circleCenterY + radius * sin(angle);
            display.drawPixel(x, y, GxEPD_BLACK);
          }
        }
        
        // Zeichne den inneren gefüllten Kreis für aktuelles und vorherige Intervalle
        bool shouldFill = (i <= currentIntervall - 1);
        
        if (shouldFill) {
          int innerRadius = innerCircleDiameter / 2;
          for (int y = -innerRadius; y <= innerRadius; y++) {
            for (int x = -innerRadius; x <= innerRadius; x++) {
              if (x*x + y*y <= innerRadius*innerRadius) {
                display.drawPixel(circleCenterX + x, circleCenterY + y, GxEPD_BLACK);
              }
            }
          }
        }
        
        // Zeichne Verbindungslinie zum nächsten Kreis (außer beim letzten)
        if (i < totalIntervalle - 1) {
          int lineStartX = circleCenterX + circleOuterDiameter / 2;
          int lineEndX = lineStartX + circleSpacing;
          
          for (int x = lineStartX; x <= lineEndX; x++) {
            for (int w = 0; w < lineWidth; w++) {
              display.drawPixel(x, circleCenterY + w - lineWidth/2, GxEPD_BLACK);
            }
          }
        }
      }
    }
    
    int16_t tbx, tby; uint16_t tbw, tbh;   
    // display.getTextBounds(statusText, 0, 0, &tbx, &tby, &tbw, &tbh);
    // display.setCursor((display.width() - tbw) / 2, centerY + radius + 45);
    // display.print(statusText);
    
    // Battery-Icon
    IconDrawer::drawIconInCorner(display, manager->getBatteryIcon(), 1, 2); // 1 = oben rechts

    // Screen-Title (klein oben links)
    display.setFont(nullptr);
    display.setTextSize(1);
    const char* title = "Timer";
    display.setCursor(2, 6);
    display.print(title);

    // UI-Linie
    display.fillRect(2, 20, display.width() - 4, 2, GxEPD_BLACK);

    // Große Anzeige der aktuellen Phase bei y = 20
    display.setFont(&titleFont20pt7b); // Große Schrift verwenden
    const char* phaseText;
    if (currentMode == TIMER_MODE_FOCUS) {
        phaseText = "Fokus";
    } else {
        phaseText = "Pause";
    }
    
    // Text zentriert bei y = 20 positionieren (verwende bereits vorhandene Variablen)
    display.getTextBounds(phaseText, 0, 0, &tbx, &tby, &tbw, &tbh);
    int phaseTextX = (display.width() - tbw) / 2;
    int phaseTextY = 30 + tbh; // Baseline bei y = 20 + Texthöhe
    display.setCursor(phaseTextX, phaseTextY);
    display.print(phaseText);
    
    // eventuell Dialog zeichnen
    if (showCancelDialog) {
        drawCancelDialog(display);
    }

  } while (display.nextPage());
}

void TimerRunningScreen::onRotaryClockwise() {
  if (showCancelDialog) {
    // Wechsle zwischen Dialog-Buttons
    selectedDialogButton = (selectedDialogButton + 1) % 2;
    manager->setNeedsRedraw(true);
  }
}

void TimerRunningScreen::onRotaryCounterClockwise() {
  if (showCancelDialog) {
    // Wechsle zwischen Dialog-Buttons
    selectedDialogButton = (selectedDialogButton - 1 + 2) % 2;
    manager->setNeedsRedraw(true);
  }
}

void TimerRunningScreen::onButtonClick() {
  if (showCancelDialog) {
    // Dialog ist aktiv - handle Button-Auswahl
    if (selectedDialogButton == 1) {
        // "Ja" gewählt - Timer abbrechen
        manager->playSound(SOUND_CANCEL);
        showCancelDialog = false;
        manager->switchToScreen(SCREEN_TIMER_SETTING);
    } else {
        // "Nein" gewählt - Dialog schließen und Timer fortsetzen
        manager->playSound(SOUND_CLICK);
        showCancelDialog = false;
        
        isRunning = true;
        startTime = millis() - (pausedElapsedSeconds * 1000);
        
        needsFullRefresh = true;
        manager->setNeedsRedraw(true);
    }
    return;
  }

}

void TimerRunningScreen::onButtonDoubleClick() {}

void TimerRunningScreen::onButtonLongPress() {
  if (!showCancelDialog) {
    // Dialog noch nicht aktiv - zeige Bestätigungsdialog
    manager->playSound(SOUND_PAUSE);
    
    // Pausiere den Timer IMMER wenn Dialog geöffnet wird
    if (isRunning) {
      pausedElapsedSeconds = (millis() - startTime) / 1000;
    }
    isRunning = false; // Timer pausieren für Dialog
    
    // Zeige Dialog
    showCancelDialog = true;
    selectedDialogButton = 0; // Standardmäßig "Nein" auswählen
    
    // Vollständigen Refresh anfordern
    needsFullRefresh = true;
    manager->setNeedsRedraw(true);
  }
}

void TimerRunningScreen::update() {
  // Timer aktualisieren NUR wenn er läuft UND kein Dialog aktiv ist
  if (isRunning && !showCancelDialog) {
    static unsigned long lastUpdateTime = 0;
    unsigned long currentTime = millis();

    // Display nur jede Sekunde aktualisieren, um Flackern zu reduzieren
    if (currentTime - lastUpdateTime >= 1000) {
      lastUpdateTime = currentTime;
      manager->setNeedsRedraw(true);
    }
  }
}

void TimerRunningScreen::drawCancelDialog(GxEPD2_BW<GxEPD2_DRIVER_CLASS, GxEPD2_DRIVER_CLASS::HEIGHT>& display) {
    // Dialog-Parameter (horizontal ausgerichtet)
    int dialogWidth = 120;
    int dialogHeight = 80;
    int borderWidth = 2;
    
    // Zentriere den Dialog
    int dialogX = (display.width() - dialogWidth) / 2;
    int dialogY = (display.height() - dialogHeight) / 2;
    
    // Zeichne weißen Hintergrund
    display.fillRect(dialogX, dialogY, dialogWidth, dialogHeight, GxEPD_WHITE);
    
    // Zeichne 2px dicken Rand um den Dialog
    for (int i = 0; i < borderWidth; i++) {
        display.drawRect(dialogX + i, dialogY + i, dialogWidth - 2*i, dialogHeight - 2*i, GxEPD_BLACK);
    }
    
    // Text "Timer abbrechen?"
    display.setFont(nullptr);
    display.setTextSize(1);
    display.setTextColor(GxEPD_BLACK);
    
    const char* questionText = "Fokus abbrechen?";
    
    int16_t tbx, tby; 
    uint16_t tbw, tbh;
    
    // Text zentriert oben im Dialog
    display.getTextBounds(questionText, 0, 0, &tbx, &tby, &tbw, &tbh);
    int textX = dialogX + (dialogWidth - tbw) / 2;
    int textY = dialogY + 20;
    display.setCursor(textX, textY);
    display.print(questionText);
    
    // Button-Parameter
    int buttonWidth = 35;
    int buttonHeight = 18;
    int buttonMargin = 3;  // Erhöht für besseren Abstand
    int buttonSpacing = 10;
    
    // Button-Positionen (horizontal nebeneinander)
    int totalButtonWidth = (2 * buttonWidth) + buttonSpacing;
    int button1X = dialogX + (dialogWidth - totalButtonWidth) / 2;
    int button2X = button1X + buttonWidth + buttonSpacing;
    int buttonY = dialogY + dialogHeight - buttonHeight - 15;
    
    // Button 1: "Nein" (Abbrechen)
    // Button-Hintergrund
    display.fillRect(button1X, buttonY, buttonWidth, buttonHeight, GxEPD_WHITE);
    
    // Button-Umrandung (immer 2px dick)
    for (int i = 0; i < borderWidth; i++) {
        display.drawRect(button1X + i, buttonY + i, buttonWidth - 2*i, buttonHeight - 2*i, GxEPD_BLACK);
    }
    
    // Auswahlrahmen zeichnen (falls ausgewählt) - mit Abstand
    if (selectedDialogButton == 0) {
        for (int i = 0; i < borderWidth; i++) {
            display.drawRect(button1X - buttonMargin + i, buttonY - buttonMargin + i, 
                           buttonWidth + 2*(buttonMargin - i), buttonHeight + 2*(buttonMargin - i), GxEPD_BLACK);
        }
    }
    
    // Button-Text zentriert
    const char* noText = "Nein";
    display.getTextBounds(noText, 0, 0, &tbx, &tby, &tbw, &tbh);
    int noTextX = button1X + (buttonWidth - tbw) / 2;
    int noTextY = buttonY + 5;
    display.setCursor(noTextX, noTextY);
    display.print(noText);
    
    // Button 2: "Ja" (Bestätigen)
    // Button-Hintergrund
    display.fillRect(button2X, buttonY, buttonWidth, buttonHeight, GxEPD_WHITE);
    
    // Button-Umrandung (immer 2px dick)
    for (int i = 0; i < borderWidth; i++) {
        display.drawRect(button2X + i, buttonY + i, buttonWidth - 2*i, buttonHeight - 2*i, GxEPD_BLACK);
    }
    
    // Auswahlrahmen zeichnen (falls ausgewählt) - mit Abstand
    if (selectedDialogButton == 1) {
        for (int i = 0; i < borderWidth; i++) {
            display.drawRect(button2X - buttonMargin + i, buttonY - buttonMargin + i, 
                           buttonWidth + 2*(buttonMargin - i), buttonHeight + 2*(buttonMargin - i), GxEPD_BLACK);
        }
    }
    
    // Button-Text zentriert
    const char* yesText = "Ja";
    display.getTextBounds(yesText, 0, 0, &tbx, &tby, &tbw, &tbh);
    int yesTextX = button2X + (buttonWidth - tbw) / 2;
    int yesTextY = buttonY + 5; 
    display.setCursor(yesTextX, yesTextY);
    display.print(yesText);
}

void TimerRunningScreen::setTotalMinutes(int minutes) {
  totalMinutes = minutes;
  pauseMinutes = minutes / 5; // Pausenzeit berechnen

  // Timer zurücksetzen
  startTime = millis();
  pausedElapsedSeconds = 0;
  currentMode = TIMER_MODE_FOCUS;
  currentIntervall = 0;
}

// Neue Timer-Konfiguration
void TimerRunningScreen::setupTimer(int fokusMinuten, int intervalle) {
  totalMinutes = fokusMinuten;
  pauseMinutes = fokusMinuten / 5;
  totalIntervalle = intervalle;
  
  // Timer zurücksetzen
  startTime = millis();
  pausedElapsedSeconds = 0;
  currentMode = TIMER_MODE_FOCUS;
  currentIntervall = 0;
  isRunning = true;
}

// Private Hilfsfunktionen
void TimerRunningScreen::switchToNextPhase() {
  // Sound für Phasenwechsel
  manager->playSound(SOUND_INTERVALL);
  
  if (currentMode == TIMER_MODE_FOCUS) {
    // Von Fokus zu Pause wechseln
    currentMode = TIMER_MODE_BREAK;
  } else {
    // Von Pause zu Fokus wechseln (nächstes Intervall)
    currentMode = TIMER_MODE_FOCUS;
    currentIntervall++;
  }
  
  // Timer für neue Phase zurücksetzen
  startTime = millis();
  pausedElapsedSeconds = 0;
  needsFullRefresh = true;
  manager->setNeedsRedraw(true);
}

int TimerRunningScreen::getCurrentPhaseDuration() const {
  if (currentMode == TIMER_MODE_FOCUS) {
    return totalMinutes * 60; // Fokuszeit in Sekunden
  } else {
    return pauseMinutes * 60; // Pausenzeit in Sekunden
  }
}

bool TimerRunningScreen::isAllIntervalsComplete() const {
  return currentIntervall >= totalIntervalle;
}

// Kompatibilitätsfunktionen beibehalten
void TimerRunningScreen::setIntervalle(int anzahl) {
  if (anzahl >= 0) {
    totalIntervalle = anzahl;
  }
}

void TimerRunningScreen::setCurrentIntervall(int current) {
  if (current >= 0 && current < totalIntervalle) {
    currentIntervall = current;
  }
}