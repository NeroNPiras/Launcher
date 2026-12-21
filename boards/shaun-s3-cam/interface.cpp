#include "hal/bright/bright.h"
#include "hal/device.h"
#include "hal/inputs/encoder.h"
#include "idf/launcher_platform.h"
#include "powerSave.h"
#include <driver/gpio.h>
#include <interface.h>

static DeviceEncoder encoderCfg() {
    DeviceEncoder cfg;
    cfg.pin_a = ENCODER_A;
    cfg.pin_b = ENCODER_B;
    cfg.pin_sel = ENCODER_SEL;
    cfg.pin_esc = BACK_BTN;
    return cfg;
}

void _setup_gpio() {
    // Park CC1101 CS high so it stays quiet on the shared SPI bus during TFT init
#ifdef CC1101_CS_PIN
    gpio_reset_pin((gpio_num_t)CC1101_CS_PIN);
    gpio_set_direction((gpio_num_t)CC1101_CS_PIN, GPIO_MODE_OUTPUT);
    gpio_set_level((gpio_num_t)CC1101_CS_PIN, 1);
#endif

    // FOUR3 matches a 4-edge-per-click EC11.
    // If rotation skips two items or needs two clicks per step, drop the second arg to use TWO03.
    hal_encoder_init(encoderCfg(), EncoderLatchMode::FOUR3);
}

void _post_setup_gpio() {
    hal_bright_attach(TFT_BL);
    hal_bright_set(TFT_BL, 100);
}

void _late_setup_gpio() {}

int getBattery() { return 0; }

bool isCharging() { return false; }

void _setBrightness(uint8_t brightval) { hal_bright_set(TFT_BL, brightval); }

void InputHandler(void) {
    hal_encoder_poll(encoderCfg());
}

void powerOff() {
    // Wake from deep sleep with the encoder click button (GPIO 6 is an RTC GPIO on ESP32-S3)
    esp_sleep_enable_ext0_wakeup((gpio_num_t)ENCODER_SEL, LOW);
    vTaskDelay(pdMS_TO_TICKS(200));
    esp_deep_sleep_start();
}

void reboot() { ESP.restart(); }

