// ===========================================================================
//  Cyber Tank — 屏幕点亮测试
//  ESP32-S3-N16R8 + 1.54" 240x240 ST7789 (SPI, 8 pin)
//
//  接线（屏幕 -> ESP32-S3）：
//    VCC -> 3V3        GND -> GND
//    SCL -> GPIO12     SDA -> GPIO11
//    CS  -> GPIO10     DC  -> GPIO9
//    RST -> GPIO8      BL  -> 3V3（常亮）
//  你的模块已确认丝印：GND VCC SCL SDA RST DC CS BL，BL 接 3V3。
//
//  USB：插板子上标 COM 的口；第一次烧录用它，不要用 USB-OTG。
//  库：LovyanGFX（Arduino IDE 库管理器搜索 LovyanGFX）
//  开发板：ESP32S3 Dev Module
//    Flash Size 16MB, PSRAM OPI PSRAM
//    Partition Scheme 16M Flash (3MB APP/9.9MB FATFS)
// ===========================================================================

#include <Arduino.h>
#include <LovyanGFX.hpp>

// ---------------------------- 如果接线不同，只改这里 -----------------------
#define TFT_SCLK      12
#define TFT_MOSI      11
#define TFT_CS        10
#define TFT_DC         9
#define TFT_RST        8
#define TFT_SPI_HZ     40000000   // 花屏/闪烁就改成 20000000
#define TFT_INVERT     true       // 颜色像底片就改成 false
#define TFT_RGB_ORDER  false      // 红蓝反了就改成 true
#define TFT_ROTATION   0          // 0/1/2/3，画面方向不对就换一个
#define TFT_OFFSET_Y   0          // 画面整体下移/底部残影时改成 80
// ---------------------------------------------------------------------------

class LGFX : public lgfx::LGFX_Device {
  lgfx::Panel_ST7789 _panel;
  lgfx::Bus_SPI _bus;

 public:
  LGFX() {
    {
      auto cfg = _bus.config();
      cfg.spi_host    = SPI2_HOST;
      cfg.spi_mode    = 0;
      cfg.freq_write  = TFT_SPI_HZ;
      cfg.freq_read   = 16000000;
      cfg.spi_3wire   = false;
      cfg.use_lock    = true;
      cfg.dma_channel = SPI_DMA_CH_AUTO;
      cfg.pin_sclk    = TFT_SCLK;
      cfg.pin_mosi    = TFT_MOSI;
      cfg.pin_miso    = -1;
      cfg.pin_dc      = TFT_DC;
      _bus.config(cfg);
      _panel.setBus(&_bus);
    }
    {
      auto cfg = _panel.config();
      cfg.pin_cs          = TFT_CS;
      cfg.pin_rst         = TFT_RST;
      cfg.pin_busy        = -1;
      cfg.panel_width     = 240;
      cfg.panel_height    = 240;
      cfg.offset_x        = 0;
      cfg.offset_y        = TFT_OFFSET_Y;
      cfg.offset_rotation = 0;
      cfg.readable        = false;
      cfg.invert          = TFT_INVERT;
      cfg.rgb_order       = TFT_RGB_ORDER;
      cfg.dlen_16bit      = false;
      cfg.bus_shared      = false;
      _panel.config(cfg);
    }
    setPanel(&_panel);
  }
};

static LGFX tft;

void setup() {
  Serial.begin(115200);
  delay(500);

  Serial.println();
  Serial.println("Cyber Tank screen test");
  Serial.printf("Pins: SCLK=%d MOSI=%d CS=%d DC=%d RST=%d\n",
                TFT_SCLK, TFT_MOSI, TFT_CS, TFT_DC, TFT_RST);

  tft.init();
  tft.setRotation(TFT_ROTATION);
  tft.fillScreen(TFT_BLACK);

  // 六条色条：红 绿 蓝 白 黄 青
  const uint16_t colors[6] = {TFT_RED, TFT_GREEN, TFT_BLUE,
                              TFT_WHITE, TFT_YELLOW, TFT_CYAN};
  for (int i = 0; i < 6; ++i) {
    tft.fillRect(i * 40, 0, 40, 150, colors[i]);
  }

  // 白色边框：用来检查画面是否整体偏移
  tft.drawRect(0, 0, 240, 240, TFT_WHITE);

  // 底部文字
  tft.setFont(&fonts::Font2);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(1);
  tft.drawCentreString("ST7789 240x240", 120, 166, &fonts::Font2);
  tft.drawCentreString("ESP32-S3 N16R8", 120, 194, &fonts::Font2);

  Serial.println("Display should show 6 color bars + text.");
  Serial.println("If blank: check BLK/VCC/GND/CS/DC/RST.");
  Serial.println("If colors look negative: TFT_INVERT=false.");
  Serial.println("If shifted down: TFT_OFFSET_Y=80.");
}

void loop() {
  static uint32_t last = 0;
  if (millis() - last >= 2000) {
    last = millis();
    Serial.printf("alive %lus, free heap=%u, PSRAM=%u\n",
                  (unsigned long)(millis() / 1000),
                  (unsigned)ESP.getFreeHeap(),
                  (unsigned)ESP.getPsramSize());
  }
  delay(20);
}
