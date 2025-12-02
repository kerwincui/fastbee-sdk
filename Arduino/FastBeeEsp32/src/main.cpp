#include "Core/FastBeeFramework.h"

FastBeeFramework fastBee;

void setup() {
    Serial.begin(115200);
    
    if (!fastBee.initialize()) {
        Serial.println("Failed to initialize FastBee framework!");
        while(1) { delay(1000); }
    }
    
    Serial.println("FastBee IoT Platform started successfully");
    Serial.println("Copyright © FastBee IoT Platform");
}

void loop() {
    fastBee.run();
    delay(10);       // 防止Watchdog触发，短暂延迟避免占用过多cpu
}