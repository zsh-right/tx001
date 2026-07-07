/*
    \file  mpu6050.c
    \brief MPU6887 driver for 6-axis IMU (accelerometer + gyroscope) - I2C mode
*/

#include "gd32f3x0_hal.h"
#include "gd32f3x0_hal_init.h"
#include "mpu6050.h"
#include <string.h>

extern hal_i2c_dev_struct i2c0_info;

#define MPU6887_REG_SMPLRT_DIV      0x19
#define MPU6887_REG_CONFIG          0x1A
#define MPU6887_REG_GYRO_CONFIG     0x1B
#define MPU6887_REG_ACCEL_CONFIG    0x1C
#define MPU6887_REG_INT_PIN_CFG     0x37
#define MPU6887_REG_INT_ENABLE      0x38
#define MPU6887_REG_ACCEL_XOUT_H    0x3B
#define MPU6887_REG_PWR_MGMT_1      0x6B
#define MPU6887_REG_PWR_MGMT_2      0x6C
#define MPU6887_REG_WHO_AM_I        0x75

#define MPU6887_WHO_AM_I_VALUE      0x19

static void mpu6887_set_slave_addr(uint8_t addr)
{
    i2c0_info.slave_address.device_address = addr;
}

static int32_t mpu6887_write_reg(uint8_t reg, uint8_t data)
{
    uint8_t tx_buf[2];
    tx_buf[0] = reg;
    tx_buf[1] = data;

    return hal_i2c_master_transmit_poll(&i2c0_info, tx_buf, 2, 100);
}

static int32_t mpu6887_read_reg(uint8_t reg, uint8_t *data)
{
    int32_t ret;

    uint8_t tx_buf[1] = {reg};
    ret = hal_i2c_master_transmit_poll(&i2c0_info, tx_buf, 1, 100);
    if(ret != HAL_ERR_NONE) {
        return ret;
    }

    ret = hal_i2c_master_receive_poll(&i2c0_info, data, 1, 100);
    return ret;
}

static int32_t mpu6887_read_regs(uint8_t reg, uint8_t *data, uint8_t len)
{
    int32_t ret;

    uint8_t tx_buf[1] = {reg};
    ret = hal_i2c_master_transmit_poll(&i2c0_info, tx_buf, 1, 100);
    if(ret != HAL_ERR_NONE) {
        return ret;
    }

    ret = hal_i2c_master_receive_poll(&i2c0_info, data, len, 100);
    return ret;
}

int32_t mpu6050_init(void)
{
    uint8_t who = 0;
    int32_t ret;

    mpu6887_set_slave_addr(0x68);

    ret = mpu6887_write_reg(MPU6887_REG_PWR_MGMT_1, 0x80);
    if(ret != HAL_ERR_NONE) return ret;
    hal_sys_basetick_delay_ms(100);

    ret = mpu6887_write_reg(MPU6887_REG_PWR_MGMT_1, 0x01);
    if(ret != HAL_ERR_NONE) return ret;
    hal_sys_basetick_delay_ms(50);

    ret = mpu6887_read_reg(MPU6887_REG_WHO_AM_I, &who);
    if(ret != HAL_ERR_NONE) {
        return ret;
    }
    if(who != MPU6887_WHO_AM_I_VALUE) {
        return -2;
    }

    ret = mpu6887_write_reg(MPU6887_REG_SMPLRT_DIV, 0x01);
    if(ret != HAL_ERR_NONE) return ret;

    ret = mpu6887_write_reg(MPU6887_REG_CONFIG, 0x03);
    if(ret != HAL_ERR_NONE) return ret;

    ret = mpu6887_write_reg(MPU6887_REG_GYRO_CONFIG, 0x18);
    if(ret != HAL_ERR_NONE) return ret;

    ret = mpu6887_write_reg(MPU6887_REG_ACCEL_CONFIG, 0x18);
    if(ret != HAL_ERR_NONE) return ret;

    return HAL_ERR_NONE;
}

int32_t mpu6050_read_6axis(mpu6050_data_t *data)
{
    uint8_t buf[14];
    int32_t ret;

    if(data == NULL) return -1;

    mpu6887_set_slave_addr(0x68);

    ret = mpu6887_read_regs(MPU6887_REG_ACCEL_XOUT_H, buf, 14);
    if(ret != HAL_ERR_NONE) return ret;

    data->accel_x = (int16_t)((buf[0] << 8) | buf[1]);
    data->accel_y = (int16_t)((buf[2] << 8) | buf[3]);
    data->accel_z = (int16_t)((buf[4] << 8) | buf[5]);
    data->temperature = (int16_t)((buf[6] << 8) | buf[7]);
    data->gyro_x = (int16_t)((buf[8] << 8) | buf[9]);
    data->gyro_y = (int16_t)((buf[10] << 8) | buf[11]);
    data->gyro_z = (int16_t)((buf[12] << 8) | buf[13]);

    return HAL_ERR_NONE;
}

int32_t mpu6050_test_i2c(void)
{
    uint8_t who = 0;
    mpu6887_set_slave_addr(0x68);
    return mpu6887_read_reg(MPU6887_REG_WHO_AM_I, &who);
}

uint8_t mpu6050_read_whoami(void)
{
    uint8_t data = 0;
    mpu6887_set_slave_addr(0x68);
    mpu6887_read_reg(MPU6887_REG_WHO_AM_I, &data);
    return data;
}

int32_t mpu6050_read_raw_regs(uint8_t start_reg, uint8_t *data, uint8_t len)
{
    mpu6887_set_slave_addr(0x68);
    return mpu6887_read_regs(start_reg, data, len);
}

int32_t mpu6050_read_whoami_with_addr(uint8_t addr)
{
    uint8_t data = 0;
    mpu6887_set_slave_addr(addr);
    int32_t ret = mpu6887_read_reg(MPU6887_REG_WHO_AM_I, &data);
    if(ret == HAL_ERR_NONE) {
        return data;
    }
    return ret;
}