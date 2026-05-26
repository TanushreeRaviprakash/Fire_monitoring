/**
 * @file    Modbus_Slave.hpp
 * @brief   C++ Modbus RTU Slave implementation header (STM32 HAL based)
 *
 * This file provides the C++ class `ModbusSlave` for handling
 * Modbus RTU communication in slave mode. It supports:
 *   - Receiving Modbus requests over UART (DMA/Interrupt based)
 *   - Reading holding registers (two databases included)
 *   - Sending responses with CRC16 validation
 *   - Exception handling (illegal address, illegal value)
 *
 * It also includes C wrappers for integration with C code and STM32 HAL callbacks.
 */

#ifndef APPLICATION_USER_CORE_MODBUS_INC_MODBUS_SLAVE_HPP_
#define APPLICATION_USER_CORE_MODBUS_INC_MODBUS_SLAVE_HPP_

#include "cstdint"
#include "main.h"
#include <cstddef>

#ifdef __cplusplus
extern "C" {
#endif

/** Default Modbus slave ID (can be overridden before compilation) */
#ifndef SLAVE_ID
#define SLAVE_ID 7
#endif

/** Exception code: Illegal Data Value */
#ifndef ILLEGAL_DATA_VALUE
#define ILLEGAL_DATA_VALUE 3
#endif

/** Exception code: Illegal Data Address */
#ifndef ILLEGAL_DATA_ADDRESS
#define ILLEGAL_DATA_ADDRESS 2
#endif

#ifdef __cplusplus
}
#endif

/**
 * @class ModbusSlave
 * @brief Singleton Modbus RTU Slave class for STM32 HAL
 *
 * Provides Modbus slave functionality, including:
 *   - UART receive handling
 *   - Request parsing (Function Codes)
 *   - Holding Register read support
 *   - CRC16 computation
 *   - Exception response generation
 */
class ModbusSlave {
public:

    /** Internal holding registers (database 0) */
    uint8_t Holding_Registers_Database[50];

    /** Internal holding registers (database 1) */
    uint8_t Holding_Registers_Database_1[50];

    /** UART receive buffer */
    uint8_t RxData[256];

    /** UART transmit buffer */
    uint8_t TxData[256];

    /**
     * @brief Access the singleton instance
     * @return Reference to ModbusSlave instance
     */
    static ModbusSlave& getInstance();

    /**
     * @brief Initialize Modbus slave (e.g., start UART reception)
     * @return true if successful, false otherwise
     */
    bool init();

    /**
     * @brief UART Rx Event handler (called from HAL C wrapper)
     * @param huart Pointer to UART handle
     * @param Size  Number of received bytes
     */
    void onRxEvent(UART_HandleTypeDef *huart, uint16_t Size);

    /**
     * @brief Send Modbus frame (CRC16 is appended automatically)
     * @param data Pointer to buffer
     * @param size Number of bytes in buffer (without CRC)
     */
    void sendData(uint8_t *data, int size);

    /**
     * @brief Send Modbus exception response
     * @param exceptioncode Exception code (e.g., ILLEGAL_DATA_VALUE)
     */
    void modbusException(uint8_t exceptioncode);

    /**
     * @brief Handle Function Code 03 (Read Holding Registers)
     * @return 1 on success, 0 on error (exception is sent automatically)
     */
    uint8_t readHoldingRegs();

    /**
     * @brief Handle Function Code 03 (Read Holding Registers) for second database
     * @return 1 on success, 0 on error (exception is sent automatically)
     */
    uint8_t readHoldingRegs_1();

    /** @return Pointer to Rx buffer */
    uint8_t* rxBuffer() noexcept { return RxData; }

    /** @return Pointer to Tx buffer */
    uint8_t* txBuffer() noexcept { return TxData; }

    /** @return Pointer to first holding register database */
    uint8_t* holdingRegisters() noexcept { return Holding_Registers_Database; }

    /** @return Pointer to second holding register database */
    uint8_t* holdingRegisters_1() noexcept { return Holding_Registers_Database_1; }

    /**
     * @brief Compute CRC16 for Modbus RTU frame
     * @param buffer Pointer to data buffer
     * @param buffer_length Number of bytes
     * @return 16-bit CRC value
     */
    static uint16_t crc16(uint8_t *buffer, uint16_t buffer_length);

private:
    /** Private constructor (singleton) */
    ModbusSlave();
    ~ModbusSlave() = default;

    // Deleted copy/move constructors for singleton pattern
    ModbusSlave(const ModbusSlave&) = delete;
    ModbusSlave& operator=(const ModbusSlave&) = delete;

    /**
     * @brief Helper to send raw bytes (without modifying buffer)
     * @param data Pointer to data
     * @param len Number of bytes
     */
    void transmitRaw(const uint8_t *data, size_t len);
};

// -------- C Wrappers for C/HAL compatibility --------
#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initialize Modbus (C wrapper)
 * @return true if success, false otherwise
 */
bool Modbus_Init_Wrapper(void);

/**
 * @brief UART Rx Event callback wrapper (called by HAL)
 * @param huart Pointer to UART handle
 * @param Size  Number of received bytes
 */
void HAL_UARTEx_RxEventCallback_C(UART_HandleTypeDef *huart, uint16_t Size);

/**
 * @brief Read holding registers (C wrapper)
 * @return 1 on success, 0 on failure
 */
uint8_t Modbus_readHoldingRegs_Wrapper(void);

/**
 * @brief Send Modbus frame (C wrapper)
 * @param data Pointer to buffer
 * @param size Number of bytes
 */
void Modbus_sendData_Wrapper(uint8_t *data, int size);

#ifdef __cplusplus
}
#endif

#endif /* APPLICATION_USER_CORE_MODBUS_INC_MODBUS_SLAVE_HPP_ */
