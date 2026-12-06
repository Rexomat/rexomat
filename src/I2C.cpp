//
// REXOMAT , software for ESP8266 & ESP32 - 2023 A.Brodersen
// based on several libraries and snippets from the internet
//
// #include <Arduino.h>

#include "rex.h"
#include "rexevents.h"
#include <Wire.h>
#define TARGET_I2C_RELAISx8 8 // Slave Arduino Adress
#define TARGET_I2C_ARDUINO 8  // CLONE for oder versions
#define TARGET_I2C_CLIENT 8   // CLONE for oder versions
int wire_is_init = 0;

ext_i2c_data ext_data[MAX_EXT];

void I2C_init()
{
  if (!wire_is_init)
  {
#if !defined ARDUINO_ARCH_AVR && !defined ARDUINO_ARCH_SAM && defined ESN_SDA
    // XTRAWire.begin(sda, scl);   // Wire Ports
    // XTRAWire.setPins(oled_sda,oled_scl);
    XTRAWire.setClock(400000);
    XTRAWire.begin(oled_sda, oled_scl);
#else
    Wire.begin(oled_sda, oled_scl);
#endif
    wire_is_init = 1;
    RexPrintf((char *) "\r Wire Init %d & %d\n", oled_sda, oled_scl);
  }
  //  else RexPrintf((char *) "\n I2C schon initialisiert");
}

void I2C_init(int sda, int scl)
{
  if (!wire_is_init)
  {

#if !defined ARDUINO_ARCH_AVR && !defined ARDUINO_ARCH_SAM && BUILD_SYS != SYS_ESP32_C3
#if !(ESP8266) 
    XTRAWire.setPins(sda, scl);
#endif
    XTRAWire.setClock(400000);
    XTRAWire.begin(sda, scl); // Wire Ports
// XTRAWire.setPins(oled_sda,oled_scl);
// XTRAWire.begin(oled_sda,oled_scl);
#else
    Wire.begin(sda,scl);
#endif
    wire_is_init = 1;
    RexPrintf((char *) "\r Wire Init %d & %d\n", sda, scl);
  }
  //  else RexPrintf((char *) "\n I2C schon initialisiert");
}

void I2C_scan()
{
  // I2C_init(oled_sda, oled_scl);   // Wire Ports
  if (logmodus)
    RexPrintf((char *) "\r\nI2C Scanner to scan for devices on each port pair D0 to D7, I2C uses SDA:%d  SCL:%d", oled_sda, oled_scl);
  scanPorts();
  //  I2C_read_client();
}

#define I2C_PACKAGE_LEN 3 // Port number Byte , Value : 2 Byte
// Read Data from I2C Client , in my case ATMEGA328

void I2C_read_client(int client_id)
{
  //    float starttime=millis();
  int iport, ivalue, ilen;
  int looping = 0;
  char recvbuff[64];
  int data_package_len = I2C_PACKAGE_LEN * MAX_ADCS;
  byte data;
  I2C_init(oled_sda, oled_scl); // Wire Ports
  delay(10);
  XTRAWire.requestFrom(client_id, data_package_len); // request bytes from ARDUINO at Adress 8

  if (XTRAWire.available())
  {
    ilen = XTRAWire.readBytes(recvbuff, data_package_len);
    recvbuff[ilen] = 0;
    //   if(logmodus) RexPrintf((char *) "Readbytes Return %d :", ilen);
    for (int y = 0; y < ilen; y++)
    {
      RexPrintf((char *) "%02x ", recvbuff[y]);
    }

    for (int x = 0; x < MAX_ADCS; x++)
    {

      iport = recvbuff[(I2C_PACKAGE_LEN * x)];
      ivalue = recvbuff[2 + (I2C_PACKAGE_LEN * x)] << 8;
      ivalue += recvbuff[1 + (I2C_PACKAGE_LEN * x)];

      if (iport >= 0 && iport < MAX_ADCS)
      {
        feuchte.sensor[iport].messwert = ivalue;
        //       if(logmodus) RexPrintf((char *) "I2C Client Value Port %d : %d\n", iport, ivalue);
      }
    }
  }
  // if(logmodus) RexPrintf((char *) "\r Hun %f \n",millis()-starttime);
}

