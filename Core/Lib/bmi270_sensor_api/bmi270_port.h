/**
 * @file    bmi270_port.h
 * @brief   STM32H7 HAL port layer for the Bosch BMI270 SensorAPI.
 *
 * Provides SPI read/write + microsecond-delay callbacks that the Bosch
 * driver invokes through function pointers stored in struct bmi2_dev.
 * Wiring (NUCLEO-H753ZI, SPI1 + soft NSS on PD14) is fixed in the .c file.
 */

#ifndef BMI270_PORT_H
#define BMI270_PORT_H

#include "bmi270.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Populate @p dev with SPI1 callbacks, set intf = SPI, dummy_byte = 1,
 * configure CS = high, and start DWT for microsecond delays. Safe to call
 * once after MX_SPI1_Init() and MX_GPIO_Init() have run.
 *
 * @return BMI2_OK on success, BMI2_E_NULL_PTR if dev == NULL.
 */
int8_t bmi270_port_init(struct bmi2_dev *dev);

#ifdef __cplusplus
}
#endif

#endif /* BMI270_PORT_H */
