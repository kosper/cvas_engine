#ifndef MATH_UTILS_H
#define MATH_UTILS_H

#include <Core/defines.h>

/*
 * This file encapsulates every raw mathematical operation used in the engine,
 * as well as definitions about special numbers such us PI or EPSILON.
 */

//NOTE: Magic Numbers.
#define CV_PI 3.141592f
#define CV_HALF_PI 1.5707964f
#define CV_2PI 6.2831853071795865f
#define CV_PI_64 3.14159265358979323846 

#define CV_EPS 2.71828f 

//NOTE: Alignment. 
#define ALIGN(size, alignment) ((size + alignment - 1)&~(alignment - 1))

/*
 * NOTE: Limits of data types.
 * These values are hardcoded, but we assert a data type's size
 * when initializing the engine so these values should be correct for
 * every platform.
 */
#define CV_I8_MIN      (i8)-127 
#define CV_I8_MAX      (i8)127 
#define CV_UI8_MAX     (ui8)255
#define CV_I16_MIN     (i16)-32767
#define CV_I16_MAX     (i16)32767
#define CV_UI16_MAX    (ui16)65535
#define CV_I32_MIN     (i32)-2147483647
#define CV_I32_MAX     (i32)2147483647
#define CV_UI32_MAX    (ui32)4294967295
#define CV_I64_MAX     (i64)9223372036854775807
#define CV_I64_MIN     (i64)-9223372036854775807
#define CV_UI64_MAX    (ui64)18446744073709551615
#define CV_F32_MIN     (f32)1.175494e-38
#define CV_F32_MAX     (f32)3.402823e+38

#define CV_INF CV_I64_MAX
#define CV_NEG_INF CV_I64_MIN 

//NOTE: Math Utils.
#define CV_DEG_TO_RAD(deg) ((f32)deg * CV_PI/180)
#define CV_RAD_TO_DEG(rad) ((f32)rad * 180/CV_PI)

//NOTE: This value is used to stop sqrt when change is minimal in Newtons approximation.
#define CV_SQRT_EPSILON 1e-10

/*
 * Usage: These functions use the taylor series to calculate the cosine and sine of an angle.
 *
 * PARAM(angle): Angle(should be passed in radians).
 *
 * Returns(f64): The sine or cosine of the angle.
 */
CVAS_API f64 cv_sin(f64 angle);
CVAS_API f64 cv_cos(f64 angle);

/*
 * Usage: Calculates the tan of an angle, using the WORST ALGORITHM EVER.
 * THIS IS ABOUT TO CHANGE SOOOON.
 *
 * PARAM(Angle): Angle(Should be passed in radians).
 *
 * Returns(f64): The tan of the angle.
 */

CVAS_API f64 cv_tan(f64 angle);

/*
 * Usage: Absolute value of a floating point number. This is the fastest
 * algorithm to calculate the absolute value of a number.
 *
 * PARAM(value): The value that is about to be converted.
 *
 * Returns(f64): The absolute value.
 */
CVAS_API FORCE_INLINE f64 cv_fabs(f64 value) { 
	ui64 mask = 0x7FFFFFFFFFFFFFFF;  
    	ui64 i = *(ui64*)&value;  
    	i &= mask;     

    	return *(f64*)&i;                    
}

/*
 * Usage: Newtons algorithm to calculate the square root of a number(algorithm may
 * change in the future).
 *
 * Param(value): The value that we want to calculate the square root for.
 *
 * Returns(f64): The square root.
 */
CVAS_API FORCE_INLINE f64 cv_sqrt(f64 value) {
	if(value <= 0.0)
		return 0.0;

	f64 result = value;
	f64 next;

	while(TRUE) {
		next = 0.5 * (result + (value/result));

		if(cv_fabs(next - result) <= CV_SQRT_EPSILON)
			break;

		result = next;
	}

	return result;
}

/*
 * Usage: An algorithm to calculate if a number is a power of two or not.
 *
 * PARAM(value): The number we want to calculate.
 *
 * Returns(b8): If the number is a power of two returns TRUE otherwise returns FALSE.
 */
CVAS_API FORCE_INLINE b8 is_power_of_two(ui64 value) {
	return (TRUE ? ((value & (value - 1)) == 0) : FALSE);
}

CVAS_API FORCE_INLINE ui64 hash_large_prime(const char* str, ui32 seed) {
	ui64 hash = seed;

	while (*str != '\0')
		hash = 17000069 * hash + *str++;

	return hash;
}

#endif
