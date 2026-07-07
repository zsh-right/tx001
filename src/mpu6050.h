/*
    \file  mpu6050.h
    \brief MPU6050 driver header
*/

#ifndef MPU6050_H
#define MPU6050_H

#include <stdint.h>

typedef struct {
    int16_t accel_x;
    int16_t accel_y;
    int16_t accel_z;
    int16_t temperature;
    int16_t gyro_x;
    int16_t gyro_y;
    int16_t gyro_z;
} mpu6050_data_t;

/* initialize MPU6050 device */
int32_t mpu6050_init(void);

/* read 6-axis data (accelerometer + gyroscope) */
int32_t mpu6050_read_6axis(mpu6050_data_t *data);

/* simple I2C test: try to read from address 0x68 */
int32_t mpu6050_test_i2c(void);

/* read WHO_AM_I register and return its value */
uint8_t mpu6050_read_whoami(void);

/* read raw registers from start_reg */
int32_t mpu6050_read_raw_regs(uint8_t start_reg, uint8_t *data, uint8_t len);

/* read WHO_AM_I with specified slave address */
int32_t mpu6050_read_whoami_with_addr(uint8_t addr);

#endif /* MPU6050_H */
