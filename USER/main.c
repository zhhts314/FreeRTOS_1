#include "led.h"
#include "delay.h"
#include "sys.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
/************************************************
 ALIENTEK Mini STM32F103开发板 FreeRTOS实验2-1
 FreeRTOS移植实验-库函数版本
 技术支持：www.openedv.com
 淘宝店铺：http://eboard.taobao.com 
 关注微信公众平台微信号："正点原子"，免费获取STM32资料。
 广州市星翼电子科技有限公司  
 作者：正点原子 @ALIENTEK
************************************************/

//任务优先级
#define START_TASK_PRIO		1
//任务堆栈大小	
#define START_STK_SIZE 		128  
//任务句柄
TaskHandle_t StartTask_Handler;
//任务函数
void start_task(void *pvParameters);

//任务优先级
#define LED0_TASK_PRIO		2
//任务堆栈大小	
#define LED0_STK_SIZE 		128  
//任务句柄
TaskHandle_t LED0Task_Handler;
//任务函数
void led0_task(void *pvParameters);

//任务优先级
#define Duilief_TASK_PRIO		3
//任务堆栈大小	
#define Duilief_STK_SIZE 		128  
//任务句柄
TaskHandle_t DuiliefTask_Handler;
//任务函数
void Duilief_task(void *pvParameters);

//任务优先级
#define Duilies_TASK_PRIO		4
//任务堆栈大小	
#define Duilies_STK_SIZE 		128  
//任务句柄
TaskHandle_t DuiliesTask_Handler;
//任务函数
void Duilies_task(void *pvParameters);





QueueHandle_t QueueHandle;
//QueueHandle_t IntegerQueue;

void FLASH_ReadWord(uint32_t address,uint32_t *buf,uint8_t len) 
{
		uint8_t i =0;
	  if((address & 0x3) == 0) 
		{
       for(i=0;i<len;i++)
			{
				*buf = *(volatile uint32_t*)address;
				buf++;
				address += 4;
			}
    }
}


//    // 先设置Flash等待周期
//    FLASH_SetLatency(FLASH_Latency_2);
//    
//    // 等待Flash不忙
//    while(FLASH->SR & FLASH_SR_BSY);





//    // ***** 关键：在Flash操作前禁用所有中断 *****
//    __disable_irq();
//    
//    FLASH_Unlock();
//    printf("Flash解锁成功\n");
//    
//    // 擦除页
//    printf("擦除页 0x0801F800...\n");
//    status = FLASH_ErasePage(0x0801F800);
//    if(status != FLASH_COMPLETE) {
//        printf("擦除失败！状态码: %d\n", status);
//        FLASH_Lock();
//        __enable_irq();  // 重新开启中断
//        while(1);
//    }
//    printf("擦除成功\n");
//    
//    // 编程数据
//    printf("编程数据...\n");
//    for(i=0;i<8;i++) {
//        status = FLASH_ProgramWord(0x0801F800+(i*4), dx[i]);
//        if(status != FLASH_COMPLETE) {
//            printf("编程失败在地址 0x%08X，状态码: %d\n", 
//                   0x0801F800+(i*4), status);
//            break;
//        }
//    }
//    
//    FLASH_Lock();
//    
//    // ***** 关键：Flash操作完成后重新开启中断 *****
//    __enable_irq();
//    
//    printf("Flash操作完成\n");
//    
//    // 验证数据

//    FLASH_ReadWord(0x0801F800, verify, 8);
//    
//    printf("原始数据: ");
//    for(i=0;i<8;i++) printf("%d ", dx[i]);
//    printf("\n读取数据: ");
//    for(i=0;i<8;i++) printf("%d ", verify[i]);
//    printf("\n");	


