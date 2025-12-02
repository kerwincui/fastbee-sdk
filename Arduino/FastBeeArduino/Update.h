/*********************************************************************
 * function： 设备OTA升级
 * board:     esp8266 core for arduino v3.0.2
 * library：  PubSubClient2.8.0  & ArduinoJson6.19.1 & OneButton2.0.4
 * source:    https://gitee.com/kerwincui/fastbee
 * copyright: FastBee and kerwincui all rights reserved.
 ********************************************************************/

#ifndef _UPDATE_H
#define _UPDATE_H

#include <Arduino.h>
#include <ESP8266HTTPClient.h>
#include <ESP8266httpUpdate.h>
#include "Config.h"
#include "Mqtt.h"
#include "Auth.h"

extern int otaTaskId;       // OTA升级任务ID

// 开始OTA升级
void updateBegin(String upgradeUrl);

#endif
