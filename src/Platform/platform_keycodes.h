#ifndef PLATFORM_KEYCODES_H
#define PLATFORM_KEYCODES_H 

#include <Core/defines.h>

typedef enum CV_KEYCODE {
	CV_CANCEL = 0x00, //Ctr-C used to stop programs. 
	CV_BACK = 0x01,	  //Backspace key.
	CV_TAB = 0x02,	  //Tab key.
	CV_CLEAR = 0x03, //Clear key.
	CV_RETURN = 0x04, //Return key.
	CV_SHIFT = 0x05, //Shift key.
	CV_CTRL = 0x06, //Control key.
	CV_ALT = 0x07, //ALT key.
	CV_PAUSE = 0x08, //Pause key.
	CV_CAPS = 0x09, //Caps locks key.
	CV_ESC = 0x0A, //Escape key.
	CV_SPACE = 0x0B, //Space key.
	CV_PAGEUP = 0x0C, //Page up key(maybe for editor purposes).
	CV_PAGEDOWN = 0x0D, //Page down key(maybe for editor purposes).
	CV_END = 0x0E, //End key(maybe for editor purposes).
	CV_HOME = 0x0F, //Home key(maybe for editor purposes).
			
	//Arrow keys.
	CV_LEFT = 0x10,
	CV_RIGHT = 0x11,
	CV_UP = 0x12,
	CV_DOWN = 0x13,
	CV_SELECT = 0x14,

	CV_PRINT = 0x15, //Print key(maybe for editor purposes).
	CV_EXE = 0x16, //Execute key(maybe for editor purposes).
	CV_PRNTSCR = 0x17, //Print screen key(maybe for editor purposes).
	CV_INS = 0x18,  //Insertkey (maybe for editor purposes).
	CV_DEL = 0x19, //Delete key (maybe for editor purposes).

	//Basic keyboard characters.
	CV_0 = 0x1A,
	CV_1 = 0x1B,
	CV_2 = 0x1C,
	CV_3 = 0x1D,
	CV_4 = 0x1E,
	CV_5 = 0x1F,
	CV_6 = 0x20,
	CV_7 = 0x21,
	CV_8 = 0x22,
	CV_9 = 0x23,

	CV_A = 0x24,
	CV_B = 0x25,
	CV_C = 0x26,
	CV_D = 0x27,
	CV_E = 0x28,
	CV_F = 0x29,
	CV_G = 0x2A,
	CV_H = 0x2B,
	CV_I = 0x2C,
	CV_J = 0x2D,
	CV_K = 0x2E,
	CV_L = 0x2F,
	CV_M = 0x30,
	CV_N = 0x31,
	CV_O = 0x32,
	CV_P = 0x33,
	CV_Q = 0x34,
	CV_R = 0x35,
	CV_S = 0x36,
	CV_T = 0x37,
	CV_U = 0x38,
	CV_V = 0x39,
	CV_W = 0x3A,
	CV_X = 0x3B,
	CV_Y = 0x3C,
	CV_Z = 0x3D,

	CV_SLEEP = 0x3E, //Sleep key(maybe for editor purposes).

	//Numpad keys.
	CV_NPAD0 = 0x40,
	CV_NPAD1 = 0x41,
	CV_NPAD2 = 0x42,
	CV_NPAD3 = 0x43,
	CV_NPAD4 = 0x44,
	CV_NPAD5 = 0x45,
	CV_NPAD6 = 0x46,
	CV_NPAD7 = 0x47,
	CV_NPAD8 = 0x48,
	CV_NPAD9 = 0x49,
	CV_MULT = 0x4A,
	CV_ADD = 0x4B,
	CV_SUB = 0x4C,	
	CV_DIV = 0x4D,	
	CV_SEPERATOR = 0x4E,
	CV_DECIMAL = 0x4F,

	//F Keys.
	CV_F1 = 0x50,
	CV_F2 = 0x51,
	CV_F3 = 0x52,
	CV_F4 = 0x53,
	CV_F5 = 0x54,
	CV_F6 = 0x55,
	CV_F7 = 0x56,
	CV_F8 = 0x57,
	CV_F9 = 0x58,
	CV_F10 = 0x59,
	CV_F11 = 0x5A,
	CV_F12 = 0x5B,
	CV_F13 = 0x5C,
	CV_F14 = 0x5D,
	CV_F15 = 0x5E,
	CV_F16 = 0x5F,
	CV_F17 = 0x60,
	CV_F18 = 0x61,
	CV_F19 = 0x62,
	CV_F20 = 0x63,
	CV_F21 = 0x64,
	CV_F22 = 0x65,
	CV_F23 = 0x66,
	CV_F24 = 0x67,
	CV_NUMLOCK = 0x68,
	CV_SCROLL = 0x69,
	CV_L_SHIFT = 0x6A,
	CV_R_SHIFT = 0x6B,
	CV_L_CTRL = 0x6C,
	CV_R_CTRL = 0x6D,
	CV_L_ALT = 0x6E,
	CV_R_ALT = 0x6F,
	
	//International keyboard.
	CV_INTER_1 = 0x70, //Different keys for international keyboards(:;).	
	CV_INTER_PLUS = 0x71, //Plus key for every international keyboard.
	CV_INTER_COMMA = 0x72, //Comma key for every international keyboard.
	CV_INTER_MINUS = 0x73, //Minus key for every international keyboard.
	CV_INTER_PERIOD = 0x74, //Period key for every international keyboard.
	CV_INTER_2 = 0x75, //Different keys for international keyboard(/?).
	CV_INTER_3 = 0x76, //Different keys for international keyboard(~).
	CV_INTER_4 = 0x77, //Different keys for international keyboard([{).
	CV_INTER_5 = 0x78, //Different keys for international keyboard(\|).
	CV_INTER_6 = 0x79, //Different keys for international keyboard(]}).
	CV_INTER_7 = 0x7A, //Different keys for international keyboard(').
	CV_INTER_8 = 0x7B, //Different keys for international keyboard(misc characters).
	CV_INTER_9 = 0x7C, //Different keys for international keyboard(|\\, <>).
	CV_INTER_CLEAR = 0x7D, //Clr key for every international keyboaard.		
			       
	CV_KEY_INVALID = 0xFD,
	CV_MAX_KEY = 0xFE
} CV_KEYCODE;

typedef enum CV_MOUSECODE {
	CV_LBUTTON = 0x00, //Left mouse button.
	CV_RBUTTON = 0x01, //Right mouse button.
	CV_MBUTTON = 0x02, //Middle mouse button.
	
	CV_MOUSE_BUTTON_INVALID = 0x06,	
	CV_MAX_MOUSE_BUTTON = 0x07
} CV_MOUSECODE;

static enum CV_KEYCODE platform_keycodes[CV_MAX_KEY];
static enum CV_MOUSECODE platform_mousecodes[CV_MAX_MOUSE_BUTTON];

enum CV_KEYCODE platform_translate_keycode(ui8 keycode);
enum CV_MOUSECODE platform_translate_mousecode(ui8 mousecode);

void platform_input_init(void);

#endif
