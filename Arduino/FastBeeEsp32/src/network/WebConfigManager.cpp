/**
 *@description: 
 *@author: kerwincui
 *@copyright:FastBee All rights reserved.
 *@date: 2025-12-02 17:30:27
 */

#include "network/WebConfigManager.h"
#include <esp_system.h> 

WebConfigManager::WebConfigManager() 
    : server(80), isRunning(false) {
}

bool WebConfigManager::initialize() {
    // 初始化 LittleFS
    if (!LittleFS.begin(true)) { // true 表示如果文件系统不存在则格式化
        Serial.println("LittleFS Mount Failed");
        return false;
    }
    
    // 列出文件系统中的文件（调试用）
    Serial.println("LittleFS files:");
    File root = LittleFS.open("/");
    File file = root.openNextFile();
    while (file) {
        Serial.print("  FILE: ");
        Serial.print(file.name());
        Serial.print("  SIZE: ");
        Serial.println(file.size());
        file = root.openNextFile();
    }

    // 设置路由
    setupRoutes();
    
    // 启动服务器
    server.begin();
    isRunning = true;
    
    // 加载配置
    loadConfiguration();
    
    return true;
}

void WebConfigManager::shutdown() {
    Serial.println("WebConfigManager: Shutting down...");
    
    // 停止Web服务器
    if (isRunning) {
        server.stop();
        isRunning = false;
        Serial.println("WebConfigManager: Web server stopped");
    }
    
    // 关闭所有客户端连接
    // WebServer库通常会自动处理客户端连接的关闭
    
    // 关闭文件系统（谨慎操作，确保没有其他组件在使用）
    // LittleFS.end(); // 如果有其他组件在使用LittleFS，不要调用这个
    
    // 清理Preferences
    prefs.end();
    
    Serial.println("WebConfigManager: Shutdown completed");
}

void WebConfigManager::setupRoutes() {
    // 静态文件服务 - 直接从 LittleFS 提供文件
    server.serveStatic("/css/", LittleFS, "/www/css/");
    server.serveStatic("/js/", LittleFS, "/www/js/");
    server.serveStatic("/assets/", LittleFS, "/www/assets/");
    
    // 页面路由
    server.on("/", HTTP_GET, [this]() { handleRoot(); });
    server.on("/login", HTTP_GET, [this]() { handleLogin(); });
    server.on("/login", HTTP_POST, [this]() { handleLogin(); });
    server.on("/logout", HTTP_GET, [this]() { handleLogout(); });
    server.on("/system", HTTP_GET, [this]() { handleSystemConfig(); });
    server.on("/network", HTTP_GET, [this]() { handleNetworkConfig(); });
    server.on("/users", HTTP_GET, [this]() { handleUserManagement(); });
    server.on("/monitor", HTTP_GET, [this]() { handleDeviceMonitor(); });
    server.on("/ota", HTTP_GET, [this]() { handleOTAUpdate(); });
    server.on("/protocol", HTTP_GET, [this]() { handleProtocolConfig(); });
    
    // API路由
    server.on("/api/status", HTTP_GET, [this]() { handleAPIStatus(); });
    server.on("/api/config", HTTP_GET, [this]() { handleAPIConfig(); });
    server.on("/api/config", HTTP_POST, [this]() { handleAPIConfig(); });
    server.on("/api/users", HTTP_GET, [this]() { handleAPIUsers(); });
    server.on("/api/device", HTTP_GET, [this]() { handleAPIDeviceInfo(); });
    
    // 处理未知路由
    server.onNotFound([this]() {
        String notFoundPage = readHTMLFile("/www/404.html");
        server.send(404, "text/html", notFoundPage);
    });
}

void WebConfigManager::handleClient() {
    if (isRunning) {
        server.handleClient();
    }
}

WebServer* WebConfigManager::getWebServer() {
    return &server;
}

// 文件服务方法
bool WebConfigManager::serveFile(const String& path, const String& contentType) {
    if (LittleFS.exists(path)) {
        File file = LittleFS.open(path, "r");
        if (file) {
            server.streamFile(file, contentType);
            file.close();
            return true;
        }
    }
    return false;
}

