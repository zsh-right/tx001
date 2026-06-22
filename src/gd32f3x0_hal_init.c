/*
    \file  gd32f3x0_hal_init.c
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

#include "gd32f3x0_hal_init.h"

/* External Includes*/
/* user code [External Includes] begin */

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
hal_adc_dev_struct adc_info;
hal_i2c_dev_struct i2c0_info;
hal_spi_dev_struct spi1_info;
hal_timer_dev_struct timer1_info;
hal_timer_dev_struct timer2_info;
hal_usrt_dev_struct usrt1_info;
/* user code [Private Variables] begin */

/* user code [Private Variables] end */

/* Private Function Declaration */
/* user code [Private Function Declaration] begin */

/* user code [Private Function Declaration] end */

/* Extern Variables */
/* user code [Extern Variables] begin */

/* user code [Extern Variables] end */

/*!
    \brief      SYSTEM initialization function
    \param[in]  none
    \param[out] none
    \retval     none
*/
void msd_system_init(void)
{
    /* user code [system_init local 0] begin */

    /* user code [system_init local 0] end */

    hal_rcu_periph_clk_enable(RCU_CFGCMP);
    hal_nvic_irq_priority_group_set(NVIC_PRIGROUP_PRE4_SUB0);
    hal_sys_debug_init(SYS_DEBUG_SERIAL_WIRE);

    hals_rcu_osci_on(RCU_IRC40K);
    while(!(RCU_RSTSCK & RCU_RSTSCK_IRC40KSTB));

    FWDGT_CTL = FWDGT_WRITEACCESS_ENABLE;
    FWDGT_PSC = FWDGT_PSC_DIV256;
    while(FWDGT_STAT & FWDGT_STAT_PUD);
    FWDGT_RLD = 0xFFF;
    while(FWDGT_STAT & FWDGT_STAT_RUD);
    FWDGT_CTL = FWDGT_KEY_RELOAD;

    hal_sys_timesource_init(SYS_TIMEBASE_SOURCE_SYSTICK);
    hal_nvic_set_priority(NonMaskableInt_IRQn, 0, 0);
    hal_nvic_set_priority(SVCall_IRQn, 0, 0);
    hal_nvic_set_priority(PendSV_IRQn, 0, 0);
    hal_nvic_set_priority(SysTick_IRQn, 0, 0);

    /* user code [system_init local 1] begin */

    /* user code [system_init local 1] end */
}

/*!
    \brief      CLOCK initialization function
    \param[in]  none
    \param[out] none
    \retval     none
*/
void msd_clock_init(void)
{
    /* user code [clock_init local 0] begin */

    /* user code [clock_init local 0] end */

    hal_rcu_clk_struct rcu_clk_parameter;
    hal_rcu_osci_struct rcu_osci_parameter;
    hal_rcu_periphclk_struct rcu_periphclk_parameter;

    hal_rcu_struct_init(HAL_RCU_CLK_STRUCT, &rcu_clk_parameter);
    hal_rcu_struct_init(HAL_RCU_OSCI_STRUCT, &rcu_osci_parameter);
    hal_rcu_struct_init(HAL_RCU_PERIPHCLK_STRUCT, &rcu_periphclk_parameter);
    rcu_osci_parameter.irc8m.need_configure = ENABLE;
    rcu_osci_parameter.irc8m.state = RCU_OSC_ON;
    rcu_osci_parameter.irc8m.adjust_value = 0;
    /*If IRC48M is selected as USB clock source, please configure CTC calibration operation*/
    rcu_osci_parameter.irc48m.need_configure = ENABLE;
    rcu_osci_parameter.irc48m.state = RCU_OSC_ON;
    if (HAL_ERR_NONE != hal_rcu_osci_config(&rcu_osci_parameter))
    {
        while (1);
    }
    rcu_clk_parameter.clock_type = RCU_CLKTYPE_SYSCLK | RCU_CLKTYPE_AHBCLK | RCU_CLKTYPE_APB1CLK | RCU_CLKTYPE_APB2CLK;
    rcu_clk_parameter.sysclk_source = RCU_SYSCLK_SRC_IRC8M;
    rcu_clk_parameter.ahbclk_divider = RCU_SYSCLK_AHBDIV1;
    rcu_clk_parameter.apb1clk_divider = RCU_AHBCLK_APB1DIV1;
    rcu_clk_parameter.apb2clk_divider = RCU_AHBCLK_APB2DIV1;
    if (HAL_ERR_NONE != hal_rcu_clock_config(&rcu_clk_parameter))
    {
        while (1);
    }
    rcu_periphclk_parameter.periph_clock_type = RCU_PERIPH_CLKTYPE_ADC;
    rcu_periphclk_parameter.adc_clock_source = RCU_ADCCK_APB2_DIV2;
    if (HAL_ERR_NONE != hal_rcu_periph_clock_config(&rcu_periphclk_parameter))
    {
        while (1);
    }

    /* user code [clock_init local 1] begin */

    /* user code [clock_init local 1] end */
}

