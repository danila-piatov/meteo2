#include <stdio.h>

#include <cstdio>
#include <string_view>

#include "lcd.h"
#include "pal_glue.h"
#include "scd30.h"
#include "tmp117.h"

namespace app {

namespace {

SerLCD lcd{i2c_bus};
Tmp117 tmp117{i2c_bus};
Scd30 scd30{i2c_bus};

}  // namespace

void Setup() { lcd.Clear(); }

void WriteFloat(std::string_view format, float value) {
  char buffer[32];

  size_t len = std::snprintf(buffer, std::size(buffer), format.data(), value);

  std::string_view str;
  if (len < 0) {
    str = "Encoding error.";
  } else if (len < std::size(buffer)) {
    // Full string was written.
    str = std::string_view(buffer, len);
  } else {
    // Partial string was written but also the null-terminated character,
    // using the partial string up to the terminating char.
    str = std::string_view(buffer, std::size(buffer) - 1);
  }

  lcd.Write(str);
}

void Loop() {
  // Jump to start.
  lcd.SetCursor(/* row= */ 0, /* col= */ 0);

  Scd30::Measurement scd30_data = scd30.Read();

  WriteFloat("T%11.2f C      ", tmp117.ReadTempInDegC());
  WriteFloat("RH%7.0f%%          ", scd30_data.rel_humidity_percent);
  WriteFloat("CO2%6.0f ppm         ", scd30_data.co2_ppm);

  pal::SleepMs(2500);
}

}  // namespace app
