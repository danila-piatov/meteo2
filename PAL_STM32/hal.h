#pragma once

#ifdef STM32F446xx
#include "stm32f4xx_hal.h"
#else
#error "New and unlisted STM32 MCU"
#endif