/*!
    \brief      GPIO initialization function
    \param[in]  none
    \param[out] none
    \retval     none
*/
void msd_gpio_init(void)
{
    /* user code [gpio_init local 0] begin */

    /* user code [gpio_init local 0] end */

    hal_gpio_init_struct gpio_init_parameter;

    hal_rcu_periph_clk_enable(RCU_GPIOC);
    hal_rcu_periph_clk_enable(RCU_GPIOB);
    hal_rcu_periph_clk_enable(RCU_GPIOA);

    hal_gpio_struct_init(&gpio_init_parameter);
    gpio_init_parameter.mode = GPIO_MODE_AF_PP;
    gpio_init_parameter.pull = GPIO_PULL_NONE;
    gpio_init_parameter.ospeed = GPIO_OSPEED_50MHZ;
    gpio_init_parameter.af = GPIO_AF_0;
    hal_gpio_init(GPIOB, GPIO_PIN_3, &gpio_init_parameter);

    gpio_init_parameter.mode = GPIO_MODE_INPUT;
    gpio_init_parameter.pull = GPIO_PULL_NONE;
    gpio_init_parameter.ospeed = GPIO_OSPEED_50MHZ;
    gpio_init_parameter.af = GPIO_AF_0;
    hal_gpio_init(GPIOB, GPIO_PIN_5, &gpio_init_parameter);

    hal_gpio_bit_reset(GPIOB, GPIO_PIN_4);
    gpio_init_parameter.mode = GPIO_MODE_OUTPUT_PP;
    gpio_init_parameter.pull = GPIO_PULL_NONE;
    gpio_init_parameter.ospeed = GPIO_OSPEED_50MHZ;
    gpio_init_parameter.af = GPIO_AF_0;
    hal_gpio_init(GPIOB, GPIO_PIN_4, &gpio_init_parameter);

    gpio_init_parameter.mode = GPIO_MODE_AF_PP;
    gpio_init_parameter.pull = GPIO_PULL_NONE;
    gpio_init_parameter.ospeed = GPIO_OSPEED_50MHZ;
    gpio_init_parameter.af = GPIO_AF_2;
    hal_gpio_init(GPIOB, GPIO_PIN_9, &gpio_init_parameter);

    gpio_init_parameter.mode = GPIO_MODE_AF_PP;
    gpio_init_parameter.pull = GPIO_PULL_NONE;
    gpio_init_parameter.ospeed = GPIO_OSPEED_50MHZ;
    gpio_init_parameter.af = GPIO_AF_2;
    hal_gpio_init(GPIOB, GPIO_PIN_8, &gpio_init_parameter);

    hal_gpio_bit_reset(GPIOC, GPIO_PIN_13);
    gpio_init_parameter.mode = GPIO_MODE_OUTPUT_PP;
    gpio_init_parameter.pull = GPIO_PULL_NONE;
    gpio_init_parameter.ospeed = GPIO_OSPEED_50MHZ;
    gpio_init_parameter.af = GPIO_AF_0;
    hal_gpio_init(GPIOC, GPIO_PIN_13, &gpio_init_parameter);

    hal_gpio_bit_reset(GPIOC, GPIO_PIN_15);
    gpio_init_parameter.mode = GPIO_MODE_OUTPUT_PP;
    gpio_init_parameter.pull = GPIO_PULL_NONE;
    gpio_init_parameter.ospeed = GPIO_OSPEED_50MHZ;
    gpio_init_parameter.af = GPIO_AF_0;
    hal_gpio_init(GPIOC, GPIO_PIN_15, &gpio_init_parameter);

    hal_gpio_bit_reset(GPIOA, GPIO_PIN_10);
    gpio_init_parameter.mode = GPIO_MODE_OUTPUT_PP;
    gpio_init_parameter.pull = GPIO_PULL_NONE;
    gpio_init_parameter.ospeed = GPIO_OSPEED_50MHZ;
    gpio_init_parameter.af = GPIO_AF_0;
    hal_gpio_init(GPIOA, GPIO_PIN_10, &gpio_init_parameter);

    hal_gpio_bit_reset(GPIOB, GPIO_PIN_12);
    gpio_init_parameter.mode = GPIO_MODE_OUTPUT_PP;
    gpio_init_parameter.pull = GPIO_PULL_NONE;
    gpio_init_parameter.ospeed = GPIO_OSPEED_50MHZ;
    gpio_init_parameter.af = GPIO_AF_0;
    hal_gpio_init(GPIOB, GPIO_PIN_12, &gpio_init_parameter);

    /* user code [gpio_init local 1] begin */

    /* user code [gpio_init local 1] end */
}

