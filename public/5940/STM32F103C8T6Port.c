/*!
 *****************************************************************************
 @file:    STM32F103C8T6Port.c
 @author:  NONOOZ
 @brief:   The port for STM'STM32F103C8T6 board.
 -----------------------------------------------------------------------------
*****************************************************************************/

#include <AD5940.h>
#include "spi.h"
#include "gpio.h"
volatile static uint32_t ucInterrupted = 0;       /* Flag to indicate interrupt occurred */

/**
	@brief Using SPI to transmit N bytes and return the received bytes. This function targets to 
         provide a more efficient way to transmit/receive data.
	@param pSendBuffer :{0 - 0xFFFFFFFF}
      - Pointer to the data to be sent.
	@param pRecvBuff :{0 - 0xFFFFFFFF}
      - Pointer to the buffer used to store received data.
	@param length :{0 - 0xFFFFFFFF}
      - Data length in SendBuffer.
	@return None.
**/
void AD5940_ReadWriteNBytes(unsigned char *pSendBuffer,unsigned char *pRecvBuff,unsigned long length)
{
 HAL_SPI_TransmitReceive(&hspi1, pSendBuffer, pRecvBuff, length, HAL_MAX_DELAY);
}

void AD5940_CsClr(void)
{
 HAL_GPIO_WritePin(GPIOA,cs5940_Pin,GPIO_PIN_RESET);
}

void AD5940_CsSet(void)
{
 HAL_GPIO_WritePin(GPIOA,cs5940_Pin,GPIO_PIN_SET);
}

void AD5940_RstSet(void)
{
 HAL_GPIO_WritePin(GPIOA,reset5940_Pin,GPIO_PIN_SET);
}

void AD5940_RstClr(void)
{
 HAL_GPIO_WritePin(GPIOA,reset5940_Pin,GPIO_PIN_RESET);
}

   void AD5940_Delay10us(uint32_t time)
{
  if (time == 0)
    return;

  uint32_t delay_ms = time / 100;
  uint32_t remaining_us = (time % 100) * 10;

  if (delay_ms > 0)
    HAL_Delay(delay_ms);

  if (remaining_us > 0)
    HAL_Delay(1);  // Delay at least 1 ms to ensure microseconds delay

  // Additional delay for remaining microseconds
  if (remaining_us > 1)
    HAL_Delay(remaining_us / 1000);
}
uint32_t AD5940_GetMCUIntFlag(void)
{
   return ucInterrupted;
}

uint32_t AD5940_ClrMCUIntFlag(void)
{
 __HAL_GPIO_EXTI_CLEAR_FLAG(GPIO_PIN_0);//修改，还需要配置中断
   ucInterrupted = 0;
   return 1;
}

/* Functions that used to initialize MCU platform */

uint32_t AD5940_MCUResourceInit(void *pCfg)
{

  
  /* Step1, initialize SPI peripheral and its GPIOs for CS/RST */
  MX_GPIO_Init();
  HAL_SPI_MspInit(&hspi1);

  MX_SPI1_Init();
  /* Enable SPI clock */
  HAL_NVIC_EnableIRQ(EXTI0_IRQn);
//  HAL_NVIC_SetPriority(EXTI0_IRQn, 0, 0);
  AD5940_CsSet();
  AD5940_RstSet();
  return 0;
}

/* MCU related external line interrupt service routine */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
  if(GPIO_Pin == GPIO_PIN_0)
  {
    ucInterrupted = 1;
  } 
}


