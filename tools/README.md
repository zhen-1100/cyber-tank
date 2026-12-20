# tools

| 文件 | 说明 |
|---|---|
| `flash.ps1` | Windows 烧录脚本：校验 SHA-256、找非蓝牙串口、调用 esptool、列出失败原因 |
| `esptool.exe` | esptool 4.5.1，来自 ESP32 Arduino 核心 2.0.17 的 Windows 二进制，保持未修改 |
| `LICENSE-esptool.txt` | esptool 的 GPLv2 许可证原文 |

`flash.ps1` 必须保存为 **UTF-8 with BOM**（Windows PowerShell 5.1 才能正确读中文）。它只调用同目录的 `esptool.exe`，不会联网，也不会读取或上传 Wi-Fi 密码。

用法：在仓库根目录双击 `flash.bat`。脚本会自动检测串口；有多个串口时按提示输入编号。

`esptool.exe` 的 SHA-256：

```text
6ddb5919e7a913a232b0dae1d865a9cfa1482a9c9e2c478b7ba4c5f1bf170b81  esptool.exe
```

esptool 源码：<https://github.com/espressif/esptool/tree/v4.5.1>。
