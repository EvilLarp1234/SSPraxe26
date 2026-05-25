#include "morse.hpp"

// ── Pin arrays ────────────────────────────────────────────────────────────────
const uint8_t SEG[7] = { 23, 18, 32, 33, 25, 22, 14 };

const char* MORSE_TABLE[26] = {
  ".-",    // A
  "-...",  // B
  "-.-.",  // C
  "-..",   // D
  ".",     // E
  "..-.",  // F
  "--.",   // G
  "....",  // H
  "..",    // I
  ".---",  // J
  "-.-",   // K
  ".-..",  // L
  "--",    // M
  "-.",    // N
  "---",   // O
  ".--.",  // P
  "--.-",  // Q
  ".-.",   // R
  "...",   // S
  "-",     // T
  "..-",   // U
  "...-",  // V
  ".--",   // W
  "-..-",  // X
  "-.--",  // Y
  "--.."   // Z
};

const uint8_t SEG_CHARS[26] = {
  0x77,0x7C,0x39,0x5E,0x79,0x71,0x3D,0x76,
  0x06,0x1E,0x76,0x38,0x55,0x54,0x3F,0x73,
  0x67,0x50,0x6D,0x78,0x3E,0x1C,0x3E,0x76,
  0x6E,0x5B
};

// ── Config variables (set via morseConfig) ────────────────────────────────────
static char _buttonPin      = 26;
static char _d1             = 13;
static char _d2             = 21;
static char _d3             = 19;
static char _d4             =  5;
static int  _dotThreshold   = 500;
static int  _letterGap      = 1500;

// ── Internal state ────────────────────────────────────────────────────────────
static String        _morseBuffer      = "";
static unsigned long _pressStart       = 0;
static unsigned long _lastReleaseTime  = 0;
static bool          _buttonWasPressed = false;
static bool          _pendingDecode    = false;

// ── Low-level helpers ─────────────────────────────────────────────────────────
static void _showSegment(uint8_t pattern) {
  for (int i = 0; i < 7; i++)
    digitalWrite(SEG[i], !((pattern >> i) & 0x01));
}

static char _decodeMorse(const String& code) {
  for (int i = 0; i < 26; i++)
    if (code == String(MORSE_TABLE[i])) return 'A' + i;
  return '?';
}

static void _displayChar(char c) {
  if (c >= 'A' && c <= 'Z') _showSegment(SEG_CHARS[c - 'A']);
  else                       _showSegment(SEG_DASH);
}

// ── morseConfig ───────────────────────────────────────────────────────────────
void morseConfig(char buttonPin, char d1, char d2, char d3, char d4,
                int dotThresholdMs, int letterGapMs) {
/**
 * Configures the Morse code decoder with pin assignments and timing thresholds.
 * @param buttonPin       GPIO pin number for the input button (active LOW)
 * @param d1              GPIO pin number for digit 1 (leftmost)
 * @param d2              GPIO pin number for digit 2
 * @param d3              GPIO pin number for digit 3
 * @param d4              GPIO pin number for digit 4 (rightmost)
 * @param dotThresholdMs  Maximum press duration (in ms) to be considered a dot
 * @param letterGapMs     Minimum gap duration (in ms) after release to trigger decoding
 * Note: The function does not initialize the pins; call morseSetup() after this to apply the configuration.  
 */
  _buttonPin    = buttonPin;
  _d1           = d1;
  _d2           = d2;
  _d3           = d3;
  _d4           = d4;
  _dotThreshold = dotThresholdMs;
  _letterGap    = letterGapMs;
}

// ── morseSetup ────────────────────────────────────────────────────────────────
void morseSetup() {
  /**
   * Initializes the GPIO pins and performs a startup segment sweep.
   * Note: Call morseConfig() before this to set custom pin assignments and timing thresholds

   */
  pinMode(_d1, OUTPUT); digitalWrite(_d1, HIGH);  // enable leftmost digit
  pinMode(_d2, OUTPUT); digitalWrite(_d2, LOW);
  pinMode(_d3, OUTPUT); digitalWrite(_d3, LOW);
  pinMode(_d4, OUTPUT); digitalWrite(_d4, LOW);

  pinMode(_buttonPin, INPUT_PULLUP);

  for (int i = 0; i < 7; i++) {
    pinMode(SEG[i], OUTPUT);
    digitalWrite(SEG[i], HIGH);  // HIGH = off on common-anode
  }

  // Startup segment sweep
  for (int i = 0; i < 7; i++) {
    _showSegment(1 << i);
    delay(80);
  }
  _showSegment(SEG_OFF);
}

// ── morseTick ─────────────────────────────────────────────────────────────────
void morseTick() {
  /**
   *  
  * To be called frequently (e.g., in the main loop) to handle button state changes and timing for Morse code decoding.
  * Detects button presses/releases, updates the Morse code buffer, and triggers decoding when appropriate.
  * Note: The function relies on the timing of button presses and releases to determine dots/dashes and letter boundaries.
  * Make sure to call this function often enough to avoid missing button events, especially if using short dot thresholds.
  
   */
  bool btnDown = (digitalRead(_buttonPin) == LOW);
  unsigned long now = millis();

  if (btnDown && !_buttonWasPressed) {
    _buttonWasPressed = true;
    _pressStart       = now;
    _pendingDecode    = false;
  }

  if (!btnDown && _buttonWasPressed) {
    _buttonWasPressed = false;

    unsigned long held = now - _pressStart;
    _lastReleaseTime   = now;
    _pendingDecode     = true;

    if (held < (unsigned long)_dotThreshold) {
      _morseBuffer += ".";
      Serial.print(". ");
    } else {
      _morseBuffer += "-";
      Serial.print("- ");
    }

    if (_morseBuffer.length() > 4) {
      Serial.println("\n[Buffer overflow - cleared]");
      _morseBuffer   = "";
      _pendingDecode = false;
      _showSegment(SEG_DASH);
    }
  }

  if (_pendingDecode && !btnDown && _morseBuffer.length() > 0) {
    if (now - _lastReleaseTime >= (unsigned long)_letterGap) {
      char decoded = _decodeMorse(_morseBuffer);

      Serial.print("  ->  ");
      Serial.println(decoded);

      if (decoded != '?') _displayChar(decoded);
      else {
        _showSegment(SEG_DASH);
        Serial.println("[Unknown sequence]");
      }

      _morseBuffer   = "";
      _pendingDecode = false;
    }
  }
}
