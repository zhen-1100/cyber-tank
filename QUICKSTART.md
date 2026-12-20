# 快速开始：从一堆零件到会游的鱼缸

目标：不焊接，用 30 分钟左右把屏幕点亮，并让手机能控制它。

> 第一次做，请严格按顺序：**断电接线 → 烧录 → 配网 → 看效果**。不要先给屏幕接 5V，也不要在通电时改线。

## 准备

- ESP32-S3-N16R8 开发板 ×1
- 1.54 寸 ST7789 240×240 屏幕 ×1（背面 8 针：`GND VCC SCL SDA RST DC CS BL`）
- 面包板 ×1～2、公对公杜邦线 8 根起
- 能传数据的 USB-C 线 ×1
- 电脑 ×1、手机 ×1
- 25.4 mm 分光棱镜 ×1（**可选**，后面再加）

![接线总览](assets/images/wiring-diagram.svg)

## 第 1 步：断电接线

先拔掉 USB。接口和针脚都对准后再插线。

| ST7789 | ESP32-S3-N16R8 |
|---|---|
| VCC | **3V3** |
| GND | **GND** |
| SCL | GPIO12 |
| SDA / MOSI | GPIO11 |
| CS | GPIO10 |
| DC | GPIO9 |
| RST | GPIO8 |
| BL | **3V3**（背光常亮） |

必须记住的三件事：

1. **5V 针脚空着不接。**
2. 屏幕的 `RST` 接 **GPIO8**，不是开发板上写着 `RST` 的复位针。
3. SDO / MISO 不接；只需要这 8 根线。

面包板、实物照片和逐项检查见 [硬件说明](docs/hardware.md) 与 [接线说明](docs/wiring.md)。

## 第 2 步：烧录

### 方法 A：浏览器一键烧录（推荐）

用 **Chrome 或 Edge** 打开：

**<https://zhen-1100.github.io/cyber-tank/>**

1. 用数据线连开发板的 **COM** 口，不要用 `USB-OTG`。
2. 点 **Connect**，选择出现的串口。
3. 点 **Install**，等待完成。
4. 按一下板子的 **RST**。

网页烧录需要 Chrome 或 Edge；如果页面打不开，就走方法 B。

### 方法 B：Windows 一键脚本

1. 下载仓库 ZIP 并完整解压（或在电脑上 `git clone`）。
2. 双击根目录的 **`flash.bat`**。
3. 如果出现多个串口，按提示输入对应的 COM 号。
4. 看到烧录完成后，按一下板子的 **RST**。

脚本使用仓库自带的 `tools/esptool.exe`，**不需要 Python**。它会清除板子上的 Wi-Fi 设置，烧完后需要重新配网；已有的图片/GIF 是否保留，取决于是否勾选擦除和烧录方式。

### 方法 C：Arduino IDE

打开 [`03_cybertank/03_cybertank.ino`](03_cybertank/03_cybertank.ino)。开发板选 `ESP32S3 Dev Module`，Flash 16MB，PSRAM 选 **OPI PSRAM**，分区选 **16M Flash (3MB APP/9.9MB FATFS)**，安装 LovyanGFX。完整步骤见 [firmware/README.md](firmware/README.md)。

### 烧录失败时

- 换一根**确定能传数据**的 USB-C 线。
- 关掉 Arduino 串口监视器、串口助手等占用端口的程序。
- 按住 **BOOT** → 按一下 **RST** → 松开 BOOT，再点烧录。
- 上传速度从 921600 降到 460800 或 115200。
- 电脑设备管理器里没有串口：安装 CH343 / CP2102 驱动，或检查 USB 线。

## 第 3 步：配网

首次启动没有 Wi-Fi 时：

1. 手机搜索并连接热点 **`CyberTank-Setup`**（无密码）。
2. 手机浏览器打开 **<http://192.168.4.1>**。
3. 选择或手动输入 **2.4GHz** Wi-Fi，填密码，点保存。
4. 设备重启，配网热点关闭。请把手机切回同一个 Wi-Fi。
5. 设备启动时会短暂显示 IP 地址（约 4 秒），然后进入鱼缸画面。
6. 手机浏览器打开 **<http://cybertank.local>**；打不开就用屏幕上的 IP。

> 只支持 2.4GHz Wi-Fi。手机热点请把频段设为 2.4GHz；iPhone 可打开“最大兼容性”。校园网/酒店网的网页认证通常无法通过。

如果错过了屏幕上的 IP，可以在电脑 Arduino IDE 串口监视器（115200）里找：

```text
HTTP ready: http://192.168.x.x
```

## 第 4 步：确认效果

- [ ] 屏幕显示鱼缸，鱼在游，不是全黑。
- [ ] 手机打开控制页，能看到“在线”。
- [ ] 点“投喂鱼食”，鱼会有追食动作。
- [ ] 依次点“鱼缸 / 时间天气 / 烟花 / GIF / 图片 / 自定义”。
- [ ] 在鱼缸模式单击板子 **BOOT**，能切到下一个模式；双击能投喂。
- [ ] 上传一张 240×240 的 JPG/PNG 或 GIF，能显示。
- [ ] 旋转/镜像按钮能改变屏幕方向（手机预览不会跟着转）。

## 第 5 步：最后再加棱镜

先用屏幕直接看效果。确认软件稳定后，再按 [棱镜说明](docs/assembly.md) 临时摆放 25.4mm 分光棱镜。**不要一开始就把它粘死**，也不要用烙铁或金属工具压光学面。

## 出问题怎么办

- 屏幕不亮：看 [排障表](docs/troubleshooting.md#屏幕不亮或画面异常)。
- 能烧录但找不到 Wi-Fi 热点：看 [排障表](docs/troubleshooting.md#配网和控制页)。
- 想改代码：看 [扩展指南](docs/extend.md)。
- 想让 AI 带你做：复制 [AI_PROMPT.md](AI_PROMPT.md) 里的提示词，连同仓库地址一起发给它。