void disp_voltage_i2c(float volt1, float volt2) // Send voltage to disp of avr Relaisclient
{
  char buff[320];
  int b1, b2;
  sprintf(buff, "%f2.1", volt1);
  b1 = atoi(buff);
  if (b1 == 0)
    b1 = 254;
  b2 = atoi(&buff[3]);
  if (b2 == 0)
    b2 = 254;
  sprintf(buff, "%c%c%c", b1, b2, I2C_CLIENT_SET_SOLAR_VOLT);
  I2C_write_client(buff);

  sprintf(buff, "%f2.1", volt2);
  b1 = atoi(buff);
  if (b1 == 0)
    b1 = 254;
  b2 = atoi(&buff[3]);
  if (b2 == 0)
    b2 = 254;
  sprintf(buff, "%c%c%c", b1, b2, I2C_CLIENT_SET_BAT_VOLT);
  I2C_write_client(buff);
}

byte relaismap; // realtime Relaisstate

void I2C_check_relais() // New
{
  byte recvdata;
  I2C_init(oled_sda, oled_scl);                 // Wire Ports
  XTRAWire.requestFrom(TARGET_I2C_RELAISx8, 1); // request bytes from ARDUINO at Adress 8

  if (XTRAWire.available())
  {
    recvdata = XTRAWire.read();
    if (logmodus)
      RexPrintf((char *) "Readbytes Return %x :", recvdata);
    //  if(recvdata)
    {
      RexPrintf((char *) "\n I2C Relais found\n");
      relaismap = recvdata;
      for (int x = 0; x < 8; x++)
      {
        if (bitRead(relaismap, x))
        {
          switch_i2c_relaisx8(x, ACTIVE_STATE, 1);
          pinmode[x] = ACTIVE_STATE;
        }
        else
        {
          switch_i2c_relaisx8(x, INACTIVE_STATE, 1);
          pinmode[x] = INACTIVE_STATE;
        }
      }
    }
  }
  else
    RexPrintf((char *) "\n I2C Relais NOT found\n");
}

void I2C_check_client() // New
{
  byte recvdata;
  I2C_init(oled_sda, oled_scl);                 // Wire Ports
  XTRAWire.requestFrom(TARGET_I2C_RELAISx8, 1); // request bytes from ARDUINO at Adress 8

  if (XTRAWire.available())
  {
    recvdata = XTRAWire.read();
    if (logmodus)
      RexPrintf((char *) "Readbytes Return %x :", recvdata);
    //  if(recvdata)
    {
      RexPrintf((char *) "\n I2C Client found\n");
      relaismap = recvdata;
      for (int x = 0; x < 8; x++)
      {
        if (bitRead(relaismap, x))
        {
          switch_i2c_relaisx8(x, LOW, 1);
          pinmode[x] = 1;
        }
        else
        {
          switch_i2c_relaisx8(x, HIGH, 1);
          pinmode[x] = 0;
        }
      }
    }
  }
  else
    RexPrintf((char *) "\n I2C Relais NOT found\n");
}

int i2c_adc_active = 0;

bool I2C_check_adc() // New
{
  float recvi = 0;
  byte recvdata;
  int y = 0;
  I2C_init(oled_sda, oled_scl);                           // Wire Ports
  XTRAWire.requestFrom(I2C_ADC_DEVIVE_ID, sizeof(float)); // request bytes from ARDUINO at Adress 8

  if (XTRAWire.available())
  {
    RexPrintf((char *) "\nADC found\n");
    i2c_adc_active = 1;
    do
    {

      recvdata = XTRAWire.read();
    } while (XTRAWire.available());
    return 1;
  }
  else
  {
    RexPrintf((char *) "\n ADC NOT found\n");
    //      bitClear64(station_config, CONFIG_HAS_ADS1015); // ADS not found , disable it
    RexPrintf((char *) "ARDUNO ADC Wandler per I2C nicht gefunden\n");
    i2c_adc_active = 0;
  }
  return 0;
}

int i2c_remote_config;

