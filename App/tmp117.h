#pragma once

#include <cassert>
#include <string_view>

#include "pal_common.h"
#include "pal_i2c.h"

namespace app {

class Tmp117 {
 public:
  explicit Tmp117(pal::I2CBus& bus) : i2c_(bus, /* device_address= */ 0x48) {}

  float ReadTempInDegC() {
    return 0.0078125f * i2c_.ReadRegAsBigEndianInt<uint16_t>(/* reg= */ 0);
  }

 private:
  pal::I2CDevice i2c_;
};

}  // namespace app
