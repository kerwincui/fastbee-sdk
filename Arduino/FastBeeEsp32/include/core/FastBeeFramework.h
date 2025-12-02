#ifndef FASTBEE_FRAMEWORK_H
#define FASTBEE_FRAMEWORK_H

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Update.h>
#include <Preferences.h>
#include <ArduinoJson.h>

// 子系统前置声明
class LoggerSystem;
class NetworkManager;
class WebConfigManager;
class OTAManager;
class TaskManager;
class HealthMonitor;
class UserManager;
class AuthManager;
class ProtocolManager;
class ConfigStorage;

class FastBeeFramework {
private:
    // 子系统实例
    ConfigStorage* configStorage;
    LoggerSystem* logger;
    NetworkManager* network;
    WebConfigManager* webConfig;
    OTAManager* ota;
    TaskManager* taskManager;
    HealthMonitor* healthMonitor;
    UserManager* userManager;
    AuthManager* authManager;
    ProtocolManager* protocolManager;
    
    // 系统状态
    bool systemInitialized;
    unsigned long lastHealthCheck;
    
public:
    FastBeeFramework();
    ~FastBeeFramework();
    
    bool initialize();
    void run();
    void shutdown();
    
    // 子系统访问方法
    NetworkManager* getNetwork() { return network; }
    WebConfigManager* getWebConfig() { return webConfig; }
};

#endif