bool I2C_check_status() // New
{
  float recvi = 0;
  byte recvdata;
  int y = 0;
  // I2C_init(oled_sda, oled_scl);   // Wire Ports
  // delay(1);
  XTRAWire.beginTransmission(TARGET_I2C_ARDUINO);
  XTRAWire.write(0);
  XTRAWire.write(0);
  XTRAWire.write(I2C_CLIENT_STATUS);
  XTRAWire.endTransmission();
  delay(10);

  XTRAWire.requestFrom(TARGET_I2C_ARDUINO, sizeof(byte)); // request bytes from ARDUINO at Adress 8
  int goon = 0;
  while (!XTRAWire.available() && goon++ < 10)
    delay(1);
  if (XTRAWire.available())
  {
    RexPrintf((char *) "\nI2C Client found\n");
    i2c_remote_config = XTRAWire.read();

    do
    {

      XTRAWire.read();
    } while (XTRAWire.available());
    if (bitRead(i2c_remote_config, I2C_CLIENT_HAS_TFT))
      RexPrintf((char *) "\n Client has TFT");
    if (bitRead(i2c_remote_config, I2C_CLIENT_HAS_RELAISx8))
      RexPrintf((char *) "\n Client has RELAISx8");
    if (bitRead(i2c_remote_config, I2C_CLIENT_HAS_TMC1680))
      RexPrintf((char *) "\n Client has TMC1680");
    if (bitRead(i2c_remote_config, I2C_CLIENT_HAS_ADC))
      RexPrintf((char *) "\n Client has ADC");
    if (bitRead(i2c_remote_config, I2C_CLIENT_HAS_TOUCH))
    {
      RexPrintf((char *) "\n Client has TOUCH");
      i2ctimer_clock = 300;
    }
    return 1;
  }
  else
  {
    //   RexPrintf((char *) "\n I2Client NOT found\n");
    //      bitClear64(station_config, CONFIG_HAS_ADS1015); // ADS not found , disable it
    RexPrintf((char *) "I2C Client per I2C nicht gefunden\n");
    i2c_adc_active = 0;
    i2c_remote_config = 0;
  }
  return 0;
}

bool I2C_client_check() // New
{
  float recvi = 0;
  byte recvdata;
  int y = 0;
  byte buffel[20];
  // I2C_init(oled_sda, oled_scl);   // Wire Ports
  XTRAWire.requestFrom(TARGET_I2C_ARDUINO, sizeof(byte)); // request bytes from ARDUINO at Adress 8
  int goon = 0;
  while (!XTRAWire.available() && goon++ < 10)
    delay(1);
  if (XTRAWire.available())
  {
    //  RexPrintf((char *) "\nI2C Client check\n");
    int x = 0, y = 0;
    {

      x = XTRAWire.read();
      // RexPrintf((char *) "\n Get I2C Code X %d --",x);
      if (x > 0)
      {
        RexPrintf((char *) "\n Get I2C Code X %d --", x);
        rex_http_response(x, "");
      }
    }
    while (XTRAWire.available())
      XTRAWire.read();
    return 1;
  }
  else
  {
    //   RexPrintf((char *) "\n I2Client NOT found\n");
    //      bitClear64(station_config, CONFIG_HAS_ADS1015); // ADS not found , disable it
    RexPrintf((char *) "I2C Client per I2C nicht gefunden\n");
    i2c_adc_active = 0;
  }
  return 0;
}

void I2C_write_client(ext_i2c_data *cstring)
{
  int looping = 0;
  byte data = 0;
  char *dstr;
  XTRAWire.beginTransmission(TARGET_I2C_ARDUINO);
  // XTRAWire.write(0); XTRAWire.write(0); XTRAWire.write(I2C_CLIENT_EXT_F411);
  dstr = (char *)cstring;
  // data = (byte) dstr[1];
  RexPrintf((char *) "Write C>lient x: %d Y: &%d Text %s ", cstring->xpos, cstring->ypos, cstring->text);
  while (data != sizeof(ext_i2c_data))
  {
    XTRAWire.write((byte)dstr[data]);
    data++;
  }
  XTRAWire.endTransmission();
  delay(1);
}

