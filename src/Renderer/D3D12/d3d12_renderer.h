#ifndef D3D12_RENDERER_H
#define D3D12_RENDERER_H

/* 
 * NOTE: This file should be included to the main renderer file.
 * It should include everything that is needed for the d3d12 renderer
 * abstraction.
 */
#include <Core/defines.h>

#include <Math/vec.h>
#include <Renderer/renderer.h>
#include <Renderer/shader.h>
#include <Renderer/buffer.h>

#include <D3D12/d3d12_device.h>
#include <D3D12/d3d12_swapchain.h>
#include <D3D12/d3d12_buffer.h>
#include <D3D12/d3d12_shader.h>

void d3d12_renderer_begin(renderer_s* renderer, frame_data* data);
void d3d12_renderer_end(renderer_s* renderer);

void d3d12_bind_shader(renderer_s* renderer, shader* sh);
void d3d12_draw(renderer_s* renderer, renderer_buffer* vb, renderer_buffer* ib);

void d3d12_set_uniform_constants(renderer_s* renderer, ui32 slot, ui32 offset, void* data, ui32 size);
void d3d12_set_uniform_buffer(renderer_s* renderer, ui32 slot, renderer_buffer* buffer);
void d3d12_set_texture2d(renderer_s* renderer, ui32 texture_slot, ui32 sampler_slot, texture2d* tx);

//NOTE: Returns the offset of the current uploaded object in the buffers.
i32 d3d12_upload_vertex_data(renderer_s* renderer, renderer_buffer* vb, renderer_buffer* ub, ui32 size, ui32 offset_in_ub);
i32 d3d12_upload_index_data(renderer_s* renderer, renderer_buffer* ib, renderer_buffer* ub, ui32 size, ui32 offset_in_ub);
i32 d3d12_upload_texture2d(renderer_s* renderer, texture2d* tx, renderer_buffer* ub, ui32 offset_ub);

//NOTE: Renderer Commands.
void d3d12_clear_screen(renderer_s* renderer, vec4f rgba);

//TODO: REMOVEEEEEEEEEEE.
void d3d12_renderer_flush_gpu(renderer_s* renderer);

#endif
