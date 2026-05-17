/*
 * device.c
 *
 *  Created on: May 16, 2026
 *      Author: tom
 */
#include <string.h>
#include "config.h"
#include "engine.h"
#include "hmac_sha256.h"

#ifdef MCU_STM32F411
#include "adc.h"
#endif

#define FIRMWARE_START_ADDR    ((uint8_t*)(SCB->VTOR))

#if defined(HAS_ADC_NOISE)
    extern ADC_HandleTypeDef NOISE_ADC_HANDLE;
#elif defined(HAS_RNG)
    extern RNG_HandleTypeDef HRNG_HANDLE;
#endif

extern uint32_t _flash_used_size; // Если CubeIDE не отдает этот символ, мы посчитаем длину как (&_etime - &_text)
extern uint8_t __etext;      /* Конец кода (.text) во Flash */
extern uint8_t _sidata;     /* Начало секции инициализированных данных во Flash */
extern uint8_t _edata;      /* Точка конца данных, если используется старый скрипт */
extern CRC_HandleTypeDef hcrc; // Аппаратный CRC из main.c

/*----------------------------------------------------------------------------*/
static uint32_t calculate_firmware_crc(void) {
    extern uint8_t _sidata;
    extern uint8_t _sdata;
    extern uint8_t _edata;

    uint32_t start_addr     = SCB->VTOR;
    uint32_t sidata_addr    = (uint32_t)&_sidata;
    uint32_t sdata_addr     = (uint32_t)&_sdata;
    uint32_t edata_addr     = (uint32_t)&_edata;

    // ЖЕСТКАЯ КОРРЕКЦИЯ ЗЕРКАЛИРОВАНИЯ:
    // Если таблица векторов указывает на нулевое зеркало (меньше начала Flash 0x08000000),
    // мы насильно переносим её базовый адрес во Flash область.
    if (start_addr < 0x08000000U) {
        start_addr |= 0x08000000U;
    }

    // 1. Считаем чистый размер секции данных в байтах (RAM_END - RAM_START)
    uint32_t data_bytes = edata_addr - sdata_addr;

    // 2. Физический конец прошивки во Flash (FLASH_DATA_START + DATA_BYTES)
    uint32_t end_flash_addr = sidata_addr + data_bytes;

    // Защита: конец прошивки физически не может быть меньше её начала
    if (end_flash_addr <= start_addr) {
        return 0xBAADF00D;
    }

    // 3. Вычисляем общую длину прошивки во Flash в байтах
    uint32_t total_bytes = end_flash_addr - start_addr;

    // 4. Переводим в 32-битные слова (округляем вверх, чтобы захватить хвост)
    size_t words_count = (total_bytes + 3) / 4;

    // Максимальный размер Flash для контроля (512 КБ для F411)
    const size_t max_words = (512 * 1024) / 4;

    // Контроль корректности размера
    if (words_count == 0 || words_count > max_words) {
        return 0xBAADF00D;
    }

    // Аппаратный расчет CRC32 по честным, скорректированным адресам Flash памяти
    return HAL_CRC_Calculate(&hcrc, (uint32_t*)start_addr, words_count);
}

