#include <string.h>
#include "main.h"
#include "freq.h"
extern CAN_HandleTypeDef hcan;

volatile uint32_t IC_Val_Period = 0;
volatile float Frequency = 0.0f;

void CAN_Send_Frequency(float freq_val)
{
    CAN_TxHeaderTypeDef TxHeader;
    uint8_t TxData[4];
    uint32_t TxMailbox;
    TxData[0]=0xA0;
    // Configurare Header
    TxHeader.StdId = 0x123;
    TxHeader.RTR = CAN_RTR_DATA;
    TxHeader.IDE = CAN_ID_STD;
    TxHeader.DLC = 4; // 4 bytes pentru un float
    TxHeader.TransmitGlobalTime = DISABLE;

    memcpy(TxData, &freq_val, 4);

    // Copiem direct reprezentarea binară a float-ului în array-ul de ieșire

    // Verificăm dacă sunt locuri libere în Mailbox înainte de a trimite
    if (HAL_CAN_GetTxMailboxesFreeLevel(&hcan) > 0)
    {
        if (HAL_CAN_AddTxMessage(&hcan, &TxHeader, TxData, &TxMailbox) != HAL_OK)
        {
            // Eroare la adăugare în coadă
        }
    }
}
void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
    HAL_GPIO_TogglePin(LD2_GPIO_Port, LD2_Pin);

    if (htim->Instance == TIM1)
    {

        if (htim->Channel == HAL_TIM_ACTIVE_CHANNEL_1)
        {
            IC_Val_Period = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_1);
            if (IC_Val_Period != 0) {
                Frequency = 1000000.0f / (float)IC_Val_Period;
            }
        }
    }
}
