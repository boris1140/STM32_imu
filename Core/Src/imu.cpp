//
// Created by zbxboris on 10/12/2025.
//
#include "imu.h"

#include <cstdio>
#include <stdbool.h>

#include "spi.h"
#include "stm32f4xx_hal_spi.h"
#include <string.h>

void bmi088_write_byte(const uint8_t tx_data) {
    HAL_SPI_Transmit(&hspi1, &tx_data, 1, 1000);
    while (HAL_SPI_GetState(&hspi1) == HAL_SPI_STATE_BUSY_TX) {
    }
}

void bmi088_read_byte(uint8_t *rx_data, const uint8_t length) {
    HAL_SPI_Receive(&hspi1, rx_data, length, 1000);
    while (HAL_SPI_GetState(&hspi1) == HAL_SPI_STATE_BUSY_RX) {
    }
}

void bmi088_write_reg(const uint8_t reg, const uint8_t data) // 向寄存器中写入数据，可参考5.3，5.4寄存器写入方法，先写首位判别符+地址，再写data
{
    uint8_t tx_buf[2];
    tx_buf[0] = reg & 0x7F;
    tx_buf[1] = data;
    HAL_SPI_Transmit(&hspi1, tx_buf, 2, 1000);
    while (HAL_SPI_GetState(&hspi1) == HAL_SPI_STATE_BUSY_TX) {
    }
}

void BMI088_ACCEL_NS_L() {
    HAL_GPIO_WritePin(CS1_ACCEL_GPIO_Port, CS1_ACCEL_Pin, GPIO_PIN_RESET);
}

void BMI088_ACCEL_NS_H() {
    HAL_GPIO_WritePin(CS1_ACCEL_GPIO_Port, CS1_ACCEL_Pin, GPIO_PIN_SET);
}

void BMI088_GYRO_NS_L() {
    HAL_GPIO_WritePin(CS1_GYRO_GPIO_Port, CS1_GYRO_Pin, GPIO_PIN_RESET);
}

void BMI088_GYRO_NS_H() {
    HAL_GPIO_WritePin(CS1_GYRO_GPIO_Port, CS1_GYRO_Pin, GPIO_PIN_SET);
}

// 参考: acc写入，相当于加上片选的 bmi088_write_reg 函数
void bmi088_accel_read_reg(const uint8_t reg, uint8_t *rx_data, const uint8_t length) // 加速度计读取，注意需要忽略第一位数据dummy byte
{
    BMI088_GYRO_NS_H();
    BMI088_ACCEL_NS_L();
    uint8_t dummy;
    bmi088_write_byte(reg | 0x80);
    bmi088_read_byte(&dummy, 1);
    bmi088_read_byte(rx_data, length);
    BMI088_ACCEL_NS_H();
}

void bmi088_accel_write_single_reg(const uint8_t reg, const uint8_t tx_data) {
    BMI088_GYRO_NS_H();
    BMI088_ACCEL_NS_L();

    bmi088_write_reg(reg, tx_data);

    BMI088_ACCEL_NS_H();
}

void bmi088_gyro_read_reg(const uint8_t reg, uint8_t *rx_data, const uint8_t length) // 陀螺仪读取
{
    BMI088_ACCEL_NS_H();
    BMI088_GYRO_NS_L();

    bmi088_write_byte(reg | 0x80);
    bmi088_read_byte(rx_data, length);

    BMI088_GYRO_NS_H();
}

void bmi088_gyro_write_single_reg(const uint8_t reg, const uint8_t tx_data) // gyro写入
{
    BMI088_ACCEL_NS_H();
    BMI088_GYRO_NS_L();

    bmi088_write_reg(reg, tx_data);

    BMI088_GYRO_NS_H();
}

void bmi088_init() {
    // Soft Reset ACCEL
    BMI088_GYRO_NS_H();
    BMI088_ACCEL_NS_L();
    HAL_Delay(1);
    uint8_t chip_id;
    bmi088_accel_read_reg(0x00, &chip_id, 1);
    bmi088_write_reg(0x41, 0x00);
    bmi088_write_reg(0x7E, 0xB6); // Write 0xB6 to ACC_SOFTRESET(0x7E)
    HAL_Delay(1);
    BMI088_ACCEL_NS_H();

    // Switch ACCEL to Normal Mode
    BMI088_ACCEL_NS_L();
    HAL_Delay(1);
    bmi088_write_reg(0x7D, 0x04); // Write 0x04 to ACC_PWR_CTRL(0x7D)
    HAL_Delay(1);
    BMI088_ACCEL_NS_H();

    // Soft Reset GYRO
    BMI088_GYRO_NS_L();
    bmi088_write_reg(0x14, 0xB6); // Write 0xB6 to GYRO_SOFTRESET(0x14)
    HAL_Delay(30);
    BMI088_GYRO_NS_H();
}

