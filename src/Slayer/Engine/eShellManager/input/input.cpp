// input.cpp -- input polling and frame queues.
#include "input.h"
#include <string.h>


// Starts without any devices or queued frames; the platform's own class adds the devices.
TIF_Input::TIF_Input() : TIF_Standard(0x10000, "Input interface", 0, sizeof(TIF_Input)), m_lFrames(0), m_lQueued(0), m_pCallback(0) // FUNCTION: SHH 0x10f43c60
{


}
// Deletes all devices.
TIF_Input::~TIF_Input() // FUNCTION: SHH 0x10f43d50
{
	for (int device = 0; device < INPUT_DEVICE_COUNT; ++device)
		ClearAndDelete(m_rgdlpDevices[device]);


}
// Makes room for the data of every device in all 60 queued frames. Call it after adding the devices.
bool TIF_Input::Init(void* lpvWindowHandle) // FUNCTION: SHH 0x10f43e30
{



	for (int device = 0; device < INPUT_DEVICE_COUNT; ++device)
	{
		unsigned char count = GetPortCount(static_cast<INPUT_DEVICE>(device));
		if (count)
		{
			for (int frame = 0; frame < MAX_INPUT_FRAMES; ++frame)
			{
				TInputData data;
				memset(&data, 0, sizeof(data));
				m_rgFrames[frame].m_rgdEvents[device].SetLength(count, data);
			}
		}
	}
	return true;
}
void TIF_Input::BlockAllDevicesUntilRelease(INPUT_DEVICE device) // FUNCTION: SHH 0x10f43f00
{
	for (int device = 0; device < INPUT_DEVICE_COUNT; ++device)
	{
		for (int id = 0; id < m_rgdlpDevices[device].Length(); ++id)
		{
			if (m_rgdlpDevices[device][id])
				m_rgdlpDevices[device][id]->BlockUntilRelease();
		}
	}

	for (int frame = 0; frame < m_lFrames; ++frame)
	{
		for (int device = 0; device < INPUT_DEVICE_COUNT; ++device)
		{
			if (device == INPUT_DEVICE_CONTROLLER)
			{
				TArray<TInputData>& events = m_rgFrames[frame].m_rgdEvents[device];
				for (int id = 0; id < events.Length(); ++id)
					events[id].ClearController();
			}
			else
			{
				MemSet(m_rgFrames[frame].m_rgdEvents[device].Begin(), 0, m_rgFrames[frame].m_rgdEvents[device].Length() * sizeof(TInputData));
			}
		}
	}
}
void TIF_Input::UnBlockAllDevices() // FUNCTION: SHH 0x10f440b0
{
	for (int device = 0; device < INPUT_DEVICE_COUNT; ++device)
	{
		for (int id = 0; id < m_rgdlpDevices[device].Length(); ++id)
		{
			if (m_rgdlpDevices[device][id])
				m_rgdlpDevices[device][id]->UnBlock();
		}
	}
}
// Resets all controllers to centered sticks and released buttons in every queued frame.
void TIF_Input::ClearControllers() // FUNCTION: SHH 0x10f44160
{
	for (int device = 0; device < INPUT_DEVICE_COUNT; ++device)
	{
		for (int id = 0; id < m_rgdlpDevices[device].Length(); ++id)
		{
			if (device == INPUT_DEVICE_CONTROLLER)
			{
				for (int frame = 0; frame < MAX_INPUT_FRAMES; ++frame)
					m_rgFrames[frame].m_rgdEvents[device][id].ClearController();
			}
		}
	}
}
// Polls until at least lMinFrames frames (1 to 60) are queued and makes them this frame's input.
void TIF_Input::Update(int lMinFrames) // FUNCTION: SHH 0x10f44210
{
	m_previousFrame = m_rgFrames[0];
	if (lMinFrames < 1)
		lMinFrames = 1;
	if (lMinFrames > MAX_INPUT_FRAMES)
		lMinFrames = MAX_INPUT_FRAMES;

	while (m_lQueued < lMinFrames)
		Poll();

	for (int device = 0; device < INPUT_DEVICE_COUNT; ++device)
	{

		for (int id = 0; id < m_rgdlpDevices[device].Length(); ++id)
		{
			if (m_rgdlpDevices[device][id])
			{
				m_rgdlpDevices[device][id]->Update();
				m_rgdlpDevices[device][id]->UpdateState(m_rgFrames);
			}




			else if (device == INPUT_DEVICE_CONTROLLER)
			{
				for (int frame = 0; frame < m_lQueued; ++frame)
					m_rgFrames[frame].m_rgdEvents[device][id].ClearController();
			}
			else
			{
				for (int frame = 0; frame < m_lQueued; ++frame)
					MemSet(&m_rgFrames[frame].m_rgdEvents[device][id], 0, sizeof(TInputData));
			}
		}
	}
	m_lFrames = m_lQueued;
	m_lQueued = 0;
}
// Points lplpFrame to the frames that Update() read and returns how many there are.
unsigned int TIF_Input::GetInput(TInputFrame** lplpFrame) // FUNCTION: SHH 0x10f44450
{



	ASSERT(lplpFrame);
	*lplpFrame = m_rgFrames;
	return m_lFrames;
}
// Returns the number of devices of this type. Empty places do not count, but unplugged controllers still do.
unsigned char TIF_Input::GetDeviceCount(INPUT_DEVICE device) // FUNCTION: SHH 0x10f444b0
{
	unsigned char count = 0;
	for (int id = 0; id < m_rgdlpDevices[device].Length(); ++id)
	{
		if (m_rgdlpDevices[device][id])
			++count;
	}
	return count;
}
// Always returns 0; only the platform's own class reads keys for the console.
unsigned int TIF_Input::GetDebugKeys(unsigned char** __formal) // FUNCTION: SHH 0x10f44530
{
	return 0;
}
// Does nothing and returns false; only the platform's own class can drive the motors.
bool TIF_Input::SetMotorSpeed(INPUT_DEVICE device, unsigned char bDevID, float rMotor1, float rMotor2) // FUNCTION: SHH 0x10f44540
{
	return false;
}
// Reads all devices once and queues the result, unless 60 frames are waiting already.
void TIF_Input::Poll() // FUNCTION: SHH 0x10f44550
{
	if (m_lQueued < MAX_INPUT_FRAMES)
		{
		for (int device = 0; device < INPUT_DEVICE_COUNT; ++device)
		{
			for (int id = 0; id < m_rgdlpDevices[device].Length(); ++id)
			{
				if (m_rgdlpDevices[device][id])
					m_rgdlpDevices[device][id]->Poll();
			}
		}

		++m_lQueued;
	}

}
// Does nothing; the output values are not set.
void TIF_Input::GetControllerChanges(unsigned int* lpulInsertions, unsigned int* lpulRemovals) // FUNCTION: SHH 0x10f44630
{
}
// Does nothing; the output value is not set.
void TIF_Input::GetControllerState(unsigned int* lpulState) // FUNCTION: SHH 0x10f44640
{
}
// Sets the function to call when a controller is connected or removed.
void TIF_Input::SetDeviceChangeCallback(void (*pCallback)(INPUT_DEVICE, unsigned char, bool)) // FUNCTION: SHH 0x10f44650
{
	m_pCallback = pCallback;
}










