#ifndef MAT_H
#define MAT_H

#include <Core/defines.h>
#include <Core/logger.h>
#include <Core/cv_assert.h>
#include <Math/vec.h>

#if defined(CV_DEBUG)
	#define mat2f_print(mat) log(LOG_LEVEL_DEBUG, CV_LINE, CV_FUNCTION, "mat2f(%s):\n\t[%f, %f]\n\t[%f, %f]", #mat, mat.r1.x, mat.r1.y, mat.r2.x, mat.r2.y)

	#define mat3f_print(mat) log(LOG_LEVEL_DEBUG, CV_LINE, CV_FUNCTION, "mat3f(%s):\n\t[%f, %f, %f]\n\t[%f, %f, %f]\n\t[%f, %f, %f]", #mat, \
			mat.r1.x, mat.r1.y, mat.r1.z, \
			mat.r2.x, mat.r2.y, mat.r2.z, \
			mat.r3.x, mat.r3.y, mat.r3.z)

	#define mat4f_print(mat) log(LOG_LEVEL_DEBUG, CV_LINE, CV_FUNCTION, "mat4f(%s):\n\t[%f, %f, %f, %f]\n\t[%f, %f, %f, %f]\n\t[%f, %f, %f, %f]\n\t[%f, %f, %f, %f]", #mat, \
			mat.r1.x, mat.r1.y, mat.r1.z, mat.r1.w, \
			mat.r2.x, mat.r2.y, mat.r2.z, mat.r2.w, \
			mat.r3.x, mat.r3.y, mat.r3.z, mat.r3.w, \
			mat.r4.x, mat.r4.y, mat.r4.z, mat.r4.w)

#else 
	#define mat2f_print(mat)
	#define mat3f_print(mat)
	#define mat4f_print(mat)
#endif

//NOTE: Matrix 2x2 implementation.
typedef struct mat2f {
	vec2f r1;
	vec2f r2;

	f32 operator[](ui32 i) {
		CV_ASSERT((i < 4), "Index out of bounds!");

		f32* ptr = (f32*)&r1;
		ptr = ptr + i;

		f32 val = *ptr;

		return val;
	}
} mat2f;

//NOTE: mat2f initializers.
CVAS_API FORCE_INLINE mat2f mat2f_create(vec2f r1, vec2f r2) {
	mat2f result;

	result.r1.x = r1.x;
	result.r1.y = r1.y;

	result.r2.x = r2.x;
	result.r2.y = r2.y;

	return result;
}

CVAS_API FORCE_INLINE mat2f mat2f_create_arr(f32* arr) {
	mat2f result;

	result.r1.x = arr[0];
	result.r1.y = arr[1];

	result.r2.x = arr[2];
	result.r2.y = arr[3];

	return result;
}

CVAS_API FORCE_INLINE mat2f mat2f_create_identity(void) {
	vec2f r1 = { 1, 0 };
	vec2f r2 = { 0, 1 };

	mat2f result = mat2f_create(r1, r2);

	return result;
}

CVAS_API FORCE_INLINE void mat2f_copy(mat2f* to, mat2f* from) {
	to->r1.x = from->r1.x;
	to->r1.y = from->r1.y;

	to->r2.x = from->r2.x;
	to->r2.y = from->r2.y;

	return;
}

//NOTE: mat2f getters.
CVAS_API FORCE_INLINE vec2f mat2f_get_row(mat2f m, ui32 row) {
	vec2f result;

	ui32 first_element = row * 2;
	
	result.x = m[first_element];
	result.y = m[first_element + 1];

	return result;
}

CVAS_API FORCE_INLINE vec2f mat2f_get_column(mat2f m, ui32 column) {
	vec2f result;

	result.x = m.r1[column];
	result.y = m.r2[column];

	return result;
}

//NOTE: mat2f calculations.
CVAS_API FORCE_INLINE mat2f mat2f_add(mat2f m1, mat2f m2) {
	mat2f result;

	result.r1.x = m1.r1.x + m2.r1.x;
	result.r1.y = m1.r1.y + m2.r1.y;

	result.r2.x = m1.r2.x + m2.r2.x;
	result.r2.y = m1.r2.y + m2.r2.y;

	return result;
}

CVAS_API FORCE_INLINE mat2f mat2f_sub(mat2f m1, mat2f m2) {
	mat2f result;

	result.r1.x = m1.r1.x - m2.r1.x;
	result.r1.y = m1.r1.y - m2.r1.y;

	result.r2.x = m1.r2.x - m2.r2.x;
	result.r2.y = m1.r2.y - m2.r2.y;

	return result;
}

CVAS_API FORCE_INLINE mat2f mat2f_mul_s(mat2f m, f32 s) {
	mat2f result;

	result.r1.x = m.r1.x * s;
	result.r1.y = m.r1.y * s;

	result.r2.x = m.r2.x * s;
	result.r2.y = m.r2.y * s;

	return result;
}

CVAS_API FORCE_INLINE mat2f mat2f_div_s(mat2f m, f32 s) {
	CV_ASSERT(s != 0.0f, "Cannot divide by zero!");

	mat2f result;

	result.r1.x = m.r1.x/s;
	result.r1.y = m.r1.y/s;

	result.r2.x = m.r2.x/s;
	result.r2.y = m.r2.y/s;

	return result;
}

