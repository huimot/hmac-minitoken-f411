/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : usbd_custom_hid_if.c
  * @version        : v1.0_Cube
  * @brief          : USB Device Custom HID interface file.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "usbd_custom_hid_if.h"

/* USER CODE BEGIN INCLUDE */
#include "config.h"
#include "hmac_sha256.h"
#include "usbd_customhid.h" // КРИТИЧНО: без этого он не поймет макросы буфера USB
/* USER CODE END INCLUDE */

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/

/* USER CODE BEGIN PV */
/* Private variables ---------------------------------------------------------*/

/* USER CODE END PV */

/** @addtogroup STM32_USB_OTG_DEVICE_LIBRARY
  * @brief Usb device.
  * @{
  */

/** @addtogroup USBD_CUSTOM_HID
  * @{
  */

/** @defgroup USBD_CUSTOM_HID_Private_TypesDefinitions USBD_CUSTOM_HID_Private_TypesDefinitions
  * @brief Private types.
  * @{
  */

/* USER CODE BEGIN PRIVATE_TYPES */

/* USER CODE END PRIVATE_TYPES */

/**
  * @}
  */

/** @defgroup USBD_CUSTOM_HID_Private_Defines USBD_CUSTOM_HID_Private_Defines
  * @brief Private defines.
  * @{
  */

/* USER CODE BEGIN PRIVATE_DEFINES */

/* USER CODE END PRIVATE_DEFINES */

/**
  * @}
  */

/** @defgroup USBD_CUSTOM_HID_Private_Macros USBD_CUSTOM_HID_Private_Macros
  * @brief Private macros.
  * @{
  */

/* USER CODE BEGIN PRIVATE_MACRO */

/* USER CODE END PRIVATE_MACRO */

/**
  * @}
  */

/** @defgroup USBD_CUSTOM_HID_Private_Variables USBD_CUSTOM_HID_Private_Variables
  * @brief Private variables.
  * @{
  */

/** Usb HID report descriptor. */
__ALIGN_BEGIN static uint8_t CUSTOM_HID_ReportDesc_FS[USBD_CUSTOM_HID_REPORT_DESC_SIZE] __ALIGN_END =
{
  /* USER CODE BEGIN 0 */
		  0x06, 0x00, 0xFF,  // 1, 2, 3    - USAGE_PAGE (Vendor Defined)
		  0x09, 0x01,        // 4, 5       - USAGE (Vendor Usage 1)
		  0xA1, 0x01,        // 6, 7       - COLLECTION (Application)

		  // OUT-репорт (От компа к девайсу): 1 байт ID + 63 байта данных = 64 байта
		  0x85, 0x01,        // 8, 9       - REPORT_ID (1)
		  0x09, 0x02,        // 10, 11     - USAGE (Vendor Usage 2)
		  0x15, 0x00,        // 12, 13     - LOGICAL_MINIMUM (0)
		  0x26, 0xFF, 0x00,  // 14, 15, 16 - LOGICAL_MAXIMUM (255)
		  0x75, 0x08,        // 17, 18     - REPORT_SIZE (8 бит)
		  0x95, 0x3F,        // 19, 20     - REPORT_COUNT (63 элемента)
		  0x91, 0x02,        // 21, 22     - OUTPUT (Data,Var,Abs)

		  // IN-репорт (От девайса к компу): 1 байт ID + 63 байта данных = 64 байта
		  0x85, 0x02,        // 23, 24     - REPORT_ID (2)
		  0x09, 0x03,        // 25, 26     - USAGE (Vendor Usage 3)
		  0x81, 0x02,        // 27, 28     - INPUT (Data,Var,Abs) — наследует SIZE и COUNT сверху
  /* USER CODE END 0 */
  0xC0    /*     END_COLLECTION	             */
};

/* USER CODE BEGIN PRIVATE_VARIABLES */

/* USER CODE END PRIVATE_VARIABLES */

/**
  * @}
  */

/** @defgroup USBD_CUSTOM_HID_Exported_Variables USBD_CUSTOM_HID_Exported_Variables
  * @brief Public variables.
  * @{
  */
extern USBD_HandleTypeDef hUsbDeviceFS;

/* USER CODE BEGIN EXPORTED_VARIABLES */

/* USER CODE END EXPORTED_VARIABLES */
/**
  * @}
  */

/** @defgroup USBD_CUSTOM_HID_Private_FunctionPrototypes USBD_CUSTOM_HID_Private_FunctionPrototypes
  * @brief Private functions declaration.
  * @{
  */

static int8_t CUSTOM_HID_Init_FS(void);
static int8_t CUSTOM_HID_DeInit_FS(void);
static int8_t CUSTOM_HID_OutEvent_FS(uint8_t event_idx, uint8_t state);

