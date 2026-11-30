#ifndef IRUMBLERECORDER_H
#define IRUMBLERECORDER_H

#include "StdString.h"
#include "StdDynArray.h"

struct TRecordedRumble {
	// vfptr /* +0x000 */, 1-slot vtable
	TRecordedRumble(); // irumblerecorder.cpp:407
	virtual void Clear(); // vtbl slot 0, irumblerecorder.cpp:413
private:
	TString m_name; /* +0x004 */
	TArray<unsigned char> m_left; /* +0x008 */
	TArray<unsigned char> m_right; /* +0x028 */
	float m_sampleResolution; /* +0x048 */
}; // sizeof 0x4C

#endif
