/**
  ******************************************************************************
  * File Name          : main.c
  * Date               : 09/10/2014 11:13:03
  * Description        : Main program body
  ******************************************************************************
  *
  * COPYRIGHT(c) 2014 STMicroelectronics
  *
  * Redistribution and use in source and binary forms, with or without modification,
  * are permitted provided that the following conditions are met:
  *   1. Redistributions of source code must retain the above copyright notice,
  *      this list of conditions and the following disclaimer.
  *   2. Redistributions in binary form must reproduce the above copyright notice,
  *      this list of conditions and the following disclaimer in the documentation
  *      and/or other materials provided with the distribution.
  *   3. Neither the name of STMicroelectronics nor the names of its contributors
  *      may be used to endorse or promote products derived from this software
  *      without specific prior written permission.
  *
  * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
  * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
  * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
  * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
  * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
  * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
  * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
  * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
  * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
  * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
  *
  ******************************************************************************
  */

 
#include "example.h"
#include "example_usart.h"
#include "L6470.h"


/**
  * @defgroup   MotionControl
  * @{
  */

/**
  * @addtogroup BSP
  * @{
  */

/**
  * @}
  */ /* End of BSP */

/**
  * @addtogroup MicrosteppingMotor_Example
  * @{
  */

/**
  * @defgroup   ExampleTypes
  * @{
  */

//#define MICROSTEPPING_MOTOR_EXAMPLE        //!< Uncomment to performe the standalone example
#define MICROSTEPPING_MOTOR_USART_EXAMPLE  //!< Uncomment to performe the USART example
#if ((defined (MICROSTEPPING_MOTOR_EXAMPLE)) && (defined (MICROSTEPPING_MOTOR_USART_EXAMPLE)))
  #error "Please select an option only!"
#elif ((!defined (MICROSTEPPING_MOTOR_EXAMPLE)) && (!defined (MICROSTEPPING_MOTOR_USART_EXAMPLE)))
  #error "Please select an option!"
#endif
#if (defined (MICROSTEPPING_MOTOR_USART_EXAMPLE) && (!defined (NUCLEO_USE_USART)))
  #error "Please define "NUCLEO_USE_USART" in "stm32fxxx_x-nucleo-ihm02a1.h"!"
#endif

/**
  * @}
  */ /* End of ExampleTypes */

/**
  * @brief The FW main module
  */
