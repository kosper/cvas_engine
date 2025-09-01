#ifndef VEC_H
#define VEC_H

#include <Core/defines.h>
#include <Core/cv_assert.h>
#include <Core/logger.h>

#include <Math/math_utils.h>

//NOTE: Vector printing utilities, get stripped from code in CV_RELEASE mode.
#if defined(CV_DEBUG)
	#define vec2f_print(vec) log(LOG_LEVEL_DEBUG, CV_LINE, CV_FUNCTION, "vec2f(%s): (%f, %f)", #vec, vec.x, vec.y)
	#define vec3f_print(vec) log(LOG_LEVEL_DEBUG, CV_LINE, CV_FUNCTION, "vec3f(%s): (%f, %f, %f)", #vec, vec.x, vec.y, vec.z)
	#define vec4f_print(vec) log(LOG_LEVEL_DEBUG, CV_LINE, CV_FUNCTION, "vec4f(%s): (%f, %f, %f, %f)", #vec, vec.x, vec.y, vec.z, vec.w)
#else 
	#define vec2f_print(vec)
	#define vec3f_print(vec)
	#define vec4f_print(vec)
#endif

typedef struct vec2f {
	union {
		f32 x; f32 r;
	};

	union {
		f32 y; f32 g;
	};

	f32 operator[](ui32 i) {
		CV_ASSERT((i < 2), "Index out of bounds!");

		f32* ptr = (f32*)&x;
		ptr = ptr + i;

		f32 val = *ptr;

		return val;
	}
} vec2f;

typedef struct vec3f {
	union {
		f32 x; f32 r;
	};

	union {
		f32 y; f32 g;
	};

	union {
		f32 z; f32 b;
	};

	f32 operator[](ui32 i) {
		CV_ASSERT((i < 3), "Index out of bounds!");

		f32* ptr = (f32*)&x;
		ptr = ptr + i;

		f32 val = *ptr;

		return val;
	}
} vec3f;

typedef struct vec4f {
	union {
		f32 x; f32 r;
	};

	union {
		f32 y; f32 g;
	};

	union {
		f32 z; f32 b;
	};

	union {
		f32 w; f32 a;
	};

	f32 operator[](ui32 i) {
		CV_ASSERT((i < 4), "Index out of bounds!");

		f32* ptr = (f32*)&x;
		ptr = ptr + i;

		f32 val = *ptr;

		return val;
	}
} vec4f;

//NOTE: Special vectors.
CVAS_API FORCE_INLINE vec3f vec3f_up(void)    { return { 0.0f, 1.0f, 0.0f }; };
CVAS_API FORCE_INLINE vec3f vec3f_down(void)  { return { 0.0f, -1.0f, 0.0f }; };
CVAS_API FORCE_INLINE vec3f vec3f_left(void)  { return { -1.0f, 0.0f, 0.0f }; };
CVAS_API FORCE_INLINE vec3f vec3f_right(void) { return { 1.0f, 0.0f, 0.0f }; };
CVAS_API FORCE_INLINE vec3f vec3f_ones(void)  { return { 1.0f, 1.0f, 1.0f }; };
CVAS_API FORCE_INLINE vec3f vec3f_zeros(void) { return { 0.0f, 0.0f, 0.0f }; };

//NOTE: vec2f functions.
//NOTE: vec2f initialization.
CVAS_API FORCE_INLINE vec2f vec2f_create(f32 x, f32 y) {
	vec2f result = { x, y };
	return result;
}

CVAS_API FORCE_INLINE void vec2f_copy(vec2f* to, vec2f* from) {
	to->x = from->x;
	to->y = from->y;

	return;
}

CVAS_API FORCE_INLINE vec3f vec2f_to_3f(vec2f v) {
	return { v.x, v.y, 0.0f };
}

CVAS_API FORCE_INLINE vec4f vec2f_to_4f(vec2f v) {
	return { v.x, v.y, 0.0f, 0.0f };
}

CVAS_API FORCE_INLINE vec2f vec2f_negate(vec2f v) {
	return { -v.x, -v.y };	
}

CVAS_API FORCE_INLINE vec2f vec2f_add(vec2f v1, vec2f v2) {
	vec2f result = {
		v1.x + v2.x,
		v1.y + v2.y
	};

	return result;
}

CVAS_API FORCE_INLINE vec2f vec2f_sub(vec2f v1, vec2f v2) {
	vec2f result = {
		v1.x - v2.x,
		v1.y - v2.y
	};

	return result;
}

CVAS_API FORCE_INLINE f32 vec2f_dot(vec2f v1, vec2f v2) {
	f32 dot = v1.x * v2.x + v1.y * v2.y;

	return dot;
}

CVAS_API FORCE_INLINE vec2f vec2f_mul_s(vec2f v1, f32 s) {
	vec2f result = {
		v1.x * s,
		v1.y * s
	};

	return result;
}

CVAS_API FORCE_INLINE vec2f vec2f_div_s(vec2f v1, f32 s) {
	CV_ASSERT(s != 0.0f, "Cannot divivde by zero!");

	vec2f result = {
		v1.x/s,
		v1.y/s,
	};
	
	return result;
}

//NOTE: vec2f calculations.
CVAS_API FORCE_INLINE f32 vec2f_length(vec2f v) {
	return ((f32)cv_sqrt(v.x * v.x + v.y * v.y));
}

CVAS_API FORCE_INLINE void vec2f_normalize(vec2f* v) {
	f32 length = vec2f_length(*v);	
	v->x = v->x/length;
	v->y = v->y/length;

	return;
}

CVAS_API FORCE_INLINE vec2f vec2f_normalized(vec2f v) {
	f32 length = vec2f_length(v);
	vec2f result = {
		v.x/length, 
		v.y/length
	};

	return result;
}