/*!
    \brief      GPIO deinitialization function
    \param[in]  none
    \param[out] none
    \retval     none
*/
void msd_gpio_deinit(void)
{
    /* user code [gpio_deinit local 0] begin */

    /* user code [gpio_deinit local 0] end */

    hal_rcu_periph_clk_disable(RCU_GPIOC);
    hal_rcu_periph_clk_disable(RCU_GPIOB);
    hal_rcu_periph_clk_disable(RCU_GPIOA);

    hal_gpio_deinit(GPIOB, GPIO_PIN_3);

    hal_gpio_deinit(GPIOB, GPIO_PIN_5);

    hal_gpio_deinit(GPIOB, GPIO_PIN_4);

    hal_gpio_deinit(GPIOB, GPIO_PIN_9);

    hal_gpio_deinit(GPIOB, GPIO_PIN_8);

    hal_gpio_deinit(GPIOC, GPIO_PIN_13);

    hal_gpio_deinit(GPIOC, GPIO_PIN_15);

    hal_gpio_deinit(GPIOA, GPIO_PIN_10);

    hal_gpio_deinit(GPIOB, GPIO_PIN_12);

    /* user code [gpio_deinit local 1] begin */

    /* user code [gpio_deinit local 1] end */
}

/*!
    \brief      ADC initialization function
    \param[in]  none
    \param[out] none
    \retval     none
*/
void msd_adc_init(void)
{
    /* user code [adc_init local 0] begin */

    /* user code [adc_init local 0] end */
    hal_gpio_init_struct gpio_init_parameter;

    hal_adc_init_struct adc_init_parameter;

    hal_rcu_periph_clk_enable(RCU_ADC);

    hal_gpio_struct_init(&gpio_init_parameter);

    gpio_init_parameter.mode = GPIO_MODE_ANALOG;
    gpio_init_parameter.pull = GPIO_PULL_NONE;
    gpio_init_parameter.ospeed = GPIO_OSPEED_50MHZ;
    gpio_init_parameter.af = GPIO_AF_0;
    hal_gpio_init(GPIOA, GPIO_PIN_0, &gpio_init_parameter);

    hal_adc_struct_init(HAL_ADC_INIT_STRUCT, &adc_init_parameter);
    hal_adc_struct_init(HAL_ADC_DEV_STRUCT, &adc_info);
    adc_init_parameter.data_alignment = ADC_LSB_ALIGNMENT;
    adc_init_parameter.resolution = ADC_RESOLUTION_12B;
    adc_init_parameter.scan_mode = DISABLE;
    adc_init_parameter.hardware_oversampling = DISABLE;
    hal_adc_init(&adc_info, &adc_init_parameter);

    /* user code [adc_init local 1] begin */

    /* user code [adc_init local 1] end */
}

