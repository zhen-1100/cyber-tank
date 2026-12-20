# 继续修改和扩展

## 先跑通，再改

建议顺序：

1. 按 [QUICKSTART](../QUICKSTART.md) 烧好、配好网、确认六个模式都正常。
2. 先改不涉及硬件的东西：网页标题、配色、上传自己的 GIF/图片。
3. 再动显示引脚、渲染、网络或再加外设。

不要在一开始就把“屏幕不亮、库装不上、Wi-Fi 连不上、代码编不过”混在一起排查。

## 程序结构

主程序是 [`03_cybertank/03_cybertank.ino`](../03_cybertank/03_cybertank.ino)，大致分这几层：

```text
setup()
  ├─ 读 Preferences（屏幕旋转、Wi-Fi、定位）
  ├─ tft.init()、分配 240×240 帧缓冲和预览缓冲
  ├─ 挂载 FFat（存 GIF / 图片 / 手绘）
  ├─ 连接 Wi-Fi，失败则开 CyberTank-Setup 配网热点
  ├─ 按 IP 做省份级定位
  └─ tide::startTank() 启动鱼缸

loop()
  ├─ WebServer 处理网页 / 上传 / API
  ├─ handleBootCommands() 处理 BOOT 单击/双击
  └─ 按 currentMode 进入鱼缸 / 天气 / 烟花 / GIF / 图片 / 自定义
```

| 文件 | 作用 |
|---|---|
| `03_cybertank.ino` | 显示驱动、模式切换、Web API、WiFi、天气、GIF/图片/手绘、按键 |
| `web_page.cpp` / `.h` | 手机控制页（HTML/CSS/JS 全内嵌在固件里） |
| `wifi_page.cpp` / `.h` | 配网页 |
| `Tank.h`、`Feeding.h`、`Food.h`、`Clown.h`、`Jelly.h` | 鱼缸状态、鱼群和鱼食逻辑 |
| `FishSmooth.h`、`SmoothFishAssets.cpp` / `.h` | 三条小丑鱼的精美动画帧 |
| `Habitat.h`、`Light.h`、`Render.h` | 水草、光照、基础渲染 |
| `web_page` 的 `MODE_*` 检查 | 加模式时要同步改的地方 |

主程序启动时会把 Wi-Fi 密码、天气数据、上传文件都放在设备侧：`Preferences` 存少量配置，`FFat` 存 GIF/图片/手绘。

## 改外观（不碰硬件）

### 改页面标题和配色

编辑 `03_cybertank/web_page.cpp` 中的 `INDEX_HTML`：

- `<title>Cyber Tank</title>` 和 `<h1>CYBER TANK</h1>`：标题。
- `:root{...}`：主色、背景、卡片颜色。
- 页面按钮文字：搜索“鱼缸”“时间天气”等。

编辑 `03_cybertank/wifi_page.cpp` 可以改配网页。

改完重新编译烧录，手机关闭旧页面再刷新；手机浏览器可能缓存旧页面。

### 用 GIF 或图片当背景/新动画

不需要改代码：

1. 准备 240×240、无声 GIF（建议 10～12fps、2～5 秒、<4MB）。
2. 手机控制页切到 **GIF**，上传，等待完成。
3. 再切回 GIF 模式。

静态图片类似，但只存一张；显示时自动缩放到 240×240。

### 把鱼缸画面变成“棱镜模式”

屏幕默认黑底，已经适合棱镜。若发现棱镜外的屏幕边缘漏光，可以考虑：

- 先用黑色卡纸做物理遮光（最简单、不改变代码）。
- 之后再加“只显示中间 220×220、外圈画黑”的软件裁边；可参考 `composeFishFrame()` 里 `tide::drawFood(frame)` 之后、`tft.pushImage()` 之前的位置，把边缘像素写黑。
- 注意：裁边后时钟、烟花、GIF、图片模式也需要统一处理，否则切换模式会不协调。

这个功能目前没有默认启用，也不是必须的；请先确认物理摆放和遮光效果。

## 改硬件引脚

