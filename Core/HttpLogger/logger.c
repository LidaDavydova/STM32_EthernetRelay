/*
 * logger.c
 *
 *  Created on: Aug 13, 2025
 *      Author: hedg
 */


#include "logger.h"
#include "socket.h"
#include "wizchip_conf.h"
#include "string.h"
#include "stdio.h"

#define LOG_BUFFER_SIZE 3000
#define MAX_RETRIES 3
#define LOG_SOCKET 7

static uint8_t log_server_ip[4];
static uint16_t log_server_port;
static uint8_t log_initialized = 1;

void Logger_SetServer(uint8_t *server_ip, uint16_t port) {
    memcpy(log_server_ip, server_ip, 4);
    log_server_port = port;
}

static int8_t connect_to_server(void) {
    // Close socket if already open
    close(LOG_SOCKET);

    // Create TCP socket
    if (socket(LOG_SOCKET, Sn_MR_TCP, 0, 0) != LOG_SOCKET) {
        return -1;
    }

    // Connect to server
    if (connect(LOG_SOCKET, log_server_ip, log_server_port) != SOCK_OK) {
        close(LOG_SOCKET);
        return -1;
    }

    return 0;
}

void log_message(LogLevel level, const char *format, ...) {
    if (!log_initialized) return;

    const char *level_str[] = {"DEBUG", "INFO", "WARN", "ERROR"};
    char buffer[LOG_BUFFER_SIZE];
    va_list args;

    // Format message with level and timestamp
    va_start(args, format);
    int len = snprintf(buffer, sizeof(buffer), "[%s] ", level_str[level]);
    len += vsnprintf(buffer + len, sizeof(buffer) - len, format, args);
    va_end(args);

    // Ensure proper line ending
    if (len < sizeof(buffer) - 2) {
        if (buffer[len-1] != '\n') {
            buffer[len++] = '\r';
            buffer[len++] = '\n';
            buffer[len] = '\0';
        }
    }

    // Try to send (with retries)
    for (uint8_t attempt = 0; attempt < MAX_RETRIES; attempt++) {
        // Connect if not connected
        if (getSn_SR(LOG_SOCKET) != SOCK_ESTABLISHED) {
            if (connect_to_server() != 0) {
                continue;
            }
        }

        // Send data
        uint16_t bytes_sent = send(LOG_SOCKET, (uint8_t*)buffer, len);
        if (bytes_sent == len) {
            break; // Success
        }

        HAL_Delay(50);
    }
}

void log_printf(const char *format, ...) {
    if (!log_initialized) return;

    char buffer[LOG_BUFFER_SIZE];
    va_list args;

    va_start(args, format);
    int len = vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);

    if (len > 0) {
        for (uint8_t attempt = 0; attempt < MAX_RETRIES; attempt++) {
            if (getSn_SR(LOG_SOCKET) != SOCK_ESTABLISHED) {
                if (connect_to_server() != 0) {
                    HAL_Delay(100);
                    continue;
                }
            }

            uint16_t bytes_sent = send(LOG_SOCKET, (uint8_t*)buffer, len);
            if (bytes_sent == len) break;

            HAL_Delay(50);
        }
    }
}

void Logger_Process(void) {
    // Handle socket timeouts and reconnections
    if (getSn_SR(LOG_SOCKET) == SOCK_CLOSED) {
        connect_to_server();
    }
}
