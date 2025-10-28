//
// Created by zbxboris on 10/12/2025.
//
#include "imu.h"
#include "tim.h"
uint32_t counter = 0;
IMU imu;
uint8_t acc_chip_id = 0x05;
uint8_t gyro_chip_id;
uint8_t acc_status;
uint8_t acc_config;
uint8_t acc_range;
uint8_t acc_pwr_ctrl;
uint8_t acc_pwr_config;

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM6) {
        counter++;
        bmi088_accel_read_reg(0x00, &acc_chip_id, 1);
        bmi088_accel_read_reg(0x03, &acc_status, 1);
        bmi088_accel_read_reg(0x40, &acc_config, 1);
        bmi088_accel_read_reg(0x41, &acc_range, 1);
        bmi088_accel_read_reg(0x7D, &acc_pwr_ctrl, 1);
        bmi088_accel_read_reg(0x7C, &acc_pwr_config, 1);
        bmi088_gyro_read_reg(0x00, &gyro_chip_id, 1);
        imu.acc_calculate();
        imu.gyro_calculate();
    }
}
