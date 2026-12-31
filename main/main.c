/*
 * SPDX-FileCopyrightText: 2010-2022 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: CC0-1.0
 */


#include "bsp.h"
#include "esp_log.h"


static const char *TAG = "APP";
void app_main(void)
{
    ESP_LOGI(TAG, "Multi-MCU Test Platform");

    esp_err_t ret = bsp_init();


	if (ret != ESP_OK)
	{
	    ESP_LOGE(TAG, "BSP initialization failed: %s",
	             esp_err_to_name(ret));

	    /* Verify BSP state after initialization failure */

	    if (!bsp_is_initialized())
	    {
	        ESP_LOGI(TAG, "TEST PASS: BSP failure state");
	    }
	    else
	    {
	        ESP_LOGE(TAG, "TEST FAIL: BSP failure state");
	    }

	    return;
	}


	if (bsp_is_initialized())
	{
	    ESP_LOGI(TAG, "BSP is ready");

	    bsp_print_chip_info();
	    bsp_print_flash_info();
	    bsp_print_psram_info();

	    /* Execute PSRAM integrity test */
	    ESP_LOGI(TAG, "TEST: PSRAM integrity");

	    ret = bsp_test_psram();

	    if (ret == ESP_OK)
	    {
	        ESP_LOGI(TAG, "TEST PASS: PSRAM integrity");
	    }
	    else
	    {
	        ESP_LOGE(TAG, "TEST FAIL: PSRAM integrity: %s",
	                 esp_err_to_name(ret));
	    }
	}
    else
    {
        ESP_LOGE(TAG, "Invalid BSP state");
    }

    /* Test repeated BSP initialization */

    ESP_LOGI(TAG, "TEST: Repeated BSP initialization");

    ret = bsp_init();

    if ((ret == ESP_OK) && bsp_is_initialized())
    {
        ESP_LOGI(TAG, "TEST PASS: BSP idempotency");
    }
    else
    {
        ESP_LOGE(TAG, "TEST FAIL: BSP idempotency");
    }
}