void I2C_write_client_text(ext_i2c_data *cstring, char *text)
{
  int looping = 0;
  byte data = 0;
  char *dstr;
  if (!strlen(text))
    return;
  RexPrintf((char *) "Write %s", text);
  XTRAWire.beginTransmission(TARGET_I2C_ARDUINO);
  dstr = (char *)cstring;
  while (data != sizeof(ext_i2c_data))
  {
    XTRAWire.write((byte)dstr[data]);
    data++;
  }
  XTRAWire.write(64); // Text follows marker
  XTRAWire.endTransmission();
  delay(20);
  // RexPrintf((char *) "  Write Header done");
  data = 0;
  XTRAWire.beginTransmission(TARGET_I2C_ARDUINO);
  dstr = text;
  while (data < strlen(text) && data < 32)
  {
    XTRAWire.write((byte)dstr[data]);
    data++;
  }
  XTRAWire.endTransmission();
  delay(20);
  // RexPrintf((char *) "  Write Text1 done");
  if (data < strlen(text))
  {
    // delay(10);
    XTRAWire.beginTransmission(TARGET_I2C_ARDUINO);

    while (data < strlen(text) && data < 64)
    {
      XTRAWire.write((byte)dstr[data]);
      data++;
    }
    XTRAWire.endTransmission();
    delay(20);
  }
  // delay(1);
}

void i2c_rem_clear()
{
  I2C_write_command(TFT_CLEAR, 0, EXTDATA_COMMAND);
}

void set_i2c_graphic()
{
  static int iserste = 0;
  ext_i2c_data dataset;
  // if(!iserste){ I2C_write_command(TFT_CLEAR,0,EXTDATA_COMMAND); delay(20); }
  iserste = 1;
  /*if(iserste < MAX_BTN)
  {
  dataset.xpos=2+8*iserste; dataset.actionid=0; dataset.actionid=55622; dataset.len=10;
  sprintf(datas.textet,"Button %d",iserste+1); dataset.ypos=10+5*iserste; dataset.wid=30; dataset.type=EXDATA_BUTTON;
  I2C_write_client(&dataset);
  }
  else iserste=0;*/
}

void i2c_remotedisplay_init()
{
  ext_i2c_data dataset;
  int x = 1; // 0 reserved for Time
  uint32_t tttime;
  I2C_check_status();
  i2c_rem_clear();
  delay(10);
  tttime = millis() + 1000;
#if !(ESP8266)   
  while (!XTRAWire.availableForWrite() && tttime < millis());
#endif
  ext_data[x].xpos = 10;
  ext_data[x].ypos = 102;
  ext_data[x].len = 100;
  ext_data[x].wid = 60;
  ext_data[x].bgcolor = REM_ORANGE;
  ext_data[x].nummer = x;
  strcpy(ext_data[x].text, "NEXT");
  ext_data[x].actionid = EVT_WEBRADIO_SENDERWAHL;
  ext_data[x].tzize = 2;
  ext_data[x].type = EXDATA_BUTTON;
  ext_data[x].tcolor = REM_DARKDARKBLUE;
  I2C_write_client(&ext_data[x]);
  tttime = millis() + 1000;
#if !(ESP8266)   
  while (!XTRAWire.availableForWrite() && tttime < millis())
    ;
#endif    
  delay(100);
  x++;
  ext_data[x].xpos = 120;
  ext_data[x].ypos = 102;
  ext_data[x].len = 80;
  ext_data[x].wid = 60;
  ext_data[x].bgcolor = REM_LIGHTLIGHTBLUE;
  ext_data[x].nummer = x;
  strcpy(ext_data[x].text, "VOL+");
  ext_data[x].actionid = EVT_WEBRADIO_VOLPLUS;
  ext_data[x].tzize = 3;
  ext_data[x].type = EXDATA_BUTTON;
  ext_data[x].tcolor = REM_LIGHTORANGE;
  I2C_write_client(&ext_data[x]);
  tttime = millis() + 1000;
#if !(ESP8266)   
  while (!XTRAWire.availableForWrite() && tttime < millis())
    ;
#endif 
  delay(100);
  x++;
  ext_data[x].xpos = 210;
  ext_data[x].ypos = 102;
  ext_data[x].len = 80;
  ext_data[x].wid = 60;
  ext_data[x].bgcolor = REM_LIGHTLIGHTBLUE;
  ext_data[x].nummer = x;
  strcpy(ext_data[x].text, "VOL-");
  ext_data[x].actionid = EVT_WEBRADIO_VOLMINUS;
  ext_data[x].tzize = 3;
  ext_data[x].type = EXDATA_BUTTON;
  ext_data[x].tcolor = REM_DARKDARKBLUE;
  I2C_write_client(&ext_data[x]);

#if !(ESP8266)   
  while (!XTRAWire.availableForWrite() && tttime < millis())
    ;
#endif 
  delay(100);
  x++;
  ext_data[x].xpos = 300;
  ext_data[x].ypos = 102;
  ext_data[x].len = 99;
  ext_data[x].wid = 60;
  ext_data[x].bgcolor = REM_LIGHTLIGHTBLUE;
  ext_data[x].nummer = x;
  strcpy(ext_data[x].text, "STOP");
  ext_data[x].actionid = EVT_WEBRADIO_STOP;
  ext_data[x].tzize = 3;
  ext_data[x].type = EXDATA_BUTTON;
  ext_data[x].tcolor = REM_OLIVE;
  I2C_write_client(&ext_data[x]);
#if !(ESP8266) 
  while (!XTRAWire.availableForWrite() && tttime < millis());
#endif  
  delay(100);
  x++;
  ext_data[x].xpos = 10;
  ext_data[x].ypos = 172;
  ext_data[x].len = 100;
  ext_data[x].wid = 60;
  ext_data[x].bgcolor = REM_OLIVE;
  ext_data[x].nummer = x;
  strcpy(ext_data[x].text, "MP3/WEB");
  ext_data[x].actionid = EVT_WEBRADIO_INPUTSOURCE;
  ext_data[x].tzize = 2;
  ext_data[x].type = EXDATA_BUTTON;
  ext_data[x].tcolor = REM_LIGHTORANGE;
  I2C_write_client(&ext_data[x]);
}

