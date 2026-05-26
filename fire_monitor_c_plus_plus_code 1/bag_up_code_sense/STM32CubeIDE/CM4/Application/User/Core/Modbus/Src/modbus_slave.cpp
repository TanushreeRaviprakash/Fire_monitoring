/**
 ******************************************************************************
 * @file    Modbus_Slave.cpp
 * @brief   Implementation file for Modbus RTU slave driver (Class-based)
 *
 * @note    This file provides a C++ class-based implementation of a Modbus RTU
 *          slave that supports FreeRTOS integration, synchronization,
 *          and communication with system modules (sensors, buzzer, etc.).
 *
 * @addtogroup Communication_Drivers
 * @{
 ******************************************************************************
 */

#include "modbus_slave.hpp"
#include "string.h"
#include "stdio.h"

/* =================================================================================================
 *   External Handles
 * =================================================================================================
 */
extern UART_HandleTypeDef huart4;
extern UART_HandleTypeDef huart1;

// Define static storage
//uint8_t ModbusSlave::Holding_Registers_Database[50] = {0};
//uint8_t ModbusSlave::RxData[256] = {0};
//uint8_t ModbusSlave::TxData[256] = {0};

// ---------------- CRC lookup tables (kept identical to original C) ----------------
namespace {
static const uint8_t table_crc_hi[] = {
    0x00,0xC1,0x81,0x40,0x01,0xC0,0x80,0x41,0x01,0xC0,0x80,0x41,0x00,0xC1,0x81,0x40,
    0x01,0xC0,0x80,0x41,0x00,0xC1,0x81,0x40,0x00,0xC1,0x81,0x40,0x01,0xC0,0x80,0x41,
    0x01,0xC0,0x80,0x41,0x00,0xC1,0x81,0x40,0x00,0xC1,0x81,0x40,0x01,0xC0,0x80,0x41,
    0x00,0xC1,0x81,0x40,0x01,0xC0,0x80,0x41,0x01,0xC0,0x80,0x41,0x00,0xC1,0x81,0x40,
    0x01,0xC0,0x80,0x41,0x00,0xC1,0x81,0x40,0x00,0xC1,0x81,0x40,0x01,0xC0,0x80,0x41,
    0x00,0xC1,0x81,0x40,0x01,0xC0,0x80,0x41,0x01,0xC0,0x80,0x41,0x00,0xC1,0x81,0x40,
    0x00,0xC1,0x81,0x40,0x01,0xC0,0x80,0x41,0x01,0xC0,0x80,0x41,0x00,0xC1,0x81,0x40,
    0x00,0xC1,0x81,0x40,0x01,0xC0,0x80,0x41,0x01,0xC0,0x80,0x41,0x00,0xC1,0x81,0x40,
    0x00,0xC1,0x81,0x40,0x01,0xC0,0x80,0x41,0x00,0xC1,0x81,0x40,0x01,0xC0,0x80,0x41,
    0x01,0xC0,0x80,0x41,0x00,0xC1,0x81,0x40,0x01,0xC0,0x80,0x41,0x00,0xC1,0x81,0x40,
    0x00,0xC1,0x81,0x40,0x01,0xC0,0x80,0x41,0x01,0xC0,0x80,0x41,0x00,0xC1,0x81,0x40,
    0x00,0xC1,0x81,0x40,0x01,0xC0,0x80,0x41,0x01,0xC0,0x80,0x41,0x00,0xC1,0x81,0x40,
    0x01,0xC0,0x80,0x41,0x00,0xC1,0x81,0x40,0x01,0xC0,0x80,0x41,0x01,0xC0,0x80,0x41,
    0x00,0xC1,0x81,0x40,0x00,0xC1,0x81,0x40,0x01,0xC0,0x80,0x41,0x00,0xC1,0x81,0x40,
    0x01,0xC0,0x80,0x41,0x01,0xC0,0x80,0x41,0x00,0xC1,0x81,0x40,0x01,0xC0,0x80,0x41,
    0x00,0xC1,0x81,0x40,0x00,0xC1,0x81,0x40,0x01,0xC0,0x80,0x41,0x01,0xC0,0x80,0x41
};

static const uint8_t table_crc_lo[] = {
    0x00,0xC0,0xC1,0x01,0xC3,0x03,0x02,0xC2,0xC6,0x06,0x07,0xC7,0x05,0xC5,0xC4,0x04,
    0xCC,0x0C,0x0D,0xCD,0x0F,0xCF,0xCE,0x0E,0x0A,0xCA,0xCB,0x0B,0xC9,0x09,0x08,0xC8,
    0xD8,0x18,0x19,0xD9,0x1B,0xDB,0xDA,0x1A,0x1E,0xDE,0xDF,0x1F,0xDD,0x1D,0x1C,0xDC,
    0x14,0xD4,0xD5,0x15,0xD7,0x17,0x16,0xD6,0xD2,0x12,0x13,0xD3,0x11,0xD1,0xD0,0x10,
    0xF0,0x30,0x31,0xF1,0x33,0xF3,0xF2,0x32,0x36,0xF6,0xF7,0x37,0xF5,0x35,0x34,0xF4,
    0x3C,0xFC,0xFD,0x3D,0xFF,0x3F,0x3E,0xFE,0xFA,0x3A,0x3B,0xFB,0x39,0xF9,0xF8,0x38,
    0x28,0xE8,0xE9,0x29,0xEB,0x2B,0x2A,0xEA,0xEE,0x2E,0x2F,0xEF,0x2D,0xED,0xEC,0x2C,
    0xE4,0x24,0x25,0xE5,0x27,0xE7,0xE6,0x26,0x22,0xE2,0xE3,0x23,0xE1,0x21,0x20,0xE0,
    0xA0,0x60,0x61,0xA1,0x63,0xA3,0xA2,0x62,0x66,0xA6,0xA7,0x67,0xA5,0x65,0x64,0xA4,
    0x6C,0xAC,0xAD,0x6D,0xAF,0x6F,0x6E,0xAE,0xAA,0x6A,0x6B,0xAB,0x69,0xA9,0xA8,0x68,
    0x78,0xB8,0xB9,0x79,0xBB,0x7B,0x7A,0xBA,0xBE,0x7E,0x7F,0xBF,0x7D,0xBD,0xBC,0x7C,
    0xB4,0x74,0x75,0xB5,0x77,0xB7,0xB6,0x76,0x72,0xB2,0xB3,0x73,0xB1,0x71,0x70,0xB0,
    0x50,0x90,0x91,0x51,0x93,0x53,0x52,0x92,0x96,0x56,0x57,0x97,0x55,0x95,0x94,0x54,
    0x9C,0x5C,0x5D,0x9D,0x5F,0x9F,0x9E,0x5E,0x5A,0x9A,0x9B,0x5B,0x99,0x59,0x58,0x98,
    0x88,0x48,0x49,0x89,0x4B,0x8B,0x8A,0x4A,0x4E,0x8E,0x8F,0x4F,0x8D,0x4D,0x4C,0x8C,
    0x44,0x84,0x85,0x45,0x87,0x47,0x46,0x86,0x82,0x42,0x43,0x83,0x41,0x81,0x80,0x40
};
} // namespace

