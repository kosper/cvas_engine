#include <D3D12/d3d12_renderer.h>

#include <Core/logger.h>
#include <Core/cv_assert.h>
#include <Platform/platform_utils.h>

#include <D3D12/d3d12_texture.h>

static b8 is_initialized = FALSE;

void d3d12_renderer_begin(renderer_s* renderer, frame_data* data) {
	(void)data;
	d3d12_swapchain* isc = (d3d12_swapchain*)renderer->swapchain.internal;

	i32 frame_index = renderer->frame_index;

	d3d12_fence_sync(&isc->direct_queue.fence);
	d3d12_command_list_reset(&isc->direct_queue.command_lists[frame_index]);

	isc->direct_queue.command_lists[frame_index].list->RSSetViewports(1, &isc->viewport);
	isc->direct_queue.command_lists[frame_index].list->RSSetScissorRects(1, &isc->scissor_rect);

	{
		D3D12_RESOURCE_BARRIER barrier;

		barrier.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
		barrier.Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE;
		barrier.Transition.pResource =  isc->framebuffer[frame_index].frame;
		barrier.Transition.Subresource = 0;
		barrier.Transition.StateBefore = D3D12_RESOURCE_STATE_PRESENT;
		barrier.Transition.StateAfter = D3D12_RESOURCE_STATE_RENDER_TARGET;

		isc->direct_queue.command_lists[frame_index].list->ResourceBarrier(1, &barrier);
	}

	d3d12_depth_buffer* ibuffer = (d3d12_depth_buffer*)renderer->zbuffer.internal;

	isc->direct_queue.command_lists[frame_index].list->OMSetRenderTargets(1, &isc->framebuffer[frame_index].handle, FALSE, &ibuffer->cpu_handle);
	isc->direct_queue.command_lists[frame_index].list->ClearDepthStencilView(ibuffer->cpu_handle, D3D12_CLEAR_FLAG_DEPTH, 1.0f, 0, 0, NULL);

	renderer->bind_shader(renderer, &renderer->shaders[SHADER_TYPE_DEFAULT]);

	//TODO: Change to set texture heap or smt like that.
	d3d12_set_texture2d(renderer, 4, 5, NULL);

	return;
}

void d3d12_renderer_end(renderer_s* renderer) {
	d3d12_swapchain* isc = (d3d12_swapchain*)renderer->swapchain.internal;

	i32 frame_index = renderer->frame_index;

	{
		D3D12_RESOURCE_BARRIER barrier;

		barrier.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
		barrier.Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE;
		barrier.Transition.pResource =  isc->framebuffer[frame_index].frame;
		barrier.Transition.Subresource=  0;
		barrier.Transition.StateBefore = D3D12_RESOURCE_STATE_RENDER_TARGET;
		barrier.Transition.StateAfter = D3D12_RESOURCE_STATE_PRESENT;

		isc->direct_queue.command_lists[frame_index].list->ResourceBarrier(1, &barrier);
	}


	d3d12_command_list_execute(&isc->direct_queue, &isc->direct_queue.command_lists[frame_index]);

	return;
}

void d3d12_bind_shader(renderer_s* renderer, shader* sh) {
	d3d12_swapchain* isc = (d3d12_swapchain*)renderer->swapchain.internal;
	d3d12_memory* imm = (d3d12_memory*)renderer->memory.internal;
	d3d12_shader* ishader = (d3d12_shader*)sh->internal;

	i32 frame_index = renderer->frame_index;

	isc->direct_queue.command_lists[frame_index].list->SetGraphicsRootSignature(ishader->rs);
	isc->direct_queue.command_lists[frame_index].list->SetPipelineState(ishader->pso);

	//Note: Bind the sampler heap.
	ID3D12DescriptorHeap* descriptor_heaps[] = {
		imm->cb_heap.heap,
		imm->sampler_heap.heap,
	};
	
	isc->direct_queue.command_lists[frame_index].list->SetDescriptorHeaps(2, descriptor_heaps);

	return;
}

