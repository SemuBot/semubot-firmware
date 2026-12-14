#include "uart_tr.h"
#include <string.h>
#include "usart.h"
#include "servo.h"
#include "main.h"

#define RX_BUF_LEN 		64
#define TX_BUF_LEN 		64
#define TX_TIMEOUT_MS 	1000

#define ARG_CMD_ECH	0x454348	/* "ECH" - echo   */
#define ARG_CMD_DEG	0x444547	/* "DEG" - degree */
#define ARG_CMD_PER	0x504552	/* "PER" - period */
#define ARG_CMD_LIM	0x4C494D	/* "LIM" - limit  */
#define ARG_CMD_STP	0x535450	/* "STP" - stop   */


static uint8_t rx_buf[RX_BUF_LEN];
static uint8_t tx_buf[TX_BUF_LEN];

static inline void _uart_startRxIT(void)
{
	HAL_UARTEx_ReceiveToIdle_IT(&huart1, rx_buf, RX_BUF_LEN);
}

void uart_init(void)
{
	memset(rx_buf, 0, RX_BUF_LEN);
	memset(tx_buf, 0, TX_BUF_LEN);
	_uart_startRxIT();
}

HAL_StatusTypeDef uart_send(const uint8_t* buf, uint16_t len)
{
	return HAL_UART_Transmit(&huart1, buf, len, TX_TIMEOUT_MS);
}

// TODO: Handle buffer overrun (huart1.ErrorCode = HAL_UART_ERROR_ORE(0x00000008U))
// 		 define HAL_UART_ErrorCallback?
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef* huart, uint16_t Size)
{
	if (huart == &huart1)
	{
		uint32_t cmd_argument = (rx_buf[0] << 16u) | (rx_buf[1] << 8u) | rx_buf[2];

		switch(cmd_argument)
		{
			// TODO: Make a better solution. Can't add to servo.c, because of circular inclusion
			case(ARG_CMD_ECH):
				if (Size >= 4)
				{
					echo_size = Size - 3u;
					memcpy(echo_buf, &rx_buf[4], echo_size);
					is_echo_requested = true;
				}
				break;

			case(ARG_CMD_DEG):
				servo_handleCommandDEG(&rx_buf[4]);
				break;

			case(ARG_CMD_PER):
				servo_handleCommandPER(&rx_buf[4]);
				break;

			case(ARG_CMD_LIM):
				servo_handleCommandLIM(&rx_buf[4]);
				break;

			case(ARG_CMD_STP):
				servo_handleCommandSTP();
				break;

			default:
				break;
		}
		_uart_startRxIT();
	}

}
