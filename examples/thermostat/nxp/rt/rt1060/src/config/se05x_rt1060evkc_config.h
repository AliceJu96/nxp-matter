#pragma once

#include "fsl_iomuxc.h"
#include "fsl_gpio.h"
#include "fsl_lpi2c.h"

#define SE05X_I2C_PORT          (LPI2C1)
#define SE05X_I2C_SCL_PINMUX    0x401F80FCU, 0x3U, 0x401F84CCU, 0x1U, 0x401F82ECU
#define SE05X_I2C_SDA_PINMUX    0x401F8100U, 0x3U, 0x401F84D0U, 0x1U, 0x401F82F0U

#define SE05X_USE_SWITCH        (1)
#define SE05X_SWITCH_GPIO_PORT  (GPIO1)
#define SE05X_SWITCH_GPIO_PIN   (10U)
#define SE05X_SWITCH_GPIO_PINMUX 0x401F80E4U, 0x5U, 0, 0, 0x401F82D4U