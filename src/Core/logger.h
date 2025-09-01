#ifndef LOGGER_H
#define LOGGER_H

#include<Core/defines.h>
#include<Platform/platform_utils.h>

/*
 * NOTE: This file contains all the logging functions used throught the engine,
 * as well as on the client side. The logger is a system held by the engine and
 * can only have one instance. 
 */

/*
 * Usage: Log something to the console according to the log level.
 *
 * PARAM(fmt): The format string.
 * PARAM(...): Additional parametrs used in the format string.
*/
#if defined(CV_DEBUG)
	#define LOG_DEBUG(fmt, ...) log(LOG_LEVEL_DEBUG, CV_LINE, CV_FUNCTION, fmt, __VA_ARGS__) 
	#define LOG_INFO(fmt, ...) log(LOG_LEVEL_INFO, CV_LINE, CV_FUNCTION, fmt, __VA_ARGS__) 
	#define LOG_NOTICE(fmt, ...) log(LOG_LEVEL_NOTICE, CV_LINE, CV_FUNCTION, fmt, __VA_ARGS__) 
#else
	//NOTE:These log levels must not be used on release builds.
	#define LOG_DEBUG(fmt, ...)
	#define LOG_INFO(fmt, ...)
	#define LOG_NOTICE(fmt, ...)
#endif

#define LOG_WARNING(fmt, ...) log(LOG_LEVEL_WARNING, CV_LINE, CV_FUNCTION, fmt, __VA_ARGS__) 
#define LOG_ERROR(fmt, ...) log(LOG_LEVEL_ERROR, CV_LINE, CV_FUNCTION, fmt, __VA_ARGS__) 
#define LOG_CRITICAL(fmt, ...) log(LOG_LEVEL_CRITICAL, CV_LINE, CV_FUNCTION, fmt, __VA_ARGS__) 
#define LOG_ALERT(fmt, ...) log(LOG_LEVEL_ALERT, CV_LINE, CV_FUNCTION, fmt, __VA_ARGS__) 

//NOTE: Defined outside of enum, so compiler crashes when used.
#define MAX_LOG_LEVEL 0x07

typedef struct logger_configuration {
	b8 write_to_file;
	const char* filepath;
} logger_config;

/*
 * NOTE: The logger system. File printing is only used in debug builds
 * if it is set in the configuration.
 */
typedef struct logger_s {
	logger_configuration* config;	

	#ifdef CV_DEBUG
		platform_file file;
	#endif
} logger_s;

enum log_level {
	LOG_LEVEL_DEBUG = 0x00,
	LOG_LEVEL_INFO = 0x01,
	LOG_LEVEL_NOTICE = 0x02,
	LOG_LEVEL_WARNING = 0x03,
	LOG_LEVEL_ERROR = 0x04,
	LOG_LEVEL_CRITICAL = 0x05,
	LOG_LEVEL_ALERT = 0x06
};	

/*
 * Usage: Initialize and shutdown logger functions.
 *
 * PARAM(ptr): A pointer to the logger system, provided only by the engine.
 * PARAM(config): Configuration struct of the logger.
 */
b8 logger_init(logger_s* ptr, logger_configuration* config);
void logger_shutdown(logger_s* ptr);

/*
 * Usage: Log to console function, never use directly on the client side.
 *
 * PARAM(lvl): Logging type(ex. LOG_LEVEL_DEBUG).
 * PARAM(line): Line from the file from which the logging function was called.
 * PARAM(function): The function from which the logging function was called.
 * PARAM(format): The format string.
 * PARAM(...): Additional parameters used in the format string.
 */
CVAS_API void log(log_level lvl, i32 line, char* function, char* format, ...); 

#endif