int main(void)
{
  /* NUCLEO board initialization */
  NUCLEO_Board_Init();
  
  /* X-NUCLEO-IHM02A1 initialization */
  BSP_Init();
  
#ifdef NUCLEO_USE_USART
  /* Transmit the initial message to the PC via UART */
  USART_TxWelcomeMessage();
  	USART_Transmit(&huart2, " X-CUBE-SPN2 v1.0.0\n\r");
#endif
  
#if defined (MICROSTEPPING_MOTOR_EXAMPLE)
  /* Perform a batch commands for X-NUCLEO-IHM02A1 */
  MicrosteppingMotor_Example_01();
  
  /* Infinite loop */
  while (1);
#elif defined (MICROSTEPPING_MOTOR_USART_EXAMPLE)
  /* Fill the L6470_DaisyChainMnemonic structure */
  Fill_L6470_DaisyChainMnemonic();
	
	/*Initialize the motor parameters */
	Motor_Param_Reg_Init();

  /*Initialize PB4*/
  GPIO_InitTypeDef GPIO_InitStruct1;
  GPIO_InitStruct1.Pin = GPIO_PIN_4;
  GPIO_InitStruct1.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct1.Pull = GPIO_PULLDOWN;
  GPIO_InitStruct1.Speed = GPIO_SPEED_FAST;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct1);

  /*Initialize PB6*/
  GPIO_InitTypeDef GPIO_InitStruct2;
  GPIO_InitStruct2.Pin = GPIO_PIN_6;
  GPIO_InitStruct2.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct2.Pull = GPIO_PULLDOWN;
  GPIO_InitStruct2.Speed = GPIO_SPEED_FAST;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct2);
  //HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_RESET);

  /*Initialize PB8*/
  GPIO_InitTypeDef GPIO_InitStruct3;
  GPIO_InitStruct3.Pin = GPIO_PIN_8;
  GPIO_InitStruct3.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct3.Pull = GPIO_PULLDOWN;
  GPIO_InitStruct3.Speed = GPIO_SPEED_FAST;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct3);

  /*Initialize PB9*/
  GPIO_InitTypeDef GPIO_InitStruct4;
  GPIO_InitStruct4.Pin = GPIO_PIN_9;
  GPIO_InitStruct4.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct4.Pull = GPIO_PULLDOWN;
  GPIO_InitStruct4.Speed = GPIO_SPEED_FAST;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct4);

  /*Interrupt Initialization*/
  HAL_NVIC_SetPriority(EXTI4_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI4_IRQn);
  HAL_NVIC_SetPriority(EXTI9_5_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI9_5_IRQn);

  /* Initialize ADC */
  MX_ADC1_Init();

  /* Initialize Potentiometer ADC Pin (Motor1 Control): PA1 */
  GPIO_InitTypeDef GPIO_InitStruct5;
  GPIO_InitStruct5.Pin = GPIO_PIN_1;
  GPIO_InitStruct5.Mode = GPIO_MODE_ANALOG;
  GPIO_InitStruct5.Pull = GPIO_NOPULL;
  GPIO_InitStruct5.Speed = GPIO_SPEED_FAST;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct5);

  /* Initialize Potentiometer ADC Pin (Motor0 Control): PA0 */
  GPIO_InitTypeDef GPIO_InitStruct6;
  GPIO_InitStruct6.Pin = GPIO_PIN_0;
  GPIO_InitStruct6.Mode = GPIO_MODE_ANALOG;
  GPIO_InitStruct6.Pull = GPIO_NOPULL;
  GPIO_InitStruct6.Speed = GPIO_SPEED_FAST;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct6);

  /* Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.*/
  ADC_ChannelConfTypeDef sConfig;
  sConfig.Channel = ADC_CHANNEL_1;
  sConfig.Rank = 1;
  sConfig.SamplingTime = ADC_SAMPLETIME_3CYCLES;

  ADC_ChannelConfTypeDef sConfig2;
  sConfig2.Channel = ADC_CHANNEL_0;
  sConfig2.Rank = 1;
  sConfig2.SamplingTime = ADC_SAMPLETIME_3CYCLES;

  /*Start Motors and Define Speed Levels*/
  int LOW_SPEED = 2500;
  int HIGH_SPEED = 5000;

  /* Infinite loop */
  while (1)
  {
    /* Potentiometer */
    HAL_ADC_ConfigChannel(&hadc1, &sConfig); // set the ADC configuration for the potentiomenter attached to PA1
    HAL_ADC_Start(&hadc1);
    HAL_ADC_PollForConversion(&hadc1, 10);
    uint32_t pot_value_motor0 = HAL_ADC_GetValue(&hadc1);
    HAL_ADC_Stop(&hadc1);

    HAL_ADC_ConfigChannel(&hadc1, &sConfig2); // set the ADC configuration for the potentiomenter attached to PA0
    HAL_ADC_Start(&hadc1);
    HAL_ADC_PollForConversion(&hadc1, 10);
    uint32_t pot_value_motor1 = HAL_ADC_GetValue(&hadc1);
    HAL_ADC_Stop(&hadc1);

    /* Convert ADC Values to Voltage and Output Both for both Potentiometers */
    uint32_t voltage_mv0 = (pot_value_motor0 * 3300.0) / 255.0; // Voltage in mV
    uint32_t voltage_mv1 = (pot_value_motor1 * 3300.0) / 255.0; // Voltage in mV
    char str[100];
    sprintf(str, "ADC Value 0: %lu,     Voltage 0: %lu.%03lu V                  ADC Value 1: %lu,     Voltage 1: %lu.%03lu V\r\n", pot_value_motor0, voltage_mv0 / 1000, voltage_mv0 % 1000, pot_value_motor1, voltage_mv1 / 1000, voltage_mv1 % 1000);
    HAL_UART_Transmit(&huart2, (uint8_t *)str, strlen(str), HAL_MAX_DELAY);

    /* Make Changes to Motor0 */
    if (pot_value_motor0 <= 51){ // X- High Speed
      motor0_direction = 0;
      L6470_Run(0, motor0_direction, HIGH_SPEED);
      for(int i = 0; i < 50000; i++){}
    }
    else if (pot_value_motor0 <= 102){ // X- Low Speed
      motor0_direction = 0;
      L6470_Run(0, motor0_direction, LOW_SPEED);
      for(int i = 0; i < 50000; i++){}
    }
    else if (pot_value_motor0 <= 153){ // X STOP
      L6470_HardStop(0);
    }
    else if (pot_value_motor0 <= 204){ // X+ Low Speed
      motor0_direction = 1;
      L6470_Run(0, motor0_direction, LOW_SPEED);
      for(int i = 0; i < 50000; i++){}
    }
    else { // X+ High Speed
      motor0_direction = 1;
      L6470_Run(0, motor0_direction, HIGH_SPEED);
      for(int i = 0; i < 50000; i++){}
    }

    //int multiplyer

    /* Make Changes to Motor1 */
    if (pot_value_motor1 <= 51){ // Y- High Speed
      motor1_direction = 0;
      L6470_Run(1, motor1_direction, 15610);
      for(int i = 0; i < 50000; i++){}
    }
    else if (pot_value_motor1 <= 102){ // Y- Low Speed
      motor1_direction = 0;
      L6470_Run(1, motor1_direction, 7500);
      for(int i = 0; i < 50000; i++){}
    }
    else if (pot_value_motor1 <= 153){ // Y STOP
      L6470_HardStop(1);
    }
    else if (pot_value_motor1 <= 204){ // Y+ Low Speed
      motor1_direction = 1;
      L6470_Run(1, motor1_direction, 7500);
      for(int i = 0; i < 50000; i++){}
    }
    else { // Y+ High Speed
      motor1_direction = 1;
      L6470_Run(1, motor1_direction, 15610);
      for(int i = 0; i < 50000; i++){}
    }

    /* Check if any Application Command for L6470 has been entered by USART */
    USART_CheckAppCmd();
  }
#endif
}

#ifdef USE_FULL_ASSERT

/**
   * @brief Reports the name of the source file and the source line number
   * where the assert_param error has occurred.
   * @param file: pointer to the source file name
   * @param line: assert_param error line source number
   * @retval None
   */
void assert_failed(uint8_t* file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
    ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */

}

#endif

/**
  * @}
  */ /* End of MicrosteppingMotor_Example */

/**
  * @}
  */ /* End of MotionControl */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
