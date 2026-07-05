#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "mcp9808.h"

void app_main(void)
{
    float temp = 0;
    mcp9808_init();
    while(1)
    {
    temp = mcp9808_readtemp();
    printf("Room temperature%f\n", temp);
    vTaskDelay(pdMS_TO_TICKS(1000));
    }
}