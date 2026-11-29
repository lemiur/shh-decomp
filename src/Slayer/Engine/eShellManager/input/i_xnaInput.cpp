#include "input.h"
#include "xbox/i_xinput.h"
#include "../../../Standard/StdMem_Track.h"
#include <math.h>
// flags: /Oi












TInputDevice_Xbox::TInputDevice_Xbox(INPUT_DEVICE device, unsigned char bDevID, TIF_Input_Implement* lpInput) : TInputDevice(device, bDevID, lpInput) // FUNCTION: SHH 0x10f46560
{
}

TInputDevice_Xbox::~TInputDevice_Xbox() // FUNCTION: SHH 0x10f46590
{
	m_hDevice = 0;
}


TInputDeviceXboxController::TInputDeviceXboxController(unsigned char bDevID, unsigned long dwPort, TIF_Input_Implement* lpInput) : TInputDevice_Xbox(INPUT_DEVICE_CONTROLLER, bDevID, lpInput), m_dwSubType(0) // STUB: SHH 0x10f465c0 // PC initialization of TObjectState and the vibration members still differs.
{



	SetDeadZone(0.4f);
	SetSaturationZone(0.88f);
	TObjectState state;
	m_dStates.SetLength(CONTROLLER_AXES + CONTROLLER_BUTTONS, state);
}
void TInputDeviceXboxController::Set(unsigned char bDevID, unsigned long dwPort, TIF_Input_Implement* lpInput) // FUNCTION: SHH 0x10f46690
{
	m_device = INPUT_DEVICE_CONTROLLER;
	m_bDevID = bDevID;
	m_lpInput = lpInput;
	m_lEvents = 0;
	ClearEvents();
	MemSet(m_rgEvents, 0, sizeof(m_rgEvents));
}


// STUB: SHH 0x10f466f0 // Input frame updates still need the original axis mapping and TObjectState update helpers. (void TInputDeviceXboxController::UpdateState(TInputFrame* lpFrame))
















static const float kThumbstickScale = 1.0f / 32767.0f;
static const float kThumbstickDeadZone = 0.24f;
static const float kThumbstickSaturation = 0.98f;

static inline float LimitThumbstickLower(float value)
{
	if (value > -1.0f)
		return value;
	else
		return -1.0f;
}

static inline float LimitThumbstickUpper(float value)
{
	if (value < 1.0f)
		return value;
	else
		return 1.0f;
}

static inline float ClampThumbstickAxis(float value)
{
	return LimitThumbstickUpper(LimitThumbstickLower(value));
}

bool TInputDeviceXboxController::CanUnblock(TInputData& data) // STUB: SHH 0x10f46c10 // The inline controller-button accessor contributes a larger frame in the PC object.
{
	for (int i = 0; i < CONTROLLER_BUTTONS; i++)
	{
		if (data.GetControllerButtonValue(i) > 0.0f)
			return false;
	}
	return true;
}










void TInputDeviceConvertThumbstickValue(short sThumbstickValueX, short sThumbstickValueY, float& thumbstickValueXOut, float& thumbstickValueYOut) // STUB: SHH 0x10f47e20 // The recovered clamp and dead zones have the retail extent, with different local slots and floating-point evaluation order.
{

	float axisX = static_cast<float>(sThumbstickValueX) * kThumbstickScale;
	float y = static_cast<float>(sThumbstickValueY) * kThumbstickScale;
	float radius = sqrtf(axisX * axisX + y * y);

	radius -= kThumbstickDeadZone;

	if (radius <= 0.0f)
	{
		thumbstickValueXOut = 0.0f;
		thumbstickValueYOut = 0.0f;
		return;
	}


	radius /= kThumbstickSaturation - kThumbstickDeadZone;

	if (radius > 1.0f)
		radius = 1.0f;


	float ratio = y / axisX;
	thumbstickValueXOut = sqrtf(radius * radius / (ratio * ratio + 1.0f));
	float ySquared = radius * radius - thumbstickValueXOut * thumbstickValueXOut;
	thumbstickValueYOut = sqrtf(ySquared < 0.0f ? -ySquared : ySquared);

	if (axisX < 0.0f)
		thumbstickValueXOut = -thumbstickValueXOut;
	if (y < 0.0f)
		thumbstickValueYOut = -thumbstickValueYOut;














	thumbstickValueXOut = ClampThumbstickAxis(thumbstickValueXOut);
	thumbstickValueYOut = ClampThumbstickAxis(thumbstickValueYOut);
}