// Creates a device with an empty queue, no dead zone and the full range up to 1.
TInputDevice::TInputDevice(INPUT_DEVICE device, unsigned char bDevID, TIF_Input* lpInput) // FUNCTION: SHH 0x10f44670
	: m_lpInput(lpInput), m_device(device), m_bDevID(bDevID), m_lEvents(0), m_fDeadZone(0.0f), m_fSaturationZone(1.0f)
{




	ASSERT(m_lpInput);
	ClearEvents();
	MemSet(m_rgEvents, 0, sizeof(m_rgEvents));
}
TInputDevice::~TInputDevice() // FUNCTION: SHH 0x10f44770
{
}
void TInputDevice::ClearEvents() // FUNCTION: SHH 0x10f447a0
{
	if (m_device == INPUT_DEVICE_CONTROLLER)
	{
		for (int i = 0; i < MAX_INPUT_FRAMES; ++i)
			m_rgEvents[i].ClearController();
	}
	else
	{
		MemSet(m_rgEvents, 0, sizeof(m_rgEvents));
	}
}
// Clears one queued frame. Controller sticks go back to their center rather than to 0.
void TInputDevice::ClearEvent(unsigned int event) // FUNCTION: SHH 0x10f44800
{
	if (m_device == INPUT_DEVICE_CONTROLLER)
		m_rgEvents[event].ClearController();
	else
		MemSet(&m_rgEvents[event], 0, sizeof(m_rgEvents[event]));
}
// Returns true, so by default a block ends with the next frame.
bool TInputDevice::CanUnblock(TInputData& data) // FUNCTION: SHH 0x10f44850
{
	return true;
}
// Moves the polled frames to the input system. A blocked device reports nothing until it is released.
void TInputDevice::Update() // FUNCTION: SHH 0x10f44860
{


	int frame = 0;



	if (!m_lpInput)
		return;
	if (m_fBlock)
	{
			while (frame < m_lEvents)
		{
			if (CanUnblock(m_rgEvents[frame]))
			{
				m_lpInput->m_rgFrames[frame].m_rgdEvents[m_device][m_bDevID] = m_rgEvents[frame];
				m_fBlock = false;
				break;
			}




			if (m_device == INPUT_DEVICE_CONTROLLER)
				m_lpInput->m_rgFrames[frame].m_rgdEvents[m_device][m_bDevID].ClearController();

			else


				MemSet(&m_lpInput->m_rgFrames[frame].m_rgdEvents[m_device][m_bDevID], 0, sizeof(TInputData));


			++frame;
		}

	}

	while (frame < m_lEvents && frame < MAX_INPUT_FRAMES)
	{
		m_lpInput->m_rgFrames[frame].m_rgdEvents[m_device][m_bDevID] = m_rgEvents[frame];

		++frame;
	}



	while (frame < m_lpInput->m_lQueued && frame < MAX_INPUT_FRAMES)
	{
		if (m_device == INPUT_DEVICE_CONTROLLER)

			m_lpInput->m_rgFrames[frame].m_rgdEvents[m_device][m_bDevID].ClearController();

		else


			MemSet(&m_lpInput->m_rgFrames[frame].m_rgdEvents[m_device][m_bDevID], 0, sizeof(TInputData));


		++frame;
	}

	m_lEvents = 0;
}
// Applies the dead zone and the saturation zone to an axis value: 0 inside the first, 1 beyond the second.
void TInputDevice::AdjustValueToZones(float& value) // FUNCTION: SHH 0x10f44b10
{
	if (!m_lpInput)
		return;


	float sign;
	if (value < 0.0)
	{
		sign = -1.0f;
		value = -value;
	}
	else
		sign = 1.0f;


	if (value <= m_fDeadZone)
		value = 0.0f;


	else if (value <= m_fSaturationZone)


		value = (value - m_fDeadZone) / (m_fSaturationZone - m_fDeadZone);




	else
		value = 1.0f;

	value *= sign;
}




















































