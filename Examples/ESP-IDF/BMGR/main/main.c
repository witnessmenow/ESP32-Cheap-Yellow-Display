/* SPDX-License-Identifier: MIT */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "sdkconfig.h"
#if CONFIG_ESP_BOARD_DEV_GPIO_CTRL_SUPPORT
#include "driver/gpio.h"
#endif
#include "driver/ledc.h"
#include "esp_err.h"
#include "esp_heap_caps.h"
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_ops.h"
#include "esp_log.h"
#include "dev_display_lcd.h"
#if CONFIG_ESP_BOARD_DEV_GPIO_CTRL_SUPPORT
#include "dev_gpio_ctrl.h"
#include "periph_gpio.h"
#endif
#if CONFIG_ESP_BOARD_DEV_LCD_TOUCH_SUPPORT
#include "dev_lcd_touch.h"
#endif
#include "esp_board_manager.h"
#if CONFIG_ESP_BOARD_DEV_LCD_TOUCH_SUPPORT || CONFIG_ESP_BOARD_DEV_CUSTOM_SUPPORT
#include "esp_lcd_touch.h"
#endif
#include "periph_ledc.h"

#define COLOR_BAR_ROWS  8

static const char *TAG = "cyd_bmgr";

static void draw_color_bars(const dev_display_lcd_handles_t *lcd, int width, int height)
{
    static const uint16_t colors[] = {
        0xFFFF, 0xFFE0, 0x07FF, 0x07E0, 0xF81F, 0xF800, 0x001F, 0x0000,
    };
    const size_t color_count = sizeof(colors) / sizeof(colors[0]);
    uint16_t *pixels = heap_caps_malloc(width * COLOR_BAR_ROWS * sizeof(*pixels), MALLOC_CAP_DMA);
    ESP_ERROR_CHECK(pixels != NULL ? ESP_OK : ESP_ERR_NO_MEM);

    // The panels take RGB565 with the most significant byte first.
    for (int x = 0; x < width; x++) {
        uint16_t pixel = __builtin_bswap16(colors[x * color_count / width]);
        for (int row = 0; row < COLOR_BAR_ROWS; row++) {
            pixels[row * width + x] = pixel;
        }
    }
    for (int y = 0; y < height; y += COLOR_BAR_ROWS) {
        int bottom = y + COLOR_BAR_ROWS < height ? y + COLOR_BAR_ROWS : height;
        ESP_ERROR_CHECK(esp_lcd_panel_draw_bitmap(lcd->panel_handle, 0, y, width, bottom, pixels));
    }

    // Drain the SPI queue before freeing the DMA buffer.
    ESP_ERROR_CHECK(esp_lcd_panel_io_tx_param(lcd->io_handle, -1, NULL, 0));
    heap_caps_free(pixels);
}

static void set_backlight(unsigned int percent)
{
    void *handle;
    void *config;
    ESP_ERROR_CHECK(esp_board_manager_get_periph_handle("ledc_backlight", &handle));
    ESP_ERROR_CHECK(esp_board_manager_get_periph_config("ledc_backlight", &config));
    const periph_ledc_handle_t *ledc = handle;
    const periph_ledc_config_t *ledc_cfg = config;
    uint32_t max_duty = (1U << ledc_cfg->duty_resolution) - 1;
    ESP_ERROR_CHECK(ledc_set_duty_and_update(ledc->speed_mode, ledc->channel, percent * max_duty / 100, 0));
}

#if CONFIG_ESP_BOARD_DEV_GPIO_CTRL_SUPPORT
static void cycle_rgb_led(void)
{
    static const char *const names[] = {"rgb_red", "rgb_green", "rgb_blue"};
    for (size_t i = 0; i < sizeof(names) / sizeof(names[0]); i++) {
        void *handle;
        void *config;
        ESP_ERROR_CHECK(esp_board_manager_get_device_handle(names[i], &handle));
        ESP_ERROR_CHECK(esp_board_manager_get_device_config(names[i], &config));
        const periph_gpio_handle_t *led = handle;
        const dev_gpio_ctrl_config_t *led_cfg = config;
        ESP_ERROR_CHECK(gpio_set_level(led->gpio_num, led_cfg->active_level));
        vTaskDelay(pdMS_TO_TICKS(300));
        ESP_ERROR_CHECK(gpio_set_level(led->gpio_num, led_cfg->default_level));
    }
}

#endif

static void monitor_touch(void)
{
#if CONFIG_ESP_BOARD_DEV_LCD_TOUCH_SUPPORT || CONFIG_ESP_BOARD_DEV_CUSTOM_SUPPORT
    void *handle;
    ESP_ERROR_CHECK(esp_board_manager_get_device_handle("lcd_touch", &handle));
#if CONFIG_ESP_BOARD_DEV_LCD_TOUCH_SUPPORT
    const dev_lcd_touch_handles_t *handles = handle;
    esp_lcd_touch_handle_t touch = handles->touch_handle;
#elif CONFIG_ESP_BOARD_DEV_CUSTOM_SUPPORT
    esp_lcd_touch_handle_t touch = handle;
#endif
    while (true) {
        esp_lcd_touch_point_data_t point;
        uint8_t count = 0;
        ESP_ERROR_CHECK(esp_lcd_touch_read_data(touch));
        ESP_ERROR_CHECK(esp_lcd_touch_get_data(touch, &point, &count, 1));
        if (count > 0) {
            ESP_LOGI(TAG, "Touch x=%u y=%u", (unsigned int)point.x, (unsigned int)point.y);
        }
        vTaskDelay(pdMS_TO_TICKS(50));
    }
#else
    ESP_LOGI(TAG, "The selected board has no touch controller");
#endif
}

void app_main(void)
{
    ESP_ERROR_CHECK(esp_board_manager_init());

    void *lcd_handle;
    void *lcd_config;
    ESP_ERROR_CHECK(esp_board_manager_get_device_handle("display_lcd", &lcd_handle));
    ESP_ERROR_CHECK(esp_board_manager_get_device_config("display_lcd", &lcd_config));
    const dev_display_lcd_config_t *lcd_cfg = lcd_config;
    draw_color_bars(lcd_handle, lcd_cfg->lcd_width, lcd_cfg->lcd_height);
    set_backlight(80);
#if CONFIG_ESP_BOARD_DEV_GPIO_CTRL_SUPPORT
    cycle_rgb_led();
#endif
    monitor_touch();
}
