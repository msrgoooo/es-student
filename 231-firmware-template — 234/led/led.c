#include "led.h"

#define LED_PIN 25

void led_init(void)
{
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);
}

void led_set(bool on)
{
    gpio_put(LED_PIN, on);
}

void led_toggle(void)
{
    gpio_xor_mask(1u << LED_PIN);
}

bool led_is_on(void)
{
    return gpio_get(LED_PIN);
}

uint led_pin(void)
{
    return LED_PIN;
}