/*!
    \brief      ADC deinitialization function
    \param[in]  none
    \param[out] none
    \retval     none
*/
void msd_adc_deinit(void)
{
    /* user code [adc_deinit local 0] begin */

    /* user code [adc_deinit local 0] end */

    hal_rcu_periph_clk_disable(RCU_ADC);

    hal_gpio_deinit(GPIOA, GPIO_PIN_0);

    hal_adc_deinit(&adc_info);

    /* user code [adc_deinit local 1] begin */

    /* user code [adc_deinit local 1] end */
}

/*!
    \brief      I2C0 initialization function
    \param[in]  none
    \param[out] none
    \retval     none
*/
void msd_i2c0_init(void)
{
    /* user code [i2c0_init local 0] begin */

    /* user code [i2c0_init local 0] end */
    hal_gpio_init_struct gpio_init_parameter;

    hal_i2c_init_struct i2c0_init_parameter;

    hal_rcu_periph_clk_enable(RCU_I2C0);

    hal_gpio_struct_init(&gpio_init_parameter);

    gpio_init_parameter.mode = GPIO_MODE_AF_OD;
    gpio_init_parameter.pull = GPIO_PULL_UP;
    gpio_init_parameter.ospeed = GPIO_OSPEED_50MHZ;
    gpio_init_parameter.af = GPIO_AF_1;
    hal_gpio_init(GPIOB, GPIO_PIN_7, &gpio_init_parameter);

    gpio_init_parameter.mode = GPIO_MODE_AF_OD;
    gpio_init_parameter.pull = GPIO_PULL_UP;
    gpio_init_parameter.ospeed = GPIO_OSPEED_50MHZ;
    gpio_init_parameter.af = GPIO_AF_1;
    hal_gpio_init(GPIOB, GPIO_PIN_6, &gpio_init_parameter);

    hal_i2c_struct_init(HAL_I2C_INIT_STRUCT, &i2c0_init_parameter);
    hal_i2c_struct_init(HAL_I2C_DEV_STRUCT, &i2c0_info);
    i2c0_init_parameter.duty_cycle = I2C_DTCY_2;
    i2c0_init_parameter.address_format = I2C_ADDFORMAT_7BITS;
    i2c0_init_parameter.dual_address = I2C_DUADEN_DISABLE;
    i2c0_init_parameter.own_address1 = 0x00;
    i2c0_init_parameter.own_address2 = 0x00;
    i2c0_init_parameter.general_call = I2C_GCEN_DISABLE;
    i2c0_init_parameter.no_stretch = I2C_SCLSTRETCH_DISABLE;
    i2c0_init_parameter.clock_speed = 100000;
    hal_i2c_init(&i2c0_info, I2C0, &i2c0_init_parameter);

    /* user code [i2c0_init local 1] begin */

    /* user code [i2c0_init local 1] end */
}

/*!
    \brief      I2C0 deinitialization function
    \param[in]  none
    \param[out] none
    \retval     none
*/
void msd_i2c0_deinit(void)
{
    /* user code [i2c0_deinit local 0] begin */

    /* user code [i2c0_deinit local 0] end */

    hal_rcu_periph_clk_disable(RCU_I2C0);

    hal_gpio_deinit(GPIOB, GPIO_PIN_7);

    hal_gpio_deinit(GPIOB, GPIO_PIN_6);

    hal_i2c_deinit(&i2c0_info);

    /* user code [i2c0_deinit local 1] begin */

    /* user code [i2c0_deinit local 1] end */
}

