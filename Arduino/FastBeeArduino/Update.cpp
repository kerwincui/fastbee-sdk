/*********************************************************************
 * function： 设备OTA升级
 * board:     esp8266 core for arduino v3.0.2
 * library：  PubSubClient2.8.0  & ArduinoJson6.19.1 & OneButton2.0.4
 * source:    https://gitee.com/kerwincui/fastbee
 * copyright: FastBee and kerwincui all rights reserved.
 ********************************************************************/

#include "Update.h"

int otaTaskId = 0;  // OTA升级任务ID

void initUpdate(){
  ESPhttpUpdate.setClientTimeout(2000);  // default was 8000
}

void updateStarted() {
  printMsg("开始Http固件升级");
}

void updateFinished() {
  // 发布设备升级完成
  StaticJsonDocument<128> doc;
  doc["taskId"] = otaTaskId;
  doc["version"] = (String)firmwareVersion;
  doc["status"] = 3;  // 升级完成
  Serial.println();
  printMsg("主题为:/" + (String)deviceNum + sOtaReplayTopic);
  printMsg("发布设备升级完成信息:");
  serializeJson(doc, Serial);
  String output;
  serializeJson(doc, output);
  connectMqtt();
  publishOtaProgress(output);
  printMsg("固件升级完成");
  // 灯闪烁，同时延时保证主题发布完成，待测试
  blink();
}

void updateProgress(int cur, int total) {
  int progress=cur*100/total;
  Serial.println();
  printMsg("固件大小：" + (String)total + ",已下载：" + (String)cur + ",升级进度：" + (String)progress);
  // 发布设备升级进度
  StaticJsonDocument<128> doc;
  doc["taskId"] = otaTaskId;
  doc["progress"] = progress;
  doc["version"] = (String)firmwareVersion;
  doc["status"] = 2;  // 升级中
  printMsg("主题为:/" + (String)deviceNum + sOtaReplayTopic);
  printMsg("发布设备升级进度信息:");
  serializeJson(doc, Serial);
  String output;
  serializeJson(doc, output);
  connectMqtt();
  publishOtaProgress(output);
  // 灯闪烁
  blink();
}

void updateError(int err) {
  // 发布设备升级失败
  StaticJsonDocument<128> doc;
  doc["taskId"] = otaTaskId;
  doc["version"] = (String)firmwareVersion;
  doc["status"] = 4;  // 升级失败
  Serial.println();
  printMsg("主题为:/" + (String)deviceNum + sOtaReplayTopic);
  printMsg("发布设备升级失败信息:");
  serializeJson(doc, Serial);
  String output;
  serializeJson(doc, output);
  connectMqtt();
  publishOtaProgress(output);
  printMsg("Http固件升级失败，错误代码：" + err);
}

void updateBegin(String url){
    // 回调通知
    ESPhttpUpdate.onStart(updateStarted);
    ESPhttpUpdate.onEnd(updateFinished);
    ESPhttpUpdate.onProgress(updateProgress);
    ESPhttpUpdate.onError(updateError);

    printMsg("下载固件并升级中....");
    t_httpUpdate_return ret = ESPhttpUpdate.update(wifiClient, url);

    switch (ret) {
      case HTTP_UPDATE_FAILED: 
        Serial.printf("HTTP_UPDATE_FAILD Error (%d): %s\n", ESPhttpUpdate.getLastError(), ESPhttpUpdate.getLastErrorString().c_str()); 
        break;
      case HTTP_UPDATE_NO_UPDATES: 
        Serial.println("HTTP_UPDATE_NO_UPDATES"); 
        break;
      case HTTP_UPDATE_OK: 
        Serial.println("HTTP_UPDATE_OK"); 
        break;
    }
}



