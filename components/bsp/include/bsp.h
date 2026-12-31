/*
 * bsp.h
 *
 *  Created on: 30-Dec-2026
 *      Author: DELL
 */

#ifndef COMPONENTS_BSP_INCLUDE_BSP_H_
#define COMPONENTS_BSP_INCLUDE_BSP_H_

#include <stdbool.h>
#include "esp_err.h"

esp_err_t bsp_init(void);

bool bsp_is_initialized(void);

void bsp_print_chip_info(void);

void bsp_print_flash_info(void);

void bsp_print_psram_info(void);
esp_err_t bsp_test_psram(void);




#endif /* COMPONENTS_BSP_INCLUDE_BSP_H_ */
