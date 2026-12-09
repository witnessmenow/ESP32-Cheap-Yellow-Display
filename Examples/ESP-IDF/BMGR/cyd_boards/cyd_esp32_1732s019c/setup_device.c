/* SPDX-License-Identifier: MIT */

#include <stddef.h>
#include <stdint.h>
#include "esp_err.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_panel_st7789.h"
#if __has_include(<esp_lcd_touch_gt911.h>)
#include "esp_lcd_touch_gt911.h"
#include "esp_board_device.h"
#endif

__attribute__((weak)) esp_err_t lcd_panel_factory_entry_t(esp_lcd_panel_io_handle_t io,
                                                         const esp_lcd_panel_dev_config_t *config,
                                                         esp_lcd_panel_handle_t *panel)
{
    esp_err_t ret = esp_lcd_new_panel_st7789(io, config, panel);
    if (ret != ESP_OK) {
        return ret;
    }

    // The 170-pixel active area starts at column 35 in the ST7789 RAM.
    ret = esp_lcd_panel_set_gap(*panel, 35, 0);
    if (ret != ESP_OK) {
        ESP_ERROR_CHECK_WITHOUT_ABORT(esp_lcd_panel_del(*panel));
        *panel = NULL;
    }
    return ret;
}

#if __has_include(<esp_lcd_touch_gt911.h>)
__attribute__((weak)) esp_err_t lcd_touch_factory_entry_t(esp_lcd_panel_io_handle_t io,
                                                         const esp_lcd_touch_config_t *config,
                                                         esp_lcd_touch_handle_t *touch)
{
    esp_lcd_touch_io_gt911_config_t gt911_config = {
        .dev_addr = ESP_LCD_TOUCH_IO_I2C_GT911_ADDRESS,
    };
    uint16_t touch_addr;
    if (esp_board_device_get_i2c_effective_addr("lcd_touch", &touch_addr) == ESP_OK) {
        gt911_config.dev_addr = touch_addr >> 1;
    }

    // Strap the same address that BMGR used to configure the I2C panel IO.
    esp_lcd_touch_config_t touch_config = *config;
    touch_config.driver_data = &gt911_config;
    esp_err_t ret = esp_lcd_touch_new_i2c_gt911(io, &touch_config, touch);
    if (ret == ESP_OK) {
        // The driver copies the config and uses the address only during reset.
        (*touch)->config.driver_data = NULL;
    }
    return ret;
}
#endif
