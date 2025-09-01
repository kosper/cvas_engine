#ifndef DEFINES_H
#define DEFINES_H

/*
 * NOTE: This file contains all global definitions that are used throughout the engine.
 * This file should ne included first inside all of the engine's header files.
 */

//NOTE: Comment out for not ouputing to terminal inside visual studio or VSCode.
#define OUTPUT_TO_TERMINAL
#define CV_ASSERT_ENABLED

#define TRUE 1
#define FALSE 0

#define ARRAY_ELEMENT_COUNT(arr, type) sizeof(arr)/sizeof(type)

//NOTE: Platfrom Definitions.
#if defined(_WIN32)
	#define CV_WINDOWS
	#include <windows.h>

	#ifdef CVAS_EXPORT
		#define CVAS_API __declspec(dllexport)
	#else
		#define CVAS_API __declspec(dllimport)
	#endif

#else 
	#error Platform is not supported yet!
#endif

//NOTE: Compiler Definitions.
#if defined(_MSC_VER)
	#define CV_MSVC
	#define CV_FUNCTION __func__
	#define CV_LINE __LINE__

	/* NOTE: Inline is not guarandeed, yet __forceinline is the strongest
	 * hint for the compiler to inline a function. Note that when 
	 * using this definition the function body should be inside the header
	 * file.
	*/
	#define FORCE_INLINE __forceinline
#else
	#error Compiler is not supported yet!
#endif

//NOTE: integer to bytes converters.
#define Kib(x) x * 1024
#define Mib(x) Kib(x) * 1024
#define Gib(x) Mib(x) * 1024
#define Tib(x) Gib(x) * 1024

//NOTE: Use the shorter ones instead of regular types.
typedef unsigned char ui8;
typedef signed char i8;
typedef unsigned short ui16;
typedef signed short i16;
typedef unsigned int ui32;
typedef signed int i32;
typedef float f32;
typedef unsigned long long ui64;
typedef signed long long i64;
typedef double f64;
typedef ui8 b8;

#endif
