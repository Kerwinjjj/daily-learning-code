/*
 * ESP-IDF 5.1.x 传统 I2C master API 学习示例
 * 没有连接 I2C 从设备时，扫描不到设备属于正常情况。
 */
#include <stdio.h>
#include <stdint.h>

#include "driver/i2c.h"
#include "esp_err.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"

#define I2C_PORT       I2C_NUM_0
#define I2C_SDA_GPIO   GPIO_NUM_4  /* 示例引脚，按板卡调整 */
#define I2C_SCL_GPIO   GPIO_NUM_5  /* 示例引脚，按板卡调整 */
#define I2C_FREQ_HZ    100000

static const char *TAG = "I2C";

/* 初始化 I2C 主机。 */
static void I2C_Init(void)
{
    i2c_config_t config = {
        .mode = I2C_MODE_MASTER,
        .sda_io_num = I2C_SDA_GPIO,
        .scl_io_num = I2C_SCL_GPIO,
        .sda_pullup_en = GPIO_PULLUP_ENABLE,
        .scl_pullup_en = GPIO_PULLUP_ENABLE,
        .master.clk_speed = I2C_FREQ_HZ,
        .clk_flags = 0,
    };

    ESP_ERROR_CHECK(i2c_param_config(I2C_PORT, &config));
    ESP_ERROR_CHECK(
        i2c_driver_install(I2C_PORT, I2C_MODE_MASTER, 0, 0, 0)
    );
}

/* 向指定设备的寄存器写入一个字节。 */
static esp_err_t I2C_WriteReg(
    uint8_t device_addr,
    uint8_t reg_addr,
    uint8_t value)
{
    uint8_t tx_data[2] = {reg_addr, value};

    return i2c_master_write_to_device(
        I2C_PORT,
        device_addr,
        tx_data,
        sizeof(tx_data),
        pdMS_TO_TICKS(1000)
    );
}

/* 先发送寄存器地址，再读取一个字节。 */
static esp_err_t I2C_ReadReg(
    uint8_t device_addr,
    uint8_t reg_addr,
    uint8_t *value)
{
    return i2c_master_write_read_device(
        I2C_PORT,
        device_addr,
        &reg_addr,
        1,
        value,
        1,
        pdMS_TO_TICKS(1000)
    );
}

/* 扫描常见 7-bit I2C 地址范围。 */
static void I2C_Scan(void)
{
    for (uint8_t address = 0x08; address < 0x78; address++) {
        i2c_cmd_handle_t cmd = i2c_cmd_link_create();
        if (cmd == NULL) {
            ESP_LOGE(TAG, "Create I2C command failed");
            return;
        }

        i2c_master_start(cmd);
        i2c_master_write_byte(
            cmd,
            (address << 1) | I2C_MASTER_WRITE,
            true
        );
        i2c_master_stop(cmd);

        esp_err_t ret = i2c_master_cmd_begin(
            I2C_PORT,
            cmd,
            pdMS_TO_TICKS(50)
        );
        i2c_cmd_link_delete(cmd);

        if (ret == ESP_OK) {
            ESP_LOGI(TAG, "Found device at 0x%02X", address);
        }
    }
}

void app_main(void)
{
    I2C_Init();
    I2C_Scan();

    /* 示例：对地址 0x48 的设备寄存器 0x01 写入/读取。
       只有连接匹配设备后才应取消下面代码的注释。 */
    /*
    uint8_t value = 0;
    ESP_ERROR_CHECK(I2C_WriteReg(0x48, 0x01, 0x25));
    ESP_ERROR_CHECK(I2C_ReadReg(0x48, 0x01, &value));
    ESP_LOGI(TAG, "Read value: 0x%02X", value);
    */
}
