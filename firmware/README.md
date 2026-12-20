# 固件与烧录

## 发布镜像

| 文件 | 用途 |
|---|---|
| `CyberTank-v3-16MB.bin` | 已合并的完整镜像（bootloader + 分区表 + boot_app0 + 应用程序），从地址 `0x0` 烧录 |
| `SHA256SUMS.txt` | 镜像校验值 |

- 版本：v3
- 编译日期：2026-12-20
- 目标：ESP32-S3-N16R8（16MB Flash、8MB OPI PSRAM）
- 板型：`ESP32S3 Dev Module`
- 分区：`16M Flash (3MB APP/9.9MB FATFS)`
- 工具链：arduino-cli 1.6.0、ESP32 Arduino 核心 2.0.17、LovyanGFX 1.3.1、AnimatedGIF 2.2.3、ArduinoJson 6.21.5
- 大小：1,298,160 字节
- SHA-256：`8d9e33148d9330d35bc45fa0d68dc404bc800ff273f6820c8b0c9b4f9b260157`

**镜像中没有任何 Wi-Fi 密码，也没有写死任何人的定位坐标。** 烧录完成后需要自己配网；首次启动时会开 `CyberTank-Setup`。

> 这个镜像只适用于上述 16MB + OPI PSRAM 的 ESP32-S3 硬件。不要给 4MB Flash、无 PSRAM 或 ESP32-C3 的板子刷。刷错不会优化性能，只会让你怀疑人生。

## 方法 1：网页一键烧录

仓库公开并启用 GitHub Pages 后打开：

**<https://zhen-1100.github.io/cyber-tank/>**

需要 Chrome 或 Edge，支持 Web Serial。点 Connect → 选串口 → Install，完成后按 RST。

## 方法 2：Windows 一键脚本

仓库根目录双击 **`flash.bat`**。脚本会：

1. 校验镜像 SHA-256。
2. 列出非蓝牙串口；只有一个时自动选择，多个时让你输入编号。
3. 调用 `tools/esptool.exe` 从 `0x0` 写入镜像。
4. 完成后提示按 RST。

不需要 Python，不需要联网。

## 方法 3：手动 esptool

```bash
# 仓库根目录，端口按实际修改
python -m esptool --chip esp32s3 --port COM5 --baud 921600 \
  write_flash -z 0x0 firmware/CyberTank-v3-16MB.bin
```

Mac/Linux 端口通常是 `/dev/ttyUSB0`、`/dev/ttyACM0` 或 `/dev/cu.usbserial-*`。

也可以只烧源程序，用 Arduino IDE 的“上传”：

- 打开 [`../03_cybertank/03_cybertank.ino`](../03_cybertank/03_cybertank.ino)
- 开发板 `ESP32S3 Dev Module`
- Flash Size 16MB、Flash Mode QIO 80MHz、PSRAM **OPI PSRAM**
- Partition Scheme **16M Flash (3MB APP/9.9MB FATFS)**
- Upload Speed 921600（失败降到 460800/115200）
- 用 COM 口时 `USB CDC On Boot` 保持 Disabled
- 安装 LovyanGFX（项目不使用 Adafruit GFX/TFT_eSPI）

## 烧录失败

- 先看 [排障文档](../docs/troubleshooting.md)。
- 按住 **BOOT** → 按一下 **RST** → 松开 BOOT，再烧。
- 关掉所有串口监视器/串口助手。
- 换一根能传数据的 USB-C 线。
- 设备管理器里确认有 `USB-SERIAL CH343/CH340`、`CP2102` 或 `USB JTAG/serial debug unit`。
- 安装对应串口芯片驱动。

## 重新构建这个镜像

源码在 [`03_cybertank/`](../03_cybertank/)。使用 Arduino IDE 直接上传，或用 arduino-cli：

```powershell
$build = "_work\build_release"
New-Item -ItemType Directory -Force $build | Out-Null
arduino-cli compile `
  --fqbn "esp32:esp32:esp32s3:FlashSize=16M,PSRAM=opi,PartitionScheme=app3M_fat9M_16MB,FlashMode=qio,UploadSpeed=921600" `
  --output-dir $build 03_cybertank
```

合并镜像（需要 ESP32 核心目录里的 `boot_app0.bin`）：

```powershell
$bootApp0 = "$env:LOCALAPPDATA\Arduino15\packages\esp32\hardware\esp32\2.0.17\tools\partitions\boot_app0.bin"
tools\esptool.exe --chip esp32s3 merge_bin -o firmware\CyberTank-v3-16MB.bin `
  --flash_mode qio --flash_freq 80m --flash_size 16MB `
  0x0 "$build\03_cybertank.ino.bootloader.bin" `
  0x8000 "$build\03_cybertank.ino.partitions.bin" `
  0xe000 $bootApp0 `
  0x10000 "$build\03_cybertank.ino.bin"
```

然后重算 SHA-256 并更新 `SHA256SUMS.txt`：

```powershell
(Get-FileHash firmware\CyberTank-v3-16MB.bin -Algorithm SHA256).Hash.ToLower()
```

## 是否需要 secrets.h

不需要。主程序在没有 `secrets.h` 时会开配网热点：

```cpp
#if __has_include("secrets.h")
#include "secrets.h"
#endif
```

只有 Maintainer 本地想预置 Wi-Fi 时才复制 `03_cybertank/secrets.example.h` 为 `secrets.h`。**不要提交真实密码**，`.gitignore` 已排除它。
