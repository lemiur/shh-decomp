#include "bindstrings.h"
#include <exception>
// GLOBAL: SHH 0x118e22ec
const char* g_rgpszInputDevices[] =
{
	"KEYBOARD", "MOUSE", "CONTROLLER", "DEVICE_INVALID"
};

// GLOBAL: SHH 0x118e22fc
const char* g_rgpszBindAxes[] =
{
	"AXIS_X", "AXIS_Y", "AXIS_Z", "AXIS_RX", "AXIS_RY",
	"AXIS_RZ", "AXIS_INVALID"
};

// GLOBAL: SHH 0x118e2318
const char* g_rgpszCommands[] =
{
	"COMMAND_FORWARD", "COMMAND_BACKWARD", "COMMAND_LEFT", "COMMAND_RIGHT", "COMMAND_PUNCH",
	"COMMAND_KICK", "COMMAND_JUMP", "COMMAND_STALK", "COMMAND_BLOCK", "COMMAND_USE",
	"COMMAND_RELOAD", "COMMAND_INVENTORY", "COMMAND_INVENTORY_PREV", "COMMAND_INVENTORY_NEXT", "COMMAND_INVENTORY_USE",
	"COMMAND_INVENTORY_EXAMINE", "COMMAND_INVENTORY_SELECT", "COMMAND_INVENTORY_EXIT", "COMMAND_CAMERA", "COMMAND_CAMERA_X",
	"COMMAND_CAMERA_Y", "COMMAND_CAMERA_Z", "COMMAND_GAME_START", "COMMAND_GAME_BACK", "COMMAND_EXT_1",
	"COMMAND_EXT_2", "COMMAND_EXT_3", "COMMAND_EXT_4", "COMMAND_EXT_5", "COMMAND_EXT_6",
	"COMMAND_EXT_7", "COMMAND_EXT_8", "COMMAND_PEEK_LEFT", "COMMAND_PEEK_RIGHT", "COMMAND_ROLL",
	"COMMAND_CAMERA_LEFT", "COMMAND_CAMERA_RIGHT", "COMMAND_SHOWHUD", "COMMAND_UI_LEFT", "COMMAND_UI_RIGHT",
	"COMMAND_UI_UP", "COMMAND_UI_DOWN", "COMMAND_UI_STICK_LEFT", "COMMAND_UI_STICK_RIGHT", "COMMAND_UI_STICK_UP",
	"COMMAND_UI_STICK_DOWN", "COMMAND_UI_SELECT", "COMMAND_UI_DELETE", "COMMAND_UI_START", "COMMAND_UI_BACK",
	"COMMAND_UI_TABNEXT", "COMMAND_UI_TABPREV", "COMMAND_UI_BLACK", "COMMAND_UI_WHITE", "COMMAND_UI_X",
	"COMMAND_UI_Y", "COMMAND_UI_STICKDOWN", "COMMAND_WEAPON_PREV", "COMMAND_WEAPON_NEXT", "COMMAND_WEAPON_SELECT",
	"COMMAND_WEAPON_PACK", "COMMAND_TURNLEFT", "COMMAND_TURNRIGHT", "COMMAND_CLIMB_UP", "COMMAND_CLIMB_DOWN",
	"COMMAND_TOGGLEHELD", "COMMAND_CHANGEWEAPONMODE", "COMMAND_LEFT_THUMBSTICK_BUTTON", "COMMAND_RIGHT_THUMBSTICK_BUTTON", "COMMAND_SKIP_CUTSCENE",
	"COMMAND_TOGGLERUN", "COMMAND_CROUCH", "COMMAND_SENSOR_X", "COMMAND_SENSOR_Y", "COMMAND_SENSOR_Z",
	"COMMAND_SENSOR_G", "COMMAND_PS", "COMMAND_MOUSE_X", "COMMAND_MOUSE_Y", "COMMAND_MOUSE_LEFT_CLICK",
	"COMMAND_MOUSE_RIGHT_CLICK", "COMMAND_WEAPON_1", "COMMAND_WEAPON_2", "COMMAND_WEAPON_3", "COMMAND_WEAPON_4",
	"COMMAND_WEAPON_5", "COMMAND_WEAPON_6", "COMMAND_WEAPON_7", "COMMAND_WEAPON_8", "COMMAND_SWEET_HACK_TURN_LEFT",
	"COMMAND_SWEET_HACK_TURN_RIGHT", "COMMAND_SWEET_HACK_LOOK_UP", "COMMAND_SWEET_HACK_LOOK_DOWN", "COMMAND_INVALID"
};

