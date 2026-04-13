[English](./README.en.md) | [中文](./README.md)

FastBee SDK is an open-source development toolkit for IoT devices. It supports multiple hardware platforms and communication protocols, helping developers build IoT applications quickly.

---

### Project Structure

- **Arduino** - Arduino-related examples (C++)
  - `Arduino-ESP32` - ESP32 development examples
  - `Arduino-ESP8266` - ESP8266 development examples
  - `FastBeeArduino` - Core feature implementation
  - `FastBeeBluetooth` - Bluetooth communication examples
  - `FastBeeGateway` - Gateway feature implementation
  - `FastbeeModbus` - Modbus protocol examples
  - `FastBeeEsp32` - Integrated example, [FastBee-Arduino hardware development framework](https://gitee.com/beecue/fastbee-sdk/tree/master/Arduino/FastBeeEsp32)

- **ESP-IDF** - ESP-IDF development examples
  - `esp_fastbee_aliyun` - Example integration with Alibaba Cloud IoT Platform

- **RaspberryPi** - Raspberry Pi development examples (Python)

- **Ai-Thinker** - Ai-Thinker chip development examples (Lua and C)

---

### Features

- **Multi-protocol support**: MQTT, HTTP, CoAP, Modbus, TCP 0x00
- **OTA upgrade**: Supports remote firmware updates
- **Device provisioning**: Supports multiple network configuration methods, including AP mode and Bluetooth provisioning
- **Data encryption**: Supports security mechanisms such as AES and Base64 encoding
- **Device management**: Supports device authentication, permission control, and log management
- **Cross-platform support**: Supports Arduino, ESP-IDF, Raspberry Pi, Ai-Thinker chips, and more

![](https://gitee.com/beecue/fastbee-sdk/raw/master/Arduino/FastBeeEsp32/device.png)

| Air Quality Detector | IoT Development Board | Air724 Development Board | Smart Switch | [View More >>](https://fastbee.cn/doc/device/) |
| :----: | :----------: | :----------: | :----------: | :----------: |
| ![](https://oscimg.oschina.net/oscnet/up-ad98a81677e5e68d660866770e3266ca4cf.png) | ![](https://oscimg.oschina.net/oscnet/up-68caf860d0659444e73f42717a03d2fdf72.png) | ![](https://oscimg.oschina.net/oscnet/up-cf690f6058042dccb567ff382ea9432ebab.png) | ![](https://oscimg.oschina.net/oscnet/up-c4a7971510127324d6566dd6ea95d571483.jpg) | ![](https://oscimg.oschina.net/oscnet/up-4ce09be3599e3ff7ed91fe182572abd258b.jpg) |
