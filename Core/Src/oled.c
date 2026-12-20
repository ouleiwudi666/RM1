#include "oled.h"
#include "oled_font.h"      /* 字模库 */
#include "bsp_delay.h"
#include "car_cfg.h"

/* ---- 引脚操作宏（软件 I2C，PB8=SCL / PB9=SDA） ---- */
#define OLED_W_SCL(x)   HAL_GPIO_WritePin(OLED_SCL_PORT, OLED_SCL_PIN, (x) ? GPIO_PIN_SET : GPIO_PIN_RESET)
#define OLED_W_SDA(x)   HAL_GPIO_WritePin(OLED_SDA_PORT, OLED_SDA_PIN, (x) ? GPIO_PIN_SET : GPIO_PIN_RESET)

/**
  * @brief  I2C 起始信号（SCL 高电平期间，SDA 高变低）
  */
static void OLED_I2C_Start(void)
{
    OLED_W_SDA(1);
    OLED_W_SCL(1);
    OLED_W_SDA(0);
    OLED_W_SCL(0);
}

/**
  * @brief  I2C 停止信号（SCL 高电平期间，SDA 低变高）
  */
static void OLED_I2C_Stop(void)
{
    OLED_W_SDA(0);
    OLED_W_SCL(1);
    OLED_W_SDA(1);
}

/**
  * @brief  通过 I2C 发一个字节（高位先发，第 9 个时钟为应答位，不检查）
  */
static void OLED_I2C_SendByte(uint8_t Byte)
{
    uint8_t i;

    for (i = 0; i < 8; i++)
    {
        OLED_W_SDA(Byte & (0x80 >> i));     /* 取第 i 位（从最高位开始） */
        OLED_W_SCL(1);                      /* SCL 高，从机采样 */
        OLED_W_SCL(0);                      /* SCL 低，允许 SDA 变化 */
    }
    OLED_W_SCL(1);                          /* 第 9 个时钟：应答位 */
    OLED_W_SCL(0);
}

/**
  * @brief  写命令（0x78 = 从机地址，0x00 = 后面是命令）
  */
static void OLED_WriteCommand(uint8_t Command)
{
    OLED_I2C_Start();
    OLED_I2C_SendByte(0x78);        /* 从机地址 */
    OLED_I2C_SendByte(0x00);        /* 0x00 = 命令 */
    OLED_I2C_SendByte(Command);     /* 命令本体 */
    OLED_I2C_Stop();
}

/**
  * @brief  写数据（0x40 = 后面是显存数据）
  */
static void OLED_WriteData(uint8_t Data)
{
    OLED_I2C_Start();
    OLED_I2C_SendByte(0x78);        /* 从机地址 */
    OLED_I2C_SendByte(0x40);        /* 0x40 = 数据 */
    OLED_I2C_SendByte(Data);        /* 数据本体 */
    OLED_I2C_Stop();
}

/**
  * @brief  设置光标位置
  * @param  Y 页地址 0~7（一页 = 8 行像素）
  * @param  X 列地址 0~127
  */
static void OLED_SetCursor(uint8_t Y, uint8_t X)
{
    OLED_WriteCommand(0xB0 | Y);                    /* 页地址 */
    OLED_WriteCommand(0x10 | ((X & 0xF0) >> 4));    /* 列地址高 4 位 */
    OLED_WriteCommand(0x00 | (X & 0x0F));           /* 列地址低 4 位 */
}

/**
  * @brief  清屏
  */
void OLED_Clear(void)
{
    uint8_t i;
    uint8_t j;

    for (j = 0; j < 8; j++)
    {
        OLED_SetCursor(j, 0);
        for (i = 0; i < 128; i++)
        {
            OLED_WriteData(0x00);
        }
    }
}

/**
  * @brief  显示一个字符
  * @param  Line 行号 1~4，Column 列号 1~16，Char 要显示的 ASCII 字符
  */
void OLED_ShowChar(uint8_t Line, uint8_t Column, char Char)
{
    uint8_t i;

    OLED_SetCursor((uint8_t)((Line - 1) * 2), (uint8_t)((Column - 1) * 8));
    for (i = 0; i < 8; i++)
    {
        OLED_WriteData(OLED_F8x16[Char - ' '][i]);          /* 字符上半部分 */
    }

    OLED_SetCursor((uint8_t)((Line - 1) * 2 + 1), (uint8_t)((Column - 1) * 8));
    for (i = 0; i < 8; i++)
    {
        OLED_WriteData(OLED_F8x16[Char - ' '][i + 8]);      /* 字符下半部分 */
    }
}

/**
  * @brief  显示字符串（遇到 '\0' 结束；字库只有 ASCII，中文会乱码）
  */
