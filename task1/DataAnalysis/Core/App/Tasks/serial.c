

#include "cmsis_os2.h"
#include "main.h"
#include <stdint.h>
#include <string.h>
#include "serial.h"
#include "stdio.h"
#include "stm32f1xx_hal_gpio.h"
#include "CRC8_CRC16.h"

extern UART_HandleTypeDef huart1;
char check[]="fuck";
extern uint8_t bufcheck;
extern motor MotorInf;
int counter=0;
char tmp[64];


void StartSerialTask(void *argument){
    uint8_t command[25];
    uint8_t CommandIndex=0;
    uint8_t CommandLength=0;
    
    
    for(;;){
        
        
        uint8_t receive;
        
        osMessageQueueGet(SerialQueueHandle, &receive, 0, osWaitForever);
        if(CommandIndex == 0){
            if(receive == 0xaa ){
                command[0] = 0xaa;
                CommandIndex++;
            }
        }else if(CommandIndex == 1){
            if(receive == 0x55){
                command[1] = 0x55;
                CommandIndex++;
            }else{
                CommandIndex = 0;
            } 
        }else if(CommandIndex == 2){
            if(receive == 1){
                command[2] = receive;
                CommandIndex++;
            }else{
                CommandIndex = 0;
            }
        }else if(CommandIndex == 3){
            if(receive != 0x0c){
                CommandIndex=0;
                continue;
            }
            command[3] = receive;
            CommandIndex++;
            CommandLength = receive;
        }else{
            command[CommandIndex++] = receive;
            if(CommandIndex == 18){
                if(!verify_CRC16_check_sum(command,18)){
                    CommandIndex = 0;
                    CommandLength=0;
                    continue;
                }
            }
            if(CommandIndex == 20){
                if(command[18] == 0x0d && command[19] == 0x0a){
                    MotorInf.speed = *(float*)&command[4];
                    MotorInf.position = *(float*)&command[8];
                    MotorInf.current = *(float*)&command[12];
                    snprintf(tmp,sizeof(tmp), "s=%.2f,p=%.2f,c=%.2f\r\n",MotorInf.speed, MotorInf.position, MotorInf.current);
                    HAL_UART_Transmit(&huart1, (uint8_t*)tmp, strlen(tmp), 100);
                    CommandIndex = 0;
                    CommandLength = 0;
                }else{
                    CommandIndex = 0;
                    CommandLength = 0;
                }
                    
            }
        }
                
    }
}


void StartLEDTask(void *argument){
    for(;;){
        HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_13);
        osDelay(500);
    }
}
        //else if(CommandIndex == 2){
        
        // }else{
            
                
        //         snprintf(tmp,sizeof(tmp), "s=%.2f,p=%.2f,c=%.2f\r\n",MotorInf.speed, MotorInf.position, MotorInf.current);
        //         HAL_UART_Transmit(&huart1, (uint8_t*)tmp, strlen(tmp), 100);
        //     }
        // }

        // char tmp[64];
        // sprintf(tmp, "commandindex%d\r\n",CommandIndex);
        // HAL_UART_Transmit(&huart1, (uint8_t*)tmp, strlen(tmp), 100);
        
    