CVAS_API FORCE_INLINE vec2f mat2f_mul_v(mat2f m, vec2f v) {
	vec2f result;

	result.x = m.r1.x * v.x + m.r1.y * v.y;
	result.y = m.r2.x * v.x + m.r2.y * v.y;

	return result;
}

CVAS_API FORCE_INLINE mat2f mat2f_mul(mat2f m1, mat2f m2) {
	mat2f result;

	result.r1.x = m1.r1.x * m2.r1.x + m1.r1.y * m2.r2.x;
	result.r1.y = m1.r1.x * m2.r1.y + m1.r1.y * m2.r2.y; 

	result.r2.x = m1.r2.x * m2.r1.x + m1.r2.y * m2.r2.x; 
	result.r2.y = m1.r2.x * m2.r1.y + m1.r2.y * m2.r2.y; 

	return result;
}

CVAS_API FORCE_INLINE mat2f mat2f_scale(mat2f m, vec2f s) {
	m.r1.x = m.r1.x * s.x;
	m.r2.y = m.r2.y * s.y;

	return m;
}

CVAS_API FORCE_INLINE mat2f mat2f_translate(mat2f m, vec2f t) {
	m.r1.y = m.r1.y + t.x;
	m.r2.y = m.r2.y + t.y;
	
	return m;
}

CVAS_API FORCE_INLINE void mat2f_transposed(mat2f* m) {
	f32 y01 = m->r1.y;

	m->r1.y = m->r2.x;
	m->r2.x = y01;

	return;
}

CVAS_API FORCE_INLINE mat2f mat2f_transpose(mat2f m) {
	mat2f_transposed(&m);
	return m;
}

CVAS_API FORCE_INLINE void mat2f_invert(mat2f* m) {
	f32 det = (m->r1.x * m->r2.y - m->r2.x * m->r1.y); 
	CV_ASSERT(det != 0, "Determinate of matrix is 0!");	

	det = 1/det;

	f32 r1x = m->r2.y;	
	f32 r2y = m->r1.x;	

	f32 r1y = -(m->r1.y);
	f32 r2x = -(m->r2.x);
	
	m->r1.x = r1x;
	m->r1.y = r1y;
	m->r2.x = r2x;
	m->r2.y = r2y;	

	*m = mat2f_mul_s(*m, det);

	return;
}

CVAS_API FORCE_INLINE mat2f mat2f_inverse(mat2f m) {
	mat2f_invert(&m);
	return m;
}

//NOTE: mat3f implementation.
typedef struct mat3f {
	vec3f r1;
	vec3f r2;
	vec3f r3;

	f32 operator[](ui32 i) {
		CV_ASSERT(i < 8, "Index out of bounds!");

		f32* ptr = (f32*)&r1;
		ptr = ptr + i;

		f32 val = *ptr;

		return val;
	}
} mat3f;

//NOTE: mat3f initializers.
CVAS_API FORCE_INLINE mat3f mat3f_create(vec3f r1, vec3f r2, vec3f r3) {
	mat3f result;

	result.r1.x = r1.x;
	result.r1.y = r1.y;
	result.r1.z = r1.z;

	result.r2.x = r2.x;
	result.r2.y = r2.y;
	result.r2.z = r2.z;

	result.r3.x = r3.x;
	result.r3.y = r3.y;
	result.r3.z = r3.z;

	return result;
}

CVAS_API FORCE_INLINE mat3f mat3f_create_arr(f32* arr) {
	mat3f result; 

	result.r1.x = arr[0];
	result.r1.y = arr[1];
	result.r1.z = arr[2];

	result.r2.x = arr[3];
	result.r2.y = arr[4];
	result.r2.z = arr[5];

	result.r3.x = arr[6];
	result.r3.y = arr[7];
	result.r3.z = arr[8];

	return result;
}

CVAS_API FORCE_INLINE void mat3f_copy(mat3f* to, mat3f* from) {
	to->r1.x = from->r1.x;
	to->r1.y = from->r1.y;
	to->r1.z = from->r1.z;

	to->r2.x = from->r2.x;
	to->r2.y = from->r2.y;
	to->r2.z = from->r2.z;

	to->r3.x = from->r3.x;
	to->r3.y = from->r3.y;
	to->r3.z = from->r3.z;

	return;
}

CVAS_API FORCE_INLINE mat3f mat3f_create_identity(void) {
	mat3f result;

	vec3f r1 = { 1, 0, 0 };
	vec3f r2 = { 0, 1, 0 };
	vec3f r3 = { 0, 0, 1 };

	result = mat3f_create(r1, r2, r3);

	return result;
}

//NOTE: mat3f getters.
CVAS_API FORCE_INLINE vec3f mat3f_get_row(mat3f m, ui32 row) {
	ui32 first_element = row * 3;
	vec3f result = { m[first_element], m[first_element + 1], m[first_element + 2] };

	return result;
}

CVAS_API FORCE_INLINE vec3f mat3f_get_column(mat3f m, ui32 column) {
	vec3f result = { m.r1[column], m.r2[column], m.r3[column] };
	return result;
}