/*!
    \brief      SPI1 initialization function
    \param[in]  none
    \param[out] none
    \retval     none
*/
void msd_spi1_init(void)
{
    /* user code [spi1_init local 0] begin */

    /* user code [spi1_init local 0] end */
    hal_gpio_init_struct gpio_init_parameter;

    hal_spi_init_struct spi1_init_parameter;

    hal_rcu_periph_clk_enable(RCU_SPI1);

    hal_gpio_struct_init(&gpio_init_parameter);

    gpio_init_parameter.mode = GPIO_MODE_AF_PP;
    gpio_init_parameter.pull = GPIO_PULL_NONE;
    gpio_init_parameter.ospeed = GPIO_OSPEED_50MHZ;
    gpio_init_parameter.af = GPIO_AF_0;
    hal_gpio_init(GPIOB, GPIO_PIN_14, &gpio_init_parameter);

    gpio_init_parameter.mode = GPIO_MODE_AF_PP;
    gpio_init_parameter.pull = GPIO_PULL_NONE;
    gpio_init_parameter.ospeed = GPIO_OSPEED_50MHZ;
    gpio_init_parameter.af = GPIO_AF_0;
    hal_gpio_init(GPIOB, GPIO_PIN_13, &gpio_init_parameter);

    gpio_init_parameter.mode = GPIO_MODE_AF_PP;
    gpio_init_parameter.pull = GPIO_PULL_NONE;
    gpio_init_parameter.ospeed = GPIO_OSPEED_50MHZ;
    gpio_init_parameter.af = GPIO_AF_0;
    hal_gpio_init(GPIOB, GPIO_PIN_15, &gpio_init_parameter);

    gpio_init_parameter.mode = GPIO_MODE_AF_PP;
    gpio_init_parameter.pull = GPIO_PULL_NONE;
    gpio_init_parameter.ospeed = GPIO_OSPEED_50MHZ;
    gpio_init_parameter.af = GPIO_AF_6;
    hal_gpio_init(GPIOA, GPIO_PIN_11, &gpio_init_parameter);

    gpio_init_parameter.mode = GPIO_MODE_AF_PP;
    gpio_init_parameter.pull = GPIO_PULL_NONE;
    gpio_init_parameter.ospeed = GPIO_OSPEED_50MHZ;
    gpio_init_parameter.af = GPIO_AF_6;
    hal_gpio_init(GPIOA, GPIO_PIN_12, &gpio_init_parameter);

    hal_spi_struct_init(HAL_SPI_INIT_STRUCT, &spi1_init_parameter);
    hal_spi_struct_init(HAL_SPI_DEV_STRUCT, &spi1_info);
    spi1_init_parameter.prescaler = SPI_PSC_4;
    spi1_init_parameter.clock_polarity_phase = SPI_CK_PL_LOW_PH_1EDGE;
    spi1_init_parameter.device_mode = SPI_MASTER;
    spi1_init_parameter.trans_mode = SPI_TRANSMODE_QUADRECEIVE;
    spi1_init_parameter.nss = SPI_NSS_SOFT;
    hal_spi_init(&spi1_info, SPI1, &spi1_init_parameter);

    /* user code [spi1_init local 1] begin */

    /* user code [spi1_init local 1] end */
}

/*!
    \brief      SPI1 deinitialization function
    \param[in]  none
    \param[out] none
    \retval     none
*/
void msd_spi1_deinit(void)
{
    /* user code [spi1_deinit local 0] begin */

    /* user code [spi1_deinit local 0] end */

    hal_rcu_periph_clk_disable(RCU_SPI1);

    hal_gpio_deinit(GPIOB, GPIO_PIN_14);

    hal_gpio_deinit(GPIOB, GPIO_PIN_13);

    hal_gpio_deinit(GPIOB, GPIO_PIN_15);

    hal_gpio_deinit(GPIOA, GPIO_PIN_11);

    hal_gpio_deinit(GPIOA, GPIO_PIN_12);

    hal_spi_deinit(&spi1_info);

    /* user code [spi1_deinit local 1] begin */

    /* user code [spi1_deinit local 1] end */
}

