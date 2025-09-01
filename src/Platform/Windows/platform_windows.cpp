#include <Core/defines.h>

#include <Core/logger.h>
#include <Core/events.h>
#include <Core/input.h> 
#include <Core/engine.h> 

#include <Platform/platform.h>
#include <Platform/platform_utils.h>
#include <Platform/console_utils.h>

#define WINDOWS_WINDOW_MINIMIZED 1
#define WINDOWS_WINDOW_MAXIMIZED 2 
#define WINDOWS_WINDOW_RESIZED 0 

static b8 is_initialized = FALSE;
static WORD console_colorway = CONSOLE_COLOR_DARK_WHITE; 

typedef struct platform_windows {
	WNDCLASS window_class;
	HINSTANCE instance;
	HWND handle;
} platform_windows;

static platform_s* global_ptr;

LRESULT process_events(HWND hwnd, UINT msg, WPARAM w_param, LPARAM l_param) {
	switch(msg) {
		case WM_ACTIVATEAPP:
			return 1;
		case WM_SYSKEYDOWN:
		case WM_KEYDOWN: {
			switch(w_param) {
				case VK_SHIFT: {
					b8 is_left_shift = (GetKeyState(VK_LSHIFT) < 0);

					if(is_left_shift) key_update(CV_L_SHIFT, 1);
					else key_update(CV_R_SHIFT, 1);

					break;
				}
				case VK_CONTROL: {
					b8 is_left_ctrl = (GetKeyState(VK_LCONTROL) < 0);

					if(is_left_ctrl) key_update(CV_L_CTRL, 1);
					else key_update(CV_R_CTRL, 1);

					break;
				}
				case VK_MENU: {
					b8 is_left_alt = (GetKeyState(VK_LMENU) < 0);

					if(is_left_alt) key_update(CV_L_ALT, 1);
					else key_update(CV_R_ALT, 1);

					break;
			         }
			}

			CV_KEYCODE keycode = platform_translate_keycode((ui8)w_param); 	
			key_update(keycode, 1);
			
			if(cv_key_down(CV_ALT) && cv_key_down(CV_F4)) {
				event_data data = {};
				event_publish(CV_EVENT_WINDOW_CLOSE, data);					
			}

			if(cv_key_down(CV_ALT) && cv_key_down(CV_RETURN)) {
				b8 is_fullscreen = (engine_is_fullscreen() == TRUE) ? FALSE : TRUE;
				platform_set_fullscreen(is_fullscreen);
			}

			return 1;
		}

		case WM_LBUTTONUP: {
			mouse_button_update(CV_LBUTTON, 0);	
			return 1;
		}
		case WM_RBUTTONUP: {
			mouse_button_update(CV_RBUTTON, 0);	
			return 1;
	        }
		case WM_MBUTTONUP: {
			mouse_button_update(CV_MBUTTON, 0);	
			return 1;
	        }
		case WM_LBUTTONDOWN:
		case WM_RBUTTONDOWN: {
			CV_MOUSECODE mousecode = platform_translate_mousecode((ui8)w_param); 	
			mouse_button_update(mousecode, 1);	

			return 1;
	        }
		case WM_MBUTTONDOWN: {
			CV_MOUSECODE mousecode = CV_MBUTTON; 	
			mouse_button_update(mousecode, 1);	

			return 1;
	        }

		case WM_SYSKEYUP:
		case WM_SYSCHAR:
		case WM_KEYUP: {
		       switch(w_param) {
				case VK_SHIFT: {
					b8 is_left_shift = (GetKeyState(VK_LSHIFT) >= 0);

					if(is_left_shift == TRUE) key_update(CV_L_SHIFT, 0);
					else key_update(CV_R_SHIFT, 0);

					break;
				}
				case VK_CONTROL: {
					b8 is_left_ctrl = (GetKeyState(VK_LCONTROL) >= 0);

					if(is_left_ctrl) key_update(CV_L_CTRL, 0);
					else key_update(CV_R_CTRL, 0);

					break;
				}
				case VK_MENU: {
					b8 is_left_alt = (GetKeyState(VK_LMENU) >= 0);

					if(is_left_alt) key_update(CV_L_ALT, 0);
					else key_update(CV_R_ALT, 0);

					break;
				}
			}

			CV_KEYCODE keycode = platform_translate_keycode((ui8)w_param); 	
			key_update(keycode, 0);	

			return 1;
		}

		case WM_MOUSEMOVE: {
			i32 x = (i32)(l_param & 0xffff); 
			i32 y = (i32)((l_param >> 16) & 0xffff); 

			mouse_pos_update(x, y);
			return 1;
	        }
		case WM_MOUSEWHEEL: {
			i32 delta = (i32)GET_WHEEL_DELTA_WPARAM(w_param);
			delta = delta > 0 ? 1 : -1;

			mouse_delta_update((i8)delta);

			return 1;
		}
		case WM_ENTERSIZEMOVE:
		case WM_CAPTURECHANGED:
		case WM_WINDOWPOSCHANGED:
		case WM_EXITSIZEMOVE: {
			if(w_param == WINDOWS_WINDOW_MINIMIZED) {
				event_data data = {0};
				event_publish(CV_EVENT_WINDOW_MINIMIZE, data);					

				return 1;
			}
			
			if(w_param == WINDOWS_WINDOW_MAXIMIZED || w_param == WINDOWS_WINDOW_RESIZED) {
				RECT window_rect;	
				
				GetWindowRect(hwnd, &window_rect);

				event_data data = {0};

				data.i32[0] = window_rect.right - window_rect.left;
				data.i32[1] = window_rect.bottom - window_rect.top;
			
				//NOTE: If width and height are the same, no need to resize window.	
				if((ui32)data.i32[0] == global_ptr->config->width && (ui32)data.i32[1] == global_ptr->config->height)
					return 1;

				LOG_INFO("Resize called, with parameters width(%d), height(%d)", data.i32[0], data.i32[1]);

				event_publish(CV_EVENT_WINDOW_RESIZE, data);

				return 1;
			}

			return 1;
	        }
		case WM_ERASEBKGND: {
			break;
	        }
		case WM_CLOSE: {
			event_data data = {};

			event_publish(CV_EVENT_WINDOW_CLOSE, data);		

			return 0;
	        }
			        
		case WM_DESTROY:
			PostQuitMessage(0);
			return 0;
	}

	return DefWindowProc(hwnd, msg, w_param, l_param);	
}

