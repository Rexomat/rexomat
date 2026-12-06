/**
   JoystickShield - Arduino Library for JoystickShield (http://hardwarefun.com/projects/joystick-shield)

   Copyright 2011  Sudar Muthu  (email : sudar@sudarmuthu.com)

 * ----------------------------------------------------------------------------
 * "THE BEER-WARE LICENSE" (Revision 42):
 * <sudar@sudarmuthu.com> wrote this file. As long as you retain this notice you
 * can do whatever you want with this stuff. If we meet some day, and you think
 * this stuff is worth it, you can buy me a beer or coffee in return - Sudar
 * ----------------------------------------------------------------------------
 * 2014 edit by Markus Mücke, muecke.ma(a)gmail.com
 * Changes for JoysikShield V1.2
 * added a function to read the amplitude of the joystick
 * added a auto calibrate function for 3.3V and 5V mode
 *
 * Added functions:
 *  Functions for F and E Button
 *  Calibrate Joystick
 *  xAmplitude
 *  yAmplitude
 */

/**
 * Before running this example, stack the JoystickShield on top of Arduino board
 *
 */
#include "rex.h"
#if defined USE_JOYSTICK
#include <JoystickShield.h> // include JoystickShield Library

JoystickShield joystickShield; // create an instance of JoystickShield object

void joysetup()
{
   // Serial.begin(9600);

   // delay(100);
   //  new calibration function
   joystickShield.calibrateJoystick();

   // predefined Joystick to Pins 0 and 1.
   // Change it if you are using a different shield

   // use patched Lib or change the init pins or no boot is possible
   // joystickShield.setJoystickPins(2, 4);

   // predefined buttons to the following pins.
   // change it if you are using a different shield.
   // setButtonPins(pinJoystickButton, pinUp, pinRight, pinDown, pinLeft, pinF, pinE);
   // to deactivate a button use a pin outside of the range of the arduino e.g. 255, but not above
   // joystickShield.setButtonPins(12,14,27,16,17,25,26);
}

int ox, oy;

void joyloop()
{
   joystickShield.processEvents(); // process events

   if (joystickShield.isUp())
   {
      RexPrintfln((char *) "Up");
   }

   if (joystickShield.isRightUp())
   {
      RexPrintfln((char *) "RightUp");
   }

   if (joystickShield.isRight())
   {
      RexPrintfln((char *) "Right");
   }

   if (joystickShield.isRightDown())
   {
      RexPrintfln((char *) "RightDown");
   }

   if (joystickShield.isDown())
   {
      RexPrintfln((char *) "Down");
   }

   if (joystickShield.isLeftDown())
   {
      RexPrintfln((char *) "LeftDown");
   }

   if (joystickShield.isLeft())
   {
      RexPrintfln((char *) "Left");
   }

   if (joystickShield.isLeftUp())
   {
      RexPrintfln((char *) "LeftUp");
   }

   if (joystickShield.isJoystickButton())
   {
      RexPrintfln((char *) "Joystick Clicked");
   }

   if (joystickShield.isUpButton())
   {
      RexPrintfln((char *) "Up Button Clicked");
   }

   if (joystickShield.isRightButton())
   {
      RexPrintfln((char *) "Right Button Clicked");
   }

   if (joystickShield.isDownButton())
   {
      RexPrintfln((char *) "Down Button Clicked");
   }

   if (joystickShield.isLeftButton())
   {
      RexPrintfln((char *) "Left Button Clicked");
   }

   // new eventfunctions
   if (joystickShield.isEButton())
   {
      RexPrintfln((char *) "E Button Clicked");
   }

   if (joystickShield.isFButton())
   {
      RexPrintfln((char *) "F Button Clicked");
   }

   if (joystickShield.isNotCenter())
   {
      RexPrintfln((char *) "NotCenter");
   }
   int x = joystickShield.xAmplitude();
   int y = joystickShield.yAmplitude();

   // new position functions
   if (ox != x || oy != y)
   {
      RexPrintf((char *) "x : %d   y: %d  - ", x, y);
      ox = x;
      oy = y;
   }

   delay(10);
}
#endif