/*
    \file  main.c
*/
/*
    Copyright (c) 2026, GigaDevice Semiconductor Inc.

    All rights reserved.

    Redistribution and use in source and binary forms, with or without modification,
are permitted provided that the following conditions are met:

    1. Redistributions of source code must retain the above copyright notice, this
       list of conditions and the following disclaimer.
    2. Redistributions in binary form must reproduce the above copyright notice,
       this list of conditions and the following disclaimer in the documentation
       and/or other materials provided with the distribution.
    3. Neither the name of the copyright holder nor the names of its contributors
       may be used to endorse or promote products derived from this software without
       specific prior written permission.

    THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT,
INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT
NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY
OF SUCH DAMAGE.
*/

#include "gd32f3x0_hal.h"
#include "gd32f3x0_hal_init.h"

/* External Includes*/
/* user code [External Includes] begin */
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include "mpu6050.h"

/* user code [External Includes] end */

/* Private Type Definitions */
/* user code [Private Type Definitions] begin */

/* user code [Private Type Definitions] end */

/* Private Macros */
/* user code [Private Macros] begin */

/* user code [Private Macros] end */

/* Private Constants */
/* user code [Private Constants] begin */

/* user code [Private Constants] end */

/* Private Variables */
/* user code [Private Variables] begin */

/* user code [Private Variables] end */

/* Private Function Declaration */
/* user code [Private Function Declaration] begin */
void serial_printf(char *format, ...);
/* user code [Private Function Declaration] end */

/* Extern Variables */
/* user code [Extern Variables] begin */
extern hal_usrt_dev_struct usrt1_info;
extern hal_i2c_dev_struct i2c0_info;

/* user code [Extern Variables] end */

/*!
    \brief      main function
    \param[in]  none
    \param[out] none
    \retval     none
*/
int main(void)
{
    /* user code [local 0] begin */

    /* user code [local 0] end */

    msd_system_init();
    msd_clock_init();

    /* user code [local 1] begin */

    /* user code [local 1] end */

    msd_gpio_init();
    msd_adc_init();
    msd_usart1_init();

    /* user code [local 2] begin */
    serial_printf("=== System Initialized ===\r\n");
    serial_printf("I2C: PB6=SCL, PB7=SDA, 400kHz\r\n");
    serial_printf("LED: PB12, 1s blink\r\n");
    serial_printf("IMU: MPU6887, 2Hz output\r\n");

    int32_t imu_init_ret = mpu6050_init();
    if(imu_init_ret == HAL_ERR_NONE) {
        serial_printf("IMU initialized successfully\r\n");
    } else {
        serial_printf("IMU init failed: %ld\r\n", imu_init_ret);
    }
    /* user code [local 2] end */

    while(1){
        /* user code [local 3] begin */
        hals_fwdgt_reload();

        mpu6050_data_t data;
        int32_t ret = mpu6050_read_6axis(&data);

        if(ret == HAL_ERR_NONE) {
            serial_printf("AX=%6d AY=%6d AZ=%6d GX=%6d GY=%6d GZ=%6d\r\n",
                         data.accel_x, data.accel_y, data.accel_z,
                         data.gyro_x, data.gyro_y, data.gyro_z);
        } else {
            serial_printf("IMU read error: %ld\r\n", ret);
        }

        hal_gpio_bit_set(GPIOB, GPIO_PIN_12);
        hal_sys_basetick_delay_ms(500);
        hal_gpio_bit_reset(GPIOB, GPIO_PIN_12);
        hal_sys_basetick_delay_ms(500);
        /* user code [local 3] end */
    }
}

/* user code [Public Functions Implementations] begin */

/* user code [Public Functions Implementations] end */

/* user code [Private Function Implementations] begin */
void serial_printf(char *format, ...)
{
    char buffer[256];
    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    hal_usrt_transmit_poll(&usrt1_info, (uint8_t *)buffer, strlen(buffer), 1000);
}
/* user code [Private Function Implementations] end */