/* ================================================================================================
 *   ModbusSlave Implementation
 * ================================================================================================ */

/**
 * @brief   Singleton accessor for ModbusSlave instance
 * @return  Reference to the unique ModbusSlave instance
 */
ModbusSlave& ModbusSlave::getInstance() {
    static ModbusSlave instance;
    return instance;
}

/**
 * @brief   Constructor - Initializes buffers
 */
ModbusSlave::ModbusSlave() {
    // zero buffers
    ::memset(Holding_Registers_Database, 0, sizeof(Holding_Registers_Database));
    ::memset(Holding_Registers_Database_1, 0, sizeof(Holding_Registers_Database_1));
    ::memset(RxData, 0, sizeof(RxData));
    ::memset(TxData, 0, sizeof(TxData));
}

/**
 * @brief   Initialize Modbus slave by starting UART reception with idle detection
 * @note    Uses HAL_UARTEx_ReceiveToIdle_IT for continuous reception
 */
bool ModbusSlave::init() {
    HAL_UARTEx_ReceiveToIdle_IT(&huart4, RxData, sizeof(RxData));
    return true;
}

/**
 * @brief   UART RX Event handler (called when data is received)
 * @param   huart UART handle
 * @param   Size  Number of bytes received
 */
void ModbusSlave::onRxEvent(UART_HandleTypeDef *huart, uint16_t Size) {
    (void)Size; // Not used, preserved for callback compatibility

    if (RxData[0] == SLAVE_ID) {
        switch (RxData[1]) {
            case 0x03: // Function code 0x03 - Read Holding Registers
                readHoldingRegs();
                HAL_UART_Transmit(&huart1, Holding_Registers_Database, sizeof(Holding_Registers_Database), 1000);
                break;

            case 0x04: // Function code 0x04 - Read Input Registers (custom usage for sensor status)
                readHoldingRegs_1();
                HAL_UART_Transmit(&huart1, Holding_Registers_Database_1, sizeof(Holding_Registers_Database_1), 1000);
                break;

            default:   // Unsupported function codes ignored
                break;
        }
    }

    // Re-arm UART reception for next packet
    HAL_UARTEx_ReceiveToIdle_IT(&huart4, RxData, sizeof(RxData));
}

