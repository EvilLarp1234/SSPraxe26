
#include <Arduino.h>
#include "dg7seg.hpp"

const unsigned char digits[] = {0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F};

void displaysetup(char pinA, char pinB, char pinC, char pinD, char pinE, char pinF, char pinG, char Dot, char D1, char D2, char D3, char D4) {
  // pin setup
  /**
   * Initializes the GPIO pins for the 7-segment display and digit control.
   * @param pinA  GPIO pin number for segment A
   * @param pinB  GPIO pin number for segment B
   * @param pinC  GPIO pin number for segment C
   * @param pinD  GPIO pin number for segment D
   * @param pinE  GPIO pin number for segment E
   * @param pinF  GPIO pin number for segment F
   * @param pinG  GPIO pin number for segment G
   * @param Dot   GPIO pin number for the decimal point segment
   * @param D1    GPIO pin number for digit 1 (leftmost)
   * @param D2    GPIO pin number for digit 2
   * @param D3    GPIO pin number for digit 3
   * @param D4    GPIO pin number for digit 4 (rightmost)
   * Note: This function only sets the pin modes; it does not initialize the display state. Call displaysetup() before using the multiplexor() function to ensure proper pin configuration.
   * The function also includes a startup animation that lights each digit fully one by one, followed
   * by turning all segments off. Adjust the delay duration in the animation loop as needed for a faster or slower effect.
   * Make sure to connect the segments and digit control pins according to the specified GPIO numbers when wiring the 7-segment display to the microcontroller.
   * The function assumes a common-anode 7-segment display, where HIGH turns off a segment and LOW turns it on. If using a common-cathode display, you may need to invert the logic in the writedigit() function accordingly.
   * The function does not handle any multiplexing logic; it only initializes the pins and performs a startup animation. Use the multiplexor() function to control the display during normal operation.
   * Ensure that the pin numbers provided are valid for the microcontroller being used and that they do not conflict with other peripherals or functions in the project. Always refer to the microcontroller's datasheet and pinout diagram when assigning GPIO pins for the display.
   * The function is designed to be called once during the setup phase of the program. Calling it multiple times may result in unintended behavior or conflicts with the display state. If you need to reinitialize the display pins for any reason, make sure to handle the display state appropriately before calling this function again.
   * Overall, this function provides a convenient way to set up the GPIO pins for a 7-segment display and includes a simple startup animation to indicate that the display is ready for use. Adjust the pin assignments and animation as needed for your specific hardware configuration and project requirements.
   * Example usage:
   * displaysetup(2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13);
   * This would set up the segments A-G on GPIO pins 2-8, the decimal point on pin 9, and the digit control pins D1-D4 on pins 10-13. Adjust the pin numbers as needed for your specific hardware setup.
   * Make sure to include the necessary libraries and define the pin numbers correctly in your main program to ensure proper functionality of the display. The function assumes that the 7-segment display is connected according to the specified pin assignments, so double-check your wiring to avoid any issues with the display output.
   * The function does not return any value and does not take into account any specific timing requirements for the display. If your project requires specific timing for multiplexing or other display effects, you may need to implement additional logic in your main program to handle those requirements. The function focuses solely on initializing the GPIO pins and providing a simple startup animation for the 7-segment display.
   * Overall, this function serves as a convenient starting point for setting up a 7-segment display in an Arduino project, allowing you to quickly initialize the necessary pins and provide a visual indication that the display is ready for use. Adjust the pin assignments and animation as needed to fit your specific hardware configuration and project requirements.
   * Note: The function assumes a common-anode 7-segment display, where HIGH turns off a segment and LOW turns it on. If using a common-cathode display, you may need to invert the logic in the writedigit() function accordingly.
   * The function does not handle any multiplexing logic; it only initializes the pins and performs a startup animation. Use the multiplexor() function to control the display during normal operation.
   * Ensure that the pin numbers provided are valid for the microcontroller being used and that they do not conflict with other peripherals or functions in the project. Always refer to the microcontroller's datasheet and pinout diagram when assigning GPIO pins for the display.
   * The function is designed to be called once during the setup phase of the program. Calling it multiple times may result in unintended behavior or conflicts with the display state. If you need to reinitialize the display pins for any reason, make sure to handle the display state appropriately before calling this function again.
   * Overall, this function provides a convenient way to set up the GPIO pins for a
   * 7-segment display and includes a simple startup animation to indicate that the display is ready for use. Adjust the pin assignments and animation as needed for your specific hardware configuration and project requirements.   
   */
  pinMode(pinA, OUTPUT);
  pinMode(pinB, OUTPUT);
  pinMode(pinC, OUTPUT);
  pinMode(pinD, OUTPUT);
  pinMode(pinE, OUTPUT);
  pinMode(pinF, OUTPUT);
  pinMode(pinG, OUTPUT);
  pinMode(Dot,  OUTPUT);
  pinMode(D1,   OUTPUT);
  pinMode(D2,   OUTPUT);
  pinMode(D3,   OUTPUT);
  pinMode(D4,   OUTPUT);

  // startup animation - light each digit fully one by one
  for (int i = 0; i < 4; i++) {
    digitalWrite(D1, 0);
    digitalWrite(D2, 0);
    digitalWrite(D3, 0);
    digitalWrite(D4, 0);

    // all segments ON
    digitalWrite(pinA, 0);
    digitalWrite(pinB, 0);
    digitalWrite(pinC, 0);
    digitalWrite(pinD, 0);
    digitalWrite(pinE, 0);
    digitalWrite(pinF, 0);
    digitalWrite(pinG, 0);
    digitalWrite(Dot,  0);

    switch (i) {
      case 0: digitalWrite(D1, 1); break;
      case 1: digitalWrite(D2, 1); break;
      case 2: digitalWrite(D3, 1); break;
      case 3: digitalWrite(D4, 1); break;
    }
    delay(250);
  }

  // clean up - all off
  digitalWrite(D1, 0);
  digitalWrite(D2, 0);
  digitalWrite(D3, 0);
  digitalWrite(D4, 0);
  digitalWrite(pinA, 1);
  digitalWrite(pinB, 1);
  digitalWrite(pinC, 1);
  digitalWrite(pinD, 1);
  digitalWrite(pinE, 1);
  digitalWrite(pinF, 1);
  digitalWrite(pinG, 1);
  digitalWrite(Dot,  1);
}

