#pragma once

#if not defined _TFT_DEVICE_H
#include "rex.h"
#define _TFT_DEVICE_H
// #include <Arduino.h>
// #if eTFT_DEVICE == eTFT350 || eTFT_DEVICE == ili9341 || eTFT_DEVICE == eGC9A01 || eTFT_DEVICE == eTFT430 || eTFT_DEVICE == eTFT700 || eTFT_DEVICE == eTFT144 || eTFT_DEVICE == eTFT180 || eTFT_DEVICE == eTDISPLAY || eTFT_DEVICE == eGMT020 || eTFT_DEVICE == eTFT480 //|| eTFT_DEVICE == eC3OLED
#if eTFT_DEVICE != NODISPLAY && eTFT_DEVICE != eI2C_REMOTE_TFT && eTFT_DEVICE != eSSD1306 && eTFT_DEVICE != eJC4880 && eTFT_DEVICE != eC3OLED
#define LGFX_USE_V1
#include <stdio.h>

#ifndef ARDUINO_ARCH_ESP8266
#include <SD.h>
#include <LittleFS.h>
#include <HTTPClient.h>
#include <LovyanGFX.hpp>
#include <lgfx/v1/lgfx_filesystem_support.hpp>
#else
#include <ESP8266HTTPClient.h>
#include <LovyanGFX.hpp>
// #include <SDFS.h>
#include <lgfx/v1/lgfx_filesystem_support.hpp>
#endif

extern const uint8_t rgb888[];
extern const uint8_t bgr888[];
extern const uint16_t swap565[];
extern const uint16_t rgb565[];
extern const uint8_t rgb332[];

extern int image_width;
extern int image_height;
#include <LittleFS.h>

#if eTFT_DEVICE == eGC9A01

// #define LGFX_USE_V1
#include <HTTPClient.h>
#include <LovyanGFX.hpp>

#include <driver/i2c.h>
//----------------------------------------------------------------------
// https://github.com/lovyan03/LovyanGFX/blob/master/examples/HowToUse/2_user_setting/2_user_setting.ino
class LGFX : public lgfx::LGFX_Device
{
  lgfx::Panel_GC9A01 _panel_instance;
  lgfx::Bus_SPI _bus_instance;
  lgfx::Light_PWM _light_instance;
  lgfx::Touch_CST816S _touch_instance;
  //----------------------------------------------------------------------
public:
  LGFX(void)
  {
    {                                    // バス制御の設定を行います。
      auto cfg = _bus_instance.config(); // バス設定用の構造体を取得します。
                                         // SPIバスの設定
      cfg.spi_host = SPI2_HOST;          // 使用するSPIを選択 (VSPI_HOST or HSPI_HOST)
      cfg.spi_mode = 0;                  // SPI通信モードを設定 (0 ~ 3)
      cfg.freq_write = 80000000;         // 送信時のSPIクロック(最大80MHz,80MHzを整数割値に丸め)
      cfg.freq_read = 20000000;          // 受信時のSPIクロック
      cfg.spi_3wire = true;              // 受信をMOSIピンで行う場合はtrueを設定
      cfg.use_lock = true;               // トランザクションロックを使用する場合はtrueを設定
      cfg.dma_channel = SPI_DMA_CH_AUTO; // 使用DMAチャンネル設定(1or2,0=disable)(0=DMA不使用)
      cfg.pin_sclk = 6;                  // SPIのSCLKピン番号を設定 SCK
      cfg.pin_mosi = 7;                  // SPIのMOSIピン番号を設定 SDI
      cfg.pin_miso = -1;                 // SPIのMISOピン番号を設定 (-1 = disable) SDO
      cfg.pin_dc = 2;                    // SPIのD/C ピン番号を設定 (-1 = disable) RS
      // SDカードと共通のSPIバスを使う場合、MISOは省略せず必ず設定してください。
      _bus_instance.config(cfg);              // 設定値をバスに反映します。
      _panel_instance.setBus(&_bus_instance); // バスをパネルにセットします。
    }
    {                                      // 表示パネル制御の設定を行います。
      auto cfg = _panel_instance.config(); // 表示パネル設定用の構造体を取得します。
      cfg.pin_cs = 10;                     // CS  が接続されているピン番号(-1 = disable)
      cfg.pin_rst = -1;                    // RST が接続されているピン番号(-1 = disable)
      cfg.pin_busy = -1;                   // BUSYが接続されているピン番号(-1 = disable)
      cfg.memory_width = 240;              // ドライバICがサポートしている最大の幅
      cfg.memory_height = 240;             // ドライバICがサポートしている最大の高さ
      cfg.panel_width = 240;               // 実際に表示可能な幅
      cfg.panel_height = 240;              // 実際に表示可能な高さ
      cfg.offset_x = 0;                    // パネルのX方向オフセット量
      cfg.offset_y = 0;                    // パネルのY方向オフセット量
      cfg.offset_rotation = 0;             // 回転方向の値のオフセット 0~7 (4~7は上下反転)
      cfg.dummy_read_pixel = 8;            // ピクセル読出し前のダミーリードのビット数
      cfg.dummy_read_bits = 1;             // ピクセル外のデータ読出し前のダミーリードのビット数
      cfg.readable = false;                // データ読出しが可能な場合 trueに設定
      cfg.invert = true;                   // パネルの明暗が反転場合 trueに設定
      cfg.rgb_order = false;               // パネルの赤と青が入れ替わる場合 trueに設定 ok
      cfg.dlen_16bit = false;              // データ長16bit単位で送信するパネル trueに設定
      cfg.bus_shared = false;              // SDカードとバスを共有 trueに設定
      _panel_instance.config(cfg);
    }
    {                                      // バックライト制御の設定を行います。(必要なければ削除）
      auto cfg = _light_instance.config(); // バックライト設定用の構造体を取得します。
      cfg.pin_bl = 3;                      // バックライトが接続されているピン番号 BL
      cfg.invert = false;                  // バックライトの輝度を反転させる場合 true
      cfg.freq = 44100;                    // バックライトのPWM周波数
      cfg.pwm_channel = 7;                 // 使用するPWMのチャンネル番号
      _light_instance.config(cfg);
      _panel_instance.setLight(&_light_instance); // バックライトをパネルにセットします。
    }
    { // タッチスクリーン制御の設定を行います。（必要なければ削除）
      auto cfg = _touch_instance.config();
      cfg.x_min = 0;           // タッチスクリーンから得られる最小のX値(生の値)
      cfg.x_max = 240;         // タッチスクリーンから得られる最大のX値(生の値)
      cfg.y_min = 0;           // タッチスクリーンから得られる最小のY値(生の値)
      cfg.y_max = 240;         // タッチスクリーンから得られる最大のY値(生の値)
      cfg.pin_int = 0;         // INTが接続されているピン番号, TP IRQ
      cfg.bus_shared = true;   // 画面と共通のバスを使用している場合 trueを設定
      cfg.offset_rotation = 6; // 表示とタッチの向きのが一致しない場合の調整 0~7の値で設定
      cfg.i2c_port = I2C_NUM_0;
      cfg.pin_sda = 4;
      cfg.pin_scl = 5;
      cfg.pin_rst = 1;
      cfg.freq = 400000;
      cfg.i2c_addr = 0x15;
      _touch_instance.config(cfg);
      _panel_instance.setTouch(&_touch_instance);
    }
    setPanel(&_panel_instance); // 使用するパネルをセットします。
  }
};
extern LGFX tft;
#elif eTFT_DEVICE == eC3OLED // SSD1306 I2C display
// コンストラクタを作成し、ここで各種設定を行います。
// #define LGFX_USE_V1
// #include <HTTPClient.h>
#include <LovyanGFX.hpp>

class LGFX : public lgfx::LGFX_Device
{
  lgfx::Panel_SSD1306 _panel_instance; // SSD1306構造体のインスタンス
  lgfx::Bus_I2C _bus_instance;         // バス設定用の構造体を取得します。

  // コンストラクタ

public:
  LGFX(void)
  {
    {                                    // I2Cバスクラスの構造体に設定。
      auto cfg = _bus_instance.config(); // I2Cバス構造体インスタンスの取得
      cfg.i2c_port = 1;                  // 使用するI2Cポートを選択 (0 or 1)Wire0, Wire1の選択
      cfg.freq_write = 100000;           // 送信時のクロック ｸﾛｯｸ周波数
      cfg.freq_read = 100000;            // 受信時のクロック ｸﾛｯｸ周波数
      cfg.pin_sda = 5;                   // SDAを接続しているピン番号 SDAピン
      cfg.pin_scl = 6;                   // SCLを接続しているピン番号 SCLピン
      cfg.i2c_addr = 0x3C;               // I2Cデバイスのアドレス スレーブアドレス

      _bus_instance.config(cfg);              // 設定値をバスに反映します。
      _panel_instance.setBus(&_bus_instance); // バスをパネルにセットします。
    }
    { // 表示パネル制御の設定を行います。
      auto cfg = _panel_instance.config();
      // 以下はST7735やILI9163のようにピクセル数が可変のドライバで表示がずれる場合にのみ設定してください。
      // cfg.memory_width  = 128;      // ドライバICがサポートしている最大の幅
      // cfg.memory_height =  64;      // ドライバICがサポートしている最大の高さ
      cfg.panel_width = 74;  // actual displayable width. Note: width/height swapped due to the rotation
      cfg.panel_height = 40; // Actual displayable height Note: width/height swapped due to the rotation
      cfg.memory_width = 74;
      cfg.memory_height = 40;

      cfg.offset_rotation = 0;     // 回転方向のオフセット 0~7 (4~7は上下反転)
      _panel_instance.config(cfg); // 再設定
    }
    setPanel(&_panel_instance); // 使用するパネルをセットします。
  }
};
extern LGFX tft;
#elif eTFT_DEVICE == eSSD1306_V2 // SSD1306 I2C display
// コンストラクタを作成し、ここで各種設定を行います。
// #define LGFX_USE_V1
// #include <HTTPClient.h>
#include <LovyanGFX.hpp>