//NOTE: mat3f calculations.
CVAS_API FORCE_INLINE mat3f mat3f_add(mat3f m1, mat3f m2) {
	mat3f result;

	result.r1.x = m1.r1.x + m2.r1.x;
	result.r1.y = m1.r1.y + m2.r1.y;
	result.r1.z = m1.r1.z + m2.r1.z;

	result.r2.x = m1.r2.x + m2.r2.x;
	result.r2.y = m1.r2.y + m2.r2.y; 
	result.r2.z = m1.r2.z + m2.r2.z; 

	result.r3.x = m1.r3.x + m2.r3.x;
	result.r3.y = m1.r3.y + m2.r3.y; 
	result.r3.z = m1.r3.z + m2.r3.z;

	return result;
}

CVAS_API FORCE_INLINE mat3f mat3f_sub(mat3f m1, mat3f m2) {
	mat3f result;

	result.r1.x = m1.r1.x - m2.r1.x;
	result.r1.y = m1.r1.y - m2.r1.y;
	result.r1.z = m1.r1.z - m2.r1.z;

	result.r2.x = m1.r2.x - m2.r2.x;
	result.r2.y = m1.r2.y - m2.r2.y; 
	result.r2.z = m1.r2.z - m2.r2.z; 

	result.r3.x = m1.r3.x - m2.r3.x;
	result.r3.y = m1.r3.y - m2.r3.y; 
	result.r3.z = m1.r3.z - m2.r3.z;

	return result;
}

CVAS_API FORCE_INLINE mat3f mat3f_mul_s(mat3f m, f32 s) {
	mat3f result;

	result.r1.x = m.r1.x * s;
	result.r1.y = m.r1.y * s;
	result.r1.z = m.r1.z * s;

	result.r2.x = m.r2.x * s;
	result.r2.y = m.r2.y * s;
	result.r2.z = m.r2.z * s;

	result.r3.x = m.r3.x * s;
	result.r3.y = m.r3.y * s;
	result.r3.z = m.r3.z * s;
	
	return result;
}

CVAS_API FORCE_INLINE mat3f mat3f_div_s(mat3f m, f32 s) {
	CV_ASSERT(s != 0.0f, "Cannot divide matrix by zero!");

	mat3f result;

	result.r1.x = m.r1.x/s;
	result.r1.y = m.r1.y/s;
	result.r1.z = m.r1.z/s;

	result.r2.x = m.r2.x/s;
	result.r2.y = m.r2.y/s;
	result.r2.z = m.r2.z/s;

	result.r3.x = m.r3.x/s;
	result.r3.y = m.r3.y/s;
	result.r3.z = m.r3.z/s;
	
	return result;
}

CVAS_API FORCE_INLINE vec3f mat3f_mul_v(mat3f m, vec3f v) {
	vec3f result;

	result.x = m.r1.x * v.x + m.r1.y * v.y + m.r1.z * v.z;
	result.y = m.r2.x * v.x + m.r2.y * v.y + m.r2.z * v.z;
	result.z = m.r3.x * v.x + m.r3.y * v.y + m.r3.z * v.z;

	return result;
}

CVAS_API FORCE_INLINE mat3f mat3f_mul(mat3f m1, mat3f m2) {
	mat3f result;

	result.r1.x = m1.r1.x * m2.r1.x + m1.r1.y * m2.r2.x + m1.r1.z * m2.r3.x; 
	result.r1.y = m1.r1.x * m2.r1.y + m1.r1.y * m2.r2.y + m1.r1.z * m2.r3.y;
	result.r1.z = m1.r1.x * m2.r1.z + m1.r1.y * m2.r2.z + m1.r1.z * m2.r3.z;

	result.r2.x = m1.r2.x * m2.r1.x + m1.r2.y * m2.r2.x + m1.r2.z * m2.r3.x;
	result.r2.y = m1.r2.x * m2.r1.y + m1.r2.y * m2.r2.y + m1.r2.z * m2.r3.y;
	result.r2.z = m1.r2.x * m2.r1.z + m1.r2.y * m2.r2.z + m1.r2.z * m2.r3.z;

	result.r3.x = m1.r3.x * m2.r1.x + m1.r3.y * m2.r2.x + m1.r3.z * m2.r3.x;
	result.r3.y = m1.r3.x * m2.r1.y + m1.r3.y * m2.r2.y + m1.r3.z * m2.r3.y;
	result.r3.z = m1.r3.x * m2.r1.z + m1.r3.y * m2.r2.z + m1.r3.z * m2.r3.z;

	return result;
}

CVAS_API FORCE_INLINE mat3f mat3f_scale(mat3f m, vec3f s) {
	m.r1.x = m.r1.x * s.x;
	m.r2.y = m.r2.y * s.y;
	m.r3.z = m.r3.z * s.z;

	return m;
}

CVAS_API FORCE_INLINE mat3f mat3f_translate(mat3f m, vec3f t) {
	m.r1.z = m.r1.z + t.x;
	m.r2.z = m.r2.z + t.y;
	m.r3.z = m.r3.z + t.z;

	return m;
}

