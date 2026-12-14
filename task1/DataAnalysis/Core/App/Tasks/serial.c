

#include "cmsis_os2.h"
#include "main.h"
#include <stdint.h>
#include "serial.h"

void StartSerialTask(void *argument){
    uint8_t command[25];
    uint8_t CommandIndex=0;
    uint8_t CommandLength=0;
    motor MotorInf;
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
                MotorInf.speed = *(float*)&command[4];
                MotorInf.position = *(float*)&command[8];
                MotorInf.current = *(float*)&command[12];
            }
            

            CommandIndex = 0;
            CommandLength = 0;
        }
        
        osDelay(10);
    }
}

void StartOLEDTask(void *argument){
    for(;;){
        
        osDelay(1);
    }
}

