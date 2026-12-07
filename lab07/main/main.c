#include <stdio.h>
#include <inttypes.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/timers.h"
#include "esp_log.h"
#include "esp_timer.h"

#include "hw.h"
#include "lcd.h"
#include "joy.h"
#include "pin.h"
#include "game.h"
#include "config.h"

static const char *TAG = "lab07";

// The update period as an integer in ms
#define PER_MS ((uint32_t)(CONFIG_GAME_TIMER_PERIOD * 1000))
#define TIME_OUT 500 // ms

static TimerHandle_t update_timer;
static TaskHandle_t game_task;

static void update(TimerHandle_t xTimer)
{
    (void)xTimer;
    xTaskNotifyGive(game_task);
}

void app_main(void)
{
    // Initialization
    lcd_init();
    lcd_frameEnable();
    lcd_setFontSize(1);
    lcd_setFontBackground(CONFIG_COLOR_BACKGROUND);
    if (joy_init() != 0) {
        ESP_LOGE(TAG, "Joystick initialization failed");
        return;
    }
    game_init();

    // Configure the MENU button
    pin_reset(HW_BTN_MENU);
    pin_input(HW_BTN_MENU, true);

    // Initialize the update timer
    game_task = xTaskGetCurrentTaskHandle();
    update_timer = xTimerCreate("update_timer", pdMS_TO_TICKS(PER_MS),
                               pdTRUE, NULL, update);
    if (update_timer == NULL) {
        ESP_LOGE(TAG, "Error creating update timer");
        joy_deinit();
        return;
    }
    if (xTimerStart(update_timer, pdMS_TO_TICKS(TIME_OUT)) != pdPASS) {
        ESP_LOGE(TAG, "Error starting update timer");
        xTimerDelete(update_timer, pdMS_TO_TICKS(TIME_OUT));
        joy_deinit();
        return;
    }

    // Main game loop
    uint32_t handled = 0;
    int64_t tmax = 0;
    while (pin_get_level(HW_BTN_MENU)) { // while MENU button is released
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
        int64_t t1 = esp_timer_get_time();
        handled++;
        lcd_fillScreen(CONFIG_COLOR_BACKGROUND);
        game_tick();
        lcd_writeFrame();
        int64_t elapsed = esp_timer_get_time() - t1;
        if (elapsed > tmax) {
            tmax = elapsed;
        }
    }

    xTimerStop(update_timer, pdMS_TO_TICKS(TIME_OUT));
    xTimerDelete(update_timer, pdMS_TO_TICKS(TIME_OUT));
    joy_deinit();
    printf("Handled %" PRIu32 " updates\n", handled);
    printf("WCET us:%" PRId64 "\n", tmax);
}