class LGFX : public lgfx::LGFX_Device
{
  lgfx::Panel_SSD1306 _panel_instance; // SSD1306構造体のインスタンス
  lgfx::Bus_I2C _bus_instance;         // バス設定用の構造体を取得します。

  // コンストラクタ

public:
  LGFX(void)
  {
    {                                    // I2Cバスクラスの構造体に設定。
      auto cfg = _bus_instance.config(); // I2Cバス構造体インスタンスの取得
      cfg.i2c_port = 1;                  // 使用するI2Cポートを選択 (0 or 1)Wire0, Wire1の選択
      cfg.freq_write = 400000;           // 送信時のクロック ｸﾛｯｸ周波数
      cfg.freq_read = 400000;            // 受信時のクロック ｸﾛｯｸ周波数
      cfg.pin_sda = CONFIG_OLED_I2C_SDA; // SDAを接続しているピン番号 SDAピン
      cfg.pin_scl = CONFIG_OLED_I2C_SCL; // SCLを接続しているピン番号 SCLピン
      cfg.i2c_addr = 0x3C;               // I2Cデバイスのアドレス スレーブアドレス

      _bus_instance.config(cfg);              // 設定値をバスに反映します。
      _panel_instance.setBus(&_bus_instance); // バスをパネルにセットします。
    }
    { // 表示パネル制御の設定を行います。
      auto cfg = _panel_instance.config();
      // 以下はST7735やILI9163のようにピクセル数が可変のドライバで表示がずれる場合にのみ設定してください。
      // cfg.memory_width  = 128;      // ドライバICがサポートしている最大の幅
      // cfg.memory_height =  64;      // ドライバICがサポートしている最大の高さ
      cfg.panel_width = 128; // actual displayable width. Note: width/height swapped due to the rotation
      cfg.panel_height = 96; // Actual displayable height Note: width/height swapped due to the rotation
      cfg.memory_width = 128;
      cfg.memory_height = 96;
      cfg.offset_x = 0; // Panel offset in X direction
      cfg.offset_y = 0; // Y direction offset amount of the panel

      cfg.offset_rotation = 2;     // 回転方向のオフセット 0~7 (4~7は上下反転)
      _panel_instance.config(cfg); // 再設定
    }
    setPanel(&_panel_instance); // 使用するパネルをセットします。
  }
};
extern LGFX tft;
#elif eTFT_DEVICE == eTDISPLAY // ST7789 TDISPLAY

#include <HTTPClient.h>
#include <LovyanGFX.hpp>

class LGFX : public lgfx::LGFX_Device
{
  lgfx::Panel_ST7789 _panel_instance;
  lgfx::Bus_SPI _bus_instance;
  lgfx::Light_PWM _light_instance;

public:
  LGFX(void)
  {
    {
      auto cfg = _bus_instance.config();

      cfg.spi_host = SPI3_HOST; // SPI2_HOST is in use by the RGB led
      //      cfg.spi_host    = VSPI_HOST;              // SPI2_HOST is in use by the RGB led  T-DISPÜLAY 135x240
      cfg.spi_mode = 0;          // Set SPI communication mode (0 ~ 3)
      cfg.freq_write = 40000000; // SPI clock when sending (max 80MHz, rounded to 80MHz divided by an integer)
      cfg.freq_read = 6000000;   // SPI clock when receiving
      cfg.spi_3wire = true;      // Set true when receiving on the MOSI pin
      cfg.use_lock = true;       // Set true when using transaction lock
                                 //      cfg.dma_channel = SPI_DMA_CH_AUTO;        // Set the DMA channel to use (0=not use DMA / 1=1ch / 2=ch / SPI_DMA_CH_AUTO=auto setting)
      cfg.dma_channel = 1;       // Set the DMA channel to use (0=not use DMA / 1=1ch / 2=ch / SPI_DMA_CH_AUTO=auto setting)

      cfg.pin_sclk = CONFIG_TFT_DEFAULT_SCLK; // set SPI SCLK pin number
      cfg.pin_mosi = CONFIG_TFT_DEFAULT_MOSI; // Set MOSI pin number for SPI
      cfg.pin_miso = CONFIG_TFT_DEFAULT_MISO; // Set MISO pin for SPI (-1 = disable)
      cfg.pin_dc = CONFIG_TFT_DEFAULT_DC;     // Set SPI D/C pin number (-1 = disable)

      _bus_instance.config(cfg);              // Apply the setting value to the bus.
      _panel_instance.setBus(&_bus_instance); // Sets the bus to the panel.
    }

    {
      auto cfg = _panel_instance.config(); // Obtain the structure for display panel settings.

      cfg.pin_cs = CONFIG_TFT_DEFAULT_CS;   // Pin number to which CS is connected (-1 = disable)
      cfg.pin_rst = CONFIG_TFT_DEFAULT_RST; // pin number where RST is connected (-1 = disable)
      cfg.pin_busy = -1;                    // pin number to which BUSY is connected (-1 = disable)

      cfg.panel_width = TFT_WIDTH; // actual displayable width. Note: width/height swapped due to the rotation
      cfg.panel_height = TFT_HEIGHT;
      cfg.offset_x = 0;         // Panel offset in X direction
      cfg.offset_y = 0;         // Y direction offset amount of the panel
      cfg.offset_rotation = 0;  // Rotation direction value offset 0~7 (4~7 are upside down)
      cfg.dummy_read_pixel = 8; // Number of bits for dummy read before pixel read
      cfg.dummy_read_bits = 1;  // Number of dummy read bits before non-pixel data read
      cfg.readable = true;      // set to true if data can be read
      cfg.invert = true;
      cfg.rgb_order = false;
      cfg.dlen_16bit = false; // Set to true for panels that transmit data length in 16-bit units with 16-bit parallel or SPI
      cfg.bus_shared = true;  // If the bus is shared with the SD card, set to true (bus control with drawJpgFile etc.)
      cfg.memory_width = TFT_WIDTH;
      cfg.memory_height = TFT_HEIGHT;
      // Please set the following only when the display is shifted with a driver with a variable number of pixels such as ST7735 or ILI9163.

      _panel_instance.config(cfg);
    }

    {
      auto cfg = _light_instance.config();

      cfg.pin_bl = TFT_BL; // pin number to which the backlight is connected
      cfg.invert = true;   // true to invert backlight brightness
      cfg.freq = 12000;    // Backlight PWM frequency
      cfg.pwm_channel = 7; // PWM channel number to use

      _light_instance.config(cfg);
      _panel_instance.setLight(&_light_instance);
    }

    setPanel(&_panel_instance);
  }
};
extern LGFX tft;

#elif eTFT_DEVICE == eTDISPLAY_114 // ST7789 TDISPLAY

#include <HTTPClient.h>
#include <LovyanGFX.hpp>

class LGFX : public lgfx::LGFX_Device
{
  lgfx::Panel_ST7789 _panel_instance;
  lgfx::Bus_SPI _bus_instance;
  lgfx::Light_PWM _light_instance;

public:
  LGFX(void)
  {
    {
      auto cfg = _bus_instance.config();

      // cfg.spi_host    = SPI3_HOST;              // SPI2_HOST is in use by the RGB led
      cfg.spi_host = VSPI_HOST;  // SPI2_HOST is in use by the RGB led  T-DISPÜLAY 135x240
      cfg.spi_mode = 0;          // Set SPI communication mode (0 ~ 3)
      cfg.freq_write = 40000000; // SPI clock when sending (max 80MHz, rounded to 80MHz divided by an integer)
      cfg.freq_read = 14000000;  // SPI clock when receiving
      cfg.spi_3wire = true;      // Set true when receiving on the MOSI pin
      cfg.use_lock = true;       // Set true when using transaction lock
                                 //      cfg.dma_channel = SPI_DMA_CH_AUTO;        // Set the DMA channel to use (0=not use DMA / 1=1ch / 2=ch / SPI_DMA_CH_AUTO=auto setting)
      cfg.dma_channel = 1;       // Set the DMA channel to use (0=not use DMA / 1=1ch / 2=ch / SPI_DMA_CH_AUTO=auto setting)

      cfg.pin_sclk = CONFIG_TFT_DEFAULT_SCLK; // set SPI SCLK pin number
      cfg.pin_mosi = CONFIG_TFT_DEFAULT_MOSI; // Set MOSI pin number for SPI
      cfg.pin_miso = CONFIG_TFT_DEFAULT_MISO; // Set MISO pin for SPI (-1 = disable)
      cfg.pin_dc = CONFIG_TFT_DEFAULT_DC;     // Set SPI D/C pin number (-1 = disable)

      _bus_instance.config(cfg);              // Apply the setting value to the bus.
      _panel_instance.setBus(&_bus_instance); // Sets the bus to the panel.
    }

    {
      auto cfg = _panel_instance.config(); // Obtain the structure for display panel settings.

      cfg.pin_cs = CONFIG_TFT_DEFAULT_CS;   // Pin number to which CS is connected (-1 = disable)
      cfg.pin_rst = CONFIG_TFT_DEFAULT_RST; // pin number where RST is connected (-1 = disable)
      cfg.pin_busy = -1;                    // pin number to which BUSY is connected (-1 = disable)

      cfg.panel_width = TFT_WIDTH; // actual displayable width. Note: width/height swapped due to the rotation
      cfg.panel_height = TFT_HEIGHT;
      cfg.offset_x = 52;         // Panel offset in X direction
      cfg.offset_y = 40;         // Y direction offset amount of the panel
      cfg.offset_rotation = 0;   // Rotation direction value offset 0~7 (4~7 are upside down)
      cfg.dummy_read_pixel = 16; // Number of bits for dummy read before pixel read
      cfg.dummy_read_bits = 1;   // Number of dummy read bits before non-pixel data read
      cfg.readable = true;       // set to true if data can be read
      cfg.invert = true;
      cfg.rgb_order = false;
      cfg.dlen_16bit = false; // Set to true for panels that transmit data length in 16-bit units with 16-bit parallel or SPI
      cfg.bus_shared = true;  // If the bus is shared with the SD card, set to true (bus control with drawJpgFile etc.)
      cfg.memory_width = TFT_WIDTH;
      cfg.memory_height = TFT_HEIGHT;
      // Please set the following only when the display is shifted with a driver with a variable number of pixels such as ST7735 or ILI9163.

      _panel_instance.config(cfg);
    }

    {
      auto cfg = _light_instance.config();

      cfg.pin_bl = TFT_BL; // pin number to which the backlight is connected
      cfg.invert = true;   // true to invert backlight brightness
      cfg.freq = 12000;    // Backlight PWM frequency
      cfg.pwm_channel = 7; // PWM channel number to use

      _light_instance.config(cfg);
      _panel_instance.setLight(&_light_instance);
    }

    setPanel(&_panel_instance);
  }
};
extern LGFX tft;

