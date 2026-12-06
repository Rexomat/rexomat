#include "rex.h"
// #include <Adafruit_MCP23X17.h>

// Blinks an LED attached to a MCP23XXX pin.

// ok to include only the one needed
// both included here to make things simple for example
#if (defined MAX_PORTEXPANDER)
#include <Adafruit_MCP23X08.h>
#include <Adafruit_MCP23X17.h>
#include "PCF8575.h"
#include <Adafruit_ADS1x15.h>
#include "rexevents.h"
#if BUILD_SYS == SYS_KC868_A16
PCF8574 KC868_PCF1(&XTRAWire, 0x21);
PCF8574 KC868_PCF2(&XTRAWire, 0x22);
PCF8574 KC868_PCF3(&XTRAWire, 0x24);
PCF8574 KC868_PCF4(&XTRAWire, 0x25);
#else
PCF8574 KC868_PCF1(&XTRAWire, 0x22);
PCF8574 KC868_PCF3(&XTRAWire, 0x24);
#endif

PortExpander *extPorts[MAX_PORTEXPANDER], expanderports[MAX_PORTEXPANDER]; // max 8 Portexpander

// Adafruit_MCP23X17 mcp;
// PCF8575  PCF85(0x20,&XTRAWire);
//  I2C Adressen zum überprüfen.
int KC868addr[] = {0x21, 0x22, 0x24, 0x25};
int PCFaddr[] = {0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27};
int MCPaddr[] = {0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27};
int ADS11015addr[] = {0x48, 0x49};
int expander_cnt = 0;

byte chk_highlow(int exp, int porti, int ovalue) // return corect LOW HIGH STATE to set
{
    if (bitRead(expanderports[exp].ports[porti].pin_status, PS_HIGH_MODE))
    {
        if (ovalue == HIGH)
            return HIGH;
        else
            return LOW;
    }
    if (ovalue == HIGH)
        return LOW; // LOW High Mode
    else
        return HIGH;
}

void portexp_set(int porti, int value) // Spezial for TASK, Task numbe ris given 16 bit
{
    if (porti < HW_KC868_A16_D2P0_ON || porti > HW_KC868_A16_D2P4_OFF)
        return;
    int nvalue, yy1 = (porti - HW_KC868_A16_D3P0_ON) / 8;
    int xx1 = (porti - HW_KC868_A16_D3P0_ON) - (yy1 * 8);
    RexPrintf((char *) "PORTSET %d - %d  ", porti, value);
    if (value == TASK_ACTION_SWITCH_ON)
    {
        //    bitSet(expanderports[yy1].ports[xx1].pin_status,PS_STATE_IS_ON);
        nvalue = chk_highlow(yy1, porti, HIGH);
    }
    else
    {
        bitClear(expanderports[yy1].ports[xx1].pin_status, PS_STATE_IS_ON);
        nvalue = chk_highlow(yy1, porti, LOW);
    }
    switch (yy1)
    {
    case 0:
    case 1:
        break;
    case 2:
        KC868_PCF3.digitalWrite(xx1, nvalue);
        break;
#if BUILD_SYS == SYS_KC868_A16
    case 3:
        KC868_PCF4.digitalWrite(xx1, nvalue);
        break;
#endif
    default:
        break;
    }
}

void portexp_set(int exp, int porti, byte value) // check Low/High Mode
{
    RexPrintf((char *) "PORTSET %d - %d -> %d", porti, value, chk_highlow(exp, porti, value));
    switch (exp)
    {
    case 0:
        break;
    case 1:
        break; // Inputs
    case 2:
        KC868_PCF3.digitalWrite(porti, chk_highlow(exp, porti, value));
        break;
#if BUILD_SYS == SYS_KC868_A16
    case 3:
        KC868_PCF4.digitalWrite(porti, chk_highlow(exp, porti, value));
        break;
#endif
    default:
        break;
    }
}

bool portexp_get(int addr, int port)
{
    if (addr > 0x30 || port > 7)
        return false;
    switch (addr)
    {
    case 0:
    case 0x21:
        return (KC868_PCF1.digitalRead(port));
        break;
#if BUILD_SYS == SYS_KC868_A16
    case 1:
    case 0x22:
        return (KC868_PCF2.digitalRead(port));
        break; // Inputs
    case 3:
    case 0x25:
        return (KC868_PCF4.digitalRead(port));
        break;
#endif
    case 2:
    case 0x24:
        return (KC868_PCF3.digitalRead(port));
        break;
    default:
        break;
    }
    return 0;
}

