#include "input.h"
#include "Windows/i_dinput.h"
#include "../../../Standard/StdMem_Track.h"
#include <math.h>













TInputDevice_Xbox::TInputDevice_Xbox(INPUT_DEVICE device, unsigned char bDevID, TIF_Input_Implement* lpInput) : TInputDevice(device, bDevID, lpInput) // FUNCTION: SHH 0x10f46560
{
}

TInputDevice_Xbox::~TInputDevice_Xbox() // FUNCTION: SHH 0x10f46590
{
	m_hDevice = 0;
}


TInputDeviceXboxController::TInputDeviceXboxController(unsigned char bDevID, unsigned long dwPort, TIF_Input_Implement* lpInput) : TInputDevice_Xbox(INPUT_DEVICE_CONTROLLER, bDevID, lpInput), m_dwSubType(0) // FUNCTION: SHH 0x10f465c0
{



	SetDeadZone(0.4f);
	SetSaturationZone(0.88f);
	ZeroMemory(&m_vibrationInfo, sizeof(m_vibrationInfo));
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


void TInputDeviceXboxController::UpdateState(TInputFrame* lpFrame) // STUB: SHH 0x10f466f0 // Retail inlines the 7th TObjectState::Update in the button loop and omits the 4-byte MapChar temp on axes 0..4.
{
	if (!IsEnabled())
		return;

	TInputData& data = lpFrame->m_rgdEvents[m_device][m_bDevID];
	if (!m_dStates.Length())
		return;

	m_dStates.At(0).Update(TInputData::MapChar(data.CONTROLLER.m_rJoyLX));
	m_dStates.At(1).Update(TInputData::MapChar(data.CONTROLLER.m_rJoyLY));
	m_dStates.At(2).Update(TInputData::MapChar(data.CONTROLLER.m_rJoyLZ));
	m_dStates.At(3).Update(TInputData::MapChar(data.CONTROLLER.m_rJoyRX));
	m_dStates.At(4).Update(TInputData::MapChar(data.CONTROLLER.m_rJoyRY));
	m_dStates.At(5).Update(TInputData::MapChar(data.CONTROLLER.m_rJoyRZ));

	for (int i = CONTROLLER_AXES; i < m_dStates.Length(); i++)
	{
		m_dStates.At(i).Update(data.GetControllerButtonValue(i - CONTROLLER_AXES));
	}
}
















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

bool TInputDeviceXboxController::CanUnblock(TInputData& data) // FUNCTION: SHH 0x10f46c10 // The inline controller-button accessor contributes a larger frame in the PC object.
{
	for (int i = 0; i < CONTROLLER_BUTTONS; i++)
	{
		if (data.GetControllerButtonValue(i) > 0.0f)
			return false;
	}
	return true;
}










inline void TInputDeviceConvertThumbstickValue(short sThumbstickValueX, short sThumbstickValueY, float& thumbstickValueXOut, float& thumbstickValueYOut) // STUB: SHH 0x10f47e20 // Slots match retail; retail evaluates the x*x term before magnitude*magnitude in the ySquared subtraction.
{

	float axisX = static_cast<float>(sThumbstickValueX) * kThumbstickScale;
	float y = static_cast<float>(sThumbstickValueY) * kThumbstickScale;
	float magnitude = sqrtf(axisX * axisX + y * y);

	magnitude -= kThumbstickDeadZone;

	if (magnitude <= 0.0f)
	{
		thumbstickValueXOut = 0.0f;
		thumbstickValueYOut = 0.0f;
		return;
	}


	magnitude /= kThumbstickSaturation - kThumbstickDeadZone;

	if (magnitude > 1.0f)
		magnitude = 1.0f;


	float tangent = y / axisX;
	thumbstickValueXOut = sqrtf(magnitude * magnitude / (tangent * tangent + 1.0f));
	float ySquared = magnitude * magnitude - thumbstickValueXOut * thumbstickValueXOut;
	thumbstickValueYOut = sqrtf(ySquared < 0.0f ? -ySquared : ySquared);

	if (axisX < 0.0f)
		thumbstickValueXOut = -thumbstickValueXOut;
	if (y < 0.0f)
		thumbstickValueYOut = -thumbstickValueYOut;














	thumbstickValueXOut = ClampThumbstickAxis(thumbstickValueXOut);
	thumbstickValueYOut = ClampThumbstickAxis(thumbstickValueYOut);
}


bool TInputDeviceXboxController::Poll() // FUNCTION: SHH 0x10f46c60
{
	if (!IsEnabled())
		return false;

	TInputData* lpie = &m_rgEvents[m_lEvents++];
	lpie->ClearController();

	XINPUT_STATE xis;
	XInputGetState(m_bDevID, &xis);

	float stickX;
	float stickY;
	TInputDeviceConvertThumbstickValue(xis.Gamepad.sThumbLX, xis.Gamepad.sThumbLY, stickX, stickY);
	lpie->JoyLX(stickX);
	lpie->JoyLY(stickY);
	TInputDeviceConvertThumbstickValue(xis.Gamepad.sThumbRX, xis.Gamepad.sThumbRY, stickX, stickY);
	lpie->JoyRX(stickX);
	lpie->JoyRY(stickY);

	if (xis.Gamepad.wButtons & XINPUT_GAMEPAD_A)
		lpie->SetControllerButtonValue(0, 1.0f);
	if (xis.Gamepad.wButtons & XINPUT_GAMEPAD_B)
		lpie->SetControllerButtonValue(1, 1.0f);
	if (xis.Gamepad.wButtons & XINPUT_GAMEPAD_X)
		lpie->SetControllerButtonValue(2, 1.0f);
	if (xis.Gamepad.wButtons & XINPUT_GAMEPAD_Y)
		lpie->SetControllerButtonValue(3, 1.0f);

	if (m_dwSubType == XINPUT_DEVSUBTYPE_GAMEPAD)
	{
		if (xis.Gamepad.wButtons & XINPUT_GAMEPAD_LEFT_SHOULDER)
			lpie->SetControllerButtonValue(6, 1.0f);
		if (xis.Gamepad.wButtons & XINPUT_GAMEPAD_RIGHT_SHOULDER)
			lpie->SetControllerButtonValue(7, 1.0f);
		if (xis.Gamepad.bLeftTrigger > XINPUT_GAMEPAD_TRIGGER_THRESHOLD)
			lpie->SetControllerButtonValue(16, xis.Gamepad.bLeftTrigger / 255.0f);
		if (xis.Gamepad.bRightTrigger > XINPUT_GAMEPAD_TRIGGER_THRESHOLD)
			lpie->SetControllerButtonValue(17, xis.Gamepad.bRightTrigger / 255.0f);
		if (xis.Gamepad.wButtons & XINPUT_GAMEPAD_LEFT_THUMB)
			lpie->SetControllerButtonValue(10, 1.0f);
		if (xis.Gamepad.wButtons & XINPUT_GAMEPAD_RIGHT_THUMB)
			lpie->SetControllerButtonValue(11, 1.0f);
	}

	if (xis.Gamepad.wButtons & XINPUT_GAMEPAD_DPAD_UP)
		lpie->SetControllerButtonValue(12, 1.0f);
	else if (xis.Gamepad.wButtons & XINPUT_GAMEPAD_DPAD_DOWN)
		lpie->SetControllerButtonValue(13, 1.0f);

	if (xis.Gamepad.wButtons & XINPUT_GAMEPAD_DPAD_LEFT)
		lpie->SetControllerButtonValue(14, 1.0f);
	else if (xis.Gamepad.wButtons & XINPUT_GAMEPAD_DPAD_RIGHT)
		lpie->SetControllerButtonValue(15, 1.0f);

	if (xis.Gamepad.wButtons & XINPUT_GAMEPAD_START)
		lpie->SetControllerButtonValue(8, 1.0f);
	if (xis.Gamepad.wButtons & XINPUT_GAMEPAD_BACK)
		lpie->SetControllerButtonValue(9, 1.0f);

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

bool TXNAControllerManager::Init(TArray<TInputDevice*>& devices, TIF_Input* lpInput) // FUNCTION: SHH 0x10f470c0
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
		if (devices[i])
			return true;
	}

	devices.SetLength(0, 0);
	return false;
}