CVAS_API FORCE_INLINE void mat3f_transposed(mat3f* m) {
	f32 y01 = m->r1.y;
	f32 z02 = m->r1.z;
	f32 z12 = m->r2.z;

	m->r1.y = m->r2.x;
	m->r1.z = m->r3.x;

	m->r2.x = y01;
	m->r2.z = m->r3.y;

	m->r3.x = z02;
	m->r3.y = z12;

	return;
}

CVAS_API FORCE_INLINE mat3f mat3f_transpose(mat3f m) {
	mat3f_transposed(&m);
	return m;
}

CVAS_API FORCE_INLINE void mat3f_invert(mat3f* m) {
	mat3f adj;

	adj.r1.x = m->r2.y * m->r3.z - m->r2.z * m->r3.y; 
	adj.r1.y = -(m->r2.x * m->r3.z - m->r3.x * m->r2.z); 
	adj.r1.z = m->r2.x * m->r3.y - m->r3.x * m->r2.y; 
	adj.r2.x = -(m->r1.y * m->r3.z - m->r3.y * m->r1.z);
	adj.r2.y = m->r1.x * m->r3.z - m->r3.x * m->r1.z;
	adj.r2.z = -(m->r1.x * m->r3.y - m->r3.x * m->r1.y);
	adj.r3.x = m->r1.y * m->r2.z - m->r2.y * m->r1.z;
	adj.r3.y = -(m->r1.x * m->r2.z - m->r2.x * m->r1.z);
	adj.r3.z = m->r1.x * m->r2.y - m->r2.x * m->r1.y;
	
	f32 det = m->r1.x * adj.r1.x + m->r2.x * adj.r2.x + m->r3.x * adj.r3.x;
	CV_ASSERT(det != 0.0f, "Determinate of matriz is zero!");

	det = 1/det;

	m->r1.x = det * adj.r1.x;
	m->r1.y = det * adj.r2.x;
	m->r1.z = det * adj.r3.x;

	m->r2.x = det * adj.r1.y;
	m->r2.y = det * adj.r2.y;
	m->r2.z = det * adj.r3.y;

	m->r3.x = det * adj.r1.z;
	m->r3.y = det * adj.r2.z;
	m->r3.z = det * adj.r3.z;

	return;
}

CVAS_API FORCE_INLINE mat3f mat3f_inverse(mat3f m) {
	mat3f_invert(&m);
	return m;
}

//NOTE: mat4f implementation.
typedef struct mat4f {
	vec4f r1;
	vec4f r2;
	vec4f r3;
	vec4f r4;

	f32 operator[](ui32 i) {
		CV_ASSERT(i < 16, "Index out of bounds!");

		f32* ptr = (f32*)&r1;
		ptr = ptr + i;

		f32 val = *ptr;

		return val;
	}
} mat4f;

//NOTE: mat4f initializers.
CVAS_API FORCE_INLINE mat4f mat4f_create(vec4f r1, vec4f r2, vec4f r3, vec4f r4) {
	mat4f result;

	result.r1.x = r1.x;
	result.r1.y = r1.y;
	result.r1.z = r1.z;
	result.r1.w = r1.w;

	result.r2.x = r2.x;
	result.r2.y = r2.y;
	result.r2.z = r2.z;
	result.r2.w = r2.w;

	result.r3.x = r3.x;
	result.r3.y = r3.y;
	result.r3.z = r3.z;
	result.r3.w = r3.w;

	result.r4.x = r4.x;
	result.r4.y = r4.y;
	result.r4.z = r4.z;
	result.r4.w = r4.w;

	return result;
}

CVAS_API FORCE_INLINE mat4f mat4f_create_arr(f32* arr) {
	mat4f result;

	result.r1.x = arr[0];
	result.r1.y = arr[1];
	result.r1.z = arr[2];
	result.r1.w = arr[3];

	result.r2.x = arr[4];
	result.r2.y = arr[5];
	result.r2.z = arr[6];
	result.r2.w = arr[7];

	result.r3.x = arr[8];
	result.r3.y = arr[9];
	result.r3.z = arr[10];
	result.r3.w = arr[11];

	result.r4.x = arr[12];
	result.r4.y = arr[13];
	result.r4.z = arr[14];
	result.r4.w = arr[15];

	return result;
}

CVAS_API FORCE_INLINE void mat4f_copy(mat4f* to, mat4f* from) {
	to->r1.x = from->r1.x;
	to->r1.y = from->r1.y;
	to->r1.z = from->r1.z;
	to->r1.w = from->r1.w;

	to->r2.x = from->r2.x;
	to->r2.y = from->r2.y;
	to->r2.z = from->r2.z;
	to->r2.w = from->r2.w;

	to->r3.x = from->r3.x;
	to->r3.y = from->r3.y;
	to->r3.z = from->r3.z;
	to->r3.w = from->r3.w;

	to->r4.x = from->r4.x;
	to->r4.y = from->r4.y;
	to->r4.z = from->r4.z;
	to->r4.w = from->r4.w;

	return;
}

CVAS_API FORCE_INLINE mat4f mat4f_create_identity(void) {
	mat4f result;

	vec4f r1 = { 1, 0, 0, 0 };
	vec4f r2 = { 0, 1, 0, 0 };
	vec4f r3 = { 0, 0, 1, 0 };
	vec4f r4 = { 0, 0, 0, 1 };

	result = mat4f_create(r1, r2, r3, r4);

	return result;
}