// GLOBAL: SHH 0x118e2490
const char* g_rgpszBindPrettyAxes[] =
{
	"Left X Axis", "Left Y Axis", "Left Z Axis", "Right X Axis", "Right Y Axis",
	"Right Z Axis", "Invalid"
};

// GLOBAL: SHH 0x118e24b0
const char* g_rgpszBindButtons[] =
{
	"BUTTON_0", "BUTTON_1", "BUTTON_2", "BUTTON_3", "BUTTON_4",
	"BUTTON_5", "BUTTON_6", "BUTTON_7", "BUTTON_8", "BUTTON_9",
	"BUTTON_10", "BUTTON_11", "BUTTON_12", "BUTTON_13", "BUTTON_14",
	"BUTTON_15", "BUTTON_16", "BUTTON_17", "BUTTON_18", "BUTTON_19",
	"BUTTON_20", "BUTTON_21", "BUTTON_22", "BUTTON_23", "BUTTON_24",
	"BUTTON_25", "BUTTON_26", "BUTTON_27", "BUTTON_28", "BUTTON_29",
	"BUTTON_30", "BUTTON_31", "BUTTON_INVALID"
};

// GLOBAL: SHH 0x118e2538
const char* g_rgpszBindPrettyButtons[] =
{
	"Button 0", "Button 1", "Button 2", "Button 3", "Button 4",
	"Button 5", "Button 6", "Button 7", "Button 8", "Button 9",
	"Button 10", "Button 11", "Button 12", "Button 13", "Button 14",
	"Button 15", "Button 16", "Button 17", "Button 18", "Button 19",
	"Button 20", "Button 21", "Button 22", "Button 23", "Button 24",
	"Button 25", "Button 26", "Button 27", "Button 28", "Button 29",
	"Button 30", "Button 31", "Invalid"
};

// GLOBAL: SHH 0x118e25c0
const char* g_rgpszBindPrettyKeys[] =
{
	0, "Escape", "1", "2", "3",
	"4", "5", "6", "7", "8",
	"9", "0", "Minus", "Equals", "Back",
	"Tab", "Q", "W", "E", "R",
	"T", "Y", "U", "I", "O",
	"P", "[", "]", "Return", "Left Ctrl",
	"A", "S", "D", "F", "G",
	"H", "J", "K", "L", ";",
	"'", "`", "Left Shift", "Back Slash", "Z",
	"X", "C", "V", "B", "N",
	"M", ",", ".", "Slash", "Right Shift",
	"*", "Left Menu", "Space", "Capital", "F1",
	"F2", "F3", "F4", "F5", "F6",
	"F7", "F8", "F9", "F10", "NumLock",
	"Scroll", "NumPad 7", "NumPad 8", "NumPad 9", "-",
	"NumPad 4", "NumPad 5", "NumPad 6", "+", "NumPad 1",
	"NumPad 2", "NumPad 3", "NumPad 0", "Decimal", 0,
	0, 0, "F11", "F12", 0,
	0, 0, 0, 0, 0,
	0, 0, 0, 0, 0,
	"F13", "F14", "F15", 0, 0,
	0, 0, 0, 0, 0,
	0, 0, "Kana", 0, 0,
	0, 0, 0, 0, 0,
	0, "Convert", 0, "No Convert", 0,
	"Yen", 0, 0, 0, 0,
	0, 0, 0, 0, 0,
	0, 0, 0, 0, 0,
	0, "NumPad =", 0, 0, "Previous Track",
	"@", ":", "_", "Kanji", "Stop",
	"Ax", "Unlabeled", 0, 0, 0,
	0, "NumPad Enter", "Right Ctrl", 0, 0,
	0, 0, 0, 0, 0,
	0, 0, 0, 0, 0,
	0, 0, 0, 0, 0,
	0, 0, 0, 0, "NumPad ,",
	0, "/", 0, "SysRQ", "Right Menu",
	0, 0, 0, 0, 0,
	0, 0, 0, 0, 0,
	0, 0, 0, 0, "Home",
	"Up", "Prior", 0, "Left", 0,
	"Right", 0, "End", "Down", "Next",
	"Insert", "Delete", 0, 0, 0,
	0, 0, 0, 0, "Left Win",
	"Right Win", "Apps", "Invalid"
};

