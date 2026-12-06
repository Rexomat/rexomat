#include "rex.h"

void RexPrintf(char ch)
{
  Serial.print(ch);
#if (USE_LVGL)
  char cstri[2];
  cstri[0] = ch;
  cstri[1] = 0;
#if (USE_LVG_MONITOR)  
Rex_an_Monitor(cstri); 
#endif
#endif
}

void RexPrintf(float ch)
{
  Serial.print(ch);
#if (USE_LVGL)
  char cstri[2];
  cstri[0] = ch;
  cstri[1] = 0;
#if (USE_LVG_MONITOR)  
Rex_an_Monitor(cstri); 
#endif
#endif
}

void RexPrintfln(float ch)
{
  Serial.println(ch);
#if (USE_LVGL)
  char cstri[2];
  cstri[0] = ch;
  cstri[1] = 0;
#if (USE_LVG_MONITOR)  
Rex_an_Monitor(cstri); 
#endif
#endif
}

void RexPrintf(int inti)
{
  Serial.print(inti);
#if (USE_LVGL)
  char cstri[6];
  sprintf(cstri, "%d", inti);
#if (USE_LVG_MONITOR)  
Rex_an_Monitor(cstri); 
#endif
#endif
}

void RexPrintfln(char ch)
{
  Serial.println(ch);
#if (USE_LVGL)
  char cstri[3];
  cstri[0] = ch;
  cstri[1] = 13;
  cstri[2] = 0;
#if (USE_LVG_MONITOR)  
Rex_an_Monitor(cstri); 
#endif
#endif
}

void RexPrintfln(int inti)
{
  Serial.println(inti);
#if (USE_LVGL)
  char cstri[8];
  sprintf(cstri, "%d\n", inti);
#if (USE_LVG_MONITOR)  
Rex_an_Monitor(cstri); 
#endif
#endif
}

void RexPrintf(char *format, ...)
{
  char messbuf[128];
  va_list args;
  va_start(args, format);
  vsprintf(messbuf, format, args);
  // if(htmlmessage) rex_htmlmess(String(messbuf));
  Serial.print(messbuf);
#if (USE_LVGL)
#if (USE_LVG_MONITOR) 
  Rex_an_Monitor(messbuf);
#endif  
#endif
  va_end(args);
}

void RexPrintfln(char *format, ...)
{
  char messbuf[128];
  va_list args;
  va_start(args, format);
  vsprintf(messbuf, format, args);
  // if(htmlmessage) rex_htmlmess(String(messbuf));
  Serial.println(messbuf);
#if (USE_LVGL)
#if (USE_LVG_MONITOR) 
  Rex_an_Monitor(messbuf);
  Rex_an_Monitor("\n\r");
#endif
#endif
  va_end(args);
}

void RexPrintf(const String format, ...)
{
  char messbuf[128];
  va_list args;
  va_start(args, format.c_str());
  vsprintf(messbuf, format.c_str(), args);
  // if(htmlmessage) rex_htmlmess(String(messbuf));
  RexPrintf(messbuf);
  va_end(args);
}

void RexPrintfln(const String format, ...)
{
  char messbuf[128];
  va_list args;
  va_start(args, format.c_str());
  vsprintf(messbuf, format.c_str(), args);
  // if(htmlmessage) rex_htmlmess(String(messbuf));
  RexPrintfln(messbuf);
  va_end(args);
}

void RexPrintfQ(char ch)
{
  Serial.print(ch);
}

void RexPrintfQ(float ch)
{
  Serial.print(ch);
}

void RexPrintflnQ(float ch)
{
  Serial.println(ch);
}

void RexPrintfQ(int inti)
{
  Serial.print(inti);
}

void RexPrintflnQ(char ch)
{
  Serial.println(ch);
}

void RexPrintflnQ(int inti)
{
  Serial.println(inti);
}

void RexPrintfQ(char *format, ...)
{
  char messbuf[128];
  va_list args;
  va_start(args, format);
  vsprintf(messbuf, format, args);
  Serial.print(messbuf);
  va_end(args);
}

void RexPrintflnQ(char *format, ...)
{
  char messbuf[128];
  va_list args;
  va_start(args, format);
  vsprintf(messbuf, format, args);
  Serial.println(messbuf);
  va_end(args);
}

void RexPrintfQ(const String format, ...)
{
  char messbuf[128];
  va_list args;
  va_start(args, format.c_str());
  vsprintf(messbuf, format.c_str(), args);
  // if(htmlmessage) rex_htmlmess(String(messbuf));
  Serial.print(messbuf);
  va_end(args);
}

void RexPrintflnQ(const String format, ...)
{
  char messbuf[128];
  va_list args;
  va_start(args, format.c_str());
  vsprintf(messbuf, format.c_str(), args);
  // if(htmlmessage) rex_htmlmess(String(messbuf));
  Serial.print(messbuf);
  va_end(args);
}
