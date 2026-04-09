// src file: hardware_init.c
#include "hardware_init.h"
#include "lks32mc45x_gpio.h"
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */


void Clock_Init(void)
{
    SYS_InitTypeDef SYS_InitStruct;

    SYS_StructInit (&SYS_InitStruct);
    SYS_InitStruct.PLL_SrcSel = SYS_PLLSRSEL_RCH;
    SYS_InitStruct.PLL_DivSel = BIT0|BIT1|BIT2|BIT3|BIT4|BIT5|BIT6|BIT7;
    SYS_InitStruct.Clk_Sel = CLK_SEL_PLL;
    SYS_InitStruct.WDT_Ena = DISABLE;
    /* USER CODE BEGIN Clock_Init */
    
    /* USER CODE END Clock_Init */
    SYS_Init(&SYS_InitStruct);
    /* Ê¹ÄÜFPU */
    SCB->CPACR = 0xf << 20;
}

void Common_GPIOInit(void)
{

    /* USER CODE BEGIN Common_GPIOInit */
    
    /* USER CODE END Common_GPIOInit */
}
//////////////////////////////////////////////////////////////////////////

void SystemInit(void)
{
    Clock_Init();
}

void SoftDelay(u32 cnt)
{
    for(u32 i = 0; i < cnt; i++)
    {
    }
}


/*************** (C) COPYRIGHT LINKO SEMICONDUCTOR *****END OF FILE**************/

