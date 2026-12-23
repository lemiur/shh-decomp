#ifndef INPUT_H
#define INPUT_H
#include <exception>
#include "../../../Standard/StdAssert.h"
#include "StdDynArray.hpp"
#include "../../../Standard/StdSimple.h"

enum { MAX_INPUT_FRAMES = 60 };
enum { MAX_NUM_KEYS = 256 };

typedef unsigned char INPUT_DEVICE;
enum
{
	INPUT_DEVICE_INVALID = 0xff,
	INPUT_DEVICE_KEYBOARD = 0,
	INPUT_DEVICE_MOUSE = 1,
	INPUT_DEVICE_CONTROLLER = 2,
	INPUT_DEVICE_COUNT = 3
};

typedef unsigned char INPUT_OBJECT;
enum
{
	INPUT_OBJECT_INVALID = 0xff,
	INPUT_OBJECT_KEY = 0,
	INPUT_OBJECT_AXIS = 1,
	INPUT_OBJECT_BUTTON = 2,
	INPUT_OBJECT_COUNT = 3
};

enum
{
	CONTROLLER_AXES = 6,
	CONTROLLER_BUTTONS = 32
};
// The data of one device in one frame: axes and buttons, mouse movement, or one bit for each of 256 keys.
struct __declspec(align(16)) TInputData
{ static const unsigned char ANALOG_LOW_MAPPING = 0; static const unsigned char ANALOG_ZERO_MAPPING = 127; static const unsigned char ANALOG_HIGH_MAPPING = 254;
	union
	{
		struct
		{
			unsigned char m_rJoyLX;
			unsigned char m_rJoyLY;
			unsigned char m_rJoyLZ;
			unsigned char m_rJoyRX;
			unsigned char m_rJoyRY;
			unsigned char m_rJoyRZ;
			unsigned char m_rgrButtons[CONTROLLER_BUTTONS];
		} CONTROLLER;
		struct
		{
			int lAxisX;
			int lAxisY;
			int lAxisZ;
			unsigned int ulButtons;
		} MOUSE;
		struct
		{
			unsigned char m_rgcKeys[32];
		} KEYBOARD;
	};
	void Clear();
	void ClearController();
	static unsigned char MapFloat(float f);
	static float MapChar(unsigned char c);
	float GetControllerButtonValue(int index) const;
	bool IsMouseButtonDown(int index) const; // Name inferred from IsKeyDown and TCommandManager::IsAnyMouseButtonDown.
	bool IsKeyDown(const unsigned char keyID) const
	{
		unsigned short byteIndex = keyID >> 3;
		unsigned short bitIndex = keyID & 7;
		return (KEYBOARD.m_rgcKeys[byteIndex] & (1 << bitIndex)) != 0;
	}
	void SetKeyState(const unsigned char keyID, const bool onOff);
	void JoyLX(float value) { CONTROLLER.m_rJoyLX = MapFloat(value); } float JoyLX() const { return MapChar(CONTROLLER.m_rJoyLX); }
	void JoyLY(float value) { CONTROLLER.m_rJoyLY = MapFloat(value); } float JoyLY() const { return MapChar(CONTROLLER.m_rJoyLY); } void JoyLZ(float value) { CONTROLLER.m_rJoyLZ = MapFloat(value); } float JoyLZ() const { return MapChar(CONTROLLER.m_rJoyLZ); }
	void JoyRX(float value) { CONTROLLER.m_rJoyRX = MapFloat(value); } float JoyRX() const { return MapChar(CONTROLLER.m_rJoyRX); }
	void JoyRY(float value) { CONTROLLER.m_rJoyRY = MapFloat(value); } float JoyRY() const { return MapChar(CONTROLLER.m_rJoyRY); } void JoyRZ(float value) { CONTROLLER.m_rJoyRZ = MapFloat(value); } float JoyRZ() const { return MapChar(CONTROLLER.m_rJoyRZ); }
	void SetControllerButtonValue(int index, float value)
	{
		CONTROLLER.m_rgrButtons[index] = static_cast<unsigned char>(value * 255.0f);
	}
};
// The state of a key, button or axis: for how many frames it has been on or off, and its value.
struct TObjectState
{
	int m_lOn;
	int m_lOff;
	float m_rValue;