b8 platform_window_init(platform_s* platform_ptr, platform_configuration* config) {
	if(is_initialized == TRUE) {
		LOG_ERROR("Platform already initialized!");
		return FALSE;
	}

	CV_ASSERT(config->title != NULL, "Title for the window is not set!");	
	CV_ASSERT(config->width != 0, "Window width is not set correctly!");	
	CV_ASSERT(config->height != 0, "Window height is not set correctly!");	

	platform_ptr->internal = platform_allocate(sizeof(platform_windows), FALSE);

	if(platform_ptr->internal == NULL) {
		LOG_ERROR("Windows: Could not allocate platform!");
		return FALSE;
	}

	global_ptr = platform_ptr;
	platform_ptr->config = config;	

	platform_windows* ptr = (platform_windows*)platform_ptr->internal;

	HANDLE console_handle = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_SCREEN_BUFFER_INFO buffer_info;
	
	SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

	//Get console original color to change it back
	if(GetConsoleScreenBufferInfo(console_handle, &buffer_info))
		console_colorway = buffer_info.wAttributes;

	SetConsoleTextAttribute(console_handle, CONSOLE_COLOR_DARK_WHITE);

	ptr->instance = GetModuleHandle(NULL);

	if(!ptr->instance) {
		LOG_ERROR("Windows could not register window class!");
		return FALSE;
	}

	ptr->window_class.style = CS_HREDRAW | CS_VREDRAW;
	ptr->window_class.lpfnWndProc = process_events;
	ptr->window_class.cbClsExtra = 0;
	ptr->window_class.cbWndExtra = 0;
	ptr->window_class.hInstance = ptr->instance;
	ptr->window_class.hIcon = 0;
	ptr->window_class.hCursor = 0;
	ptr->window_class.hbrBackground = 0;
	ptr->window_class.lpszMenuName = 0;
	ptr->window_class.lpszClassName = "WinWindow";

	if(!RegisterClass(&ptr->window_class)) { 
		LOG_ERROR("Windows could not register window class!");
		return FALSE;
	}

	DWORD window_style;
	DWORD ex_style;

	if (platform_ptr->config->set_fullscreen == TRUE) {
		window_style = WS_POPUP | WS_VISIBLE;
		ex_style = WS_EX_APPWINDOW;
	} else {
		window_style = WS_OVERLAPPEDWINDOW | WS_VISIBLE;
		ex_style = WS_EX_OVERLAPPEDWINDOW | WS_EX_APPWINDOW;
	}

	ptr->handle = CreateWindowExA(
			 ex_style, 
			 ptr->window_class.lpszClassName, 
			 platform_ptr->config->title, 
			 window_style, 
			 platform_ptr->config->x, platform_ptr->config->y, platform_ptr->config->width, platform_ptr->config->height, 
			 NULL, NULL, ptr->instance, NULL);

	if(!ptr->handle) {
		LOG_ERROR("Windows could not create a window!");
		return FALSE;
	}

	//NOTE: Set fullscreen if configed.
	if(platform_ptr->config->set_fullscreen == TRUE) {
		HMONITOR monitor = MonitorFromWindow(ptr->handle, MONITOR_DEFAULTTOPRIMARY);

		MONITORINFO monitor_info{};
		monitor_info.cbSize = sizeof(monitor_info);

		event_data data = {0};
		data.i8[0] = TRUE;
		event_publish(CV_EVENT_WINDOW_FULLSCREEN, data);


		if (GetMonitorInfoW(monitor, &monitor_info)) {
			i32 width = monitor_info.rcMonitor.right - monitor_info.rcMonitor.left;
			i32 height = monitor_info.rcMonitor.bottom - monitor_info.rcMonitor.top;
			i32 left = monitor_info.rcMonitor.left;
			i32 top= monitor_info.rcMonitor.top;

			SetWindowPos(ptr->handle, HWND_TOPMOST, 
					left,	
					top,	
					width,
					height,
					SWP_NOZORDER | SWP_FRAMECHANGED); 
		}
	}

	is_initialized = TRUE;

	LOG_NOTICE("Platform window initialization...");

	return TRUE;
}

