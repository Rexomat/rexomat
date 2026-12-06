//
// REXOMAT , software for ESP8266 & ESP32 - 2023 A.Brodersen
// based on several libraries and snippets from the internet
//
#include "rex.h"

#if USE_HWCONFIG == 1
/*
 * #define P_IN  1
#define P_OUT 2
#define (1<<P_I2C) 4
#define (1<<P_ADC) 8
#define (1<<P_RS232) 16
#define (1<<P_MOSI)   32
#define (1<<P_MISO)    64
#define (1<<P_RESERVED)  128
#define (1<<P_PWM) 256
#define (1<<P_SCK) 512
#define (1<<P_SS)  1024

#define P_STD (P_IN | P_OUT)
#define P_STD32 (P_IN | P_OUT | (1<<P_ADC) | (1<<P_I2C) | (1<<P_RS232))

 */
int port_selected = 0;
hw_config hw_ext_stationconfig[] = {{"SOLAR"},
                                    {"PCF8575"},
                                    {"MCP23X17"},
                                    {"LAN ETH0"},
                                    {"LAN DHCP"},
                                    {"HTTPS"},
                                    {"NRF24L01"},
                                    {"LTE_MODUL"},
                                    {"SQLBASE"},
                                    {"EXTERN MQTT via Serial CPUCHAT"},
                                    {"Langzeitmessung"},         //10                 
                                    {"Fingerprintsensor"},
                                    {"NEOPIXEL RGB LED"},                                                                                      
                                    {""}};
// Alle Benutzt , neue in ext_sationsconfig hinzufügen
hw_config hw_stationconfig[] = {{"1Wire"},
                                {"Motor"},
                                {"Screen"},
                                {"Relais1"},
                                {"433 TX"},
                                {"433 RX"},
                                {"Schalter"},
                                {"Relais2"},
                                {"PIR"},
                                {"RGB LED"},
                                {"Servo"},
                                {"Beeper"},
                                {"3x PIR"},
                                {"Lichtsensor"},
                                {"Serial Client"},
                                {"Multi lokal ADC"},
                                {"OLED"},
                                {"IRF520"},
                                {"GAS Sensor"},
                                {"I2C Client"},
                                {"Stepper"},
                                {"Relais3"},
                                {"TFT 1,44 Zoll"},
                                {"TFT 1,8 Zoll"},
                                {"IKS01A1 Nucleo"},
                                {"Motorshield"},
                                {"Relais4"},
                                {"Alexa"},
                                {"Thermy"},
                                {"2 Buttons"},
                                {"single ADC"},
                                {"analog Schalter"},
                                {"5Button"},
                                {"4 x Relais"},
                                {"Rollo"},
                                {"PORTMANI"},
                                {"VOLTMETER"},
                                {"3 Button"},
                                {"ADS1015"},
                                {"Touch"},
                                {"PCF8574"},
                                {"8x Relais"},
                                {"I2C 8x Relais"},
                                {"16 x Relais PCF8574"},
                                {"EPEVER RS485"},
                                {"CONTROL"},
                                {"REXOMATEN MQTT"},
                                {"Hardware Config"},
                                {"Frostwächter"},
                                {"Stellmotor"},
                                {"Bluetooth"},
                                {"DUE"},
                                {"VOLTMETER12"},
                                {"SDCARD"},
                                {"IR"},
                                {"SLEEP"},
                                {"ENS160 Co2"},
                                {""}};