#elif eTFT_DEVICE == eST7789 // ST7789 TDISPLAY

#include <HTTPClient.h>
#include <LovyanGFX.hpp>

class LGFX : public lgfx::LGFX_Device
{
  // lgfx::Panel_ST7789 _panel_instance;
  lgfx::Panel_ILI9341 _panel_instance;
  lgfx::Bus_SPI _bus_instance;
  lgfx::Light_PWM _light_instance;
  lgfx::Touch_XPT2046 _touch_instance;

public:
  LGFX(void)
  {
    {
      auto cfg = _bus_instance.config();
      cfg.spi_host = SPI2_HOST;          // SPI2_HOST is in use by the RGB led
      cfg.spi_mode = 0;                   // Set SPI communication mode (0 ~ 3)
      cfg.freq_write = 40000000;         // SPI clock when sending (max 80MHz, rounded to 80MHz divided by an integer)
      cfg.freq_read = 6000000;           // SPI clock when receiving
      cfg.spi_3wire = true;              // Set true when receiving on the MOSI pin
      cfg.use_lock = true;               // Set true when using transaction lock
      cfg.dma_channel = SPI_DMA_CH_AUTO; // Set the DMA channel to use (0=not use DMA / 1=1ch / 2=ch / SPI_DMA_CH_AUTO=auto setting)

      cfg.pin_sclk = CONFIG_TFT_DEFAULT_SCLK; // set SPI SCLK pin number
      cfg.pin_mosi = CONFIG_TFT_DEFAULT_MOSI; // Set MOSI pin number for SPI
      cfg.pin_miso = CONFIG_TFT_DEFAULT_MISO; // Set MISO pin for SPI (-1 = disable)
      cfg.pin_dc = CONFIG_TFT_DEFAULT_DC;     // Set SPI D/C pin number (-1 = disable)

      _bus_instance.config(cfg);              // Apply the setting value to the bus.
      _panel_instance.setBus(&_bus_instance); // Sets the bus to the panel.
    }

    {
      auto cfg = _panel_instance.config(); // Obtain the structure for display panel settings.

      cfg.pin_cs = CONFIG_TFT_DEFAULT_CS;   // Pin number to which CS is connected (-1 = disable)
      cfg.pin_rst = CONFIG_TFT_DEFAULT_RST; // pin number where RST is connected (-1 = disable)
      cfg.pin_busy = -1;                    // pin number to which BUSY is connected (-1 = disable)

      cfg.panel_width = TFT_WIDTH;   // actual displayable width. Note: width/height swapped due to the rotation
      cfg.panel_height = TFT_HEIGHT; // Actual displayable height Note: width/height swapped due to the rotation
      cfg.offset_x = 0;              // Panel offset in X direction
      cfg.offset_y = 0;              // Y direction offset amount of the panel
      cfg.offset_rotation = 0;       // Rotation direction value offset 0~7 (4~7 are upside down)
      cfg.dummy_read_pixel = 8;      // Number of bits for dummy read before pixel read
      cfg.dummy_read_bits = 1;       // Number of dummy read bits before non-pixel data read
      cfg.readable = true;           // set to true if data can be read
      cfg.invert = false;
      cfg.rgb_order = false;
      cfg.dlen_16bit = false; // Set to true for panels that transmit data length in 16-bit units with 16-bit parallel or SPI
      cfg.bus_shared = true;  // If the bus is shared with the SD card, set to true (bus control with drawJpgFile etc.)
      cfg.memory_width = TFT_WIDTH;
      cfg.memory_height = TFT_HEIGHT;
      // Please set the following only when the display is shifted with a driver with a variable number of pixels such as ST7735 or ILI9163.

      _panel_instance.config(cfg);
    }

    {
      auto cfg = _light_instance.config();

      cfg.pin_bl = TFT_BL; // pin number to which the backlight is connected
      cfg.invert = true;   // true to invert backlight brightness
      cfg.freq = 12000;    // Backlight PWM frequency
      cfg.pwm_channel = 7; // PWM channel number to use

      _light_instance.config(cfg);
      _panel_instance.setLight(&_light_instance);
    }
    { // タッチスクリーン制御の設定を行います。（必要なければ削除）
      auto cfg = _touch_instance.config();
      cfg.x_min = 300;         // タッチスクリーンから得られる最小のX値(生の値)
      cfg.x_max = 3900;        // タッチスクリーンから得られる最大のX値(生の値)
      cfg.y_min = 200;         // タッチスクリーンから得られる最小のY値(生の値)
      cfg.y_max = 3700;        // タッチスクリーンから得られる最大のY値(生の値)
      cfg.pin_int = 36;        // INTが接続されているピン番号, TP IRQ
      cfg.bus_shared = true;   // 画面と共通のバスを使用している場合 trueを設定
      cfg.offset_rotation = 6; // 表示とタッチの向きのが一致しない場合の調整 0~7の値で設定
                               // SPI接続の場合
#if BUILD_SYS == SYS_P4_DEV
      cfg.spi_host = HSPI; // 使用するSPIを選択 (HSPI_HOST or VSPI_HOST)
#else !ARDUINO_ARCH_ESP8266
      cfg.spi_host = VSPI_HOST; // 使用するSPIを選択 (HSPI_HOST or VSPI_HOST)
#endif

      /*cfg.freq = 1000000; // SPIクロックを設定
      cfg.pin_sclk = 25;  // SCLKが接続されているピン番号, TP CLK
      cfg.pin_mosi = 32;  // MOSIが接続されているピン番号, TP DIN
      cfg.pin_miso = 39;  // MISOが接続されているピン番号, TP DOUT
      cfg.pin_cs = 33;    // CS  が接続されているピン番号, TP CS*/

      cfg.freq = 1000000;                     // SPIクロックを設定
      cfg.pin_sclk = CONFIG_TFT_DEFAULT_SCLK; // SCLKが接続されているピン番号, TP CLK
      cfg.pin_mosi = CONFIG_TFT_DEFAULT_MOSI; // MOSIが接続されているピン番号, TP DIN
      cfg.pin_miso = CONFIG_TFT_DEFAULT_MISO; // MISOが接続されているピン番号, TP DOUT
      cfg.pin_cs = 33;                        // CS  が接続されているピン番号, TP CS
      _touch_instance.config(cfg);
      _panel_instance.setTouch(&_touch_instance); // タッチスクリーンをパネルにセットします。
    }

    setPanel(&_panel_instance); // 使用するパネルをセットします。
  }
};
extern LGFX tft;
#elif eTFT_DEVICE == eTFTEYES // ST7735

#include <HTTPClient.h>
#include <LovyanGFX.hpp>

class LGFX : public lgfx::LGFX_Device
{
  lgfx::Panel_ST7735S _panel_instance;
  lgfx::Bus_SPI _bus_instance;

public:
  LGFX(void)
  {
    {
      auto cfg = _bus_instance.config();

      cfg.spi_host = SPI3_HOST;          // SPI2_HOST is in use by the RGB led
      cfg.spi_mode = 0;                  // Set SPI communication mode (0 ~ 3)
      cfg.freq_write = 20000000;         // SPI clock when sending (max 80MHz, rounded to 80MHz divided by an integer)
      cfg.freq_read = 16000000;          // SPI clock when receiving
      cfg.spi_3wire = true;              // Set true when receiving on the MOSI pin
      cfg.use_lock = false;              // Set true when using transaction lock
      cfg.dma_channel = SPI_DMA_CH_AUTO; // Set the DMA channel to use (0=not use DMA / 1=1ch / 2=ch / SPI_DMA_CH_AUTO=auto setting)

      cfg.pin_sclk = CONFIG_TFT_DEFAULT_SCLK; // set SPI SCLK pin number
      cfg.pin_mosi = CONFIG_TFT_DEFAULT_MOSI; // Set MOSI pin number for SPI
      cfg.pin_miso = CONFIG_TFT_DEFAULT_MISO; // Set MISO pin for SPI (-1 = disable)
      cfg.pin_dc = CONFIG_TFT_DEFAULT_DC;     // Set SPI D/C pin number (-1 = disable)

      _bus_instance.config(cfg);              // Apply the setting value to the bus.
      _panel_instance.setBus(&_bus_instance); // Sets the bus to the panel.
    }

    {
      auto cfg = _panel_instance.config(); // Obtain the structure for display panel settings.

      cfg.pin_cs = CONFIG_TFT_DEFAULT_CS;   // Pin number to which CS is connected (-1 = disable)
      cfg.pin_rst = CONFIG_TFT_DEFAULT_RST; // pin number where RST is connected (-1 = disable)
      cfg.pin_busy = -1;                    // pin number to which BUSY is connected (-1 = disable)

      cfg.panel_width = TFT_WIDTH;   // actual displayable width. Note: width/height swapped due to the rotation
      cfg.panel_height = TFT_HEIGHT; // Actual displayable height Note: width/height swapped due to the rotation
      cfg.offset_x = 0;              // Panel offset in X direction
      cfg.offset_y = 0;              // Y direction offset amount of the panel
      cfg.offset_rotation = 0;       // Rotation direction value offset 0~7 (4~7 are upside down)
      cfg.dummy_read_pixel = 8;      // Number of bits for dummy read before pixel read
      cfg.dummy_read_bits = 1;       // Number of dummy read bits before non-pixel data read
      cfg.readable = true;           // set to true if data can be read
      cfg.invert = true;
      cfg.rgb_order = false;
      cfg.dlen_16bit = false; // Set to true for panels that transmit data length in 16-bit units with 16-bit parallel or SPI
      cfg.bus_shared = true;  // If the bus is shared with the SD card, set to true (bus control with drawJpgFile etc.)

      // Please set the following only when the display is shifted with a driver with a variable number of pixels such as ST7735 or ILI9163.
      cfg.memory_width = TFT_WIDTH;   // Maximum width supported by driver IC
      cfg.memory_height = TFT_HEIGHT; // Maximum height supported by driver IC

      _panel_instance.config(cfg);
    }

    setPanel(&_panel_instance);
  }
};
extern LGFX tft;

