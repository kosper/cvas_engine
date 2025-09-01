#include <D3D12/d3d12_device.h>

#include <Core/logger.h>
#include <Core/cv_string.h>

b8 d3d12_debug_init(renderer_debug* debug) {
	#ifdef CV_DEBUG
	debug->internal = platform_allocate(sizeof(d3d12_debug), TRUE);

	if(debug->internal == NULL) {
		LOG_ERROR("D3D12: Could not allocate memory for debug.");	
		return FALSE;
	}

	d3d12_debug* idebug = (d3d12_debug*)debug->internal;	

	if(D3D12GetDebugInterface(__uuidof(ID3D12Debug1), (void**)&idebug->debug_controller) != S_OK)
		return FALSE;

	idebug->debug_controller->EnableDebugLayer();

	if(DXGIGetDebugInterface1(NULL, __uuidof(IDXGIDebug), (void**)&idebug->dxgi_debug) != S_OK)
		return FALSE;

	LOG_NOTICE("D3D12: Debug Initialized!");

	#else

	(void)debug;

	#endif

	return TRUE;
}

void d3d12_debug_shutdown(renderer_debug* debug) {
	#ifdef CV_DEBUG

	d3d12_debug* idebug = (d3d12_debug*)debug->internal;	

	if(idebug != NULL) {
		//NOTE: Print debug information in case we terminate early for some reason. 
		debug->print(debug);

		if(idebug->info_queue != NULL) {
			idebug->info_queue->ClearStoredMessages();
			idebug->info_queue->Release();
		}

		if(idebug->debug_controller != NULL) {
			idebug->debug_controller->Release();	

			if(idebug->dxgi_debug->ReportLiveObjects(DXGI_DEBUG_ALL, DXGI_DEBUG_RLO_FLAGS(DXGI_DEBUG_RLO_SUMMARY | DXGI_DEBUG_RLO_IGNORE_INTERNAL)) != S_OK)
				return;
		}

		if(idebug->dxgi_debug != NULL)
			idebug->dxgi_debug->Release();

		platform_free(idebug, sizeof(d3d12_debug), TRUE);
	}

	LOG_NOTICE("D3D12: Debug Shutdown.");

	#else

	(void)debug;

	#endif

	return;
}

b8 d3d12_info_queue_init(renderer_device* device, renderer_debug* debug) {
	#ifdef CV_DEBUG

	d3d12_debug* idebug = (d3d12_debug*)debug->internal;	
	d3d12_device* idevice = (d3d12_device*)device->internal;	

	if(idevice->device->QueryInterface(__uuidof(ID3D12InfoQueue), (void**)&idebug->info_queue) != S_OK) {
		LOG_ERROR("D3D12: Query Interface Count Not Be Created");
		return FALSE;
	}

	D3D12_MESSAGE_ID hide[] = {
		D3D12_MESSAGE_ID_MAP_INVALID_NULLRANGE,
		D3D12_MESSAGE_ID_UNMAP_INVALID_NULLRANGE
	};

	D3D12_INFO_QUEUE_FILTER filter = {};

	filter.DenyList.NumIDs = _countof(hide);
	filter.DenyList.pIDList = hide;
	idebug->info_queue->AddStorageFilterEntries(&filter);

	#else

	(void)device;
	(void)debug;

	#endif

	return TRUE;
}

void d3d12_info_queue_print(renderer_debug* debug) {
	#ifdef CV_DEBUG

	d3d12_debug* idebug= (d3d12_debug*)debug->internal;	

	//NOTE: If debug is not initialized for some reason.
	if(idebug->info_queue == NULL)
		return;

	ui64 message_count = idebug->info_queue->GetNumStoredMessages();

	for(ui64 i = 0; i < message_count; ++i) {
		//NOTE: Its safe to use SIZE_T as d3d12 exists only on windows systems.
		SIZE_T message_length = 0;
		idebug->info_queue->GetMessage(i, NULL, &message_length);	

		if(message_length >= 1024) {
			LOG_WARNING("D3D12: Message too long to print.");
			return;
		}

		D3D12_MESSAGE message[D3D12_DEBUG_LAYER_MESSAGE_SIZE];
		memory_zero(message, D3D12_DEBUG_LAYER_MESSAGE_SIZE);

		if(message != NULL) {
			idebug->info_queue->GetMessage(i, message, &message_length);
			LOG_DEBUG("D3D12 Debug Layer: %s", message->pDescription);
		}
	}

	#else

	(void)debug;

	#endif

	return;
}

