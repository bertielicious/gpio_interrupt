#include "esp_log.h"
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_intr_alloc.h"

#define BUTTON_GPIO 18
static const char *TAG = "BUTTON_INTERRUPT";

static void IRAM_ATTR button_isr_handler(void *arg)
{
    ESP_DRAM_LOGI(TAG, "Button pressed");
}


void app_main(void)
{
    

    gpio_set_direction(BUTTON_GPIO, GPIO_MODE_INPUT); 
    gpio_set_pull_mode(BUTTON_GPIO, GPIO_PULLUP_ONLY);   
    gpio_set_intr_type(BUTTON_GPIO, GPIO_INTR_NEGEDGE);  
    gpio_install_isr_service(0);         
    gpio_isr_handler_add(BUTTON_GPIO, button_isr_handler, NULL);
    while(1)
    {
        vTaskDelay(pdMS_TO_TICKS(1000)); 
    }
}
