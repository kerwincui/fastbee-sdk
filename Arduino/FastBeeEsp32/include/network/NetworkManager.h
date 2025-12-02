#ifndef NETWORK_MANAGER_H
#define NETWORK_MANAGER_H

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <ArduinoJson.h>
#include <Preferences.h>
#include "../core/SystemConstants.h"

// 前向声明（减少头文件包含、避免循环依赖，编译更快）
class LoggerSystem;

/**
 * @brief WiFi工作模式枚举
 */
enum class WiFiMode {
    STA_ONLY = 0,    // 仅站模式
    AP_ONLY = 1,     // 仅AP模式
    AP_STA = 2       // 同时支持AP和站模式
};

/**
 * @brief IP配置方式枚举
 */
enum class IPConfigType {
    DHCP = 0,        // 动态IP
    STATIC = 1       // 静态IP
};

/**
 * @brief 网络连接状态枚举
 */
enum class NetworkStatus {
    DISCONNECTED = 0,
    CONNECTING = 1,
    CONNECTED = 2,
    CONNECTION_FAILED = 3,
    AP_MODE = 4
};

/**
 * @brief WiFi配置结构体
 */
struct WiFiConfig {
    // 基本配置
    WiFiMode mode = WiFiMode::AP_STA;
    String deviceName = SystemInfo::DEFAULT_DEVICE_NAME;
    
    // AP模式配置
    String apSSID = Network::DEFAULT_AP_SSID;
    String apPassword = Network::DEFAULT_AP_PASSWORD;
    uint8_t apChannel = Network::DEFAULT_AP_CHANNEL;
    bool apHidden = Network::DEFAULT_AP_HIDDEN;
    uint8_t apMaxConnections = Network::DEFAULT_AP_MAX_CONNECTIONS;
    
    // STA模式配置
    String staSSID = "";
    String staPassword = "";
    IPConfigType ipConfigType = IPConfigType::DHCP;
    
    // 静态IP配置
    String staticIP = "";
    String gateway = "";
    String subnet = "";
    String dns1 = "";
    String dns2 = "";
    
    // 高级配置
    uint32_t connectTimeout = Network::WIFI_CONNECT_TIMEOUT;
    uint32_t reconnectInterval = Network::WIFI_RECONNECT_INTERVAL;
    uint8_t maxReconnectAttempts = Network::MAX_WIFI_RECONNECT_ATTEMPTS;
    
    // 自定义域名
    String customDomain = Network::CUSTOM_DOMAIN;
    bool enableMDNS = true;
    bool enableDNS = true;
};

/**
 * @brief 网络状态信息结构体
 */
struct NetworkStatusInfo {
    NetworkStatus status = NetworkStatus::DISCONNECTED;
    String ssid = "";
    String ipAddress = "";
    String macAddress = "";
    int32_t rssi = 0;
    uint8_t reconnectAttempts = 0;
    unsigned long lastConnectionTime = 0;
    unsigned long uptime = 0;
    bool internetAvailable = false;
    
    // AP模式信息
    uint8_t apClientCount = 0;
    String apIPAddress = "";
};

/**
 * @brief 网络事件回调函数类型
 */
typedef std::function<void(NetworkStatus status, const String& message)> NetworkEventCallback;

/**
 * @brief 网络管理器类
 * 
 * 负责管理ESP32的网络连接，包括：
 * - WiFi STA和AP模式管理
 * - 网络配置的加载和保存
 * - 自动重连机制
 * - 网络状态监控
 * - 自定义域名支持
 * - mDNS服务
 */
class NetworkManager {
private:
    // 配置和状态
    WiFiConfig wifiConfig;
    NetworkStatusInfo statusInfo;
    Preferences preferences;
    
    // 网络服务
    DNSServer dnsServer;
    WebServer* webServer;
    LoggerSystem* logger;
    
    // 连接管理
    unsigned long lastReconnectAttempt;
    unsigned long lastStatusUpdate;
    bool autoReconnectEnabled;
    bool isInitialized;
    
    // 事件回调
    NetworkEventCallback connectionCallback;
    NetworkEventCallback disconnectionCallback;
    
    // DNS和mDNS
    bool dnsServerStarted;
    bool mdnsStarted;
    
    /**
     * @brief 初始化文件系统
     * @return 初始化是否成功
     */
    bool initializeFileSystem();
    
    /**
     * @brief 加载网络配置
     * @return 加载是否成功
     */
    bool loadNetworkConfig();
    
    /**
     * @brief 保存网络配置
     * @return 保存是否成功
     */
    bool saveNetworkConfig();
    
    /**
     * @brief 启动AP模式
     * @return 启动是否成功
     */
    bool startAPMode();
    
    /**
     * @brief 停止AP模式
     */
    void stopAPMode();
    
    /**
     * @brief 连接到WiFi网络
     * @return 连接是否成功
     */
    bool connectToWiFi();
    
    /**
     * @brief 断开WiFi连接
     */
    void disconnectWiFi();
    
    /**
     * @brief 配置静态IP
     * @return 配置是否成功
     */
    bool configureStaticIP();
    