//note: mat4f getters.
CVAS_API FORCE_INLINE vec4f mat4f_get_row(mat4f m, ui32 row) {
	ui32 first_element = row * 4;
	vec4f result = {
	       	m[first_element], 
		m[first_element + 1], 
		m[first_element + 2],
		m[first_element + 3]
	};	

	return result;
}

CVAS_API FORCE_INLINE vec4f mat4f_get_column(mat4f m, ui32 column) {
	vec4f result = {
	       	m.r1[column], 
		m.r2[column], 
		m.r3[column],
		m.r4[column]
	};	

	return result;
}

//NOTE: mat4f calculations.
CVAS_API FORCE_INLINE mat4f mat4f_add(mat4f m1, mat4f m2) {
	mat4f result;

	result.r1.x = m1.r1.x + m2.r1.x;
	result.r1.y = m1.r1.y + m2.r1.y;
	result.r1.z = m1.r1.z + m2.r1.z;
	result.r1.w = m1.r1.w + m2.r1.w;

	result.r2.x = m1.r2.x + m2.r2.x;
	result.r2.y = m1.r2.y + m2.r2.y; 
	result.r2.z = m1.r2.z + m2.r2.z; 
	result.r2.w = m1.r2.w + m2.r2.w; 

	result.r3.x = m1.r3.x + m2.r3.x;
	result.r3.y = m1.r3.y + m2.r3.y; 
	result.r3.z = m1.r3.z + m2.r3.z;
	result.r3.w = m1.r3.w + m2.r3.w;

	result.r4.x = m1.r4.x + m2.r4.x;
	result.r4.y = m1.r4.y + m2.r4.y; 
	result.r4.z = m1.r4.z + m2.r4.z;
	result.r4.w = m1.r4.w + m2.r4.w;

	return result;
}

CVAS_API FORCE_INLINE mat4f mat4f_sub(mat4f m1, mat4f m2) {
	mat4f result;

	result.r1.x = m1.r1.x - m2.r1.x;
	result.r1.y = m1.r1.y - m2.r1.y;
	result.r1.z = m1.r1.z - m2.r1.z;
	result.r1.w = m1.r1.w - m2.r1.w;

	result.r2.x = m1.r2.x - m2.r2.x;
	result.r2.y = m1.r2.y - m2.r2.y; 
	result.r2.z = m1.r2.z - m2.r2.z; 
	result.r2.w = m1.r2.w - m2.r2.w; 

	result.r3.x = m1.r3.x - m2.r3.x;
	result.r3.y = m1.r3.y - m2.r3.y; 
	result.r3.z = m1.r3.z - m2.r3.z;
	result.r3.w = m1.r3.w - m2.r3.w;

	result.r4.x = m1.r4.x - m2.r4.x;
	result.r4.y = m1.r4.y - m2.r4.y; 
	result.r4.z = m1.r4.z - m2.r4.z;
	result.r4.w = m1.r4.w - m2.r4.w;

	return result;
}

CVAS_API FORCE_INLINE mat4f mat4f_mul_s(mat4f m, f32 s) {
	mat4f result;

	result.r1.x = m.r1.x * s;
	result.r1.y = m.r1.y * s;
	result.r1.z = m.r1.z * s;
	result.r1.w = m.r1.w * s;

	result.r2.x = m.r2.x * s;
	result.r2.y = m.r2.y * s; 
	result.r2.z = m.r2.z * s; 
	result.r2.w = m.r2.w * s; 

	result.r3.x = m.r3.x * s;
	result.r3.y = m.r3.y * s; 
	result.r3.z = m.r3.z * s;
	result.r3.w = m.r3.w * s;

	result.r4.x = m.r4.x * s;
	result.r4.y = m.r4.y * s; 
	result.r4.z = m.r4.z * s;
	result.r4.w = m.r4.w * s;

	return result;
}

CVAS_API FORCE_INLINE mat4f mat4f_div_s(mat4f m, f32 s) {
	CV_ASSERT(s != 0.0f, "Cannnot divide matrix by zero!");
	mat4f result;

	result.r1.x = m.r1.x / s;
	result.r1.y = m.r1.y / s;
	result.r1.z = m.r1.z / s;
	result.r1.w = m.r1.w / s;

	result.r2.x = m.r2.x / s;
	result.r2.y = m.r2.y / s; 
	result.r2.z = m.r2.z / s; 
	result.r2.w = m.r2.w / s; 

	result.r3.x = m.r3.x / s;
	result.r3.y = m.r3.y / s; 
	result.r3.z = m.r3.z / s;
	result.r3.w = m.r3.w / s;

	result.r4.x = m.r4.x / s;
	result.r4.y = m.r4.y / s; 
	result.r4.z = m.r4.z / s;
	result.r4.w = m.r4.w / s;

	return result;
}

