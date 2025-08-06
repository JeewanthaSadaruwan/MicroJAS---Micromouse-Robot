#include "BT_Com.h"
#include "main.h"
#include <stdio.h>
#include <string.h>
#include <stdarg.h>

extern UART_HandleTypeDef huart4;  // External UART handle for Bluetooth

// Printf-like function for Bluetooth
void BT_printf(const char* format, ...) {
    char buffer[128];  // Buffer for formatted string
    va_list args;
    
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    
    // Transmit via Bluetooth
    HAL_UART_Transmit(&huart4, (uint8_t*)buffer, strlen(buffer), 1000);
}


// void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
// {
//   if(huart->Instance==UART4)
//   {
//     if(Data==78) // 'N'
//     {
//         HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, 0);
//         char response[] = "LED turned OFF\r\n";
//         HAL_UART_Transmit(&huart4, (uint8_t*)response, strlen(response), 1000);
//     }
//     else if (Data==89) // 'Y'
//     {
//         HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, 1);
//         char response[] = "LED turned ON\r\n";
//         HAL_UART_Transmit(&huart4, (uint8_t*)response, strlen(response), 1000);
//     }
//     HAL_UART_Receive_IT(&huart4,&Data,1);
//   }
// }