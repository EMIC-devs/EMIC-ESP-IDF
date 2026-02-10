#include "inc/led_.{name}..h"
#include "inc/gpio.h"
#include "inc/pins.h"
#include "inc/systemTimer.h"

static uint16_t blkLed_timerOn = 0;
static uint16_t blkLed_period = 0;
static uint16_t blkLed_times = 0;
static uint32_t blkLed_tStamp;

void LEDs_.{name}._init(void)
{
    HAL_GPIO_PinCfg(.{pin}., GPIO_OUTPUT);
    HAL_GPIO_PinSet(.{pin}., GPIO_LOW);
}

EMIC:ifdef usedFunction.LEDs_.{name}._state
void LEDs_.{name}._state(uint8_t state)
{
    HAL_GPIO_PinSet(.{pin}., state);
}
EMIC:endif

EMIC:ifdef usedFunction.LEDs_.{name}._blink
void LEDs_.{name}._blink(uint16_t timeOn, uint16_t period, uint16_t times)
{
    blkLed_timerOn = timeOn;
    blkLed_period = period;
    blkLed_times = times;
    blkLed_tStamp = getSystemMilis();
    HAL_GPIO_PinSet(.{pin}., GPIO_HIGH);
}

void LEDs_.{name}._poll(void)
{
    if (blkLed_times > 0)
    {
        uint32_t currentTime = getSystemMilis();

        if ((currentTime - blkLed_tStamp) >= blkLed_period)
        {
            blkLed_tStamp = currentTime;
            blkLed_times--;
            HAL_GPIO_PinSet(.{pin}., GPIO_HIGH);
        }
        else if ((currentTime - blkLed_tStamp) >= blkLed_timerOn)
        {
            HAL_GPIO_PinSet(.{pin}., GPIO_LOW);
        }
    }
}
EMIC:endif
