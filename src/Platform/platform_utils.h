#ifndef PLATFORM_UTILS_H
#define PLATFORM_UTILS_H

#include <Core/defines.h>

#ifdef CV_DEBUG

typedef struct allocation_metrics {
	i32 total_allocated;
	i32 total_deallocated;

	i32 total_allocation_count;
	i32 total_deallocation_count;
} allocation_metrics;

static allocation_metrics memory_metrics;

#endif

CVAS_API void allocation_metrics_init(void);
void allocation_metrics_print(void);

/*
 * NOTE: Count allocation flag is used when we do not want the allocation
 * to be added to the total bytes allocated. This happens, for instance, 
 * when we don't deallocate specific bytes. E.g the platform window struct
 * is not deallocated as it's lifespan is until the engine gets destroyed, so
 * the memory will be freed by the operating system.
 */
CVAS_API void* platform_allocate(ui32 size, b8 count_allocation);
CVAS_API void* platform_reallocate(void* ptr, ui32 previous_size, ui32 size, b8 count_reallocation);
CVAS_API void platform_free(void* ptr, ui32 size, b8 count_allocation);

typedef struct platform_date {
	ui32 year;
	ui32 month;
	ui32 day;
	ui32 hour;
	ui32 minute;
	ui32 second;
	ui32 millisecond;
} platform_date;

void platform_system_time(platform_date* date);
void platform_local_time(platform_date* date);

i64 platform_time_update_frequency(void);
i64 platform_time(void);

void platform_sleep(i32 ms);

/*NOTE: File IO
 * Maybe in the future im going to have a proper file API that 
 * holds the file handle in a struct and provide different functions.
 * For the time being, writing contents and reading is all i need.
 * */

//TODO: If the file is too big, handle in chunks.
#ifdef CV_WINDOWS
	typedef HANDLE file_handle;
#else
	#error "Platform file IO is not yet implemented."
#endif

typedef struct platform_file {
	file_handle file;
	const char* filepath;
}plarform_file;

typedef enum CV_FILE_ACCESS {
	CV_FILE_READ = 0x00,
	CV_FILE_WRITE = 0x01,
	CV_FILE_READWRITE = 0x02
} CV_FILE_ACCESS;

b8 platform_file_init(platform_file* fpt, const char* filepath, enum CV_FILE_ACCESS access, b8 append, b8 clear_before_writting);
void platform_file_shutdown(platform_file* fpt); 

b8 platform_file_read_all(platform_file* fpt, i8* dest);
b8 platform_file_read(platform_file* fpt, i8* dest, i32 size);
b8 platform_file_write(platform_file* fpt, i8* src, i32 size);
i32 platform_file_size(platform_file* fpt);

#endif
