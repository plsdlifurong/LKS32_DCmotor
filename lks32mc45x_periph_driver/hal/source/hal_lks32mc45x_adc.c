/**
 * @file
 * @brief 虚拟实现，用来在芯片之外约束函数运行效果
 */
#include "../include/hal_lksmcu_adc.h"
#include "hal_lks32mc45x.h"

// 虚拟寄存器
static volatile uint8_t adc_soft_reg[3] = {0, 0, 0}; // bit0 adc0使能 bit1 adc1使能 bit2 mcpwm触发 bit3 timer触发 bit4 两段式触发使能

/**
 * @brief 内部使用，更新adc_soft_reg描述的触发配置
 * @param adc_x 使用的ADC模块编号
 */
static void HAL_ADC_UpdateTrig(HAL_ADC_x adc_x)
{
    // bit2 mcpwm触发 bit3 timer触发 bit4 两段式触发使能
    if (HAL_REG_READ_BIT(adc_soft_reg[adc_x], BIT4))
    {
        HAL_REG_SET(HAL_ADC[adc_x]->CFG, BIT12);
        if (HAL_REG_READ_BIT(adc_soft_reg[adc_x], BIT2)) // 两段 mcpwm触发
        {
            switch (adc_x)
            {
                case HAL_ADC_0:
                    HAL_REG_WRITE(HAL_ADC[adc_x]->TRIG, BIT0 | BIT1);
                    break;
                case HAL_ADC_1:
                    HAL_REG_WRITE(HAL_ADC[adc_x]->TRIG, BIT4 | BIT5);
                    break;
                case HAL_ADC_2:
                    HAL_REG_WRITE(HAL_ADC[adc_x]->TRIG, BIT0 | BIT1);
                    break;
                default:
                    break;
            }
        }
        else if (HAL_REG_READ_BIT(adc_soft_reg[adc_x], BIT3)) // 两段 timer触发
        {
            switch (adc_x)
            {
                case HAL_ADC_0:
                    HAL_REG_WRITE(HAL_ADC[adc_x]->TRIG, BIT16 | BIT17);
                    break;
                case HAL_ADC_1:
                    HAL_REG_WRITE(HAL_ADC[adc_x]->TRIG, BIT18 | BIT19);
                    break;
                case HAL_ADC_2:
                    HAL_REG_WRITE(HAL_ADC[adc_x]->TRIG, BIT20 | BIT21);
                    break;
                default:
                    break;
            }
        }
        else // 两段 软件触发
        {
            HAL_REG_WRITE(HAL_ADC[adc_x]->TRIG, 0);
        }
    }
    else
    {
        HAL_REG_RESET(HAL_ADC[adc_x]->CFG, BIT12);
        if (HAL_REG_READ_BIT(adc_soft_reg[adc_x], BIT2)) // 一段 mcpwm触发
        {
            switch (adc_x)
            {
                case HAL_ADC_0:
                    HAL_REG_WRITE(HAL_ADC[adc_x]->TRIG, BIT0);
                    break;
                case HAL_ADC_1:
                    HAL_REG_WRITE(HAL_ADC[adc_x]->TRIG, BIT4);
                    break;
                case HAL_ADC_2:
                    HAL_REG_WRITE(HAL_ADC[adc_x]->TRIG, BIT0);
                    break;
                default:
                    break;
            }
        }
        else if (HAL_REG_READ_BIT(adc_soft_reg[adc_x], BIT3)) // 一段 timer触发
        {
            switch (adc_x)
            {
                case HAL_ADC_0:
                    HAL_REG_WRITE(HAL_ADC[adc_x]->TRIG, BIT16);
                    break;
                case HAL_ADC_1:
                    HAL_REG_WRITE(HAL_ADC[adc_x]->TRIG, BIT18);
                    break;
                case HAL_ADC_2:
                    HAL_REG_WRITE(HAL_ADC[adc_x]->TRIG, BIT20);
                    break;
                default:
                    break;
            }
        }
        else // 一段 软件触发
        {
            HAL_REG_WRITE(HAL_ADC[adc_x]->TRIG, 0);
        }
    }
}
/**
 * @brief 初始化指定的ADC模块
 * @param adc_x 要初始化的ADC模块编号
 */