void portexp_getall(int addr)
{
    int reti, y;
    PCF8574::DigitalInput pfcpin;
    // RexPrintf((char *) " PCF GET ");
    switch (addr)
    {
        //       case 0x21:  reti=KC868_PCF1.digitalReadAll(); y=0; break;
#if BUILD_SYS == SYS_KC868_A16
    case 0x22:
        pfcpin = KC868_PCF2.digitalReadAll();
        y = 1;
        break; // Inputs TODO, dummy read atm
#endif
    case 0x24:
        break;
    case 0x25:
        break;
    default:
        break;
    }

    for (int zs = 0; zs < 8; zs++)
    {
        if (bitRead(expanderports[y].ports[zs].pin_status, PS_HIGH_MODE))
        {
            if (bitRead(reti, zs))
                bitSet(expanderports[y].ports[zs].pin_status, PS_STATE_IS_ON);
            else
                bitClear(expanderports[y].ports[zs].pin_status, PS_STATE_IS_ON);
        }
        else
        {
            if (bitRead(reti, zs))
                bitClear(expanderports[y].ports[zs].pin_status, PS_STATE_IS_ON);
            else
                bitSet(expanderports[y].ports[zs].pin_status, PS_STATE_IS_ON);
        }
    }
}

unsigned long long pcf_sleep;

void portext_loop()
{
    if (pcf_sleep < millis())
    {
        portexp_getall(0x21);
        portexp_getall(0x22);
        pcf_sleep = millis() + 200;
    }
}

#if BUILD_SYS == SYS_KC868_A16
bool kc868_A16_setup() // Initialisere Ports
{
    int x = 0;
    int error;
    I2C_init(oled_sda, oled_scl);
    RexPrintf((char *) "\n KC868 Setup ''''''''''''''''''''    KC868 Setup    '''''''''''''''''''''   KC868 Setup  \n");
    // XTRAWire.begin(oled_sda,oled_scl);
    // XTRAWire.begin();
    delay(100);
    // expander_cnt=0;
    if (bitRead64(station_config, CONFIG_HAS_PCF8574))
    {

        expanderports[expander_cnt].port_devicetyp = PORTEXPANDER_PORTDEVICETYP_PCF8574;
        expanderports[expander_cnt].device_addr = 0x21;
        for (int xu = 0; xu < 8; xu++)
        {
            KC868_PCF1.pinMode(xu, INPUT);
            bitSet(expanderports[expander_cnt].ports[xu].pin_mode, P_IN);
            //  RexPrintf((char *) "Set PCF Device 1 Port %d auf INPUT-- ",xu);
        }
        expander_cnt++;
        if (!KC868_PCF1.begin())
            RexPrintf((char *) "ERROR PCF1");
        expanderports[expander_cnt].port_devicetyp = PORTEXPANDER_PORTDEVICETYP_PCF8574;
        expanderports[expander_cnt].device_addr = 0x22;
        for (int xu = 0; xu < 8; xu++)
        {
            KC868_PCF2.pinMode(xu, INPUT);
            bitSet(expanderports[expander_cnt].ports[xu].pin_mode, P_IN);
            //  RexPrintf((char *) "Set PCF Device 2 Port %d auf INPUT-- ",xu);
        }
        expander_cnt++;
        if (!KC868_PCF2.begin())
            RexPrintf((char *) "ERROR PCF2");
        expanderports[expander_cnt].port_devicetyp = PORTEXPANDER_PORTDEVICETYP_PCF8574;
        expanderports[expander_cnt].device_addr = 0x24;
        for (int xu = 0; xu < 8; xu++)
        {
            KC868_PCF3.pinMode(xu, OUTPUT, LOW);
            delay(10);
            bitSet(expanderports[expander_cnt].ports[xu].pin_mode, P_OUT);
            bitClear(expanderports[expander_cnt].ports[xu].pin_status, PS_STATE_IS_ON);
            bitSet(expanderports[expander_cnt].ports[xu].pin_status, PS_HIGH_MODE); // Prepare to connect 8x Relais in HIGH MODE
            // RexPrintf((char *) "Set PCF Device 3 Port %d auf OUTPUT-- ",xu);
        }
        expander_cnt++;
        if (!KC868_PCF3.begin())
            RexPrintf((char *) "ERROR PCF3");
        expanderports[expander_cnt].port_devicetyp = PORTEXPANDER_PORTDEVICETYP_PCF8574;
        expanderports[expander_cnt].device_addr = 0x25;
        for (int xu = 0; xu < 8; xu++)
        {
            KC868_PCF4.pinMode(xu, OUTPUT, LOW);
            bitSet(expanderports[expander_cnt].ports[xu].pin_mode, P_OUT);
            // RexPrintf((char *) "Set PCF Device 4 Port %d auf OUTPUT-- ",xu);
        }
        if (!KC868_PCF4.begin())
            RexPrintf((char *) "ERROR PCF4");

        delay(20);
    }

    return true;
}
#endif

