/* SPDX-License-Identifier: MIT */

#include <stddef.h>
#include "esp_err.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_panel_st7789.h"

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