void HAL_ADC_Reset(HAL_ADC_x adc_x)
{
    // 系统寄存器解锁
    HAL_REG_SYS_UNLOCK();
    switch (adc_x)
    {
        case HAL_ADC_0:
            // SYS_SFT_RST[26] ADC0 数字接口模块软复位信号
            // SYS_SFT_RST[27] ADC1 数字接口模块软复位信号
            // SYS_SFT_RST[28] ADC2 数字接口模块软复位信号
            HAL_REG_SET(SYS_SFT_RST, BIT26);
            HAL_REG_RESET(SYS_SFT_RST, BIT26);
            break;
        case HAL_ADC_1:
            // SYS_SFT_RST[26] ADC0 数字接口模块软复位信号
            // SYS_SFT_RST[27] ADC1 数字接口模块软复位信号
            // SYS_SFT_RST[28] ADC2 数字接口模块软复位信号
            HAL_REG_SET(SYS_SFT_RST, BIT27);
            HAL_REG_RESET(SYS_SFT_RST, BIT27);
            break;
        case HAL_ADC_2:
            // SYS_SFT_RST[26] ADC0 数字接口模块软复位信号
            // SYS_SFT_RST[27] ADC1 数字接口模块软复位信号
            // SYS_SFT_RST[28] ADC2 数字接口模块软复位信号
            HAL_REG_SET(SYS_SFT_RST, BIT28);
            HAL_REG_RESET(SYS_SFT_RST, BIT28);
            break;
        default:
            break;
    }
    // 系统寄存器上锁
    HAL_REG_SYS_LOCK();
}

/**
 * @brief 启用指定的ADC模块
 * @param adc_x 要启用的ADC模块编号
 */
void HAL_ADC_Enable(HAL_ADC_x adc_x)
{
    // 系统寄存器解锁
    HAL_REG_SYS_UNLOCK();

    switch (adc_x)
    {
        case HAL_ADC_0:
            // SYS_CLK_FEN[26] ADC0模块时钟控制信号
            // SYS_CLK_FEN[27] ADC1模块时钟控制信号
            // SYS_CLK_FEN[28] ADC2模块时钟控制信号
            HAL_REG_SET(SYS_CLK_FEN, BIT26);
            break;
        case HAL_ADC_1:
            // SYS_CLK_FEN[26] ADC0模块时钟控制信号
            // SYS_CLK_FEN[27] ADC1模块时钟控制信号
            // SYS_CLK_FEN[28] ADC2模块时钟控制信号
            HAL_REG_SET(SYS_CLK_FEN, BIT27);
            break;
        case HAL_ADC_2:
            // SYS_CLK_FEN[26] ADC0模块时钟控制信号
            // SYS_CLK_FEN[27] ADC1模块时钟控制信号
            // SYS_CLK_FEN[28] ADC2模块时钟控制信号
            HAL_REG_SET(SYS_CLK_FEN, BIT28);
            break;
        default:
            break;
    }
    // SYS_AFE_REG9[15] ADC 使能
    HAL_REG_SET(SYS_AFE_REG9, BIT15);
    // 系统寄存器上锁
    HAL_REG_SYS_LOCK();
}

/**
 * @brief 禁用指定的ADC模块
 * @param adc_x 要禁用的ADC模块编号
 */
