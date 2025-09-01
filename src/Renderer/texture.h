#ifndef TEXTURE_H
#define TEXTURE_H

#include <Core/defines.h>

struct renderer_device;

typedef i32 TEXTURE_HANDLE;
typedef i32 SAMPLER_HANDLE;

//TODO: Linear, wrap, repeat...
typedef enum SAMPLER_MODE {
	SAMPLER_MODE_DEFAULT = 0x00,
} SAMPLER_MODE;

typedef struct sampler_config {
	f32 lod_min;
	f32 lod_max;
	f32 lod_bias;
	ui32 anisotropy_max;
} sampler_config;

typedef struct sampler {
	sampler_config config;
	SAMPLER_MODE mode;
	SAMPLER_HANDLE handle;

	void* internal;

	b8 (*init)(sampler* s);
	void (*shutdown)(sampler* s);
	b8 (*create)(renderer_device* device, sampler* s); //TODO: Remove.
} sampler;

b8 sampler_init(sampler* s);
void sampler_shutdown(sampler* s);

typedef struct texture2d {
	i32 width;
	i32 height;
	i32 channels; //NOTE: Could do ui8 put its going to get padded anyways.

	const char* filepath;

	void* data;
	void* internal;
	
	TEXTURE_HANDLE thandle;
	SAMPLER_HANDLE shandle;

	b8 (*init)(renderer_device* device, texture2d* tx);
	void (*shutdown)(texture2d* tx);
} texture2d;

CVAS_API b8 texture2d_init(texture2d* tx, const char* filepath, SAMPLER_MODE mode);
CVAS_API void texture2d_shutdown(texture2d* tx);

#endif
