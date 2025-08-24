/*
 * check_RAM_size.c
 *
 *  Created on: Aug 21, 2025
 *      Author: hedg
 */

#include "check_RAM_size.h"
#include "logger.h"
#include <stdint.h>
#include "stm32f1xx_hal.h"

/* Конфигурация */
#define RAM_BASE 0x20000000U
#define MAX_TEST_KB 128U
#define KB_SIZE 1024U

uint8_t test_address(uint32_t addr) {
    volatile uint32_t *ptr = (volatile uint32_t *)addr;
    const uint32_t test_pattern = 0xA5A55A5A;
    uint32_t original_value = *ptr;

    // Простая запись и чтение
    *ptr = test_pattern;

    // Небольшая задержка вместо барьера
    for (volatile int i = 0; i < 10; i++);

    uint32_t read_back = *ptr;

    // Восстанавливаем значение если нужно
    if (read_back == test_pattern) {
        *ptr = original_value;
        return 1;
    }

    return 0;
}

void check_RAM(void)
{
    LOGI("==========================================");
    LOGI("=== RAM ADDRESS SPACE TEST (1KB STEPS) ===");
    LOGI("==========================================");
    LOGI("Start address: 0x%08lX", RAM_BASE);
    LOGI("Testing up to %lu KB", MAX_TEST_KB);
    LOGI("==========================================");

    uint32_t last_valid_kb = 0;
    uint32_t detected_ram_size = 0;

    for (uint32_t kb = 0; kb < MAX_TEST_KB; kb++) {
        uint32_t addr = RAM_BASE + (kb * KB_SIZE);

        if (test_address(addr)) {
            LOGI("Testing 0x%08lX (%lu KB)... OK", addr, kb);
            last_valid_kb = kb;
            HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET);
			HAL_Delay(1000);
			HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET);
			HAL_Delay(1000);
        } else {
            LOGI("Testing 0x%08lX (%lu KB)... FAIL", addr, kb);
            LOGE("RAM boundary detected at %lu KB!", kb);
            break;
        }

        // Задержка между тестами
        for (volatile int i = 0; i < 50000; i++);
    }

    // Расчет итогового размера
    detected_ram_size = last_valid_kb + 1; // +1 потому что считаем с 0

    LOGI("==========================================");
    LOGI("RAM TEST SUMMARY:");
    LOGI("Last valid address: 0x%08lX", RAM_BASE + (last_valid_kb * KB_SIZE));
    LOGI("Detected RAM size: %lu KB", detected_ram_size);

    // Определяем тип чипа по размеру RAM
    if (detected_ram_size == 20) {
        LOGI("Chip type: Likely original STM32F103C8T6");
    } else if (detected_ram_size == 32) {
        LOGI("Chip type: Likely Chinese clone (GD32/CS32/APM32)");
    } else if (detected_ram_size == 10) {
        LOGI("Chip type: Likely STM32F103C6T6");
    } else {
        LOGI("Chip type: Unknown variant");
    }

    LOGI("==========================================");
}
