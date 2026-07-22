/*
 * task_adc.h
 *
 *  Created on: Mar 22, 2026
 *      Author: Usuario
 */

#ifndef INC_TASK_SENSOR_ATTRIBUTE_H_
#define INC_TASK_SENSOR_ATTRIBUTE_H_

/********************** CPP guard ********************************************/
#ifdef __cplusplus
extern "C" {
#endif

/* Events to excite Task Sensor */
typedef enum task_sensor_ev {EV_ADC_XX_SEL, //el usuario selecciono el modo
						EV_ADC_XX_MEASURE,
						EV_ADC_XX_AVERAGE,
						EV_ADC_XX_NONE} task_sensor_ev_t;

/* States of Task Sensor */
typedef enum task_sensor_st {ST_ADC_XX_IDLE,
 							 ST_ADC_XX_MEASURE,
 							 ST_ADC_XX_AVERAGE} task_sensor_st_t;

typedef struct {
    ADC_HandleTypeDef *hadc;
    uint32_t channel;
    GPIO_TypeDef *port;
    uint16_t pin;} task_sensor_cfg_t;


typedef struct
{
	uint32_t			tick;
	task_sensor_st_t	state;
	task_sensor_ev_t	event;

	uint32_t value;
	uint32_t acc;        // acumulador
	uint8_t sample_cnt;  // contador de muestras
	volatile uint8_t avg_ready;   // flag: promedio listo
	uint32_t avg_value;  // valor promediado


} task_sensor_dta_t;


/********************** external data declaration ****************************/
extern task_sensor_dta_t task_sensor_dta_list[];
extern task_sensor_cfg_t task_sensor_cfg_list[];
/********************** End of CPP guard *************************************/
#ifdef __cplusplus
}
#endif
#endif /* INC_TASK_SENSOR_ATTRIBUTE_H_ */
