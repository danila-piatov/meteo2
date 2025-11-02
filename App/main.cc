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

void Setup() { lcd.Write("Mama!"); }

void Loop() {
  std::string_view str;
  char buffer[32];

  size_t len = std::snprintf(buffer, std::size(buffer), "Temp = %.2f deg. C",
                             tmp117.ReadTempInDegC());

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

  pal::SleepMs(1000);
}

}  // namespace app
