#include "NixieTester_driver.h"

void shiftOutData(void) {
  digitalWrite(EN, LOW);
  digitalWrite(DIN, LOW);
  digitalWrite(CLK, LOW);
  for (int i = 39; i >= 0; i--) {
    digitalWrite(DIN, nixieDisplayArray[i]);
    digitalWrite(CLK, HIGH);
    digitalWrite(CLK, LOW);
  }
  digitalWrite(EN, HIGH);
  digitalWrite(CLK, LOW);
}

void clearDisplay(void) {
  for (int i = 0; i < 40; i++) {
    nixieDisplayArray[i] = 0;
  }
  shiftOutData();
}

void displayTime(byte hours, byte minutes) {
  byte h_tens = hours / 10;
  byte h_ones = hours % 10;
  byte m_tens = minutes / 10;
  byte m_ones = minutes % 10;

  for (int i = 0; i < 40; i++) {
    nixieDisplayArray[i] = 0;
  }

  nixieDisplayArray[nixieBitMap[2][h_ones]] = 1;
  nixieDisplayArray[nixieBitMap[3][h_tens]] = 1;
  nixieDisplayArray[nixieBitMap[0][m_ones]] = 1;
  nixieDisplayArray[nixieBitMap[1][m_tens]] = 1;

  shiftOutData();
}

