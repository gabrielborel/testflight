#ifndef STATUS_LED_H_
#define STATUS_LED_H_

// keeps the include order required by HAL types.
#include "stm32f4xx_hal.h" // IWYU pragma: keep
#include <stdint.h>

enum Status_Led_Color { RED, GREEN, BLUE, YELLOW, CYAN, MAGENTA, WHITE, NONE };

HAL_StatusTypeDef Start_Status_Led_PWM(TIM_HandleTypeDef *htim2);
void Set_Status_Led_Color(enum Status_Led_Color color);
void Blink_Status_Led_Color(enum Status_Led_Color color);

#endif /* STATUS_LED_H */