/*----------------------------------------------------------------------------*/
uint32_t random32(void) {
    uint32_t result = 0;

#if defined(HAS_RNG)
    // Использование честного аппаратного крипто-рандома процессора
    if (HAL_RNG_GenerateRandomNumber(&HRNG_HANDLE, &result) != HAL_OK) {
        // Фолбэк на случай аппаратного сбоя RNG
        result = HAL_GetTick() ^ 0xDEADBEEF;
    }

#elif defined(HAS_ADC_NOISE)
    uint32_t adc_val = 0;

    // Включаем разрешение работы трассировки (TRCENA) в CoreDebug
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;

    // Сбрасываем и включаем счетчик циклов DWT CYCCNT
    // В CMSIS маска включения - это самый младший бит (биты управления)
    DWT->CYCCNT = 0;
    DWT->CTRL |= 1U; // Прямая установка бита CYCCNTENA (0-й бит регистра DWT->CTRL)

    for (int i = 0; i < 32; i++) {
        // Запускаем однократное преобразование
        HAL_ADC_Start(&NOISE_ADC_HANDLE);

        // Ждем окончания замера
        if (HAL_ADC_PollForConversion(&NOISE_ADC_HANDLE, 10) == HAL_OK) {
            adc_val = HAL_ADC_GetValue(&NOISE_ADC_HANDLE);
        } else {
            adc_val = HAL_GetTick();
        }

        // Принудительно останавливаем АЦП для сброса регистра DR
        HAL_ADC_Stop(&NOISE_ADC_HANDLE);

        // Младший шумный бит АЦП
        uint8_t noise_bit = adc_val & 0x01;

        // Подмешиваем младший бит текущего такта процессора (джиттер)
        noise_bit ^= (DWT->CYCCNT & 0x01);

        // Заталкиваем бит в результирующее слово
        result |= (uint32_t)(noise_bit << i);

        // Микрозадержка, чтобы внутренний конденсатор АЦП успел среагировать
        for (volatile int delay = 0; delay < 100; delay++);
    }
#endif

    return result;
}
void check_and_init_master_key(uint8_t *key_buffer, size_t buffer_size) {
    if (buffer_size < MASTER_KEY_SIZE) {
        return;
    }

    uint32_t *flash_ptr = (uint32_t*)FLASH_KEY_ADDRESS;
    uint32_t fw_crc = calculate_firmware_crc();

    // 1. ПЕРВОЕ ВКЛЮЧЕНИЕ: Генерируем ключ и модифицируем его через CRC
    if (*flash_ptr == 0xFFFFFFFF) {
        uint32_t tmp_key[STORAGE_WORDS_COUNT];

        // Генерируем чистый случайный ключ
        for (size_t i = 0; i < STORAGE_WORDS_COUNT; i++) {
            tmp_key[i] = random32();
        }

        // Подмешиваем CRC32 прошивки в каждое слово ключа (или только в первое)
        for (size_t i = 0; i < STORAGE_WORDS_COUNT; i++) {
            tmp_key[i] ^= fw_crc;
        }

        // Записываем модифицированный ключ во Flash
        HAL_FLASH_Unlock();

        FLASH_EraseInitTypeDef EraseInitStruct;
        uint32_t erase_error = 0;

    #if defined(FLASH_ERASE_BY_SECTOR)
        EraseInitStruct.TypeErase    = FLASH_TYPEERASE_SECTORS;
        EraseInitStruct.VoltageRange = FLASH_VOLTAGE_RANGE_3;
        EraseInitStruct.Sector       = FLASH_SECTOR_ID;
        EraseInitStruct.NbSectors    = 1;
    #elif defined(FLASH_ERASE_BY_PAGE)
        EraseInitStruct.TypeErase    = FLASH_TYPEERASE_PAGES;
        #if defined(MCU_STM32F103)
            EraseInitStruct.PageAddress = FLASH_KEY_ADDRESS;
        #else
            EraseInitStruct.Page        = (FLASH_KEY_ADDRESS - FLASH_BASE) / FLASH_PAGE_SIZE;
        #endif
        EraseInitStruct.NbPages      = 1;
    #endif

        if (HAL_FLASHEx_Erase(&EraseInitStruct, &erase_error) == HAL_OK) {
            for (size_t i = 0; i < STORAGE_WORDS_COUNT; i++) {
                HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, FLASH_KEY_ADDRESS + (i * sizeof(uint32_t)), tmp_key[i]);
            }
        }

        HAL_FLASH_Lock();

        // Возвращаем в RAM чистый ключ (убираем CRC обратно)
        for (size_t i = 0; i < STORAGE_WORDS_COUNT; i++) {
            tmp_key[i] ^= fw_crc;
        }
        memcpy(key_buffer, (uint8_t*)tmp_key, MASTER_KEY_SIZE);
    }
    else {
        // 2. ПОВТОРНЫЕ ВКЛЮЧЕНИЯ: Восстанавливаем ключ на основе текущего CRC
        uint32_t loaded_key[STORAGE_WORDS_COUNT];

        // Читаем из Flash зашифрованный ключ
        memcpy(loaded_key, (uint8_t*)FLASH_KEY_ADDRESS, MASTER_KEY_SIZE);

        // Расшифровываем его с помощью текущего CRC32
        for (size_t i = 0; i < STORAGE_WORDS_COUNT; i++) {
            loaded_key[i] ^= fw_crc;
        }

        // Отдаем восстановленный ключ в RAM
        // Если прошивка была изменена, fw_crc будет другим, ключ восстановится неверно,
        // и токен выдаст удаленному серверу мусор вместо правильного hmac-secret.
        memcpy(key_buffer, (uint8_t*)loaded_key, MASTER_KEY_SIZE);
    }
}