void d3d12_draw(renderer_s* renderer, renderer_buffer* vb, renderer_buffer* ib) {
	d3d12_swapchain* isc = (d3d12_swapchain*)renderer->swapchain.internal;
	d3d12_vertex_buffer* ivb = (d3d12_vertex_buffer*)vb->internal;
	d3d12_index_buffer* iib = (d3d12_index_buffer*)ib->internal;

	i32 frame_index = renderer->frame_index;

	isc->direct_queue.command_lists[frame_index].list->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
	isc->direct_queue.command_lists[frame_index].list->IASetVertexBuffers(0, 1, &ivb->view);
	isc->direct_queue.command_lists[frame_index].list->IASetIndexBuffer(&iib->view);

	isc->direct_queue.command_lists[frame_index].list->DrawIndexedInstanced(ib->offset/sizeof(i32), 1, 0, 0, 0);

	return;
}

i32 d3d12_upload_vertex_data(renderer_s* renderer, renderer_buffer* vb, renderer_buffer* ub, ui32 size, ui32 offset_in_ub) {
	if(vb->size < vb->offset + size) {
		LOG_ERROR("D3D12: Cannot upload buffer to the gpu, buffer does not have enough capacity!");
		return -1; //NOTE: Invalid position.
	}

	d3d12_swapchain* isc = (d3d12_swapchain*)renderer->swapchain.internal;
	d3d12_upload_buffer* iub = (d3d12_upload_buffer*)ub->internal;
	d3d12_vertex_buffer* ivb = (d3d12_vertex_buffer*)vb->internal;

	i32 frame_index = renderer->frame_index;

	d3d12_command_list_reset(&isc->copy_queue.command_lists[frame_index]);

	isc->copy_queue.command_lists[frame_index].list->CopyBufferRegion(ivb->resource, vb->offset, iub->resource, offset_in_ub, size);

	d3d12_command_list_execute(&isc->copy_queue, &isc->copy_queue.command_lists[frame_index]);
	d3d12_fence_sync(&isc->copy_queue.fence);

	i32 position = vb->offset;
	vb->offset += size;

	++vb->count;

	return position;
}

i32 d3d12_upload_index_data(renderer_s* renderer, renderer_buffer* ib, renderer_buffer* ub, ui32 size, ui32 offset_in_ub) {
	if(ib->size < ib->offset + size) {
		LOG_ERROR("D3D12: Cannot upload buffer to the gpu, buffer does not have enough capacity!");
		return -1; //NOTE: Invalid position.
	}

	d3d12_swapchain* isc = (d3d12_swapchain*)renderer->swapchain.internal;
	d3d12_upload_buffer* iub = (d3d12_upload_buffer*)ub->internal;
	d3d12_index_buffer* iib = (d3d12_index_buffer*)ib->internal;

	i32 frame_index = renderer->frame_index;

	d3d12_command_list_reset(&isc->copy_queue.command_lists[frame_index]);
	isc->copy_queue.command_lists[frame_index].list->CopyBufferRegion(iib->resource, ib->offset, iub->resource, offset_in_ub, size);
	d3d12_command_list_execute(&isc->copy_queue, &isc->copy_queue.command_lists[frame_index]);
	d3d12_fence_sync(&isc->copy_queue.fence);

	i32 position = ib->offset;
	ib->offset += size;

	++ib->count;

	return position;
}

