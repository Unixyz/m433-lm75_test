/*************************************************************************//**
 * @file     main.c
 * @version  V1.00
 * @brief    A project template for M433 MCU.
 *
 * @copyright (C) 2016 Nuvoton Technology Corp. All rights reserved.
*****************************************************************************/
#include <stdio.h>
#include "NuMicro.h"

#define PLL_CLOCK           144000000

#define LM75_ADDR            0x48    /* LM75 I2C slave address (A0/A1/A2 tied to GND) */
#define LM75_REG_TEMP         0x00    /* Temperature, 2 bytes, read-only */
#define LM75_REG_CONF         0x01    /* Configuration, 1 byte, read/write */
#define LM75_REG_THYST        0x02    /* Hysteresis, 2 bytes, read/write */
#define LM75_REG_TOS          0x03    /* Overtemperature shutdown, 2 bytes, read/write */

void SYS_Init(void)
{
    /*---------------------------------------------------------------------------------------------------------*/
    /* Init System Clock                                                                                       */
    /*---------------------------------------------------------------------------------------------------------*/
    /* Unlock protected registers */
    SYS_UnlockReg();

    /* Set XT1_OUT(PF.2) and XT1_IN(PF.3) to input mode */
    PF->MODE &= ~(GPIO_MODE_MODE2_Msk | GPIO_MODE_MODE3_Msk);

    /* Enable External XTAL (4~24 MHz) */
    CLK_EnableXtalRC(CLK_PWRCTL_HXTEN_Msk);

    /* Waiting for 12MHz clock ready */
    CLK_WaitClockReady(CLK_STATUS_HXTSTB_Msk);

    /* Set core clock as PLL_CLOCK from PLL */
    CLK_SetCoreClock(PLL_CLOCK);
    /* Set PCLK0/PCLK1 to HCLK/2 */
    CLK->PCLKDIV = (CLK_PCLKDIV_APB0DIV_DIV2 | CLK_PCLKDIV_APB1DIV_DIV2);

    /* Enable UART clock */
    CLK_EnableModuleClock(UART0_MODULE);

    /* Select UART clock source from HXT */
    CLK_SetModuleClock(UART0_MODULE, CLK_CLKSEL1_UART0SEL_HXT, CLK_CLKDIV0_UART0(1));

    /* Enable I2C0 clock */
    CLK_EnableModuleClock(I2C0_MODULE);

    /* Update System Core Clock */
    /* User can use SystemCoreClockUpdate() to calculate SystemCoreClock. */
    SystemCoreClockUpdate();



    /* Set GPB multi-function pins for UART0 RXD and TXD */
    SYS->GPB_MFPH &= ~(SYS_GPB_MFPH_PB12MFP_Msk | SYS_GPB_MFPH_PB13MFP_Msk);
    SYS->GPB_MFPH |= (SYS_GPB_MFPH_PB12MFP_UART0_RXD | SYS_GPB_MFPH_PB13MFP_UART0_TXD);

    /* Set PA.4/PA.5 multi-function pins for I2C0 SDA/SCL */
    SYS->GPA_MFPL &= ~(SYS_GPA_MFPL_PA4MFP_Msk | SYS_GPA_MFPL_PA5MFP_Msk);
    SYS->GPA_MFPL |= (SYS_GPA_MFPL_PA4MFP_I2C0_SDA | SYS_GPA_MFPL_PA5MFP_I2C0_SCL);

    /* I2C pin enable schmitt trigger */
    PA->SMTEN |= (GPIO_SMTEN_SMTEN4_Msk | GPIO_SMTEN_SMTEN5_Msk);

    /* Lock protected registers */
    SYS_LockReg();
}

/**
 * @brief    Read the temperature from an LM75 sensor over I2C0.
 * @return   Temperature in degrees Celsius.
 * @details  LM75's temperature register is a 16-bit two's-complement value,
 *           left-justified with 0.5 degC per LSB in the top 9 bits.
 */
float LM75_ReadTemperature(void)
{
    uint8_t rdata[2] = {0};
    int16_t i16Raw;

    I2C_ReadMultiBytesOneReg(I2C0, LM75_ADDR, LM75_REG_TEMP, rdata, 2);

    i16Raw = (int16_t)((rdata[0] << 8) | rdata[1]);

    return (i16Raw >> 7) * 0.5f;
}

/**
 * @brief    Dump all LM75 registers over I2C0 (for power-on diagnostics).
 */
void LM75_DumpRegisters(void)
{
    uint8_t rdata[2];

    I2C_ReadMultiBytesOneReg(I2C0, LM75_ADDR, LM75_REG_TEMP, rdata, 2);
    printf("LM75 Reg 0x00 (Temp)  = 0x%02X 0x%02X\n", rdata[0], rdata[1]);

    rdata[0] = I2C_ReadByteOneReg(I2C0, LM75_ADDR, LM75_REG_CONF);
    printf("LM75 Reg 0x01 (Conf)  = 0x%02X\n", rdata[0]);

    I2C_ReadMultiBytesOneReg(I2C0, LM75_ADDR, LM75_REG_THYST, rdata, 2);
    printf("LM75 Reg 0x02 (THyst) = 0x%02X 0x%02X\n", rdata[0], rdata[1]);

    I2C_ReadMultiBytesOneReg(I2C0, LM75_ADDR, LM75_REG_TOS, rdata, 2);
    printf("LM75 Reg 0x03 (TOS)   = 0x%02X 0x%02X\n", rdata[0], rdata[1]);
}

/*
 * This is a template project for M433 series MCU. Users could based on this project to create their
 * own application without worry about the IAR/Keil project settings.
 *
 * This template application uses external crystal as HCLK source and configures UART0 to print out
 * "Hello World", users may need to do extra system configuration based on their system design.
 */

int main()
{

    SYS_Init();
    /* Init UART to 115200-8n1 for print message */
    UART_Open(UART0, 115200);
    /* Connect UART to PC, and open a terminal tool to receive following message */

    /* Init I2C0 for LM75 temperature sensor, 100kHz bus clock */
    I2C_Open(I2C0, 100000);

    /* Power-on diagnostic: dump all LM75 registers once */
    LM75_DumpRegisters();

    /* Print "Hello World" and the LM75 temperature once per second */
    while(1)
    {
        printf("Hello World\n");
        printf("Temperature = %.1f C\n", LM75_ReadTemperature());

        /* CLK_SysTickDelay() uses the 24-bit SysTick LOAD register, whose max
         * span at PLL_CLOCK (144MHz) is ~116ms, so 1 second is split into
         * 10 x 100ms delays to avoid overflowing it. */
        for(int i = 0; i < 10; i++)
        {
            CLK_SysTickDelay(100000);
        }
    }

}

/*** (C) COPYRIGHT 2016 Nuvoton Technology Corp. ***/