/*!
    \brief      TIMER1 initialization function
    \param[in]  none
    \param[out] none
    \retval     none
*/
void msd_timer1_init(void)
{
    /* user code [timer1_init local 0] begin */

    /* user code [timer1_init local 0] end */
    hal_gpio_init_struct gpio_init_parameter;

    hal_timer_init_struct timer1_init_parameter;
    hal_timer_clock_source_struct timer1_clock_source_parameter;
    hal_timer_output_compare_struct timer1_output_compare_parameter;

    hal_rcu_periph_clk_enable(RCU_TIMER1);

    hal_gpio_struct_init(&gpio_init_parameter);

    gpio_init_parameter.mode = GPIO_MODE_AF_PP;
    gpio_init_parameter.pull = GPIO_PULL_NONE;
    gpio_init_parameter.ospeed = GPIO_OSPEED_50MHZ;
    gpio_init_parameter.af = GPIO_AF_2;
    hal_gpio_init(GPIOB, GPIO_PIN_11, &gpio_init_parameter);

    hal_timer_struct_init(HAL_TIMER_INIT_STRUCT, &timer1_init_parameter);
    hal_timer_struct_init(HAL_TIMER_DEV_STRUCT, &timer1_info);
    hal_timer_struct_init(HAL_TIMER_CLOCK_SOURCE_STRUCT, &timer1_clock_source_parameter);
    hal_timer_struct_init(HAL_TIMER_OUTPUT_COMPARE_STRUCT, &timer1_output_compare_parameter);
    timer1_init_parameter.prescaler = 0;
    timer1_init_parameter.alignedmode = TIMER_COUNTER_EDGE;
    timer1_init_parameter.counter_direction = TIMER_COUNTER_UP;
    timer1_init_parameter.period = 65535;
    timer1_init_parameter.clock_division = TIMER_CKDIV_DIV1;
    timer1_init_parameter.autoreload_shadow = TIMER_CARL_SHADOW_DISABLE;
    timer1_init_parameter.master_slave_mode = DISABLE;
    timer1_init_parameter.trgo_selection = TIMER_TRI_OUT_SRC_RESET;
    hal_timer_init(&timer1_info, TIMER1, &timer1_init_parameter);
    timer1_clock_source_parameter.clock_source = TIMER_CLOCK_SOURCE_CK_TIMER;
    hal_timer_clock_source_config(&timer1_info, &timer1_clock_source_parameter);
    timer1_output_compare_parameter.compare_mode = TIMER_OC_MODE_TIMING;
    timer1_output_compare_parameter.oc_pulse_value = 0;
    timer1_output_compare_parameter.oc_polarity = TIMER_OC_POLARITY_HIGH;
    timer1_output_compare_parameter.oc_shadow = TIMER_OC_SHADOW_DISABLE;
    hal_timer_output_compare_config(&timer1_info, TIMER_CH_3, &timer1_output_compare_parameter);

    /* user code [timer1_init local 1] begin */

    /* user code [timer1_init local 1] end */
}

/*!
    \brief      TIMER1 deinitialization function
    \param[in]  none
    \param[out] none
    \retval     none
*/
void msd_timer1_deinit(void)
{
    /* user code [timer1_deinit local 0] begin */

    /* user code [timer1_deinit local 0] end */

    hal_rcu_periph_clk_disable(RCU_TIMER1);

    hal_gpio_deinit(GPIOB, GPIO_PIN_11);

    hal_timer_deinit(&timer1_info);

    /* user code [timer1_deinit local 1] begin */

    /* user code [timer1_deinit local 1] end */
}

