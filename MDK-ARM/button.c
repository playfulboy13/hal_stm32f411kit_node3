#include "button.h"

void TaskButton(void *pvParameters)
{
		
	while(1)
	{
		if(HAL_GPIO_ReadPin(BT_GPIO_Port,BT_Pin)==0)
		{
			//vTaskDelay(pdMS_TO_TICKS(100));
		
			
		}
		vTaskDelay(pdMS_TO_TICKS(100));
	}
}