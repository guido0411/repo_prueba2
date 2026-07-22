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
 * @file   : task_sensor.c


 * @version	v1.0.0
 */

/*
 * Lectura del pin ADC
 * Lee 9 veces y luego promedia esas mediciones en una sola para evitar mediciones absurdas o erroes en la medicion
 * Dispara eventos para cambiar estados en task_system*/

/********************** inclusions *******************************************/
/* Project includes */
#include "main.h"

/* Demo includes */
#include "logger.h"
#include "dwt.h"
#include "math.h"

/* Application & Tasks includes */
#include "board.h"
#include "app.h"
#include "task_sensor.h"
#include "task_sensor_attribute.h"
#include "task_system_interface.h"

/********************** macros and definitions *******************************/
#define G_TASK_SEN_CNT_INIT			0ul
#define G_TASK_SEN_TICK_CNT_INI		0ul

#define DEL_BTN_XX_MIN				0ul
#define DEL_BTN_XX_MED				25ul
#define DEL_BTN_XX_MAX				50ul

#define TEMP_OBJETIVO 				40
/********************** internal data declaration ****************************/
const task_sensor_cfg_t task_sensor_cfg_list[] = {
        {.hadc = &hadc1,
        .channel = ADC_CHANNEL_0,   //MODIFICAR SEGUN EL PIN
        .port = GPIOA,
        .pin = GPIO_PIN_0}

////        .data_ready = 0,
//        .value = 0,
//
////        .state = ST_ADC_XX_IDLE,
////        .event = EV_ADC_XX_SEL,
//
//        .acc = 0,
//        .sample_cnt = 0,
//        .avg_ready = 0,
//        .avg_value = 0
};

#define SENSOR_CFG_QTY	(sizeof(task_sensor_cfg_list)/sizeof(task_sensor_cfg_t))

task_sensor_dta_t task_sensor_dta_list[] = {
	{DEL_BTN_XX_MIN, ST_ADC_XX_IDLE, EV_ADC_XX_SEL, 0, 0, 0, 0, 0},

};

#define SENSOR_DTA_QTY	(sizeof(task_sensor_dta_list)/sizeof(task_sensor_dta_t))

/********************** internal functions declaration ***********************/
void task_sensor_statechart(void);

/********************** internal data definition *****************************/
const char *p_task_sensor 		= "Task Sensor (Sensor Statechart)";
const char *p_task_sensor_ 		= "Non-Blocking & Update By Time Code";

/********************** external data declaration ****************************/
uint32_t g_task_sensor_cnt;
volatile uint32_t g_task_sensor_tick_cnt;
temp_objetivo = 0;
/********************** external functions definition ************************/


void task_sensor_init(void *parameters)
{
//    task_sensor_cfg_t *sensor = &task_sensor_cfg_list[0];;
    task_sensor_dta_t *dta = &task_sensor_dta_list[0];

    /* Print */
    LOGGER_INFO(" ");
    LOGGER_INFO("  %s is running - sensor Task", GET_NAME(task_sensor_init));

    /* Init counter */
    g_task_sensor_cnt = G_TASK_SEN_CNT_INIT;
    LOGGER_INFO("   %s = %lu", GET_NAME(g_task_sensor_cnt), g_task_sensor_cnt);



    /* Flags */
//    adc->data_ready = 0;
    dta->avg_ready = 0;

    /* Datos */
    dta->value = 0;
    dta->avg_value = 0;

    /* Promedio */
    dta->acc = 0;
    dta->sample_cnt = 0;

//    /* FSM */
//    adc->state = ST_ADC_XX_IDLE;
//    adc->event = EV_ADC_XX_SEL;


    dta->state = ST_ADC_XX_IDLE;
    dta->event = EV_ADC_XX_SEL;
    dta->tick = 0;

    LOGGER_INFO("   ADC initialized");

//    HAL_ADC_Start_IT(adc->hadc);


}


