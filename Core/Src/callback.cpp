//
// Created by zbxboris on 10/12/2025.
//
#include "../Inc/imu.h"
#include "tim.h"
uint32_t counter = 0;
IMU imu;

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM6) {
        counter++;
        imu.acc_calculate();
        imu.gyro_calculate();
    }
}
