/*
 * ESP-IDF 5.1.x SPI master 学习示例
 * 必须连接匹配的 SPI 从设备才能验证有效收发数据。
 */
#include <stdint.h>

#include "driver/spi_master.h"
#include "driver/gpio.h"
#include "esp_err.h"
#include "esp_log.h"

#define SPI_HOST_ID SPI2_HOST

/* 以下 GPIO 仅为示例，使用前核对芯片型号和开发板引脚。 */
#define SPI_MOSI_GPIO GPIO_NUM_11
#define SPI_MISO_GPIO GPIO_NUM_13
#define SPI_SCLK_GPIO GPIO_NUM_12
#define SPI_CS_GPIO   GPIO_NUM_10

static const char *TAG = "SPI";
static spi_device_handle_t spi_handle = NULL;

/* 初始化 SPI 总线并添加一个 SPI 从设备。 */
static void SPI_Init(void)
{
    spi_bus_config_t bus_config = {
        .mosi_io_num = SPI_MOSI_GPIO,
        .miso_io_num = SPI_MISO_GPIO,
        .sclk_io_num = SPI_SCLK_GPIO,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = 64,
    };

    ESP_ERROR_CHECK(
        spi_bus_initialize(SPI_HOST_ID, &bus_config, SPI_DMA_CH_AUTO)
    );

    spi_device_interface_config_t device_config = {
        .clock_speed_hz = 1000000,
        .mode = 0,
        .spics_io_num = SPI_CS_GPIO,
        .queue_size = 1,
    };

    ESP_ERROR_CHECK(
        spi_bus_add_device(SPI_HOST_ID, &device_config, &spi_handle)
    );
}

/* 同时发送 tx_data 并把从设备返回的数据放入 rx_data。 */
static esp_err_t SPI_Transfer(
    const uint8_t *tx_data,
    uint8_t *rx_data,
    size_t length_bytes)
{
    spi_transaction_t transaction = {0};

    transaction.length = length_bytes * 8; /* 驱动长度单位为 bit */
    transaction.tx_buffer = tx_data;
    transaction.rx_buffer = rx_data;

    return spi_device_transmit(spi_handle, &transaction);
}

void app_main(void)
{
    SPI_Init();

    uint8_t tx_data[4] = {0x11, 0x22, 0x33, 0x44};
    uint8_t rx_data[4] = {0};

    esp_err_t ret = SPI_Transfer(tx_data, rx_data, sizeof(tx_data));
    if (ret == ESP_OK) {
        for (int i = 0; i < 4; i++) {
            ESP_LOGI(TAG, "RX[%d] = 0x%02X", i, rx_data[i]);
        }
    } else {
        ESP_LOGE(TAG, "SPI transfer failed: %s", esp_err_to_name(ret));
    }
}
