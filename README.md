# ESP32 嵌入式开发代码合集（蓝蜻蜓）

> 2024.08 – 2025.05 期间，基于 ESP32 开发板与 PlatformIO 完成的 **16 个可编译工程**，按功能分为 **4 大类**整理。内容包括 GPIO/PWM、传感器采集、OLED 显示、AP 配网、NTP 对时、HTTP 天气 API、BLE 通信与 MQTT 云平台远程控制。
>
> 这是一份真实的学习与开发记录：从点灯、读按键开始，逐步做到「传感器采集 + 本地显示 + 云端上报 + 远程控制」的完整物联网终端。

---

## 技术栈

| 层次 | 技术 |
| --- | --- |
| 硬件平台 | ESP32（PlatformIO `platform = espressif32`，`board = featheresp32`） |
| 开发语言 | C / C++（Arduino 框架） |
| 板级外设 | GPIO、LEDC PWM、ADC、I2C（SSD1306 OLED）、DHT11 温湿度、舵机（ESP32Servo） |
| 网络通信 | WiFi STA/AP、DNSServer 强制门户配网、WebServer、HTTPClient、NTP、BLE（GATT Server） |
| 物联网协议 | MQTT（PubSubClient）+ ArduinoJson，对接新大陆云平台 |
| 工程工具 | PlatformIO（`platformio.ini` 管理依赖，如 Adafruit SSD1306、DHT sensor library） |

---

## 一、基础外设与 IO（4 个工程）

| 工程 | 实现功能 | 关键技术点 |
| --- | --- | --- |
| `LED_Test_01` | 4 路 LED（GPIO 14/27/26/33）依次点亮再依次熄灭 | GPIO 输出、时序控制 |
| `Single_Led_breathe_03` | 单路 LED 呼吸灯，亮度平滑渐变 | LEDC PWM（`ledcSetup` / `ledcAttachPin` / `ledcWrite`），8 位占空比、128 Hz |
| `KEY_02` | 两个上拉按键分别翻转两路 LED 状态 | `INPUT_PULLUP`、延时消抖、松开检测 |
| `OLED` | SSD1306 128×64 OLED 显示测试 | I2C（SDA=21, SCL=22, 100 kHz）、Adafruit_SSD1306 |

## 二、传感器采集与本地/Web 显示（2 个工程）

| 工程 | 实现功能 | 关键技术点 |
| --- | --- | --- |
| `DHT11_OLED_USART` | 周期性读取 DHT11 温湿度与 ADC 光照，OLED 分区显示并串口打印 | `DHT_Unified` 传感器事件、ADC 采样换算电压与光照值、I2C OLED 排版 |
| `AP_Web_show_DHT11` | ESP32 开启 AP 热点，手机/电脑连上后访问 80 端口网页查看温湿度 | `WiFi.softAP`、`WiFiServer(80)`、手写 HTTP 响应报文、HTML 页面输出 |

## 三、WiFi 配网与 NTP 网络应用（4 个工程）

| 工程 | 实现功能 | 关键技术点 |
| --- | --- | --- |
| `wifi_connect` | 无路由器密码预置情况下的 AP 配网：开启热点 + DNS 劫持强制门户，网页扫描/提交 WiFi 账号密码并持久化，长按按键清除配置 | `DNSServer`、`WebServer`、Captive Portal、HTTP POST 表单处理、Preferences 存储、长按复位 |
| `02_SEP32_Web_WIFI_DHT11` | 在配网基础上接入 OLED，联网后通过 NTP 获取时间并显示日期/时间/星期；长按 GPIO32 清空配网信息并重启 | WiFi 配网模块复用、NTP（`configTime` + UTC+8）、I2C OLED 时钟界面 |
| `time` | WiFi 连接 + NTP 对时，OLED 显示日期/时间/星期，同时通过 Serial2 输出格式化时间，定时清屏 | `strftime` 时间格式化、双串口输出、OLED 屏幕保护 |
| `xinzhi_app` | 每 30 秒调用心知天气 HTTP API 获取佛山实时天气与温度，解析 JSON 后在 OLED 显示时间、温度和天气图标 | `HTTPClient` GET、`DynamicJsonDocument` 解析、NTP 对时、点阵位图显示 |

## 四、蓝牙与 MQTT 云平台（4 个工程）