#elif eTFT_DEVICE == eTFT144 // ST7735

#include <HTTPClient.h>
#include <LovyanGFX.hpp>

class LGFX : public lgfx::LGFX_Device
{
  lgfx::Panel_ST7735S _panel_instance;
  lgfx::Bus_SPI _bus_instance;
  lgfx::Light_PWM _light_instance;

public:
  LGFX(void)
  {
    {
      auto cfg = _bus_instance.config();

      cfg.spi_host = SPI3_HOST;          // SPI2_HOST is in use by the RGB led
      cfg.spi_mode = 0;                  // Set SPI communication mode (0 ~ 3)
      cfg.freq_write = 27000000;         // SPI clock when sending (max 80MHz, rounded to 80MHz divided by an integer)
      cfg.freq_read = 16000000;          // SPI clock when receiving
      cfg.spi_3wire = true;              // Set true when receiving on the MOSI pin
      cfg.use_lock = false;              // Set true when using transaction lock
      cfg.dma_channel = SPI_DMA_CH_AUTO; // Set the DMA channel to use (0=not use DMA / 1=1ch / 2=ch / SPI_DMA_CH_AUTO=auto setting)

      cfg.pin_sclk = CONFIG_TFT_DEFAULT_SCLK; // set SPI SCLK pin number
      cfg.pin_mosi = CONFIG_TFT_DEFAULT_MOSI; // Set MOSI pin number for SPI
      cfg.pin_miso = CONFIG_TFT_DEFAULT_MISO; // Set MISO pin for SPI (-1 = disable)
      cfg.pin_dc = CONFIG_TFT_DEFAULT_DC;     // Set SPI D/C pin number (-1 = disable)

      _bus_instance.config(cfg);              // Apply the setting value to the bus.
      _panel_instance.setBus(&_bus_instance); // Sets the bus to the panel.
    }

    {
      auto cfg = _panel_instance.config(); // Obtain the structure for display panel settings.

      cfg.pin_cs = CONFIG_TFT_DEFAULT_CS;   // Pin number to which CS is connected (-1 = disable)
      cfg.pin_rst = CONFIG_TFT_DEFAULT_RST; // pin number where RST is connected (-1 = disable)
      cfg.pin_busy = -1;                    // pin number to which BUSY is connected (-1 = disable)

      cfg.panel_width = TFT_WIDTH;   // actual displayable width. Note: width/height swapped due to the rotation
      cfg.panel_height = TFT_HEIGHT; // Actual displayable height Note: width/height swapped due to the rotation
      cfg.offset_x = 0;              // Panel offset in X direction
      cfg.offset_y = 0;              // Y direction offset amount of the panel
      cfg.offset_rotation = 0;       // Rotation direction value offset 0~7 (4~7 are upside down)
      cfg.dummy_read_pixel = 8;      // Number of bits for dummy read before pixel read
      cfg.dummy_read_bits = 1;       // Number of dummy read bits before non-pixel data read
      cfg.readable = true;           // set to true if data can be read
      cfg.invert = true;
      cfg.rgb_order = false;
      cfg.dlen_16bit = false; // Set to true for panels that transmit data length in 16-bit units with 16-bit parallel or SPI
      cfg.bus_shared = true;  // If the bus is shared with the SD card, set to true (bus control with drawJpgFile etc.)

      // Please set the following only when the display is shifted with a driver with a variable number of pixels such as ST7735 or ILI9163.
      cfg.memory_width = 132;  // Maximum width supported by driver IC
      cfg.memory_height = 160; // Maximum height supported by driver IC

      _panel_instance.config(cfg);
    }

    {
      auto cfg = _light_instance.config();

      cfg.pin_bl = TFT_BL; // pin number to which the backlight is connected
      cfg.invert = true;   // true to invert backlight brightness
      cfg.freq = 12000;    // Backlight PWM frequency
      cfg.pwm_channel = 7; // PWM channel number to use

      _light_instance.config(cfg);
      _panel_instance.setLight(&_light_instance);
    }

    setPanel(&_panel_instance);
  }
};
extern LGFX tft;
#elif eTFT_DEVICE == ili9341 && BUILD_SYS == SYS_P4_DEV
#include <LovyanGFX.hpp>
class LGFX : public lgfx::LGFX_Device
{
  //  lgfx::Panel_ILI9341_2 _panel_instance; // chech also Panel_ILI9341 when Problems
  //  lgfx::Panel_ILI9341_2 _panel_instance; // chech also Panel_ILI9341 when Problems
  //  lgfx::Panel_ILI9341 _panel_instance;
  lgfx::Panel_ILI9341 _panel_instance;
  lgfx::Bus_SPI _bus_instance;
  lgfx::Light_PWM _light_instance;
  lgfx::Touch_XPT2046 _touch_instance;
  //----------------------------------------------------------------------
public:
  LGFX(void)
  {
    {                                         // バス制御の設定を行います。
      auto cfg = _bus_instance.config();      // バス設定用の構造体を取得します。
                                              // SPIバスの設定
      cfg.spi_host = SPI2_HOST;               // 使用するSPIを選択 (VSPI_HOST or HSPI_HOST)
      cfg.use_lock = true;                    // トランザクションロックを使用する場合はtrueを設定
      cfg.dma_channel = 0;                    // 使用DMAチャンネル設定(1or2,0=disable)(0=DMA不使用)
      cfg.spi_mode = 0;                       // SPI通信モードを設定 (0 ~ 3)
      cfg.freq_write = 40000000;              // 送信時のSPIクロック(最大80MHz,80MHzを整数割値に丸め)
      cfg.freq_read = 16000000;               // 受信時のSPIクロック
      cfg.spi_3wire = true;                   // 受信をMOSIピンで行う場合はtrueを設定
      cfg.pin_sclk = CONFIG_TFT_DEFAULT_SCLK; // SPIのSCLKピン番号を設定 SCK
      cfg.pin_mosi = CONFIG_TFT_DEFAULT_MOSI; // SPIのMOSIピン番号を設定 SDI
      cfg.pin_miso = CONFIG_TFT_DEFAULT_MISO; // SPIのMISOピン番号を設定 (-1 = disable) SDOz
      cfg.pin_dc = CONFIG_TFT_DEFAULT_DC;     // SPIのD/C ピン番号を設定 (-1 = disable) RS
      // SDカードと共通のSPIバスを使う場合、MISOは省略せず必ず設定してください。
      _bus_instance.config(cfg);              // 設定値をバスに反映します。
      _panel_instance.setBus(&_bus_instance); // バスをパネルにセットします。
    }
    {                                       // 表示パネル制御の設定を行います。
      auto cfg = _panel_instance.config();  // 表示パネル設定用の構造体を取得します。
      cfg.pin_cs = CONFIG_TFT_DEFAULT_CS;   // CS  が接続されているピン番号(-1 = disable)
      cfg.pin_rst = CONFIG_TFT_DEFAULT_RST; // RST が接続されているピン番号(-1 = disable)
      cfg.pin_busy = -1;                    // BUSYが接続されているピン番号(-1 = disable)
      cfg.memory_width = TFT_WIDTH;         // ドライバICがサポートしている最大の幅
      cfg.memory_height = TFT_HEIGHT;       // ドライバICがサポートしている最大の高さ
      cfg.panel_width = TFT_WIDTH;          // 実際に表示可能な幅
      cfg.panel_height = TFT_HEIGHT;        // 実際に表示可能な高さ
      cfg.offset_x = 0;                     // パネルのX方向オフセット量
      cfg.offset_y = 0;                     // パネルのY方向オフセット量
      cfg.offset_rotation = 0;              // 回転方向の値のオフセット 0~7 (4~7は上下反転)
      cfg.dummy_read_pixel = 8;             // ピクセル読出し前のダミーリードのビット数
      cfg.dummy_read_bits = 1;              // ピクセル外のデータ読出し前のダミーリードのビット数
      cfg.readable = true;                  // データ読出しが可能な場合 trueに設定
      cfg.invert = false;                   // パネルの明暗が反転場合 trueに設定
      cfg.rgb_order = false;                // パネルの赤と青が入れ替わる場合 trueに設定 ok
      cfg.dlen_16bit = false;               // データ長16bit単位で送信するパネル trueに設定
      cfg.bus_shared = true;                // SDカードとバスを共有 trueに設定
      _panel_instance.config(cfg);
    }

    {                                      // バックライト制御の設定を行います。(必要なければ削除）
      auto cfg = _light_instance.config(); // バックライト設定用の構造体を取得します。
      cfg.pin_bl = TFT_BL;                 // バックライトが接続されているピン番号 BL
      cfg.invert = false;                  // バックライトの輝度を反転させる場合 true
      cfg.freq = 44100;                    // バックライトのPWM周波数
      cfg.pwm_channel = 7;                 // 使用するPWMのチャンネル番号
      _light_instance.config(cfg);
      _panel_instance.setLight(&_light_instance); // バックライトをパネルにセットします。
    }
    /*
     { // タッチスクリーン制御の設定を行います。（必要なければ削除）
     auto cfg = _touch_instance.config();
       cfg.x_min      = 300;    // タッチスクリーンから得られる最小のX値(生の値)
     cfg.x_max      = 3900;   // タッチスクリーンから得られる最大のX値(生の値)
     cfg.y_min      = 200;    // タッチスクリーンから得られる最小のY値(生の値)
     cfg.y_max      = 3700;   // タッチスクリーンから得られる最大のY値(生の値)

     cfg.pin_int    = 36;     // INTが接続されているピン番号, TP IRQ
     cfg.bus_shared = false;  // 画面と共通のバスを使用している場合 trueを設定
     cfg.offset_rotation = 0; // 表示とタッチの向きのが一致しない場合の調整 0~7の値で設定
     // SPI接続の場合
     cfg.spi_host = SPI3_HOST;// 使用するSPIを選択 (HSPI_HOST or VSPI_HOST)
     cfg.freq = 1000000;      // SPIクロックを設定
     cfg.pin_sclk = 38;       // SCLKが接続されているピン番号, TP CLK
     cfg.pin_mosi = 37;       // MOSIが接続されているピン番号, TP DIN
     cfg.pin_miso = 36;       // MISOが接続されているピン番号, TP DOUT
     cfg.pin_cs   = 33;       // CS  が接続されているピン番号, TP CS
     _touch_instance.config(cfg);
     _panel_instance.setTouch(&_touch_instance);  // タッチスクリーンをパネルにセットします。
     } */
    setPanel(&_panel_instance); // 使用するパネルをセットします。
  }
};
extern LGFX tft;