主程序和屏幕测试都有同样的引脚定义：

```cpp
#define TFT_SCLK      12
#define TFT_MOSI      11
#define TFT_CS        10
#define TFT_DC         9
#define TFT_RST        8
```

改线后两处（`03_cybertank` 与 `01_screen_test`）都要改，并先重新跑 01 测试。可用 GPIO 不要选 33–37、19/20、45/46；也不要选已经用于其他外设的脚。

屏幕 `BL` 目前直接接 3V3（常亮）。如果以后想调亮度，需要把 BL 改接到一个支持 PWM 的空闲 GPIO，并改代码；这是进阶改动，不要在当前完全不亮的情况下先做。注意确认你的屏幕背光脚是否接受 GPIO 直接驱动，不要用 5V 或大电流直接灌 GPIO。

## 加一个新模式

当前模式定义：

```cpp
enum { MODE_FISH = 0, MODE_CLOCK = 1, MODE_FIREWORKS = 2,
       MODE_GIF = 3, MODE_IMAGE = 4, MODE_CUSTOM = 5 };
```

增加 `MODE_NEW = 6` 时，至少同步修改下面这些位置（全局搜索 `MODE_CUSTOM`、`% 6` 和 `/api/mode`）：

1. `enum` 增加 `MODE_NEW`。
2. `modeName()` 增加中文名字。
3. `setMode()` 和 `handleMode()` 的合法值检查。
4. `handleBootCommands()` 里的 `% 6` 改成 `% 7`。
5. `loop()` 增加 `if (currentMode == MODE_NEW) { ...; return; }`。
6. `web_page.cpp` 增加按钮、`refresh()` 里的高亮逻辑和可能的面板显示。
7. 给新模式的渲染数据留好内存；不要默认使用内部 RAM 分配大数组。
8. 网页 API 若要控制参数，在 `startWeb()` 里加路由。

如果新模式需要自己的素材，优先用 FFat 文件（类似 GIF/图片）而不是把很大的数组写进固件；当前静态动画鱼素材已经占约 330KB。

## 加鱼、改鱼

鱼群逻辑在 `Tank.h`、`Clown.h`、`Feeding.h`、`Food.h`、`FishSmooth.h` 里。`FishSmooth.h` 的 `drawSmoothFish()` 当前按 `a=3..5` 绘制三条小丑鱼；`SMOOTH_FISH_COLOR/ALPHA` 是“2 组（平静/抢食）× 16 个摆尾相位 × 38×22”的调色板和透明度数组。

- 只改颜色/画风：替换 `SmoothFishAssets.cpp` 中的数组，保持尺寸和分组顺序。
- 增加一条鱼：不只是加素材，还要改 `Tank.h` 的数量和状态数组、`Feeding.h` 的食物目标、`FishSmooth.h` 的绘制循环，以及优先级/避让逻辑；建议先用 02_aquarium 或独立分支试验。
- 只是想让自己的画在屏幕里动：用 GIF 模式更简单，不必改鱼群代码。

这个素材数组是离线生成的，生成脚本不在当前仓库；如果你要批量生成新鱼，建议先写一个“240×240 透明 PNG/帧序列 → RGB565 + 透明度数组”的小工具，并保留原图。注意不要把有版权的动画/图片上传到公开仓库。

## 定位、天气和隐私

当前实现：

- 用公网 IP 查省份（`ipwho.is`），不涉及 GPS/家庭地址。
- 用经纬度请求 Open-Meteo；网络请求不做证书校验，只用于公共数据。
- 时区固定 CST-8，Open-Meteo 请求的时区固定 `Asia/Shanghai`。
- 没有手动城市输入。

如果要加手动城市：

- 不要把某个人的家庭地址、精确经纬度硬编码进公开源码。
- 可以在手机页加城市选择，保存城市名/坐标到 Preferences。
- 需要校验坐标范围，并且不要把完整地址写进上传日志。
- 如果要给中国以外用户用，改 NTP 时区和请求里的时区。

## 加网页接口

例如想让另一个程序控制投喂，可以在 `startWeb()` 里加路由：