//	//创建开始任务
//    xTaskCreate((TaskFunction_t )start_task,            //任务函数
//                (const char*    )"start_task",          //任务名称
//                (uint16_t       )START_STK_SIZE,        //任务堆栈大小
//                (void*          )NULL,                  //传递给任务函数的参数
//                (UBaseType_t    )START_TASK_PRIO,       //任务优先级
//                (TaskHandle_t*  )&StartTask_Handler);   //任务句柄              
//    vTaskStartScheduler();          //开启任务调度

int main(void)
{
    uint8_t dx[8]={2,3,4,5,6,7,8,9},i=0;
    FLASH_Status status;
		    uint32_t verify[8] = {0};
    

    
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);
    
    // 注意：delay_init()会配置SysTick，但不会立即产生中断
    delay_init();	    				//延时函数初始化	  
//    LED_Init();		  					//初始化LED
    uart_init(9600);
				
//		i= 10000;
//while(i--);				
    
//    printf("开始Flash操作...\n");
//				while(1);
   for(i=0;i<8;i++)
{				
//	while((USART2->SR&0X40)==0);//循环发送,直到发送完毕

		i= 100000;
while(i--);	
    USART2->DR = (u8) dx[i];
	
	
}	
	

}

//开始任务任务函数
void start_task(void *pvParameters)
{
    taskENTER_CRITICAL();           //进入临界区
	
		QueueHandle = xQueueCreate(5,sizeof(uint8_t)*8);
    //创建LED0任务
    xTaskCreate((TaskFunction_t )led0_task,     	
                (const char*    )"led0_task",   	
                (uint16_t       )LED0_STK_SIZE, 
                (void*          )NULL,				
                (UBaseType_t    )LED0_TASK_PRIO,	
                (TaskHandle_t*  )&LED0Task_Handler);

    xTaskCreate((TaskFunction_t )Duilief_task,     	
                (const char*    )"Duilief_task",   	
                (uint16_t       )Duilief_STK_SIZE, 
                (void*          )NULL,				
                (UBaseType_t    )Duilief_TASK_PRIO,	
                (TaskHandle_t*  )&DuiliefTask_Handler); 


    xTaskCreate((TaskFunction_t )Duilies_task,     	
                (const char*    )"Duilies_task",   	
                (uint16_t       )Duilies_STK_SIZE, 
                (void*          )NULL,				
                (UBaseType_t    )Duilies_TASK_PRIO,	
                (TaskHandle_t*  )&DuiliesTask_Handler); 								
								
    vTaskDelete(StartTask_Handler); //删除开始任务
    taskEXIT_CRITICAL();            //退出临界区
}

//LED0任务函数 
void led0_task(void *pvParameters)
{
		UBaseType_t highWaterMark = 0;
	  uint32_t xx[8]={0};
    while(1)
    {
        LED0=~LED0;
        // ????????????
        highWaterMark = uxTaskGetStackHighWaterMark(NULL);
//        printf("Stack high water mark: %u words\n", highWaterMark);
			
			
//				FLASH_ReadWord(0x0802F800,xx,8); 
//							printf("Received: %d, %d, %d, %d, %d, %d, %d, %d\n",
//				xx[0], xx[1], xx[2], xx[3], xx[4], xx[5], xx[6], xx[7]);
			
        vTaskDelay(500);
    }
}   

//LED1任务函数
void Duilief_task(void *pvParameters)
{
		uint8_t txdat[8]={1,2,3,4,5,6,7,8};
    while(1)
    {
				if (xQueueSend(QueueHandle,txdat,pdMS_TO_TICKS(100)) != pdPASS) 
				{
					
				}
        vTaskDelay(1000);									
    }
}


void Duilies_task(void *pvParameters)
{
		uint8_t rdat[8]={0};
    while(1)
    {
			if(xQueueReceive(QueueHandle, rdat, portMAX_DELAY) == pdPASS) 
			{
//				printf("Received: %d, %d, %d, %d, %d, %d, %d, %d\n",
//				rdat[0], rdat[1], rdat[2], rdat[3], rdat[4], rdat[5], rdat[6], rdat[7]);
			}								
    }
}

//队列集
