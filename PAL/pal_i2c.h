#pragma once

#include <bit>
#include <cstdint>

namespace pal {

class I2CBus {
public:
  virtual void Write(int device_address, const char* data, int len) = 0;
  virtual void Read(int device_address, char* data, int len) = 0;
  virtual void ReadReg(int device_address, int reg, char* out_data,
      int len) = 0;
};

class I2CDevice {
public:
  explicit constexpr I2CDevice(I2CBus& bus, int device_address)
      : bus_(bus), device_address_(device_address) {
  }

  void Write(const char* data, int len) {
    bus_.Write(device_address_, data, len);
  }

  void Read(char* data, int len) {
    bus_.Read(device_address_, data, len);
  }

  template<int N>
  void ReadReg(int reg, char (&out_array)[N]) {
    bus_.ReadReg(device_address_, reg, out_array, N);
  }

  template<int N>
  void Write(const char (&array)[N]) {
    Write(array, N);
  }

  template<int N>
  void Read(char (&array)[N]) {
    Read(array, N);
  }

  template<typename T>
  uint16_t ReadRegAsBigEndianInt(int reg) {
    char buffer[sizeof(T)];
    ReadReg(reg, /*out_array=*/buffer);
    // The magic below is no-op in ARM: https://godbolt.org/z/j3MExGzv7
    T result = std::bit_cast < T > (buffer);
    if constexpr (std::endian::native != std::endian::big) {
      result = std::byteswap(result);
    }
    return result;
  }

private:
  I2CBus& bus_;
  const int device_address_;
};

}  // namespace pal