bool TInputDeviceXboxController::Poll() // STUB: SHH 0x10f46c60 // The remaining input staging and inline mapping order differ from the retail poll path.
{
	if (!IsEnabled())
		return false;

	TInputData* data = &m_rgEvents[m_lEvents++];
	data->ClearController();

	XINPUT_STATE xis;
	XInputGetState(m_bDevID, &xis);

	float stickX;
	float stickY;
	TInputDeviceConvertThumbstickValue(xis.Gamepad.sThumbLX, xis.Gamepad.sThumbLY, stickX, stickY);
	data->JoyLX(stickX);
	data->JoyLY(stickY);
	TInputDeviceConvertThumbstickValue(xis.Gamepad.sThumbRX, xis.Gamepad.sThumbRY, stickX, stickY);
	data->JoyRX(stickX);
	data->JoyRY(stickY);

	if (xis.Gamepad.wButtons & XINPUT_GAMEPAD_A)
		data->SetControllerButtonValue(0, 1.0f);
	if (xis.Gamepad.wButtons & XINPUT_GAMEPAD_B)
		data->SetControllerButtonValue(1, 1.0f);
	if (xis.Gamepad.wButtons & XINPUT_GAMEPAD_X)
		data->SetControllerButtonValue(2, 1.0f);
	if (xis.Gamepad.wButtons & XINPUT_GAMEPAD_Y)
		data->SetControllerButtonValue(3, 1.0f);

	if (m_dwSubType == XINPUT_DEVSUBTYPE_GAMEPAD)
	{
		if (xis.Gamepad.wButtons & XINPUT_GAMEPAD_LEFT_SHOULDER)
			data->SetControllerButtonValue(6, 1.0f);
		if (xis.Gamepad.wButtons & XINPUT_GAMEPAD_RIGHT_SHOULDER)
			data->SetControllerButtonValue(7, 1.0f);
		if (xis.Gamepad.bLeftTrigger > XINPUT_GAMEPAD_TRIGGER_THRESHOLD)
			data->SetControllerButtonValue(16, xis.Gamepad.bLeftTrigger / 255.0f);
		if (xis.Gamepad.bRightTrigger > XINPUT_GAMEPAD_TRIGGER_THRESHOLD)
			data->SetControllerButtonValue(17, xis.Gamepad.bRightTrigger / 255.0f);
		if (xis.Gamepad.wButtons & XINPUT_GAMEPAD_LEFT_THUMB)
			data->SetControllerButtonValue(10, 1.0f);
		if (xis.Gamepad.wButtons & XINPUT_GAMEPAD_RIGHT_THUMB)
			data->SetControllerButtonValue(11, 1.0f);
	}

	if (xis.Gamepad.wButtons & XINPUT_GAMEPAD_DPAD_UP)
		data->SetControllerButtonValue(12, 1.0f);
	else if (xis.Gamepad.wButtons & XINPUT_GAMEPAD_DPAD_DOWN)
		data->SetControllerButtonValue(13, 1.0f);

	if (xis.Gamepad.wButtons & XINPUT_GAMEPAD_DPAD_LEFT)
		data->SetControllerButtonValue(14, 1.0f);
	else if (xis.Gamepad.wButtons & XINPUT_GAMEPAD_DPAD_RIGHT)
		data->SetControllerButtonValue(15, 1.0f);

	if (xis.Gamepad.wButtons & XINPUT_GAMEPAD_START)
		data->SetControllerButtonValue(8, 1.0f);
	if (xis.Gamepad.wButtons & XINPUT_GAMEPAD_BACK)
		data->SetControllerButtonValue(9, 1.0f);

	return true;
}






























































































































TXNAControllerManager::TXNAControllerManager() // FUNCTION: SHH 0x10f47030
	: m_ulPortCount(XUSER_MAX_COUNT), m_ulControllerState(0), m_ulControllerInsertions(0), m_ulControllerRemovals(0)
{

	for (unsigned int port = 0; port < XUSER_MAX_COUNT; port++)
		m_ulControllerStatus[port] = 0;
}

TXNAControllerManager::~TXNAControllerManager() // FUNCTION: SHH 0x10f470a0
{
}



















































void TXNAControllerManager::PreAllocateDevices(TArray<TInputDevice *>& devices) // STUB: SHH 0x10f47280 // The original device-allocation exception frame and staged reference remain open.
{

	for (unsigned int i = 0; i < unsigned(devices.Length()); i++)
	{
		TInputDevice* const& device = devices.At(i);
		if (!device)
			{
			TInputDeviceXboxController* controller = new TInputDeviceXboxController(0, 0, 0);
			devices.At(i) = controller;
		}
	}
}







