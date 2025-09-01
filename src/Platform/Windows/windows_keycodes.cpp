#include <Platform/platform_keycodes.h>
#include <Winuser.h>

#include <Core/logger.h> 
#include <Core/cv_assert.h> 
#include <Core/cv_string.h>

CV_KEYCODE platform_translate_keycode(ui8 keycode) {
	CV_ASSERT(platform_keycodes[keycode] != CV_KEY_INVALID, "An Invalid Key Was Pressed");

	return platform_keycodes[keycode];
}

CV_MOUSECODE platform_translate_mousecode(ui8 mousecode) {
	CV_ASSERT(platform_mousecodes[mousecode] != CV_MOUSE_BUTTON_INVALID, "An Invalid Mouse Button Was Pressed");
	
	return platform_mousecodes[mousecode];
}

void platform_input_init(void) {
	memory_set(platform_keycodes, (ui8)CV_KEY_INVALID, CV_MAX_KEY);
	memory_set(platform_mousecodes, (ui8)CV_MOUSE_BUTTON_INVALID, CV_MAX_MOUSE_BUTTON);

	platform_mousecodes[VK_LBUTTON] = CV_LBUTTON;
	platform_mousecodes[VK_RBUTTON] = CV_RBUTTON;
	platform_mousecodes[VK_MBUTTON] = CV_MBUTTON;

	platform_keycodes[VK_CANCEL] = CV_CANCEL;
	platform_keycodes[VK_BACK] = CV_BACK;
	platform_keycodes[VK_TAB] = CV_TAB;
	platform_keycodes[VK_CLEAR] = CV_CLEAR;
	platform_keycodes[VK_RETURN] = CV_RETURN;
	platform_keycodes[VK_SHIFT] = CV_SHIFT;
	platform_keycodes[VK_CONTROL] = CV_CTRL;
	platform_keycodes[VK_MENU] = CV_ALT;
	platform_keycodes[VK_PAUSE] = CV_PAUSE;
	platform_keycodes[VK_CAPITAL] = CV_CAPS;
	platform_keycodes[VK_ESCAPE] = CV_ESC;
	platform_keycodes[VK_SPACE] = CV_SPACE;
	platform_keycodes[VK_PRIOR] = CV_PAGEUP;
	platform_keycodes[VK_NEXT] = CV_PAGEDOWN;
	platform_keycodes[VK_END] = CV_END;
	platform_keycodes[VK_HOME] = CV_HOME;
	platform_keycodes[VK_LEFT] = CV_LEFT;
	platform_keycodes[VK_UP] = CV_UP;
	platform_keycodes[VK_RIGHT] = CV_RIGHT;
	platform_keycodes[VK_DOWN] = CV_DOWN;
	platform_keycodes[VK_SELECT] = CV_SELECT;
	platform_keycodes[VK_PRINT] = CV_PRINT;
	platform_keycodes[VK_EXECUTE] = CV_EXE;
	platform_keycodes[VK_SNAPSHOT] = CV_PRNTSCR;
	platform_keycodes[VK_INSERT] = CV_INS;
	platform_keycodes[VK_DELETE] = CV_DEL;
	platform_keycodes[0x30] = CV_0;
	platform_keycodes[0x31] = CV_1;
	platform_keycodes[0x32] = CV_2;
	platform_keycodes[0x33] = CV_3;
	platform_keycodes[0x34] = CV_4;
	platform_keycodes[0x35] = CV_5;
	platform_keycodes[0x36] = CV_6;
	platform_keycodes[0x37] = CV_7;
	platform_keycodes[0x38] = CV_8;
	platform_keycodes[0x39] = CV_9;
	platform_keycodes[0x41] = CV_A;
	platform_keycodes[0x42] = CV_B;
	platform_keycodes[0x43] = CV_C;
	platform_keycodes[0x44] = CV_D;
	platform_keycodes[0x45] = CV_E;
	platform_keycodes[0x46] = CV_F;
	platform_keycodes[0x47] = CV_G;
	platform_keycodes[0x48] = CV_H;
	platform_keycodes[0x49] = CV_I;
	platform_keycodes[0x4A] = CV_J;
	platform_keycodes[0x4B] = CV_K;
	platform_keycodes[0x4C] = CV_L;
	platform_keycodes[0x4D] = CV_M;
	platform_keycodes[0x4E] = CV_N;
	platform_keycodes[0x4F] = CV_O;
	platform_keycodes[0x50] = CV_P;
	platform_keycodes[0x51] = CV_Q;
	platform_keycodes[0x52] = CV_R;
	platform_keycodes[0x53] = CV_S;
	platform_keycodes[0x54] = CV_T;
	platform_keycodes[0x55] = CV_U;
	platform_keycodes[0x56] = CV_V;
	platform_keycodes[0x57] = CV_W;
	platform_keycodes[0x58] = CV_X;
	platform_keycodes[0x59] = CV_Y;
	platform_keycodes[0x5A] = CV_Z;
	platform_keycodes[VK_SLEEP] = CV_SLEEP;
	platform_keycodes[VK_NUMPAD1] = CV_NPAD1;
	platform_keycodes[VK_NUMPAD2] = CV_NPAD2;
	platform_keycodes[VK_NUMPAD3] = CV_NPAD3;
	platform_keycodes[VK_NUMPAD4] = CV_NPAD4;
	platform_keycodes[VK_NUMPAD5] = CV_NPAD5;
	platform_keycodes[VK_NUMPAD6] = CV_NPAD6;
	platform_keycodes[VK_NUMPAD7] = CV_NPAD7;
	platform_keycodes[VK_NUMPAD8] = CV_NPAD8;
	platform_keycodes[VK_NUMPAD9] = CV_NPAD9;
	platform_keycodes[VK_MULTIPLY] = CV_MULT;
	platform_keycodes[VK_ADD] = CV_ADD;
	platform_keycodes[VK_SEPARATOR] = CV_SEPERATOR;
	platform_keycodes[VK_SUBTRACT] = CV_SUB;
	platform_keycodes[VK_DECIMAL] = CV_DECIMAL;
	platform_keycodes[VK_F1] = CV_F1;
	platform_keycodes[VK_F2] = CV_F2;
	platform_keycodes[VK_F3] = CV_F3;
	platform_keycodes[VK_F4] = CV_F4;
	platform_keycodes[VK_F5] = CV_F5;
	platform_keycodes[VK_F6] = CV_F6;
	platform_keycodes[VK_F7] = CV_F7;
	platform_keycodes[VK_F8] = CV_F8;
	platform_keycodes[VK_F9] = CV_F9;
	platform_keycodes[VK_F10] = CV_F10;
	platform_keycodes[VK_F11] = CV_F11;
	platform_keycodes[VK_F12] = CV_F12;
	platform_keycodes[VK_F13] = CV_F13;
	platform_keycodes[VK_F14] = CV_F14;
	platform_keycodes[VK_F15] = CV_F15;
	platform_keycodes[VK_F16] = CV_F16;
	platform_keycodes[VK_F17] = CV_F17;
	platform_keycodes[VK_F18] = CV_F18;
	platform_keycodes[VK_F19] = CV_F19;
	platform_keycodes[VK_F20] = CV_F20;
	platform_keycodes[VK_F21] = CV_F21;
	platform_keycodes[VK_F22] = CV_F22;
	platform_keycodes[VK_F23] = CV_F23;
	platform_keycodes[VK_F24] = CV_F24;
	platform_keycodes[VK_NUMLOCK] = CV_NUMLOCK;
	platform_keycodes[VK_SCROLL] = CV_SCROLL;
	platform_keycodes[VK_LSHIFT] = CV_L_SHIFT;
	platform_keycodes[VK_RSHIFT] = CV_R_SHIFT;
	platform_keycodes[VK_LCONTROL] = CV_L_CTRL;
	platform_keycodes[VK_RCONTROL] = CV_R_CTRL;
	platform_keycodes[VK_LMENU] = CV_L_ALT;
	platform_keycodes[VK_RMENU] = CV_R_ALT;
	platform_keycodes[VK_OEM_1] = CV_INTER_1;
	platform_keycodes[VK_OEM_PLUS] = CV_INTER_PLUS;
	platform_keycodes[VK_OEM_MINUS] = CV_INTER_MINUS;
	platform_keycodes[VK_OEM_PERIOD] = CV_INTER_PERIOD;
	platform_keycodes[VK_OEM_2] = CV_INTER_2;
	platform_keycodes[VK_OEM_3] = CV_INTER_3;
	platform_keycodes[VK_OEM_4] = CV_INTER_4;
	platform_keycodes[VK_OEM_5] = CV_INTER_5;
	platform_keycodes[VK_OEM_6] = CV_INTER_6;
	platform_keycodes[VK_OEM_7] = CV_INTER_7;
	platform_keycodes[VK_OEM_8] = CV_INTER_8;
	platform_keycodes[VK_OEM_102] = CV_INTER_9;
	platform_keycodes[VK_OEM_CLEAR] = CV_INTER_CLEAR;
	
	return;
}
