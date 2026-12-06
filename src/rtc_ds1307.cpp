// Date and time functions using a DS1307 RTC connected via I2C and Wire lib
#include "rex.h"
#if BUILD_SYS == SYS_KC868_A6_XX
#define SDA 4
#define SCL 15
#include "RTClib.h"
RTC_DS1307 rtc;

char daysOfTheWeek[7][12] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};

void rtc_setup()
{
  // XTRAWire.begin(oled_sda,oled_scl);
  I2C_init();
  if (!rtc.begin(&XTRAWire))
  {
    RexPrintfln((char *) "Couldn't find RTC");
    Serial.flush();
    delay(20);
  }

  if (!rtc.isrunning())
  {
    RexPrintfln((char *) "RTC is NOT running, let's set the time!");
    // When time needs to be set on a new device, or after a power loss, the
    // following line sets the RTC to the date & time this sketch was compiled
    // rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
    // This line sets the RTC with an explicit date & time, for example to set
    // January 21, 2014 at 3am you would call:
    rtc.adjust(DateTime(years(), months(), days(), hours(), minutes(), seconds()));
    if (!rtc.isrunning())
      RexPrintf((char *) "\n RTC not runnig ");
  }
  // rtc.adjust(DateTime(years(),months(),days(),hours(),minutes(), seconds()));

  // When time needs to be re-set on a previously configured device, the
  // following line sets the RTC to the date & time this sketch was compiled
  // rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  // This line sets the RTC with an explicit date & time, for example to set
  // January 21, 2014 at 3am you would call:
  RexPrintf((char *) "\n RTC runnig \n");
  for (int zz = 0; zz < 8; zz++)
  {
    RexPrintf((char *) "%x", rtc.read_register(zz));
  }
  RexPrintf((char *) "\r");
  rtc.adjust(DateTime(24, 12, 13, 18, 00, 00));
  for (int zz = 0; zz < 8; zz++)
  {
    RexPrintf((char *) "%x", rtc.read_register(zz));
  }
  RexPrintf((char *) "\r");
  XTRAWire.beginTransmission(0x68);
  XTRAWire.write(0);
  XTRAWire.endTransmission();
  for (int zz = 0; zz < 8; zz++)
  {
    RexPrintf((char *) "%x", rtc.read_register(zz));
  }
  RexPrintf((char *) "\r");
}

void rtc_loop()
{

  return;

  // XTRAWire.beginTransmission(0x68);
  DateTime now = rtc.now();

  RexPrintf((char *) "%d", now.second());
  RexPrintfln((char *) "");
}
#endif