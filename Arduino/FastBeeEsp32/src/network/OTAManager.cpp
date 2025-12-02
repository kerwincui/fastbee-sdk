/**
 *@description: 
 *@author: kerwincui
 *@copyright:FastBee All rights reserved.
 *@date: 2025-12-02 17:30:15
 */

#include "Network/OTAManager.h"
#include <ArduinoJson.h>

OTAManager::OTAManager(WebServer* webServer) : server(webServer) {
    otaInProgress = false;
    otaStartTime = 0;
}

bool OTAManager::initialize() {
    setOTACallbacks();
    return true;
}

void OTAManager::setOTACallbacks() {
    server->on("/api/ota/begin", HTTP_POST, [this]() { handleOTAStart(); });
    server->on("/api/ota/upload", HTTP_POST, [this]() { 
        server->send(200, "text/plain", "Ready for upload");
    }, [this]() { handleOTAUpload(); });
    server->on("/api/ota/status", HTTP_GET, [this]() { handleOTAStatus(); });
}

void OTAManager::handleOTAStart() {
    if (otaInProgress) {
        server->send(400, "application/json", "{\"error\": \"OTA already in progress\"}");
        return;
    }
    
    Serial.println("Starting OTA update...");
    
    // 开始OTA更新
    if (Update.begin(UPDATE_SIZE_UNKNOWN)) {
        otaInProgress = true;
        otaStartTime = millis();
        server->send(200, "application/json", "{\"status\": \"OTA started\"}");
    } else {
        server->send(500, "application/json", "{\"error\": \"Failed to start OTA\"}");
    }
}

void OTAManager::handleOTAUpload() {
    if (!otaInProgress) {
        return;
    }
    
    HTTPUpload& upload = server->upload();
    
    if (upload.status == UPLOAD_FILE_START) {
        Serial.printf("OTA Update: %s\n", upload.filename.c_str());
    } else if (upload.status == UPLOAD_FILE_WRITE) {
        if (Update.write(upload.buf, upload.currentSize) != upload.currentSize) {
            Serial.println("OTA write failed");
        }
    } else if (upload.status == UPLOAD_FILE_END) {
        if (Update.end(true)) {
            Serial.printf("OTA Success: %u bytes\n", upload.totalSize);
            server->send(200, "application/json", "{\"status\": \"OTA completed, restarting...\"}");
            
            // 重启设备
            delay(1000);
            ESP.restart();
        } else {
            Serial.println("OTA failed");
            server->send(500, "application/json", "{\"error\": \"OTA update failed\"}");
        }
        otaInProgress = false;
    }
}

void OTAManager::handleOTAStatus() {
    DynamicJsonDocument doc(256);
    doc["in_progress"] = otaInProgress;
    doc["start_time"] = otaStartTime;
    doc["elapsed"] = millis() - otaStartTime;
    
    if (otaInProgress) {
        doc["progress"] = (Update.progress() * 100) / Update.size();
    }
    
    String response;
    serializeJson(doc, response);
    server->send(200, "application/json", response);
}

bool OTAManager::startOTA(const String& url) {
    // 实现通过URL进行OTA更新
    // 这需要额外的HTTP客户端代码来下载固件
    return false; // 简化实现
}

String OTAManager::getOTAStatus() {
    if (otaInProgress) {
        return "OTA in progress, " + String((Update.progress() * 100) / Update.size()) + "% complete";
    } else {
        return "OTA ready";
    }
}