i32 d3d12_upload_texture2d(renderer_s* renderer, texture2d* tx, renderer_buffer* ub, ui32 offset_ub) {
	d3d12_upload_buffer* iub = (d3d12_upload_buffer*)ub->internal;
	d3d12_texture2d* itx = (d3d12_texture2d*)tx->internal;
	d3d12_swapchain* isc = (d3d12_swapchain*)renderer->swapchain.internal;

	D3D12_BOX texture_box;
        texture_box.left = texture_box.top = texture_box.front = 0;
        texture_box.right = tx->width;
        texture_box.bottom = tx->height;
        texture_box.back = 1;

	D3D12_TEXTURE_COPY_LOCATION tx_src, tx_dst;
        tx_src.pResource = iub->resource;
        tx_src.Type = D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT;
        tx_src.PlacedFootprint.Offset = offset_ub;
        tx_src.PlacedFootprint.Footprint.Width = tx->width;
        tx_src.PlacedFootprint.Footprint.Height = tx->height;
        tx_src.PlacedFootprint.Footprint.Depth = 1;
        tx_src.PlacedFootprint.Footprint.RowPitch = ALIGN(tx->width * 4, 256);
        tx_src.PlacedFootprint.Footprint.Format = DXGI_FORMAT_R8G8B8A8_UNORM;

	tx_dst.pResource = itx->resource;
        tx_dst.Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;
        tx_dst.SubresourceIndex = 0;

	i32 frame_index = renderer->frame_index;

	d3d12_command_list_reset(&isc->copy_queue.command_lists[frame_index]);
	d3d12_command_list_reset(&isc->direct_queue.command_lists[frame_index]);

	isc->copy_queue.command_lists[frame_index].list->CopyTextureRegion(&tx_dst, 0, 0, 0, &tx_src, &texture_box);

	d3d12_command_list_execute(&isc->copy_queue, &isc->copy_queue.command_lists[frame_index]);
	d3d12_command_list_execute(&isc->direct_queue, &isc->direct_queue.command_lists[frame_index]);

	d3d12_fence_sync(&isc->direct_queue.fence);
	d3d12_fence_sync(&isc->copy_queue.fence);

	return 0;
}

void d3d12_set_uniform_constants(renderer_s* renderer, ui32 slot, ui32 offset, void* data, ui32 size) {
	d3d12_swapchain* isc = (d3d12_swapchain*)renderer->swapchain.internal;

	i32 frame_index = renderer->frame_index;

	isc->direct_queue.command_lists[frame_index].list->SetGraphicsRoot32BitConstants(slot, size, data, offset);

	return;
}

void d3d12_set_uniform_buffer(renderer_s* renderer, ui32 slot, renderer_buffer* buffer) {
	d3d12_swapchain* isc = (d3d12_swapchain*)renderer->swapchain.internal;
	d3d12_constant_buffer* icb = (d3d12_constant_buffer*)buffer->internal;

	i32 frame_index = renderer->frame_index;

	isc->direct_queue.command_lists[frame_index].list->SetGraphicsRootConstantBufferView(slot, icb->cbv.BufferLocation);

	return;
}

//TODO: I do not need this function anymore.
void d3d12_set_texture2d(renderer_s* renderer, ui32 texture_slot, ui32 sampler_slot, texture2d* tx) {
	(void*)tx;
	d3d12_swapchain* isc = (d3d12_swapchain*)renderer->swapchain.internal;

	d3d12_memory* internal_heap = (d3d12_memory*)renderer->memory.internal;

	ID3D12DescriptorHeap* descriptor_heaps[] = {
		internal_heap->cb_heap.heap,
		internal_heap->sampler_heap.heap
	};

	i32 frame_index = renderer->frame_index;

	isc->direct_queue.command_lists[frame_index].list->SetDescriptorHeaps(2, descriptor_heaps);
	isc->direct_queue.command_lists[frame_index].list->SetGraphicsRootDescriptorTable(texture_slot, internal_heap->cb_heap.first_gpu_descriptor);
	isc->direct_queue.command_lists[frame_index].list->SetGraphicsRootDescriptorTable(sampler_slot, internal_heap->sampler_heap.first_gpu_descriptor);

	return;
}

void d3d12_clear_screen(renderer_s* renderer, vec4f rgba) {
	f32 colour[4] = { rgba.x, rgba.y, rgba.z, rgba.w };
	d3d12_swapchain* isc = (d3d12_swapchain*)renderer->swapchain.internal;

	i32 frame_index = renderer->frame_index;
	isc->direct_queue.command_lists[frame_index].list->ClearRenderTargetView(isc->framebuffer[frame_index].handle, colour, 0, NULL);
	
	return;
}

//TODO: REMOVEEEEE.
void d3d12_renderer_flush_gpu(renderer_s* renderer) {
	d3d12_swapchain* isc = (d3d12_swapchain*)renderer->swapchain.internal;

	d3d12_command_queue_flush(&isc->direct_queue);
	d3d12_command_queue_flush(&isc->copy_queue);

	return;
}

