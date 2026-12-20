#include "bt.h"
#include "car_cfg.h"

/*
 * HC-05 USART1 byte receiver.
 * The interrupt only puts bytes into this ring buffer. Command parsing is
 * deliberately performed in the main loop, not inside the interrupt.
 */
#define BT_RX_BUFFER_SIZE 64U
#define BT_RX_BUFFER_MASK (BT_RX_BUFFER_SIZE - 1U)

static uint8_t s_rx_byte = 0U;
static uint8_t s_rx_buffer[BT_RX_BUFFER_SIZE];
static volatile uint8_t s_rx_head = 0U;
static volatile uint8_t s_rx_tail = 0U;
static volatile uint8_t s_rx_overflow = 0U;

void BT_Init(void)
{
    s_rx_head = 0U;
    s_rx_tail = 0U;
    s_rx_overflow = 0U;
    (void)HAL_UART_Receive_IT(BT_UART, &s_rx_byte, 1U);
}

/* Called by HAL after one byte has been received. */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1)
    {
        uint8_t next = (uint8_t)((s_rx_head + 1U) & BT_RX_BUFFER_MASK);

        if (next != s_rx_tail)
        {
            s_rx_buffer[s_rx_head] = s_rx_byte;
            s_rx_head = next;
        }
        else
        {
            /* Buffer full: discard the newest byte and expose an error flag. */
            s_rx_overflow = 1U;
        }

        (void)HAL_UART_Receive_IT(BT_UART, &s_rx_byte, 1U);
    }
}

void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1)
    {
        __HAL_UART_CLEAR_OREFLAG(huart);
        (void)HAL_UART_Receive_IT(BT_UART, &s_rx_byte, 1U);
    }
}

uint8_t BT_ReadByte(uint8_t *data)
{
    uint8_t tail;

    if (data == NULL)
    {
        return 0U;
    }

    tail = s_rx_tail;
    if (tail == s_rx_head)
    {
        return 0U;
    }

    *data = s_rx_buffer[tail];
    s_rx_tail = (uint8_t)((tail + 1U) & BT_RX_BUFFER_MASK);
    return 1U;
}

uint8_t BT_GetRxOverflow(void)
{
    uint8_t overflow;
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    overflow = s_rx_overflow;
    s_rx_overflow = 0U;
    if (primask == 0U)
    {
        __enable_irq();
    }
    return overflow;
}

void BT_SendByte(uint8_t Byte)
{
    (void)HAL_UART_Transmit(BT_UART, &Byte, 1U, 20U);
}

void BT_SendArray(const uint8_t *Array, uint16_t Length)
{
    if ((Array != NULL) && (Length > 0U))
    {
        (void)HAL_UART_Transmit(BT_UART, (uint8_t *)Array, Length, 100U);
    }
}

void BT_SendString(const char *String)
{
    if (String != NULL)
    {
        uint16_t length = 0U;
        while (String[length] != '\0')
        {
            length++;
        }
        BT_SendArray((const uint8_t *)String, length);
    }
}

void BT_SendNum(uint32_t Number, uint8_t Length)
{
    uint8_t i;
    uint32_t divisor = 1U;

    for (i = 1U; i < Length; i++)
    {
        divisor *= 10U;
    }

    for (i = 0U; i < Length; i++)
    {
        BT_SendByte((uint8_t)('0' + ((Number / divisor) % 10U)));
        if (divisor > 1U)
        {
            divisor /= 10U;
        }
    }
}
