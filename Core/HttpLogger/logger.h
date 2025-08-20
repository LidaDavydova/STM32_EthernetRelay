/*
 * logger.h
 *
 *  Created on: Aug 13, 2025
 *      Author: hedg
 */

#ifndef INC_LOGGER_H_
#define INC_LOGGER_H_


#include <stdint.h>
#include <stdarg.h>

typedef enum {
    LOG_LEVEL_DEBUG,
    LOG_LEVEL_INFO,
    LOG_LEVEL_WARNING,
    LOG_LEVEL_ERROR
} LogLevel;

void Logger_SetServer(uint8_t *server_ip, uint16_t port);
void log_message(LogLevel level, const char *format, ...);
void log_printf(const char *format, ...);
void Logger_Process(void);


#endif /* INC_LOGGER_H_ */
