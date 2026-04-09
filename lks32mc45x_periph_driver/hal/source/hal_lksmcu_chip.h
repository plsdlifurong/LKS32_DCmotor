#ifndef __HAL_lksmcu_CHIP__
#define __HAL_lksmcu_CHIP__

#include "lks32mc45x.h"
#ifndef LKS32MC45X
#define LKS32MC45X
#endif

#ifndef MCPWM0_IRQn
#define MCPWM0_IRQn MCPWM00_IRQn
#endif
#ifndef MCPWM1_IRQn
#define MCPWM1_IRQn MCPWM10_IRQn
#endif
// 中断列表
#ifndef HAL_MCPWM_Mcpwm0Interrupt
#define HAL_MCPWM_Mcpwm0Interrupt MCPWM00_IRQHandler
#endif
#ifndef HAL_MCPWM_Mcpwm1Interrupt
#define HAL_MCPWM_Mcpwm1Interrupt MCPWM10_IRQHandler
#endif

#ifndef HAL_TIMER_Timer0Interrupt
#define HAL_TIMER_Timer0Interrupt TIMER0_IRQHandler // timer0的中断函数
#endif
#ifndef HAL_TIMER_Timer1Interrupt
#define HAL_TIMER_Timer1Interrupt TIMER1_IRQHandler // timer1的中断函数
#endif
#ifndef HAL_TIMER_Timer2Interrupt
#define HAL_TIMER_Timer2Interrupt TIMER2_IRQHandler // timer0的中断函数
#endif
#ifndef HAL_TIMER_Timer3Interrupt
#define HAL_TIMER_Timer3Interrupt TIMER3_IRQHandler // timer1的中断函数
#endif
#ifndef HAL_TIMER_Timer4Interrupt
#define HAL_TIMER_Timer4Interrupt TIMER4_IRQHandler // timer1的中断函数
#endif

#define HAL_OPA_READ_GAIN(GAIN_x, res) (GAIN_x == HAL_OPA_GAIN_HIGH ? (160.0f / (10.0f + (float)res)) : (GAIN_x == HAL_OPA_GAIN_MEDIUM) ? (80.0f / (10.0f + (float)res)) \
                                                                                                                                        : (40.0f / (10.0f + (float)res))) // 上电后的默认时钟频率

#define HAL_INIT_DEFAULE_MCLK    192000000 // 上电后的默认时钟频率
#define HAL_INIT_DEFAULE_MCLK_US 192       // 上电后的默认时钟1uS分频系数
#define HAL_INIT_DEFAULE_MCLK_MS 192000    // 上电后的默认时钟1mS分频系数
#endif
