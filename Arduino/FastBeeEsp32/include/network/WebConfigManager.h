#ifndef WEB_CONFIG_MANAGER_H
#define WEB_CONFIG_MANAGER_H

#include <WebServer.h>
#include <ArduinoJson.h>
#include <Preferences.h>
#include <LittleFS.h>

class WebConfigManager {
private:
    WebServer server;
    Preferences prefs;

    bool isRunning;            //服务器运行状态
    
    // 认证状态
    bool isAuthenticated();
    bool checkAuth(const String& username, const String& password);
    
    // Web路由处理
    void handleRoot();
    void handleLogin();
    void handleLogout();
    void handleSystemConfig();
    void handleNetworkConfig();
    void handleUserManagement();
    void handleDeviceMonitor();
    void handleOTAUpdate();
    void handleProtocolConfig();
    
    // API端点
    void handleAPIStatus();
    void handleAPIConfig();
    void handleAPIUsers();
    void handleAPIDeviceInfo();
    
    // HTML页面生成
    String generateLoginPage();
    String generateDashboardPage();
    String generateSystemConfigPage();
    String generateNetworkConfigPage();
    String generateUserManagementPage();
    String generateDeviceMonitorPage();
    String generateOTAUpdatePage();
    String generateProtocolConfigPage();
    
    // 文件服务方法 
    bool serveFile(const String& path, const String& contentType = "text/html");
    String readHTMLFile(const String& filename);
    bool replacePlaceholders(String& content, const std::vector<std::pair<String, String>>& replacements);
    void setupRoutes();
    void loadConfiguration();
    
public:
    WebConfigManager();

     /**
     * @brief 初始化Web配置管理器
     * @return 初始化是否成功
     */
    bool initialize(); 

    /**
     * @brief 优雅关闭Web服务器和清理资源
     */
    void shutdown();

    void handleClient();
    
    // 配置管理
    bool saveSystemConfig(const JsonDocument& config);
    bool loadSystemConfig(JsonDocument& config);
    bool saveNetworkConfig(const JsonDocument& config);
    bool loadNetworkConfig(JsonDocument& config);

    WebServer* getWebServer();
};

#endif