void writedigit(char pinA, char pinB, char pinC, char pinD, char pinE, char pinF, char pinG, char Dot, unsigned char number) {
  /** @brief Writes a digit to the 7-segment display
   * @param pinA GPIO pin for segment A
   * @param pinB GPIO pin for segment B
   * @param pinC GPIO pin for segment C
   * @param pinD GPIO pin for segment D
   * @param pinE GPIO pin for segment E
   * @param pinF GPIO pin for segment F
   * @param pinG GPIO pin for segment G
   * @param Dot GPIO pin for decimal point
   * @param number The digit to display (0-9)
   */
  digitalWrite(pinA, !((number >> 0) & 1));  // bit 0 = A
  digitalWrite(pinB, !((number >> 1) & 1));  // bit 1 = B
  digitalWrite(pinC, !((number >> 2) & 1));  // bit 2 = C
  digitalWrite(pinD, !((number >> 3) & 1));  // bit 3 = D
  digitalWrite(pinE, !((number >> 4) & 1));  // bit 4 = E
  digitalWrite(pinF, !((number >> 5) & 1));  // bit 5 = F
  digitalWrite(pinG, !((number >> 6) & 1));  // bit 6 = G
  digitalWrite(Dot,  !((number >> 7) & 1));  // bit 7 = DP
}

/** @brief Positions the active digit on the 7-segment display
 * @param D1 GPIO pin for digit 1
 * @param D2 GPIO pin for digit 2
 * @param D3 GPIO pin for digit 3
 * @param D4 GPIO pin for digit 4
 * @param pos The position of the digit to activate (1-4)
 */
void position(char D1, char D2, char D3, char D4, char pos) {
  switch (pos) {
    case 1: digitalWrite(D1, 1); break;
    case 2: digitalWrite(D2, 1); break;
    case 3: digitalWrite(D3, 1); break;
    case 4: digitalWrite(D4, 1); break;
    default: break;
  }
}

/** @brief Multiplexes the digits on the 7-segment display
 * @param pinA GPIO pin for segment A
 * @param pinB GPIO pin for segment B
 * @param pinC GPIO pin for segment C
 * @param pinD GPIO pin for segment D
 * @param pinE GPIO pin for segment E
 * @param pinF GPIO pin for segment F
 * @param pinG GPIO pin for segment G
 * @param Dot GPIO pin for decimal point
 * @param D1 GPIO pin for digit 1
 * @param D2 GPIO pin for digit 2
 * @param D3 GPIO pin for digit 3
 * @param D4 GPIO pin for digit 4
 * @param cislo The number to display
 */
void multiplexor(char pinA, char pinB, char pinC, char pinD, char pinE, char pinF, char pinG, char Dot, char D1, char D2, char D3, char D4, int cislo) {
  /** @brief Multiplexes the digits on the 7-segment display
   * @param pinA GPIO pin for segment A
   * @param pinB GPIO pin for segment B
   * @param pinC GPIO pin for segment C
   * @param pinD GPIO pin for segment D
   * @param pinE GPIO pin for segment E
   * @param pinF GPIO pin for segment F
   * @param pinG GPIO pin for segment G
   * @param Dot GPIO pin for decimal point
   * @param D1 GPIO pin for digit 1
   * @param D2 GPIO pin for digit 2
   * @param D3 GPIO pin for digit 3
   * @param D4 GPIO pin for digit 4
   * @param cislo The number to display
   */
  digitalWrite(D1, 0);
  digitalWrite(D2, 0);
  digitalWrite(D3, 0);
  digitalWrite(D4, 0);

  writedigit(pinA, pinB, pinC, pinD, pinE, pinF, pinG, Dot, digits[(cislo / 1000) % 10]);
  digitalWrite(D1, 1);
  delayMicroseconds(2500);
  digitalWrite(D1, 0);

  writedigit(pinA, pinB, pinC, pinD, pinE, pinF, pinG, Dot, digits[(cislo / 100) % 10]);
  digitalWrite(D2, 1);
  delayMicroseconds(2500);
  digitalWrite(D2, 0);

  writedigit(pinA, pinB, pinC, pinD, pinE, pinF, pinG, Dot, digits[(cislo / 10) % 10]);
  digitalWrite(D3, 1);
  delayMicroseconds(2500);
  digitalWrite(D3, 0);

  writedigit(pinA, pinB, pinC, pinD, pinE, pinF, pinG, Dot, digits[(cislo / 1) % 10]);
  digitalWrite(D4, 1);
  delayMicroseconds(2500);
  digitalWrite(D4, 0);
}