String WebConfigManager::readHTMLFile(const String& filename) {
    String content = "";
    if (LittleFS.exists(filename)) {
        File file = LittleFS.open(filename, "r");
        if (file) {
            content = file.readString();
            file.close();
        }
    }
    return content;
}

bool WebConfigManager::replacePlaceholders(String& content, const std::vector<std::pair<String, String>>& replacements) {
    for (const auto& replacement : replacements) {
        content.replace(replacement.first, replacement.second);
    }
    return true;
}

// 认证相关方法
bool WebConfigManager::isAuthenticated() {
    // 检查会话Cookie
    if (server.hasHeader("Cookie")) {
        String cookie = server.header("Cookie");
        // 简单的会话检查 - 实际应用中应该更安全
        return cookie.indexOf("fastbee_session=authenticated") != -1;
    }
    return false;
}

bool WebConfigManager::checkAuth(const String& username, const String& password) {
    // 从Preferences加载用户数据进行验证
    prefs.begin("users", true);
    String storedUser = prefs.getString("admin_user", "admin");
    String storedPass = prefs.getString("admin_pass", "admin8");
    prefs.end();
    
    return username == storedUser && password == storedPass;
}

// Web页面处理函数
void WebConfigManager::handleRoot() {
    if (!isAuthenticated()) {
        server.sendHeader("Location", "/login");
        server.send(302, "text/plain", "");
        return;
    }
}

void WebConfigManager::handleLogin() {
    if (server.method() == HTTP_POST) {
        String username = server.arg("username");
        String password = server.arg("password");
        
        if (checkAuth(username, password)) {
            // 设置认证Cookie
            server.sendHeader("Set-Cookie", "fastbee_session=authenticated; path=/");
            server.sendHeader("Location", "/");
            server.send(200, "application/json", StringUtils::buildJsonResponse(1,"登录成功"));
        } else {
            // 登录失败，
            server.send(200, "application/json", StringUtils::buildJsonResponse(0,"账号密码错误"));

        }
    } else {
        // GET请求 - 显示登录页面
        String loginPage = readHTMLFile("/www/index.html");
        loginPage.replace("{{error}}", "");
        server.send(200, "text/html", loginPage);
    }
}

void WebConfigManager::handleLogout() {
    // 清除认证Cookie
    server.sendHeader("Set-Cookie", "fastbee_session=deleted; path=/; expires=Thu, 01 Jan 1970 00:00:00 GMT");
    server.sendHeader("Location", "/login");
    server.send(302, "text/plain", "");
}

void WebConfigManager::handleSystemConfig() {
    if (!isAuthenticated()) {
        server.sendHeader("Location", "/login");
        server.send(302, "text/plain", "");
        return;
    }
    
    if (!serveFile("/www/system.html")) {
        server.send(200, "text/html", "<h1>System Configuration</h1>");
    }
}

void WebConfigManager::handleNetworkConfig() {
    if (!isAuthenticated()) {
        server.sendHeader("Location", "/login");
        server.send(302, "text/plain", "");
        return;
    }
    
    // 动态生成网络配置页面，填充当前配置
    String networkPage = readHTMLFile("/www/network.html");
    if (!networkPage.isEmpty()) {
        // 这里可以添加动态内容替换
        // 例如：networkPage.replace("{{ssid}}", currentSSID);
        server.send(200, "text/html", networkPage);
    } else {
        server.send(200, "text/html", "<h1>Network Configuration</h1>");
    }
}

void WebConfigManager::handleUserManagement() {
    if (!isAuthenticated()) {
        server.sendHeader("Location", "/login");
        server.send(302, "text/plain", "");
        return;
    }
    
    if (!serveFile("/www/users.html")) {
        server.send(200, "text/html", "<h1>User Management</h1>");
    }
}

void WebConfigManager::handleDeviceMonitor() {
    if (!isAuthenticated()) {
        server.sendHeader("Location", "/login");
        server.send(302, "text/plain", "");
        return;
    }
    
    if (!serveFile("/www/monitor.html")) {
        server.send(200, "text/html", "<h1>Device Monitor</h1>");
    }
}

void WebConfigManager::handleOTAUpdate() {
    if (!isAuthenticated()) {
        server.sendHeader("Location", "/login");
        server.send(302, "text/plain", "");
        return;
    }
    
    if (!serveFile("/www/ota.html")) {
        server.send(200, "text/html", "<h1>OTA Update</h1>");
    }
}