| 工程 | 实现功能 | 关键技术点 |
| --- | --- | --- |
| `Bluetooth` | 建立 BLE UART 服务（Nordic 串口服务 UUID），支持连接/断开回调，连接后周期性 Notify 发送数据，并接收 Write 特征数据 | `BLEDevice` / `BLEServer` / `BLECharacteristic`、`BLE2902` 描述符、连接状态回调 |
| `Esp32_connect_newland` | 综合环境监测终端：DHT11 + ADC 光照 + OLED 中文菜单 + 按键本地控灯 + MQTT 上报温湿度/光照/灯状态 + 云端远程控灯 + 定时策略（00:30 熄灯与关屏、23:00 开灯、09:00 开屏、06:00 重启） | WiFi STA 自动重连、MQTT 发布/订阅、ArduinoJson 组包解包、汉字点阵字模、OLED 电源命令 `0xAE/0xAF`、定时状态机、断线重启 |
| `LED_TIMER_11.05` | 上一工程的定时增强版：增加云端远程开关 OLED 屏幕、按时间自动切换灯光/屏幕保护、MQTT 断线与 WiFi 断开自动恢复 | 同上 + `ssd1306_command` 屏保控制、双计数器调度、异常自恢复 |
| `cloud_door` | 云端舵机门禁：接收云平台 MQTT 指令控制舵机开/关门（40°↔180°），上报门状态，断线自动重启，定时复位 | `ESP32Servo` 脉宽配置（500–2500 μs）、MQTT 指令 JSON 解析、状态回传、看门狗式重启 |

---

## 代表性实现细节

**1. 云端远程门禁 `cloud_door`**
- 订阅 `/sys/<user>/<device>/sensor/cmdreq`，解析 `apitag == "door"` 的 JSON 指令；
- `data == 1` 执行开门（180°→42° 逐度转动），`data == 0` 执行关门（40°→180°），同时翻转指示灯并更新 `door_stat`；
- 定时发布 `door` 状态到 `/sys/<user>/<device>/sensor/datas`；MQTT 断开 5 秒后自动重启设备。

**2. 综合环境监测与云控制 `Esp32_connect_newland` / `LED_TIMER_11.05`**
- 一个完整 ESP32 终端同时承担：传感器采集（DHT11 + 光照 ADC）、本地人机交互（OLED 中文界面 + 双按键）、网络通信（WiFi + MQTT）、云端双向控制（上报数据 / 下发灯与屏指令）以及本地定时策略；
- 使用 `ArduinoJson` 构造与解析上报/下发报文，使用独立计数循环实现传感器刷新、时间同步与定时动作的错峰调度；
- 断网/断连时通过 `ESP.restart()` 恢复，保证长期运行。

**3. AP 强制门户配网 `wifi_connect`**
- 设备先以 AP 模式启动（192.168.4.1），开启 80 端口 Web 服务与 53 端口 DNS 服务，将未知域名全部指向自身，实现手机连上热点后弹出配网页；
- 提交 SSID 与密码后保存至本地并尝试 STA 连接；长按复位键可清除配网信息重新配置。

---

## 如何编译运行

每个子目录都是独立的 PlatformIO 工程：

```bash
cd 04_蓝牙与MQTT云平台/cloud_door
pio run --target upload
```

运行前需要将源码中以下占位符替换为你自己的配置：

| 占位符 | 含义 |
| --- | --- |
| `YOUR_WIFI_SSID` / `YOUR_WIFI_PASSWORD` / `YOUR_AP_SSID` | WiFi 名称与密码、配网热点名 |
| `YOUR_CLOUD_USER_ID` / `YOUR_DEVICE_ID` / `YOUR_MQTT_PASSWORD` | 云平台用户 ID、设备 ID 与 MQTT 密码 |
| `YOUR_SENIVERSE_API_KEY` | 心知天气 API Key |

> **安全说明**：公开版本已对所有硬编码的 WiFi 密码、MQTT 账号密码、API Key 及个人标识做脱敏替换；本地烧录时请填入自己的凭据，不要将真实密钥提交到仓库。

---

## 说明

- 代码为个人学习与课设/实训性质的实操工程，已按功能分为 4 个大类，共 16 个工程、34 个自有文件（约 2.7k 行，不含第三方库）。PlatformIO 自动下载的 `.pio/libdeps` 第三方依赖未纳入仓库，编译时会按 `platformio.ini` 自动拉取。
- 原目录中 `DHT11_web`、`Bluetool` 仅有空 `setup()`/`loop()` 或头文件引入，属于未完成的占位工程，未纳入本仓库。
- 工程中的硬件引脚定义以蓝蜻蜓 ESP32 开发板为准，换板时需按实际接线调整宏定义。
