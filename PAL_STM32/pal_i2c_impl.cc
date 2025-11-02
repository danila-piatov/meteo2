#include "pal_i2c_impl.h"

#include <cassert>

#include "hal.h"

namespace pal {

namespace {

constexpr int kTimeoutMs = 10;

}  // namespace

void I2CBusImpl::Write(int device_address, const char* data, int len) {
  HAL_I2C_Master_Transmit(
      hi2c_, device_address << 1,
      const_cast<uint8_t*>(reinterpret_cast<const uint8_t*>(data)), len,
      kTimeoutMs);
}

void I2CBusImpl::Read(int device_address, char* data, int len) {
  HAL_I2C_Master_Receive(hi2c_, device_address << 1,
                         reinterpret_cast<uint8_t*>(data), len, kTimeoutMs);
}

void I2CBusImpl::ReadReg(int device_address, int reg, char* out_data, int len) {
  assert(0 <= reg && reg < 128);

  HAL_I2C_Mem_Read(hi2c_, device_address << 1, reg, /*MemAddSize=*/
                   I2C_MEMADD_SIZE_8BIT,
                   /*pData=*/reinterpret_cast<uint8_t*>(out_data), /*Size=*/
                   len, /*Timeout*/ kTimeoutMs);
}

}  // namespace pal
