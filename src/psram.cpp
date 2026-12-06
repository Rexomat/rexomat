#include "rex.h"
#if STATIONTYP == ESP32_8048S043C || STATIONTYP == ESP32_8048S070C
#include "sdkconfig.h" //
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "esp_system.h" //This inclusion configures the peripherals in the ESP system.
#include "esp32-hal-psram.h"
// #include "rom/cache.h"
/*extern "C"
{
#include <esp_himem.h>
#include <esp_spiram.h>
}
*/
// #include <LovyanGFX.hpp>

uint8_t *tft_desktopbuff;
#define BUFFSIZEFULLSCREEN (TFT_HEIGHT * TFT_WIDTH * 2)
void init_psram()
{
    long long timeto1, timeto2;
    RexPrintf((char *) "\nTotal PSRAM: %d", ESP.getPsramSize());
    RexPrintf((char *) "Free PSRAM: %d\n Allokiere %d Bytes", ESP.getFreePsram(), BUFFSIZEFULLSCREEN);
    timeto1 = millis();
    tft_desktopbuff = (uint8_t *)ps_calloc(BUFFSIZEFULLSCREEN, sizeof(uint8_t));
    timeto2 = millis();
    RexPrintf((char *) "\n Time to calloc: %d\n", timeto2 - timeto1);
    timeto1 = millis();
    tft.readRect(0, 0, TFT_WIDTH, TFT_HEIGHT, tft_desktopbuff);
    timeto2 = millis();
    RexPrintf((char *) "Time to red Rect %d\n", timeto2 - timeto1);
    timeto1 = millis();
    // tft.drawJpgFile(LittleFS,"/backgrd.jpg");
    tft.drawJpgFile(LittleFS, "/Luca800.jpg");
    timeto2 = millis();
    tft.readRect(0, 0, TFT_WIDTH, TFT_HEIGHT, tft_desktopbuff); // save clean Background to buff
    RexPrintf((char *) "Time draw Jpeg %d\n", timeto2 - timeto1);
    delay(2000);
    timeto1 = millis();
    tft.pushImage(0, 0, TFT_WIDTH, TFT_HEIGHT, tft_desktopbuff);
    timeto2 = millis();
    RexPrintf((char *) "\nTime draw JFROM PSRAM %d\n", timeto2 - timeto1);
    tft.readRect(0, 0, TFT_WIDTH, TFT_HEIGHT, tft_desktopbuff);
}

void psram_reload_bg()
{
    tft.pushImage(0, 0, TFT_WIDTH, TFT_HEIGHT, tft_desktopbuff);
}
#endif
