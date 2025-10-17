//
// Created by zbxboris on 10/12/2025.
//
#include "tim.h"
uint32_t counter = 0;

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM6) {
        counter++;
    }
}
