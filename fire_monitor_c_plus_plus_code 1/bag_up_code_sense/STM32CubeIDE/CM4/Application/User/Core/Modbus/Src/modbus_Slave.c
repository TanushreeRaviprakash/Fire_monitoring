/*
 * modbus_Slave.c
 *
 *  Created on: Jul 22, 2025
 *      Author: jsn
 */

#include "modbus_Slave.h"

uint8_t Holding_Registers_Database[50];
uint8_t RxData[256];
uint8_t TxData[256];
extern UART_HandleTypeDef huart4;

void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
	if (RxData[0] == SLAVE_ID)
	{
		switch (RxData[1]){
		case 0x03:
			readHoldingRegs();
			HAL_UART_Transmit(&huart1,Holding_Registers_Database,sizeof(Holding_Registers_Database),1000);
			break;
		default:
			break;
		}
	}

	HAL_UARTEx_ReceiveToIdle_IT(&huart4, RxData, 256);
}


void sendData (uint8_t *data, int size)
{

	uint16_t crc = crc16(data, size);
	data[size] = crc&0xFF;   // CRC LOW
	data[size+1] = (crc>>8)&0xFF;  // CRC HIGH

	HAL_UART_Transmit(&huart4, data, size+2, 1000);
}

void modbusException (uint8_t exceptioncode)
{
	//| SLAVE_ID | FUNCTION_CODE | Exception code | CRC     |
	//| 1 BYTE   |  1 BYTE       |    1 BYTE      | 2 BYTES |

	TxData[0] = RxData[0];       // slave ID
	TxData[1] = RxData[1]|0x80;  // adding 1 to the MSB of the function code
	TxData[2] = exceptioncode;   // Load the Exception code
	sendData(TxData, 3);         // send Data... CRC will be calculated in the function
}


uint8_t readHoldingRegs (void)
{
	uint16_t startAddr = ((RxData[2]<<8)|RxData[3]);

	uint16_t numRegs = ((RxData[4]<<8)|RxData[5]);
	if ((numRegs<1)||(numRegs>125))
	{
		modbusException (ILLEGAL_DATA_VALUE);
		return 0;
	}

	uint16_t endAddr = startAddr+numRegs-1;
	if (endAddr>49)
	{
		modbusException(ILLEGAL_DATA_ADDRESS);   // send an exception
		return 0;
	}

	// Prepare TxData buffer

	//| SLAVE_ID | FUNCTION_CODE | BYTE COUNT | DATA      | CRC     |
	//| 1 BYTE   |  1 BYTE       |  1 BYTE    | N*2 BYTES | 2 BYTES |

	TxData[0] = SLAVE_ID;
	TxData[1] = RxData[1];
	TxData[2] = numRegs*2;
	int indx = 3;

	for (int i=0; i<numRegs; i++)   // Load the actual data into TxData buffer
	{
		TxData[indx++] = (Holding_Registers_Database[startAddr]);
		startAddr++;
	}

	sendData(TxData, indx);
	return 1;
}
