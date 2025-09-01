#include <Platform/platform_utils.h>

#include <Core/cv_assert.h>
#include <Core/logger.h>

#ifdef CV_DEBUG

	void allocation_metrics_init(void) { 
		memory_metrics.total_allocated = 0;
		memory_metrics.total_deallocated = 0;
		memory_metrics.total_allocation_count = 0;
		memory_metrics.total_deallocation_count = 0;

		return;
	}
	
	void allocation_metrics_print(void) {
		LOG_DEBUG("Total Bytes Allocated: %d", memory_metrics.total_allocated);
		LOG_DEBUG("Total Bytes Deallocated: %d", memory_metrics.total_deallocated);
		LOG_DEBUG("Bytes Remaining: %d", (memory_metrics.total_allocated - memory_metrics.total_deallocated));
	
		LOG_DEBUG("Total Allocations: %d", memory_metrics.total_allocation_count);
		LOG_DEBUG("Total Deallocations: %d", memory_metrics.total_deallocation_count);

		memory_metrics.total_allocated = 0;
		memory_metrics.total_deallocated = 0;
		memory_metrics.total_allocation_count = 0;
		memory_metrics.total_deallocation_count = 0;

		return;
	}

#else
	void allocation_metrics_init() { return; }
	void allocation_metrics_print() { return; }
#endif


void* platform_allocate(ui32 size, b8 count_allocation) {
	#ifdef CV_DEBUG
		if(count_allocation == TRUE) {
			memory_metrics.total_allocated += size;
			++memory_metrics.total_allocation_count;
		}

	#else
		(void)count_allocation;
	#endif
	
	return HeapAlloc(GetProcessHeap(), NULL, size);
}

void platform_free(void* ptr, ui32 size, b8 count_allocation) {
	#ifdef CV_DEBUG
		if(count_allocation == TRUE) {
			memory_metrics.total_deallocated += size;
			++memory_metrics.total_deallocation_count;
		}
	#else
		(void)size;
		(void)count_allocation;
	#endif

	(void)size;

	HeapFree(GetProcessHeap(), NULL, ptr);

	return;
}

void* platform_reallocate(void* ptr, ui32 previous_size, ui32 size, b8 count_allocation) {
	#ifdef CV_DEBUG
		if(count_allocation == TRUE) {
			memory_metrics.total_allocated += (size - previous_size);
		}
	#else
		(void)previous_size;
		(void)size;
		(void)count_allocation;
	#endif
	
	return HeapReAlloc(GetProcessHeap(), NULL, ptr, size);
}

i64 platform_time_update_frequency(void) {
	LARGE_INTEGER result;
	QueryPerformanceFrequency(&result);

	return result.QuadPart;
}

i64 platform_time(void) {
	LARGE_INTEGER result;
	QueryPerformanceCounter(&result);

	return result.QuadPart;

}

void platform_system_time(platform_date* date) {
	SYSTEMTIME system_time;
	
	GetSystemTime(&system_time);

	date->year = system_time.wYear;
	date->month = system_time.wMonth;
	date->day = system_time.wDay;
	date->hour = system_time.wHour;
	date->minute = system_time.wMinute;
	date->second = system_time.wSecond;
	date->millisecond = system_time.wMilliseconds;

	return;
}

void platform_local_time(platform_date* date) {
	SYSTEMTIME system_time;
	
	GetLocalTime(&system_time);

	date->year = system_time.wYear;
	date->month = system_time.wMonth;
	date->day = system_time.wDay;
	date->hour = system_time.wHour;
	date->minute = system_time.wMinute;
	date->second = system_time.wSecond;
	date->millisecond = system_time.wMilliseconds;

	return;
}

void platform_sleep(i32 ms) {
	if(ms > 0) Sleep(ms);

	return;
}

//NOTE: FILE IO
b8 platform_file_init(platform_file* fpt, const char* filepath, enum CV_FILE_ACCESS access, b8 append, b8 clear_before_writting) {
	i32 access_style;
	i32 share_style;

	switch(access) {
		case CV_FILE_READ:
			access_style = GENERIC_READ;
			share_style = FILE_SHARE_READ;
			break;
		case CV_FILE_WRITE:
			access_style = GENERIC_WRITE;
			share_style = FILE_SHARE_WRITE;

			break;
		case CV_FILE_READWRITE:
			access_style = GENERIC_WRITE | GENERIC_READ;
			share_style = FILE_SHARE_WRITE | FILE_SHARE_READ;

			break;
		default:
			LOG_ERROR("Access flag for %s does not exist.", filepath);
			return FALSE;
	};

	fpt->filepath = filepath;
	fpt->file = CreateFileA((LPCSTR)filepath, access_style, share_style, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);	

	if(clear_before_writting == TRUE) {
		SetFilePointer(fpt->file, 0, 0, FILE_BEGIN);
		SetEndOfFile(fpt->file);

	}

	if(append == TRUE)
		SetFilePointer(fpt->file, 0, 0, FILE_END);

	if(fpt->file == INVALID_HANDLE_VALUE) {
		LOG_ERROR("Windows: Invalid Handle Value for %s", filepath);
		return FALSE;
	}

	return TRUE;
}

void platform_file_shutdown(platform_file* fpt) {
	CV_ASSERT(fpt->file != NULL, "File was never initialized.");
	
	fpt->filepath = NULL;
	CloseHandle(fpt->file);

	return;
}

b8 platform_file_read_all(platform_file* fpt, i8* dest) {
	i32 size = platform_file_size(fpt);

	return platform_file_read(fpt, dest, size);
}

b8 platform_file_read(platform_file* fpt, i8* dest, i32 size) {
	CV_ASSERT(dest != NULL, "Destination Buffer Is NULL!");
	CV_ASSERT(fpt->file != NULL, "File is not initialized!");

	OVERLAPPED ol = {};
	BOOL result = ReadFileEx(fpt->file, dest, size, &ol, NULL);

	if(result == FALSE) {
		LOG_ERROR("Windows: Could Not Read File %s", fpt->filepath);
		return FALSE;
	}
	return TRUE;
}

b8 platform_file_write(platform_file* fpt, i8* src, i32 size) {
	CV_ASSERT(src != NULL, "Destination Buffer Is NULL!");
	CV_ASSERT(size > 0, "Size Cannot Be Less Or Equal To Zero!");
	CV_ASSERT(fpt->file != NULL, "File is not initialized!");

	DWORD bytes_written = 0;
	BOOL result = WriteFile(fpt->file, src, size, &bytes_written, NULL);

	if(result == FALSE) {
		LOG_ERROR("Windows: Could Not Write To File %s", fpt->filepath);

		return FALSE;
	}

	return TRUE;
}

i32 platform_file_size(platform_file* fpt) {
	i32 file_size = GetFileSize(fpt->file, NULL);
	return file_size;
}
