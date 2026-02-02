#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_system.h"

#include "inc/system.h"
#include "inc/.{main_includes.*}..h"
#include "inc/.{includes_head.*}..h"
#include "inc/userFncFile.h"

void app_main(void)
{
    initSystem();
    EMIC:ifdef usedEvent.SystemConfig
    SystemConfig();
    EMIC:endif
    .{inits.*}.();
    EMIC:ifdef usedEvent.onReset
    onReset();
    EMIC:endif

    while(1)
    {
        .{polls.*}.();
        vTaskDelay(1 / portTICK_PERIOD_MS);
    }
}