bool TXNAControllerManager::Init(TArray<TInputDevice*>& devices, TIF_Input* lpInput) // STUB: SHH 0x10f470c0 // The device reference and allocation unwind temporaries occupy different PC stack slots.
{
	devices.SetLength(m_ulPortCount, 0);
	m_ulControllerState = 0;
	for (unsigned int i = 0; i < XUSER_MAX_COUNT; i++)
		m_ulControllerStatus[i] = 0;

	for (unsigned int port = 0; port < m_ulPortCount; port++)
	{
		XINPUT_STATE InputState;
		if (XInputGetState(port, &InputState) == ERROR_SUCCESS)
		{
			XINPUT_CAPABILITIES xic;
			DWORD result = XInputGetCapabilities(port, XINPUT_FLAG_GAMEPAD, &xic);
			TInputDeviceXboxController* controller = new TInputDeviceXboxController(port, port, static_cast<TIF_Input_Implement*>(lpInput));
			controller->m_dwSubType = xic.SubType;
			devices.At(port) = controller;
			m_ulControllerState |= 1 << port;
			m_ulControllerStatus[port] = 1;
		}
		else
		{
			devices.At(port) = 0;
		}
	}

	for (unsigned int i = 0; i < XUSER_MAX_COUNT; i++)
	{
		TInputDevice* const& device = devices.At(i);
		if (device)
			return true;
	}

	devices.SetLength(0, 0);
	return false;
}

// STUB: SHH 0x10f47350 // PC hot-plug state and callback ordering remain open.


// Compiler-generated in this object:
// FUNCTION: SHH 0x10f47c40 ??_ETInputDevice_Xbox@@UAEPAXI@Z
// FUNCTION: SHH 0x10f47c80 ??_GTInputDeviceXboxController@@UAEPAXI@Z
// FUNCTION: SHH 0x10f481f0 ??_ETXNAControllerManager@@UAEPAXI@Z

TObjectState* TInputDeviceXboxController::GetObjectState(INPUT_OBJECT object, unsigned int ulIdentifier) // FUNCTION: SHH 0x10f46b90
{
	if (object >= INPUT_OBJECT_COUNT)
		return 0;
	if (object == INPUT_OBJECT_AXIS)
	{
		if (ulIdentifier >= CONTROLLER_AXES)
			return 0;
		return &m_dStates.At(ulIdentifier);
	}

	if (ulIdentifier >= CONTROLLER_BUTTONS)
		return 0;
	if (!m_dStates.Length())
		return 0;
	return &m_dStates.At(ulIdentifier + CONTROLLER_AXES);
}
// FUNCTION: SHH 0x10f48230 ?SetLength@?$TArray@UTObjectState@@@@QAEXHABUTObjectState@@@Z
// FUNCTION: SHH 0x10f48340 ?SetLength@?$TArray@PAUTInputDevice@@@@QAEXHABQAUTInputDevice@@@Z
// FUNCTION: SHH 0x10f48440 ?At@?$TArray@UTObjectState@@@@QAEAAUTObjectState@@H@Z
// FUNCTION: SHH 0x10f48530 ?Erase@?$TArray@UTObjectState@@@@QAEXPAUTObjectState@@0@Z
// FUNCTION: SHH 0x10f48640 ?Expand@?$TArray@UTObjectState@@@@AAEXH@Z
// FUNCTION: SHH 0x10f486e0 ?Erase@?$TArray@PAUTInputDevice@@@@QAEXPAPAUTInputDevice@@0@Z
// FUNCTION: SHH 0x10f487c0 ?Expand@?$TArray@PAUTInputDevice@@@@AAEXH@Z
// STUB: SHH 0x10f48860 ?SetAllocLength@?$TArray@UTObjectState@@@@QAEXH@Z // The shared TArray state-buffer resize differs on allocation and copying.
// STUB: SHH 0x10f48aa0 ?SetAllocLength@?$TArray@PAUTInputDevice@@@@QAEXH@Z // The shared TArray device-pointer resize differs on allocation and copying.
// STUB: SHH 0x10f48c50 ?Allocate@?$TArray@UTObjectState@@@@CAPAUTObjectState@@H@Z // The shared TArray state allocator emits a different allocation expression.
// STUB: SHH 0x10f48ca0 ?Allocate@?$TArray@PAUTInputDevice@@@@CAPAPAUTInputDevice@@H@Z // The shared TArray device-pointer allocator emits a different allocation expression.
