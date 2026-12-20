# Cyber Tank · 赛博鱼缸

**不焊接、不接外接电源，一块 ESP32-S3 + 1.54 寸屏幕 + 面包板，做一个手机浏览器就能控制的桌面鱼缸。**

适合第一次玩单片机、想快速看到效果、又想拿源码继续改的人。你也可以把仓库地址直接交给 AI，让它按 [`AI_PROMPT.md`](AI_PROMPT.md) 一步步带你完成。

<img src="assets/images/prism-aquarium.jpg" alt="Cyber Tank 25.4mm 分光棱镜鱼缸实拍" width="360">

> 实拍：ESP32-S3 + 1.54 寸屏 + 25.4mm 分光棱镜，无外壳裸装。

[快速开始](QUICKSTART.md) · [接线图](docs/wiring.md) · [硬件清单](docs/hardware.md) · [棱镜说明](docs/assembly.md) · [使用说明](docs/usage.md) · [继续扩展](docs/extend.md) · [给 AI 的提示词](AI_PROMPT.md)

---

## 它能做什么

| 模式 | 能做什么 |
|---|---|
| **鱼缸** | 3 条小丑鱼、2 只水母、水草、珊瑚、气泡；手机投喂，鱼会追食，鱼会躲进水草 |
| **时间天气** | NTP 自动对时；按 IP 定位省份后显示天气、温度、湿度和高低温，雨雪天有粒子效果 |
| **烟花** | 完全程序化粒子烟花，不需要素材 |
| **GIF** | 手机上传 240×240 以内的 GIF，循环播放；屏幕无声音 |
| **图片** | 手机上传 JPG/PNG 静态图片 |
| **自定义** | 直接在手机网页上画图，上传后在屏幕上按笔画重放；也可保存成一张画 |
| **控制** | 同一 Wi-Fi 下打开设备网页，切换模式、投喂、上传、旋转/镜像；无需安装 App |
| **实体按键** | BOOT 单击切换模式；鱼缸模式下双击投喂 |

### 当前版本不包含

- 外壳、棱镜支架的 3D 模型或切割图纸（请先确认屏幕和软件跑通，再决定怎么固定棱镜）。
- microSD 卡、真正的 MP4/H.264 播放、音频；小视频当前是 GIF。
- 电池、充电管理、RTC 断电保时。
- 网页登录、公网远程控制、HTTPS。当前版本只适合在可信局域网内使用。

---

## 你手上的这套硬件

| 物件 | 数量 | 说明 |
|---|---:|---|
| ESP32-S3-N16R8 开发板 | 1 | 16MB Flash + 8MB OPI PSRAM，排针已焊好 |
| 1.54 寸 ST7789 TFT，240×240，8 针 | 1 | 背面丝印：`GND VCC SCL SDA RST DC CS BL` |
| 面包板 | 1～2 块 | 作者实物把两块面包板拼宽；一块足够宽的面包板也可以 |
| 公对公杜邦线 | 8 根起 | 建议多备几根不同颜色的，方便对照 |
| USB-C **数据**线 | 1 | 能传数据，不只是充电线；第一次接板子的 `COM` 口 |
| 电脑 + 手机 | 各 1 | 电脑用于烧录；手机用于配网和控制 |
| 25.4 mm 分光棱镜 | 可选 1 | **不用接线**；作者实拍中已经安装，详见 [棱镜说明](docs/assembly.md) |

**不需要焊接、不需要买新开发板/新屏幕、不需要外接电源，也不需要接 5V。**

> 开发板和屏幕的排针在你目前的实物上已经焊好；如果买到的是未焊排针的版本，请不要动烙铁，换一块已焊好的板子即可。

### 实物照片

| 开发板与 3V3 / 5V | 屏幕背面引脚 |
|---|---|
| ![开发板引脚](assets/images/board-pinout.jpg) | ![屏幕引脚](assets/images/screen-pins.jpg) |
| 红框是 3V3，绿色箭头标出的 5V 针脚**空着不接**。 | 8 针丝印：GND VCC SCL SDA RST DC CS BL。 |

| 面包板接线近照 | 另一角度（早期接线，未加棱镜） |
|---|---|
| ![面包板接线](assets/images/breadboard-wiring.jpg) | ![面包板与屏幕](assets/images/breadboard-top.jpg) |
| 所有连接都通过面包板孔位和公对公杜邦线完成，没有焊接。 | 屏幕和开发板都插在面包板上；线尽量短一些。 |