    /**
     * @brief 启动mDNS服务
     * @return 启动是否成功
     */
    bool startMDNS();
    
    /**
     * @brief 停止mDNS服务
     */
    void stopMDNS();
    
    /**
     * @brief 启动DNS服务器
     * @return 启动是否成功
     */
    bool startDNSServer();
    
    /**
     * @brief 停止DNS服务器
     */
    void stopDNSServer();
    
    /**
     * @brief 处理网络事件
     * @param event WiFi事件
     */
    void handleWiFiEvent(WiFiEvent_t event);
    
    /**
     * @brief 更新网络状态信息
     */
    void updateStatusInfo();
    
    /**
     * @brief 尝试重新连接
     */
    void attemptReconnect();
    
    /**
     * @brief 触发连接事件
     * @param status 网络状态
     * @param message 事件消息
     */
    void triggerEvent(NetworkStatus status, const String& message);

public:
    /**
     * @brief 构造函数
     * @param webServerPtr Web服务器指针
     * @param loggerPtr 日志系统指针
     */
    NetworkManager(WebServer* webServerPtr = nullptr, LoggerSystem* loggerPtr = nullptr);
    
    /**
     * @brief 析构函数
     */
    ~NetworkManager();
    
    /**
     * @brief 初始化网络管理器
     * @return 初始化是否成功
     */
    bool initialize();
    
    /**
     * @brief 更新网络状态（需要在主循环中调用）
     */
    void update();
    
    /**
     * @brief 获取网络状态信息
     * @return 网络状态信息
     */
    NetworkStatusInfo getStatusInfo() const;
    
    /**
     * @brief 获取WiFi配置
     * @return WiFi配置
     */
    WiFiConfig getConfig() const;
    
    /**
     * @brief 更新WiFi配置
     * @param newConfig 新的WiFi配置
     * @param saveToStorage 是否保存到存储
     * @return 更新是否成功
     */
    bool updateConfig(const WiFiConfig& newConfig, bool saveToStorage = true);
    
    /**
     * @brief 扫描可用的WiFi网络
     * @return 扫描结果JSON字符串
     */
    String scanNetworks();
    
    /**
     * @brief 手动连接到指定网络
     * @param ssid 网络SSID
     * @param password 网络密码
     * @return 连接是否成功
     */
    bool connectToNetwork(const String& ssid, const String& password);
    
    /**
     * @brief 手动断开网络连接
     */
    void disconnectNetwork();
    
    /**
     * @brief 重启网络连接
     * @return 重启是否成功
     */
    bool restartNetwork();
    
    /**
     * @brief 检查互联网连接
     * @return 互联网是否可用
     */
    bool checkInternetConnection();
    
    /**
     * @brief 设置连接事件回调
     * @param callback 回调函数
     */
    void setConnectionCallback(NetworkEventCallback callback);
    
    /**
     * @brief 设置断开连接事件回调
     * @param callback 回调函数
     */
    void setDisconnectionCallback(NetworkEventCallback callback);
    
    /**
     * @brief 启用/禁用自动重连
     * @param enabled 是否启用
     */
    void setAutoReconnect(bool enabled);
    
    /**
     * @brief 获取网络配置的JSON表示
     * @return JSON字符串
     */
    String getConfigJSON();
    
    /**
     * @brief 从JSON更新网络配置
     * @param jsonConfig JSON配置字符串
     * @return 更新是否成功
     */
    bool updateConfigFromJSON(const String& jsonConfig);
    
    /**
     * @brief 重置为默认配置
     * @return 重置是否成功
     */
    bool resetToDefaults();
    
    /**
     * @brief 获取网络统计信息
     * @return 统计信息JSON字符串
     */
    String getStatistics();
    
    // 静态工具方法
public:
    /**
     * @brief 验证IP地址格式
     * @param ip IP地址字符串
     * @return 是否有效
     */
    static bool isValidIP(const String& ip);
    
    /**
     * @brief 验证子网掩码格式
     * @param subnet 子网掩码字符串
     * @return 是否有效
     */
    static bool isValidSubnet(const String& subnet);
    
    /**
     * @brief 获取MAC地址
     * @return MAC地址字符串
     */
    static String getMACAddress();
    
    /**
     * @brief 获取芯片ID
     * @return 芯片ID字符串
     */
    static String getChipID();
    
    /**
     * @brief 信号强度转百分比
     * @param rssi RSSI值
     * @return 百分比(0-100)
     */
    static uint8_t rssiToPercentage(int32_t rssi);
    
    /**
     * @brief 获取当前WiFi模式字符串
     * @return 模式字符串
     */
    static String getWiFiModeString();

    /**
     * @brief 完全断开所有网络连接并停止所有网络服务
     * 
     * 这个函数会：
     * 1. 停止DNS服务器
     * 2. 停止mDNS服务
     * 3. 停止AP模式
     * 4. 断开WiFi连接
     * 5. 重置所有状态信息
     * 6. 禁用自动重连
     */
    void disconnect();
};

#endif 