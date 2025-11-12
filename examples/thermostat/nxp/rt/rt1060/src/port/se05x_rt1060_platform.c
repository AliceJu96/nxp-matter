#include <stdio.h>
#include <stdarg.h>
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "fsl_common.h"
#include "fsl_clock.h"
#include "fsl_iomuxc.h"
#include "fsl_gpio.h"
#include "fsl_lpi2c.h"
#include "se05x_platform.h"

#ifdef SE05X_PLATFORM_CONFIG_HEADER
    #include SE05X_PLATFORM_CONFIG_HEADER
#else
    #error "SE05X_PLATFORM_CONFIG_HEADER should be defined!!"
#endif

#ifndef SE05X_USE_SWITCH
    #define SE05X_USE_SWITCH 1
#endif

#define SE05X_I2C_ADDR (0x48)

static SemaphoreHandle_t mutex;

static void se05x_i2c_init(void)
{
    IOMUXC_SetPinMux(SE05X_I2C_SCL_PINMUX, 1);
    IOMUXC_SetPinMux(SE05X_I2C_SDA_PINMUX, 1);

    lpi2c_master_config_t i2c_master_config;
    LPI2C_MasterGetDefaultConfig(&i2c_master_config);

    LPI2C_MasterInit(SE05X_I2C_PORT, &i2c_master_config, CLOCK_GetFreq(kCLOCK_IpgClk));
}

static void se05x_switch_init(void)
{
#if SE05X_USE_SWITCH 
    IOMUXC_SetPinMux(SE05X_SWITCH_GPIO_PINMUX, 1);
    
    gpio_pin_config_t power_pin_config = { 
        .direction = kGPIO_DigitalOutput, 
        .outputLogic = 1,
    };

    GPIO_PinInit(SE05X_SWITCH_GPIO_PORT, SE05X_SWITCH_GPIO_PIN, &power_pin_config);
#endif
}

int se05x_platform_init(void)
{
    se05x_i2c_init();
    se05x_switch_init();

    mutex = xSemaphoreCreateMutex();

    return 0;
}

int se05x_platform_open(void)
{
#if SE05X_USE_SWITCH 
    GPIO_PinWrite(SE05X_SWITCH_GPIO_PORT, SE05X_SWITCH_GPIO_PIN, 1);
#endif
    return 0;
}

void se05x_platform_close(void)
{
#if SE05X_USE_SWITCH
    GPIO_PinWrite(SE05X_SWITCH_GPIO_PORT, SE05X_SWITCH_GPIO_PIN, 0);
#endif
}

int se05x_platform_i2c_read(uint8_t *buf, size_t buf_sz) 
{
    lpi2c_master_transfer_t transfer_context = {
        .flags = kLPI2C_TransferDefaultFlag,
        .slaveAddress = SE05X_I2C_ADDR,
        .direction = kLPI2C_Read,
        .data = buf,
        .dataSize = buf_sz,
    };

    status_t err = LPI2C_MasterTransferBlocking(SE05X_I2C_PORT, &transfer_context);
    if (err != kStatus_Success) {
        return err;
    }

    return 0;
}

int se05x_platform_i2c_write(const uint8_t *buf, size_t buf_sz)
{
    lpi2c_master_transfer_t transfer_context = {
        .flags = kLPI2C_TransferDefaultFlag,
        .slaveAddress = SE05X_I2C_ADDR,
        .direction = kLPI2C_Write,
        .data = (void *)buf,
        .dataSize = buf_sz,
    };

    status_t err = LPI2C_MasterTransferBlocking(SE05X_I2C_PORT, &transfer_context);
    if (err != kStatus_Success) {
        return err;
    }

    return 0;
}

void se05x_platform_mutex_lock(void)
{
    xSemaphoreTake(mutex, portMAX_DELAY);
}

void se05x_platform_mutex_unlock(void)
{
    xSemaphoreGive(mutex);
}

void se05x_platform_sleep(uint32_t millis)
{
    vTaskDelay(pdMS_TO_TICKS(millis));
}

void se05x_platform_printf(const char *format, ...)
{
    va_list args;
    va_start(args, format);
    vprintf(format, args);
    va_end(args);
}