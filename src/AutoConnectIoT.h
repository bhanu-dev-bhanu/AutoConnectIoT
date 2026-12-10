#pragma once
#include <Arduino.h>

struct AutoConnectConfig {
  String deviceName = "AutoConnectIoT";
  String setupSSIDPrefix = "AutoConnectIoT-";
  String setupPassword = ""; // Set a unique password of at least 8 characters.
  bool autoReconnect = true;
  bool startPortalOnFailure = true;
  bool keepPortalActive = true;
  uint32_t connectTimeoutMs = 25000UL;
  uint32_t reconnectIntervalMs = 20000UL;
};

class AutoConnectIoT {
public:
  AutoConnectIoT();
  bool begin();
  bool begin(const AutoConnectConfig& config);
  void loop();
  bool isConnected() const;
  String getSSID() const;
  String getIP() const;
  String getSetupIP() const;
  String getSetupSSID() const;
  void resetSettings();

  // Generic sensor dashboard API. Register sensors once in setup(), then
  // publish fresh values from loop(). Returns false if the registry is full.
  bool addSensor(const char* id, const char* label, const char* unit);
  bool updateSensor(const char* id, float value, bool valid = true);
  void setDashboardRefreshMs(uint32_t intervalMs);

private:
  AutoConnectConfig _config;
  bool _started;
  bool _portalStarted;
  bool _connectionPending;
  uint32_t _connectStartedAt;
  uint32_t _lastReconnectAt;
  String _setupSSID;
  String _savedSSID;
  String _savedPassword;

  struct SensorEntry {
    String id;
    String label;
    String unit;
    float value;
    bool valid;
    uint32_t updatedAt;
    bool used;
  };
  static const uint8_t MAX_SENSORS = 12;
  SensorEntry _sensors[MAX_SENSORS];
  uint32_t _dashboardRefreshMs;

  void loadCredentials();
  void saveCredentials(const String& ssid, const String& password);
  void clearCredentials();
  void startConnection(const String& ssid, const String& password);
  void startPortal();
  void stopPortal();
  void registerRoutes();
  void handleRoot();
  void handleScan();
  void handleSave();
  void handleStatus(); 
  void handleSensors();
  void handleNotFound();
};