#ifdef ARDUINO_ARCH_ESP8266
#define ESP_type 1
// const char P_SET1[] PROGMEM
pinass hw_mcu[] = {
    {P_STD | (1 << P_RESERVED), 0, "Flash", 0, 0},
    {P_STD | (1 << P_RS232) | (1 << P_RESERVED), 1, "", 0, 0},
    {P_STD, 2, "1Wire", 0, 0},
    {P_STD | (1 << P_RS232) | (1 << P_RESERVED), 3, "", 0, 0},
    {P_STD | (1 << P_I2C), 4, "", 0, 0},
    {P_STD | (1 << P_I2C), 5, "", 0, 0},
    {P_STD | (1 << P_MISO), 6, "", 0, 0},
    {P_STD | (1 << P_MOSI) | (1 << P_RESERVED), 7, "", 0, 0},
    {P_STD | (1 << P_RESERVED), 8, "", 0, 0},
    {P_STD, 9, "", 0, 0},
    {P_STD, 10, "", 0, 0},
    {P_STD, 11, "", 0, 0},
    {P_STD, 12, "", 0, 0},
    {P_STD, 13, "", 0, 0},
    {P_STD | (1 << P_I2C), 14, "", 0, 0},
    {P_STD | (1 << P_I2C), 15, "", 0, 0},
    {P_STD, 16, "USER", 0, 0},
    {P_STD, 17, "A0", 0, 0},
};
#elif defined ARDUINO_ARCH_ESP32
#define ESP_type 2
pinass hw_mcu[] = {
    {P_STD32, 0, "Pin 0", 0, 0},
    {P_STD32, 1, "Pin 1", 0, 0},
    {P_STD32, 2, "Pin 2", 0, 0},
    {P_STD32, 3, "Pin 3", 0, 0},
    {P_STD32, 4, "Pin 4", 0, 0},
    {P_STD32, 5, "Pin 5", 0, 0},
    {P_STD32, 6, "", 0, 0},
    {P_STD32, 7, "", 0, 0},
    {P_STD32, 8, "", 0, 0},
    {P_STD32, 9, "", 0, 0},
    {P_STD32, 10, "", 0, 0},
    {P_STD32, 11, "", 0, 0},
    {P_STD32, 12, "", 0, 0},
    {P_STD32, 13, "", 0, 0},
    {P_STD32, 14, "", 0, 0},
    {P_STD32, 15, "", 0, 0},
    {P_STD32, 16, "", 0, 0},
    {P_STD32, 17, "", 0, 0},
    {P_STD32, 18, "", 0, 0},
    {P_STD32, 19, "", 0, 0},
    {P_STD32, 20, "", 0, 0},
    {P_STD32, 21, "", 0, 0},
    {P_STD32, 22, "", 0, 0},
    {P_STD32, 23, "", 0, 0},
    {P_STD32, 24, "", 0, 0},
    {P_STD32, 25, "", 0, 0},
    {P_STD32, 26, "", 0, 0},
    {P_STD32, 27, "", 0, 0},
    {P_STD32, 28, "", 0, 0},
    {P_STD32, 29, "", 0, 0},
    {P_STD32, 30, "", 0, 0},
    {P_STD32, 31, "", 0, 0},
    {P_STD32, 32, "", 0, 0},
    {P_STD32, 33, "", 0, 0},
    {P_STD32, 34, "", 0, 0},
    {P_STD32, 35, "", 0, 0},
    {P_STD32, 36, "", 0, 0},
    {P_STD32, 37, "", 0, 0},
    {P_STD32, 38, "", 0, 0},
};
#elif defined ARDUINO_ARCH_AVR
pinass hw_mcu[] = {
    {P_STD | (1 << P_RS232) | (1 << P_RESERVED), 0, "", 0, 0},
    {P_STD | (1 << P_RS232) | (1 << P_RESERVED), 1, "", 0, 0},
    {P_STD | (1 << P_PWM), 2, "", 0, 0},
    {P_STD | (1 << P_PWM), 3, "", 0, 0},
    {P_STD | (1 << P_PWM), 4, "", 0, 0},
    {P_STD | (1 << P_PWM), 5, "", 0, 0},
    {P_STD | (1 << P_PWM), 6, "", 0, 0},
    {P_STD | (1 << P_PWM), 7, "", 0, 0},
    {P_STD | (1 << P_PWM), 8, "", 0, 0},
    {P_STD | (1 << P_PWM), 9, "", 0, 0},
    {P_STD | (1 << P_PWM), 10, "", 0, 0},
    {P_STD | (1 << P_PWM), 11, "", 0, 0},
    {P_STD | (1 << P_PWM), 12, "", 0, 0},
    {P_STD | (1 << P_PWM), 13, "", 0, 0},
    {P_STD | (1 << P_RS232), 14, "", 0, 0},
    {P_STD | (1 << P_RS232), 15, "", 0, 0},
    {P_STD | (1 << P_RS232), 16, "", 0, 0},
    {P_STD | (1 << P_RS232), 17, "", 0, 0},
    {P_STD | (1 << P_RS232), 18, "", 0, 0},
    {P_STD | (1 << P_RS232), 19, "", 0, 0},
    {P_STD | (1 << P_I2C), 20, "", 0, 0},
    {P_STD | (1 << P_I2C), 21, "", 0, 0},
    {P_STD, 22, "", 0, 0},
    {P_STD, 23, "", 0, 0},
    {P_STD, 24, "", 0, 0},
    {P_STD, 25, "", 0, 0},
    {P_STD, 26, "", 0, 0},
    {P_STD, 27, "", 0, 0},
    {P_STD, 28, "", 0, 0},
    {P_STD, 29, "", 0, 0},
    {P_STD, 30, "", 0, 0},
    {P_STD, 31, "", 0, 0},
    {P_STD, 32, "", 0, 0},
    {P_STD, 33, "", 0, 0},
    {P_STD, 34, "", 0, 0},
    {P_STD, 35, "", 0, 0},
    {P_STD, 36, "", 0, 0},
    {P_STD, 37, "", 0, 0},
    {P_STD, 38, "", 0, 0},
    {P_STD, 39, "", 0, 0},
    {P_STD, 40, "", 0, 0},
    {P_STD, 41, "", 0, 0},
    {P_STD, 42, "", 0, 0},
    {P_STD, 43, "", 0, 0},
    {P_STD | (1 << P_PWM), 44, "", 0, 0},
    {P_STD | (1 << P_PWM), 45, "", 0, 0},
    {P_STD | (1 << P_PWM), 46, "", 0, 0},
    {P_STD, 47, "", 0, 0},
    {P_STD, 48, "", 0, 0},
    {P_STD, 49, "", 0, 0},
    {P_STD | (1 << P_MISO) | (1 << P_RESERVED), 50, "", 0, 0},
    {P_STD | (1 << P_MOSI) | (1 << P_RESERVED), 51, "", 0, 0},
    {P_STD | (1 << P_SCK) | (1 << P_RESERVED), 52, "", 0, 0},
    {P_STD | (1 << P_SS) | (1 << P_RESERVED), 53, "", 0, 0},
    {P_STD | (1 << P_ADC), 54, "", 0, 0},
    {P_STD | (1 << P_ADC), 55, "", 0, 0},
    {P_STD | (1 << P_ADC), 56, "", 0, 0},
    {P_STD | (1 << P_ADC), 57, "", 0, 0},
    {P_STD | (1 << P_ADC), 58, "", 0, 0},
    {P_STD | (1 << P_ADC), 59, "", 0, 0},
    {P_STD | (1 << P_ADC), 60, "", 0, 0},
    {P_STD | (1 << P_ADC), 61, "", 0, 0},
    {P_STD | (1 << P_ADC), 62, "", 0, 0},
    {P_STD | (1 << P_ADC), 63, "", 0, 0},
    {P_STD | (1 << P_ADC), 64, "", 0, 0},
    {P_STD | (1 << P_ADC), 65, "", 0, 0},
    {P_STD | (1 << P_ADC), 66, "", 0, 0},
    {P_STD | (1 << P_ADC), 67, "", 0, 0},
    {P_STD | (1 << P_ADC), 68, "", 0, 0},
    {P_STD | (1 << P_ADC), 69, "", 0, 0},
};
#elif defined ARDUINO_ARCH_SAM
pinass hw_mcu[] = {
    {P_STD | (1 << P_RS232) | (1 << P_RESERVED), 0, NULL, 0, 0},
    {P_STD | (1 << P_RS232) | (1 << P_RESERVED), 1, NULL, 0, 0},
    {P_STD | (1 << P_PWM), 2, NULL, 0, 0},
    {P_STD | (1 << P_PWM), 3, NULL, 0, 0},
    {P_STD | (1 << P_PWM), 4, NULL, 0, 0},
    {P_STD | (1 << P_PWM), 5, NULL, 0, 0},
    {P_STD | (1 << P_PWM), 6, NULL, 0, 0},
    {P_STD | (1 << P_PWM), 7, NULL, 0, 0},
    {P_STD | (1 << P_PWM), 8, NULL, 0, 0},
    {P_STD | (1 << P_PWM), 9, NULL, 0, 0},
    {P_STD | (1 << P_PWM), 10, NULL, 0, 0},
    {P_STD | (1 << P_PWM), 11, NULL, 0, 0},
    {P_STD | (1 << P_PWM), 12, NULL, 0, 0},
    {P_STD | (1 << P_PWM), 13, NULL, 0, 0},
    {P_STD | (1 << P_RS232), 14, NULL, 0, 0},
    {P_STD | (1 << P_RS232), 15, NULL, 0, 0},
    {P_STD | (1 << P_RS232), 16, NULL, 0, 0},
    {P_STD | (1 << P_RS232), 17, NULL, 0, 0},
    {P_STD | (1 << P_RS232), 18, NULL, 0, 0},
    {P_STD | (1 << P_RS232), 19, NULL, 0, 0},
    {P_STD | (1 << P_I2C) | (1 << P_RESERVED), 20, NULL, 0, 0},
    {P_STD | (1 << P_I2C) | (1 << P_RESERVED), 21, NULL, 0, 0},
    {P_STD, 22, NULL, 0, 0},
    {P_STD, 23, NULL, 0, 0},
    {P_STD, 24, NULL, 0, 0},
    {P_STD, 25, NULL, 0, 0},
    {P_STD, 26, NULL, 0, 0},
    {P_STD, 27, NULL, 0, 0},
    {P_STD, 28, NULL, 0, 0},
    {P_STD, 29, NULL, 0, 0},
    {P_STD, 30, NULL, 0, 0},
    {P_STD, 31, NULL, 0, 0},
    {P_STD, 32, NULL, 0, 0},
    {P_STD, 33, NULL, 0, 0},
    {P_STD, 34, NULL, 0, 0},
    {P_STD, 35, NULL, 0, 0},
    {P_STD, 36, NULL, 0, 0},
    {P_STD, 37, NULL, 0, 0},
    {P_STD, 38, NULL, 0, 0},
    {P_STD, 39, NULL, 0, 0},
    {P_STD, 40, NULL, 0, 0},
    {P_STD, 41, NULL, 0, 0},
    {P_STD, 42, NULL, 0, 0},
    {P_STD, 43, NULL, 0, 0},
    {P_STD | (1 << P_PWM), 44, NULL, 0, 0},
    {P_STD | (1 << P_PWM), 45, NULL, 0, 0},
    {P_STD | (1 << P_PWM), 46, NULL, 0, 0},
    {P_STD, 47, NULL, 0, 0},
    {P_STD, 48, NULL, 0, 0},
    {P_STD, 49, NULL, 0, 0},
    {P_STD | (1 << P_MISO) | (1 << P_RESERVED), 50, NULL, 0, 0},
    {P_STD | (1 << P_MOSI) | (1 << P_RESERVED), 51, NULL, 0, 0},
    {P_STD | (1 << P_SCK) | (1 << P_RESERVED), 52, NULL, 0, 0},
    {P_STD | (1 << P_SS) | (1 << P_RESERVED), 53, NULL, 0, 0},
    {P_STD | (1 << P_ADC), 54, NULL, 0, 0},
    {P_STD | (1 << P_ADC), 55, NULL, 0, 0},
    {P_STD | (1 << P_ADC), 56, NULL, 0, 0},
    {P_STD | (1 << P_ADC), 57, NULL, 0, 0},
    {P_STD | (1 << P_ADC), 58, NULL, 0, 0},
    {P_STD | (1 << P_ADC), 59, NULL, 0, 0},
    {P_STD | (1 << P_ADC), 60, NULL, 0, 0},
    {P_STD | (1 << P_ADC), 61, NULL, 0, 0},
    {P_STD | (1 << P_ADC), 62, NULL, 0, 0},
    {P_STD | (1 << P_ADC), 63, NULL, 0, 0},
    {P_STD | (1 << P_ADC), 64, NULL, 0, 0},
    {P_STD | (1 << P_ADC), 65, NULL, 0, 0},
    {P_STD | (1 << P_DAC), 66, NULL, 0, 0},
    {P_STD | (1 << P_DAC), 67, NULL, 0, 0},
    {P_STD | (1 << P_CAN), 68, NULL, 0, 0},
    {P_STD | (1 << P_CAN), 69, NULL, 0, 0},
};
#endif

