#ifndef INPUT_H
#define INPUT_H

#include "../../../Standard/StdAssert.h"
#include "../../../Standard/StdDynArray.hpp"
#include "../../../Standard/StdSimple.h"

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

struct __declspec(align(16)) TInputData
{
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
	float GetControllerButtonValue(int index) const;
	void JoyLX(float value) { CONTROLLER.m_rJoyLX = MapFloat(value); }
	void JoyLY(float value) { CONTROLLER.m_rJoyLY = MapFloat(value); }
	void JoyRX(float value) { CONTROLLER.m_rJoyRX = MapFloat(value); }
	void JoyRY(float value) { CONTROLLER.m_rJoyRY = MapFloat(value); }
	void SetControllerButtonValue(int index, float value)
	{
		CONTROLLER.m_rgrButtons[index] = static_cast<unsigned char>(value * 255.0f);
	}
};
	void Update(float rValue);
struct TObjectState
{
	int m_lOn;
	int m_lOff;
	float m_rValue;

	TObjectState() : m_lOn(0), m_lOff(0), m_rValue(0.0f) {}
	void Update(float rValue);
	void Update(bool fOn);
};

struct TInputFrame
{
	TArray<TInputData> m_rgdEvents[INPUT_DEVICE_COUNT];
};

// Device code uses the input interface's base and its device implementations.
struct TIF_Input : public TIF_Standard
{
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

	void SetDeadZone(float value) { m_fDeadZone = value; }
	void SetSaturationZone(float value) { m_fSaturationZone = value; }
};

TIF_Input* Input_ConstructInterface();






























































































































































































inline unsigned char TInputData::MapFloat(float f) // FUNCTION: SHH 0x10f47cc0
{
	ASSERTMSG(f >= -1.0f && f <= 1.0f, TString("Joystick mapping (%.3f) out of range!\n", f));

	static const float half = 255.0f / 2;
	return static_cast<unsigned char>(f * half + half);
}

#endif

