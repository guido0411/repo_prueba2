/*
 * task_memoria.h
 *
 *  Created on: Apr 27, 2026
 *      Author: Usuario
 */

#ifndef INC_TASK_MEMORIA_H_
#define INC_TASK_MEMORIA_H_

#include <stdint.h>

/********************** macros ***********************************************/

#define ADDR_USER_PRESETS 0x0801FC00

#define MAX_USERS 4
/********************** CPP guard ********************************************/
#ifdef __cplusplus
extern "C" {
#endif
/********************** typedef **********************************************/

typedef enum {
    MODE_MATE,
    MODE_TE,
    MODE_PERSONALIZADO,
} mode_t;

typedef struct {
    uint8_t  user_id;
    uint8_t  mode;
    uint8_t  custom_temp;
    uint8_t  padding;     // Alineación a 32 bits (importante para tus funciones)
} user_config_t;

/********************** external functions declaration ***********************/
extern mode_t get_last_mode(void);
extern void set_last_mode(mode_t mode, uint8_t temp);
extern void mem_init(void);
extern void mem_save_all_users(void);
extern void mem_update_user(uint8_t id, mode_t mode, uint8_t temp);


/********************** external data declaration ****************************/
extern user_config_t user_config_list[MAX_USERS];
/********************** End of CPP guard *************************************/
#ifdef __cplusplus
}
#endif


#endif /* INC_TASK_MEMORIA_H_ */
