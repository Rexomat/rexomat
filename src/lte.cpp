#include "rex.h"
#if (USE_LTE)
#include <HardwareSerial.h>

#define simSerial Serial2
#define MCU_SIM_BAUDRATE 230400
#define MCU_SIM_TX_PIN 17 // CHECK YOUR mcu SETTINGS
#define MCU_SIM_RX_PIN 16
#define MCU_SIM_EN_PIN 14

// Please update number before test
#define PHONE_NUMBER "+4915112220109"

char lte_nummer[16];
String lte_sms_text;

void sim_at_wait()
{
    delay(100);
    while (simSerial.available())
    {
        Serial.write(simSerial.read());
    }
}

bool sim_at_cmd(String cmd)
{
    simSerial.print(cmd);
    sim_at_wait();
    return true;
}

bool sim_at_send(char c)
{
    simSerial.write(c);
    return true;
}

void sent_sms()
{
    RexPrintf((char *) "\nDUMM SMS");
    return;
    sim_at_cmd("AT+CMGF=1");
    String temp = "AT+CMGS=\"";
    temp += (String)PHONE_NUMBER;
    temp += "\"";
    sim_at_cmd(temp);
    sim_at_cmd("ESP32-SIM7600X From linhkienthuduc.com");

    // End charactor for SMS
    sim_at_send(0x1A);
}

void call()
{
    String temp = "ATD";
    temp += PHONE_NUMBER;
    temp += ";";
    sim_at_cmd(temp);

    delay(20000);

    // Hang up
    sim_at_cmd("ATH");
}

void lte_setup()
{
    /*  Power enable  */
    pinMode(MCU_SIM_EN_PIN, OUTPUT);
    //  digitalWrite(MCU_SIM_EN_PIN,LOW);
    //  delay(1000);
    digitalWrite(MCU_SIM_EN_PIN, HIGH);

    delay(20);
    Serial.begin(115200);
    RexPrintfln((char *) "\n\n\n\n-----------------------\nSystem started!!!! Please wait some seconds");
    // Delay 10s for power on
    delay(10000);
    simSerial.begin(MCU_SIM_BAUDRATE, SERIAL_8N1, MCU_SIM_RX_PIN, MCU_SIM_TX_PIN);
    RexPrintfln((char *) "\nLTE Module connect");
    delay(5000);
    // Check AT Command
    sim_at_cmd("AT");

    // Product infor
    sim_at_cmd("ATI");

    // Check SIM Slot
    sim_at_cmd("AT+CPIN?");

    // Check Signal Quality
    sim_at_cmd("AT+CSQ");

    sim_at_cmd("AT+CIMI");

    // sent_sms();

    // Delay 5s
    delay(5000);

    // call();
}

String ATcmd = "";
int atx = 1;

void lte_loop()
{
    if (Serial.available())
    {
        if (!atx)
            atx = 1;
    }
    else
        return;
    while (atx)
    {
        char c = Serial.read();
        switch (c)
        {
        case 13:
        case 10:
            sim_at_cmd(ATcmd);
            atx = 0;
            ATcmd = "";
            break;
        case '1':
            if (atx == 1)
            {
                sent_sms();
                atx = 0;
            }
            else
            {
                ATcmd += c;
                atx++;
            }
            break;
        default:
            ATcmd += c;
            atx++;
            break;
        }
    }
}

void sms_send(char *nummer, String smstext)
{
    sim_at_cmd("AT+CMGF=1");
    String temp = "AT+CMGS=\"";
    temp += (String)nummer;
    temp += "\"";
    sim_at_cmd(temp);
    sim_at_cmd(smstext);

    // End charactor for SMS
    sim_at_send(0x1A);
    sim_at_wait();
    RexPrintf((char *) "\n Send SMS %s an Nr: %s", smstext.c_str(), nummer);
}
#endif