bool kc868_A6_setup() // Initialisere Ports
{
    int x = 0;
    int error;
    I2C_init(oled_sda, oled_scl);
    RexPrintf((char *) "\n KC868 Setup ''''''''''''''''''''    KC868 Setup    '''''''''''''''''''''   KC868 Setup  \n");
    // XTRAWire.begin(oled_sda,oled_scl);
    // XTRAWire.begin();
    delay(100);
    // expander_cnt=0;
    if (bitRead64(station_config, CONFIG_HAS_PCF8574))
    {

        expanderports[expander_cnt].port_devicetyp = PORTEXPANDER_PORTDEVICETYP_PCF8574;
        expanderports[expander_cnt].device_addr = 0x22;
        for (int xu = 0; xu < 8; xu++)
        {
            KC868_PCF1.pinMode(xu, INPUT);
            bitSet(expanderports[expander_cnt].ports[xu].pin_mode, P_IN);
            //  RexPrintf((char *) "Set PCF Device 1 Port %d auf INPUT-- ",xu);
        }
        expander_cnt++;
        if (!KC868_PCF1.begin())
            RexPrintf((char *) "ERROR PCF1");
        else
            RexPrintf((char *) "SUCESS PCF1");

        expanderports[expander_cnt].port_devicetyp = PORTEXPANDER_PORTDEVICETYP_PCF8574;
        expanderports[expander_cnt].device_addr = 0x24;
        for (int xu = 0; xu < 8; xu++)
        {
            KC868_PCF3.pinMode(xu, OUTPUT, HIGH);
            delay(10);
            bitSet(expanderports[expander_cnt].ports[xu].pin_mode, P_OUT);
            bitClear(expanderports[expander_cnt].ports[xu].pin_status, PS_STATE_IS_ON);
            bitClear(expanderports[expander_cnt].ports[xu].pin_status, PS_HIGH_MODE); // Prepare to connect 8x Relais in HIGH MODE
            // RexPrintf((char *) "Set PCF Device 3 Port %d auf OUTPUT-- ",xu);
        }
        expander_cnt++;
        if (!KC868_PCF3.begin())
            RexPrintf((char *) "ERROR PCF2");
        else
            RexPrintf((char *) "SUCESS PCF2");

        delay(20);
    }

    return true;
}

