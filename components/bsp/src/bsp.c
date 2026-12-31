
/*
 * bsp.c
 *
 *  Created on: 30-Dec-2026
 *      Author: DELL
 */

#include "bsp.h"
#include "esp_chip_info.h"
#include "esp_log.h"
#include "esp_flash.h"
#include <inttypes.h>
#include "esp_psram.h"
#include "esp_heap_caps.h"


#define BSP_INJECT_INIT_FAILURE 0
#define BSP_INJECT_PSRAM_CORRUPTION  1

static const char *TAG = "BSP";

static bool s_initialized = false;

/* Private hardware initialization function */
static esp_err_t bsp_hw_init(void) {
#if BSP_INJECT_INIT_FAILURE

	ESP_LOGW(TAG, "Injecting BSP initialization failure");

	return ESP_FAIL;

#else

	/* Actual hardware initialization will be added later */

	return ESP_OK;

#endif
}

/* Public BSP initialization function */
esp_err_t bsp_init(void) {
	if (s_initialized) {
		ESP_LOGW(TAG, "BSP already initialized");

		return ESP_OK;
	}

	ESP_LOGI(TAG, "Initializing BSP");

	esp_err_t ret = bsp_hw_init();

	if (ret != ESP_OK) {
		ESP_LOGE(TAG, "Hardware initialization failed: %s",
				 esp_err_to_name(ret));

		return ret;
	}

	s_initialized = true;

	ESP_LOGI(TAG, "BSP initialization complete");

	return ESP_OK;
}

bool bsp_is_initialized(void) { return s_initialized; }

void bsp_print_chip_info(void) {

	//// Structure declaration

	esp_chip_info_t chip_info;

	esp_chip_info(&chip_info);
	ESP_LOGI(TAG, "-------Chip Information----");

	ESP_LOGI(TAG, "Chip model ID: %d", (int)chip_info.model);

	ESP_LOGI(TAG, "CPU cores: %d", (int)chip_info.cores);

	ESP_LOGI(TAG, "Silcon revision:  v%d.%d", chip_info.revision / 100,
			 chip_info.revision % 100);

	ESP_LOGI(TAG, "Wi-Fi support: %s",
			 (chip_info.features & CHIP_FEATURE_WIFI_BGN) ? "Yes" : "No");

	ESP_LOGI(TAG, "Bluetooth LE Support:%s",
			 (chip_info.features & CHIP_FEATURE_BLE) ? "YES " : "NO");

	ESP_LOGI(TAG, ".........");
}
/* Print flash memory information */


void bsp_print_flash_info(void)
{
    uint32_t physical_size = 0;
    uint32_t configured_size = 0;
    esp_err_t ret;

    ESP_LOGI(TAG, "--------- Flash Information ---------");

    ret = esp_flash_get_physical_size(NULL, &physical_size);

    if (ret == ESP_OK)
    {
        ESP_LOGI(TAG, "Physical flash: %" PRIu32 " MB",
                 physical_size / (1024U * 1024U));
    }
    else
    {
        ESP_LOGE(TAG, "Physical flash detection failed: %s",
                 esp_err_to_name(ret));
    }

    ret = esp_flash_get_size(NULL, &configured_size);

    if (ret == ESP_OK)
    {
        ESP_LOGI(TAG, "Configured flash: %" PRIu32 " MB",
                 configured_size / (1024U * 1024U));
    }
    else
    {
        ESP_LOGE(TAG, "Configured flash detection failed: %s",
                 esp_err_to_name(ret));
    }

    ESP_LOGI(TAG, "-------------------------------------");
}



void bsp_print_psram_info(void)
{
    ESP_LOGI(TAG, "----- PSRAM Information -----");

    if (!esp_psram_is_initialized())
    {
        ESP_LOGE(TAG, "PSRAM is not initialized");
        return;
    }

    size_t psram_size = esp_psram_get_size();

    ESP_LOGI(TAG, "PSRAM initialized successfully");

    ESP_LOGI(TAG, "PSRAM size: %zu bytes",
             psram_size);

    ESP_LOGI(TAG, "PSRAM capacity: %zu MiB",
             psram_size / (1024U * 1024U));
			 
			 
			 
			 /* PSRAM heap memory statistics */
			    const uint32_t caps = MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT;

			    size_t total_heap = heap_caps_get_total_size(caps);
			    size_t free_heap = heap_caps_get_free_size(caps);
			    size_t used_heap = total_heap - free_heap;
			    size_t largest_block = heap_caps_get_largest_free_block(caps);
			    size_t minimum_free = heap_caps_get_minimum_free_size(caps);

			    ESP_LOGI(TAG, "----- PSRAM Heap Information -----");

			    ESP_LOGI(TAG, "Total PSRAM heap: %zu bytes",
			             total_heap);

			    ESP_LOGI(TAG, "Free PSRAM heap: %zu bytes",
			             free_heap);

			    ESP_LOGI(TAG, "Used PSRAM heap: %zu bytes",
			             used_heap);

			    ESP_LOGI(TAG, "Largest free block: %zu bytes",
			             largest_block);

			    ESP_LOGI(TAG, "Minimum free heap: %zu bytes",
			             minimum_free);

    ESP_LOGI(TAG, "-----------------------------");
}


