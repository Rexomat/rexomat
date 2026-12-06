//
// REXOMAT , software for ESP8266 & ESP32 - 2023 A.Brodersen
// based on several libraries and snippets from the internet
//
#include "rex.h"
/*
  Library examples for TM1638.

  Copyright (C) 2011 Ricardo Batista <rjbatista at gmail dot com>

  This program is free software: you can redistribute it and/or modify
  it under the terms of the version 3 GNU General Public License as
  published by the Free Software Foundation.

  This program is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  GNU General Public License for more details.

  You should have received a copy of the GNU General Public License
  along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/
#if eTFT_DEVICE == TM1638_TFT

#include <TM1638.h>

#define TM1638_DIO_PIN 18
#define TM1638_CLK_PIN 19
#define TM1638_STB0_PIN 23

const int LED_MASK = 0xFF;
#define MAX_NUM_LED 8
int leds[MAX_NUM_LED] = {1, 2, 4, 8, 16, 32, 64, 128};

// Create tm1638 object
TM1638 module(TM1638_DIO_PIN, TM1638_CLK_PIN, TM1638_STB0_PIN);

void tm_setup()
{
  int i = 0;
  // display a hexadecimal number and set the left 4 dots
  for (i; i <= MAX_NUM_LED; i++)
  {
    module.setLEDs(leds[i] & LED_MASK);
    delay(250);
  }

  module.setDisplayToHexNumber(0x1234ABCD, 0xF0);
}

void tm_loop()
{
  byte keys = module.getButtons();
  if (keys > 1)
  {
    RexPrintf((char *) "\rKeys:%x", keys);
    module.setDisplayToDecNumber(keys, 0b00000000, false);
  }
}

#endif