void WebConfigManager::handleProtocolConfig() {
    if (!isAuthenticated()) {
        server.sendHeader("Location", "/login");
        server.send(302, "text/plain", "");
        return;
    }
    
    if (!serveFile("/www/protocol.html")) {
        server.send(200, "text/html", "<h1>Protocol Configuration</h1>");
    }
}

// API处理函数
void WebConfigManager::handleAPIStatus() {
    DynamicJsonDocument doc(512);
    doc["status"] = "running";
    doc["uptime"] = millis();
    doc["free_heap"] = ESP.getFreeHeap();
    doc["chip_id"] = String(ESP.getEfuseMac(), HEX);
    doc["server_running"] = isRunning;
    
    String response;
    serializeJson(doc, response);
    server.send(200, "application/json", response);
}

void WebConfigManager::handleAPIConfig() {
    if (server.method() == HTTP_GET) {
        DynamicJsonDocument doc(1024);
        if (loadSystemConfig(doc)) {
            String response;
            serializeJson(doc, response);
            server.send(200, "application/json", response);
        } else {
            server.send(500, "application/json", "{\"error\":\"Failed to load config\"}");
        }
    } else if (server.method() == HTTP_POST) {
        String body = server.arg("plain");
        DynamicJsonDocument doc(1024);
        DeserializationError error = deserializeJson(doc, body);
        
        if (error) {
            server.send(400, "application/json", "{\"error\":\"Invalid JSON\"}");
            return;
        }
        
        if (saveSystemConfig(doc)) {
            server.send(200, "application/json", "{\"status\":\"success\"}");
        } else {
            server.send(500, "application/json", "{\"error\":\"Failed to save config\"}");
        }
    }
}

void WebConfigManager::handleAPIUsers() {
    DynamicJsonDocument doc(512);
    JsonArray users = doc.to<JsonArray>();
    
    // 添加示例用户
    JsonObject admin = users.createNestedObject();
    admin["username"] = "admin";
    admin["role"] = "administrator";
    
    String response;
    serializeJson(doc, response);
    server.send(200, "application/json", response);
}

void WebConfigManager::handleAPIDeviceInfo() {
    DynamicJsonDocument doc(512);
    doc["chip_id"] = String(ESP.getEfuseMac(), HEX);
    doc["flash_size"] = ESP.getFlashChipSize();
    doc["sdk_version"] = ESP.getSdkVersion();
    doc["free_heap"] = ESP.getFreeHeap();
    doc["cpu_freq"] = ESP.getCpuFreqMHz();
    
    // 修复：使用正确的重置原因函数
    doc["reset_reason"] = esp_reset_reason();
    
    String response;
    serializeJson(doc, response);
    server.send(200, "application/json", response);
}

// 配置管理方法
bool WebConfigManager::saveSystemConfig(const JsonDocument& config) {
    prefs.begin("system", false);
    String configStr;
    serializeJson(config, configStr);
    bool result = prefs.putString("config", configStr) > 0;
    prefs.end();
    return result;
}

bool WebConfigManager::loadSystemConfig(JsonDocument& config) {
    prefs.begin("system", true);
    String configStr = prefs.getString("config", "{}");
    prefs.end();
    
    DeserializationError error = deserializeJson(config, configStr);
    return !error;
}

bool WebConfigManager::saveNetworkConfig(const JsonDocument& config) {
    prefs.begin("network", false);
    String configStr;
    serializeJson(config, configStr);
    bool result = prefs.putString("config", configStr) > 0;
    prefs.end();
    return result;
}

bool WebConfigManager::loadNetworkConfig(JsonDocument& config) {
    prefs.begin("network", true);
    String configStr = prefs.getString("config", "{}");
    prefs.end();
    
    DeserializationError error = deserializeJson(config, configStr);
    return !error;
}

void WebConfigManager::loadConfiguration() {
    // 检查是否有默认用户配置，如果没有则创建
    prefs.begin("users", true);
    if (!prefs.isKey("admin_user")) {
        prefs.end();
        prefs.begin("users", false);
        prefs.putString("admin_user", "admin");
        prefs.putString("admin_pass", "admin");
    }
    prefs.end();
    
    // 加载其他配置...
}