//NOTE: vec3f functions.
//NOTE: vec3f initialization.
CVAS_API FORCE_INLINE vec3f vec3f_create(f32 x, f32 y, f32 z) {
	vec3f result = { x, y, z };
	return result;
}

CVAS_API FORCE_INLINE void vec3f_copy(vec3f* to, vec3f* from) {
	to->x = from->x;
	to->y = from->y;
	to->z = from->z;

	return;
}

CVAS_API FORCE_INLINE vec4f vec3f_to_4f(vec3f v) {
	return { v.x, v.y, v.z, 0.0f };
}


CVAS_API FORCE_INLINE vec3f vec3f_negate(vec3f v) {
	return { -v.x, -v.y, -v.z };	
}

//NOTE: vec3f calculations.
CVAS_API FORCE_INLINE vec3f vec3f_add(vec3f v1, vec3f v2) {
	vec3f result = {
		v1.x + v2.x,
		v1.y + v2.y,
		v1.z + v2.z
	};

	return result;
}

CVAS_API FORCE_INLINE vec3f vec3f_sub(vec3f v1, vec3f v2) {
	vec3f result = {
		v1.x - v2.x,
		v1.y - v2.y,
		v1.z - v2.z
	};

	return result;
}

CVAS_API FORCE_INLINE vec3f vec3f_cross(vec3f v1, vec3f v2) {
	vec3f result = {
		v1.y * v2.z - v1.z * v2.y,
		v1.z * v2.x - v1.x * v2.z,
		v1.x * v2.y - v1.y * v2.x
	};

	return result;
}

CVAS_API FORCE_INLINE vec3f vec3f_mul_s(vec3f v1, f32 s) {
	vec3f result = {
		v1.x * s,
		v1.y * s,
		v1.z * s
	};

	return result;
}

CVAS_API FORCE_INLINE vec3f vec3f_div_s(vec3f v1, f32 s) {
	CV_ASSERT(s != 0.0f, "Cannot divide by zero!");
	vec3f result = {
		v1.x/s,
		v1.y/s,
		v1.z/s
	};

	return result;
}

CVAS_API FORCE_INLINE f32 vec3f_dot(vec3f v1, vec3f v2) {
	f32 dot = v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;

	return dot;
}

CVAS_API FORCE_INLINE f32 vec3f_length(vec3f v) {
	return ((f32)cv_sqrt(v.x * v.x + v.y * v.y + v.z * v.z));
}

CVAS_API FORCE_INLINE void vec3f_normalize(vec3f* v) {
	f32 length = vec3f_length(*v);	
	v->x = v->x/length;
	v->y = v->y/length;
	v->z = v->z/length;

	return;

}

CVAS_API FORCE_INLINE vec3f vec3f_normalized(vec3f v) {
	f32 length = vec3f_length(v);
	vec3f result = {
		v.x/length, 
		v.y/length,
		v.z/length
	};

	return result;
}

//NOTE: vec4f functions.
//NOTE: vec4f initialization.
CVAS_API FORCE_INLINE vec4f vec4f_create(f32 x, f32 y, f32 z, f32 w) {
	vec4f result = { x, y, z, w };
	return result;
}

CVAS_API FORCE_INLINE void vec4f_copy(vec4f* to, vec4f* from) {
	to->x = from->x;
	to->y = from->y;
	to->z = from->z;
	to->w = from->w;

	return;
}


CVAS_API FORCE_INLINE vec4f vec4f_negate(vec4f v) {
	return { -v.x, -v.y, -v.z, -v.w };	
}

//NOTE: vec4f calculations.
CVAS_API FORCE_INLINE vec4f vec4f_add(vec4f v1, vec4f v2) {
	vec4f result = {
		v1.x + v2.x,
		v1.y + v2.y,
		v1.z + v2.z,
		v1.w + v2.w
	};

	return result;
}

CVAS_API FORCE_INLINE vec4f vec4f_sub(vec4f v1, vec4f v2) {
	vec4f result = {
		v1.x - v2.x,
		v1.y - v2.y,
		v1.z - v2.z,
		v1.w - v2.w
	};

	return result;
}

CVAS_API FORCE_INLINE f32 vec4f_dot(vec4f v1, vec4f v2) {
	f32 dot = v1.x * v2.x + v1.y * v2.y + v1.z * v2.z + v1.w * v2.w;
	return dot;
}

CVAS_API FORCE_INLINE vec4f vec4f_mul_s(vec4f v1, f32 s) {
	vec4f result = {
		v1.x * s,
		v1.y * s,
		v1.z * s,
		v1.w * s
	};

	return result;
}

CVAS_API FORCE_INLINE vec4f vec4f_div_s(vec4f v1, f32 s) {
	CV_ASSERT(s != 0.0f, "Cannot divide by zero!");

	vec4f result = {
		v1.x/s,
		v1.y/s,
		v1.z/s,
		v1.z/s
	};

	return result;
}

CVAS_API FORCE_INLINE f32 vec4f_length(vec4f v) {
	return ((f32)cv_sqrt(v.x * v.x + v.y * v.y + v.z * v.z + v.w * v.w));
}

CVAS_API FORCE_INLINE void vec4f_normalize(vec4f* v) {
	f32 length = vec4f_length(*v);	
	v->x = v->x/length;
	v->y = v->y/length;
	v->z = v->z/length;
	v->w = v->w/length;

	return;
}

CVAS_API FORCE_INLINE vec4f vec4f_normalized(vec4f v) {
	f32 length = vec4f_length(v);
	vec4f result = {
		v.x/length, 
		v.y/length,
		v.z/length,
		v.w/length
	};

	return result;
}

#endif
