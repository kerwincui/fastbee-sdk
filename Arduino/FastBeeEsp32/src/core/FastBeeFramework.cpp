/**
 *@description: 
 *@author: kerwincui
 *@copyright:FastBee All rights reserved.
 *@date: 2025-12-02 17:28:57
 */

#include "core/FastBeeFramework.h"
#include "systems/LoggerSystem.h"
#include "network/NetworkManager.h"
#include "network/WebConfigManager.h"
#include "network/OTAManager.h"
#include "systems/TaskManager.h"
#include "systems/HealthMonitor.h"
#include "security/UserManager.h"
#include "security/AuthManager.h"
#include "protocols/ProtocolManager.h"
#include "systems/ConfigStorage.h"
#include "utils/TimeUtils.h"

FastBeeFramework::FastBeeFramework() {
    systemInitialized = false;
    lastHealthCheck = 0;
    
    // 初始化子系统指针
    network = new NetworkManager();
    webConfig = new WebConfigManager();
    ota = new OTAManager(webConfig->getWebServer());
    taskManager = new TaskManager();
    healthMonitor = new HealthMonitor();
    userManager = new UserManager();
    authManager = new AuthManager();
    protocolManager = new ProtocolManager();
}

// 类中定义的析构函数，用于释放函数对象占用的资源
FastBeeFramework::~FastBeeFramework() {
    shutdown();
    
    delete network;
    delete webConfig;
    delete ota;
    delete taskManager;
    delete healthMonitor;
    delete userManager;
    delete authManager;
    delete protocolManager;
}

bool FastBeeFramework::initialize() {
    if (systemInitialized) {
        LOG_WARNING("Framework already initialized");
        return true;
    }    
    Serial.println("Initializing FastBee IoT Platform...");

    // 初始化配置存储（littleFS和PreferenceS)
    if (!ConfigStorage::initialize()) {
        Serial.println("Failed to initialize config storage!");
        return false;
    }
    Serial.println("Config storage system initialized");
    
    // 初始化日志,使用宏定义（更简洁）
    if(!LOGGER.initialize()){
        Serial.println("Failed to initialize logger system!");
        return false;
    }
    LOGGER.setLogLevel(LOG_DEBUG);
    LOG_INFO("Logger system initialized");

    
    
    // 初始化各个子系统
    if (!network->initialize()) {
        LOG_ERROR("Failed to initialize network");
        return false;
    }
    
    if (!webConfig->initialize()) {
        LOG_ERROR("Failed to initialize web config");
        return false;
    }
    
    if (!ota->initialize()) {
        LOG_ERROR("Failed to initialize OTA manager");
        return false;
    }
    
    if (!taskManager->initialize()) {
        LOG_ERROR("Failed to initialize task manager");
        return false;
    }
    
    if (!healthMonitor->initialize()) {
        LOG_ERROR("Failed to initialize health monitor");
        return false;
    }
    
    if (!userManager->initialize()) {
        LOG_ERROR("Failed to initialize user manager");
        return false;
    }

    // 初始化认证管理器
    if (!authManager->initialize()) {
        LOG_ERROR("Failed to initialize auth manager!");
        return false;
    }
    
    if (!protocolManager->initialize()) {
        LOG_ERROR("Failed to initialize protocol manager");
        return false;
    }
    
    // 添加系统任务
    taskManager->addTask("health_check", [](void* param) {
        FastBeeFramework* framework = (FastBeeFramework*)param;
        framework->healthMonitor->update();
    }, this, 30000); // 每30秒检查一次
    
    taskManager->addTask("web_client_handler", [](void* param) {
        WebConfigManager* webConfig = (WebConfigManager*)param;
        webConfig->handleClient();
    }, webConfig, 100); // 每100ms处理Web客户端
    
    systemInitialized = true;
    LOG_INFO("FastBee IoT Platform initialized successfully");
    LOG_INFO("Copyright © FastBee IoT Platform");
    
    return true;
}

void FastBeeFramework::run() {
    if (!systemInitialized) {
        return;
    }
    
    // 执行任务调度
    taskManager->run();
    
    // 定期健康检查（除了任务调度中的检查外）
    unsigned long currentTime = millis();
    if (currentTime - lastHealthCheck > 60000) { // 每分钟额外检查一次
        SystemHealth health = healthMonitor->getHealthStatus();
        if (!healthMonitor->isSystemHealthy()) {
            LOG_WARNING("System health check failed: " + healthMonitor->getHealthReport());
        }
        lastHealthCheck = currentTime;
    }
}

void FastBeeFramework::shutdown() {
    if (!systemInitialized) {
        return;
    }
    
    LOG_INFO("Shutting down FastBee IoT Platform...");
    
    // 关闭各个子系统
    protocolManager->shutdown();
    userManager->saveUsersToConfig();
    webConfig->shutdown();
    network->disconnect();
    
    systemInitialized = false;
    LOG_INFO("FastBee IoT Platform shutdown complete");
}