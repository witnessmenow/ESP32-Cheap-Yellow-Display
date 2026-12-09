/* SPDX-License-Identifier: MIT */

#include <stddef.h>
#include "driver/gpio.h"
#include "esp_check.h"
#include "esp_lcd_panel_dev.h"
#include "esp_lcd_panel_io.h"
#include "esp_board_device.h"
#include "esp_board_entry.h"
#include "periph_spi.h"

#if __has_include(<esp_lcd_panel_st7789.h>)
#include "esp_lcd_panel_st7789.h"

__attribute__((weak)) esp_err_t lcd_panel_factory_entry_t(esp_lcd_panel_io_handle_t io,
                                                        const esp_lcd_panel_dev_config_t *config,
                                                        esp_lcd_panel_handle_t *panel)
{
    return esp_lcd_new_panel_st7789(io, config, panel);
}
#endif

#if __has_include(<esp_lcd_touch_xpt2046.h>) && __has_include(<gen_board_device_custom.h>)
#include "esp_lcd_touch_xpt2046.h"
#include "gen_board_device_custom.h"

static const char *TAG = "cyd_touch";

static int xpt2046_touch_init(void *config, int config_size, void **device_handle)
{
    if (config == NULL || config_size != sizeof(dev_custom_lcd_touch_config_t) || device_handle == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    const dev_custom_lcd_touch_config_t *cfg = config;
    void *spi_handle;
    ESP_RETURN_ON_ERROR(esp_board_periph_ref_handle(cfg->peripheral_name, &spi_handle), TAG, "Acquire touch SPI bus");
    const periph_spi_handle_t *spi = spi_handle;
    const esp_lcd_panel_io_spi_config_t io_config = ESP_LCD_TOUCH_IO_SPI_XPT2046_CONFIG(cfg->cs_gpio_num);
    const esp_lcd_touch_config_t touch_config = {
        .x_max = cfg->x_max,
        .y_max = cfg->y_max,
        .rst_gpio_num = GPIO_NUM_NC,
        .int_gpio_num = cfg->irq_gpio_num,
        .flags = {
            .mirror_x = cfg->mirror_x,
        },
    };

    esp_lcd_panel_io_handle_t io = NULL;
    esp_lcd_touch_handle_t touch = NULL;
    esp_err_t ret = esp_lcd_new_panel_io_spi(spi->spi_port, &io_config, &io);
    if (ret == ESP_OK) {
        ret = esp_lcd_touch_new_spi_xpt2046(io, &touch_config, &touch);
    }
    if (ret != ESP_OK) {
        if (io != NULL) {
            ESP_ERROR_CHECK_WITHOUT_ABORT(esp_lcd_panel_io_del(io));
        }
        ESP_ERROR_CHECK_WITHOUT_ABORT(esp_board_periph_unref_handle(cfg->peripheral_name));
        return ret;
    }

    *device_handle = touch;
    return ESP_OK;
}

static int xpt2046_touch_deinit(void *device_handle)
{
    esp_lcd_touch_handle_t touch = device_handle;
    void *config;
    ESP_RETURN_ON_ERROR(esp_board_device_get_config_by_handle(touch, &config), TAG, "Get touch configuration");
    const dev_custom_lcd_touch_config_t *cfg = config;

    // XPT2046 deletion resets PENIRQ and frees its state without using the SPI IO.
    // Keep the touch handle valid while releasing IO and the bus so teardown can be retried.
    if (touch->io != NULL) {
        ESP_RETURN_ON_ERROR(esp_lcd_panel_io_del(touch->io), TAG, "Delete touch panel IO");
        touch->io = NULL;
    }
    ESP_RETURN_ON_ERROR(esp_board_periph_unref_handle(cfg->peripheral_name), TAG, "Release touch SPI bus");
    return esp_lcd_touch_del(touch);
}

CUSTOM_DEVICE_IMPLEMENT(lcd_touch, xpt2046_touch_init, xpt2046_touch_deinit);
#endif
