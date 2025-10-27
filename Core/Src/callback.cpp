//
// Created by zbxboris on 10/12/2025.
//
#include "imu.h"
#include "tim.h"
uint32_t counter = 0;
IMU imu;
float accel_x, accel_y, accel_z;
float gyro_x, gyro_y, gyro_z;
_Bool is_running;
uint8_t acc_status;
uint8_t acc_config;
uint8_t acc_range;
uint8_t acc_pwr_ctrl;
uint8_t acc_pwr_config;

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM6) {
        counter++;

        bmi088_accel_read_reg(0x03, &acc_status, 1);
        bmi088_accel_read_reg(0x40, &acc_config, 1);
        bmi088_accel_read_reg(0x41, &acc_range, 1);
        bmi088_accel_read_reg(0x7D, &acc_pwr_ctrl, 1);
        bmi088_accel_read_reg(0x7C, &acc_pwr_config, 1);
        imu.acc_calculate();
        imu.gyro_calculate();
        const float *acc = imu.get_accel();
        accel_x = acc[0];
        accel_y = acc[1];
        accel_z = acc[2];
        const float *gyro = imu.get_gyro();
        gyro_x = gyro[0];
        gyro_y = gyro[1];
        gyro_z = gyro[2];
    }
}
