// =================================================================================================
// eModbus: Copyright 2020 by Michael Harwerth, Bert Melis and the contributors to ModbusClient
//               MIT license - see license.md for details
// =================================================================================================

// Example code to show the usage of the eModbus library. 
// Please refer to root/Readme.md for a full description.

// Note: this is an example for the "EASTRON SDM630 Modbus-V2" power meter!

// Includes: <Arduino.h> for Serial etc.
#include <Arduino.h>

// Include the header for the ModbusClient RTU style
#include "ModbusClientRTU.h"
#include "Logging.h"
#include <string>

// Definitions for this special case
#define RXPIN GPIO_NUM_16
#define TXPIN GPIO_NUM_17
// Modbus使能引脚，开发版自动使能，这里随意填写
#define REDEPIN GPIO_NUM_14
#define BAUDRATE 9600
#define FIRST_REGISTER 0x0000
// 传感器数量
#define NUM_VALUES 2
#define READ_INTERVAL 5000

bool data_ready = false;
float values[NUM_VALUES];
uint32_t request_time;

// 创建ModbusRTU客户端实例
// RS485模块没有半双工，因此需要带DE/RE引脚的参数
ModbusClientRTU MB(REDEPIN);

// 定义onData处理程序函数以接收常规响应，参数是接收到的响应消息和请求的令牌
void handleData(ModbusMessage response, uint32_t token) 
{
  // 打印功能码
  Serial.printf("Response: serverID=%d, FC=%d, Token=%08X, length=%d:\n", response.getServerID(), response.getFunctionCode(), token, response.size());

  // 打印十六进制字符串 格式【01 03 04 01 F3 00 C2】
  for(byte i = 0;i < response.size(); i ++ ){
    Serial.printf("%02X ", response[i]);
  }

  // 将两个字节的数据组合成一个16位的整数
  uint16_t temp_raw = (response[3] << 8) | response[4];
  uint16_t humi_raw = (response[5] << 8) | response[6];
  values[0] = temp_raw / 10.0f;
  values[1] = humi_raw / 10.0f;

  // 信号 "数据完成"
  request_time = token;
  data_ready = true;
}

// 定义onError处理程序函数以接收错误响应
// 参数是返回的错误代码和用户提供的令牌，用于标识引起请求的原因
void handleError(Error error, uint32_t token) 
{
  // ModbusError封装错误代码并为其提供可读的错误消息
  ModbusError me(error);
  LOG_E("Error response: %02X - %s\n", (int)me, (const char *)me);
}

// 初始化
void setup() {
// 初始化串口监视器
  Serial.begin(115200);
  while (!Serial) {}
  Serial.println("__ OK __");

// 设置Serial2 连接到 Modbus RTU
  RTUutils::prepareHardwareSerial(Serial2);
  Serial2.begin(BAUDRATE, SERIAL_8N1, RXPIN, TXPIN);

// 设置 ModbusRTU client. 
// - 提供onData处理函数
  MB.onDataHandler(&handleData);
// - 提供onError处理函数
  MB.onErrorHandler(&handleError);
// 消息超时设置为2000ms
  MB.setTimeout(2000);
// 启动ModbusRTU后台任务
  MB.begin(Serial2);
}

// 循环请求数据
void loop() {
  static unsigned long next_request = millis();

  // 是否需要发起另外一个请求
  if (millis() - next_request > READ_INTERVAL) {
    // 是
    data_ready = false;
    // 发出请求
    Error err = MB.addRequest((uint32_t)millis(), 1, READ_INPUT_REGISTER, FIRST_REGISTER, NUM_VALUES);
    if (err!=SUCCESS) {
      ModbusError e(err);
      LOG_E("Error creating request: %02X - %s\n", (int)e, (const char *)e);
    }
    // 保存当前时间以检查下一个周期
    next_request = millis();
  } else {
    // 否, 但可能会有另一个回应
    if (data_ready) {
      // 打印数据
      Serial.printf("Requested at %8.3fs:\n", request_time / 1000.0);
      for (uint8_t i = 0; i < NUM_VALUES; ++i) {
        Serial.printf("%04X: %8.3f\n", i + FIRST_REGISTER, values[i]);
      }
      Serial.printf("----------\n\n");
      data_ready = false;
    }
  }
}