//
//REXOMAT , software for ESP8266 & ESP32 - 2023 A.Brodersen
//based on several libraries and snippets from the internet
//

// NEW PCF LIB not WORKING , must check V1.2

// PCF8574 used to control 8x Relais Card
//#define ESP32 1
#include "rex.h"
#include "Arduino.h"
//TwoWire XTRAWire = TwoWire(0); 
#if defined PCF_SDA
// spezioal handling because of different I2C Ports at SOLAR2 & SUNTON 2832)

#if !defined  ARDUINO_ARCH_AVR && !defined  ARDUINO_ARCH_SAM
#include "PCF8574.h"
// Set i2c address
PCF8574 pcf8574(&XTRAWire,0x20);
PCF8574 pcf8574_2(&XTRAWire,0x26);

void pcf_setup()
{
 // Wire.begin(oled_sda,oled_scl);
  //XTRAWire.begin(oled_sda,oled_scl,100000);
  for (int x = 0; x < 8 ; x++) {
 //   switch_relaisx8(x, LOW);
      pinmode[x]=INACTIVE_STATE;
  }
  pcf8574.pinMode(P0, OUTPUT);
  pcf8574.pinMode(P1, OUTPUT);
  pcf8574.pinMode(P2, OUTPUT);
  pcf8574.pinMode(P3, OUTPUT);
  pcf8574.pinMode(P4, OUTPUT);
  pcf8574.pinMode(P5, OUTPUT);
  pcf8574.pinMode(P6, OUTPUT);
  pcf8574.pinMode(P7, OUTPUT);
  initmode = 0;
  pcf8574.begin();
  /*
    for (int x = 0; x < 8 ; x++) {
    switch_relaisx8(x, HIGH);
    pinmode[x] = HIGH;
    }*/
 // pcf8574.digitalWriteAll(HIGH);
  if (relais_cnt > 8) pcf_2_setup();
  initmode = 1;
}

void pcf_2_setup()
{
  for (int x = 8; x < 16 ; x++) {
   // switch_relaisx8(x, HIGH);
  }
  pcf8574_2.pinMode(P0, OUTPUT);
  pcf8574_2.pinMode(P1, OUTPUT);
  pcf8574_2.pinMode(P2, OUTPUT);
  pcf8574_2.pinMode(P3, OUTPUT);
  pcf8574_2.pinMode(P4, OUTPUT);
  pcf8574_2.pinMode(P5, OUTPUT);
  pcf8574_2.pinMode(P6, OUTPUT);
  pcf8574_2.pinMode(P7, OUTPUT);
  initmode = 0;
  /*
    pcf8574_2.begin();
    for (int x = 8; x < 16 ; x++) {
    switch_relaisx8(x, HIGH);
    pinmode[x] = HIGH;
    }*/
 //pcf8574_2.digitalWriteAll(HIGH);

}
#else
void pcf_setup() {}
#endif
void pcf_loop() {}
#else
//#error PCF8574.H
void pcf_setup() {}
void pcf_loop() {}  
#endif
