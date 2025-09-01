#ifndef CV_ASSERT_H
#define CV_ASSERT_H

#include <Core/defines.h>
#include <Platform/console_utils.h>

/*
 * Note: Assertions are used ONLY in debug builds and break the program
 * until spacebar is pressed. Assertions use logging utilities, even thought the
 * logger is initialized after assertions are first used. This is not a problem
 * as assertions are not logged into a file. Assertions can also be used on the client side. 
 *
 * Usage: CV_ASSERT(expression, message);
 *
 * Param(expression): Expression to be validated, if the expression is FALSE then the program breaks.
 * Param(message): Massage to print in case of an assertion "hit".
 */

#if (defined(CV_DEBUG) && defined(CV_ASSERT_ENABLED))
	#if defined(CV_MSVC)
		/*
		 * NOTE: This file is not a part of libc. It's a part of
		 * the microsoft compiler for c/c++ and exposes functions
		 * for different compiler intrinsics. In our instance this will
		 * be used to set a breakpoint when an assert is hit.
		 */
		#include <intrin.h>
		#define breakpoint __debugbreak
	#else
		#error Assertions are not supported in this platform, please disable them!
		#define breakpoint 
	#endif
	
	#define CV_ASSERT(expr, message) if (!(expr)) { log_assert(message, CV_LINE, CV_FUNCTION); }

	//NOTE: Helper function to log the line and function of the assertion.
	CVAS_API void log_assert(char* message, i32 line, char* function);

#else
	//NOTE: In release mode assertions are not used.
	#define CV_ASSERT(expr, messsage) 
#endif

#endif
