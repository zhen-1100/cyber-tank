# 致谢与来源

Cyber Tank 是一个站在开源社区肩膀上的项目，感谢以下作者和项目：

- [army321/esp32-aquarium-lite](https://github.com/army321/esp32-aquarium-lite)（MIT）：鱼缸引擎、鱼群/水草/气泡/投喂逻辑的起点。本项目在其基础上重做了显示、网页控制、时钟天气与素材。
- [baggioyfan/cyber-aquarium-c3](https://github.com/baggioyfan/cyber-aquarium-c3)（MIT）：1.54 寸 240×240 + 25.4mm 分光棱镜的装配与观看经验参考，未复制其代码或图片。
- [lovyan03/LovyanGFX](https://github.com/lovyan03/LovyanGFX)：ST7789 驱动与精灵缓冲。
- [bitbank2/AnimatedGIF](https://github.com/bitbank2/AnimatedGIF)：GIF 解码。
- [bblanchon/ArduinoJson](https://github.com/bblanchon/ArduinoJson)：天气 JSON 解析。
- [Open-Meteo](https://open-meteo.com/)：免费天气接口，无需 API Key。
- [ipwho.is](https://ipwho.is/)：按公网 IP 做省份级定位。
- [esptool](https://github.com/espressif/esptool)：烧录工具（`tools/esptool.exe` 为随 ESP32 Arduino 核心分发的未修改 Windows 二进制，GPLv2，许可证见 `tools/LICENSE-esptool.txt`）。
- [esphome/esp-web-tools](https://github.com/esphome/esp-web-tools)（MIT）：网页一键烧录组件；页面固定引用 `10.5.2`，不随本仓库复制其代码。

## 素材说明

- `03_cybertank` 中的小丑鱼、水母、水草、珊瑚、气泡和鱼食素材由本项目原创绘制并转为代码，用于 240×240 屏幕显示。
- 旧的合成效果图和旧手机界面截图已从仓库移除；现在的效果图是作者 25.4mm 分光棱镜实拍，`webui-controls.png` 是当前控制页截图。
- `assets/images/board-pinout.jpg`、`breadboard-wiring.jpg`、`breadboard-top.jpg`、`screen-pins.jpg`、`hardware-setup.jpg`、`prism-aquarium.jpg`、`prism-fireworks.jpg` 是作者实物拍摄，仅用于说明本项目的接线和效果。
- 仓库不包含用户上传的第三方动画、影视截图、字体或音乐。`user_gif/` 中的测试素材已被排除。
