#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

#define BUTTON_PIN GPIO_NUM_13
#define LED_PIN    GPIO_NUM_2

bool button_state = false;
bool button_state_read;

int mode = 0;

void ledBlink(int pin, int delayTime){
    while (true){
    gpio_set_level(pin, 1);
    vTaskDelay(delayTime / portTICK_PERIOD_MS);
    gpio_set_level(pin, 0);
    vTaskDelay(delayTime / portTICK_PERIOD_MS);
    }
}

void ledSwitchMode(int led_mode){
    switch (led_mode)
    {
    case 0:
        ledBlink(LED_PIN, 100);
        break;
    case 1:
        ledBlink(LED_PIN, 300);
        break;
    case 2:
        ledBlink(LED_PIN, 500);
        break;
    case 3:
        ledBlink(LED_PIN, 700);
        break;
    case 4:
        ledBlink(LED_PIN, 1000);
        break;
    case 5:
        ledBlink(LED_PIN, 1500);
        break;

    default:
        break;
    }
}

void mainTask(void *pvParameter){
    // Setup Button
    gpio_reset_pin(BUTTON_PIN);
    gpio_set_direction(BUTTON_PIN, GPIO_MODE_INPUT);
    gpio_pullup_en(BUTTON_PIN);
    gpio_pulldown_dis(BUTTON_PIN);

    // Setup LED
    gpio_reset_pin(LED_PIN);
    gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT);

    while (1) {
       button_state_read = !gpio_get_level(BUTTON_PIN);
       if (button_state_read == true && button_state == false){
        if (mode <= 5) mode++;
        else mode = 0;
        ledSwitchMode(mode);
        button_state = true;
       } 
       else if (button_state_read == false && button_state == true){
        button_state = false;
       }
       vTaskDelay(pdMS_TO_TICKS(100));
    }   
}

void app_main(void) {
    xTaskCreate(mainTask, "mainTask", 2048, NULL, 5, NULL);
}