bool portexpander_setup() // not used
{
    int x = 0;
    PCF8575 *DUMPCF85;
    PCF8574 *DUMPCF84;
    Adafruit_MCP23X17 *DUMPMCP;
    Adafruit_ADS1X15 *DUMPADS;
    extPorts[0] = &expanderports[0];
    int error;
    RexPrintf((char *) "\n Portexpander SEARCH ");
    XTRAWire.begin(oled_sda, oled_scl);
    // XTRAWire.begin();
    delay(100);
    if (bitRead64(ext_station_config, CONFIG_HAS_PCF8575))
    {
        for (x = 0; x < MAX_PORTEXPANDER; x++) // Scan for PCF8575
        {
            RexPrintf((char *) "\n Suche PCF8575 an Adresse %x --", PCFaddr[x]);
            DUMPCF85 = new PCF8575(PCFaddr[x], &XTRAWire);
            delay(20);
            XTRAWire.beginTransmission(PCFaddr[x]);
            error = XTRAWire.endTransmission();
            if (!error)
            {
                RexPrintf((char *) "\n PCF8575 an Adresse %x gefunden. Anzahl : %d --", PCFaddr[x], expander_cnt + 1);
                extPorts[expander_cnt] = new PortExpander;
                extPorts[expander_cnt]->port_devicetyp = PORTEXPANDER_PORTDEVICETYP_PCF8575;
                expander_cnt++;
            }
            else
                delete DUMPCF85;
            delay(20);
        }
    }
    if (bitRead64(station_config, CONFIG_HAS_PCF8574))
    {
        for (x = 0; x < MAX_PORTEXPANDER; x++) // Scan for PCF8575
        {
            RexPrintf((char *) "\n Suche PCF8574 an Adresse %x --", PCFaddr[x]);
            DUMPCF84 = new PCF8574(&XTRAWire, PCFaddr[x]);
            // DUMPCF84->begin(PCFaddr[x]);
            delay(20);
            XTRAWire.beginTransmission(PCFaddr[x]);
            error = XTRAWire.endTransmission();
            if (!error)
            {
                RexPrintf((char *) "\n PCF8574 an Adresse %x gefunden. Anzahl : %d --", PCFaddr[x], expander_cnt + 1);
                extPorts[expander_cnt] = new PortExpander;
                extPorts[expander_cnt]->port_devicetyp = PORTEXPANDER_PORTDEVICETYP_PCF8574;
                expander_cnt++;
            }
            else
                delete DUMPCF84;
            delay(20);
        }
    }

    if (bitRead64(ext_station_config, CONFIG_HAS_MCP23X17))
    {
        for (x = 0; x < 8; x++) // Scan for PCF8575
        {
            RexPrintf((char *) "\n Suche MCP23017 an Adresse %x --", MCPaddr[x]);
            DUMPMCP = new Adafruit_MCP23X17();
            delay(20);
            if (DUMPMCP != NULL && DUMPMCP->begin_I2C(MCPaddr[x], &XTRAWire))
            {
                RexPrintf((char *) "\n MCP23017 an Adresse %x gefunden. Anzahl : %d Zähler %d--", MCPaddr[x], expander_cnt + 1, x);

                extPorts[expander_cnt] = new PortExpander;
                extPorts[expander_cnt]->port_devicetyp = PORTEXPANDER_PORTDEVICETYP_MCP23X17;
                expander_cnt++;
            }
            else
                delete DUMPMCP;
            delay(20);
        }
    }

    if (bitRead64(station_config, CONFIG_HAS_ADS1015))
    {
        int xx = 0;
        // while (xx < 2)
        {
            RexPrintf((char *) "\n Suche ADS1115 an Adresse %x --", ADS11015addr[xx]);
            DUMPADS = new Adafruit_ADS1X15();
            delay(20);
            // DUMPADS->begin();
            if (DUMPADS != NULL && DUMPADS->begin(ADS11015addr[xx], &XTRAWire))
            {
                RexPrintf((char *) "\n ADS1115 an Adresse %x gefunden. Anzahl : %d --", ADS11015addr[xx], expander_cnt + 1);
                extPorts[expander_cnt] = new PortExpander;
                extPorts[expander_cnt]->port_devicetyp = PORTEXPANDER_PORTDEVICETYP_ADS1115;
                expander_cnt++;
            }
            else
                delete DUMPADS;
            xx++;
            delay(20);
        }
    }
    return true;
}

/*
void mcp_setup() {
  RexPrintfln((char *) "MCP23xxx Blink Test!");

  // uncomment appropriate mcp.begin
  if (!mcp.begin_I2C()) {
    RexPrintfln((char *) "MCP Error.");
  }

  // configure pin for output
  mcp.pinMode(1, OUTPUT);

}

void mcp_loop() {
  mcp.digitalWrite(1, HIGH);
  delay(500);
  mcp.digitalWrite(1, LOW);
  delay(500);
}

//
//    FILE: PCF8575_array.ino
//  AUTHOR: Rob Tillaart
// PURPOSE: demo array of PCF - not tested
//     URL: https://github.com/RobTillaart/PCF8575


//  adjust addresses if needed
//PCF8575 PCF85(0x20,&XTRAWire);
int pcfdevices=0;
//PCF8575 B(0x21);
//PCF8575 C(0x22);

//PCF8575 PCF[3] = { A, B, C };


void pcf8575_setup()
{
  RexPrintfln(__FILE__);
  RexPrintf((char *) "PCF8575_LIB_VERSION:\t");
  RexPrintfln(PCF8575_LIB_VERSION);

  //XTRAWire.begin();
  PCF85.begin();
  if(!PCF85.isConnected())
  {
    RexPrintf((char *) "PCF8575 nicht gefunden");
    pcfdevices=0;
  }
  else pcfdevices++;
 }


void pcf8575_loop()
{
    for (uint8_t port = 0; port < 16; port++)
    {
      PCF85.write(port, 1);
      delay(200);
    }

    for (uint8_t port = 0; port < 16; port++)
    {
      PCF85.write(port, 0);
      delay(400);
    }

}
*/
#else
bool portexpander_setup() { return false; }
bool kc868_A16_setup() { return false; };
#endif