void init_hw()
{
#if defined ARDUINO_ARCH_SAM // only used for IO MOnster
  RexPrintf((char *) "Initialze Hardwarepins\n");
  for (int i = 0; i < MCU_PINS; i++)
  {
    RexPrintf((char *) "Pin ");
    RexPrintf(i);
    if (!bitRead(hw_mcu[i].pin_mode, P_RESERVED))
    {
      if (bitRead(hw_mcu[i].pin_status, 0))
        pinMode(i, INPUT);
      else
      {
        pinMode(i, OUTPUT);
        RexPrintfln((char *) "  OK");
      }
    }
    else
      RexPrintfln((char *) " skipped, reserved");
  }
  RexPrintfln((char *) ".. done");
#endif
}

void hw_set_descr(int porti, String bes)
{
  int x = bes.length();
  //  if(hw_mcu[porti].descr != NULL) free(&hw_mcu[porti].descr);
  //  hw_mcu[porti].descr=(char *) malloc(bes.length()+1);
  strncpy(hw_mcu[porti].descr, &bes[0], 12);
}

String decode_HW(const struct pinass *mypin, String resi)
{
  resi = mypin->descr;
  resi += ",";
  // RexPrintfln(mypin->pin_mode,HEX);
  if (bitRead(mypin->pin_mode, 0))
    resi += "IN,";
  if (bitRead(mypin->pin_mode, 1))
    resi += "OUT,";
  if (bitRead(mypin->pin_mode, 2))
    resi += "I2C,";
  if (bitRead(mypin->pin_mode, 3))
    resi += "ADC,";
  if (bitRead(mypin->pin_mode, 4))
    resi += "RS232,";
  if (bitRead(mypin->pin_mode, 5))
    resi += "MOSI,";
  if (bitRead(mypin->pin_mode, 6))
    resi += "MISO,";
  if (bitRead(mypin->pin_mode, 8))
    resi += "PWM,";
  if (bitRead(mypin->pin_mode, 9))
    resi += "SCK,";
  if (bitRead(mypin->pin_mode, 10))
    resi += "SS,";
  if (bitRead(mypin->pin_mode, 11))
    resi += "DAC,";
  if (bitRead(mypin->pin_mode, 12))
    resi += "CAN,";
  if (bitRead(mypin->pin_mode, 7))
    resi += "-Reserviert-,";
  return resi;
}

#endif // HWCONFIG