/*!
    \brief      TIMER2 initialization function
    \param[in]  none
    \param[out] none
    \retval     none
*/
void msd_timer2_init(void)
{
    /* user code [timer2_init local 0] begin */

    /* user code [timer2_init local 0] end */
    hal_gpio_init_struct gpio_init_parameter;

    hal_timer_init_struct timer2_init_parameter;
    hal_timer_clock_source_struct timer2_clock_source_parameter;
    hal_timer_output_compare_struct timer2_output_compare_parameter;

    hal_rcu_periph_clk_enable(RCU_TIMER2);

    hal_gpio_struct_init(&gpio_init_parameter);

    gpio_init_parameter.mode = GPIO_MODE_AF_PP;
    gpio_init_parameter.pull = GPIO_PULL_NONE;
    gpio_init_parameter.ospeed = GPIO_OSPEED_50MHZ;
    gpio_init_parameter.af = GPIO_AF_1;
    hal_gpio_init(GPIOA, GPIO_PIN_6, &gpio_init_parameter);

    gpio_init_parameter.mode = GPIO_MODE_AF_PP;
    gpio_init_parameter.pull = GPIO_PULL_NONE;
    gpio_init_parameter.ospeed = GPIO_OSPEED_50MHZ;
    gpio_init_parameter.af = GPIO_AF_1;
    hal_gpio_init(GPIOA, GPIO_PIN_7, &gpio_init_parameter);

    gpio_init_parameter.mode = GPIO_MODE_AF_PP;
    gpio_init_parameter.pull = GPIO_PULL_NONE;
    gpio_init_parameter.ospeed = GPIO_OSPEED_50MHZ;
    gpio_init_parameter.af = GPIO_AF_1;
    hal_gpio_init(GPIOB, GPIO_PIN_1, &gpio_init_parameter);

    gpio_init_parameter.mode = GPIO_MODE_AF_PP;
    gpio_init_parameter.pull = GPIO_PULL_NONE;
    gpio_init_parameter.ospeed = GPIO_OSPEED_50MHZ;
    gpio_init_parameter.af = GPIO_AF_1;
    hal_gpio_init(GPIOB, GPIO_PIN_0, &gpio_init_parameter);

    hal_timer_struct_init(HAL_TIMER_INIT_STRUCT, &timer2_init_parameter);
    hal_timer_struct_init(HAL_TIMER_DEV_STRUCT, &timer2_info);
    hal_timer_struct_init(HAL_TIMER_CLOCK_SOURCE_STRUCT, &timer2_clock_source_parameter);
    hal_timer_struct_init(HAL_TIMER_OUTPUT_COMPARE_STRUCT, &timer2_output_compare_parameter);
    timer2_init_parameter.prescaler = 0;
    timer2_init_parameter.alignedmode = TIMER_COUNTER_EDGE;
    timer2_init_parameter.counter_direction = TIMER_COUNTER_UP;
    timer2_init_parameter.period = 65535;
    timer2_init_parameter.clock_division = TIMER_CKDIV_DIV1;
    timer2_init_parameter.autoreload_shadow = TIMER_CARL_SHADOW_DISABLE;
    timer2_init_parameter.master_slave_mode = DISABLE;
    timer2_init_parameter.trgo_selection = TIMER_TRI_OUT_SRC_RESET;
    hal_timer_init(&timer2_info, TIMER2, &timer2_init_parameter);
    timer2_clock_source_parameter.clock_source = TIMER_CLOCK_SOURCE_CK_TIMER;
    hal_timer_clock_source_config(&timer2_info, &timer2_clock_source_parameter);
    timer2_output_compare_parameter.compare_mode = TIMER_OC_MODE_TIMING;
    timer2_output_compare_parameter.oc_pulse_value = 0;
    timer2_output_compare_parameter.oc_polarity = TIMER_OC_POLARITY_HIGH;
    timer2_output_compare_parameter.oc_shadow = TIMER_OC_SHADOW_DISABLE;
    hal_timer_output_compare_config(&timer2_info, TIMER_CH_0, &timer2_output_compare_parameter);
    timer2_output_compare_parameter.compare_mode = TIMER_OC_MODE_TIMING;
    timer2_output_compare_parameter.oc_pulse_value = 0;
    timer2_output_compare_parameter.oc_polarity = TIMER_OC_POLARITY_HIGH;
    timer2_output_compare_parameter.oc_shadow = TIMER_OC_SHADOW_DISABLE;
    hal_timer_output_compare_config(&timer2_info, TIMER_CH_1, &timer2_output_compare_parameter);
    timer2_output_compare_parameter.compare_mode = TIMER_OC_MODE_TIMING;
    timer2_output_compare_parameter.oc_pulse_value = 0;
    timer2_output_compare_parameter.oc_polarity = TIMER_OC_POLARITY_HIGH;
    timer2_output_compare_parameter.oc_shadow = TIMER_OC_SHADOW_DISABLE;
    hal_timer_output_compare_config(&timer2_info, TIMER_CH_2, &timer2_output_compare_parameter);
    timer2_output_compare_parameter.compare_mode = TIMER_OC_MODE_TIMING;
    timer2_output_compare_parameter.oc_pulse_value = 0;
    timer2_output_compare_parameter.oc_polarity = TIMER_OC_POLARITY_HIGH;
    timer2_output_compare_parameter.oc_shadow = TIMER_OC_SHADOW_DISABLE;
    hal_timer_output_compare_config(&timer2_info, TIMER_CH_3, &timer2_output_compare_parameter);

    /* user code [timer2_init local 1] begin */

    /* user code [timer2_init local 1] end */
}

