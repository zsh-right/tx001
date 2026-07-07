#include "gd32f3x0_hal.h"
#include "gd32f3x0_hal_init.h"

#define SCL_PIN    GPIO_PIN_6
#define SDA_PIN    GPIO_PIN_7

#define SCL_H()    hal_gpio_bit_set(GPIOB, SCL_PIN)
#define SCL_L()    hal_gpio_bit_reset(GPIOB, SCL_PIN)
#define SDA_H()    hal_gpio_bit_set(GPIOB, SDA_PIN)
#define SDA_L()    hal_gpio_bit_reset(GPIOB, SDA_PIN)
#define SDA_READ() hal_gpio_input_bit_get(GPIOB, SDA_PIN)

static void i2c_delay(void)
{
    for(int i = 0; i < 10; i++) __NOP();
}

void soft_i2c_init(void)
{
    hal_gpio_init_struct gpio;
    hal_gpio_struct_init(&gpio);
    
    gpio.mode = GPIO_MODE_OUTPUT;
    gpio.pull = GPIO_PULL_UP;
    gpio.ospeed = GPIO_OSPEED_50MHZ;
    hal_gpio_init(GPIOB, SCL_PIN, &gpio);
    
    gpio.mode = GPIO_MODE_OUTPUT;
    hal_gpio_init(GPIOB, SDA_PIN, &gpio);
    
    SCL_H();
    SDA_H();
}

void soft_i2c_start(void)
{
    SDA_H();
    i2c_delay();
    SCL_H();
    i2c_delay();
    SDA_L();
    i2c_delay();
    SCL_L();
    i2c_delay();
}

void soft_i2c_stop(void)
{
    SDA_L();
    i2c_delay();
    SCL_H();
    i2c_delay();
    SDA_H();
    i2c_delay();
}

uint8_t soft_i2c_send_ack(uint8_t ack)
{
    if(ack) {
        SDA_L();
    } else {
        SDA_H();
    }
    i2c_delay();
    SCL_H();
    i2c_delay();
    SCL_L();
    i2c_delay();
    SDA_H();
    return ack;
}

uint8_t soft_i2c_wait_ack(void)
{
    uint8_t timeout = 0;
    
    hal_gpio_init_struct gpio;
    gpio.mode = GPIO_MODE_INPUT;
    gpio.pull = GPIO_PULL_UP;
    hal_gpio_init(GPIOB, SDA_PIN, &gpio);
    
    SDA_H();
    i2c_delay();
    SCL_H();
    i2c_delay();
    
    while(SDA_READ() && timeout < 100) {
        timeout++;
        i2c_delay();
    }
    
    SCL_L();
    i2c_delay();
    
    gpio.mode = GPIO_MODE_OUTPUT;
    hal_gpio_init(GPIOB, SDA_PIN, &gpio);
    
    return (timeout < 100);
}

uint8_t soft_i2c_write_byte(uint8_t data)
{
    uint8_t i;
    
    for(i = 0; i < 8; i++) {
        if(data & 0x80) {
            SDA_H();
        } else {
            SDA_L();
        }
        data <<= 1;
        i2c_delay();
        SCL_H();
        i2c_delay();
        SCL_L();
        i2c_delay();
    }
    
    return soft_i2c_wait_ack();
}

uint8_t soft_i2c_read_byte(uint8_t ack)
{
    uint8_t i, data = 0;
    
    hal_gpio_init_struct gpio;
    gpio.mode = GPIO_MODE_INPUT;
    gpio.pull = GPIO_PULL_UP;
    hal_gpio_init(GPIOB, SDA_PIN, &gpio);
    
    for(i = 0; i < 8; i++) {
        data <<= 1;
        SCL_H();
        i2c_delay();
        if(SDA_READ()) {
            data |= 0x01;
        }
        SCL_L();
        i2c_delay();
    }
    
    gpio.mode = GPIO_MODE_OUTPUT;
    hal_gpio_init(GPIOB, SDA_PIN, &gpio);
    
    soft_i2c_send_ack(ack);
    
    return data;
}

uint8_t soft_i2c_read_reg(uint8_t dev_addr, uint8_t reg_addr)
{
    uint8_t data = 0;
    
    soft_i2c_start();
    if(!soft_i2c_write_byte((dev_addr << 1) | 0)) {
        soft_i2c_stop();
        return 0;
    }
    
    if(!soft_i2c_write_byte(reg_addr)) {
        soft_i2c_stop();
        return 0;
    }
    
    soft_i2c_start();
    if(!soft_i2c_write_byte((dev_addr << 1) | 1)) {
        soft_i2c_stop();
        return 0;
    }
    
    data = soft_i2c_read_byte(0);
    soft_i2c_stop();
    
    return data;
}

uint8_t soft_i2c_write_reg(uint8_t dev_addr, uint8_t reg_addr, uint8_t data)
{
    soft_i2c_start();
    if(!soft_i2c_write_byte((dev_addr << 1) | 0)) {
        soft_i2c_stop();
        return 0;
    }
    
    if(!soft_i2c_write_byte(reg_addr)) {
        soft_i2c_stop();
        return 0;
    }
    
    if(!soft_i2c_write_byte(data)) {
        soft_i2c_stop();
        return 0;
    }
    
    soft_i2c_stop();
    return 1;
}

void soft_i2c_scan(void)
{
    uint8_t found = 0;
    
    for(uint8_t addr = 0x08; addr < 0x78; addr++) {
        soft_i2c_start();
        if(soft_i2c_write_byte((addr << 1) | 0)) {
            found++;
            soft_i2c_stop();
        } else {
            soft_i2c_stop();
        }
    }
}