#elif eTFT_DEVICE == ili9341
// #include <HTTPClient.h>
#include <LovyanGFX.hpp>
// SPIClass hSPI(HSPI);//define SPI port to be used by TFT_eTouch
//----------------------------------------------------------------------
//  https://github.com/lovyan03/LovyanGFX/blob/master/examples/HowToUse/2_user_setting/2_user_setting.ino
class LGFX : public lgfx::LGFX_Device
{
  //  lgfx::Panel_ILI9341_2 _panel_instance; // chech also Panel_ILI9341 when Problems
  //  lgfx::Panel_ILI9341_2 _panel_instance; // chech also Panel_ILI9341 when Problems

#if SYS_ESP32_TFT2432R_V3 == 1
  lgfx::Panel_ST7789 _panel_instance; // workaraound fron 2432S028 V3
#else
  lgfx::Panel_ILI9341 _panel_instance; // chech also Panel_ILI9341 when Problems
#endif
  lgfx::Bus_SPI _bus_instance;
#if !(ARDUINO_ARCH_ESP8266) 
  lgfx::Light_PWM _light_instance;
#endif
#if BUILD_SYS != SYS_8266_CLOCK
  lgfx::Touch_XPT2046 _touch_instance;
#endif
  //----------------------------------------------------------------------
public:
  LGFX(void)
  {
    {                                    // バス制御の設定を行います。
      auto cfg = _bus_instance.config(); // バス設定用の構造体を取得します。
                                         // SPIバスの設定
#if !ARDUINO_ARCH_ESP8266
      cfg.spi_host = VSPI_HOST; // 使用するSPIを選択 (VSPI_HOST or HSPI_HOST)
      cfg.use_lock = true;      // トランザクションロックを使用する場合はtrueを設定
      cfg.dma_channel = 1;      // 使用DMAチャンネル設定(1or2,0=disable)(0=DMA不使用)
#endif
      cfg.spi_mode = 0;                       // SPI通信モードを設定 (0 ~ 3)
      cfg.freq_write = 40000000;              // 送信時のSPIクロック(最大80MHz,80MHzを整数割値に丸め)
      cfg.freq_read = 16000000;               // 受信時のSPIクロック
      cfg.spi_3wire = true;                   // 受信をMOSIピンで行う場合はtrueを設定
      cfg.pin_sclk = CONFIG_TFT_DEFAULT_SCLK; // SPIのSCLKピン番号を設定 SCK
      cfg.pin_mosi = CONFIG_TFT_DEFAULT_MOSI; // SPIのMOSIピン番号を設定 SDI
      cfg.pin_miso = -1; // SPIのMISOピン番号を設定 (-1 = disable) SDO
      cfg.pin_dc = CONFIG_TFT_DEFAULT_DC;     // SPIのD/C ピン番号を設定 (-1 = disable) RS
      // SDカードと共通のSPIバスを使う場合、MISOは省略せず必ず設定してください。
      _bus_instance.config(cfg);              // 設定値をバスに反映します。
      _panel_instance.setBus(&_bus_instance); // バスをパネルにセットします。
    }
    {                                       // 表示パネル制御の設定を行います。
      auto cfg = _panel_instance.config();  // 表示パネル設定用の構造体を取得します。
      cfg.pin_cs = CONFIG_TFT_DEFAULT_CS;   // CS  が接続されているピン番号(-1 = disable)
      cfg.pin_rst = CONFIG_TFT_DEFAULT_RST; // RST が接続されているピン番号(-1 = disable)
      cfg.pin_busy = -1;                    // BUSYが接続されているピン番号(-1 = disable)
      cfg.memory_width = TFT_WIDTH;         // ドライバICがサポートしている最大の幅
      cfg.memory_height = TFT_HEIGHT;       // ドライバICがサポートしている最大の高さ
      cfg.panel_width = TFT_WIDTH;          // 実際に表示可能な幅
      cfg.panel_height = TFT_HEIGHT;        // 実際に表示可能な高さ
      cfg.offset_x = 0;                     // パネルのX方向オフセット量
      cfg.offset_y = 0;                     // パネルのY方向オフセット量
      cfg.offset_rotation = 0;              // 回転方向の値のオフセット 0~7 (4~7は上下反転)
      cfg.dummy_read_pixel = 8;             // ピクセル読出し前のダミーリードのビット数
      cfg.dummy_read_bits = 1;              // ピクセル外のデータ読出し前のダミーリードのビット数
      cfg.readable = true;                  // データ読出しが可能な場合 trueに設定
      cfg.invert = false;                   // パネルの明暗が反転場合 trueに設定
      cfg.rgb_order = false;                // パネルの赤と青が入れ替わる場合 trueに設定 ok
      cfg.dlen_16bit = false;               // データ長16bit単位で送信するパネル trueに設定
      cfg.bus_shared = true;                // SDカードとバスを共有 trueに設定
      _panel_instance.config(cfg);
    }
#if !(ARDUINO_ARCH_ESP8266) 
    {                                      // バックライト制御の設定を行います。(必要なければ削除）
      auto cfg = _light_instance.config(); // バックライト設定用の構造体を取得します。
      cfg.pin_bl = TFT_BL;                 // バックライトが接続されているピン番号 BL
      cfg.invert = false;                  // バックライトの輝度を反転させる場合 true
      cfg.freq = 44100;                    // バックライトのPWM周波数
      cfg.pwm_channel = 7;                 // 使用するPWMのチャンネル番号
      _light_instance.config(cfg);
      _panel_instance.setLight(&_light_instance); // バックライトをパネルにセットします。
    }
#endif

#if BUILD_SYS == SYS_ESP32_TFT2432R

    { // タッチスクリーン制御の設定を行います。（必要なければ削除）
      auto cfg = _touch_instance.config();

      cfg.x_min = 300;  // タッチスクリーンから得られる最小のX値(生の値)
      cfg.x_max = 3900; // タッチスクリーンから得られる最大のX値(生の値)
      cfg.y_min = 200;  // タッチスクリーンから得られる最小のY値(生の値)
      cfg.y_max = 3700; // タッチスクリーンから得られる最大のY値(生の値)

      cfg.pin_int = ETOUCH_IRQ;   // INTが接続されているピン番号
      cfg.bus_shared = true;      // 画面と共通のバスを使用している場合 trueを設定
      cfg.offset_rotation = 6;    // 表示とタッチの向きのが一致しない場合の調整 0~7の値で設定
      cfg.spi_host = HSPI_HOST;   // 使用するSPIを選択 (HSPI_HOST or VSPI_HOST)
      cfg.freq = 1000000;         // SPIクロックを設定
      cfg.pin_sclk = ETOUCH_SCLK; // SCLKが接続されているピン番号
      cfg.pin_mosi = ETOUCH_MOSI; // MOSIが接続されているピン番号
      cfg.pin_miso = ETOUCH_MISO; // MISOが接続されているピン番号
      cfg.pin_cs = ETOUCH_CS;     //   CSが接続されているピン番号

      _touch_instance.config(cfg);
      _panel_instance.setTouch(&_touch_instance); // タッチスクリーンをパネルにセットします。
    }

#elif BUILD_SYS != SYS_8266_CLOCK && BUILD_SYS
    { // タッチスクリーン制御の設定を行います。（必要なければ削除）
      auto cfg = _touch_instance.config();
      cfg.x_min = 300;  // タッチスクリーンから得られる最小のX値(生の値)
      cfg.x_max = 3900; // タッチスクリーンから得られる最大のX値(生の値)
      cfg.y_min = 200;  // タッチスクリーンから得られる最小のY値(生の値)
      cfg.y_max = 3700; // タッチスクリーンから得られる最大のY値(生の値)

      cfg.pin_int = -1;        // INTが接続されているピン番号, TP IRQ
      cfg.bus_shared = false;  // 画面と共通のバスを使用している場合 trueを設定
      cfg.offset_rotation = 0; // 表示とタッチの向きのが一致しない場合の調整 0~7の値で設定
                               // SPI接続の場合

#ifndef ARDUINO_ARCH_ESP8266
     cfg.spi_host = HSPI_HOST; // 使用するSPIを選択 (HSPI_HOST or VSPI_HOST)
#endif
      cfg.freq = 1000000; // SPIクロックを設定
                          // cfg.pin_sclk = 25;  // SCLKが接続されているピン番号, TP CLK
                          // cfg.pin_mosi = 32;  // MOSIが接続されているピン番号, TP DIN
                          // cfg.pin_miso = 39;  // MISOが接続されているピン番号, TP DOUT
      cfg.pin_cs = 33;    // CS  が接続されているピン番号, TP CS
      _touch_instance.config(cfg);
      _panel_instance.setTouch(&_touch_instance); // タッチスクリーンをパネルにセットします。
    }
#endif

    setPanel(&_panel_instance); // 使用するパネルをセットします。
  }
};
extern LGFX tft;

