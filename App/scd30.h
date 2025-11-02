#pragma once

#include <cassert>
#include <string_view>

#include "pal_common.h"
#include "pal_i2c.h"

namespace app {

class Scd30 {
 public:
  struct Measurement {
    float co2_ppm;
    float temp_deg_c;
    float rel_humidity_percent;
  };

  explicit Scd30(pal::I2CBus& bus) : i2c_(bus, /* device_address= */ 0x61) {}

  Measurement Read() {
    static constexpr int kWordCount = 6;
    char data[kWordCount * 3];  // Each word is 2 bytes + 1 byte CRC.
    bool success = Command(/* command= */ 0x0300, /* data= */ data,
                           /* word_count= */ kWordCount);
    assert(success);

    Measurement result;

    auto to_float = [&](int offset) {
      // Each float is stored as two big-endian words. We need to skip the CRC
      // byte after the first word.
      uint32_t raw = (static_cast<uint8_t>(data[offset * 6]) << 24) |
                     (static_cast<uint8_t>(data[offset * 6 + 1]) << 16) |
                     (static_cast<uint8_t>(data[offset * 6 + 3]) << 8) |
                     (static_cast<uint8_t>(data[offset * 6 + 4]));

      return std::bit_cast<float>(raw);
    };

    result.co2_ppm = to_float(0);
    result.temp_deg_c = to_float(1);
    result.rel_humidity_percent = to_float(2);

    return result;
  }

 private:
  pal::I2CDevice i2c_;

  bool Command(int command, char* data, int word_count) {
    assert(0 <= command && command <= 0xFFFF);
    assert(word_count > 0);

    char command_buffer[] = {
        static_cast<char>((command >> 8) & 0xFF),
        static_cast<char>(command & 0xFF),
    };
    i2c_.Write(command_buffer);

    pal::SleepMs(3);  // Per the SCD30 programming manual.

    i2c_.Read(data, word_count * 3);

    // Verify CRC for each word.
    for (int i = 0; i < word_count; i++) {
      char* word_start = &data[i * 3];
      char crc = Crc(word_start, 2);
      if (crc != static_cast<uint8_t>(word_start[2])) {
        return false;
      }
    }

    return true;
  }

  int Crc(const char* data, int len) {
    assert(len > 0);

    uint8_t crc = 0xFF;  //  Initial SCD30's CRC value.

    for (int i = 0; i < len; ++i) {
      crc ^= static_cast<uint8_t>(data[i]);
      for (int bit = 0; bit < 8; ++bit) {
        if ((crc & 0x80) != 0) {
          crc = (crc << 1) ^ 0x31;  // 0x31 is SDC30's CRC polynomial.
        } else {
          crc <<= 1;
        }
      }
    }

    return crc;
  }
};

}  // namespace app
