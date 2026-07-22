/* Project includes. */
#include "task_pwm1.h"
#include "main.h"

///PWM PAAA

/* App includes. */
#include <stdlib.h>
#include "logger.h"
#include <stdint.h>
#include <stdbool.h>

/* Application includes. */


/********************** macros and definitions *******************************/



#define DELAY_TICKS (4)
#define STEP (100)
#define PERIOD (65535)


static const note_t finish_melody[] =
{
    {2000, 500},
    {0,    250},
    {2000, 500},
    {0,    250},
    {2000, 500}
};
/********************** external data declaration *****************************/
extern TIM_HandleTypeDef htim1;
extern DMA_HandleTypeDef hdma_tim1_ch1;

/********************** external functions definition ************************/

/********************** internal data declaration ****************************/
uint32_t tickstart;


/********************** internal data definition *****************************/
const task_pwm_cfg_t task_pwm_cfg_list[]= {
	    {
	        .htim           = &htim1,
	        .channel        = TIM_CHANNEL_1,
	        .timer_clock_hz   = 1000000, //sale del prescaler en 72-1 y el counter period (ARR) en 100-1
	        .default_freq   = 2000, //frec predeterminada, audible
	        .default_duty   = 50
	    }
};


static task_pwm_dta_t task_pwm_dta =
{
    .busy          = false,
    .tick          = 0,
    .note_index    = 0,
    .melody_length = 0
};


/********************** internal functions definitions ***********************/
void pwm_init(void)
{
    task_pwm_dta.busy = false;

    task_pwm_dta.tick = 0;

    task_pwm_dta.note_index = 0;

    task_pwm_dta.melody_length = 0;

    HAL_TIM_PWM_Start(task_pwm_cfg_list[0].htim,
                      task_pwm_cfg_list[0].channel);

    __HAL_TIM_SET_COMPARE(task_pwm_cfg_list[0].htim,
                          task_pwm_cfg_list[0].channel,
                          0);
}

bool pwm_is_busy(void)
{
    return task_pwm_dta.busy;
}

static void buzzer_set_frequency(uint16_t freq)
{
    uint32_t arr;

    if(freq == 0)
    {
        __HAL_TIM_SET_COMPARE(
            task_pwm_cfg_list[0].htim,
            task_pwm_cfg_list[0].channel,
            0);
        return;
    }

    arr = task_pwm_cfg_list[0].timer_clock_hz/freq - 1;

    __HAL_TIM_SET_AUTORELOAD(
        task_pwm_cfg_list[0].htim,
        arr);

    __HAL_TIM_SET_COMPARE(
        task_pwm_cfg_list[0].htim,
        task_pwm_cfg_list[0].channel,
        arr/2);

    __HAL_TIM_SET_COUNTER(
        task_pwm_cfg_list[0].htim,
        0);

//    __HAL_TIM_GENERATE_EVENT(
//        task_pwm_cfg_list[0].htim,
//        TIM_EVENTSOURCE_UPDATE);
}

void buzzer_play_finish_melody(void)
{
    task_pwm_dta.busy = true;

    task_pwm_dta.note_index = 0;

    task_pwm_dta.tick = HAL_GetTick();

    buzzer_set_frequency(finish_melody[task_pwm_dta.note_index].freq);
    task_pwm_dta.melody_length = sizeof(finish_melody)/sizeof(note_t);
}


//mini funcion para no bloquear las demas funciones -> podria usar DMA?
void pwm_update(void)
{
    if(!task_pwm_dta.busy)
    {
        return;
    }

    if(HAL_GetTick() - task_pwm_dta.tick >=
       finish_melody[task_pwm_dta.note_index].duration)
    {
        task_pwm_dta.note_index++;

        if(task_pwm_dta.note_index >=
           task_pwm_dta.melody_length)
        {
            task_pwm_dta.busy = false;

            buzzer_set_frequency(0);

            return;
        }

        buzzer_set_frequency(
            finish_melody[
                task_pwm_dta.note_index
            ].freq
        );

        task_pwm_dta.tick = HAL_GetTick();
    }
}





//    __HAL_TIM_SET_AUTORELOAD(htim, period); //cambia el ARR -> modifica frec
//
//    __HAL_TIM_SET_COMPARE(htim, channel, pulse); //cambia el CCR -> modifica duty cycle
//
//    __HAL_TIM_SET_COUNTER(htim, 0); //reinicia contador

//    __HAL_TIM_GENERATE_EVENT(htim, TIM_EVENTSOURCE_UPDATE); //actualiza	para cargar rapido ARR y CCR



/********************** end of file ******************************************/