void I2C_write_client(char *cstring)
{
  int looping = 0;
  byte data;
  XTRAWire.beginTransmission(TARGET_I2C_ARDUINO); // request bytes from ARDUINO at Adress 8
  data = cstring[0];
  while (data != 0)
  {
    XTRAWire.write(cstring[looping++]);
    data = cstring[looping];
  }
  XTRAWire.endTransmission();
  delay(5);
}

void I2C_write_command(byte com1, byte com2, byte i2c_selektor)
{
  XTRAWire.beginTransmission(TARGET_I2C_RELAISx8); // request bytes from ARDUINO at Adress 8
  XTRAWire.write(com1);
  XTRAWire.write(com2);
  XTRAWire.write(i2c_selektor);
  XTRAWire.endTransmission();
}

void I2C_write_client(char *cstring, int cnt)
{
  int looping = 0;
  byte data;
  XTRAWire.beginTransmission(TARGET_I2C_RELAISx8); // request bytes from ARDUINO at Adress 8
  data = cstring[0];
  while (looping++ < cnt)
  {
    XTRAWire.write(cstring[looping++]);
    data = cstring[looping];
  }
  XTRAWire.endTransmission();
}

void I2C_write_byte(byte mbyte)
{
  int looping = 0;
  I2C_init(oled_sda, oled_scl); // Wire Ports
  delay(10);
  XTRAWire.beginTransmission(TARGET_I2C_RELAISx8); // request bytes from ARDUINO at Adress 8
  XTRAWire.write(mbyte);
  XTRAWire.endTransmission();
}

void I2C_write_specific_client(char *cstring, byte i2c_addr)
{
  byte recvdata;
  int looping = 0;
  byte data;
  RexPrintf((char *) "Send %s to Addr %.02X ", cstring, i2c_addr);
  I2C_init(oled_sda, oled_scl);         // Wire Ports
                                        //  delay(10);
  XTRAWire.beginTransmission(i2c_addr); // request bytes
  data = cstring[0];
  while (data != 0 && data != 13 && data != 10)
  {
    XTRAWire.write(cstring[looping++]);
    data = cstring[looping];
  }
  XTRAWire.endTransmission();
  delay(10);
  while (XTRAWire.available())
  {
    recvdata = XTRAWire.read();
    Serial.print(recvdata, HEX);
  }
}

