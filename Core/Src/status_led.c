#include "stm32f411xe.h"
#include "stm32f4xx_hal.h"
#include <status_led.h>
#include <stdbool.h>
#include <stdint.h>

#define BLINK_TOGGLE_COUNT 3
#define BLKING_TOGGLE_DELAY 100

// struct to represent a color, containing the R,G,B values of that color
typedef struct {
  uint8_t red;
  uint8_t green;
  uint8_t blue;
} RGB_Color;

// allowed status color table
static const RGB_Color STATUS_LED_COLORS[] = {
    [RED] = {255, 0, 0},       [GREEN] = {0, 255, 0},
    [BLUE] = {0, 0, 255},      [YELLOW] = {255, 255, 0},
    [CYAN] = {0, 255, 255},    [MAGENTA] = {255, 0, 255},
    [WHITE] = {255, 255, 255}, [NONE] = {0, 0, 0},
};

// check if the desired input status led color is valid
// get the size of the colors array and check if the input is within the size
static bool Get_Status_Led_RGB(enum Status_Led_Color color, RGB_Color *rgb) {
  if ((unsigned int)color >= (unsigned int)(sizeof(STATUS_LED_COLORS) /
                                            sizeof(STATUS_LED_COLORS[0]))) {
    return false;
  }

  *rgb = STATUS_LED_COLORS[color];
  return true;
}

// convert 8-bit RGB channel values (0-255) to TIM2 CCR values.
// the CCR values control the PWM duty cycle.
static inline uint32_t RGB8_To_CCR(uint8_t value) {
  const uint32_t period = TIM2->ARR + 1U;
  return ((uint32_t)value * period) / 255U;
}

static inline void Set_Led_PWM_Levels(uint8_t red, uint8_t green,
                                      uint8_t blue) {
  TIM2->CCR1 = RGB8_To_CCR(red);
  TIM2->CCR2 = RGB8_To_CCR(green);
  TIM2->CCR3 = RGB8_To_CCR(blue);
}

static inline void Set_Led_Color(const RGB_Color *rgb) {
  Set_Led_PWM_Levels(rgb->red, rgb->green, rgb->blue);
}

HAL_StatusTypeDef Start_Status_Led_PWM(TIM_HandleTypeDef *htim2) {
  HAL_StatusTypeDef return_status = HAL_OK;

  return_status = HAL_TIM_PWM_Start(htim2, TIM_CHANNEL_1);
  if (return_status != HAL_OK) {
    return return_status;
  }

  return_status = HAL_TIM_PWM_Start(htim2, TIM_CHANNEL_2);
  if (return_status != HAL_OK) {
    return return_status;
  }

  return_status = HAL_TIM_PWM_Start(htim2, TIM_CHANNEL_3);
  return return_status;
}

void Set_Status_Led_Color(enum Status_Led_Color color) {
  RGB_Color rgb;
  if (Get_Status_Led_RGB(color, &rgb)) {
    Set_Led_Color(&rgb);
  }
}

void Blink_Status_Led_Color(enum Status_Led_Color color) {
  RGB_Color rgb;
  if (!Get_Status_Led_RGB(color, &rgb)) {
    return;
  }

  if (color == NONE) {
    Set_Led_Color(&rgb);
    return;
  }

  RGB_Color none_color = STATUS_LED_COLORS[NONE];
  for (uint8_t i = 0; i < BLINK_TOGGLE_COUNT; i++) {
    Set_Led_Color(&rgb);
    HAL_Delay(BLKING_TOGGLE_DELAY);
    Set_Led_PWM_Levels(none_color.red, none_color.green, none_color.blue);
    HAL_Delay(BLKING_TOGGLE_DELAY);
  }
}