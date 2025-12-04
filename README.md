[![gitee投票](https://gitee.com/beecue/fastbee/raw/master/images/banner1.png)](https://gitee.com/activity/2025opensource?ident=IKKZS9)

FastBee SDK 是一个面向物联网设备开发的开源开发工具包，支持多种硬件平台和通信协议，旨在帮助开发者快速构建物联网应用。

---

### 项目结构

- **Arduino** - Arduino 相关示例（C++）
  - `Arduino-ESP32` - ESP32 开发示例
  - `Arduino-ESP8266` - ESP8266 开发示例
  - `FastBeeArduino` - 核心功能实现
  - `FastBeeBluetooth` - 蓝牙通信示例
  - `FastBeeGateway` - 网关功能实现
  - `FastbeeModbus` - Modbus 协议示例
  - `FastBeeEsp32` - 整合示例，[FastBee-Arduino硬件开发框架](https://gitee.com/beecue/fastbee-sdk/tree/master/Arduino/FastBeeEsp32)

- **ESP-IDF** - ESP-IDF 开发示例
  - `esp_fastbee_aliyun` - 阿里云物联网平台对接示例

- **RaspberryPi** - 树莓派开发示例（Python）

- **合宙** - 合宙芯片开发示例（Lua 和 C）

---

### 功能特性

- **多协议支持**：MQTT、HTTP、CoAP、Modbus、TCP 0x00
- **OTA 升级**：支持远程固件更新
- **设备配网**：支持多种配网方式（AP 模式、蓝牙配网等）
- **数据加密**：支持 AES、Base64 编码等安全机制
- **设备管理**：支持设备认证、权限控制、日志管理等功能
- **跨平台支持**：支持 Arduino、ESP-IDF、Raspberry Pi、合宙芯片等平台


![](https://gitee.com/beecue/fastbee-sdk/raw/master/Arduino/FastBeeEsp32/device.png)

|空气检测仪|   物联网开发板 |  Air724开发板 |  智能开关| [查看更多>>](https://fastbee.cn/doc/device/)  |
|  :----:  | :----------:  |:----------:  |:----------:  |:----------:  |
| ![](https://oscimg.oschina.net/oscnet/up-ad98a81677e5e68d660866770e3266ca4cf.png) | ![](https://oscimg.oschina.net/oscnet/up-68caf860d0659444e73f42717a03d2fdf72.png) | ![](https://oscimg.oschina.net/oscnet/up-cf690f6058042dccb567ff382ea9432ebab.png) |![](https://oscimg.oschina.net/oscnet/up-c4a7971510127324d6566dd6ea95d571483.jpg) | ![](https://oscimg.oschina.net/oscnet/up-4ce09be3599e3ff7ed91fe182572abd258b.jpg) | 
