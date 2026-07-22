
#include "task_memoria.h"

#include "stm32f1xx.h"
#include "string.h"

user_config_t user_config_list[MAX_USERS];

//uint32_t GetPage(uint32_t Addr)
//{
//  uint32_t page = 0;
//
//  // En el STM32F103, las páginas empiezan en 0x08000000
//  // y cada página mide FLASH_PAGE_SIZE (1024 bytes o 1KB)
//  page = (Addr - FLASH_BASE) / FLASH_PAGE_SIZE;
//
//  return page;
//}
static uint32_t GetPage(uint32_t Address)
{
    // En la serie F1, simplemente alineamos la dirección al inicio de la página (1KB)
    return (Address & ~(FLASH_PAGE_SIZE - 1));
}
//uint32_t Flash_Write_Data (uint32_t StartPageAddress, uint32_t *Data, uint16_t numberofwords)
//{
//
//	static FLASH_EraseInitTypeDef EraseInitStruct;
//	uint32_t PAGEError;
//	int sofar=0;
//
//	  /* Unlock the Flash to enable the flash control register access *************/
//	   HAL_FLASH_Unlock();
//
//	   /* Erase the user Flash area*/
//
//	  uint32_t StartPage = GetPage(StartPageAddress);
//	  uint32_t EndPageAdress = StartPageAddress + numberofwords*4;
//	  uint32_t EndPage = GetPage(EndPageAdress);
//
//	   /* Fill EraseInit structure*/
//	   EraseInitStruct.TypeErase   = FLASH_TYPEERASE_PAGES;
////	   EraseInitStruct.PageAddress = StartPage;
//	   EraseInitStruct.PageAddress = StartPageAddress;
//	   //	   EraseInitStruct.NbPages     = ((EndPage - StartPage)/FLASH_PAGE_SIZE) +1;
//	   EraseInitStruct.NbPages = (EndPage - StartPage) + 1;
//
//	   if (HAL_FLASHEx_Erase(&EraseInitStruct, &PAGEError) != HAL_OK)
//	   {
//	     /*Error occurred while page erase.*/
//		  return HAL_FLASH_GetError ();
//	   }
//
//	   /* Program the user Flash area word by word*/
//
//	   while (sofar<numberofwords)
//	   {
//	     if (HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, StartPageAddress, Data[sofar]) == HAL_OK)
//	     {
//	    	 StartPageAddress += 4;  // use StartPageAddress += 2 for half word and 8 for double word
//	    	 sofar++;
//	     }
//	     else
//	     {
//	       /* Error occurred while writing data in Flash memory*/
//	    	 return HAL_FLASH_GetError ();
//	     }
//	   }
//	   HAL_FLASH_Lock();
//
//	   return 0;
//}

uint32_t Flash_Write_Data (uint32_t StartPageAddress, uint32_t *Data, uint16_t numberofwords)
{
    static FLASH_EraseInitTypeDef EraseInitStruct;
    uint32_t PAGEError;
    HAL_StatusTypeDef status;

    HAL_FLASH_Unlock();

    // 1. Calculamos dirección de inicio y fin
    uint32_t StartPageAddr = GetPage(StartPageAddress);
    uint32_t EndPageAddr   = GetPage(StartPageAddress + (numberofwords * 4) - 1);

    // 2. Configuramos el borrado
    EraseInitStruct.TypeErase   = FLASH_TYPEERASE_PAGES;
    EraseInitStruct.PageAddress = StartPageAddr; // DIRECCIÓN REAL
    // Calculamos cuántas páginas hay entre inicio y fin
    EraseInitStruct.NbPages     = ((EndPageAddr - StartPageAddr) / FLASH_PAGE_SIZE) + 1;

    // 3. Borramos
    status = HAL_FLASHEx_Erase(&EraseInitStruct, &PAGEError);
    if (status != HAL_OK) {
        HAL_FLASH_Lock();
        return HAL_FLASH_GetError();
    }

    // 4. Programamos palabra por palabra (32 bits)
    for (int i = 0; i < numberofwords; i++) {
        if (HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, StartPageAddress, Data[i]) == HAL_OK) {
            StartPageAddress += 4;
        } else {
            HAL_FLASH_Lock();
            return HAL_FLASH_GetError();
        }
    }

    HAL_FLASH_Lock();
    return HAL_OK;
}
void Flash_Read_Data (uint32_t StartPageAddress, uint32_t *RxBuf, uint16_t numberofwords){
	   	while (numberofwords>0)
	   	{
	   		*RxBuf = *(__IO uint32_t *)StartPageAddress; //el IO es volatile, estaba escrito asi en controllerstech
	   		StartPageAddress += 4;
	   		RxBuf++;
	   		numberofwords--;
	   	}
}

mode_t get_last_mode(void){
	//uso el usuario 0 como el ultimo "estado"
	return (mode_t)user_config_list[0].mode;
	}

void set_last_mode(mode_t mode, uint8_t temp) {
	// Actualizamos el "Usuario 0" que representa el estado actual
	    user_config_list[0].mode = (uint8_t)mode;
	    user_config_list[0].custom_temp = temp;

	    // Persistimos el cambio en la Flash (esto guarda a todos los usuarios de una vez)
	    mem_save_all_users();
}



///Funciones para guardar usuarios

/**
 * @brief Guarda la lista completa de usuarios en la Flash
 */
void mem_save_all_users(void) {
    // Cast del array a uint32_t* y escribimos MAX_USERS palabras
    Flash_Write_Data(ADDR_USER_PRESETS, (uint32_t *)user_config_list, MAX_USERS);
}

//Cargo la Flash con la struct
void mem_init(void) {
    // Leemos la página completa y la volcamos al array en RAM
	memset(user_config_list, 0, sizeof(user_config_list)); // Limpieza previa
    // Cada struct mide 4 bytes, leemos 4 palabras de 32 bits
    Flash_Read_Data(ADDR_USER_PRESETS, (uint32_t *)user_config_list, MAX_USERS);

    // Opcional: Si la memoria está vacía (0xFF), inicializar con valores por defecto
    for(int i = 0; i < MAX_USERS; i++) {
        if (user_config_list[i].user_id == 0xFF) {
            user_config_list[i].user_id = i;
            user_config_list[i].mode = MODE_MATE;
            user_config_list[i].custom_temp = 80;
            user_config_list[i].padding = 0;
        }
        mem_save_all_users();
    }
}


/**
 * @brief Modifica un usuario específico en RAM y lo persiste en Flash
 */
void mem_update_user(uint8_t id, mode_t mode, uint8_t temp) {
    if (id < MAX_USERS) {
        user_config_list[id].user_id = id;
        user_config_list[id].mode = (uint8_t)mode;
        user_config_list[id].custom_temp = temp;

        //guardamos cambios
        mem_save_all_users();
    }
}

