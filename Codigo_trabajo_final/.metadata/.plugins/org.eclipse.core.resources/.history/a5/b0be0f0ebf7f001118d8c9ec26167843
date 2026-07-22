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
 * @file   : task_uart.c

 * @version	v1.0.0
 */


/*
 * Esta tarea se encarga de recepcion y transmision de mensajes via UART
 * El armado de los mensajes y el manejo de memoria haciendo uso de funciones definidas en task_memoria.c
 * Dispara eventos necesarios para el cambio de estado en task_system.c*/

/********************** inclusions *******************************************/
/* Project includes */
#include <task_pwm1.h>
#include "main.h"
#include "stdlib.h"

/* Demo includes */
#include "logger.h"
#include "dwt.h"
#include "string.h"


/* Application & Tasks includes */
#include "board.h"
#include "task_uart_attribute.h"
#include "task_uart.h"
#include "task_memoria.h"
#include "task_actuator_attribute.h"
#include "task_system_interface.h"
#include "task_sensor_attribute.h"

/********************** macros and definitions *******************************/
#define G_TASK_SEN_CNT_INIT			0ul
#define G_TASK_SEN_TICK_CNT_INI		0ul

#define DEL_BTN_XX_MIN				0ul
#define DEL_BTN_XX_MED				25ul
#define DEL_BTN_XX_MAX				50ul


/********************** internal data declaration ****************************/
const task_uart_cfg_t task_uart_cfg_list[] = {
	{USART2, 9600, UART_WORDLENGTH_8B, UART_STOPBITS_1,UART_PARITY_NONE, UART_MODE_TX_RX},

};

#define SENSOR_UART_QTY	(sizeof(task_uart_cfg_list)/sizeof(task_uart_cfg_t))


task_uart_dta_t task_uart_dta_list[] = {
 {     	   .tick = 0,
		   .state = ST_UART_XX_RECEIVE,
		   .event = EV_UART_XX_NONE,
		   .rx_index = 0,
		   .rx_len = 0,
		   .tx_index = 0,
		   .tx_len = 0,
		   .tx_busy = false,
		   .rx_busy = false}

};

#define UART_DTA_QTY	(sizeof(task_uart_dta_list)/sizeof(task_uart_dta_t))

/********************** internal functions declaration ***********************/
void task_uart_statechart(void);

/********************** internal data definition *****************************/
const char *p_task_uart 		= "Task Sensor (UART Statechart)";
const char *p_task_uart_ 		= "Non-Blocking & Update By Time Code";

//static UART_HandleTypeDef huart_array[UART_DTA_QTY];

/********************** external data declaration ****************************/
uint32_t g_task_uart_cnt;
volatile uint32_t g_task_uart_tick_cnt;
extern UART_HandleTypeDef huart2;


/********************** external functions definition ************************/
UART_HandleTypeDef* uart_get_handle(USART_TypeDef *instance)
{
    if (instance == USART2)
        return &huart2;

    return NULL;
}
uint8_t uart_get_index(USART_TypeDef *instance)
{
    for (uint8_t i = 0; i < UART_DTA_QTY; i++)
    {
        if (task_uart_cfg_list[i].Instance == instance)
        {
            return i;
        }
    }

    return 0xFF;  // no encontrado
}


void task_uart_init(void *parameters)
{
	uint32_t index;
	task_uart_dta_t *p_task_uart_dta;
	task_uart_st_t state;
	task_uart_ev_t event;
	bool b_event;

	/* Print out: Task Initialized */
	LOGGER_INFO(" ");
	LOGGER_INFO("  %s is running - %s", GET_NAME(task_uart_init), p_task_uart);
	LOGGER_INFO("  %s is a %s", GET_NAME(task_uart), p_task_uart_);

	/* Init & Print out: Task execution counter */
	g_task_uart_cnt = G_TASK_SEN_CNT_INIT;
	LOGGER_INFO("   %s = %lu", GET_NAME(g_task_uart_cnt), g_task_uart_cnt);


	for(index = 0; index < UART_DTA_QTY; index++)
	{
	    UART_HandleTypeDef *huart = uart_get_handle(task_uart_cfg_list[index].Instance);


	    if (huart == NULL)
	    {
	        return Error_Handler(); //tambien puede ir Error_Handler()
	    }

		/* Update Task Sensor Data Pointer */
		p_task_uart_dta = &task_uart_dta_list[index];

		/* Init & Print out: Index & Task execution FSM */
		state = ST_UART_XX_TRANSMIT;
		p_task_uart_dta->state = state;

		event = EV_UART_XX_NONE;
		p_task_uart_dta->event = event;

		b_event = false;
		p_task_uart_dta->flag = b_event;


		mem_init();

		mode_t ultimo_modo = get_last_mode();
		uint8_t ultima_temp = user_config_list[0].custom_temp;


		//MENSAJE DE INICIO
		sprintf((char*)p_task_uart_dta->tx_buffer, "\r\n--- PAVA ELECTRICA LISTA ---\r\n"
                "Ultimo modo guardado: %s (%d C)\r\n"
                "Seleccione: MATE, TE o SET XX\r\n",
                (ultimo_modo == MODE_MATE) ? "MATE" :
                (ultimo_modo == MODE_TE) ? "TE" : "PERSONALIZADO",
                ultima_temp);
		p_task_uart_dta->tx_len = strlen((char*)p_task_uart_dta->tx_buffer);



		///Inicio recepcion luego de colocar enviar el primer mensaje
	    HAL_UART_Receive_IT(huart, &task_uart_dta_list[index].rx_buffer[0], 1);



		LOGGER_INFO(" ");
		LOGGER_INFO("   %s = %lu   %s = %lu   %s = %lu",
				    GET_NAME(index), index,
					GET_NAME(state), (uint32_t)state,
					GET_NAME(event), (uint32_t)event);
	}
}

