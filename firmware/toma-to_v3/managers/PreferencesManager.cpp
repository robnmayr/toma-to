#include "PreferencesManager.h"

// Statische Variablen initialisieren
Preferences PreferencesManager::prefs;
const char* PreferencesManager::NAMESPACE_TIMER = "timer";
const char* PreferencesManager::NAMESPACE_SETTINGS = "settings";

void PreferencesManager::saveTimerSettings(int minutes, int intervals) {
    prefs.begin(NAMESPACE_TIMER, false); // false = read/write mode
    
    prefs.putInt("minutes", minutes);
    prefs.putInt("intervals", intervals);
    
    prefs.end();
    
    Serial.print("Timer settings saved: ");
    Serial.print(minutes);
    Serial.print(" minutes, ");
    Serial.print(intervals);
    Serial.println(" intervals");
}

void PreferencesManager::loadTimerSettings(int& minutes, int& intervals) {
    prefs.begin(NAMESPACE_TIMER, true); // true = read-only mode
    
    minutes = prefs.getInt("minutes", 25);     // Default: 25 Minuten (Pomodoro)
    intervals = prefs.getInt("intervals", 4);  // Default: 4 Intervalle
    
    prefs.end();
    
    Serial.print("Timer settings loaded: ");
    Serial.print(minutes);
    Serial.print(" minutes, ");
    Serial.print(intervals);
    Serial.println(" intervals");
}

void PreferencesManager::saveVolume(int volume) {
    prefs.begin(NAMESPACE_SETTINGS, false);
    
    prefs.putInt("volume", volume);
    
    prefs.end();
    
    Serial.print("Volume saved: ");
    Serial.println(volume);
}

int PreferencesManager::loadVolume() {
    prefs.begin(NAMESPACE_SETTINGS, true);
    
    int volume = prefs.getInt("volume", 5); // Default: 5 (mittlere Lautstärke)
    
    prefs.end();
    
    Serial.print("Volume loaded: ");
    Serial.println(volume);
    
    return volume;
}

void PreferencesManager::clearAllPreferences() {
    // Timer-Namespace löschen
    prefs.begin(NAMESPACE_TIMER, false);
    prefs.clear();
    prefs.end();
    
    // Settings-Namespace löschen
    prefs.begin(NAMESPACE_SETTINGS, false);
    prefs.clear();
    prefs.end();
    
    Serial.println("All preferences cleared!");
}

void PreferencesManager::printStorageInfo() {
    prefs.begin(NAMESPACE_TIMER, true);
    size_t timerUsed = prefs.getBytesLength("minutes") + prefs.getBytesLength("intervals");
    prefs.end();
    
    prefs.begin(NAMESPACE_SETTINGS, true);
    size_t settingsUsed = prefs.getBytesLength("volume");
    prefs.end();
    
    Serial.print("Preferences storage used: ");
    Serial.print(timerUsed + settingsUsed);
    Serial.println(" bytes");
}