| 完整实物：开发板、屏幕、25.4mm 棱镜和面包板 |
|---|
| <img src="assets/images/hardware-setup.jpg" alt="作者完整实物照片：开发板、屏幕、25.4mm 分光棱镜和面包板" width="760"> |

> 照片是作者实物的走线。面包板孔位会随开发板插入方向改变，**按引脚名称接，不要只按照片里的孔位记**。

---

## 三步跑起来

### 1. 断电接线

只接 8 根线：

| ST7789 屏幕 | ESP32-S3-N16R8 |
|---|---|
| VCC | **3V3** |
| GND | **GND** |
| SCL | GPIO12 |
| SDA / MOSI | GPIO11 |
| CS | GPIO10 |
| DC | GPIO9 |
| RST | GPIO8 |
| BL | **3V3**（背光常亮） |

**5V 不要接，SDO/MISO 不用接。** 屏幕的 `RST` 接 GPIO8，不是开发板上那个标着 `RST` 的复位针。拔掉 USB 再改线，上电前再核对一次 VCC/GND。

![ST7789 与 ESP32-S3 接线图](assets/images/wiring-diagram.svg)

更详细的面包板孔位和检查清单见 [docs/wiring.md](docs/wiring.md)。

### 2. 烧录固件

任选一种，推荐顺序如下：

#### A. 浏览器一键烧录（最省事）

用 **Chrome 或 Edge** 打开：

**<https://zhen-1100.github.io/cyber-tank/>**

1. 用能传数据的 USB-C 线连接开发板的 **COM** 口。
2. 点页面上的 **Connect / 连接**，选择出现的串口（通常是 `USB-SERIAL CH343`、`USB JTAG/serial debug unit` 或对应 COM 口）。
3. 点 **Install / 安装**，等待完成。
4. 按一下板子的 **RST** 键。

> 这个网页烧录页需要通过 GitHub Pages 访问；如果页面还没开或浏览器不支持 Web Serial，就用下面的 Windows 一键脚本。浏览器烧录要求仓库已公开、Pages 已开启，作者会在确认公开后启用。

#### B. Windows 双击一键烧录

1. 下载或克隆整个仓库，解压，保留目录结构。
2. 双击根目录的 **`flash.bat`**。
3. 脚本会自动找串口并烧录；如果有多个端口，按提示选择。
4. 完成后按一下板子的 **RST**。

脚本自带 `esptool.exe`，不需要安装 Python。若电脑没有串口驱动，先装板子对应的 CH343/CP2102 驱动，或换一根能传数据的线。

#### C. 手动编译

用 Arduino IDE 打开 [`03_cybertank/03_cybertank.ino`](03_cybertank/03_cybertank.ino)，开发板选 `ESP32S3 Dev Module`，Flash 16MB，PSRAM 选 **OPI PSRAM**，Partition 选 **16M Flash (3MB APP/9.9MB FATFS)**。库和详细设置见 [firmware/README.md](firmware/README.md)。

烧录后如果串口或端口异常，按住 **BOOT** → 按一下 **RST** → 松开 BOOT，再点上传。

### 3. 配网并打开控制页

1. 首次启动没有 Wi-Fi 时，设备会开一个 **2.4GHz** 热点：**`CyberTank-Setup`**（无密码）。
2. 手机连上这个热点，浏览器打开 **<http://192.168.4.1>**。
3. 选择或输入家里的 2.4GHz Wi-Fi，填密码，保存。设备会自动重启并关闭配网热点。
4. 手机切回同一个 Wi-Fi。设备启动时会短暂显示自己的 IP，随后进入鱼缸模式。
5. 手机浏览器打开 **<http://cybertank.local>**；如果打不开，改用屏幕显示的 IP 地址（或在电脑串口监视器里看 `HTTP ready: http://...`）。

> ESP32-S3 **只支持 2.4GHz Wi-Fi**。5GHz 连不上；校园网/酒店网需要网页认证时通常也用不了，建议先用手机 2.4GHz 热点测试。

配网细节、手机网页功能和常见问题见 [docs/usage.md](docs/usage.md)。

---

## 25.4 mm 分光棱镜怎么放？

这项**不用接线**，也是可选项。作者实拍中已经装上 25.4mm 棱镜：

<img src="assets/images/prism-fireworks.jpg" alt="25.4mm 棱镜烟花模式实拍" width="300">