esp_err_t bsp_test_psram(void)
{
    ESP_LOGI(TAG, "----- PSRAM Integrity Test -----");

    if (!esp_psram_is_initialized())
    {
        ESP_LOGE(TAG, "PSRAM is not initialized");
        return ESP_ERR_INVALID_STATE;
    }

    const size_t test_size = 1024U;

    const uint32_t caps = MALLOC_CAP_SPIRAM |
                          MALLOC_CAP_8BIT;

    /* Measure heap before allocation */
    size_t free_before = heap_caps_get_free_size(caps);

    /* Allocate PSRAM buffer */
    uint8_t *buffer = heap_caps_malloc(test_size, caps);

    if (buffer == NULL)
    {
        ESP_LOGE(TAG, "PSRAM allocation failed");
        return ESP_ERR_NO_MEM;
    }

    /* Measure heap after allocation */
    size_t free_after_alloc = heap_caps_get_free_size(caps);

    ESP_LOGI(TAG, "Free heap before allocation: %zu bytes",
             free_before);

    ESP_LOGI(TAG, "Free heap after allocation: %zu bytes",
             free_after_alloc);

    ESP_LOGI(TAG, "Allocated %zu bytes successfully",
             test_size);

    ESP_LOGI(TAG, "Buffer address: %p",
             (void *)buffer);

    volatile uint8_t *test_buffer = buffer;

    const uint8_t patterns[] = {0xAA, 0x55};

    const size_t pattern_count =
        sizeof(patterns) / sizeof(patterns[0]);

    esp_err_t result = ESP_OK;

    for (size_t p = 0; p < pattern_count; p++)
    {
        uint8_t pattern = patterns[p];

        /* Write test pattern */
        for (size_t i = 0; i < test_size; i++)
        {
            test_buffer[i] = pattern;
        }

		#if BSP_INJECT_PSRAM_CORRUPTION

		    if (p == 0U)
		    {
		        const size_t fault_index = 128U;

		        test_buffer[fault_index] ^= 0x01U;

		        ESP_LOGW(TAG,
		                 "Injecting PSRAM corruption at byte %zu",
		                 fault_index);
		    }

		#endif
        /* Verify test pattern */
        for (size_t i = 0; i < test_size; i++)
        {
            uint8_t actual = test_buffer[i];

            if (actual != pattern)
            {
                ESP_LOGE(TAG,
                         "Mismatch at byte %zu: "
                         "Expected 0x%02X, Actual 0x%02X",
                         i,
                         (unsigned int)pattern,
                         (unsigned int)actual);

                result = ESP_FAIL;
                break;
            }
        }

        if (result != ESP_OK)
        {
            break;
        }

        ESP_LOGI(TAG, "Pattern 0x%02X: PASS",
                 (unsigned int)pattern);
    }

    /* Release allocated memory */
    heap_caps_free(buffer);

    buffer = NULL;
    test_buffer = NULL;

    /* Measure heap after release */
    size_t free_after_release = heap_caps_get_free_size(caps);

    ESP_LOGI(TAG, "PSRAM buffer released");

    ESP_LOGI(TAG, "Free heap after release: %zu bytes",
             free_after_release);

    /* Verify heap recovery */
    if (free_after_release != free_before)
    {
        ESP_LOGE(TAG, "PSRAM heap recovery mismatch");

        ESP_LOGE(TAG, "Expected: %zu bytes, Actual: %zu bytes",
                 free_before, free_after_release);

        result = ESP_FAIL;
    }
    else
    {
        ESP_LOGI(TAG, "PSRAM heap recovery: PASS");
    }

    /* Report final test result */
    if (result == ESP_OK)
    {
        ESP_LOGI(TAG, "PSRAM integrity test passed");
    }
    else
    {
        ESP_LOGE(TAG, "PSRAM integrity test failed");
    }

    return result;
}