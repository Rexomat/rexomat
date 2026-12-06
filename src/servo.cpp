/* Sweep
  by BARRAGAN <http://barraganstudio.com>
  This example code is in the public domain.

  modified 28 May 2015
  by Michael C. Miller
  modified 8 Nov 2013
  by Scott Fitzgerald

  http://arduino.cc/en/Tutorial/Sweep
*/
#ifdef ARDUINO_ARCH_ESP8266


#include "rex.h"
#if (USE_SERVO)
#include <Servo.h>
Servo myservo; // create servo object to control a servo
// twelve servo objects can be created on most boards

void servo_setup()
{
  if (logmodus)
    RexPrintf((char *) "Init Servo at Port :");
  if (logmodus)
    RexPrintf(servo_port);
  myservo.attach(servo_port); // attaches the servo on GIO2 to the servo object
}

void servo_pos(int pos)
{
  myservo.write(pos); // tell servo to go to position in variable 'pos'
  delay(15);          // waits 15ms for the servo to reach the position
}

void servo_smoothpos(int pos)
{
  static int old_pos = 90;

  if (old_pos > pos)
  {
    for (; old_pos >= pos; old_pos--)
    {
      myservo.write(old_pos);
      delay(30);
    }
  }
  else if (old_pos < pos)
  {
    for (; old_pos <= pos; old_pos++)
    {
      myservo.write(old_pos);
      delay(30);
    }
  }
  servopos = pos;
}
#else
void servo_setup()
{
}

void servo_pos(int pos)
{
}

void servo_smoothpos(int pos)
{
}

///
#endif
#endif