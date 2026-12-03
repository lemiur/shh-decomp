#ifndef I_XNAINPUT_H
#define I_XNAINPUT_H

#include <windows.h>
#include <XInput.h>
#include "input.h"

struct TIF_Input_Implement;

struct TInputDevice_Xbox : public TInputDevice
{
protected:
	void* m_hDevice;

public:
	TInputDevice_Xbox(INPUT_DEVICE device, unsigned char bDevID, TIF_Input_Implement* lpInput);
	virtual ~TInputDevice_Xbox();
};

struct TInputDeviceXboxController : public TInputDevice_Xbox
{
protected:
	XINPUT_VIBRATION m_vibrationInfo;
	unsigned long m_dwSubType; // PC controller subtype from XInputGetCapabilities.

public:
	TInputDeviceXboxController(unsigned char bDevID, unsigned long dwPort, TIF_Input_Implement* lpInput);
	void Set(unsigned char bDevID, unsigned long dwPort, TIF_Input_Implement* lpInput);
	virtual bool Poll();
	virtual void UpdateState(TInputFrame* lpFrame);
	virtual TObjectState* GetObjectState(INPUT_OBJECT object, unsigned int ulIdentifier);
	virtual bool CanUnblock(TInputData& data);

	friend struct TXNAControllerManager;
	friend struct TIF_Input_Implement;
};

struct TXNAControllerManager
{
	TXNAControllerManager();
	virtual ~TXNAControllerManager();
	bool Init(TArray<TInputDevice*>& devices, TIF_Input* lpInput);
	void HandleDeviceChanges(TArray<TInputDevice*>& devices, TIF_Input* lpInput, void (*callback)(INPUT_DEVICE, unsigned char, bool));
	void PreAllocateDevices(TArray<TInputDevice*>& devices);

	unsigned int m_ulPortCount;
	unsigned int m_ulControllerState;
	unsigned int m_ulControllerInsertions;
	unsigned int m_ulControllerRemovals;
	unsigned char m_ulControllerStatus[XUSER_MAX_COUNT];
};

void TInputDeviceConvertThumbstickValue(short sThumbstickValueX, short sThumbstickValueY, float& thumbstickValueXOut, float& thumbstickValueYOut);

#endif