void platform_window_shutdown(platform_s* ptr) {
	HANDLE console_handle = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleTextAttribute(console_handle, console_colorway);

	LOG_NOTICE("Platform window shutdown...");

	ptr = NULL;
	global_ptr = NULL;

	return;
}

void platform_handle_events(void) {
	MSG msg = {0};

	while(PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE)) {
		TranslateMessage(&msg);
		DispatchMessageA(&msg);	
	}

	return;
}

window_handle platform_get_handle(void) { 
	platform_windows* internal = (platform_windows*)global_ptr->internal;

	return internal->handle;
}

void platform_set_fullscreen(b8 enable) {
	HWND window = GetActiveWindow();

	DWORD style = WS_OVERLAPPEDWINDOW | WS_VISIBLE;
	DWORD ex_style = WS_EX_OVERLAPPEDWINDOW | WS_EX_APPWINDOW;
	
	if (enable == TRUE) {
        	style = WS_POPUP | WS_VISIBLE;
        	ex_style = WS_EX_APPWINDOW;
        }

	SetWindowLongW(window, GWL_STYLE, style);
        SetWindowLongW(window, GWL_EXSTYLE, ex_style);

	event_data data = {0};
	data.i8[0] = enable;
	event_publish(CV_EVENT_WINDOW_FULLSCREEN, data);

	if (enable == TRUE) {
		HMONITOR monitor = MonitorFromWindow(window, MONITOR_DEFAULTTOPRIMARY);

		MONITORINFO monitor_info{};
		monitor_info.cbSize = sizeof(monitor_info);

		if (GetMonitorInfoW(monitor, &monitor_info)) {
			i32 width = monitor_info.rcMonitor.right - monitor_info.rcMonitor.left;
			i32 height = monitor_info.rcMonitor.bottom - monitor_info.rcMonitor.top;

			SetWindowPos(window, HWND_TOPMOST, 
					monitor_info.rcMonitor.left, 
					monitor_info.rcMonitor.top, 
					width,
					height, 
					SWP_NOZORDER | SWP_FRAMECHANGED); 
		}
	}
	else {
		SetWindowPos(window, NULL, 0, 0, 0, 0, 
			     SWP_FRAMECHANGED | SWP_NOZORDER | SWP_NOMOVE | SWP_NOSIZE);

		ShowWindow(window, SW_MAXIMIZE);  
	}

	return;
}

ui32 platform_window_get_width(void) { return global_ptr->config->width; }
ui32 platform_window_get_height(void) { return global_ptr->config->height; }
