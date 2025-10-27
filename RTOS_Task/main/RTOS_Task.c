/* Hello World Example

   This example code is in the Public Domain (or CC0 licensed, at your option.)

   Unless required by applicable law or agreed to in writing, this
   software is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR
   CONDITIONS OF ANY KIND, either express or implied.
*/
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_system.h"
#include "esp_spi_flash.h"
#include "driver/gpio.h"

SemaphoreHandle_t GPIO_Mutex = NULL;
const static int GPIO_On_Prio = 2;
const static int GPIO_Off_Prio = 1;
const static int UART_prio = 0; 
#define GPIO_OUTPUT_pin 2
void vUART_Output( void *pvParameters )
{
    for( ;; )
    {
        printf("Status:");

        if (GPIO_Mutex != NULL)
        {
            printf("GPIO Connected LED is off!\n");
        }
        else 
        {
            printf("GPIO connected LED is on\n";)
        }
    }
    vTaskDelay(1000 / portTICK_PERIOD_MS);
    vTaskDelete( NULL );
}

void vGPIO_On( void *pvParameters )
{
    esp_err_t gpio_set_level (GPIO_NUM_2, 1);
    vTaskDelay(1000 / portTICK_PERIOD_MS);

    /* Tasks must not attempt to return from their implementing
       function or otherwise exit. In newer FreeRTOS port
       attempting to do so will result in an configASSERT() being
       called if it is defined. If it is necessary for a task to
       exit then have the task call vTaskDelete( NULL ) to ensure
       its exit is clean. */
    vTaskDelete( NULL );
}

void vGPIO_Off( void *pvParameters )
{
    for( ;; )
    {
        
    }

    /* Tasks must not attempt to return from their implementing
       function or otherwise exit. In newer FreeRTOS port
       attempting to do so will result in an configASSERT() being
       called if it is defined. If it is necessary for a task to
       exit then have the task call vTaskDelete( NULL ) to ensure
       its exit is clean. */
    vTaskDelete( NULL );
}


void app_main()
{
    GPIO_Mutex = xSemaphoreCreateMutex();
    TaskHandle_t UART_Handle = NULL;
    TaskHandle_t GPIO_On_Handle = NULL;
    TaskHandle_t GPIO_Off_Handle = NULL;
    gpio_config_t GPIO_LED_Conf;
    GPIO_LED_Conf.intr_type = GPIO_INTR_DISABLE;
    GPIO_LED_Conf.mode = GPIO_MODE_OUTPUT;
    GPIO_LED_Conf.pin_bit_mask = GPIO_OUTPUT_pin;
    GPIO_LED_Conf.pull_down_en = 0;
    GPIO_LED_Conf.pull_up_en = 0;
    gpio_config(&GPIO_LED_Conf);

    printf("Hello world!\n");

    /* Print chip information */
    esp_chip_info_t chip_info;
    esp_chip_info(&chip_info);
    printf("This is ESP8266 chip with %d CPU cores, WiFi, ",
            chip_info.cores);

    printf("silicon revision %d, ", chip_info.revision);

    printf("%dMB %s flash\n", spi_flash_get_chip_size() / (1024 * 1024),
            (chip_info.features & CHIP_FEATURE_EMB_FLASH) ? "embedded" : "external");

    
    xTaskCreate(vUART_Output, "UART_Output", 2048, (void *) 1, tskIDLE_PRIORITY, &UART_Handle);
    vTaskPrioritySet(vUART_Output, tskIDLE_PRIORITY + UART_prio);
    xTaskCreate(vGPIO_On, "GPIO_On", 2048, (void *) 1, tskIDLE_PRIORITY, &GPIO_On_Handle);
    vTaskPrioritySet(vGPIO_On, tskIDLE_PRIORITY + GPIO_On_Prio);
    xTaskCreate(vGPIO_Off, "GPIO_Off", 2048, (void *) 1, tskIDLE_PRIORITY, &GPIO_Off_Handle);
    vTaskPrioritySet(vGPIO_Off, tskIDLE_PRIORITY + GPIO_Off_Prio);
    
    for (int i = 10; i >= 0; i--) {
        printf("Restarting in %d seconds...\n", i);
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
    fflush(stdout);
}