	TObjectState() : m_lOn(0), m_lOff(0), m_rValue(0.0f) {}
	void Update(float rValue);
	void Update(bool fOn);
};
// The data of all devices from one poll, by device type and device number.
struct TInputFrame
{
	TArray<TInputData> m_rgdEvents[INPUT_DEVICE_COUNT];
};

// Device code uses the input interface's base and its device implementations.
struct TInputDevice;
// The input system: polls keyboards, mice and controllers and keeps the frames for the game to read.
struct TIF_Input : public TIF_Standard
{
	int m_lFrames;
	int m_lQueued;
	TInputFrame m_previousFrame; // Name inferred from the frame copy in Update.
	TInputFrame m_rgFrames[MAX_INPUT_FRAMES];
	TArray<TInputDevice*> m_rgdlpDevices[INPUT_DEVICE_COUNT];
	void (*m_pCallback)(INPUT_DEVICE, unsigned char, bool);
	float m_motorScale;
	TInputDevice* GetDevice(INPUT_DEVICE device, unsigned char bDevID);
	TIF_Input();
	void SetMotorScale(float scale) { m_motorScale = scale; }
	virtual ~TIF_Input();
	virtual void Poll();
	virtual bool Init(void* lpvWindowHandle);
	virtual void Update(int lMinFrames);
	virtual unsigned int GetInput(TInputFrame** lplpFrame);
	virtual unsigned int GetDebugKeys(unsigned char** lplpcKeys);
	virtual bool SetMotorSpeed(INPUT_DEVICE device, unsigned char bDevID, float rMotor1, float rMotor2);
	virtual unsigned char GetDeviceCount(INPUT_DEVICE device);
	virtual void GetControllerChanges(unsigned int* lpulInsertions, unsigned int* lpulRemovals);
	virtual void GetControllerState(unsigned int* lpulState);
	virtual void SetDeviceChangeCallback(void (*pCallback)(INPUT_DEVICE, unsigned char, bool));
	virtual void BlockAllDevicesUntilRelease(INPUT_DEVICE device);
	virtual void UnBlockAllDevices();
	virtual void ClearControllers();
	unsigned char GetPortCount(INPUT_DEVICE device)
	{
		if (device >= INPUT_DEVICE_COUNT)
			return 0;
		return m_rgdlpDevices[device].Length();
	}
	int DebugKeyState(unsigned int key);
};
struct __declspec(align(16)) TInputDevice
{
protected:
	TIF_Input* m_lpInput;
	INPUT_DEVICE m_device;
	unsigned char m_bDevID;
	TInputData m_rgEvents[60];
	int m_lEvents;
	TArray<TObjectState> m_dStates;
	bool m_fBlock;
	float m_fDeadZone;
	float m_fSaturationZone;

	void AdjustValueToZones(float& value);

public:
	TInputDevice(INPUT_DEVICE device, unsigned char bDevID, TIF_Input* lpInput);
	virtual ~TInputDevice();
	virtual bool Poll() = 0;
	virtual void Update();
	virtual void UpdateState(TInputFrame* lpFrame) = 0;
	virtual TObjectState* GetObjectState(INPUT_OBJECT object, unsigned int ulIdentifier) = 0;
	virtual bool CanUnblock(TInputData& data);
	virtual bool IsEnabled();
	void ClearEvents();
	void ClearEvent(unsigned int event);
	void BlockUntilRelease() { m_fBlock = true; }
	void UnBlock() { m_fBlock = false; }
	unsigned char GetID() { return m_bDevID; } void SetID(unsigned char bDevID) { m_bDevID = bDevID; }
	void SetDeadZone(float value) { m_fDeadZone = value; }
	void SetSaturationZone(float value) { m_fSaturationZone = value; }
};
// Resets the data to centered sticks and released buttons. All zeros would mean sticks pushed to -1.
inline void TInputData::ClearController() // FUNCTION: SHH 0x10f450b0
{
	MemSet(this, 0, sizeof(*this));
	CONTROLLER.m_rJoyLX = 127;
	CONTROLLER.m_rJoyLY = 127;
	CONTROLLER.m_rJoyLZ = 127;
	CONTROLLER.m_rJoyRX = 127;
	CONTROLLER.m_rJoyRY = 127;
	CONTROLLER.m_rJoyRZ = 127;
}
// Returns false for a controller object that stands for a port without a controller.
inline bool TInputDevice::IsEnabled() // FUNCTION: SHH 0x10f45110
{
	return m_lpInput != 0;
}
// Sets everything to 0; use ClearController() for controllers, whose sticks rest at 127.
inline void TInputData::Clear()
{
	MemSet(this, 0, sizeof(*this));
}
// Counts one more frame as held down or released, and sets the value to 1 or 0.
inline void TObjectState::Update(bool fOn)
{
	if (fOn)
	{
		++m_lOn;
		m_lOff = 0;
		m_rValue = 1.0f;
	}
	else
	{
		m_lOn = 0;
		++m_lOff;
		m_rValue = 0.0f;
	}
}

