#ifndef NIXIETUBE_DRIVER_H
#define NIXIETUBE_DRIVER_H

#include <Arduino.h>
#include "../../src/hardware.h"

extern boolean nixieDisplayArray[40];

const byte nixieBitMap[4][10] = {
  {31, 16, 8, 1, 2, 3, 4, 5, 6, 7},
  {37, 38, 39, 32, 25, 26, 27, 28, 29, 30},
  {18, 17, 15, 14, 13, 12, 11, 10, 9, 0},
  {36, 35, 34, 33, 24, 23, 22, 21, 20, 19}
};

void shiftOutData(void);
void clearDisplay(void);
void displayTime(byte hours, byte minutes);

#endif