void HAL_ADC_Disable(HAL_ADC_x adc_x)
{
    // 系统寄存器解锁
    HAL_REG_SYS_UNLOCK();

    switch (adc_x)
    {
        case HAL_ADC_0:
            // SYS_CLK_FEN[26] ADC0模块时钟控制信号
            // SYS_CLK_FEN[27] ADC1模块时钟控制信号
            // SYS_CLK_FEN[28] ADC2模块时钟控制信号
            HAL_REG_RESET(SYS_CLK_FEN, BIT26);
            break;
        case HAL_ADC_1:
            // SYS_CLK_FEN[26] ADC0模块时钟控制信号
            // SYS_CLK_FEN[27] ADC1模块时钟控制信号
            // SYS_CLK_FEN[28] ADC2模块时钟控制信号
            HAL_REG_RESET(SYS_CLK_FEN, BIT27);
            break;
        case HAL_ADC_2:
            // SYS_CLK_FEN[26] ADC0模块时钟控制信号
            // SYS_CLK_FEN[27] ADC1模块时钟控制信号
            // SYS_CLK_FEN[28] ADC2模块时钟控制信号
            HAL_REG_RESET(SYS_CLK_FEN, BIT28);
            break;
        default:
            break;
    }
    if (HAL_REG_READ_BIT(SYS_CLK_FEN, BIT26 | BIT27 | BIT28) == 0)
    {
        // 只有三个adc都关闭的时候才关闭adc的模拟部分
        // SYS_AFE_REG9[15] ADC 使能
        HAL_REG_RESET(SYS_AFE_REG9, BIT15);
    }
    // 系统寄存器上锁
    HAL_REG_SYS_LOCK();
}

/**
 * @brief 获取指定序列号的采样值
 * @param adc_x ADC模块编号
 * @param sequence_x 采样序列号
 * @return 返回对应序列号的采样值
 */
int16_t HAL_ADC_GetSamplingValues(HAL_ADC_x adc_x, HAL_ADC_SAMP_SEQUENCE_x sequence_x)
{
    return HAL_ADC[adc_x]->DAT[sequence_x];
}

/**
 * @brief 设置指定序列号的采样通道
 * @param adc_x ADC模块编号
 * @param sequence_x 采样序列号
 * @param port_x 采样通道端口
 */