#ifdef ARDUINO_ARCH_ESP8266
uint8_t portArray[] = {5, 4, 0, 2, 14, 12, 13, 10};
// String portMap[] = {"D0", "D1", "D2", "D3", "D4", "D5", "D6", "D7"}; //for Wemos
String portMap[] = {"GPIO5", "GPIO4", "GPIO0", "GPIO2", "GPIO14", "GPIO12", "GPIO13", "GPIO10"};
#else
uint8_t portArray[] = {16, 5, 4, 0, 2, 14, 12, 13, 21, 22, 27};
// String portMap[] = {"D0", "D1", "D2", "D3", "D4", "D5", "D6", "D7"}; //for Wemos
String portMap[] = {"GPIO16", "GPIO5", "GPIO4", "GPIO0", "GPIO2", "GPIO14", "GPIO12", "GPIO13", "GPIO21", "GPIO22", "GPIO 27"};
#endif

void scanPorts()
{
#if !defined ARDUINO_ARCH_AVR && !defined ARDUINO_ARCH_SAM
  for (uint8_t i = 0; i < sizeof(portArray); i++)
  {
    for (uint8_t j = 0; j < sizeof(portArray); j++)
    {
      if (i != j)
      {
        RexPrintf((char *) "Scanning (SDA : SCL) - " + portMap[i] + " : " + portMap[j] + " - ");
        XTRAWire.begin(portArray[i], portArray[j]);
        check_if_exist_I2C();
        yield();
      }
    }
  }
#endif
}

void check_if_exist_I2C()
{
  byte error, address;
  int nDevices;
  nDevices = 0;
  for (address = 1; address < 127; address++)
  {
    // The i2c_scanner uses the return value of
    // the Write.endTransmisstion to see if
    // a device did acknowledge to the address.
    XTRAWire.beginTransmission(address);
    error = XTRAWire.endTransmission();

    if (error == 0)
    {
      if (logmodus)
        RexPrintf((char *) "I2C device found at address 0x");
      if (address < 16)
        if (logmodus)
          RexPrintf((char *) "0");
      if (logmodus)
        Serial.print(address, HEX);
      if (logmodus)
        RexPrintf((char *) "  BIN: ");
      if (logmodus)
        Serial.print(address, BIN);
      if (logmodus)
        RexPrintf((char *) "  !");

      nDevices++;
    }
    else if (error == 4)
    {
      if (logmodus)
        Serial.println(" Unknow error at address 0");
      if (address < 16)
        if (logmodus)
          RexPrintf((char *) "0");
      if (logmodus)
        Serial.print(address, HEX);
    }
    yield();
  } // for loop
  if (nDevices == 0)
    RexPrintfln((char *) "No I2C devices found");
  else
    RexPrintfln((char *) "**********************************\n");
  delay(100); // wait 1 seconds for next scan, did not find it necessary
}

void check_if_exist_I2C_10Bit()
{
  int error, address;
  int nDevices;
  nDevices = 0;
  for (address = 1; address < 127; address++)
  {
    // The i2c_scanner uses the return value of
    // the Write.endTransmisstion to see if
    // a device did acknowledge to the address.
    XTRAWire.beginTransmission(address);
    error = XTRAWire.endTransmission();

    if (error == 0)
    {
      if (logmodus)
        RexPrintf((char *) "I2C device found at address 0x");
      if (address & 0x78)
      {
        if (logmodus)
          RexPrintf((char *) "\n 10 BIT: ");
        if (logmodus)
          Serial.print(XTRAWire.read(), HEX);
        if (logmodus)
          RexPrintf((char *) "\n");
      }
      // else
      {
        if (address < 16)
          if (logmodus)
            RexPrintf((char *) "0");
        if (logmodus)
          Serial.print(address, HEX);
        if (logmodus)
          RexPrintf((char *) "  BIN: ");
        if (logmodus)
          Serial.print(address, BIN);
        if (logmodus)
          RexPrintf((char *) "  !");
      }
      nDevices++;
    }
    else if (error == 4)
    {
      if (logmodus)
        Serial.println(" Unknow error at address 0x ");
      if (address < 16)
        if (logmodus)
          RexPrintf((char *) "0");
      if (logmodus)
        Serial.println(address, HEX);
    }
    yield();
  } // for loop
  if (nDevices == 0)
    RexPrintfln((char *) "No I2C devices found");
  else
    RexPrintfln((char *) "**********************************\n");
  // delay(100);           // wait 1 seconds for next scan, did not find it necessary
}
