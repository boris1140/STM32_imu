//
// Created by zbxboris on 10/12/2025.
//

#ifndef IMU_IMU_H
#define IMU_IMU_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void bmi088_write_byte(uint8_t tx_data);

void bmi088_read_byte(uint8_t *rx_data, uint8_t length);

void bmi088_write_reg(uint8_t reg, uint8_t data);

void BMI088_ACCEL_NS_L(void);

void BMI088_ACCEL_NS_H(void);

void BMI088_GYRO_NS_L(void);

void BMI088_GYRO_NS_H(void);

void bmi088_accel_read_reg(uint8_t reg, uint8_t *rx_data, uint8_t length);

void bmi088_accel_write_single_reg(uint8_t reg, uint8_t tx_data);

void bmi088_gyro_read_reg(uint8_t reg, uint8_t *rx_data, uint8_t length);

void bmi088_gyro_write_single_reg(uint8_t reg, uint8_t tx_data);

void bmi088_init(void);

void bmi088_debug_init(void);

#ifdef __cplusplus
}
#endif


#ifdef __cplusplus
class IMU {
public:
    void acc_calculate();

    void gyro_calculate();

    const float *get_accel() const { return accel; }

    const float *get_gyro() const { return gyro; }

private:
    uint8_t raw_acc_range; // 存放寄存器0x41读出的值
    uint8_t rx_acc_data[6]; // 存放原始6字节数据
    float accel[3]; // 存放计算后的加速度 (单位: m/s²)
    uint8_t raw_gyro_range;
    uint8_t rx_gyro_data[6];
    float gyro[3];
};

#endif

#endif //IMU_IMU_H
