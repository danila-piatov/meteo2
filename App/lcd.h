#pragma once

#include <cassert>
#include <string_view>

#include "pal_common.h"
#include "pal_i2c.h"

namespace app {

namespace {}

// SparkFun SerLCD.
class SerLCD {
 public:
  explicit SerLCD(pal::I2CBus& bus) : i2c_(bus, /* device_address= */ 0x72) {}

  void Write(std::string_view str) { i2c_.Write(str.data(), str.length()); }

  void Clear() { Command(kSpecialCommandPrefix, kCommandClearDisplay); }

  void MoveCursor(int row, int col) {
    assert(0 <= row && row <= 3);
    assert(0 <= col && col <= 19);

    int position = row * 20 + col;

    Command(kSpecialCommandPrefix, kCommandSetCursor, position);
  }

  void SetBacklightFrom0To29(int brightness) {
    assert(0 <= brightness && brightness <= 29);

    Command(kSettingsCommandPrefix, kCommandSetBacklight, brightness + 128);
  }

  void SetContrastFrom1To255(int contrast) {
    assert(1 <= contrast && contrast <= 255);

    Command(kSettingsCommandPrefix, kCommandSetContrast, contrast);
  }

 private:
  // Command flags
  static constexpr char kSpecialCommandPrefix = 0xFE;
  static constexpr char kSettingsCommandPrefix = 0x7C;

  // Special commands
  static constexpr char kCommandClearDisplay = 0x01;
  static constexpr char kCommandSetCursor = 0x45;

  // Setting commands
  static constexpr char kCommandSetBacklight = 0x02;
  static constexpr char kCommandSetContrast = 0x18;

  void Command(char prefix, char command) {
    char buffer[] = {prefix, command};
    i2c_.Write(buffer);
    pal::SleepMs(10);  // Give the LCD time to process
  }

  void Command(char prefix, char command, int argument) {
    char buffer[] = {prefix, command, static_cast<char>(argument)};
    i2c_.Write(buffer);
    pal::SleepMs(10);  // Give the LCD time to process
  }

  pal::I2CDevice i2c_;
};

}  // namespace app
