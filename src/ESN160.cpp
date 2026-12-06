#include "rex.h"
int esn160_humi, esn160_co2, esn160_tvoc, esn160_aqi;
float esn160_temp;
#if HAS_ESN160
#if not defined ESN_SDA

#include <Wire.h>

#include <Adafruit_AHTX0.h>
Adafruit_AHTX0 aht;
int tempC;    // To store the temperature in C
int humidity; // To store the humidity
int aht_found = 0;

#include "ScioSense_ENS160.h" // ENS160 library
// ScioSense_ENS160 ens160(ENS160_I2CADDR_0); //0x52
// TwoWire XXTRAWire = TwoWire(0);

ScioSense_ENS160 ens160(&Wire, ENS160_I2CADDR_1); // 0x53..ENS160+AHT21
void esn160_setup()
{
    RexPrintf((char *) " Init ENS160\n");

    I2C_init();
    ens160.begin(&Wire);

    RexPrintfln(ens160.available() ? "done." : "failed!");

    if (ens160.available())
    {
        // Print ENS160 versions
        RexPrintf((char *) "\tRev: ");
        RexPrintf(ens160.getMajorRev());
        RexPrintf((char *) ".");
        RexPrintf(ens160.getMinorRev());
        RexPrintf((char *) ".");
        RexPrintfln(ens160.getBuild());
        RexPrintf((char *) "\tStandard mode ");
        RexPrintfln(ens160.setMode(ENS160_OPMODE_STD) ? "done." : "failed!");
    }

    if (!aht.begin(&Wire))
    {
        RexPrintfln((char *) "Could not find AHT? Check wiring");
        // while (1) delay(10);
        aht_found = 1;
    }
    else
        RexPrintfln((char *) "AHT10 or AHT20 found");

} // end void setup
#else

#include <Wire.h>

#include <Adafruit_AHTX0.h>
Adafruit_AHTX0 aht;
int tempC;    // To store the temperature in C
int humidity; // To store the humidity
int aht_found = 0;

#include "ScioSense_ENS160.h" // ENS160 library
// ScioSense_ENS160 ens160(ENS160_I2CADDR_0); //0x52
TwoWire XXTRAWire = TwoWire(0);

ScioSense_ENS160 ens160(&XXTRAWire, ENS160_I2CADDR_1); // 0x53..ENS160+AHT21
void esn160_setup()
{
    RexPrintf((char *) " Init ENS160\n");

    if (!wire_is_init)
    {
        RexPrintfln((char *) "XXtrawire INit ");
        XXTRAWire.setPins(ESN_SDA, ESN_SCL);
        ens160.setI2C(ESN_SDA, ESN_SCL);
        XXTRAWire.begin(ESN_SDA, ESN_SCL); // Use for Suntun320 2iwireconnector
        // XTRAWire.setClock(400000);
        wire_is_init = 1;
    }
    else
        RexPrintfln((char *) "XXtrawire WAR SCHON !!! ");
    delay(19);
    ens160.begin();
    RexPrintfln(ens160.available() ? "done." : "failed!");

    if (ens160.available())
    {
        // Print ENS160 versions
        RexPrintf((char *) "\tRev: ");
        RexPrintf(ens160.getMajorRev());
        RexPrintf((char *) ".");
        RexPrintf(ens160.getMinorRev());
        RexPrintf((char *) ".");
        RexPrintfln(ens160.getBuild());
        RexPrintf((char *) "\tStandard mode ");
        RexPrintfln(ens160.setMode(ENS160_OPMODE_STD) ? "done." : "failed!");
    }

    if (!aht.begin(&XXTRAWire))
    {
        RexPrintfln((char *) "Could not find AHT? Check wiring");
        // while (1) delay(10);
        aht_found = 1;
    }
    else
        RexPrintfln((char *) "AHT10 or AHT20 found");

} // end void setup
#endif

void esn160_loop()
{
    if (!wire_is_init)
        return;
    sensors_event_t humidity1, temp; // Tim had to change to humidity1
    aht.getEvent(&humidity1, &temp); // populate temp and humidity objects with fresh data
    esn160_temp = (temp.temperature);
    esn160_humi = (humidity1.relative_humidity);
    RexPrintf((char *) "Temperature: ");
    RexPrintf((char *) "%.2f", esn160_temp);
    RexPrintfln((char *) " degrees C");
    RexPrintf((char *) "Humidity: ");
    RexPrintf(esn160_humi);
    RexPrintfln((char *) "% rH");
    if (ens160.available())
    {

        ens160.set_envdata(esn160_temp, esn160_humi);

        ens160.measure(true);

        ens160.measureRaw(true);
        esn160_aqi = ens160.getAQI();
        RexPrintf((char *) "AQI: ");
        RexPrintf(esn160_aqi);
        RexPrintf((char *) "\t");
        esn160_tvoc = ens160.getTVOC();
        RexPrintf((char *) "TVOC: ");
        RexPrintf(esn160_tvoc);
        RexPrintf((char *) "ppb\t");
        esn160_co2 = ens160.geteCO2();
        RexPrintf((char *) "eCO2: ");
        RexPrintf(esn160_co2);
        RexPrintfln((char *) "ppm\t");
#if eTFT_DEVICE != NODISPLAY && eTFT_DEVICE != eSSD1306 && eTFT_DEVICE != eI2C_REMOTE_TFT && eTFT_DEVICE != eC3OLED
        if (bitRead64(station_config, CONFIG_HAS_ENS160))
            tft_esn160();
#endif
        // RexPrintf((char *) "R HP0: ");RexPrintf(ens160.getHP0());RexPrintf((char *) "Ohm\t");

        // RexPrintf((char *) "R HP1: ");RexPrintf(ens160.getHP1());RexPrintf((char *) "Ohm\t");

        // RexPrintf((char *) "R HP2: ");RexPrintf(ens160.getHP2());RexPrintf((char *) "Ohm\t");

        // RexPrintf((char *) "R HP3: ");RexPrintf(ens160.getHP3());RexPrintfln((char *) "Ohm");
    }

} // end void loop
#else
void esn160_setup() {};
void esn160_loop() {};
#endif