/**
 * @brief   Send Modbus frame with appended CRC
 * @param   data Buffer containing data
 * @param   size Number of data bytes (CRC will be added)
 */
void ModbusSlave::sendData(uint8_t *data, int size) {
    uint16_t crc = ModbusSlave::crc16(data, static_cast<uint16_t>(size));

    // Append CRC (Low byte first, High byte second)
    data[size]   = static_cast<uint8_t>(crc & 0xFF);
    data[size+1] = static_cast<uint8_t>((crc >> 8) & 0xFF);

    // Transmit over Modbus UART
    transmitRaw(data, static_cast<size_t>(size) + 2);
}

/**
 * @brief   Send Modbus exception response
 * @param   exceptioncode Exception code to send
 */
void ModbusSlave::modbusException(uint8_t exceptioncode) {
    TxData[0] = RxData[0];                      // Slave ID
    TxData[1] = static_cast<uint8_t>(RxData[1] | 0x80); // Function code + error flag
    TxData[2] = exceptioncode;                  // Exception code
    sendData(TxData, 3);
}

/**
 * @brief   Handle function code 0x03 (Read Holding Registers)
 * @return  1 if successful, 0 otherwise
 */
uint8_t ModbusSlave::readHoldingRegs(void) {
    uint16_t startAddr = static_cast<uint16_t>((RxData[2] << 8) | RxData[3]);
    uint16_t numRegs   = static_cast<uint16_t>((RxData[4] << 8) | RxData[5]);

    // Validate request
    if ((numRegs < 1) || (numRegs > 125)) {
        modbusException(ILLEGAL_DATA_VALUE);
        return 0;
    }

    uint16_t endAddr = static_cast<uint16_t>(startAddr + numRegs - 1);
    if (endAddr > 49) {
        modbusException(ILLEGAL_DATA_ADDRESS);
        return 0;
    }

    // Construct response
    TxData[0] = SLAVE_ID;
    TxData[1] = RxData[1];                  // Function code
    TxData[2] = static_cast<uint8_t>(numRegs * 2); // Byte count
    int indx = 3;

    // Copy requested registers (1 byte per register)
    for (uint16_t i = 0; i < numRegs; ++i) {
        TxData[indx++] = Holding_Registers_Database[startAddr++];
    }

    sendData(TxData, indx);
    return 1;
}

