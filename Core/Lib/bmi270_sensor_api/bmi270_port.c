/**
 * @file    bmi270_port.c
 * @brief   STM32H7 HAL port layer for the Bosch BMI270 SensorAPI — I2C1 variant.
 *
 * Bus     : I2C1 (PB8 SCL / PB9 SDA), 100 kHz standard mode
 * Address : 0x69 (7-bit) — 6DOF IMU 12 Click, COMM SEL = I2C, SDO pulled high
 * Delay_us: Cortex-M7 DWT cycle counter
 */

#include "bmi270_port.h"
#include "main.h"
#include <stddef.h>

extern I2C_HandleTypeDef hi2c1;

/* BMI270 7-bit address when SDO = GND (COMM SEL in I2C position on 6DOF IMU 12 Click) */
#define BMI270_I2C_ADDR_7BIT    (0x68U)

/* HAL I2C functions take the address left-shifted by 1 (8-bit format) */
#define BMI270_I2C_ADDR_HAL     (BMI270_I2C_ADDR_7BIT << 1U)

#define BMI270_I2C_TIMEOUT_MS   (100U)

static uint8_t bmi270_dev_addr = BMI270_I2C_ADDR_HAL;

/* --- DWT-based microsecond delay ----------------------------------------- */
static void dwt_init(void)
{
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CYCCNT       = 0U;
    DWT->CTRL        |= DWT_CTRL_CYCCNTENA_Msk;
}

static void bmi270_delay_us(uint32_t period_us, void *intf_ptr)
{
    (void)intf_ptr;
    const uint32_t start  = DWT->CYCCNT;
    const uint32_t cycles = period_us * (HAL_RCC_GetSysClockFreq() / 1000000U);
    while ((DWT->CYCCNT - start) < cycles) { /* spin */ }
}

/* --- I2C callbacks --------------------------------------------------------
 * The Bosch driver passes reg_addr without the 0x80 SPI read-mask for I2C.
 * dummy_byte = 0 for I2C so the driver requests exactly len bytes.
 * HAL_I2C_Mem_Read/Write handle the I2C register-address sub-addressing
 * internally, so we just pass reg_addr directly.
 */
static BMI2_INTF_RETURN_TYPE bmi270_i2c_read(uint8_t reg_addr, uint8_t *reg_data,
                                             uint32_t len, void *intf_ptr)
{
    uint8_t addr = *(uint8_t *)intf_ptr;
    HAL_StatusTypeDef s = HAL_I2C_Mem_Read(&hi2c1, addr, reg_addr,
                                            I2C_MEMADD_SIZE_8BIT,
                                            reg_data, (uint16_t)len,
                                            BMI270_I2C_TIMEOUT_MS);
    return (s == HAL_OK) ? BMI2_INTF_RET_SUCCESS : (BMI2_INTF_RETURN_TYPE)-1;
}

static BMI2_INTF_RETURN_TYPE bmi270_i2c_write(uint8_t reg_addr, const uint8_t *reg_data,
                                              uint32_t len, void *intf_ptr)
{
    uint8_t addr = *(uint8_t *)intf_ptr;
    HAL_StatusTypeDef s = HAL_I2C_Mem_Write(&hi2c1, addr, reg_addr,
                                             I2C_MEMADD_SIZE_8BIT,
                                             (uint8_t *)reg_data, (uint16_t)len,
                                             BMI270_I2C_TIMEOUT_MS);
    return (s == HAL_OK) ? BMI2_INTF_RET_SUCCESS : (BMI2_INTF_RETURN_TYPE)-1;
}

int8_t bmi270_port_init(struct bmi2_dev *dev)
{
    if (dev == NULL)
    {
        return BMI2_E_NULL_PTR;
    }

    dwt_init();

    dev->intf            = BMI2_I2C_INTF;
    dev->read            = bmi270_i2c_read;
    dev->write           = bmi270_i2c_write;
    dev->delay_us        = bmi270_delay_us;
    dev->intf_ptr        = &bmi270_dev_addr;
    dev->read_write_len  = 128U;
    dev->config_file_ptr = NULL;

    /* For I2C there is no dummy byte; bmi270_init() will set this too,
     * but pre-set it so bmi2_get_regs() works for a Phase-1 read before init. */
    dev->dummy_byte = 0U;

    return BMI2_OK;
}
