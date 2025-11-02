#include "stm32f4xx_hal.h"

#include "pal_common.h"
#include "pal_i2c.h"
#include "pal_i2c_impl.h"

#ifdef __cplusplus
extern "C" {
#endif

extern I2C_HandleTypeDef hi2c1;

void pal_glue_init();
void pal_glue_loop();

#ifdef __cplusplus
}
#endif

namespace app {

pal::I2CBusImpl i2c_bus{&hi2c1};

void Setup();

void Loop();

}  // namespace app

void pal_glue_init() {
  app::Setup();
}

void pal_glue_loop() {
  app::Loop();
}