TIF_Input* Input_ConstructInterface();
// Stores an axis value and counts one more frame as on (not 0) or off (0).
inline void TObjectState::Update(float rValue)
{
	if (rValue != 0.0)
	{
		++m_lOn;
		m_lOff = 0;
	}
	else
	{
		m_lOn = 0;
		++m_lOff;
	}
	m_rValue = rValue;
}



// Returns whether a mouse button is held down; 0 is the left button.
inline bool TInputData::IsMouseButtonDown(int index) const
{
	return (MOUSE.ulButtons & (1 << index));
}

































































































// Packs an axis value from the range -1 to 1 into a byte from 0 to 254; the center is 127.
inline unsigned char TInputData::MapFloat(float f) // FUNCTION: SHH 0x10f47cc0
{
	ASSERTMSG(f >= -1.0f && f <= 1.0f, TString("Joystick mapping (%.3f) out of range!", f));

	static const float half = 254.0f / 2; // R36: retail maps to 0..254 (127.0f), as MapChar divides by 254
	return static_cast<unsigned char>(f * half + half);
}
// Unpacks a byte that MapFloat() made into the range from -1 to 1.
inline float TInputData::MapChar(unsigned char c)
{
	static const float DIV_255 = 1.0f / 254.0f; // R36: retail divides by 254 despite the name (0x3b810204)
	return static_cast<float>(c) * DIV_255 * 2.0f - 1.0f;
}

























// Returns how far a controller button (0 to 31) is pressed, from 0 to 1.
inline float TInputData::GetControllerButtonValue(int index) const // FUNCTION: SHH 0x10113c10
{
	enum { INPUT_BUTTON_COUNT = CONTROLLER_BUTTONS };
	ASSERTMSG(index<INPUT_BUTTON_COUNT && index>=0, TString("Controller buttong access, index out of range!"));
	const float scale = 1.0f / 255.0f;
	return CONTROLLER.m_rgrButtons[index] * scale;
}



















// Returns for how many frames in a row a key (DIK_* code) has been held down, or 0 if it is up. A result of 1
// means that it was pressed in this frame.
inline int TIF_Input::DebugKeyState(unsigned int key)
{
	TInputDevice* pDevice = GetDevice(INPUT_DEVICE_KEYBOARD, 0);
	if (!pDevice)
		return 0;
	TObjectState* pState = pDevice->GetObjectState(INPUT_OBJECT_KEY, key);
	if (pState)
		return pState->m_lOn;
	return 0;
}
// Marks a key (DIK_* code) as held down or released.
inline void TInputData::SetKeyState(const unsigned char keyID, const bool onOff) // FUNCTION: SHH 0x10f4c3b0
{
	unsigned short byteIndex = keyID >> 3;
	unsigned short bitIndex = keyID & 7;
	ASSERTMSG(byteIndex<MAX_NUM_KEYS/8 && byteIndex>=0, TString("Controller buttong access, index out of range!")); // Preserve the original diagnostic spelling.

	if (onOff)
		KEYBOARD.m_rgcKeys[byteIndex] |= 1 << bitIndex;
	else
		KEYBOARD.m_rgcKeys[byteIndex] &= ~(1 << bitIndex);
}

// Returns a device by its type and number, or null if there is none. The place of a controller that was never
// connected is null, too.
inline TInputDevice* TIF_Input::GetDevice(INPUT_DEVICE device, unsigned char bDevID) // FUNCTION: SHH 0x101138f0
{
	if (device >= INPUT_DEVICE_COUNT)
		return 0;
	if ((unsigned int)m_rgdlpDevices[device].Length() <= bDevID)
		return 0;
	return m_rgdlpDevices[device].At(bDevID);
}

enum INPUT_DEVID
{
	INPUT_DEVID_INVALID = 255,
	INPUT_DEVID_ANY = 254
};

#endif

