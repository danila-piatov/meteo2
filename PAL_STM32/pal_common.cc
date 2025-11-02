#include "pal_common.h"

#include "hal.h"

namespace pal {

void SleepMs(int milliseconds) {
  HAL_Delay(milliseconds);
}

}  // namespace pal
