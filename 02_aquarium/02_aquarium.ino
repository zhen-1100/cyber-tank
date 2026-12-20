// ===========================================================================
//  Cyber Tank v1 — 鱼缸画面
//  ESP32-S3-N16R8 + 1.54" 240x240 ST7789
//
//  鱼缸渲染部分来自 army321/esp32-aquarium-lite（MIT）：
//  https://github.com/army321/esp32-aquarium-lite
//  显示改为 LovyanGFX 全屏 RGB565 推送。
// ===========================================================================

#include <Arduino.h>
#include <esp_system.h>
#include <LovyanGFX.hpp>
#include "Render.h"

// 屏幕接线（与 01_screen_test 相同）
#define TFT_SCLK      12
#define TFT_MOSI      11
#define TFT_CS        10
#define TFT_DC         9
#define TFT_RST        8
#define TFT_SPI_HZ     40000000
#define TFT_INVERT     true
#define TFT_RGB_ORDER  false
#define TFT_ROTATION   0
#define TFT_OFFSET_Y   0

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
static uint16_t frame[240 * 240];

static uint32_t lastFrame = 0;
static uint32_t lastReport = 0;
static uint32_t frameCount = 0;
static float cyclePos = 0.0f;
static uint32_t accRenderUs = 0, accConvertUs = 0, accPushUs = 0;

void setup() {
  Serial.begin(115200);
  delay(300);

  tft.init();
  tft.setRotation(TFT_ROTATION);
  tft.setSwapBytes(true);
  tft.fillScreen(TFT_BLACK);

  tide::startTank(esp_random() & 65535);
  lastFrame = millis();
  lastReport = millis();

  Serial.println("Cyber Tank aquarium started");
}

void loop() {
  uint32_t now = millis();
  uint32_t dt = now - lastFrame;
  if (dt < 33) {
    delay(1);
    return;
  }
  lastFrame = now;

  uint32_t step = (dt > 100) ? 100 : dt;
  tide::stepTank(step * 0.001f);

  cyclePos += step / 24000.0f;
  if (cyclePos >= 1.0f) cyclePos -= 1.0f;

  uint32_t t0 = micros();
  tide::render(2, cyclePos);
  uint32_t t1 = micros();
  for (int i = 0; i < 240 * 240; ++i) {
    frame[i] = tide::colors[tide::light[i]];
  }
  uint32_t t2 = micros();
  tft.pushImage(0, 0, 240, 240, frame);
  uint32_t t3 = micros();
  accRenderUs += t1 - t0;
  accConvertUs += t2 - t1;
  accPushUs += t3 - t2;

  ++frameCount;
  if (now - lastReport >= 5000) {
    Serial.printf("fps=%.1f render=%.1fms convert=%.1fms push=%.1fms heap=%u\n",
                  frameCount * 1000.0f / (now - lastReport),
                  accRenderUs / 1000.0f / frameCount,
                  accConvertUs / 1000.0f / frameCount,
                  accPushUs / 1000.0f / frameCount,
                  (unsigned)ESP.getFreeHeap());
    frameCount = 0;
    lastReport = now;
    accRenderUs = accConvertUs = accPushUs = 0;
  }
}
