

#include "cmsis_os2.h"
#include "main.h"
#include <stdint.h>
#include <string.h>
#include "serial.h"
#include "oled.h"
#include "stdio.h"
#include "font.h"

extern UART_HandleTypeDef huart1;
char check[]="fuck";
extern uint8_t bufcheck;
extern motor MotorInf;
void StartSerialTask(void *argument){
    uint8_t command[25];
    uint8_t CommandIndex=0;
    uint8_t CommandLength=0;
    
    
    for(;;){
        uint8_t receive;
        osMessageQueueGet(SerialQueueHandle, &receive, 0, 20);
        //HAL_UART_Transmit(&huart1, &bufcheck, sizeof(bufcheck), 200);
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
            if(receive > 25 || receive <4){
                CommandIndex=0;
                continue;
            }
            command[2] = receive;
            CommandIndex++;
            CommandLength = receive;
        }else{
            command[CommandIndex++] = receive;
            if(CommandIndex == CommandLength){
                MotorInf.speed = *(float*)&command[3];
                MotorInf.position = *(float*)&command[7];
                MotorInf.current = *(float*)&command[11];
                CommandIndex = 0;
                CommandLength = 0;
                // char tmp[64];
                // sprintf(tmp, "s=%.2f,p=%.2f,c=%.2f\r\n",MotorInf.speed, MotorInf.position, MotorInf.current);
                // HAL_UART_Transmit(&huart1, (uint8_t*)tmp, strlen(tmp), 100);
            }
            

            
        }
        char tmp[64];
        sprintf(tmp, "commandindex%d\r\n",CommandIndex);
        HAL_UART_Transmit(&huart1, (uint8_t*)tmp, strlen(tmp), 100);
       osDelay(20);
    }
}

void StartOLEDTask(void *argument){
    for(;;){
        OLED_NewFrame();
        char send[15];
        memset(&send, 0,sizeof(send));
        sprintf(send,"speed:%05.1f",MotorInf.speed);
        OLED_PrintASCIIString(0,0, send, &afont16x8, OLED_COLOR_NORMAL);
        memset(&send, 0,sizeof(send));
        sprintf(send,"position:%05.1f",MotorInf.position);
        OLED_PrintASCIIString(0,32, send, &afont16x8, OLED_COLOR_NORMAL);
        memset(&send, 0,sizeof(send));
        sprintf(send,"current:%05.1f",MotorInf.current);
        OLED_PrintASCIIString(0,48, send, &afont16x8, OLED_COLOR_NORMAL);
        OLED_ShowFrame();
        osDelay(10);
    }
}

