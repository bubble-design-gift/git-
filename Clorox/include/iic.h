#ifndef __IIC_H
#define __IIC_H

#include <Arduino.h>

// I2C硬件引脚定义
#define SDA_PIN 21
#define SCL_PIN 22

// 函数声明
void iic_init(void);
void iic_reinit(void);
void iic_scan_devices(void);

// 单字节读写寄存器
uint8_t iic_write_reg_byte(uint8_t dev_addr, uint8_t reg_addr, uint8_t dat);
uint8_t iic_read_reg_byte(uint8_t dev_addr, uint8_t reg_addr, uint8_t *dat);

// 多字节连续读写寄存器
uint8_t iic_write_reg_bytes(uint8_t dev_addr, uint8_t reg_addr, uint8_t *buf, uint8_t len);
uint8_t iic_read_reg_bytes(uint8_t dev_addr, uint8_t reg_addr, uint8_t *buf, uint8_t len);

#endif