CVAS_API FORCE_INLINE vec4f mat4f_mul_v(mat4f m, vec4f v) {
	vec4f result;

	result.x = m.r1.x * v.x + m.r1.y * v.y + m.r1.z * v.z + m.r1.w * v.w; 
	result.y = m.r2.x * v.x + m.r2.y * v.y + m.r2.z * v.z + m.r2.w * v.w;
	result.z = m.r3.x * v.x + m.r3.y * v.y + m.r3.z * v.z + m.r3.w * v.w;
	result.w = m.r4.x * v.x + m.r4.y * v.y + m.r4.z * v.z + m.r4.w * v.w;

	return result;
}

CVAS_API FORCE_INLINE mat4f mat4f_mul(mat4f m1, mat4f m2) {
	mat4f result;

	result.r1.x = m1.r1.x * m2.r1.x + m1.r1.y * m2.r2.x + m1.r1.z * m2.r3.x + m1.r1.w * m2.r4.x; 
	result.r1.y = m1.r1.x * m2.r1.y + m1.r1.y * m2.r2.y + m1.r1.z * m2.r3.y + m1.r1.w * m2.r4.y;
	result.r1.z = m1.r1.x * m2.r1.z + m1.r1.y * m2.r2.z + m1.r1.z * m2.r3.z + m1.r1.w * m2.r4.z;
	result.r1.w = m1.r1.x * m2.r1.w + m1.r1.y * m2.r2.w + m1.r1.z * m2.r3.w + m1.r1.w * m2.r4.w;

	result.r2.x = m1.r2.x * m2.r1.x + m1.r2.y * m2.r2.x + m1.r2.z * m2.r3.x + m1.r2.w * m2.r4.x;
	result.r2.y = m1.r2.x * m2.r1.y + m1.r2.y * m2.r2.y + m1.r2.z * m2.r3.y + m1.r2.w * m2.r4.y;
	result.r2.z = m1.r2.x * m2.r1.z + m1.r2.y * m2.r2.z + m1.r2.z * m2.r3.z + m1.r2.w * m2.r4.z;
	result.r2.w = m1.r2.x * m2.r1.w + m1.r2.y * m2.r2.w + m1.r2.z * m2.r3.w + m1.r2.w * m2.r4.w;

	result.r3.x = m1.r3.x * m2.r1.x + m1.r3.y * m2.r2.x + m1.r3.z * m2.r3.x + m1.r3.w * m2.r4.x;
	result.r3.y = m1.r3.x * m2.r1.y + m1.r3.y * m2.r2.y + m1.r3.z * m2.r3.y + m1.r3.w * m2.r4.y;
	result.r3.z = m1.r3.x * m2.r1.z + m1.r3.y * m2.r2.z + m1.r3.z * m2.r3.z + m1.r3.w * m2.r4.z;
	result.r3.w = m1.r3.x * m2.r1.w + m1.r3.y * m2.r2.w + m1.r3.z * m2.r3.w + m1.r3.w * m2.r4.w;

	result.r4.x = m1.r4.x * m2.r1.x + m1.r4.y * m2.r2.x + m1.r4.z * m2.r3.x + m1.r4.w * m2.r4.x;
	result.r4.y = m1.r4.x * m2.r1.y + m1.r4.y * m2.r2.y + m1.r4.z * m2.r3.y + m1.r4.w * m2.r4.y;
	result.r4.z = m1.r4.x * m2.r1.z + m1.r4.y * m2.r2.z + m1.r4.z * m2.r3.z + m1.r4.w * m2.r4.z;
	result.r4.w = m1.r4.x * m2.r1.w + m1.r4.y * m2.r2.w + m1.r4.z * m2.r3.w + m1.r4.w * m2.r4.w;

	return result;
}

CVAS_API FORCE_INLINE mat4f mat4f_scale(mat4f m, vec4f s) {
	m.r1.x = m.r1.x * s.x;
	m.r2.y = m.r2.y * s.y;
	m.r3.z = m.r3.z * s.z;

	return m;
}

CVAS_API FORCE_INLINE mat4f mat4f_translate(mat4f m, vec4f t) {
	m.r1.w = m.r1.w + t.x;
	m.r2.w = m.r2.w + t.y;
	m.r3.w = m.r3.w + t.z;
	m.r4.w = m.r4.w + t.w;

	return m;
}

CVAS_API FORCE_INLINE void mat4f_transposed(mat4f* m) {
	f32 y01 = m->r1.y;
	f32 z02 = m->r1.z;
	f32 w03 = m->r1.w;
	f32 z12 = m->r2.z;
	f32 w13 = m->r2.w;
	f32 w23 = m->r3.w;

	m->r1.y = m->r2.x;
	m->r1.z = m->r3.x;
	m->r1.w = m->r4.x;

	m->r2.x = y01;
	m->r2.z = m->r3.y;
	m->r2.w = m->r4.y;

	m->r3.x = z02;
	m->r3.y = z12;
	m->r3.w = m->r4.z;

	m->r4.x = w03;
	m->r4.y = w13;
	m->r4.z = w23;

	return;
}

CVAS_API FORCE_INLINE mat4f mat4f_transpose(mat4f m) {
	mat4f_transposed(&m);
	return m;
}

CVAS_API FORCE_INLINE mat4f mat4f_rotate_euler_x(mat4f m, f32 pitch) {
	f32 c = (f32)cv_cos(pitch);	
	f32 s = (f32)cv_sin(pitch);	

	m.r2.y = c;
	m.r2.z = s;

	m.r3.y = -s;
	m.r3.z = c;

	return m;	
}

