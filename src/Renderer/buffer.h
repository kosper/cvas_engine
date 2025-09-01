#ifndef BUFFER_H
#define BUFFER_H

#include <Core/events.h>
#include <Core/defines.h>

struct renderer_device;

/*
 * TODO: Make constant buffers as any other buffers. Meaning multiple sub-resources
 * can be uploaded. Right now constant buffers support only one resource per buffer.
 */

/*
 * NOTE: This is an abstraction of different kind of buffers that we can
 * have in our application(VB, IB, UB etc.). TBH i don't like this 
 * design because there exist unused variables and methods depending on
 * the use of the buffer. For instance, an index buffer does not support stride
 * nor uploading data to the cpu.
 *
 * In the future maybe i will have different structs for different buffers,
 * but for the time being, this abstraction is sufficient enough for our purposes.
 */

/*
 * Param(size): The total capacity of the buffer in bytes.
 * Param(count): The number of objects inside the buffer.
 * Param(offset): The number of bytes already allocated inside the buffer(for now buffers are allocating linearly).
 * Param(alignment/stride): Padding between objects in a buffer.
 * Param(internal): Pointer to the backend provided by the chosen API.
 */

//TODO: Add allocator instead of uploading linearly.
typedef struct renderer_buffer {
	ui32 size;
	ui32 count;
	ui32 offset; //TODO: Change to index.

	union {
		ui32 stride;
		ui32 alignment;
	};

	void* internal;

	//NOTE: Initializes the buffer, shouldn't be called directly.
	b8 (*init)(renderer_device* device, renderer_buffer* buffer);

	//NOTE: Destroy's the buffer, shouldn't be called directly
	void (*shutdown)(renderer_buffer* buffer);

	/*
	 * NOTE: Uploads data to CPU, only used in upload-constant buffers.
	 * Param(upload_buffer): Pointer to an upload buffer.
	 * Param(data): Pointer to the data that is about to be uploaded.
	 * Param(size): Size of the total data in bytes.
	 */

	//TODO: Offset.
	i32 (*upload)(renderer_buffer* upload_buffer, void* data, ui32 size);
} renderer_buffer;

typedef struct depth_buffer {
	ui32 width, height;

	void* internal;

	b8 (*init)(renderer_device* device, depth_buffer* buffer);
	void (*shutdown)(depth_buffer* buffer);
} depth_buffer;

/*
 * NOTE: Buffer Initialization.
 * Param(device): Pointer to a GPU device.
 * Param(buffer): Pointer to the upload buffer.
 * Param(size): Total capacity of the upload buffer in bytes.
 * Param(alignment/stride): Padding in the data uploaded.
 */
b8 upload_buffer_init(renderer_device* device, renderer_buffer* buffer, ui32 size, ui32 alignment);
void upload_buffer_shutdown(renderer_buffer* buffer);

b8 vertex_buffer_init(renderer_device* device, renderer_buffer* buffer, ui32 size, ui32 stride);
void vertex_buffer_shutdown(renderer_buffer* buffer);

b8 index_buffer_init(renderer_device* device, renderer_buffer* buffer, ui32 size);
void index_buffer_shutdown(renderer_buffer* buffer);

b8 constant_buffer_init(renderer_device* device, renderer_buffer* buffer, ui32 size, ui32 alignment);
void constant_buffer_shutdown(renderer_buffer* buffer);

b8 depth_buffer_init(renderer_device* device, depth_buffer* buffer, ui32 width, ui32 height);
void depth_buffer_shutdown(depth_buffer* buffer);

b8 depth_buffer_resize(ui8 type, void* listener, event_data data);

#endif
