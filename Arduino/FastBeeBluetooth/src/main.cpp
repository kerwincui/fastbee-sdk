/*
  蓝牙配网示例
*/

#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>
#include <HardwareSerial.h>
#include <ArduinoJson.h>
#include <WiFi.h>

BLEServer *pServer = NULL;
BLECharacteristic *pTxCharacteristic;
bool deviceConnected = false;
bool oldDeviceConnected = false;
bool configResult = false;
bool configBegin = false;
byte adCount = 0;

unsigned long previousMillis = 0; // 上一次更新LED的时间
const long interval = 300;
bool ledState = false; // LED当前状态

#define SERVICE_UUID "6E400001-B5A3-F393-E0A9-E50E24DCCA9F" // UART service UUID
#define CHARACTERISTIC_UUID_RX "6E400002-B5A3-F393-E0A9-E50E24DCCA9F"
#define CHARACTERISTIC_UUID_TX "6E400003-B5A3-F393-E0A9-E50E24DCCA9F"
#define STATEPIN GPIO_NUM_5

// 配网
bool wifiPW(String sid, String pwd)
{
  WiFi.begin(sid.c_str(), pwd.c_str());
  int count = 0;
  delay(1000);
  while (WiFi.status() != WL_CONNECTED)
  {
    Serial.print(".");
    delay(500);
    count++;
    if (count > 20)
    {
      Serial.println();
      Serial.println("信息：配网失败");
      return false;
    }
  }
  Serial.println();
  Serial.println("信息：配网成功");
  return true;
}

// 控制指示灯状态
void ledStatus(bool status) {
  pinMode(STATEPIN, OUTPUT);
  if (status) {
    digitalWrite(STATEPIN, HIGH);
  } else {
    digitalWrite(STATEPIN, LOW);
  }
}


// 初始化联网
bool init_wifi()
{
  int count = 0;
  WiFi.begin();
  while (WiFi.status() != WL_CONNECTED)
  {
    Serial.print(".");
    delay(500);
    count++;
    if (count == 20)
    {
      return false;
    }
  }
  return true;
}

// 蓝牙服务端回调函数
class MyServerCallbacks : public BLEServerCallbacks
{
  void onConnect(BLEServer *pServer)
  {
    deviceConnected = true;
    Serial.println("信息：设备连接成功");
  };

  void onDisconnect(BLEServer *pServer)
  {
    deviceConnected = false;
    Serial.println("信息：设备已断开");
  }
};

// 蓝牙特征码回调函数
class MyCallbacks : public BLECharacteristicCallbacks
{
  void onWrite(BLECharacteristic *pCharacteristic)
  {
    std::string rxValue = pCharacteristic->getValue();

    if (rxValue.length() > 0)
    {
      Serial.print("信息：接收到数据：");
      Serial.print(rxValue.c_str());
      Serial.println();

      if (rxValue.find("ssid") != std::string::npos)
      {
        StaticJsonDocument<200> doc;
        DeserializationError error = deserializeJson(doc, rxValue);
        if (error)
        {
          Serial.println("错误：数据格式错误"); // 用于调试
          configResult = false;
        }
        else
        {
          String sid = doc["ssid"];
          String pwd = doc["password"];
          if (sid != "null")
          {
            Serial.printf("SSID:%s\r\n", sid); // 用于调试
            if (pwd == "null")
            {
              pwd = "";
            }
            Serial.printf("PAWD:%s\r\n", pwd); // 用于调试
            if (wifiPW(sid, pwd))
            {
              configResult = true;
              ledStatus(false);
            }else
            {
              Serial.println("错误：连接Wifi失败"); // 用于调试
              configResult = false;
            }
            // 开始广播
            adCount = 0;
            configBegin = true;
          }
          else
          {
            Serial.println("错误：未识别到wifi数据"); // 用于调试
            configResult = false;
          }
        }
      }
      else
      {
        Serial.println("错误：未识别到正确的指令"); // 用于调试
        configResult = false;
      }
    }
  }
};

void setup()
{
  Serial.begin(115200);

  // 创建蓝牙服务端
  BLEDevice::init("FBDevice8");
  pServer = BLEDevice::createServer();
  pServer->setCallbacks(new MyServerCallbacks());

  // 创建蓝牙服务
  BLEService *pService = pServer->createService(SERVICE_UUID);

  // 创建蓝牙特征码（发送）
  pTxCharacteristic = pService->createCharacteristic(CHARACTERISTIC_UUID_TX, BLECharacteristic::PROPERTY_NOTIFY);
  pTxCharacteristic->addDescriptor(new BLE2902());

  // 创建蓝牙特征码（接收）
  BLECharacteristic *pRxCharacteristic = pService->createCharacteristic(CHARACTERISTIC_UUID_RX, BLECharacteristic::PROPERTY_WRITE);
  pRxCharacteristic->setCallbacks(new MyCallbacks());

  // 启动蓝牙服务
  pService->start();

  // 启动广播
  pServer->getAdvertising()->start();
  // pServer->startAdvertising();
  Serial.println("Waiting a client connection to notify...");

  // 配置状态灯
  pinMode(STATEPIN, OUTPUT);

  // 初始化配网
  if (init_wifi())
  {
    Serial.println();
    Serial.println("信息：wifi连接成功");
  }
  else
  {
    Serial.println();
    Serial.println("信息：wifi连接失败请使用蓝牙配网");
  }
}

void loop()
{

  // 灯闪烁
  if(!configResult){
    unsigned long currentMillis = millis();
    // 检查是否达到了闪烁间隔
    if (currentMillis - previousMillis >= interval) {
      // 保存上次更新的时间
      previousMillis = currentMillis;

      // 切换LED状态
      ledState = !ledState;
      digitalWrite(STATEPIN, ledState);
    }
  }

  // 广播配网结果
  if (configBegin && adCount < 10) {
    std::string txValue = configResult ? "true" : "false";
    pTxCharacteristic->setValue(txValue);
    pTxCharacteristic->notify();
    adCount ++ ;
    delay(100);  // bluetooth stack will go into congestion, if too many packets are sent
  }


  // disconnecting
  if (!deviceConnected && oldDeviceConnected)
  {
    delay(500);                  // give the bluetooth stack the chance to get things ready
    pServer->startAdvertising(); // restart advertising
    Serial.println("start advertising");
    oldDeviceConnected = deviceConnected;
  }

  // connecting
  if (deviceConnected && !oldDeviceConnected)
  {
    // do stuff here on connecting
    oldDeviceConnected = deviceConnected;
  }
}