// FUNCTION: SHH 0x10f45300 ??4?$TArray@UTInputData@@@@QAEAAU0@ABU0@@Z // The shared array assignment uses a different temporary order in the element copy.

// FUNCTION: SHH 0x10f45cb0 ?Reset@?$TArray@UTInputData@@@@QAEXXZ

// FUNCTION: SHH 0x10f45d80 ?Add@?$TArray@UTInputData@@@@QAEXABU1@@Z // The shared array Add overload uses different append and copy temporary slots.

// FUNCTION: SHH 0x10f45e10 ?Add@?$TArray@UTInputData@@@@QAEHABUTInputData@@@Z

// FUNCTION: SHH 0x10f463f0 ?MoveToNewBuffer@?$TArray@UTInputData@@@@AAEXXZ

// FUNCTION: SHH 0x10f464d0 ??$Add@PBUTInputData@@@?$TArray@UTInputData@@@@QAEXPBUTInputData@@0@Z


// Compiler-generated in this object:
// FUNCTION: SHH 0x10f45010 ??_ETIF_Input@@UAEPAXI@Z
// FUNCTION: SHH 0x10f45050 ??0TInputFrame@@QAE@XZ
// FUNCTION: SHH 0x10f45080 ??1TInputFrame@@QAE@XZ
// FUNCTION: SHH 0x10f45130 ??_GTInputDevice@@UAEPAXI@Z
// FUNCTION: SHH 0x10f45bf0 ??_G?$TArray@UTInputData@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10f45c30 ??_G?$TArray@UTObjectState@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10f45c70 ??_G?$TArray@PAUTInputDevice@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10f45170 ??0?$TArray@UTInputData@@@@QAE@XZ
// FUNCTION: SHH 0x10f451f0 ??1?$TArray@UTInputData@@@@UAE@XZ
// FUNCTION: SHH 0x10f453e0 ?OnHeapSwitch@?$TArray@UTInputData@@@@UAEXXZ
// FUNCTION: SHH 0x10f45420 ?OnHeapReset@?$TArray@UTInputData@@@@UAEXXZ
// FUNCTION: SHH 0x10f45500 ?SetLength@?$TArray@UTInputData@@@@QAEXHABUTInputData@@@Z
// FUNCTION: SHH 0x10f45610 ??0?$TArray@UTObjectState@@@@QAE@XZ
// FUNCTION: SHH 0x10f45690 ??1?$TArray@UTObjectState@@@@UAE@XZ
// FUNCTION: SHH 0x10f457a0 ?OnHeapSwitch@?$TArray@UTObjectState@@@@UAEXXZ
// FUNCTION: SHH 0x10f457e0 ?OnHeapReset@?$TArray@UTObjectState@@@@UAEXXZ
// FUNCTION: SHH 0x10f458c0 ??0?$TArray@PAUTInputDevice@@@@QAE@XZ
// FUNCTION: SHH 0x10f45940 ??1?$TArray@PAUTInputDevice@@@@UAE@XZ
// FUNCTION: SHH 0x10f45a30 ?OnHeapSwitch@?$TArray@PAUTInputDevice@@@@UAEXXZ
// FUNCTION: SHH 0x10f45a70 ?OnHeapReset@?$TArray@PAUTInputDevice@@@@UAEXXZ
// FUNCTION: SHH 0x10f45b30 ??$ClearAndDelete@U?$TArray@PAUTInputDevice@@@@@@YAXAAU?$TArray@PAUTInputDevice@@@@@Z
// FUNCTION: SHH 0x10f45f90 ?Erase@?$TArray@UTInputData@@@@QAEXPAUTInputData@@0@Z
// FUNCTION: SHH 0x10f460a0 ?Expand@?$TArray@UTInputData@@@@AAEXH@Z
// FUNCTION: SHH 0x10f46140 ?Clear@?$TArray@PAUTInputDevice@@@@QAEXXZ
// FUNCTION: SHH 0x10f461c0 ?SetAllocLength@?$TArray@UTInputData@@@@QAEXH@Z
// FUNCTION: SHH 0x10f46510 ?Allocate@?$TArray@UTInputData@@@@CAPAUTInputData@@H@Z