b8 d3d12_device_init(renderer_device* device) {
	device->internal = platform_allocate(sizeof(d3d12_device), TRUE);

	if(device->internal == NULL) {
		LOG_ERROR("D3D12: Could not allocate memory for device.");	
		return FALSE;
	}

	d3d12_device* idevice = (d3d12_device*)device->internal;

	if(CreateDXGIFactory(__uuidof(IDXGIFactory7), (void**)&idevice->factory) !=S_OK) {
		LOG_ERROR("D3D12: Could Not Create Factory.");
		return FALSE;
	}

	IDXGIAdapter1* adapter;
	b8 hardware_adapter_found = FALSE;
	DXGI_ADAPTER_DESC1 adapter_desc;

	for(int i = 0; idevice->factory->EnumAdapters1(i, &adapter) != DXGI_ERROR_NOT_FOUND; i++) {
		adapter->GetDesc1(&adapter_desc);

		if (adapter_desc.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) continue;

		hardware_adapter_found = TRUE;
		device->cpu_renderer = FALSE;

		break;
	}

	//NOTE: If hardware adapter not found, use warp software adapter.
	if(hardware_adapter_found == FALSE) {
		idevice->factory->EnumWarpAdapter(__uuidof(IDXGIAdapter1), (void**)&adapter);
		adapter->GetDesc1(&adapter_desc);

		device->cpu_renderer = TRUE;
	}

	LOG_INFO("Video Dard Decription: %ls", adapter_desc.Description);
	LOG_INFO("Video Card Vendor ID: %d", (i32)adapter_desc.VendorId);
	LOG_INFO("Video Card Device ID: %d", (i32)adapter_desc.DeviceId);
	LOG_INFO("Video Card SubSystem ID: %d", (i32)adapter_desc.SubSysId);
	LOG_INFO("Video Card Revision: %d", (i32)adapter_desc.Revision);
	LOG_INFO("Video Card Video Memory: %.1f Gigabytes", ((f64)adapter_desc.DedicatedVideoMemory/1000000000));
	LOG_INFO("System Memory: %.1f Gigabytes", ((f64)adapter_desc.DedicatedSystemMemory/1000000000));
	LOG_INFO("Shared System Memory: %.1f Gigabytes", ((f64)adapter_desc.SharedSystemMemory/1000000000));
	LOG_INFO("Adapter ID: %lld", adapter_desc.AdapterLuid);

	if(D3D12CreateDevice(adapter, D3D_FEATURE_LEVEL_11_0, __uuidof(ID3D12Device6), (void**)&idevice->device)) {
		LOG_ERROR("D3D12: Could Not Create Device.");
		return FALSE;
	}

	adapter->Release();

	if(idevice->device->CheckFeatureSupport(D3D12_FEATURE_D3D12_OPTIONS, &idevice->options, sizeof(idevice->options)) != S_OK) {
		LOG_WARNING("D3D12: Could Not Check Feature Support, Continuing Without Checking.");
	}

	LOG_NOTICE("D3D12 Device Initialized!");

	return TRUE;
}

void d3d12_device_shutdown(renderer_device* device) {
	d3d12_device* idevice = (d3d12_device*)device->internal;

	if(device->internal != NULL) {
		if(idevice->device != NULL)
			idevice->device->Release();

		if(idevice->factory != NULL)
			idevice->factory->Release();

		platform_free(idevice, sizeof(d3d12_device), TRUE);
	}

	LOG_NOTICE("D3D12: Device Shutdown.");

	return;
}
