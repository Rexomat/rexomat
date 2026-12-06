#include "rex.h"
#include <HardwareSerial.h>
// Used to talk over Hardware serial beetwen ESP32P4 and ESP32C5 on WT99P4C5
// Just a test

#if BUILD_SYS == SYS_P4_DEV 
#define MAXCHATLEN MAX_TOPIC_LEN

class cpuchat_
{
public:
    void begin(int baud = CPUCHAT_BAUDRATE, int flags = SERIAL_8N1, int rx_pin = CPU_CHAT_TX, int tx_pin = CPU_CHAT_RX)
    {
        CCSerial.begin(baud, flags, rx_pin, tx_pin);
        RexPrintfln((char *) "\nSerial Module connected\r");
    }

    void cpuchat_wait()
    {
        while (CCSerial.available())
        {
            Serial.write(CCSerial.read());
        }
    }

    int read()
    {
        if (CCSerial.available())
        {
            return CCSerial.read();
        }
        return -1;
    }

    bool cpuchat_cmd(String cmd)
    {
        if (cmd.length() > MAXCHATLEN)
            return false;
        CCSerial.println(cmd);
        cpuchat_wait();
        return true;
    }
    bool cpuchat_send(char c)
    {
        CCSerial.write(c);
        return true;
    }
    bool cpuchat_send(char *text)
    {
        if (strlen(text) > MAXCHATLEN)
            return false;
        CCSerial.println(text);
        return true;
    }
};

cpuchat_ cpuchat;

void CCstart()
{
    cpuchat.begin();
}

void CCloop()
{
    // cpuchat.cpuchat_wait();
    // cpuchat.cpuchat_send("\nTest 123\n");
}
void CCsend(byte *daten)
{
    cpuchat.cpuchat_send((char *)daten);
}
void CCsend(char *daten)
{
    cpuchat.cpuchat_send(daten);
}
void CCsend(byte *daten, int len)
{
    int x = 0;
    while (x < len)
        cpuchat.cpuchat_send(daten[x++]);
}
int CCread()
{
    return (cpuchat.read());
}

int check_ccserial()
{

    if (!CCSerial.available())
        return 0; // Check for CPU Chat

    char subbi2[MAX_TOPIC_LEN + 1] = "";
    char cpuchatmess[MAX_TOPIC_LEN + 1];
    int x = CCSerial.readBytesUntil('\n', (uint8_t *)cpuchatmess, MAX_TOPIC_LEN);
    cpuchatmess[x] = 0;

    if (x)
    {
        switch (cpuchatmess[0])
        {
        case COMMAND_SYMBOL:
            RexPrintf((char *) "CPUCHAT Command for remote station received : %s\r", &cpuchatmess[1]);
            CCsend(&cpuchatmess[1]);
            break;
        case CPUCHAT_SYMBOL:
            RexPrintf((char *) "Internal Command received : %s\r", &cpuchatmess[1]);
            rex_http_response(&cpuchatmess[1]);
            RexPrintf((char *) "\nCPUCHAT\r");
            break;
        case MQTT_SYMBOL:
            ets_delay_us(10);
            x = CCSerial.readBytesUntil('\n', (uint8_t *)subbi2, MAX_TOPIC_LEN);
            if (x)
            {
                subbi2[x] = 0;
                mqtt_send4remote(&cpuchatmess[1], &subbi2[1]);
                //   RexPrintf((char *) "Remote MQTT Command to transfer received Phase 1 : %s\r" ,&cpuchatmess[1]);
            }
            break;
        default:
            RexPrintf((char *) "\rMessage received  via CPUCHAT : %s", cpuchatmess);
            break;
        }
    }
    return x;
}

#endif
