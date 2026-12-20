# 01 屏幕点亮测试

最小验证程序：只点亮屏幕并显示六条色条和文字，用来确认接线、供电和显示驱动正确。

## 接线

| ST7789 | ESP32-S3-N16R8 |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SCL | GPIO12 |
| SDA / MOSI | GPIO11 |
| CS | GPIO10 |
| DC | GPIO9 |
| RST | GPIO8 |
| BL | 3V3（背光常亮） |

实物屏幕背面丝印：`GND VCC SCL SDA RST DC CS BL`，8 针。**5V 空着不接；SDO/MISO 不接。**

开发板有两个 USB-C 口，第一次烧录用标着 `COM` 的口，不要用 `USB-OTG`。电脑通过 USB-C 供电和传数据，不需要外接电源。

![开发板 3V3 与 5V 位置](board_3v3_5v.jpg)

## 照片中的面包板位置（作者实物，2026-12-16）

作者用两块面包板拼宽：开发板横跨两块，屏幕在第二块上。**所有连接只用面包板2；面包板1的 g 排不用接。**

- 开发板一排针在面包板1的 **g4–g25**，另一排针在面包板2的 **a4–a25**。
- 屏幕在面包板2的 **j4–j11**；屏幕引脚从右到左是 `GND VCC SCL SDA RST DC CS BL`。
- 照片中的方向：USB 口朝 1 端，天线朝 30 端。

| 列 | 屏幕脚 |
|---|---|
| j11 | GND |
| j10 | VCC |
| j9 | SCL |
| j8 | SDA |
| j7 | RST |
| j6 | DC |
| j5 | CS |
| j4 | BL |

| 屏幕脚 | 屏幕端插孔 | 开发板端插孔 |
|---|---|---|
| GND | i11 | b4 |
| VCC | i10 | b24 |
| SCL | i9 | b8 |
| SDA | i8 | b9 |
| RST | i7 | b14 |
| DC | i6 | b11 |
| CS | i5 | b10 |
| BL | i4 | b25 |

开发板这一排 a4–a25 的对应关系：a4=GND、a5=5V（不接）、a8=GPIO12、a9=GPIO11、a10=GPIO10、a11=GPIO9、a14=GPIO8、a24/a25=3V3。

> 屏幕的 `RST` 要接开发板的 **GPIO8 (b14)**，不是开发板上标着 `RST` 的复位针（a23）。同一列里 a–e 是一组、f–j 是一组，中间不连通。换了插入方向就按引脚名称重新对应，不要照搬孔位。

完整说明、接线图和更多实物照片见仓库根目录的 [`docs/wiring.md`](../docs/wiring.md) 与 [`docs/hardware.md`](../docs/hardware.md)。

## 烧录前设置

- 开发板：`ESP32S3 Dev Module`
- Flash Size：16MB
- PSRAM：OPI PSRAM
- Flash Mode：QIO 80MHz（不稳定改 DIO 80MHz）
- Partition Scheme：16M Flash (3MB APP/9.9MB FATFS)
- 库：LovyanGFX
- 用板载 COM 口时 `USB CDC On Boot` 可保持 Disabled

## 期望结果

屏幕出现红、绿、蓝、白、黄、青六条色条，下方出现白色 `ST7789 240x240` / `ESP32-S3 N16R8`。

## 常见调整

| 现象 | 改哪里 |
|---|---|
| 颜色像底片 | `TFT_INVERT` 改成 `false` |
| 红蓝反了 | `TFT_RGB_ORDER` 改成 `true` |
| 画面整体下移 | `TFT_OFFSET_Y` 改成 `80` |
| 花屏/闪屏 | `TFT_SPI_HZ` 改成 `20000000` |
| 方向不对 | `TFT_ROTATION` 改 0/1/2/3 |

如果仍不亮，拍“屏幕实际画面 + 接线 + 串口日志”再排查；不要直接继续刷主程序，否则很难区分接线问题和软件问题。
