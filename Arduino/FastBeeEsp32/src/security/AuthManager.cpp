#include "security/AuthManager.h"

// 创建实例
AuthManager authManager;

void setup() {
    // 初始化认证管理器
    if (!authManager.initialize()) {
        Serial.println("Failed to initialize auth manager!");
        return;
    }
    
    // 设置认证事件回调
    authManager.setAuthEventCallback([](const String& username, const String& event, const String& details) {
        Serial.println("Auth Event: " + username + " - " + event + " - " + details);
    });
}

void handleLogin() {
    // 用户登录
    AuthResult result = authManager.authenticate("admin", "password", "192.168.1.100", "Web Browser");
    
    if (result.success) {
        Serial.println("Login successful! Session: " + result.sessionId);
        
        // 保存会话令牌
        String sessionToken = result.sessionId;
        
        // 验证会话
        AuthResult verifyResult = authManager.verifySession(sessionToken);
        if (verifyResult.success) {
            Serial.println("Session is valid");
            
            // 检查权限
            if (authManager.checkSessionPermission(sessionToken, "system_config")) {
                Serial.println("User has system configuration permission");
            }
        }
        
        // 用户登出
        authManager.logout(sessionToken);
    } else {
        Serial.println("Login failed: " + result.message);
    }
}