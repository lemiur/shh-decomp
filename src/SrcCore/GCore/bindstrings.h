#ifndef BINDSTRINGS_H
#define BINDSTRINGS_H

const char** GetInpuCommandsStringArray();
const char** GetInpuDevicesStringArray();
const char** GetBindKeysStringArray();
const char** GetBindButtonsStringArray();
const char** GetBindAxesStringArray();
int GetSizeOfInpuDevicesStringArray();
int GetSizeOfInpuCommandsStringArray();

extern const char* g_rgpszInputDevices[];
extern const char* g_rgpszCommands[];
extern const char* g_rgpszBindAxes[];
extern const char* g_rgpszBindButtons[];
extern const char* g_rgpszBindKeys[];
extern const char* g_rgpszBindPrettyAxes[];
extern const char* g_rgpszBindPrettyButtons[];
extern const char* g_rgpszBindPrettyKeys[];

const char** GetBindPrettyAxesStringArray();
const char** GetBindPrettyButtonsStringArray();
const char** GetBindPrettyKeysStringArray();
int GetSizeOfBindAxesStringArray();
int GetSizeOfBindButtonsStringArray();
int GetSizeOfBindKeysStringArray();
int GetSizeOfBindPrettyAxesStringArray();
int GetSizeOfBindPrettyButtonsStringArray();
int GetSizeOfBindPrettyKeysStringArray();

#endif