/**
 * @brief   Handle function code 0x04 (Read Input Registers / Sensor status)
 * @return  1 if successful, 0 otherwise
 */
uint8_t ModbusSlave::readHoldingRegs_1(void) {
    uint16_t startAddr = static_cast<uint16_t>((RxData[2] << 8) | RxData[3]);
    uint16_t numRegs   = static_cast<uint16_t>((RxData[4] << 8) | RxData[5]);

    // Validate request
    if ((numRegs < 1) || (numRegs > 125)) {
        modbusException(ILLEGAL_DATA_VALUE);
        return 0;
    }

    uint16_t endAddr = static_cast<uint16_t>(startAddr + numRegs - 1);
    if (endAddr > 49) {
        modbusException(ILLEGAL_DATA_ADDRESS);
        return 0;
    }

    // Construct response
    TxData[0] = SLAVE_ID;
    TxData[1] = RxData[1];                  // Function code
    TxData[2] = static_cast<uint8_t>(numRegs * 2); // Byte count
    int indx = 3;

    // Copy requested registers
    for (uint16_t i = 0; i < numRegs; ++i) {
        TxData[indx++] = Holding_Registers_Database_1[startAddr++];
    }

    sendData(TxData, indx);
    return 1;
}

/**
 * @brief   Transmit raw data over UART
 * @param   data Data buffer
 * @param   len  Length of data
 */
void ModbusSlave::transmitRaw(const uint8_t *data, size_t len) {
    HAL_UART_Transmit(&huart4, const_cast<uint8_t*>(data), static_cast<uint16_t>(len), 1000);
}

/**
 * @brief   Compute Modbus CRC16
 * @param   buffer Data buffer
 * @param   buffer_length Length of buffer
 * @return  16-bit CRC value
 */
uint16_t ModbusSlave::crc16(uint8_t *buffer, uint16_t buffer_length) {
    uint8_t crc_hi = 0xFF;
    uint8_t crc_lo = 0xFF;
    unsigned int i;

    while (buffer_length--) {
        i = static_cast<unsigned int>(crc_lo ^ *buffer++);
        crc_lo = static_cast<uint8_t>(crc_hi ^ table_crc_hi[i]);
        crc_hi = table_crc_lo[i];
    }

    return static_cast<uint16_t>((crc_hi << 8) | crc_lo);
}

/* ================================================================================================
 *   C Wrappers (for C code compatibility with C++ implementation)
 * ================================================================================================ */
extern "C" {

// Initialize Modbus slave
bool Modbus_Init_Wrapper(void) {
    return ModbusSlave::getInstance().init();
}

// HAL callback wrapper for UART RxEvent
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size) {
    ModbusSlave::getInstance().onRxEvent(huart, Size);
}

// Compatibility wrappers for register read functions
uint8_t Modbus_readHoldingRegs_Wrapper(void) {
    return ModbusSlave::getInstance().readHoldingRegs();
}

uint8_t Modbus_readHoldingRegs_1_Wrapper(void) {
    return ModbusSlave::getInstance().readHoldingRegs_1();
}

void Modbus_sendData_Wrapper(uint8_t *data, int size) {
    ModbusSlave::getInstance().sendData(data, size);
}

} // extern "C"

/* ================================================================================================
 *   Additional Accessor Wrappers
 * ================================================================================================ */
extern "C" {
    uint8_t* Modbus_GetHoldingRegister(uint8_t index) {
        return &ModbusSlave::getInstance().Holding_Registers_Database[index];
    }

    uint8_t* Modbus_GetHoldingRegister_1(uint8_t index) {
        return &ModbusSlave::getInstance().Holding_Registers_Database_1[index];
    }

    uint8_t* Modbus_GetRxData() {
        return ModbusSlave::getInstance().RxData;
    }

    uint8_t* Modbus_GetTxData() {
        return ModbusSlave::getInstance().TxData;
    }

    void ModbusRx() {
        ModbusSlave::getInstance().init();
    }
}
