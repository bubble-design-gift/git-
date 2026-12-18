#include <Arduino.h>
#include <Wire.h>
#include "iic.h"

// I2C初始化：硬件I2C，400K Fast Mode 匹配AS73211规格
void iic_init(void)
{
    Wire.begin(SDA_PIN, SCL_PIN, 400000);
}

// I2C重新初始化：总线恢复
void iic_reinit(void)
{
    Wire.end();
    delay(5);
    Wire.begin(SDA_PIN, SCL_PIN, 400000);
}

// I2C设备扫描
void iic_scan_devices(void)
{
    printf("=== I2C Scanning... ===\n");
    uint8_t found = 0;
    byte error, address;

    for (address = 1; address < 127; address++)
    {
        Wire.beginTransmission(address);
        error = Wire.endTransmission();
        if (error == 0)
        {
            printf("Found device at 0x%02X\n", address);
            found++;
        }
    }
    if (found == 0)
        printf("No I2C devices found!\n");
    else
        printf("Total devices found: %d\n");
    printf("=======================\n\n");
}

// 写单个寄存器字节
uint8_t iic_write_reg_byte(uint8_t dev_addr, uint8_t reg_addr, uint8_t dat)
{
    Wire.beginTransmission(dev_addr);
    Wire.write(reg_addr);
    Wire.write(dat);
    uint8_t ret = Wire.endTransmission(); // 写操作结束可以发STOP
    return ret == 0 ? 0 : 1;
}

// 读单个寄存器字节【修复：endTransmission(false)】
uint8_t iic_read_reg_byte(uint8_t dev_addr, uint8_t reg_addr, uint8_t *dat)
{
    Wire.beginTransmission(dev_addr);
    Wire.write(reg_addr);
    uint8_t ret = Wire.endTransmission(false); // 关键：不发STOP，保留总线用于重复START
    if (ret != 0) return 1;

    uint8_t recv_len = Wire.requestFrom(dev_addr, 1);
    if (recv_len != 1) return 1;
    *dat = Wire.read();
    return 0;
}

// 连续写多字节寄存器
uint8_t iic_write_reg_bytes(uint8_t dev_addr, uint8_t reg_addr, uint8_t *buf, uint8_t len)
{
    Wire.beginTransmission(dev_addr);
    Wire.write(reg_addr);
    Wire.write(buf, len);
    uint8_t ret = Wire.endTransmission();
    return ret == 0 ? 0 : 1;
}

// 连续读多字节寄存器【核心修复 false】
uint8_t iic_read_reg_bytes(uint8_t dev_addr, uint8_t reg_addr, uint8_t *buf, uint8_t len)
{
    Wire.beginTransmission(dev_addr);
    Wire.write(reg_addr);
    // 重点：写寄存器偏移后不发送停止信号，支持重复START
    uint8_t ret = Wire.endTransmission(false);
    if (ret != 0) return 1;

    uint8_t recv_len = Wire.requestFrom(dev_addr, len);
    if (recv_len != len) return 1;

    for (uint8_t i = 0; i < len; i++)
    {
        buf[i] = Wire.read();
    }
    return 0;
}