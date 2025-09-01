#include <Core/logger.h>
#include <Core/cv_string.h>

#include <Platform/console_utils.h>

//TODO: REPLACE WITH MY OWN
#include <stdio.h>

static b8 is_initialized = FALSE;
static logger_s* logger;

static const char* log_level_to_str[MAX_LOG_LEVEL] = {
	"DEBUG",
	"INFO",
	"NOTICE",
	"WARNING",
	"ERROR",
	"CRITICAL",
	"ALERT"
};

static console_font_color log_level_color[MAX_LOG_LEVEL] = {
	CONSOLE_COLOR_BRIGHT_GREEN, //Note: DEBUG
	CONSOLE_COLOR_BRIGHT_CYAN, //Note: INFO 
	CONSOLE_COLOR_BRIGHT_MAGENTA, //Note: NOTICE 
	CONSOLE_COLOR_DARK_YELLOW, //Note: WARNING 
	CONSOLE_COLOR_BRIGHT_RED, //Note: ERROR 
	CONSOLE_COLOR_DARK_RED, //Note: CRITICAL
	CONSOLE_COLOR_DARK_RED, //Note: ALERT 
};

b8 logger_init(logger_s* ptr, logger_configuration* config) {
	if(is_initialized == TRUE) {
		LOG_ERROR("Logger Is Already Initialized!");
		return FALSE;
	}

	logger = ptr;

	if(config->write_to_file == TRUE) {
		if(config->filepath == NULL) {
			//NOTE: Set to false before logging to prevent file access error in the log function.
			config->write_to_file = FALSE;
			LOG_WARNING("Filepath must be provided when logging to a file, continuing without file logging.");
		}
		else {
			#ifdef CV_DEBUG

			b8 result = platform_file_init(&logger->file, config->filepath, CV_FILE_WRITE, FALSE, TRUE);	

			if(result == FALSE) {
				//NOTE: Set to false before logging to prevent file access error in the log function.
				config->write_to_file = FALSE;
				LOG_WARNING("Platform File Could Not Be Initialized, continuing without file logging.");
			}
					
			#endif			
		}
	}

	logger->config = config;
	is_initialized = TRUE;

	LOG_NOTICE("Logger system initialization...");	

	return TRUE;
}

void logger_shutdown(logger_s* ptr) {
	if(is_initialized == FALSE) {
		LOG_NOTICE("Logger shutdown failed, is not initialized");
		return;
	}

	LOG_NOTICE("Logger subsystem shutdown...");

	#ifdef CV_DEBUG

	if(logger->config->write_to_file == TRUE) {
		platform_file_shutdown(&logger->file);
	}

	#endif

	//NOTE: Anything logged after this call, will not be logged to a file.	
	logger->config->write_to_file = FALSE;

	logger = NULL;
	ptr = NULL;

	return;
}

void log(log_level lvl, i32 line, char* function, char* format, ...) {
	va_list args;	
	va_start(args, format);

	#ifdef CV_DEBUG
	
	/* 
	 * NOTE: If logger is not initialized config will be a nullptr.
	 * logger should be able to be used to log messages even
	 * before initialization, so i must ensure that everything works
	 * correctly before initializing the logger, thus the is_initialized flag is used.
	 * This is very slow but im going to improve file logging in the future.
	 */
	if(is_initialized == TRUE) {
		if(logger->config->write_to_file == TRUE && logger->config->filepath != NULL) {
			char buffer[2048];
			sprintf_s(buffer, "%s, %d, [%s]: ", function, line, log_level_to_str[lvl]);
			platform_file_write(&logger->file, (i8*)buffer, (i32)string_len(buffer));
			vsnprintf(buffer, 2048, format, args);
			platform_file_write(&logger->file, (i8*)buffer, (i32)string_len(buffer));
			platform_file_write(&logger->file,(i8*) "\n", 1);
		}
	}

	#endif
	
	console_print_colorv("%s, %d: [%s] > ", log_level_color[lvl], function, line, log_level_to_str[lvl]);
	console_print_list(format, args);
	console_print("\n");

	va_end(args);

	return;
}