void task_sensor_update(void *parameters)
{
//    task_adc_cfg_t *adc = (task_adc_cfg_t *)parameters;
//    task_adc_dta_t *dta = &task_adc_dta_list[0];

    bool b_time_update_required = false;

    /* Protect shared resource */
    __asm("CPSID i");
    if (G_TASK_SEN_TICK_CNT_INI < g_task_sensor_tick_cnt)
    {
        g_task_sensor_tick_cnt--;
        b_time_update_required = true;
    }
    __asm("CPSIE i");

    while (b_time_update_required)
    {
        /* Update Task Counter */
        g_task_sensor_cnt++;

        /* Run Task Statechart */
        task_sensor_statechart();

        /* Protect shared resource */
        __asm("CPSID i");
        if (G_TASK_SEN_TICK_CNT_INI < g_task_sensor_tick_cnt)
        {
            g_task_sensor_tick_cnt--;
            b_time_update_required = true;
        }
        else
        {
            b_time_update_required = false;
        }
        __asm("CPSIE i");
    }
}

void task_sensor_statechart(void)
{



	task_sensor_dta_t *sensor_dta = &task_sensor_dta_list[0];

    switch (sensor_dta->state)
    {
        case ST_ADC_XX_IDLE:

            if (sensor_dta->event == EV_ADC_XX_SEL)
            {
                sensor_dta->state = ST_ADC_XX_MEASURE;
            }

            break;

        case ST_ADC_XX_MEASURE:
        	 HAL_ADC_Start_IT(task_sensor_cfg_list[0].hadc);


            if (sensor_dta->avg_ready)
            {
            	sensor_dta->avg_ready = 0;
                sensor_dta->state = ST_ADC_XX_AVERAGE;
            }
            break;

        case ST_ADC_XX_AVERAGE:
        {

//
//            /* Calcular temperatura */
//            temp = (3.30f * 100.0f * (float)adc->avg_value) / 4096.0f;
        	float tension_a3 = ((float)sensor_dta->avg_value/4095.0f) * 3.3f;
        	///Constantes del termistor NTC
        	float beta = 3950.0f;
        	float T0 = 298.15f;      // 25°C en Kelvin
        	float R0 = 10000.0f;

        	///CALCULO LA RESISTENCIA MEDAINTE EL DISVISOR RESISTIVO
        	float r_ntc = (tension_a3*9400.0f) / (3.3f - tension_a3);
        	float tempK = 1.0f / ( (1.0f/T0) + (1.0f/beta)*log(r_ntc/R0) );
        	float tempC = tempK - 273.15f;

        	int tempC_int = (int) (tempC);


            if (tempC_int >= TEMP_OBJETIVO)
            {
            	 put_event_task_system(EV_SYS_FINISH);
;                sensor_dta->state = ST_ADC_XX_IDLE;
            }
            else
            {
                /* si no cumple, podés seguir midiendo */
                sensor_dta->state = ST_ADC_XX_MEASURE;
            }

            break;
        }

        default:

            sensor_dta->state = ST_ADC_XX_IDLE;

            break;
    }

    sensor_dta->event = EV_ADC_XX_NONE;
}
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc)
{
	// Check which version of the adc triggered this callback
	if (hadc == task_sensor_cfg_list->hadc)
	{
		/* Get ADC value */
		task_sensor_dta_list->value = HAL_ADC_GetValue(task_sensor_cfg_list->hadc);
		task_sensor_dta_list->acc+=task_sensor_dta_list->value;
		task_sensor_dta_list->sample_cnt++;
		if (task_sensor_dta_list->sample_cnt >= 10)
		{
		    task_sensor_dta_list->avg_value = task_sensor_dta_list->acc / 10;
		    task_sensor_dta_list->avg_ready = 1;

		    task_sensor_dta_list->acc = 0;
		    task_sensor_dta_list->sample_cnt = 0;
		}
		/* Stop ADC */
		HAL_ADC_Stop_IT(task_sensor_cfg_list->hadc);
	}
}



/********************** end of file ******************************************/