#elif eTFT_DEVICE == eST7735
// #include <HTTPClient.h>
#include <LovyanGFX.hpp>

class LGFX : public lgfx::LGFX_Device
{
  lgfx::Panel_ST7735S _panel_instance;
  lgfx::Bus_SPI _bus_instance;
  // lgfx::Light_PWM     _light_instance;

public:
  LGFX(void)
  {
    {
      auto cfg = _bus_instance.config();

      // cfg.spi_host    = SPI3_HOST;              // SPI2_HOST is in use by the RGB led
      cfg.spi_mode = 0;          // Set SPI communication mode (0 ~ 3)
      cfg.freq_write = 27000000; // SPI clock when sending (max 80MHz, rounded to 80MHz divided by an integer)
      cfg.freq_read = 16000000;  // SPI clock when receiving
      cfg.spi_3wire = true;      // Set true when receiving on the MOSI pin
      // cfg.use_lock    = false;                  // Set true when using transaction lock
      // cfg.dma_channel = SPI_DMA_CH_AUTO;        // Set the DMA channel to use (0=not use DMA / 1=1ch / 2=ch / SPI_DMA_CH_AUTO=auto setting)

      cfg.pin_sclk = CONFIG_TFT_DEFAULT_SCLK; // set SPI SCLK pin number
      cfg.pin_mosi = CONFIG_TFT_DEFAULT_MOSI; // Set MOSI pin number for SPI
      cfg.pin_miso = -1;                      // Set MISO pin for SPI (-1 = disable)
      cfg.pin_dc = CONFIG_TFT_DEFAULT_DC;     // Set SPI D/C pin number (-1 = disable)

      _bus_instance.config(cfg);              // Apply the setting value to the bus.
      _panel_instance.setBus(&_bus_instance); // Sets the bus to the panel.
    }

    {
      auto cfg = _panel_instance.config(); // Obtain the structure for display panel settings.

      cfg.pin_cs = CONFIG_TFT_DEFAULT_CS;   // Pin number to which CS is connected (-1 = disable)
      cfg.pin_rst = CONFIG_TFT_DEFAULT_RST; // pin number where RST is connected (-1 = disable)
      cfg.pin_busy = -1;                    // pin number to which BUSY is connected (-1 = disable)

      cfg.panel_width = TFT_WIDTH;   // actual displayable width. Note: width/height swapped due to the rotation
      cfg.panel_height = TFT_HEIGHT; // Actual displayable height Note: width/height swapped due to the rotation
      cfg.offset_x = 0;              // Panel offset in X direction
      cfg.offset_y = 0;              // Y direction offset amount of the panel
      cfg.offset_rotation = 0;       // Rotation direction value offset 0~7 (4~7 are upside down)
      cfg.dummy_read_pixel = 8;      // Number of bits for dummy read before pixel read
      cfg.dummy_read_bits = 1;       // Number of dummy read bits before non-pixel data read
      cfg.readable = true;           // set to true if data can be read
      cfg.invert = true;
      cfg.rgb_order = false;
      cfg.dlen_16bit = false; // Set to true for panels that transmit data length in 16-bit units with 16-bit parallel or SPI
      cfg.bus_shared = true;  // If the bus is shared with the SD card, set to true (bus control with drawJpgFile etc.)

      // Please set the following only when the display is shifted with a driver with a variable number of pixels such as ST7735 or ILI9163.
      cfg.memory_width = 132;  // Maximum width supported by driver IC
      cfg.memory_height = 160; // Maximum height supported by driver IC

      _panel_instance.config(cfg);
    }

    /*
        {
          auto cfg = _light_instance.config();

          cfg.pin_bl      = TFT_BL;           // pin number to which the backlight is connected
          cfg.invert      = true;                   // true to invert backlight brightness
          cfg.freq        = 12000;                  // Backlight PWM frequency
          cfg.pwm_channel = 7;                      // PWM channel number to use

          _light_instance.config(cfg);
          _panel_instance. setLight (&_light_instance);
        }
    */
    setPanel(&_panel_instance);
  }
};
extern LGFX tft;

#elif eTFT_DEVICE == eTFT350
// extern SPIClass hSPI(HSPI);//define SPI port to be used by TFT_eTouch

class LGFX : public lgfx::LGFX_Device
{
  lgfx::Panel_ST7796 _panel_instance;
  lgfx::Bus_SPI _bus_instance; // SPIバスのインスタンス
  lgfx::Light_PWM _light_instance;
  lgfx::Touch_XPT2046 _touch_instance;

public:
  LGFX(int imosi = CONFIG_TFT_DEFAULT_MOSI, int imiso = CONFIG_TFT_DEFAULT_MISO, int isclk = CONFIG_TFT_DEFAULT_SCLK, int idc = CONFIG_TFT_DEFAULT_DC, int ics = CONFIG_TFT_DEFAULT_CS)
  {
    {                                    // バス制御の設定を行います。
      auto cfg = _bus_instance.config(); // バス設定用の構造体を取得します。

      cfg.spi_host = SPI3_HOST;               // SPI3_HOST für 3248S035 TFT
      cfg.spi_3wire = true;                   // 受信をMOSIピンで行う場合はtrueを設定
      cfg.dma_channel = SPI_DMA_CH_AUTO;      // 使用するDMAチャンネルを設定 (0=DMA不使用 / 1=1ch / 2=ch / SPI_DMA_CH_AUTO=自動設定)
                                              // ※ ESP-IDFバージョンアップに伴い、VSPI_HOST , HSPI_HOSTの記述は非推奨になるため、エラーが出る場合は代わりにSPI2_HOST , SPI3_HOSTを使用してください。
      cfg.spi_mode = 0;                       // SPI通信モードを設定 (0 ~ 3)
      cfg.freq_write = 80000000;              // 送信時のSPIクロック (最大80MHz, 80MHzを整数で割った値に丸められます)
      cfg.freq_read = 16000000;               // 受信時のSPIクロック
      cfg.use_lock = true;                    // トランザクションロックを使用する場合はtrueを設定
                                              // ※ ESP-IDFバージョンアップに伴い、DMAチャンネルはSPI_DMA_CH_AUTO(自動設定)が推奨になりました。1ch,2chの指定は非推奨になります。
      cfg.pin_sclk = CONFIG_TFT_DEFAULT_SCLK; // SPIのSCLKピン番号を設定
      cfg.pin_mosi = CONFIG_TFT_DEFAULT_MOSI; // SPIのMOSIピン番号を設定
      cfg.pin_miso = CONFIG_TFT_DEFAULT_MISO; // SPIのMISOピン番号を設定 (-1 = disable)
      cfg.pin_dc = CONFIG_TFT_DEFAULT_DC;     // SPIのD/Cピン番号を設定  (-1 = disable)
      _bus_instance.config(cfg);              // 設定値をバスに反映します。
      _panel_instance.setBus(&_bus_instance); // バスをパネルにセットします。
    }

    {                                      // 表示パネル制御の設定を行います。
      auto cfg = _panel_instance.config(); // 表示パネル設定用の構造体を取得します。

      cfg.pin_cs = CONFIG_TFT_DEFAULT_CS;   // CSが接続されているピン番号   (-1 = disable)
      cfg.pin_rst = CONFIG_TFT_DEFAULT_RST; // RSTが接続されているピン番号  (-1 = disable)
      cfg.pin_busy = -1;                    // BUSYが接続されているピン番号 (-1 = disable)

      cfg.panel_width = TFT_WIDTH;   // 実際に表示可能な幅
      cfg.panel_height = TFT_HEIGHT; // 実際に表示可能な高さ
      cfg.offset_x = 0;              // パネルのX方向オフセット量
      cfg.offset_y = 0;              // パネルのY方向オフセット量
      cfg.offset_rotation = 0;       // 回転方向の値のオフセット 0~7 (4~7は上下反転)
      cfg.dummy_read_pixel = 8;      // ピクセル読出し前のダミーリードのビット数
      cfg.dummy_read_bits = 1;       // ピクセル以外のデータ読出し前のダミーリードのビット数
      cfg.readable = true;           // データ読出しが可能な場合 trueに設定
      cfg.invert = false;            // パネルの明暗が反転してしまう場合 trueに設定
      cfg.rgb_order = false;         // パネルの赤と青が入れ替わってしまう場合 trueに設定
      cfg.dlen_16bit = false;        // 16bitパラレルやSPIでデータ長を16bit単位で送信するパネルの場合 trueに設定
      cfg.bus_shared = false;        // SDカードとバスを共有している場合 trueに設定(drawJpgFile等でバス制御を行います)
                                     //    cfg.memory_width     =   240;  // ドライバICがサポートしている最大の幅
                                     //    cfg.memory_height    =   320;  // ドライバICがサポートしている最大の高さ

      _panel_instance.config(cfg);
    }
    {                                      // バックライト制御の設定を行います。（必要なければ削除）
      auto cfg = _light_instance.config(); // バックライト設定用の構造体を取得します。
      cfg.pin_bl = TFT_BL;                 // バックライトが接続されているピン番号
      cfg.invert = false;                  // バックライトの輝度を反転させる場合 true
      cfg.freq = 44100;                    // バックライトのPWM周波数
      cfg.pwm_channel = 7;                 // 使用するPWMのチャンネル番号
      _light_instance.config(cfg);
      _panel_instance.setLight(&_light_instance); // バックライトをパネルにセットします。
    }

    { // タッチスクリーン制御の設定を行います。（必要なければ削除）
      auto cfg = _touch_instance.config();

      cfg.x_min = 360;            // タッチスクリーンから得られる最小のX値(生の値)
      cfg.x_max = 4200;           // タッチスクリーンから得られる最大のX値(生の値)
      cfg.y_min = 180;            // タッチスクリーンから得られる最小のY値(生の値)
      cfg.y_max = 3900;           // タッチスクリーンから得られる最大のY値(生の値)
      cfg.pin_int = ETOUCH_IRQ;   // INTが接続されているピン番号
      cfg.bus_shared = true;      // 画面と共通のバスを使用している場合 trueを設定
      cfg.offset_rotation = 6;    // 表示とタッチの向きのが一致しない場合の調整 0~7の値で設定
      cfg.spi_host = VSPI_HOST;   // 使用するSPIを選択 (HSPI_HOST or VSPI_HOST)
      cfg.freq = 1000000;         // SPIクロックを設定
      cfg.pin_sclk = ETOUCH_SCLK; // SCLKが接続されているピン番号
      cfg.pin_mosi = ETOUCH_MOSI; // MOSIが接続されているピン番号
      cfg.pin_miso = ETOUCH_MISO; // MISOが接続されているピン番号
      cfg.pin_cs = ETOUCH_CS;     //   CSが接続されているピン番号

      _touch_instance.config(cfg);
      _panel_instance.setTouch(&_touch_instance); // タッチスクリーンをパネルにセットします。
    }

    setPanel(&_panel_instance); // 使用するパネルをセットします。
  }
};
extern LGFX tft;