void HAL_ADC_SetSamplingChannel(HAL_ADC_x adc_x, HAL_ADC_SAMP_SEQUENCE_x sequence_x, HAL_ADC_PORT_x port_x)
{
    // 只配置PCHN，NCHN默认（内部地）
    switch (sequence_x)
    {
        case HAL_ADC_SAMP_SEQUENCE_0: ///< ADC第0次采样
            HAL_REG_WRITE_BIT(HAL_ADC[adc_x]->PCHN0, 0x000f, port_x);
            break;
        case HAL_ADC_SAMP_SEQUENCE_1: ///< ADC第1次采样
            HAL_REG_WRITE_BIT(HAL_ADC[adc_x]->PCHN0, 0x00f0, port_x << 4);
            break;
        case HAL_ADC_SAMP_SEQUENCE_2: ///< ADC第2次采样
            HAL_REG_WRITE_BIT(HAL_ADC[adc_x]->PCHN0, 0x0f00, port_x << 8);
            break;
        case HAL_ADC_SAMP_SEQUENCE_3: ///< ADC第3次采样
            HAL_REG_WRITE_BIT(HAL_ADC[adc_x]->PCHN0, 0xf000, port_x << 12);
            break;
        case HAL_ADC_SAMP_SEQUENCE_4: ///< ADC第4次采样
            HAL_REG_WRITE_BIT(HAL_ADC[adc_x]->PCHN1, 0x000f, port_x);
            break;
        case HAL_ADC_SAMP_SEQUENCE_5: ///< ADC第5次采样
            HAL_REG_WRITE_BIT(HAL_ADC[adc_x]->PCHN1, 0x00f0, port_x << 4);
            break;
        case HAL_ADC_SAMP_SEQUENCE_6: ///< ADC第6次采样
            HAL_REG_WRITE_BIT(HAL_ADC[adc_x]->PCHN1, 0x0f00, port_x << 8);
            break;
        case HAL_ADC_SAMP_SEQUENCE_7: ///< ADC第7次采样
            HAL_REG_WRITE_BIT(HAL_ADC[adc_x]->PCHN1, 0xf000, port_x << 12);
            break;
        case HAL_ADC_SAMP_SEQUENCE_8: ///< ADC第8次采样
            HAL_REG_WRITE_BIT(HAL_ADC[adc_x]->PCHN2, 0x000f, port_x);
            break;
        case HAL_ADC_SAMP_SEQUENCE_9: ///< ADC第9次采样
            HAL_REG_WRITE_BIT(HAL_ADC[adc_x]->PCHN2, 0x00f0, port_x << 4);
            break;
        case HAL_ADC_SAMP_SEQUENCE_10: ///< ADC第10次采样
            HAL_REG_WRITE_BIT(HAL_ADC[adc_x]->PCHN2, 0x0f00, port_x << 8);
            break;
        case HAL_ADC_SAMP_SEQUENCE_11: ///< ADC第11次采样
            HAL_REG_WRITE_BIT(HAL_ADC[adc_x]->PCHN2, 0xf000, port_x << 12);
            break;
        case HAL_ADC_SAMP_SEQUENCE_12: ///< ADC第12次采样
            HAL_REG_WRITE_BIT(HAL_ADC[adc_x]->PCHN3, 0x000f, port_x);
            break;
        case HAL_ADC_SAMP_SEQUENCE_13: ///< ADC第13次采样
            HAL_REG_WRITE_BIT(HAL_ADC[adc_x]->PCHN3, 0x00f0, port_x << 4);
            break;
        case HAL_ADC_SAMP_SEQUENCE_14: ///< ADC第14次采样
            HAL_REG_WRITE_BIT(HAL_ADC[adc_x]->PCHN3, 0x0f00, port_x << 8);
            break;
        case HAL_ADC_SAMP_SEQUENCE_15: ///< ADC第15次采样
            HAL_REG_WRITE_BIT(HAL_ADC[adc_x]->PCHN3, 0xf000, port_x << 12);
            break;
        default:
            break;
    }
}

/**
 * @brief 设置采样数量
 * @param adc_x ADC模块编号
 * @param sample_number 采样数量
 */
void HAL_ADC_SetSamplingQuantity(HAL_ADC_x adc_x, HAL_ADC_SAMP_NUMBER_x sample1_number, HAL_ADC_SAMP_NUMBER_x sample2_number)
{
    // 第一段采样数量为0时，芯片不进行采样
    if (sample1_number == HAL_ADC_SAMP_NUMBER_0)
    {
        sample2_number = HAL_ADC_SAMP_NUMBER_0;
    }
    // 两段采样数量之和不能大于15个
    if (sample1_number + sample2_number > 15)
    {
        sample2_number = (HAL_ADC_SAMP_NUMBER_x)(HAL_ADC_SAMP_NUMBER_15 - sample1_number);
    }
    HAL_REG_WRITE_BIT(HAL_ADC[adc_x]->CHNT, 0x000f, sample1_number);
    HAL_REG_WRITE_BIT(HAL_ADC[adc_x]->CHNT, 0x00f0, sample2_number << 4);
    if (sample2_number)
    {
        HAL_REG_SET(adc_soft_reg[adc_x], BIT4);
    }
    else
    {
        HAL_REG_RESET(adc_soft_reg[adc_x], BIT4);
    }
    HAL_ADC_UpdateTrig(adc_x);
}

/**
 * @brief 设置触发信号
 * @param adc_x ADC模块编号
 * @param trigger 触发信号类型
 */