void task_uart_update(void *parameters)
{

	bool b_time_update_required = false;

	/* Protect shared resource */
	__asm("CPSID i");	/* disable interrupts */
    if (G_TASK_SEN_TICK_CNT_INI < g_task_uart_tick_cnt)
    {
		/* Update Tick Counter */
    	g_task_uart_tick_cnt--;
    	b_time_update_required = true;
    }
    __asm("CPSIE i");	/* enable interrupts */

    while (b_time_update_required)
    {
		/* Update Task Counter */
		g_task_uart_cnt++;

		/* Run Task Statechart */
    	task_uart_statechart();

    	/* Protect shared resource */
		__asm("CPSID i");	/* disable interrupts */
		if (G_TASK_SEN_TICK_CNT_INI < g_task_uart_tick_cnt)
		{
			/* Update Tick Counter */
			g_task_uart_tick_cnt--;
			b_time_update_required = true;
		}
		else
		{
			b_time_update_required = false;
		}
		__asm("CPSIE i");	/* enable interrupts */
    }
}


void task_uart_statechart(void)
{
	uint32_t index;
//	const task_uart_cfg_t *p_task_uart_cfg;
	task_uart_dta_t *p_task_uart_dta;



	for (index = 0; UART_DTA_QTY > index; index++)
	{
		/* Update Task Sensor Configuration & Data Pointer */
//		p_task_uart_cfg = &task_uart_cfg_list[index];
		p_task_uart_dta = &task_uart_dta_list[index];
		UART_HandleTypeDef *huart = uart_get_handle(task_uart_cfg_list[index].Instance);
	    if (huart == NULL)
	    {
	        return;   // o return;
	    }



		switch (p_task_uart_dta->state)
		{
			case ST_UART_XX_RECEIVE:
				if((p_task_uart_dta->event == EV_UART_XX_RX_DONE) && (true == p_task_uart_dta->flag)){
					p_task_uart_dta->flag = false;
					p_task_uart_dta->rx_buffer[p_task_uart_dta->rx_len] = '\n';
//					sprintf((char*)p_task_uart_dta->tx_buffer,"PROBANDO\r\n");
					if (strncmp((char*)p_task_uart_dta->rx_buffer, "MATE", 4) == 0)
							    {
							    	sprintf((char*)p_task_uart_dta->tx_buffer, "Modo MATE - 80 °C\r\n");
							    	set_last_mode(MODE_MATE, 80);
							    	temp_objetivo = 80;

							    }
					else if (strncmp((char*)p_task_uart_dta->rx_buffer, "TE", 2) == 0)
							    {
							    	sprintf((char*)p_task_uart_dta->tx_buffer, "Modo TE - 100 °C\r\n");
							    	set_last_mode(MODE_TE, 90);
							    	temp_objetivo = 90;

							    }
					else if (strncmp((char*)p_task_uart_dta->rx_buffer, "SET ", 4) == 0)
							    {
								char* endptr;
								int temp_p = strtol((char*)p_task_uart_dta->rx_buffer + 4, &endptr, 10);
								if(endptr != (char*)p_task_uart_dta->rx_buffer + 4)
									{
										sprintf((char*)p_task_uart_dta->tx_buffer, "Modo PERSONALIZADO - %d C\r\n", temp_p);
										set_last_mode(MODE_PERSONALIZADO, temp_p);
										temp_objetivo = (uint32_t)temp_p;

									}
								else{
										sprintf((char*)p_task_uart_dta->tx_buffer, "Error formato. Use: SET XX\r\n");
										put_event_task_system(EV_SYS_ERROR);

									}

							    }
					//Ejemplo de comando: "USER 1 MATE" o en caso de estar guardado simplemente "USER 1"
					else if(strncmp((char*)p_task_uart_dta->rx_buffer, "USER ", 5) == 0){
						uint8_t id_peticion = p_task_uart_dta->rx_buffer[5] - '0'; //con ASCII obtenes directo num
						if (id_peticion < MAX_USERS) {
							// Verificamos si hay algo escrito después del número (ej: "USER 2 MATE")
							    // El espacio después del ID sería el índice 6
							    if (p_task_uart_dta->rx_buffer[6] == ' ') {
							        /* CASO A: Configurar nuevo perfil */
							        if (strstr((char*)p_task_uart_dta->rx_buffer, "MATE")) {
							            mem_update_user(id_peticion, MODE_MATE, 80);
								        snprintf((char*)p_task_uart_dta->tx_buffer, UART_TX_MAX, "Usuario %d configurado: 80 C\r\n", id_peticion);

							        }
							        else if (strstr((char*)p_task_uart_dta->rx_buffer, "TE")) {
							            mem_update_user(id_peticion, MODE_TE, 90);
								        snprintf((char*)p_task_uart_dta->tx_buffer, UART_TX_MAX, "Usuario %d configurado: 100 C\r\n", id_peticion);

							        }

							    }
							    else if (strstr((char*)p_task_uart_dta->rx_buffer, "SET ")) {
									// Extraer temperatura
									char* p_temp = strstr((char*)p_task_uart_dta->rx_buffer, "SET ") + 4;
									uint8_t t = (uint8_t)strtol(p_temp, NULL, 10);

									mem_update_user(id_peticion, MODE_PERSONALIZADO, t);
									sprintf((char*)p_task_uart_dta->tx_buffer, "Usuario %d configurado: %d C\r\n", id_peticion, t);

							    }
							    else {
							        /* CASO B: Cargar perfil existente */
							        mode_t modo_guardado = user_config_list[id_peticion].mode;
							        uint8_t temp_guardada = user_config_list[id_peticion].custom_temp;

							        // Aquí disparas la acción de la pava
							        set_last_mode(modo_guardado, temp_guardada);

							        snprintf((char*)p_task_uart_dta->tx_buffer, UART_TX_MAX,
							                 "Cargando Usuario %d: %d C\r\n", id_peticion, temp_guardada);
							        temp_objetivo = (uint32_t) temp_guardada;

							    }
						}
						else {
								sprintf((char*)p_task_uart_dta->tx_buffer, "ID de usuario invalido (0-3)\r\n");
							}
					}
					else if(strncmp((char*)p_task_uart_dta->rx_buffer, "OK ", 2) == 0){
						put_event_task_system(EV_SYS_IDLE);

					}

					else
					{
					    sprintf((char*)p_task_uart_dta->tx_buffer, "Comando invalido - Seleccione una opcion disponible\r\n");
					    put_event_task_system(EV_SYS_ERROR);
					}
//
					put_event_task_system(EV_SYS_START);
					p_task_uart_dta->tx_len = strlen((char*)p_task_uart_dta->tx_buffer);
					p_task_uart_dta->state = ST_UART_XX_TRANSMIT;
					p_task_uart_dta->rx_index = 0;
					p_task_uart_dta->rx_len = 0;
					p_task_uart_dta->event = EV_UART_XX_NONE;




				}
				break;


			case ST_UART_XX_TRANSMIT:

			    if (!p_task_uart_dta->tx_busy)
			    {
			    	p_task_uart_dta->tx_busy = true;
			        HAL_UART_Transmit_IT(huart, p_task_uart_dta->tx_buffer, p_task_uart_dta->tx_len);


			    }

			    if (p_task_uart_dta->event == EV_UART_XX_TX_DONE && (true == p_task_uart_dta->flag))
			    {
			    	p_task_uart_dta->flag = false;
//			        p_task_uart_dta->tx_busy = false; No es necesario, ya lo maneje en el callback
			        p_task_uart_dta->tx_len = 0;
			        p_task_uart_dta->event = EV_UART_XX_NONE;
			        p_task_uart_dta->rx_index = 0;
			        p_task_uart_dta->state = ST_UART_XX_RECEIVE;
			    }

			    break;

			default:

				p_task_uart_dta->tick  = DEL_BTN_XX_MIN; ///esa constante vale 0
				p_task_uart_dta->state = ST_UART_XX_RECEIVE;
				p_task_uart_dta->event = EV_UART_XX_NONE;

				break;
		}
	}
}


void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{

//	LOGGER_INFO("ENTROOO RECEIVE");
    task_uart_dta_t *dta = &task_uart_dta_list[0];
    dta->rx_index++;



    if (dta->rx_buffer[dta->rx_index - 1] == '\n')
    {

        dta->rx_len = dta->rx_index;
        dta->event = EV_UART_XX_RX_DONE;
//        dta->rx_index = 0;

    }

///Para que no haya overflow
    if (dta->rx_index >= UART_RX_MAX)
    {
        dta->rx_index = 0;
    }

    // Rearmar recepción
    HAL_UART_Receive_IT(huart, &dta->rx_buffer[dta->rx_index], 1);

}





void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
//    uint8_t i = uart_get_index(huart->Instance);
//	LOGGER_INFO("ENTRO TRANSMIT");
	task_uart_dta_list[0].tx_busy = false;
    task_uart_dta_list[0].event = EV_UART_XX_TX_DONE;
    memset(task_uart_dta_list[0].tx_buffer, 0, UART_TX_MAX);
//    memset(task_uart_dta_list[0].rx_buffer, 0, UART_TX_MAX);
}





/********************** end of file ******************************************/