/**
  * @}
  */

USBD_CUSTOM_HID_ItfTypeDef USBD_CustomHID_fops_FS =
{
  CUSTOM_HID_ReportDesc_FS,
  CUSTOM_HID_Init_FS,
  CUSTOM_HID_DeInit_FS,
  CUSTOM_HID_OutEvent_FS
};

/** @defgroup USBD_CUSTOM_HID_Private_Functions USBD_CUSTOM_HID_Private_Functions
  * @brief Private functions.
  * @{
  */

/* Private functions ---------------------------------------------------------*/

/**
  * @brief  Initializes the CUSTOM HID media low layer
  * @retval USBD_OK if all operations are OK else USBD_FAIL
  */
static int8_t CUSTOM_HID_Init_FS(void)
{
  /* USER CODE BEGIN 4 */
	  extern USBD_HandleTypeDef hUsbDeviceFS;

	  // Насильно заставляем USB-контроллер открыть конечную точку на прием первого пакета
	  USBD_CUSTOM_HID_ReceivePacket(&hUsbDeviceFS);

	  return (USBD_OK);
  /* USER CODE END 4 */
}

/**
  * @brief  DeInitializes the CUSTOM HID media low layer
  * @retval USBD_OK if all operations are OK else USBD_FAIL
  */
static int8_t CUSTOM_HID_DeInit_FS(void)
{
  /* USER CODE BEGIN 5 */
  return (USBD_OK);
  /* USER CODE END 5 */
}

/**
  * @brief  Manage the CUSTOM HID class events
  * @param  event_idx: Event index
  * @param  state: Event state
  * @retval USBD_OK if all operations are OK else USBD_FAIL
  */
static int8_t CUSTOM_HID_OutEvent_FS(uint8_t event_idx, uint8_t state)
{
  /* USER CODE BEGIN 6 */
	  UNUSED(event_idx);
	  UNUSED(state);

	  extern USBD_HandleTypeDef hUsbDeviceFS;
	  extern uint8_t master_key[MASTER_KEY_SIZE];

	  // Буфер ответа: 1 байт Report ID (0x02) + 32 байта под HMAC-SHA256 секрет
	  static uint8_t tx_buffer[1 + 32] = {0};

	  // Вытаскиваем указатель на реальный 64-байтный буфер с данными от компа
	  USBD_CUSTOM_HID_HandleTypeDef *hhid = (USBD_CUSTOM_HID_HandleTypeDef*)hUsbDeviceFS.pClassData;

	  if (hhid != NULL)
	  {
	      uint8_t *usb_rx_data = hhid->Report_buf;

	      // Проверяем первый байт буфера — это наш входящий Report ID = 1
	      if (usb_rx_data[0] == 0x01)
	      {
	          tx_buffer[0] = 0x02; // Выставляем исходящий Report ID

	          // Считаем HMAC-SHA256 от имени пула.
	          // Ключ: master_key (длина MASTER_KEY_SIZE)
	          // Входные данные: имя пула начинается со 2-го байта буфера приемника (&usb_rx_data[1])
	          // Длина входных данных: 63 байта (64 - 1 байт ID)
	          // Выходной буфер: пишем секрет со второго байта (&tx_buffer[1]), размер 32 байта
	          hmac_sha256(master_key, MASTER_KEY_SIZE,
	                      &usb_rx_data[1], (USB_HID_REPORT_SIZE - 1),
	                      &tx_buffer[1], 32);

	          // Отправляем 33 байта обратно по USB-шине в компьютер
	          USBD_CUSTOM_HID_SendReport(&hUsbDeviceFS, tx_buffer, sizeof(tx_buffer));
	      }
	  }

	  /* Открываем конечную точку на прием следующего пакета */
	  if (USBD_CUSTOM_HID_ReceivePacket(&hUsbDeviceFS) != (uint8_t)USBD_OK)
	  {
	      return -1;
	  }

	  return (USBD_OK);
  /* USER CODE END 6 */
}

/* USER CODE BEGIN 7 */
/**
  * @brief  Send the report to the Host
  * @param  report: The report to be sent
  * @param  len: The report length
  * @retval USBD_OK if all operations are OK else USBD_FAIL
  */
/*
static int8_t USBD_CUSTOM_HID_SendReport_FS(uint8_t *report, uint16_t len)
{
  return USBD_CUSTOM_HID_SendReport(&hUsbDeviceFS, report, len);
}
*/
/* USER CODE END 7 */

/* USER CODE BEGIN PRIVATE_FUNCTIONS_IMPLEMENTATION */

/* USER CODE END PRIVATE_FUNCTIONS_IMPLEMENTATION */
/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

