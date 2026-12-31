idf_component_register(
SRCS "src/bsp.c"
INCLUDE_DIRS "include"
REQUIRES esp_common
PRIV_REQUIRES log esp_hw_support spi_flash esp_psram heap
)
				
				