// GLOBAL: SHH 0x118e2940
const char* g_rgpszBindKeys[] =
{
	0, "KEY_ESCAPE", "KEY_1", "KEY_2", "KEY_3",
	"KEY_4", "KEY_5", "KEY_6", "KEY_7", "KEY_8",
	"KEY_9", "KEY_0", "KEY_MINUS", "KEY_EQUALS", "KEY_BACK",
	"KEY_TAB", "KEY_Q", "KEY_W", "KEY_E", "KEY_R",
	"KEY_T", "KEY_Y", "KEY_U", "KEY_I", "KEY_O",
	"KEY_P", "KEY_LBRACKET", "KEY_RBRACKET", "KEY_RETURN", "KEY_LCONTROL",
	"KEY_A", "KEY_S", "KEY_D", "KEY_F", "KEY_G",
	"KEY_H", "KEY_J", "KEY_K", "KEY_L", "KEY_SEMICOLON",
	"KEY_APOSTROPHE", "KEY_GRAVE", "KEY_LSHIFT", "KEY_BACKSLASH", "KEY_Z",
	"KEY_X", "KEY_C", "KEY_V", "KEY_B", "KEY_N",
	"KEY_M", "KEY_COMMA", "KEY_PERIOD", "KEY_SLASH", "KEY_RSHIFT",
	"KEY_MULTIPLY", "KEY_LMENU", "KEY_SPACE", "KEY_CAPITAL", "KEY_F1",
	"KEY_F2", "KEY_F3", "KEY_F4", "KEY_F5", "KEY_F6",
	"KEY_F7", "KEY_F8", "KEY_F9", "KEY_F10", "KEY_NUMLOCK",
	"KEY_SCROLL", "KEY_NUMPAD7", "KEY_NUMPAD8", "KEY_NUMPAD9", "KEY_SUBTRACT",
	"KEY_NUMPAD4", "KEY_NUMPAD5", "KEY_NUMPAD6", "KEY_ADD", "KEY_NUMPAD1",
	"KEY_NUMPAD2", "KEY_NUMPAD3", "KEY_NUMPAD0", "KEY_DECIMAL", 0,
	0, 0, "KEY_F11", "KEY_F12", 0,
	0, 0, 0, 0, 0,
	0, 0, 0, 0, 0,
	"KEY_F13", "KEY_F14", "KEY_F15", 0, 0,
	0, 0, 0, 0, 0,
	0, 0, "KEY_KANA", 0, 0,
	0, 0, 0, 0, 0,
	0, "KEY_CONVERT", 0, "KEY_NOCONVERT", 0,
	"KEY_YEN", 0, 0, 0, 0,
	0, 0, 0, 0, 0,
	0, 0, 0, 0, 0,
	0, "KEY_NUMPADEQUALS", 0, 0, "KEY_PREVTRACK",
	"KEY_AT", "KEY_COLON", "KEY_UNDERLINE", "KEY_KANJI", "KEY_STOP",
	"KEY_AX", "KEY_UNLABELED", 0, 0, 0,
	0, "KEY_NUMPADENTER", "KEY_RCONTROL", 0, 0,
	0, 0, 0, 0, 0,
	0, 0, 0, 0, 0,
	0, 0, 0, 0, 0,
	0, 0, 0, 0, "KEY_NUMPADCOMMA",
	0, "KEY_DIVIDE", 0, "KEY_SYSRQ", "KEY_RMENU",
	0, 0, 0, 0, 0,
	0, 0, 0, 0, 0,
	0, 0, 0, 0, "KEY_HOME",
	"KEY_UP", "KEY_PRIOR", 0, "KEY_LEFT", 0,
	"KEY_RIGHT", 0, "KEY_END", "KEY_DOWN", "KEY_NEXT",
	"KEY_INSERT", "KEY_DELETE", 0, 0, 0,
	0, 0, 0, 0, "KEY_LWIN",
	"KEY_RWIN", "KEY_APPS", "KEY_INVALID"
};


























































































































































































