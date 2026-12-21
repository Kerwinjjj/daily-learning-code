/*
 * ESP32 MCPWM 舵机 S1 学习示例
 * 基于亚博 microROS 控制板教程整理。
 *
 * 注意：
 * 1. S1 示例引脚为 GPIO8，实际使用前核对板卡。
 * 2. 本文件是学习整理示例，不保证脱离原工程即可直接编译。
 * 3. 使用外接舵机，注意 5V 供电与 GND 共地。
 */
#include <stdint.h>

#include "driver/mcpwm_prelude.h"
#include "esp_err.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define SERVO_TIMER_GROUP_ID          1
#define SERVO_TIMEBASE_RESOLUTION_HZ  1000000
#define SERVO_TIMEBASE_PERIOD         20000
#define SERVO_GPIO_S1                 8

#define SERVO_MIN_PULSEWIDTH_US       500
#define SERVO_MAX_PULSEWIDTH_US       2500
#define SERVO_MIN_HD_ANGLE            (-90)
#define SERVO_MAX_HD_ANGLE            90

#define SERVO_S1_DEF_ANGLE            0
#define SERVO_S1_MIN_ANGLE            (-90)
#define SERVO_S1_MAX_ANGLE            90

static const char *TAG = "SERVO_S1";
static mcpwm_cmpr_handle_t comparator_S1 = NULL;

/* 将角度映射为比较值（微秒）。
 * -90° 对应 500us，+90° 对应 2500us。
 */
static uint32_t Servo_S1_Angle_To_Compare(int8_t angle)
{
    if (angle > SERVO_S1_MAX_ANGLE) angle = SERVO_S1_MAX_ANGLE;
    if (angle < SERVO_S1_MIN_ANGLE) angle = SERVO_S1_MIN_ANGLE;

    int cmp = ((int)angle - SERVO_MIN_HD_ANGLE) *
              (SERVO_MAX_PULSEWIDTH_US - SERVO_MIN_PULSEWIDTH_US) /
              (SERVO_MAX_HD_ANGLE - SERVO_MIN_HD_ANGLE) +
              SERVO_MIN_PULSEWIDTH_US;

    return (uint32_t)cmp;
}

/* 初始化 S1 对应的 MCPWM 输出链路。 */
static void Servo_S1_Init(void)
{
    mcpwm_timer_handle_t timer = NULL;

    mcpwm_timer_config_t timer_config = {
        .group_id = SERVO_TIMER_GROUP_ID,
        .clk_src = MCPWM_TIMER_CLK_SRC_DEFAULT,
        .resolution_hz = SERVO_TIMEBASE_RESOLUTION_HZ,
        .period_ticks = SERVO_TIMEBASE_PERIOD,
        .count_mode = MCPWM_TIMER_COUNT_MODE_UP,
    };
    ESP_ERROR_CHECK(mcpwm_new_timer(&timer_config, &timer));

    mcpwm_oper_handle_t oper = NULL;
    mcpwm_operator_config_t operator_config = {
        .group_id = SERVO_TIMER_GROUP_ID,
    };
    ESP_ERROR_CHECK(mcpwm_new_operator(&operator_config, &oper));
    ESP_ERROR_CHECK(mcpwm_operator_connect_timer(oper, timer));

    mcpwm_comparator_config_t comparator_config = {
        .flags.update_cmp_on_tez = true,
    };
    ESP_ERROR_CHECK(
        mcpwm_new_comparator(oper, &comparator_config, &comparator_S1)
    );

    mcpwm_gen_handle_t generator = NULL;
    mcpwm_generator_config_t generator_config = {
        .gen_gpio_num = SERVO_GPIO_S1,
    };
    ESP_ERROR_CHECK(mcpwm_new_generator(oper, &generator_config, &generator));

    uint32_t initial_compare =
        Servo_S1_Angle_To_Compare(SERVO_S1_DEF_ANGLE);
    ESP_ERROR_CHECK(
        mcpwm_comparator_set_compare_value(comparator_S1, initial_compare)
    );

    /* 计数器到周期起点时输出高电平，到比较值时输出低电平。 */
    ESP_ERROR_CHECK(mcpwm_generator_set_action_on_timer_event(
        generator,
        MCPWM_GEN_TIMER_EVENT_ACTION(
            MCPWM_TIMER_DIRECTION_UP,
            MCPWM_TIMER_EVENT_EMPTY,
            MCPWM_GEN_ACTION_HIGH
        )
    ));

    ESP_ERROR_CHECK(mcpwm_generator_set_action_on_compare_event(
        generator,
        MCPWM_GEN_COMPARE_EVENT_ACTION(
            MCPWM_TIMER_DIRECTION_UP,
            comparator_S1,
            MCPWM_GEN_ACTION_LOW
        )
    ));

    ESP_ERROR_CHECK(mcpwm_timer_enable(timer));
    ESP_ERROR_CHECK(mcpwm_timer_start_stop(timer, MCPWM_TIMER_START_NO_STOP));
}

/* 设置 S1 舵机角度。原教程对 S1 做了角度方向取反。 */
static void Servo_S1_Set_Angle(int8_t angle)
{
    int8_t angle_servo = -angle;

    if (angle_servo > SERVO_S1_MAX_ANGLE) angle_servo = SERVO_S1_MAX_ANGLE;
    if (angle_servo < SERVO_S1_MIN_ANGLE) angle_servo = SERVO_S1_MIN_ANGLE;

    uint32_t compare = Servo_S1_Angle_To_Compare(angle_servo);
    ESP_ERROR_CHECK(
        mcpwm_comparator_set_compare_value(comparator_S1, compare)
    );
}

void app_main(void)
{
    ESP_LOGI(TAG, "PWM servo example start");
    Servo_S1_Init();

    vTaskDelay(pdMS_TO_TICKS(1000));

    while (1) {
        Servo_S1_Set_Angle(-90);
        vTaskDelay(pdMS_TO_TICKS(1000));

        Servo_S1_Set_Angle(90);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