void OLED_ShowString(uint8_t Line, uint8_t Column, char *String)
{
    uint8_t i;

    for (i = 0; String[i] != '\0'; i++)
    {
        OLED_ShowChar(Line, (uint8_t)(Column + i), String[i]);
    }
}

/**
  * @brief  求 X 的 Y 次方（内部工具函数，避免引入浮点库）
  */
static uint32_t OLED_Pow(uint32_t X, uint32_t Y)
{
    uint32_t Result = 1;

    while (Y--)
    {
        Result *= X;
    }
    return Result;
}

/**
  * @brief  显示无符号十进制数字
  * @param  Length 显示几位，不足前面补 0
  */
void OLED_ShowNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length)
{
    uint8_t i;

    for (i = 0; i < Length; i++)
    {
        OLED_ShowChar(Line, (uint8_t)(Column + i),
                      (char)(Number / OLED_Pow(10, Length - i - 1) % 10 + '0'));
    }
}

/**
  * @brief  显示带符号数字（正数前面显示 +，负数显示 -）
  */
void OLED_ShowSignedNum(uint8_t Line, uint8_t Column, int32_t Number, uint8_t Length)
{
    uint8_t i;
    uint32_t Number1;

    if (Number >= 0)
    {
        OLED_ShowChar(Line, Column, '+');
        Number1 = (uint32_t)Number;
    }
    else
    {
        OLED_ShowChar(Line, Column, '-');
        Number1 = (uint32_t)(-Number);
    }

    for (i = 0; i < Length; i++)
    {
        OLED_ShowChar(Line, (uint8_t)(Column + i + 1),
                      (char)(Number1 / OLED_Pow(10, Length - i - 1) % 10 + '0'));
    }
}

/**
  * @brief  显示十六进制数字
  */
void OLED_ShowHexNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length)
{
    uint8_t i;
    uint8_t SingleNumber;

    for (i = 0; i < Length; i++)
    {
        SingleNumber = (uint8_t)(Number / OLED_Pow(16, Length - i - 1) % 16);
        if (SingleNumber < 10)
        {
            OLED_ShowChar(Line, (uint8_t)(Column + i), (char)(SingleNumber + '0'));
        }
        else
        {
            OLED_ShowChar(Line, (uint8_t)(Column + i), (char)(SingleNumber - 10 + 'A'));
        }
    }
}

/**
  * @brief  显示二进制数字
  */
void OLED_ShowBinNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length)
{
    uint8_t i;

    for (i = 0; i < Length; i++)
    {
        OLED_ShowChar(Line, (uint8_t)(Column + i),
                      (char)(Number / OLED_Pow(2, Length - i - 1) % 2 + '0'));
    }
}

/**
  * @brief  OLED 初始化（SSD1306 上电初始化序列）
  * @note   调用前必须先调 Delay_Init()
  */
void OLED_Init(void)
{
    Delay_ms(100);              /* 等屏幕上电稳定 */

    OLED_W_SCL(1);              /* 空闲时两根线都是高电平 */
    OLED_W_SDA(1);

    OLED_WriteCommand(0xAE);    /* 关闭显示 */

    OLED_WriteCommand(0xD5);    /* 显示时钟分频比 / 振荡器频率 */
    OLED_WriteCommand(0x80);

    OLED_WriteCommand(0xA8);    /* 多路复用率（1/64） */
    OLED_WriteCommand(0x3F);

    OLED_WriteCommand(0xD3);    /* 显示偏移（0） */
    OLED_WriteCommand(0x00);

    OLED_WriteCommand(0x40);    /* 显示起始行（0） */

    OLED_WriteCommand(0xA1);    /* 左右方向：0xA1 正常，0xA0 反置 */

    OLED_WriteCommand(0xC8);    /* 上下方向：0xC8 正常，0xC0 反置 */

    OLED_WriteCommand(0xDA);    /* COM 引脚硬件配置 */
    OLED_WriteCommand(0x12);

    OLED_WriteCommand(0x81);    /* 对比度（亮度） */
    OLED_WriteCommand(0xCF);

    OLED_WriteCommand(0xD9);    /* 预充电周期 */
    OLED_WriteCommand(0xF1);

    OLED_WriteCommand(0xDB);    /* VCOMH 电压 */
    OLED_WriteCommand(0x30);

    OLED_WriteCommand(0xA4);    /* 显示跟随显存（0xA5 强制全亮） */

    OLED_WriteCommand(0xA6);    /* 正常显示（0xA7 反色） */

    OLED_WriteCommand(0x8D);    /* 开启电荷泵（必须开，否则不亮） */
    OLED_WriteCommand(0x14);

    OLED_WriteCommand(0xAF);    /* 开启显示 */

    OLED_Clear();               /* 清屏 */
}