- 屏幕和固件默认使用黑底，正是为了配合棱镜的悬浮观感。
- 先把屏幕放平、显示鱼缸，再从侧面观察分光棱镜的反射效果；确认位置后再固定。
- 棱镜是光学件，不要用金属工具硬压、不要用胶水直接粘在通光面上；不确定角度时先临时摆放，不要一次粘死。
- 如果画面方向不合，可用手机网页里的“旋转/镜像”调整显示屏方向。
- **本仓库不附带棱镜固定件，也没有把它写死成唯一安装角度。** 实拍是作者的无外壳裸装；不同外壳、观看角度和遮光方式仍需自己确认。

详细说明和边界见 [docs/assembly.md](docs/assembly.md)。

---

## 手机网页能做什么

![手机控制页顶部（当前界面截图）](assets/images/webui-controls.png)

- 切换鱼缸 / 时间天气 / 烟花 / GIF / 图片 / 自定义。
- 鱼缸模式下投喂鱼食。
- 上传 GIF、JPG/PNG；查看当前已保存的文件。
- 手绘并回放笔画。
- 调整屏幕旋转和镜像（只影响显示屏，不影响手机预览）。
- 查看设备在线状态、IP、空闲内存和文件大小。

**当前网页没有登录密码**，只应在家里等可信局域网使用；不要把设备暴露到公网。

完整说明：[docs/usage.md](docs/usage.md)。

---

## 想继续改，从哪里下手？

项目主要目录：

| 路径 | 内容 |
|---|---|
| [`01_screen_test/`](01_screen_test/) | 最小屏幕点亮程序，先确认接线没问题 |
| [`02_aquarium/`](02_aquarium/) | 早期纯鱼缸版本，适合学习基础渲染 |
| [`03_cybertank/`](03_cybertank/) | **当前主程序**：鱼缸 + 网页 + 天气 + GIF/图片/手绘 |
| [`firmware/`](firmware/) | 预编译烧录镜像与构建说明 |
| [`docs/`](docs/) | 硬件、接线、装配、使用、扩展、排障 |
| [`tools/`](tools/) | Windows 双击烧录脚本与 esptool |
| [`assets/`](assets/) | 项目图片与接线图 |
| [`AI_PROMPT.md`](AI_PROMPT.md) | 复制给 AI 的完整提示词 |

最容易上手的三件事：改手机网页标题或配色；加一个 `MODE_*` 页面；上传自己的 GIF/图片，不用改代码。更深入的改法见 [docs/extend.md](docs/extend.md)。

### 让 AI 帮你完成

把仓库地址和 [`AI_PROMPT.md`](AI_PROMPT.md) 里的提示词一起发给 AI。提示词里写明了：不能焊接、5V 不接、先检查实物、遇到不确定的接线先停下来问，以及烧录/配网/验收顺序。AI 不应要求你提供 PAT、邮箱或其他私密信息。

---

## 常见问题（先看这三条）

- **屏幕全黑**：先查 VCC/GND 和 `BL → 3V3`；再看 `RST → GPIO8` 是否接错。
- **有背光但没画面**：检查 SCL/SDA、CS/DC/RST 是否接对；可先用 `01_screen_test` 验证。
- **手机找不到 `CyberTank-Setup`**：确认设备已启动、没有连上旧 Wi-Fi；把手机热点设为 2.4GHz 后重试。详细排障见 [docs/troubleshooting.md](docs/troubleshooting.md)。

---

## 安全与隐私

- 仓库不包含真实 Wi-Fi 密码、个人住址、精确 GPS、邮箱或 PAT；`secrets.h`、`_work/`、用户上传的第三方 GIF 都被忽略。
- 发布镜像没有预置 Wi-Fi，也不会写死任何人的定位坐标。
- 控制网页没有登录；配网热点默认无密码；网络请求当前不做证书校验。请只在家里等可信网络使用。
- 更多说明见 [SECURITY.md](SECURITY.md)。

## 许可证与致谢

- 本项目代码采用 [MIT License](LICENSE)。
- 鱼缸引擎与部分绘制思路来自 [army321/esp32-aquarium-lite](https://github.com/army321/esp32-aquarium-lite)（MIT），原始许可证见 [`LICENSES/army321-MIT.txt`](LICENSES/army321-MIT.txt)。
- LovyanGFX、ArduinoJson、AnimatedGIF、esptool 等依赖和工具各自遵循上游许可证，详见 [CREDITS.md](CREDITS.md)。