CVAS_API FORCE_INLINE mat4f mat4f_rotate_euler_y(mat4f m, f32 yaw) {
	f32 c = (f32)cv_cos(yaw);	
	f32 s = (f32)cv_sin(yaw);	

	m.r1.x = c;
	m.r1.z = -s;

	m.r3.x = s;
	m.r3.z = c;

	return m;
}

CVAS_API FORCE_INLINE mat4f mat4f_rotate_euler_z(mat4f m, f32 roll) {
	f32 c = (f32)cv_cos(roll);	
	f32 s = (f32)cv_sin(roll);	

	m.r1.x = c;
	m.r1.y = -s;

	m.r2.x = s;
	m.r2.y = c;

	return m;
}

CVAS_API FORCE_INLINE mat4f mat4f_rotate_euler_xyz(mat4f m, vec4f rotation) {
	mat4f rotation_x = mat4f_rotate_euler_x(m, rotation.x);
	mat4f rotation_y = mat4f_rotate_euler_y(m, rotation.y);
	mat4f rotation_z = mat4f_rotate_euler_z(m, rotation.z);
	
	return mat4f_mul(rotation_z, mat4f_mul(rotation_y, rotation_x));
}

CVAS_API FORCE_INLINE void mat4f_invert(mat4f* m) {
	f32 det_11 = m->r2.y * m->r3.z * m->r4.w + m->r2.z * m->r3.w * m->r4.y
			+ m->r2.w * m->r3.y * m->r4.z - m->r2.w * m->r3.z * m->r4.y
			- m->r2.z * m->r3.y * m->r4.w - m->r2.y * m->r3.w * m->r4.z;
	
	f32 det_21 = m->r1.y * m->r3.z * m->r4.w + m->r1.z * m->r3.w * m->r4.y
			+ m->r1.w * m->r3.y * m->r4.z - m->r1.w * m->r3.z * m->r4.y
			- m->r1.z * m->r3.y * m->r4.w - m->r1.y * m->r3.w * m->r4.z;
	
	f32 det_31 = m->r1.y * m->r2.z * m->r4.w + m->r1.z * m->r2.w * m->r4.y
			+ m->r1.w * m->r2.y * m->r4.z - m->r1.w * m->r2.z * m->r4.y
			- m->r1.z * m->r2.y * m->r4.w - m->r1.y * m->r2.w * m->r4.z;
	
	f32 det_41 = m->r1.y * m->r2.z * m->r3.w + m->r1.z * m->r2.w * m->r3.y
			+ m->r1.w * m->r2.y * m->r3.z - m->r1.w * m->r2.z * m->r3.y
			- m->r1.z * m->r2.y * m->r3.w - m->r1.y * m->r2.w * m->r3.z;

	
	f32 det = m->r1.x * det_11 - m->r2.x * det_21 + m->r3.x * det_31 - m->r4.x * det_41;
	
	CV_ASSERT(det != 0.0f, "Determinate of matrix is zero!");
	
	det = 1/det;

	f32 det_12 = m->r2.x * m->r3.z * m->r4.w + m->r2.z * m->r3.w * m->r4.x
			+ m->r2.w * m->r3.x * m->r4.z - m->r2.w * m->r3.z * m->r4.x
			- m->r2.z * m->r3.x * m->r4.w - m->r2.x * m->r3.w * m->r4.z;	
	
	f32 det_13 = m->r2.x * m->r3.y * m->r4.w + m->r2.y * m->r3.w * m->r4.x
			+ m->r2.w * m->r3.x * m->r4.y - m->r2.w * m->r3.y * m->r4.x
			- m->r2.y * m->r3.x * m->r4.w - m->r2.x * m->r3.w * m->r4.y;
	
	f32 det_14 = m->r2.x * m->r3.y * m->r4.z + m->r2.y * m->r3.z * m->r4.x
			+ m->r2.z * m->r3.x * m->r4.y - m->r2.z * m->r3.y * m->r4.x
			- m->r2.y * m->r3.x * m->r4.z - m->r2.x * m->r3.z * m->r4.y;

	f32 det_22 = m->r1.x * m->r3.z * m->r4.w + m->r1.z * m->r3.w * m->r4.x
			+ m->r1.w * m->r3.x * m->r4.z - m->r1.w * m->r3.z * m->r4.x
			- m->r1.z * m->r3.x * m->r4.w - m->r1.x * m->r3.w * m->r4.z;
	
	f32 det_23 = m->r1.x * m->r3.y * m->r4.w + m->r1.y * m->r3.w * m->r4.x
			+ m->r1.w * m->r3.x * m->r4.y - m->r1.w * m->r3.y * m->r4.x
			- m->r1.y * m->r3.x * m->r4.w - m->r1.x * m->r3.w * m->r4.y;
	
	f32 det_24 = m->r1.x * m->r3.y * m->r4.z + m->r1.y * m->r3.z * m->r4.x
			+ m->r1.z * m->r3.x * m->r4.y - m->r1.z * m->r3.y * m->r4.x
			- m->r1.y * m->r3.x * m->r4.z - m->r1.x * m->r3.z * m->r4.y;

	f32 det_32 = m->r1.x * m->r2.z * m->r4.w + m->r1.z * m->r2.w * m->r4.x
			+ m->r1.w * m->r2.x * m->r4.z - m->r1.w * m->r2.z * m->r4.x
			- m->r1.z * m->r2.x * m->r4.w - m->r1.x * m->r2.w * m->r4.z;

	f32 det_33 = m->r1.x * m->r2.y * m->r4.w + m->r1.y * m->r2.w * m->r4.x
			+ m->r1.w * m->r2.x * m->r4.y - m->r1.w * m->r2.y * m->r4.x
			- m->r1.y * m->r2.x * m->r4.w - m->r1.x * m->r2.w * m->r4.y;

	f32 det_34 = m->r1.x * m->r2.y * m->r4.z + m->r1.y * m->r2.z * m->r4.x
			+ m->r1.z * m->r2.x * m->r4.y - m->r1.z * m->r2.y * m->r4.x
			- m->r1.y * m->r2.x * m->r4.z - m->r1.x * m->r2.z * m->r4.y;

	f32 det_42 = m->r1.x * m->r2.z * m->r3.w + m->r1.z * m->r2.w * m->r3.x
			+ m->r1.w * m->r2.x * m->r3.z - m->r1.w * m->r2.z * m->r3.x
			- m->r1.z * m->r2.x * m->r3.w - m->r1.x * m->r2.w * m->r3.z;

	f32 det_43 = m->r1.x * m->r2.y * m->r3.w + m->r1.y * m->r2.w * m->r3.x
			+ m->r1.w * m->r2.x * m->r3.y - m->r1.w * m->r2.y * m->r3.x
			- m->r1.y * m->r2.x * m->r3.w - m->r1.x * m->r2.w * m->r3.y;

	f32 det_44 = m->r1.x * m->r2.y * m->r3.z + m->r1.y * m->r2.z * m->r3.x
			+ m->r1.z * m->r2.x * m->r3.y - m->r1.z * m->r2.y * m->r3.x
			- m->r1.y * m->r2.x * m->r3.z - m->r1.x * m->r2.z * m->r3.y;
	
	m->r1.x = det * det_11;
	m->r1.y = -det * det_21;
	m->r1.z = det * det_31;
	m->r1.w = -det * det_41;

	m->r2.x = -det * det_12;
	m->r2.y = det * det_22;
	m->r2.z = -det * det_32;
	m->r2.w = det * det_42; 

	m->r3.x = det * det_13;
	m->r3.y = -det * det_23;
	m->r3.z = det * det_33;
	m->r3.w = -det * det_43;

	m->r4.x = -det * det_14;
	m->r4.y = det * det_24;
	m->r4.z = -det * det_34;
	m->r4.w = det * det_44;

	return;
}

