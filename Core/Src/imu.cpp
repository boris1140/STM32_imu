//
// Created by zbxboris on 10/12/2025.
//
#include "imu.h"
#include "spi.h"
#include "stm32f4xx_hal_spi.h"
#include <string.h>
void bmi088_write_byte(uint8_t tx_data) {
  HAL_SPI_Transmit(&hspi1, &tx_data, 1, 1000);
  while (HAL_SPI_GetState(&hspi1) == HAL_SPI_STATE_BUSY_TX);
}
void bmi088_read_byte(uint8_t *rx_data, uint8_t length) {
  HAL_SPI_Receive(&hspi1, rx_data, length, 1000);
  while (HAL_SPI_GetState(&hspi1) == HAL_SPI_STATE_BUSY_RX);
}

void bmi088_write_reg(uint8_t reg, uint8_t data) // 向寄存器中写入数据，可参考5.3，5.4寄存器写入方法，先写首位判别符+地址，再写data
{
  uint8_t tx_buf[2];
  tx_buf[0] = reg & 0x7F;
  tx_buf[1] = data;
  HAL_SPI_Transmit(&hspi1, tx_buf, 2, 1000);
  while (HAL_SPI_GetState(&hspi1) == HAL_SPI_STATE_BUSY_TX);
}
void BMI088_ACCEL_NS_L(void) {
  HAL_GPIO_WritePin(CS1_ACCEL_GPIO_Port, CS1_ACCEL_Pin, GPIO_PIN_RESET);
}
void BMI088_ACCEL_NS_H(void){
  HAL_GPIO_WritePin(CS1_ACCEL_GPIO_Port, CS1_ACCEL_Pin, GPIO_PIN_SET);
}
void BMI088_GYRO_NS_L(void) {
  HAL_GPIO_WritePin(CS1_GYRO_GPIO_Port, CS1_GYRO_Pin, GPIO_PIN_RESET);
}
void BMI088_GYRO_NS_H(void){
  HAL_GPIO_WritePin(CS1_GYRO_GPIO_Port, CS1_GYRO_Pin, GPIO_PIN_SET);
}
// 参考: acc写入，相当于加上片选的 bmi088_write_reg 函数
void bmi088_accel_read_reg(uint8_t reg, uint8_t *rx_data, uint8_t length) // 加速度计读取，注意需要忽略第一位数据dummy byte
{
  BMI088_GYRO_NS_H();
  BMI088_ACCEL_NS_L();

  uint8_t buf[length + 1];
  bmi088_write_byte(reg | 0x80);
  bmi088_read_byte(buf, length + 1);
  memcpy(rx_data, buf + 1, length);

  BMI088_ACCEL_NS_H();
}
void bmi088_accel_write_single_reg(uint8_t reg, uint8_t tx_data) {
  BMI088_GYRO_NS_H();
  BMI088_ACCEL_NS_L();

  bmi088_write_reg(reg, tx_data);

  BMI088_ACCEL_NS_H();
}
void bmi088_gyro_read_reg(uint8_t reg, uint8_t *rx_data, uint8_t length) // 陀螺仪读取
{
  BMI088_ACCEL_NS_H();
  BMI088_GYRO_NS_L();

  bmi088_write_byte(reg | 0x80);
  bmi088_read_byte(rx_data, length);

  BMI088_GYRO_NS_H();
}
void bmi088_gyro_write_single_reg(uint8_t reg, uint8_t tx_data) // gyro写入
{
  BMI088_ACCEL_NS_H();
  BMI088_GYRO_NS_L();

  bmi088_write_reg(reg, tx_data);

  BMI088_GYRO_NS_H();
}
void bmi088_init(void) {
    // Soft Reset ACCEL
    BMI088_ACCEL_NS_L();
    bmi088_write_reg(0x7E, 0xB6); // Write 0xB6 to ACC_SOFTRESET(0x7E)
    HAL_Delay(1);
    BMI088_ACCEL_NS_H();

    // Soft Reset GYRO
    BMI088_GYRO_NS_L();
    bmi088_write_reg(0x14, 0xB6); // Write 0xB6 to GYRO_SOFTRESET(0x14)
    HAL_Delay(30);
    BMI088_GYRO_NS_H();

    // Switch ACCEL to Normal Mode
    BMI088_ACCEL_NS_L();
    HAL_Delay(1);
    bmi088_write_reg(0x7D, 0x04); // Write 0x04 to ACC_PWR_CTRL(0x7D)
    HAL_Delay(1);
    BMI088_ACCEL_NS_H();
}
void IMU::acc_calculate() {
    // 1. 设置/读取acc0x41寄存器中的量程range参数，并换算为量程系数
    bmi088_accel_read_reg(0x41, &raw_range, 1);
    // code here

    // 2. 读取acc0x12寄存器中的6位acc数据
    bmi088_accel_read_reg(0x12, rx_acc_data, 6);

    // 3. 用量程系数将原始数据转换为常用单位
    // code here
}

void IMU::gyro_calculate() {
    // 1. 设置/读取gyro0x0F寄存器中的量程range参数，并换算为量程系数
    // 2. 读取gyro0x02寄存器中的6位gyro数据
    // 3. 用量程系数将原始数据转换为常用单位
}
