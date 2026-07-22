/*
 * Copyright (c) 2023 Juan Manuel Cruz <jcruz@fi.uba.ar> <jcruz@frba.utn.edu.ar>.
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * 3. Neither the name of the copyright holder nor the names of its
 *    contributors may be used to endorse or promote products derived from
 *    this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
 * FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
 * COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT,
 * STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING
 * IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 *
 * @file   : task_sensor_attribute.h
 * @date   : Set 26, 2023
 * @author : Juan Manuel Cruz <jcruz@fi.uba.ar> <jcruz@frba.utn.edu.ar>
 * @version	v1.0.0
 */

#ifndef TASK_INC_TASK_UART_ATTRIBUTE_H_
#define TASK_INC_TASK_UART_ATTRIBUTE_H_

/********************** CPP guard ********************************************/
#ifdef __cplusplus
extern "C" {
#endif

/********************** inclusions *******************************************/
#include <stdint.h>
#include <stdbool.h>


/********************** macros ***********************************************/
#define UART_RX_MAX 128
#define UART_TX_MAX 128

/********************** typedef **********************************************/

/* Events to excite Task Sensor */
typedef enum {
								EV_UART_XX_NONE,
								EV_UART_XX_RX_DONE,
								EV_UART_XX_TX_DONE,
								EV_UART_XX_WATER_READY,
								EV_UART_XX_ERROR
								} task_uart_ev_t;

/* States of Task Sensor */
typedef enum task_uart_st{
							     ST_UART_XX_RECEIVE,
							     ST_UART_XX_TRANSMIT,
								 ST_UART_XX_READY
							 } task_uart_st_t;

typedef struct {
    USART_TypeDef *Instance;
    uint32_t BaudRate;
    uint32_t WordLength;
    uint32_t StopBits;
    uint32_t Parity;
    uint32_t Mode;
} task_uart_cfg_t;

typedef struct {
    uint32_t tick;

    task_uart_st_t state;
    task_uart_ev_t event;

    uint8_t rx_buffer[UART_RX_MAX];
    uint16_t rx_index;
    uint16_t rx_len;

    uint8_t tx_buffer[UART_TX_MAX];
    uint16_t tx_index;
    uint16_t tx_len;

    bool tx_busy;
    bool rx_busy;

	bool flag;
} task_uart_dta_t;

/********************** external data declaration ****************************/
extern task_uart_dta_t task_uart_dta_list[];
extern const task_uart_cfg_t task_uart_cfg_list[];

/********************** external functions declaration ***********************/

/********************** End of CPP guard *************************************/
#ifdef __cplusplus
}
#endif

#endif /* TASK_INC_TASK_UART_ATTRIBUTE_H_ */

/********************** end of file ******************************************/