void HAL_ADC_SetTriggerSignal(HAL_ADC_x adc_x, HAL_ADC_TRIGGER_x trigger)
{
    switch (trigger)
    {
        case HAL_ADC_TRIGGER_MCPWM: ///< 使用MCPWM触发ADC采样
            HAL_REG_SET(adc_soft_reg[adc_x], BIT2);
            HAL_REG_RESET(adc_soft_reg[adc_x], BIT3);
            break;
        case HAL_ADC_TRIGGER_TIMER: ///< 使用TIMER触发ADC采样
            HAL_REG_RESET(adc_soft_reg[adc_x], BIT2);
            HAL_REG_SET(adc_soft_reg[adc_x], BIT3);
            break;
        case HAL_ADC_TRIGGER_SOFT: ///< 使用软件触发ADC采样
            HAL_REG_RESET(adc_soft_reg[adc_x], BIT2);
            HAL_REG_RESET(adc_soft_reg[adc_x], BIT3);
            break;
        default:
            break;
    }
    HAL_ADC_UpdateTrig(adc_x);
}

/**
 * @brief 结束采样
 * @param adc_x ADC模块编号
 */
void HAL_ADC_EndSampling(HAL_ADC_x adc_x)
{
    HAL_REG_SET(HAL_ADC[adc_x]->CFG, BIT11);
}

/**
 * @brief 软件触发ADC开始采样
 * @param adc_x ADC模块编号
 */
void HAL_ADC_SoftTrigger(HAL_ADC_x adc_x)
{
    HAL_REG_WRITE(HAL_ADC[adc_x]->SWT, 0x5aa5);
}
/**
 * @brief 手动采样
 * @param n 采样通道编号
 * @return 示例返回值，实际应返回采样值
 */
int16_t HAL_ADC_ManualSampling(HAL_ADC_x adc_x, HAL_ADC_PORT_x port_x) // 手动采样 需要先设置采样通道为软件触发
{
    int16_t data;
    HAL_ADC_SetTriggerSignal(adc_x, HAL_ADC_TRIGGER_SOFT);
    HAL_ADC_EndSampling(adc_x);
    HAL_ADC_SetSamplingQuantity(adc_x, HAL_ADC_SAMP_NUMBER_1, HAL_ADC_SAMP_NUMBER_0);
    HAL_ADC_SetSamplingChannel(adc_x, HAL_ADC_SAMP_SEQUENCE_0, port_x);
    HAL_REG_WRITE(HAL_ADC[adc_x]->IE, 0);
    HAL_REG_WRITE(HAL_ADC[adc_x]->IF, 0xffff);
    HAL_ADC_SoftTrigger(adc_x);
    uint32_t i = 3000;
    while (HAL_ADC[adc_x]->IF == 0)
    {
        i--;
        __NOP();
        if (i == 0)
        {
            break;
        }
    }
    HAL_REG_WRITE(HAL_ADC[adc_x]->IF, 0xffff);
    data = HAL_ADC[adc_x]->DAT[0];
    return data;
}

/**
 * @brief 设置ADC基准源
 * @param adc_x ADC模块编号
 * @param reference_x 基准源
 */
void HAL_ADC_SetReference(HAL_ADC_x adc_x, HAL_ADC_REFERENCE_x reference_x)
{
    switch (reference_x)
    {
        case HAL_ADC_REFERENCE_INTERNAL: // 使用内部基准源作为adc基准

            // 系统寄存器解锁
            HAL_REG_SYS_UNLOCK();
            // SYS_AFE_REG2[12] 使用外部输入电源作为 ADC REF
            HAL_REG_RESET(SYS_AFE_REG2, BIT12);
            // 系统寄存器上锁
            HAL_REG_SYS_LOCK();

            break;
        case HAL_ADC_REFERENCE_EXTERNAL:
            // 系统寄存器解锁
            HAL_REG_SYS_UNLOCK();
            // SYS_AFE_REG2[12] 使用外部输入电源作为 ADC REF
            HAL_REG_SET(SYS_AFE_REG2, BIT12);
            // 系统寄存器上锁
            HAL_REG_SYS_LOCK();
            break;
    }
}
/**
 * @brief 获取adc量程，使用芯片供电作为adc基准时固定返回5.0
 * @param adc_x ADC模块编号
 * @return ADC量程
 */
