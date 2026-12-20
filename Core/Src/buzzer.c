#include "buzzer.h"
#include "bsp_delay.h"
#include "car_cfg.h"

/**
  * @brief  蜂鸣器初始化（上电不响）
  */
void Buzzer_Init(void)
{
    HAL_GPIO_WritePin(BUZZER_PORT, BUZZER_PIN, GPIO_PIN_RESET);   /* PA8 = 0 */
}

/**
  * @brief  响一声（阻塞：响 AVOID_BEEP_MS + 停 AVOID_BEEP_MS）
  */
void Buzzer(void)
{
    HAL_GPIO_WritePin(BUZZER_PORT, BUZZER_PIN, GPIO_PIN_SET);     /* PA8 = 1，响 */
    Delay_ms(AVOID_BEEP_MS);

    HAL_GPIO_WritePin(BUZZER_PORT, BUZZER_PIN, GPIO_PIN_RESET);   /* PA8 = 0，停 */
    Delay_ms(AVOID_BEEP_MS);
}
