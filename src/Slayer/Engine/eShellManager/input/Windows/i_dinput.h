#ifndef I_DINPUT_H
#define I_DINPUT_H

#include <windows.h>
#include <dinput.h>
#include "../i_xnainput.h"

struct TIF_Input_Implement : public TIF_Input
{
	friend void L_RemapControllers(TIF_Input_Implement* lpInput);
protected:
	TXNAControllerManager m_XNAControllerManager;
	unsigned short m_nControllers;

	bool InitKeyboard();
	bool InitMouse();
	bool InitControllers();
	void UpdateDebugKeys();

public:
	TIF_Input_Implement();
	virtual ~TIF_Input_Implement();
	virtual bool Init(void* lpvWindowHandle);
	virtual void Update(int lMinFrames);
	virtual unsigned int GetDebugKeys(unsigned char** lplpcKeys);
	virtual bool SetMotorSpeed(INPUT_DEVICE device, unsigned char bDevID, float rMotor1, float rMotor2);
	bool CreateController(const DIDEVICEINSTANCEA* lpddi);
};

struct TInputDevice_DI : public TInputDevice
{
protected:
	DIDEVCAPS m_caps;
	IDirectInputDevice8A* m_lpdid;
	GUID m_guidInstance;

	friend struct TIF_Input_Implement;
	friend void L_RemapControllers(TIF_Input_Implement* lpInput);

public:
	TInputDevice_DI(INPUT_DEVICE device, unsigned char bDevID, TIF_Input_Implement* lpInput, IDirectInputDevice8A* lpdid);
	virtual ~TInputDevice_DI();
	virtual bool Poll();
	GUID GetInstanceGUID() { return m_guidInstance; }
	void SetInstanceGUID(GUID guid) { m_guidInstance = guid; }
};

struct TInputDeviceKeyboard : public TInputDevice_DI
{
public:
	TInputDeviceKeyboard(unsigned char bDevID, TIF_Input_Implement* lpInput, IDirectInputDevice8A* lpdid);
	virtual bool Poll();
	virtual void UpdateState(TInputFrame* lpFrame);
	virtual TObjectState* GetObjectState(INPUT_OBJECT object, unsigned int ulIdentifier);
	virtual bool CanUnblock(TInputData& data);
};

struct TInputDeviceMouse : public TInputDevice_DI
{
public:
	TInputDeviceMouse(unsigned char bDevID, TIF_Input_Implement* lpInput, IDirectInputDevice8A* lpdid);
	virtual bool Poll();
	virtual void UpdateState(TInputFrame* lpFrame);
	virtual TObjectState* GetObjectState(INPUT_OBJECT object, unsigned int ulIdentifier);
	virtual bool CanUnblock(TInputData& data);
};

struct TInputDeviceController : public TInputDevice_DI
{
public:
	TInputDeviceController(unsigned char bDevID, TIF_Input_Implement* lpInput, IDirectInputDevice8A* lpdid);
	bool EnumAxes(const DIDEVICEOBJECTINSTANCEA* lpddoi);
	virtual bool Poll();
	virtual void UpdateState(TInputFrame* lpFrame);
	virtual TObjectState* GetObjectState(INPUT_OBJECT object, unsigned int ulIdentifier);
	virtual bool CanUnblock(TInputData& data);
};

#endif
