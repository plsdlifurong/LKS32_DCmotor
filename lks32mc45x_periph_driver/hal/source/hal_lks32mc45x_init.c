
#include "hal_lks32mc45x.h" // Device header
void HAL_INIT_SysInit(void)
{
    IWDG_CFG       = 0x3c00;
    SCB->CPACR     = 0xf << 20;  // 使能FPU
    SYS_WR_PROTECT = 0x7a83;     /* 解除系统寄存器写保护 */
    SYS_AFE_REG5 |= BIT15;       /* BIT15:PLLPDN */
    SYS_CLK_CFG    = 0x000001ff; /* BIT8:0: CLK_HS,1:PLL  | BIT[7:0]CLK_DIV  | 1ff对应96M时钟 ; 开启所有时钟*/
    SYS_WR_PROTECT = 0x0;        /*关闭系统寄存器写操作*/
}