CVAS_API FORCE_INLINE mat4f mat4f_inverse(mat4f m) {
	mat4f_invert(&m);
	return m;
}

CVAS_API FORCE_INLINE mat4f mat4f_orthographic(f32 left, f32 right, f32 bottom, f32 top, f32 m_near, f32 m_far) {
	mat4f result = mat4f_create_identity();

	result.r1.x = (2.0f / (right - left));
	result.r1.w = -((right + left) / (right - left));

	result.r2.y = (2.0f / (top - bottom));
	result.r2.w = -((top + bottom) / (top - bottom));

	result.r3.z = 1.0f / (m_far - m_near);
	result.r3.w = -m_near / (m_far - m_near);

	return result;
}

//NOTE: This only applies for d3d12.
CVAS_API FORCE_INLINE mat4f mat4f_perspective(f32 fov, f32 aspect_ratio, f32 nearz, f32 farz) {
	mat4f result = mat4f_create_identity();
	
	f32  f = 1.0f/(f32)cv_tan(CV_DEG_TO_RAD(fov) * 0.5f);

	result.r1.x =  f/aspect_ratio;
	result.r2.y = f;          

	result.r3.z =  farz / (nearz - farz);  
	result.r3.w = (nearz * farz) / (nearz - farz);
	result.r4.z =  -1.0f;

	result.r4.w = 0.0f;

	return result;
}

CVAS_API FORCE_INLINE mat4f mat4f_look_at(vec3f from, vec3f to, vec3f up) {
	mat4f result = mat4f_create_identity();

	vec3f forward = vec3f_normalized(vec3f_sub(to, from));
	vec3f right = vec3f_normalized(vec3f_cross(up, forward)); // Fixed cross order
	vec3f up_real = vec3f_normalized(vec3f_cross(forward, right));

	// Rotation (transposed basis)
	result.r1.x = right.x;        
	result.r2.x = right.y;        
	result.r3.x = right.z;        

	result.r1.y = up_real.x;
	result.r2.y = up_real.y;
	result.r3.y = up_real.z;

	result.r1.z = forward.x;
	result.r2.z = forward.y;
	result.r3.z = forward.z;

	// Translation in fourth column (correct location)
	result.r1.w = -vec3f_dot(right, from);    // X translation
	result.r2.w = -vec3f_dot(up_real, from); // Y translation
	result.r3.w = -vec3f_dot(forward, from); // Z translation (sign fixed)

	return result;
}

#endif