```cpp
server.on("/api/ping", HTTP_GET, []() {
  server.send(200, "application/json", "{\"ok\":true}");
});
```

- 路由处理函数在 `startWeb()` 之前定义；注意不要阻塞主循环太久。
- 返回 JSON 时设置 `application/json; charset=utf-8`。
- 当前接口没有登录；如果你把接口开放到不可信网络，请先加认证。
- 大文件上传接口使用 `HTTP_UPLOAD` 回调和 `server.upload()`，参见 GIF/图片的处理函数。

## 编译和发布

### Arduino IDE

1. 安装 Arduino IDE 2。
2. 文件 → 首选项 → 附加开发板管理器网址加入：`https://espressif.github.io/arduino-esp32/package_esp32_index.json`
3. 开发板管理器安装 **esp32 by Espressif Systems**。本项目用 2.0.17 版本编译通过；更新版本后请重新验证。
4. 库管理器安装：
   - LovyanGFX（1.3.1 验证过）
   - AnimatedGIF（2.2.3 验证过）
   - ArduinoJson（6.21.5 验证过）
5. 开发板选 `ESP32S3 Dev Module`：
   - Flash Size：16MB
   - Flash Mode：QIO 80MHz（不稳定改 DIO 80MHz）
   - PSRAM：OPI PSRAM
   - Partition Scheme：16M Flash (3MB APP/9.9MB FATFS)
   - Upload Speed：921600（失败降低）
   - USB CDC On Boot：用 COM 口时 Disabled
6. 打开 `03_cybertank/03_cybertank.ino`，编译并上传。

不需要创建 `secrets.h`；不创建时首次启动会开 `CyberTank-Setup` 配网。如果本地确实要预置 Wi-Fi，复制 `secrets.example.h` 为 `secrets.h`，但**绝对不要提交**；仓库已经忽略它。

### Arduino CLI

```bash
arduino-cli compile \
  --fqbn "esp32:esp32:esp32s3:FlashSize=16M,PSRAM=opi,PartitionScheme=app3M_fat9M_16MB,FlashMode=qio,UploadSpeed=921600" \
  03_cybertank
```

完整烧录镜像和合并说明见 [firmware/README.md](../firmware/README.md)。如果你改动了源码，建议同时更新 `firmware/` 下的镜像、`SHA256SUMS.txt` 和文档中的版本说明。

### 发布前检查

- [ ] `01_screen_test` 和 `03_cybertank` 至少有一个能在目标硬件复现。
- [ ] 搜一遍仓库里有没有真实 Wi-Fi 密码、PAT、邮箱、精确地址、上传的私人 GIF。
- [ ] `secrets.h` 没有被 track；`git status` 干净。
- [ ] 网页上传/投喂/模式切换回归通过。
- [ ] 更新 `README.md`、版本记录和 `firmware/` 中的说明。
- [ ] 如果要公开，确认维护者已经审核许可证、素材版权和隐私内容。

## 可以继续做的方向

- 给控制页加登录和 HTTPS / 受信代理。
- 手动城市定位（不要硬编码个人地址）。
- 棱镜裁边开关、按键长按调亮度（需要改硬件接线）。
- 用 microSD 存更多 GIF/视频、做真 H.264 播放。
- 固定棱镜的外壳/支架（需要按实物测量，不能凭感觉建模）。
- 定时/整点烟花（当前烟花模式由用户或 BOOT 触发；需要先确认需求）。
- 通知/留言板/番茄钟等逻辑扩展。

## 让 AI 帮忙改

把 [`AI_PROMPT.md`](../AI_PROMPT.md) 发给 AI，并明确告诉它：

- 你只改哪一部分；
- 你能否提供屏幕/接线照片和串口日志；
- 不要改仓库可见性；
- 不要让你焊接、接 5V 或使用未知 GPIO；
- 改完代码要能编译，并给出你实际要执行的命令。

AI 不能替你给屏幕插线，也看不到你没有提供的硬件状态；遇到不确定的引脚/板型，应该让它先停下来问。
