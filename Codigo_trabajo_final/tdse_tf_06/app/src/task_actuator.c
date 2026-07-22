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
 * @file   : task_actuator.c

 * @version	v1.0.0
 */

/*
 * Se tienen tres actuadores (esperemos que 4): LED_GREEN, LED_RED, BUZZER, (LED_YELLOW -> para indicar error)
 * Accionados desde task_system
 * Comentarios acerca del flujo:
 * Para pasar de estado ST_LED_RED a ST_LED_GREEN, se debe pasar primero por ST_IDLE, donde enciendo LED_GREEN
 * Para lograr esto en el identifier de LED_RED, coloco EV_LED_GREEN, para indicar que el led rojo debe apagarse (si, es super rebuscado)
 * Cuando "la pava" finalizo de calentar desde task_system se disparara EV_LED_GREEN_ON el cual enciende el LED_GREEN y asimismo lleva al ST_BUZZER
 * donde, cuando se reciba el "OK" desde UART, se pasara a ST_LED_GREEN donde se apagara el led verde (super hiper mega rebuscado)
 * La melodia del buzzer por el momento se acciona una sola vez */

/********************** inclusions *******************************************/
/* Project includes */
#include <task_pwm1.h>
#include "main.h"

/* Demo includes */
#include "logger.h"
#include "dwt.h"

/* Application & Tasks includes */
#include "board.h"
#include "task_actuator_attribute.h"
#include "task_actuator_interface.h"

/********************** macros and definitions *******************************/
#define G_TASK_ACT_CNT_INIT			0ul
#define G_TASK_ACT_TICK_CNT_INI		0ul

#define DEL_LED_XX_PUL				250ul
#define DEL_LED_XX_BLI				500ul
#define DEL_LED_XX_MIN				0ul

/********************** internal data declaration ****************************/
const task_actuator_cfg_t task_actuator_cfg_list[] = {
	{ID_LED_RED,  D15_LEDR_GPIO_Port,  D15_LEDR_Pin , GPIO_PIN_SET,  GPIO_PIN_RESET},

	 {ID_LED_GREEN,  D14_LEDV_GPIO_Port,  D14_LEDV_Pin, GPIO_PIN_SET,  GPIO_PIN_RESET}
};

#define ACTUATOR_CFG_QTY (sizeof(task_actuator_cfg_list)/sizeof(task_actuator_cfg_t))
// (sizeof(task_actuator_cfg_list)/sizeof(task_actuator_cfg_t))

task_actuator_dta_t task_actuator_dta_list[] = {
		{.tick=0,
		 .state=ST_ACT_IDLE,
		 .event =EV_ACT_OFF,
		 .flag=false,
		.melody_started = false},

		 {.tick=0,
		 .state=ST_ACT_IDLE,
		 .event = EV_ACT_OFF,
		 .flag= false,
		 .melody_started = false},


};


// (sizeof(task_actuator_dta_list)/sizeof(task_actuator_dta_t))
#define ACTUATOR_DTA_QTY (sizeof(task_actuator_dta_list)/sizeof(task_actuator_dta_t))

/********************** internal functions declaration ***********************/
void task_actuator_statechart(void);

/********************** internal data definition *****************************/
const char *p_task_actuator 		= "Task Actuator (Actuator Statechart)";
const char *p_task_actuator_ 		= "Non-Blocking & Update By Time Code";

/********************** external data declaration ****************************/
uint32_t g_task_actuator_cnt;
volatile uint32_t g_task_actuator_tick_cnt;

/********************** external functions definition ************************/
void task_actuator_init(void *parameters)
{
	uint32_t index;
	const task_actuator_cfg_t *p_task_actuator_cfg;
	task_actuator_dta_t *p_task_actuator_dta;
	task_actuator_st_t state;
	task_actuator_ev_t event;
	bool b_event;

	/* Print out: Task Initialized */
	LOGGER_INFO(" ");
	LOGGER_INFO("  %s is running - %s", GET_NAME(task_actuator_init), p_task_actuator);
	LOGGER_INFO("  %s is a %s", GET_NAME(task_actuator), p_task_actuator_);

	/* Init & Print out: Task execution counter */
	g_task_actuator_cnt = G_TASK_ACT_CNT_INIT;
	LOGGER_INFO("   %s = %lu", GET_NAME(g_task_actuator_cnt), g_task_actuator_cnt);

	for (index = 0; ACTUATOR_CFG_QTY > index; index++)
	{
		/* Update Task Actuator Configuration & Data Pointer */

		p_task_actuator_cfg = &task_actuator_cfg_list[index];
		p_task_actuator_dta = &task_actuator_dta_list[index];

		/* Init & Print out: Index & Task execution FSM */
		state = ST_ACT_IDLE;
		p_task_actuator_dta->state = state;

		event = EV_ACT_OFF;
		p_task_actuator_dta->event = event;

		b_event = false;
		p_task_actuator_dta->flag = b_event;



		LOGGER_INFO(" ");
		LOGGER_INFO("   %s = %lu   %s = %lu   %s = %lu   %s = %s",
					 GET_NAME(index), index,
					 GET_NAME(state), (uint32_t)state,
					 GET_NAME(event), (uint32_t)event,
					 GET_NAME(b_event), (b_event ? "true" : "false"));

		if(p_task_actuator_cfg->gpio_port != NULL)
		{
		    HAL_GPIO_WritePin(
		        p_task_actuator_cfg->gpio_port,
		        p_task_actuator_cfg->pin,
		        p_task_actuator_cfg->off_st);
		}
	}
	pwm_init();
}