float HAL_ADC_GetRange(HAL_ADC_x adc_x)
{
    uint32_t val;
    float range = 5.0f;
    val         = HAL_REG_READ_BIT(SYS_AFE_REG2, BIT12);
    val >>= 12;
    switch (val)
    {
        case 0:
            range = 3.3f;
            break;
        case 1:
            range = 5.0f;
            break;
    }

    return range;
}
/**
 * @brief 获取采样值单位
 * @param adc_x ADC模块编号
 * @return 采样值单位
 */
float HAL_ADC_GetValuesUnit(HAL_ADC_x adc_x)
{
    if (HAL_ADC[adc_x]->CFG & BIT10)
    {
        return HAL_ADC_GetRange(adc_x) / 0x07ff;
    }
    else
    {
        return HAL_ADC_GetRange(adc_x) / 0x7ff0;
    }
}

/**
 * @brief 获取ADC第一段采样完成中断标志
 * @param adc_x ADC模块编号
 * @return 如果第一段采样完成中断使能并且第一段采样完成标志位存在，返回1，否则返回0
 */
uint8_t HAL_ADC_IrqSamp1(HAL_ADC_x adc_x)
{
    if (HAL_ADC[adc_x]->IE & HAL_ADC[adc_x]->IF & BIT0)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}
/**
 * @brief 打开ADC第一段采样完成中断
 * @param adc_x ADC模块编号
 */
void HAL_ADC_IrqSamp1Enable(HAL_ADC_x adc_x)
{
    HAL_REG_SET(HAL_ADC[adc_x]->IE, BIT0);
}
/**
 * @brief 关闭ADC第一段采样完成中断
 * @param adc_x ADC模块编号
 */
void HAL_ADC_IrqSamp1Disable(HAL_ADC_x adc_x)
{
    HAL_REG_RESET(HAL_ADC[adc_x]->IE, BIT0);
}
/**
 * @brief 清楚ADC第一段采样完成中断标志
 * @param adc_x ADC模块编号
 */
void HAL_ADC_IrqSamp1Clear(HAL_ADC_x adc_x)
{
    HAL_REG_WRITE(HAL_ADC[adc_x]->IF, BIT0);
}
/**
 * @brief 获取ADC第一段采样完成中断标志
 * @param adc_x ADC模块编号
 * @return 如果第一段采样完成中断使能并且第一段采样完成标志位存在，返回1，否则返回0
 */
uint8_t HAL_ADC_IrqSamp2(HAL_ADC_x adc_x)
{
    if (HAL_ADC[adc_x]->IE & HAL_ADC[adc_x]->IF & BIT1)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}
/**
 * @brief 打开ADC第一段采样完成中断
 * @param adc_x ADC模块编号
 */
void HAL_ADC_IrqSamp2Enable(HAL_ADC_x adc_x)
{
    HAL_REG_SET(HAL_ADC[adc_x]->IE, BIT0);
}
/**
 * @brief 关闭ADC第二段采样完成中断
 * @param adc_x ADC模块编号
 */
void HAL_ADC_IrqSamp2Disable(HAL_ADC_x adc_x)
{
    HAL_REG_RESET(HAL_ADC[adc_x]->IE, BIT0);
}
/**
 * @brief 清楚ADC第二段采样完成中断标志
 * @param adc_x ADC模块编号
 */
void HAL_ADC_IrqSamp2Clear(HAL_ADC_x adc_x)
{
    HAL_REG_WRITE(HAL_ADC[adc_x]->IF, BIT0);
}

/**
 * @brief ADC0中断处理函数
 */
void HAL_ADC_Adc0Interrupt()
{
    // ADC0中断处理逻辑
}
