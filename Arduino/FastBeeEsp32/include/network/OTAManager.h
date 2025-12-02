#ifndef OTA_MANAGER_H
#define OTA_MANAGER_H

#include <WebServer.h>
#include <Update.h>

class OTAManager {
private:
    WebServer* server;
    bool otaInProgress;
    unsigned long otaStartTime;
    
    // OTA处理函数
    void handleOTAStart();
    void handleOTAUpload();
    void handleOTAStatus();
    
public:
    OTAManager(WebServer* webServer);
    bool initialize();
    
    bool isOTAInProgress() { return otaInProgress; }
    void setOTACallbacks();
    
    // 手动触发OTA
    bool startOTA(const String& url);
    String getOTAStatus();
};

#endif