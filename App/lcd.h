#pragma once

#include <cassert>
#include <string_view>

#include "pal_common.h"
#include "pal_i2c.h"

namespace app {

namespace {}

// SparkFun SerLCD.
//
// Arduino library:
// https://github.com/sparkfun/SparkFun_SerLCD_Arduino_Library/blob/master/src/SerLCD.h
// https://github.com/sparkfun/SparkFun_SerLCD_Arduino_Library/blob/master/src/SerLCD.cpp
class SerLCD {
 public:
  explicit SerLCD(pal::I2CBus& bus) : i2c_(bus, /* device_address= */ 0x72) {}

  void Write(std::string_view str) {
    i2c_.Write(str.data(), str.length());
    DelayAfterWriteText();
  }

  void SetCursor(int row, int col) {
    assert(0 <= row && row <= 3);
    assert(0 <= col && col <= 19);

    int row_offsets[] = {0x00, 0x40, 0x14, 0x54};

    int position = row_offsets[row] + col;

    WriteBytes(kSpecialCommandPrefix, kCommandSetCursor | position);
  }

  //  void SetBacklightFrom0To29(int brightness) {
  //    assert(0 <= brightness && brightness <= 29);
  //
  //    WriteBytes(kSettingsCommandPrefix, kCommandSetBacklight, brightness +
  //    128);
  //  }

  void SetContrastFrom0To255(int contrast) {
    assert(0 <= contrast && contrast <= 255);

    WriteBytes(kSettingsCommandPrefix, kCommandContrast, contrast);
  }

  void Clear() { WriteBytes(kSettingsCommandPrefix, kCommandClear); }

 private:
  // Command flags
  static constexpr char kSpecialCommandPrefix = 254;  // 0xFE.
  static constexpr char kSettingsCommandPrefix = 0x7C;

  // Special commands (after kSpecialCommandPrefix).
  static constexpr char kCommandSetCursor = 0x80;

  // Setting commands (after kSettingsCommandPrefix).
  static constexpr char kCommandClear = 0x2D;
  static constexpr char kCommandContrast = 0x18;
  static constexpr char kSetRgb = 0x2B;

  void WriteBytes(char prefix, char command) {
    char buffer[] = {prefix, command};
    i2c_.Write(buffer);
    DelayAfterCommand();
  }

  void WriteBytes(char prefix, char command, int argument) {
    char buffer[] = {prefix, command, static_cast<char>(argument)};
    i2c_.Write(buffer);
    DelayAfterCommand();
  }

  void DelayAfterWriteText() {
    // In my tests, 0 was not enough but 1ms already worked.
    pal::SleepMs(1);
  }

  void DelayAfterCommand() {
    // Trying the same delay as after writing text.
    pal::SleepMs(1);
  }

  pal::I2CDevice i2c_;
};

}  // namespace app