void TXNAControllerManager::PreAllocateDevices(TArray<TInputDevice *>& devices) // FUNCTION: SHH 0x10f47280
{
	for (unsigned int i = 0; i < unsigned(devices.Length()); i++)
	{
		if (!devices[i])
		{
			devices[i] = new TInputDeviceXboxController(0, 0, 0);
		}
	}
}







































void TXNAControllerManager::HandleDeviceChanges(TArray<TInputDevice*>& devices, TIF_Input* lpInput, void (*pCallback)(INPUT_DEVICE, unsigned char, bool)) // FUNCTION: SHH 0x10f47350
{
	m_ulControllerRemovals = 0;
	m_ulControllerInsertions = 0;
	XINPUT_CAPABILITIES caps;

	for (unsigned int dwPort = 0; dwPort < m_ulPortCount; dwPort++)
	{
		XINPUT_STATE inputState;
		if (XInputGetState(dwPort, &inputState) == ERROR_SUCCESS)
		{
			if (!m_ulControllerStatus[dwPort])
			{
				XInputGetCapabilities(dwPort, 0, &caps);
				ASSERTMSG(!devices[dwPort] || !devices[dwPort]->IsEnabled(), TString("Cannot add a device that is already connected (gamepad)"));

				TInputDeviceXboxController* pDevice = 0;
				if (!devices[dwPort])
				{
					pDevice = new TInputDeviceXboxController(dwPort, dwPort, static_cast<TIF_Input_Implement*>(lpInput));
					devices.At(dwPort) = pDevice;
				}
				else
				{
					pDevice = static_cast<TInputDeviceXboxController*>(devices.At(dwPort));
					pDevice->Set(dwPort, dwPort, static_cast<TIF_Input_Implement*>(lpInput));
				}

				pDevice->m_dwSubType = caps.SubType;
				m_ulControllerInsertions |= 1 << dwPort;
				m_ulControllerStatus[dwPort] = 1;

				if (pCallback)
					pCallback(INPUT_DEVICE_CONTROLLER, dwPort, true);
			}
		}
		else
		{
			if (m_ulControllerStatus[dwPort])
			{






				if (m_ulControllerStatus[dwPort] == 1)
				{
					m_ulControllerRemovals |= 1 << dwPort;
					ASSERTMSG(devices[dwPort] && devices[dwPort]->IsEnabled(), TString("Cannot remove an invalid device (gamepad)"));
					TInputDeviceXboxController* pDevice = static_cast<TInputDeviceXboxController*>(devices.At(dwPort));
					pDevice->Set(0, 0, 0);
					pDevice->m_dwSubType = 0;

					if (pCallback)
						pCallback(INPUT_DEVICE_CONTROLLER, dwPort, false);
				}
				m_ulControllerStatus[dwPort] = 0;
			}
		}
	}

	m_ulControllerState = m_ulControllerInsertions;
}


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
// FUNCTION: SHH 0x10f48860 ?SetAllocLength@?$TArray@UTObjectState@@@@QAEXH@Z
// FUNCTION: SHH 0x10f48aa0 ?SetAllocLength@?$TArray@PAUTInputDevice@@@@QAEXH@Z
// FUNCTION: SHH 0x10f48c50 ?Allocate@?$TArray@UTObjectState@@@@CAPAUTObjectState@@H@Z
// FUNCTION: SHH 0x10f48ca0 ?Allocate@?$TArray@PAUTInputDevice@@@@CAPAPAUTInputDevice@@H@Z