void task_actuator_update(void *parameters)
{
	bool b_time_update_required = false;

	/* Protect shared resource */
	__asm("CPSID i");	/* disable interrupts*/
    if (G_TASK_ACT_TICK_CNT_INI < g_task_actuator_tick_cnt)
    {
		/* Update Tick Counter */
    	g_task_actuator_tick_cnt--;
    	b_time_update_required = true;
    }
    __asm("CPSIE i");	/* enable interrupts */

    while (b_time_update_required)
    {
		/* Update Task Counter */
		g_task_actuator_cnt++;

		/* Run Task Statechart */
    	task_actuator_statechart();
    	pwm_update();

    	/* Protect shared resource */
		__asm("CPSID i");	/* disable interrupts */
		if (G_TASK_ACT_TICK_CNT_INI < g_task_actuator_tick_cnt)
		{
			/* Update Tick Counter */
			g_task_actuator_tick_cnt--;
			b_time_update_required = true;
		}
		else
		{
			b_time_update_required = false;
		}
		__asm("CPSIE i");	/* enable interrupts */
    }
}

void task_actuator_statechart(void)
{
	uint32_t index;
	const task_actuator_cfg_t *p_task_actuator_cfg;
	task_actuator_dta_t *p_task_actuator_dta;

	for (index = 0; ACTUATOR_DTA_QTY > index; index++)
	{
		/* Update Task Actuator Configuration & Data Pointer */
		p_task_actuator_cfg = &task_actuator_cfg_list[index];
		p_task_actuator_dta = &task_actuator_dta_list[index];

		switch (p_task_actuator_dta->state)
		{
			case ST_ACT_IDLE:

				if ((true == p_task_actuator_dta->flag) && (EV_LED_RED_ON == p_task_actuator_dta->event) && (ID_LED_RED == p_task_actuator_cfg->identifier))
				{
					p_task_actuator_dta->flag = false;
					HAL_GPIO_WritePin(p_task_actuator_cfg->gpio_port, p_task_actuator_cfg->pin, p_task_actuator_cfg->on_st);
					p_task_actuator_dta->state = ST_LED_RED_ON;
				}
				if ((true == p_task_actuator_dta->flag) && (EV_BUZZER_ON == p_task_actuator_dta->event)){
					p_task_actuator_dta->flag = false;
					p_task_actuator_dta->state = ST_BUZZER_ON;

				}
				if ((true == p_task_actuator_dta->flag) && (EV_LED_GREEN_ON == p_task_actuator_dta->event) && (ID_LED_GREEN == p_task_actuator_cfg->identifier))
				{
					p_task_actuator_dta->flag = false;
					HAL_GPIO_WritePin(p_task_actuator_cfg->gpio_port, p_task_actuator_cfg->pin, p_task_actuator_cfg->on_st);
					p_task_actuator_dta->state = ST_BUZZER_ON;
//					p_task_actuator_dta->state = ST_LED_GREEN_ON;
					//EN LUGAR DE IR A STATE LED_GREEN SE PUEDE IR DIRECTO A ST_BUZZER Y QUE DE AHI SE APAGUE EL LED GREEN,
					//CUANDO FINALICE LA MELODIA O BIEN LUEGO DE UN TIEMPO
				}
				break;

			case ST_LED_RED_ON:

				if ((true == p_task_actuator_dta->flag) && (EV_LED_GREEN_ON == p_task_actuator_dta->event) && (ID_LED_RED == p_task_actuator_cfg->identifier))
				{
					p_task_actuator_dta->flag = false;
					HAL_GPIO_WritePin(p_task_actuator_cfg->gpio_port, p_task_actuator_cfg->pin, p_task_actuator_cfg->off_st);

//			        task_actuator_dta_list[ID_LED_GREEN].event =EV_LED_GREEN_ON;
//			        task_actuator_dta_list[ID_LED_GREEN].flag =true;
					p_task_actuator_dta->state = ST_ACT_IDLE;
					p_task_actuator_dta->event = EV_LED_GREEN_ON;
					p_task_actuator_dta->flag = true;

				}

				break;

			case ST_LED_GREEN_ON:

				if ((true == p_task_actuator_dta->flag) && (EV_ACT_OFF == p_task_actuator_dta->event) && (ID_LED_GREEN == p_task_actuator_cfg->identifier))
				{
					p_task_actuator_dta->flag = false;
					HAL_GPIO_WritePin(p_task_actuator_cfg->gpio_port, p_task_actuator_cfg->pin, p_task_actuator_cfg->off_st);
					p_task_actuator_dta->state = ST_ACT_IDLE;
				}

				break;

			case ST_BUZZER_ON:

			    if(false == p_task_actuator_dta->melody_started)
			    {
			        buzzer_play_finish_melody();

			        p_task_actuator_dta->melody_started = true;
			    }

			    if(false == pwm_is_busy())
			    {
			        p_task_actuator_dta->melody_started = false;

			        p_task_actuator_dta->state = ST_LED_GREEN_ON;
			    }
//				if ((true == p_task_actuator_dta->flag) && (EV_ACT_OFF == p_task_actuator_dta->event) && (ID_LED_GREEN == p_task_actuator_cfg->identifier))
//				{
//					p_task_actuator_dta->flag = false;
//					HAL_GPIO_WritePin(p_task_actuator_cfg->gpio_port, p_task_actuator_cfg->pin, p_task_actuator_cfg->off_st);
//					p_task_actuator_dta->state = ST_ACT_IDLE;
//				}
			break;

			default:

				p_task_actuator_dta->tick  = DEL_LED_XX_MIN;
				p_task_actuator_dta->state = ST_ACT_IDLE;
				p_task_actuator_dta->event = EV_ACT_OFF;
				p_task_actuator_dta->flag = false;

				break;
		}
	}
}

/********************** end of file ******************************************/