/*!
    \brief      TIMER2 deinitialization function
    \param[in]  none
    \param[out] none
    \retval     none
*/
void msd_timer2_deinit(void)
{
    /* user code [timer2_deinit local 0] begin */

    /* user code [timer2_deinit local 0] end */

    hal_rcu_periph_clk_disable(RCU_TIMER2);

    hal_gpio_deinit(GPIOA, GPIO_PIN_6);

    hal_gpio_deinit(GPIOA, GPIO_PIN_7);

    hal_gpio_deinit(GPIOB, GPIO_PIN_1);

    hal_gpio_deinit(GPIOB, GPIO_PIN_0);

    hal_timer_deinit(&timer2_info);

    /* user code [timer2_deinit local 1] begin */

    /* user code [timer2_deinit local 1] end */
}

/*!
    \brief      USART1 initialization function
    \param[in]  none
    \param[out] none
    \retval     none
*/
void msd_usart1_init(void)
{
    /* user code [usart1_init local 0] begin */

    /* user code [usart1_init local 0] end */
    hal_gpio_init_struct gpio_init_parameter;

    hal_usrt_init_struct usrt1_init_parameter;

    hal_rcu_periph_clk_enable(RCU_USART1);

    hal_gpio_struct_init(&gpio_init_parameter);

    gpio_init_parameter.mode = GPIO_MODE_AF_PP;
    gpio_init_parameter.pull = GPIO_PULL_NONE;
    gpio_init_parameter.ospeed = GPIO_OSPEED_50MHZ;
    gpio_init_parameter.af = GPIO_AF_1;
    hal_gpio_init(GPIOA, GPIO_PIN_2, &gpio_init_parameter);

    gpio_init_parameter.mode = GPIO_MODE_AF_PP;
    gpio_init_parameter.pull = GPIO_PULL_NONE;
    gpio_init_parameter.ospeed = GPIO_OSPEED_50MHZ;
    gpio_init_parameter.af = GPIO_AF_1;
    hal_gpio_init(GPIOA, GPIO_PIN_4, &gpio_init_parameter);

    gpio_init_parameter.mode = GPIO_MODE_AF_PP;
    gpio_init_parameter.pull = GPIO_PULL_NONE;
    gpio_init_parameter.ospeed = GPIO_OSPEED_50MHZ;
    gpio_init_parameter.af = GPIO_AF_1;
    hal_gpio_init(GPIOA, GPIO_PIN_3, &gpio_init_parameter);

    hal_usrt_struct_init(HAL_USRT_INIT_STRUCT, &usrt1_init_parameter);
    hal_usrt_struct_init(HAL_USRT_DEV_STRUCT, &usrt1_info);
    usrt1_init_parameter.baudrate = 115200;
    usrt1_init_parameter.parity = USRT_PARITY_NONE;
    usrt1_init_parameter.word_length = USRT_WORD_LENGTH_8BIT;
    usrt1_init_parameter.stop_bit = USRT_STOP_BIT_1;
    usrt1_init_parameter.direction = USRT_DIRECTION_RX_TX;
    usrt1_init_parameter.rx_fifo_en = DISABLE;
    usrt1_init_parameter.clock_polarity = USRT_CLOCK_POLARITY_LOW;
    usrt1_init_parameter.clock_phase = USRT_CLOCK_PHASE_1CK;
    usrt1_init_parameter.clock_length_lastbit = USRT_LAST_BIT_NOT_OUTPUT;
    hal_usrt_init(&usrt1_info, USART1, &usrt1_init_parameter);

    /* user code [usart1_init local 1] begin */

    /* user code [usart1_init local 1] end */
}

/*!
    \brief      USART1 deinitialization function
    \param[in]  none
    \param[out] none
    \retval     none
*/
void msd_usart1_deinit(void)
{
    /* user code [usart1_deinit local 0] begin */

    /* user code [usart1_deinit local 0] end */

    hal_rcu_periph_clk_disable(RCU_USART1);

    hal_gpio_deinit(GPIOA, GPIO_PIN_2);

    hal_gpio_deinit(GPIOA, GPIO_PIN_4);

    hal_gpio_deinit(GPIOA, GPIO_PIN_3);

    hal_usrt_deinit(&usrt1_info);

    /* user code [usart1_deinit local 1] begin */

    /* user code [usart1_deinit local 1] end */
}

/* user code [Public Functions Implementations] begin */

/* user code [Public Functions Implementations] end */

/* user code [Private Functions Implementations] begin */

/* user code [Private Functions Implementations] end */