// Returns the names of the input devices, in the order of their numbers. The last entry stands for an invalid
// device.
const char** GetInpuDevicesStringArray() // FUNCTION: SHH 0x10108830
{
	return g_rgpszInputDevices;
}

// Returns the names of the input commands, indexed by command number. The last one is COMMAND_INVALID.
const char** GetInpuCommandsStringArray() // FUNCTION: SHH 0x10108840
{
	return g_rgpszCommands;
}

// Returns the names of the controller axes, such as "AXIS_X".
const char** GetBindAxesStringArray() // FUNCTION: SHH 0x10108850
{
	return g_rgpszBindAxes;
}

// Returns the names of the controller buttons, such as "BUTTON_0".
const char** GetBindButtonsStringArray() // FUNCTION: SHH 0x10108860
{
	return g_rgpszBindButtons;
}

// Returns the names of the keys, such as "KEY_ESCAPE", indexed by key code. Unused codes are null.
const char** GetBindKeysStringArray() // FUNCTION: SHH 0x10108870
{
	return g_rgpszBindKeys;
}

// Returns the size of the device name array in bytes, not the number of names.
int GetSizeOfInpuDevicesStringArray() // FUNCTION: SHH 0x10108880
{
	return sizeof(g_rgpszInputDevices);
}

// Returns the size of the command name array in bytes, not the number of names.
int GetSizeOfInpuCommandsStringArray() // FUNCTION: SHH 0x10108890
{
	return sizeof(g_rgpszCommands);
}

// Returns the size of the axis name array in bytes, not the number of names.
int GetSizeOfBindAxesStringArray() // FUNCTION: SHH 0x101088a0
{
	return sizeof(g_rgpszBindAxes);
}

// Returns the size of the button name array in bytes, not the number of names.
int GetSizeOfBindButtonsStringArray() // FUNCTION: SHH 0x101088b0
{
	return sizeof(g_rgpszBindButtons);
}

// Returns the size of the key name array in bytes, not the number of names.
int GetSizeOfBindKeysStringArray() // FUNCTION: SHH 0x101088c0
{
	return sizeof(g_rgpszBindKeys);
}
// Returns the axis names in a readable form, such as "Left X Axis".
const char** GetBindPrettyAxesStringArray() // FUNCTION: SHH 0x101088d0
{
	return g_rgpszBindPrettyAxes;
}
// Returns the button names in a readable form, such as "Button 0".
const char** GetBindPrettyButtonsStringArray() // FUNCTION: SHH 0x101088e0
{
	return g_rgpszBindPrettyButtons;
}
// Returns the key names in a readable form, such as "Left Shift". Unused key codes are null.
const char** GetBindPrettyKeysStringArray() // FUNCTION: SHH 0x101088f0
{
	return g_rgpszBindPrettyKeys;
}
// Returns the size of the readable axis name array in bytes, not the number of names.
int GetSizeOfBindPrettyAxesStringArray() // FUNCTION: SHH 0x10108900
{
	return sizeof(g_rgpszBindPrettyAxes);
}
// Returns the size of the readable button name array in bytes, not the number of names.
int GetSizeOfBindPrettyButtonsStringArray() // FUNCTION: SHH 0x10108910
{
	return sizeof(g_rgpszBindPrettyButtons);
}
// Returns the size of the readable key name array in bytes, not the number of names.
int GetSizeOfBindPrettyKeysStringArray() // FUNCTION: SHH 0x10108920
{
	return sizeof(g_rgpszBindPrettyKeys);
}