#elif eTFT_DEVICE == eGMT020
// extern SPIClass hSPI(HSPI);//define SPI port to be used by TFT_eTouch
// #include <HTTPClient.h>
#include <LovyanGFX.hpp>

class LGFX : public lgfx::LGFX_Device
{
  lgfx::Panel_ST7796 _panel_instance;
  lgfx::Bus_SPI _bus_instance; // SPIバスのインスタンス
                               // lgfx::Light_PWM     _light_instance;
                               // lgfx::Touch_XPT2046   _touch_instance;

public:
  LGFX(int imosi = CONFIG_TFT_DEFAULT_MOSI, int imiso = CONFIG_TFT_DEFAULT_MISO, int isclk = CONFIG_TFT_DEFAULT_SCLK, int idc = CONFIG_TFT_DEFAULT_DC, int ics = CONFIG_TFT_DEFAULT_CS)
  {
    {                                    // バス制御の設定を行います。
      auto cfg = _bus_instance.config(); // バス設定用の構造体を取得します。

      cfg.spi_host = SPI3_HOST;          // SPI3_HOST für 3248S035 TFT && GMT020 an ESP32 DEv
      cfg.spi_3wire = true;              // 受信をMOSIピンで行う場合はtrueを設定
      cfg.dma_channel = SPI_DMA_CH_AUTO; // 使用するDMAチャンネルを設定 (0=DMA不使用 / 1=1ch / 2=ch / SPI_DMA_CH_AUTO=自動設定)
                                         // ※ ESP-IDFバージョンアップに伴い、VSPI_HOST , HSPI_HOSTの記述は非推奨になるため、エラーが出る場合は代わりにSPI2_HOST , SPI3_HOSTを使用してください。
      cfg.spi_mode = 0;                  // SPI通信モードを設定 (0 ~ 3)
#if defined CONFIG_IDF_TARGET_ESP32S3
      cfg.freq_write = 80000000; // 送信時のSPIクロック (最大80MHz, 80MHzを整数で割った値に丸められます)
#else
      cfg.freq_write = 40000000; // 送信時のSPIクロック (最大80MHz, 80MHzを整数で割った値に丸められます)
#endif
      cfg.freq_read = 16000000;               // 受信時のSPIクロック
      cfg.use_lock = true;                    // トランザクションロックを使用する場合はtrueを設定
                                              // ※ ESP-IDFバージョンアップに伴い、DMAチャンネルはSPI_DMA_CH_AUTO(自動設定)が推奨になりました。1ch,2chの指定は非推奨になります。
      cfg.pin_sclk = CONFIG_TFT_DEFAULT_SCLK; // SPIのSCLKピン番号を設定
      cfg.pin_mosi = CONFIG_TFT_DEFAULT_MOSI; // SPIのMOSIピン番号を設定
      cfg.pin_miso = CONFIG_TFT_DEFAULT_MISO; // SPIのMISOピン番号を設定 (-1 = disable)
      cfg.pin_dc = CONFIG_TFT_DEFAULT_DC;     // SPIのD/Cピン番号を設定  (-1 = disable)
      _bus_instance.config(cfg);              // 設定値をバスに反映します。
      _panel_instance.setBus(&_bus_instance); // バスをパネルにセットします。
    }

    {                                      // 表示パネル制御の設定を行います。
      auto cfg = _panel_instance.config(); // 表示パネル設定用の構造体を取得します。

      cfg.pin_cs = CONFIG_TFT_DEFAULT_CS;   // CSが接続されているピン番号   (-1 = disable)
      cfg.pin_rst = CONFIG_TFT_DEFAULT_RST; // RSTが接続されているピン番号  (-1 = disable)
      cfg.pin_busy = -1;                    // BUSYが接続されているピン番号 (-1 = disable)
      cfg.panel_width = TFT_WIDTH;          // 実際に表示可能な幅
      cfg.panel_height = TFT_HEIGHT;        // 実際に表示可能な高さ
#if defined CONFIG_IDF_TARGET_ESP32S3
      cfg.offset_x = 0; // set to 80 on ESP32 Dev !!?
#else
      cfg.offset_x = 0; // set to 80 on ESP32 Dev !!? Not always . check
#endif
      cfg.offset_y = 0;         // パネルのY方向オフセット量
      cfg.offset_rotation = 0;  // 回転方向の値のオフセット 0~7 (4~7は上下反転)
      cfg.dummy_read_pixel = 8; // ピクセル読出し前のダミーリードのビット数
      cfg.dummy_read_bits = 1;  // ピクセル以外のデータ読出し前のダミーリードのビット数
      cfg.readable = true;      // データ読出しが可能な場合 trueに設定
      cfg.invert = true;        // パネルの明暗が反転してしまう場合 trueに設定
      cfg.rgb_order = true;     // パネルの赤と青が入れ替わってしまう場合 trueに設定
      cfg.dlen_16bit = false;   // 16bitパラレルやSPIでデータ長を16bit単位で送信するパネルの場合 trueに設定
      cfg.bus_shared = false;   // SDカードとバスを共有している場合 trueに設定(drawJpgFile等でバス制御を行います)
                                //    cfg.memory_width     =   240;  // ドライバICがサポートしている最大の幅
                                //    cfg.memory_height    =   320;  // ドライバICがサポートしている最大の高さ

      _panel_instance.config(cfg);
    }
    /*
    { // バックライト制御の設定を行います。（必要なければ削除）
      auto cfg = _light_instance.config();    // バックライト設定用の構造体を取得します。
      cfg.pin_bl = TFT_BL;              // バックライトが接続されているピン番号
      cfg.invert = false;           // バックライトの輝度を反転させる場合 true
      cfg.freq   = 44100;           // バックライトのPWM周波数
      cfg.pwm_channel = 7;          // 使用するPWMのチャンネル番号
      _light_instance.config(cfg);
      _panel_instance.setLight(&_light_instance);  // バックライトをパネルにセットします。
    }
*/
    setPanel(&_panel_instance); // 使用するパネルをセットします。
  }
};
extern LGFX tft;

#elif eTFT_DEVICE == eTFT480
#include <HTTPClient.h>
#define LGFX_USE_V1
#include <lgfx/v1/platforms/esp32s3/Panel_RGB.hpp>
#include <lgfx/v1/platforms/esp32s3/Bus_RGB.hpp>
#include <driver/i2c.h>

class LGFX : public lgfx::LGFX_Device
{
public:
  lgfx::Bus_RGB _bus_instance;
//  lgfx::Panel_ST7701_guition_esp32_4848S040 _panel_instance;
  lgfx::Panel_ST7701_guition_esp32_4848S040 _panel_instance;
  lgfx::Touch_GT911 _touch_instance;
  lgfx::Light_PWM _light_instance;

  LGFX(void)
  {
    {
      auto cfg = _panel_instance.config();

      cfg.memory_width = 480;
      cfg.memory_height = 480;
      cfg.panel_width = 480;
      cfg.panel_height = 480;

//      cfg.offset_x = -30;
//      cfg.offset_y = -30;
      _panel_instance.config(cfg);
    }

    {
      auto cfg = _panel_instance.config_detail();

      cfg.pin_cs = GPIO_NUM_39;
      cfg.pin_sclk = GPIO_NUM_48;
      cfg.pin_mosi = GPIO_NUM_47;

      _panel_instance.config_detail(cfg);
    }

    {
      auto cfg = _bus_instance.config();
      cfg.panel = &_panel_instance;
      cfg.pin_d0 = GPIO_NUM_4;  // B0
      cfg.pin_d1 = GPIO_NUM_5;  // B1
      cfg.pin_d2 = GPIO_NUM_6;  // B2
      cfg.pin_d3 = GPIO_NUM_7;  // B3
      cfg.pin_d4 = GPIO_NUM_15; // B4

      cfg.pin_d5 = GPIO_NUM_8;   // G0
      cfg.pin_d6 = GPIO_NUM_20;  // G1
      cfg.pin_d7 = GPIO_NUM_3;   // G2
      cfg.pin_d8 = GPIO_NUM_46;  // G3
      cfg.pin_d9 = GPIO_NUM_9;   // G4
      cfg.pin_d10 = GPIO_NUM_10; // G5

      cfg.pin_d11 = GPIO_NUM_11; // R0
      cfg.pin_d12 = GPIO_NUM_12; // R1
      cfg.pin_d13 = GPIO_NUM_13; // R2
      cfg.pin_d14 = GPIO_NUM_14; // R3
      cfg.pin_d15 = GPIO_NUM_0;  // R4

      cfg.pin_henable = GPIO_NUM_18;
      cfg.pin_vsync = GPIO_NUM_17;
      cfg.pin_hsync = GPIO_NUM_16;
      cfg.pin_pclk = GPIO_NUM_21;
      cfg.freq_write = 14000000;

      cfg.hsync_polarity = 0;
      cfg.hsync_front_porch = 0; // changed to 0 from 10 , horizontal move on new 480x480 tft
      cfg.hsync_pulse_width = 8;
      cfg.hsync_back_porch = 0;   // changed to 0 from 50 , horizontal move
      cfg.vsync_polarity = 0;
      cfg.vsync_front_porch = 10;
      cfg.vsync_pulse_width = 8;
      cfg.vsync_back_porch = 20;
      cfg.pclk_idle_high = 0;
      cfg.de_idle_high = 1;

      _bus_instance.config(cfg);
    }
    _panel_instance.setBus(&_bus_instance);

    {
      auto cfg = _touch_instance.config();
      cfg.x_min = 0;
      cfg.x_max = 480;
      cfg.y_min = 0;
      cfg.y_max = 480;
      cfg.bus_shared = false;
      cfg.offset_rotation = 0;

      cfg.i2c_port = I2C_NUM_1;

      cfg.pin_int = GPIO_NUM_NC;
      cfg.pin_sda = GPIO_NUM_19;
      cfg.pin_scl = GPIO_NUM_45;
      cfg.pin_rst = GPIO_NUM_NC;

      cfg.freq = 40000;
      _touch_instance.config(cfg);
      _panel_instance.setTouch(&_touch_instance);
    }

    {
      auto cfg = _light_instance.config();
      cfg.pin_bl = GPIO_NUM_38;
      _light_instance.config(cfg);
    }
    _panel_instance.light(&_light_instance);

    setPanel(&_panel_instance);
  }
};

