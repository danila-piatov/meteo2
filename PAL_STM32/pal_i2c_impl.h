#pragma once

#include "pal_i2c.h"
#include "hal.h"

namespace pal {

class I2CBusImpl: public I2CBus {
public:
  explicit constexpr I2CBusImpl(I2C_HandleTypeDef* hi2c)
      : hi2c_(hi2c) {
  }

  void Write(int device_address, const char* data, int len) override;

  void Read(int device_address, char* data, int len) override;

  void ReadReg(int device_address, int reg, char* data, int len) override;

private:
  I2C_HandleTypeDef* const hi2c_;
};

}  // namespace pal
