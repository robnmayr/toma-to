#ifndef PREFERENCES_MANAGER_H
#define PREFERENCES_MANAGER_H

#include <Preferences.h>

class PreferencesManager {
private:
    static Preferences prefs;
    static const char* NAMESPACE_TIMER;
    static const char* NAMESPACE_SETTINGS;
    
public:
    // Timer-Einstellungen
    static void saveTimerSettings(int minutes, int intervals);
    static void loadTimerSettings(int& minutes, int& intervals);
    
    // Lautstärke-Einstellungen
    static void saveVolume(int volume);
    static int loadVolume();
    
    // Utility-Funktionen
    static void clearAllPreferences();
    static void printStorageInfo();
};

#endif // PREFERENCES_MANAGER_H