extern LGFX tft;

#elif eTFT_DEVICE == eTFT700
#include <HTTPClient.h>
#define LGFX_USE_V1
#include <lgfx/v1/platforms/esp32s3/Panel_RGB.hpp>
#include <lgfx/v1/platforms/esp32s3/Bus_RGB.hpp>
#include <driver/i2c.h>

class LGFX : public lgfx::LGFX_Device
{
public:
  lgfx::Bus_RGB _bus_instance;
  lgfx::Panel_RGB _panel_instance;
  lgfx::Light_PWM _light_instance;
#if !USB_HOST // disable touch because uses same pins as USB
  lgfx::Touch_GT911 _touch_instance;
#endif
  LGFX(void)
  {
    {
      auto cfg = _panel_instance.config();

      cfg.memory_width = 800;
      cfg.memory_height = 480;
      cfg.panel_width = 800;
      cfg.panel_height = 480;

      cfg.offset_x = 0;
      cfg.offset_y = 0;

      _panel_instance.config(cfg);
    }

    {
      auto cfg = _panel_instance.config_detail();

      cfg.use_psram = 1;

      _panel_instance.config_detail(cfg);
    }

    {
      auto cfg = _bus_instance.config();
      cfg.panel = &_panel_instance;
      cfg.pin_d0 = GPIO_NUM_15;  // B0
      cfg.pin_d1 = GPIO_NUM_7;   // B1
      cfg.pin_d2 = GPIO_NUM_6;   // B2
      cfg.pin_d3 = GPIO_NUM_5;   // B3
      cfg.pin_d4 = GPIO_NUM_4;   // B4
      cfg.pin_d5 = GPIO_NUM_9;   // G0
      cfg.pin_d6 = GPIO_NUM_46;  // G1
      cfg.pin_d7 = GPIO_NUM_3;   // G2
      cfg.pin_d8 = GPIO_NUM_8;   // G3
      cfg.pin_d9 = GPIO_NUM_16;  // G4
      cfg.pin_d10 = GPIO_NUM_1;  // G5
      cfg.pin_d11 = GPIO_NUM_14; // R0
      cfg.pin_d12 = GPIO_NUM_21; // R1
      cfg.pin_d13 = GPIO_NUM_47; // R2
      cfg.pin_d14 = GPIO_NUM_48; // R3
      cfg.pin_d15 = GPIO_NUM_45; // R4

      cfg.pin_henable = GPIO_NUM_41;
      cfg.pin_vsync = GPIO_NUM_40;
      cfg.pin_hsync = GPIO_NUM_39;
      cfg.pin_pclk = GPIO_NUM_42;
      cfg.freq_write = 14000000;

      cfg.hsync_polarity = 0;
      cfg.hsync_front_porch = 80;
      cfg.hsync_pulse_width = 4;
      cfg.hsync_back_porch = 16;
      cfg.vsync_polarity = 0;
      cfg.vsync_front_porch = 22;
      cfg.vsync_pulse_width = 4;
      cfg.vsync_back_porch = 4;
      cfg.pclk_idle_high = 1;
      _bus_instance.config(cfg);
    }
    _panel_instance.setBus(&_bus_instance);

    {
      auto cfg = _light_instance.config();
      cfg.pin_bl = GPIO_NUM_2;
      _light_instance.config(cfg);
    }
    _panel_instance.light(&_light_instance);
#if !USB_HOST
    {
      auto cfg = _touch_instance.config();
      cfg.x_min = 0;
      cfg.x_max = 800;
      cfg.y_min = 0;
      cfg.y_max = 480;
      cfg.pin_int = GPIO_NUM_NC;
      cfg.bus_shared = false;
      cfg.offset_rotation = 0;
      // I2C接続
      cfg.i2c_port = I2C_NUM_1;
      cfg.pin_sda = GPIO_NUM_19;
      cfg.pin_scl = GPIO_NUM_20;
      cfg.pin_rst = GPIO_NUM_38;
      cfg.freq = 400000;
      cfg.i2c_addr = 0x14; // 0x5D , 0x14
      _touch_instance.config(cfg);
      _panel_instance.setTouch(&_touch_instance);
    }
#endif
    setPanel(&_panel_instance);
  }
};
extern LGFX tft;
#elif eTFT_DEVICE == eTFT430
#include <HTTPClient.h>
#define LGFX_USE_V1
#include <LovyanGFX.hpp>

#include <lgfx/v1/platforms/esp32s3/Panel_RGB.hpp>
#include <lgfx/v1/platforms/esp32s3/Bus_RGB.hpp>
#include <driver/i2c.h>

class LGFX : public lgfx::LGFX_Device
{
public:
  lgfx::Bus_RGB _bus_instance;
  lgfx::Panel_RGB _panel_instance;
  lgfx::Light_PWM _light_instance;
  //  lgfx::Touch_GT911 _touch_instance;

  LGFX(void)
  {
    {
      auto cfg = _panel_instance.config();

      cfg.memory_width = 800;
      cfg.memory_height = 480;
      cfg.panel_width = 800;
      cfg.panel_height = 480;

      cfg.offset_x = 0;
      cfg.offset_y = 0;

      _panel_instance.config(cfg);
    }

    {
      auto cfg = _panel_instance.config_detail();

      cfg.use_psram = 1;

      _panel_instance.config_detail(cfg);
    }

    {
      auto cfg = _bus_instance.config();
      cfg.panel = &_panel_instance;
      cfg.pin_d0 = GPIO_NUM_8;   // B0
      cfg.pin_d1 = GPIO_NUM_3;   // B1
      cfg.pin_d2 = GPIO_NUM_46;  // B2
      cfg.pin_d3 = GPIO_NUM_9;   // B3
      cfg.pin_d4 = GPIO_NUM_1;   // B4
      cfg.pin_d5 = GPIO_NUM_5;   // G0
      cfg.pin_d6 = GPIO_NUM_6;   // G1
      cfg.pin_d7 = GPIO_NUM_7;   // G2
      cfg.pin_d8 = GPIO_NUM_15;  // G3
      cfg.pin_d9 = GPIO_NUM_16;  // G4
      cfg.pin_d10 = GPIO_NUM_4;  // G5
      cfg.pin_d11 = GPIO_NUM_45; // R0
      cfg.pin_d12 = GPIO_NUM_48; // R1
      cfg.pin_d13 = GPIO_NUM_47; // R2
      cfg.pin_d14 = GPIO_NUM_21; // R3
      cfg.pin_d15 = GPIO_NUM_14; // R4

      cfg.pin_henable = GPIO_NUM_40;
      cfg.pin_vsync = GPIO_NUM_41;
      cfg.pin_hsync = GPIO_NUM_39;
      cfg.pin_pclk = GPIO_NUM_42;
      cfg.freq_write = 14000000;

      cfg.hsync_polarity = 0;
      cfg.hsync_front_porch = 8;
      cfg.hsync_pulse_width = 4;
      cfg.hsync_back_porch = 16;
      cfg.vsync_polarity = 0;
      cfg.vsync_front_porch = 4;
      cfg.vsync_pulse_width = 4;
      cfg.vsync_back_porch = 4;
      cfg.pclk_idle_high = 1;
      _bus_instance.config(cfg);
    }
    _panel_instance.setBus(&_bus_instance);

    {
      auto cfg = _light_instance.config();
      cfg.pin_bl = GPIO_NUM_2;
      _light_instance.config(cfg);
    }
    _panel_instance.light(&_light_instance);

    /*   {
         auto cfg = _touch_instance.config();
         cfg.x_min      = 0;
         cfg.x_max      = 800;
         cfg.y_min      = 0;
         cfg.y_max      = 480;
         cfg.pin_int    = GPIO_NUM_18;
         cfg.pin_rst    = GPIO_NUM_38;
         cfg.bus_shared = true;
         cfg.offset_rotation = 0;
         // I2C接続
         cfg.i2c_port   = I2C_NUM_1;
         cfg.pin_sda    = GPIO_NUM_19;
         cfg.pin_scl    = GPIO_NUM_20;
         cfg.freq       = 400000;
         cfg.i2c_addr   = 0x14;        // 0x5D , 0x14
         _touch_instance.config(cfg);
         _panel_instance.setTouch(&_touch_instance);
       }
   */
    setPanel(&_panel_instance);
  }
};
extern LGFX tft;
#elif eTFT_DEVICE == eI2C_REMOTE_TFT
#else
#error " NO TFT DEVICE SELECTED"
#endif
// extern class LGFX tft;
#endif
#endif