void bmi088_debug_init() {
    // 开始调试输出
    printf("Starting BMI088 Debug Initialization...\n");

    // Soft Reset ACCEL
    BMI088_GYRO_NS_H();
    BMI088_ACCEL_NS_L();
    printf("Sending Soft Reset Command to ACCEL...\n");
    bmi088_write_reg(0x7E, 0xB6); // Write 0xB6 to ACC_SOFTRESET(0x7E)
    HAL_Delay(100); // 延长延时
    BMI088_ACCEL_NS_H();
    printf("ACCEL Soft Reset Done.\n");

    // Soft Reset GYRO
    BMI088_GYRO_NS_L();
    printf("Sending Soft Reset Command to GYRO...\n");
    bmi088_write_reg(0x14, 0xB6); // Write 0xB6 to GYRO_SOFTRESET(0x14)
    HAL_Delay(100); // 延长延时
    BMI088_GYRO_NS_H();
    printf("GYRO Soft Reset Done.\n");

    // Switch ACCEL to Normal Mode
    BMI088_ACCEL_NS_L();
    HAL_Delay(50); // 适当延时，确保加速度计进入正常模式
    printf("Setting ACCEL to Normal Mode...\n");
    bmi088_write_reg(0x7D, 0x04); // Write 0x04 to ACC_PWR_CTRL(0x7D)
    HAL_Delay(100); // 延时确保设置生效
    BMI088_ACCEL_NS_H();
    printf("ACCEL Normal Mode Set.\n");

    // 读取并打印加速度计的设备ID (0x00寄存器)
    uint8_t device_id;
    bmi088_accel_read_reg(0x00, &device_id, 1);
    printf("ACCEL Device ID: 0x%02X\n", device_id);

    // 读取并打印加速度计的状态寄存器 (0x1F寄存器)
    uint8_t status;
    bmi088_accel_read_reg(0x1F, &status, 1);
    printf("ACCEL Status: 0x%02X\n", status);

    // 检查加速度计是否成功进入正常模式
    if ((status & 0x01) == 0) {
        // 假设位0表示是否处于正常模式
        printf("Error: ACCEL failed to enter Normal Mode!\n");
    } else {
        printf("ACCEL is in Normal Mode.\n");
    }

    printf("BMI088 Debug Initialization Completed.\n");
}


void IMU::acc_calculate() {
    // 1. 设置/读取acc0x41寄存器中的量程range参数，并换算为量程系数
    bmi088_accel_read_reg(0x41, &raw_acc_range, 1);
    float acc_sensitivity; // LSB -> m/s²
    switch (raw_acc_range) {
        case 0x00: acc_sensitivity = 9.80665f / 10920.0f;
            break; // ±3g
        case 0x01: acc_sensitivity = 9.80665f / 5460.0f;
            break; // ±6g
        case 0x02: acc_sensitivity = 9.80665f / 2730.0f;
            break; // ±12g
        case 0x03: acc_sensitivity = 9.80665f / 1365.0f;
            break; // ±24g
        default: acc_sensitivity = 9.80665f / 10920.0f;
            break; // ±3g
    }
    // 2. 读取acc0x12寄存器中的6位acc数据
    bmi088_accel_read_reg(0x12, rx_acc_data, 6);
    // 3. 用量程系数将原始数据转换为常用单位
    const int16_t raw_x = static_cast<int16_t>((rx_acc_data[1] << 8) | rx_acc_data[0]);
    const int16_t raw_y = static_cast<int16_t>((rx_acc_data[3] << 8) | rx_acc_data[2]);
    const int16_t raw_z = static_cast<int16_t>((rx_acc_data[5] << 8) | rx_acc_data[4]);

    accel[0] = raw_x * acc_sensitivity;
    accel[1] = raw_y * acc_sensitivity;
    accel[2] = raw_z * acc_sensitivity;
}

void IMU::gyro_calculate() {
    // 1. 设置/读取gyro0x0F寄存器中的量程range参数，并换算为量程系数
    bmi088_gyro_read_reg(0x0F, &raw_gyro_range, 1);
    const uint8_t range_sel = raw_gyro_range & 0x07; // bits[2:0] 表示量程
    float gyro_sensitivity; // LSB -> °/s
    switch (range_sel) {
        case 0x00: gyro_sensitivity = 1.0f / 262.4f;
            break; // ±125°/s
        case 0x01: gyro_sensitivity = 1.0f / 131.2f;
            break; // ±250°/s
        case 0x02: gyro_sensitivity = 1.0f / 65.6f;
            break; // ±500°/s
        case 0x03: gyro_sensitivity = 1.0f / 32.8f;
            break; // ±1000°/s
        case 0x04: gyro_sensitivity = 1.0f / 16.4f;
            break; // ±2000°/s
        default: gyro_sensitivity = 0.0f;
            break;
    }
    // 2. 读取gyro0x02寄存器中的6位gyro数据
    bmi088_gyro_read_reg(0x02, rx_gyro_data, 6);
    // 3. 用量程系数将原始数据转换为常用单位
    const int16_t raw_x = static_cast<int16_t>((rx_gyro_data[1] << 8) | rx_gyro_data[0]);
    const int16_t raw_y = static_cast<int16_t>((rx_gyro_data[3] << 8) | rx_gyro_data[2]);
    const int16_t raw_z = static_cast<int16_t>((rx_gyro_data[5] << 8) | rx_gyro_data[4]);

    gyro[0] = raw_x * gyro_sensitivity;
    gyro[1] = raw_y * gyro_sensitivity;
    gyro[2] = raw_z * gyro_sensitivity;
}
