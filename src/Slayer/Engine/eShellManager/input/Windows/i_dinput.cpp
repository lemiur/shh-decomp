// include: c:\slayer\PC\Slayer\standard
// include: c:\slayer\pc\slayer\engine\eshellmanager\input\windows\..
#include <input.h>
#include "i_dinput.h"
#include <circularqueue.h>
#include <mmsystem.h>
#include <limits.h>
#include "../../../../Standard/StdMem_Track.h"
#include "../../../../StdGlobal/EGInterface.h"
#include "../../../../StdGlobal/StdGlobalParams.h"
#include <stdio.h>
namespace
{
	const int MOUSE_AXES = 3;
	const int MOUSE_BUTTONS = 4;
	const LONG CONTROLLER_AXIS_RANGE = 1000;
	const unsigned char BUTTON_PRESSED = 0x80;
	const unsigned int DEBUG_KEY_FIRST_DELAY = 25;
	const unsigned int DEBUG_KEY_REPEAT_DELAY = 2;

	// GLOBAL: SHH 0x11df47c8
	HWND s_hWnd;
	// GLOBAL: SHH 0x11df47cc
	UINT s_uTimer;
	// GLOBAL: SHH 0x11df47d0
	IDirectInput8A* s_lpdi;
	static int s_fUpdating;
	// GLOBAL: SHH 0x11df47d8
	TCircularQueue<unsigned char, MAX_INPUT_FRAMES> s_debugKeyQueue;
	// GLOBAL: SHH 0x11df4824
	unsigned char s_lastDebugKey;
	// GLOBAL: SHH 0x11df4828
	unsigned int s_debugKeyDelay;
	// GLOBAL: SHH 0x11df482c
	unsigned int s_keyHoldFrames[MAX_NUM_KEYS];
	// GLOBAL: SHH 0x11df4c2c
	unsigned int s_nDebugKeys;
	// GLOBAL: SHH 0x11df4c30
	unsigned char s_debugKeys[MAX_INPUT_FRAMES];
}
void L_RemapControllers(TIF_Input_Implement* lpInput) // STUB: SHH 0x10f48cf0 // Controller remapping still differs in enumeration and fallback control flow.
{
	HKEY hKey = 0;
	if (RegOpenKeyExA(HKEY_CURRENT_USER, "SOFTWARE\\Konami\\Silent Hill Homecoming\\1.0", 0, KEY_READ, &hKey) == ERROR_SUCCESS)
	{
		char szGuid[MAX_PATH];
		DWORD dwType;
		DWORD dwSize = MAX_PATH;
		if (RegQueryValueExA(hKey, "InstanceGUID", 0, &dwType, (LPBYTE)szGuid, &dwSize) == ERROR_SUCCESS)
		{
			wchar_t* pWideGuid = 0;
			pWideGuid = new wchar_t[dwSize + 1];
			swprintf(pWideGuid, sizeof(pWideGuid), L"%S", szGuid);
			GUID guid;
			if (CLSIDFromString(pWideGuid, &guid) == NOERROR)
			{
				for (unsigned int i = 0; i < lpInput->m_nControllers; ++i)
				{
					TInputDeviceController* lpController = static_cast<TInputDeviceController*>(lpInput->m_rgdlpDevices[INPUT_DEVICE_CONTROLLER][i]);
					GUID devGuid = lpController->m_guidInstance;
					if (IsEqualGUID(devGuid, guid))
					{
						if (i != 0)
						{
							TInputDeviceController* lpFirst = static_cast<TInputDeviceController*>(lpInput->m_rgdlpDevices[INPUT_DEVICE_CONTROLLER][0]);
							lpInput->m_rgdlpDevices[INPUT_DEVICE_CONTROLLER][0] = lpController;
							lpInput->m_rgdlpDevices[INPUT_DEVICE_CONTROLLER][i] = lpFirst;
							unsigned char bOldId = lpFirst->m_bDevID;
							lpFirst->m_bDevID = lpController->m_bDevID;
							lpController->m_bDevID = bOldId;
						}
						break;
					}
				}
			}
			delete[] pWideGuid;
		}
		RegCloseKey(hKey);
	}
}













































































































void CALLBACK InputTimerProc(UINT uTimer, UINT, DWORD_PTR dwUser, DWORD_PTR, DWORD_PTR) // FUNCTION: SHH 0x10f48f90 // Verify the timer and window referents.
{
	if (uTimer != s_uTimer || IsIconic(s_hWnd))
		return;
	TIF_Input_Implement* lpInput = reinterpret_cast<TIF_Input_Implement*>(dwUser);
	// The retail callback validates the input pointer without polling.
	ASSERT(lpInput);
}










BOOL CALLBACK CreateControllers(const DIDEVICEINSTANCEA* lpddi, void* lpv) // FUNCTION: SHH 0x10f48ff0 // Verify the controller enumeration callback's assertion referent.
{
	TIF_Input_Implement* lpInput = static_cast<TIF_Input_Implement*>(lpv);
	ASSERT(lpInput);
	return lpInput->CreateController(lpddi);
}



BOOL CALLBACK EnumAxesCallback(const DIDEVICEOBJECTINSTANCEA* lpddoi, void* lpv) // FUNCTION: SHH 0x10f49040 // Verify the axis callback's assertion referent.
{
	TInputDeviceController* lpidc = static_cast<TInputDeviceController*>(lpv);
	ASSERT(lpidc);
	return lpidc->EnumAxes(lpddoi);
}

BOOL CALLBACK EnumEffectsCallback(const DIEFFECTINFOA*, void* lpv) // FUNCTION: SHH 0x10f49090 // Verify the effect callback's assertion referent.
{
	IDirectInputDevice8A* device = static_cast<IDirectInputDevice8A*>(lpv);
	ASSERT(device);
	return DIENUM_STOP;
}




BOOL CALLBACK EnumEffectsCallback(const DIDEVICEOBJECTINSTANCEA* lpddoi, void* lpv) // FUNCTION: SHH 0x10f490e0 // Verify the effect-object callback's assertion referent.
{
	TInputDeviceController* lpidc = static_cast<TInputDeviceController*>(lpv);
	ASSERT(lpidc);
	// The original effect-object callback delegates to the axis enumerator.
	return lpidc->EnumAxes(lpddoi);
}

TIF_Input* Input_ConstructInterface() // FUNCTION: SHH 0x10f49130 // Verify the engine allocator expansion.
{
	return new TIF_Input_Implement;
}

TIF_Input_Implement::TIF_Input_Implement() // FUNCTION: SHH 0x10f491b0 // Verify the XInput manager member offset.
{
	m_nControllers = 0;
}

TIF_Input_Implement::~TIF_Input_Implement() // FUNCTION: SHH 0x10f49220 // Verify the unit-local DirectInput and timer referents.
{
	if (s_uTimer)
		timeKillEvent(s_uTimer);
	s_uTimer = 0;
	if (s_lpdi)
	{
		s_lpdi->Release();
		s_lpdi = 0;
	}
}


















bool TIF_Input_Implement::CreateController(const DIDEVICEINSTANCEA* lpddi) // STUB: SHH 0x10f492d0 // retail copies guidInstance through a 16-byte temp at -0x34 before the member store (frame 0x30 vs 0x20): a by-value GUID setter or helper, name unknown
{
	if (m_nControllers < XUSER_MAX_COUNT)
	{
		IDirectInputDevice8A* lpdid;
		HRESULT hr = s_lpdi->CreateDevice(lpddi->guidInstance, &lpdid, 0);
		if (hr != DI_OK || !lpdid)
			return true;

		hr = lpdid->SetDataFormat(&c_dfDIJoystick);
		if (hr != DI_OK)
		{
			lpdid->Release();
			return true;
		}

		hr = lpdid->SetCooperativeLevel(s_hWnd, DISCL_EXCLUSIVE | DISCL_FOREGROUND);
		if (hr != DI_OK)
		{
			lpdid->Release();
			return true;
		}

		TInputDeviceController* lpDevice = new TInputDeviceController(static_cast<unsigned char>(m_nControllers), this, lpdid);
		ASSERT(lpDevice);
		lpDevice->m_guidInstance = lpddi->guidInstance;
		++m_nControllers;
		lpDevice->m_caps.dwSize = sizeof(lpDevice->m_caps);
		lpDevice->m_lpdid->GetCapabilities(&lpDevice->m_caps);
		m_rgdlpDevices[INPUT_DEVICE_CONTROLLER].Add(lpDevice);
		return true;
	}
	return false;
}

bool TIF_Input_Implement::InitKeyboard() // FUNCTION: SHH 0x10f494e0
{
	IDirectInputDevice8A* lpdid;
	HRESULT hr = s_lpdi->CreateDevice(GUID_SysKeyboard, &lpdid, 0);
	if (hr != DI_OK)
	{
		Warning(WARNING_Programming, TString("CreateDevice"));
		return false;
	}

	hr = lpdid->SetDataFormat(&c_dfDIKeyboard);
	if (hr != DI_OK)
	{
		Warning(WARNING_Programming, TString("SetDataFormat"));
		return false;
	}

	hr = lpdid->SetCooperativeLevel(s_hWnd, DISCL_NONEXCLUSIVE | DISCL_FOREGROUND);
	if (hr != DI_OK)
	{
		Warning(WARNING_Programming, TString("SetCooperativeLevel"));
		return false;
	}

	lpdid->Acquire();
	m_rgdlpDevices[INPUT_DEVICE_KEYBOARD].Add(new TInputDeviceKeyboard(0, this, lpdid));
	return true;
}

bool TIF_Input_Implement::InitMouse() // FUNCTION: SHH 0x10f497c0
{
	IDirectInputDevice8A* lpdid;
	HRESULT hr = s_lpdi->CreateDevice(GUID_SysMouse, &lpdid, 0);
	if (hr != DI_OK)
	{
		Warning(WARNING_Programming, TString("CreateDevice"));
		return false;
	}

	hr = lpdid->SetDataFormat(&c_dfDIMouse);
	if (hr != DI_OK)
	{
		Warning(WARNING_Programming, TString("SetDataFormat"));
		return false;
	}

	hr = lpdid->SetCooperativeLevel(s_hWnd, DISCL_NONEXCLUSIVE | DISCL_FOREGROUND);
	if (hr != DI_OK)
	{
		Warning(WARNING_Programming, TString("SetCooperativeLevel"));
		return false;
	}

	lpdid->Acquire();
	m_rgdlpDevices[INPUT_DEVICE_MOUSE].Add(new TInputDeviceMouse(0, this, lpdid));
	return true;
}

bool TIF_Input_Implement::InitControllers() // FUNCTION: SHH 0x10f49aa0
{
	if (IStandard->base.pIF->pStaticParams->useDirectInputAPI)
	{
		HRESULT hr = s_lpdi->EnumDevices(DI8DEVCLASS_GAMECTRL, CreateControllers, this, DIEDFL_ATTACHEDONLY);
		if (hr != DI_OK)
		{
			Warning(WARNING_Programming, TString("EnumDevices"));
			return false;
		}
		L_RemapControllers(this);
		TInputDeviceController* lpDevice;
		for (unsigned int i = 0; i < m_nControllers; ++i)
		{
			lpDevice = static_cast<TInputDeviceController*>(m_rgdlpDevices[INPUT_DEVICE_CONTROLLER][i]);















			ASSERT(lpDevice);
			lpDevice->m_lpdid->EnumObjects(EnumAxesCallback, lpDevice, DIDFT_AXIS);
			hr = lpDevice->m_lpdid->EnumEffects(EnumEffectsCallback, lpDevice, DIEFT_CONSTANTFORCE);
			lpDevice->m_lpdid->Acquire();
		}
	}
	return true;
}

bool TIF_Input_Implement::Init(void* lpvWindowHandle) // FUNCTION: SHH 0x10f49c90
{
	s_hWnd = static_cast<HWND>(lpvWindowHandle);
	HRESULT hr = DirectInput8Create(GetModuleHandleA(0), DIRECTINPUT_VERSION, IID_IDirectInput8A, (void**)&s_lpdi, 0);
	if (hr != DI_OK)
	{
		Warning(WARNING_Programming, TString("DirectInput8Create"));
		return false;
	}
	InitKeyboard();
	InitMouse();
	if (!IStandard->base.pIF->pStaticParams->useDirectInputAPI)
	{
		if (m_XNAControllerManager.Init(m_rgdlpDevices[INPUT_DEVICE_CONTROLLER], this))
			IStandard->base.pIF->pStaticParams->useDirectInputAPI = false;
		else
			IStandard->base.pIF->pStaticParams->useDirectInputAPI = true;
	}
	InitControllers();
	s_uTimer = timeSetEvent(16, 0, InputTimerProc, (DWORD_PTR)this, TIME_PERIODIC);
	if (!s_uTimer)
		Warning(WARNING_Programming, TString("Input could not initialize polling timer for keyboard"));
	return TIF_Input::Init(lpvWindowHandle);
}

void TIF_Input_Implement::UpdateDebugKeys() // FUNCTION: SHH 0x10f49ed0 // Verify the debug queue and its inlined reset.
{
	s_nDebugKeys = s_debugKeyQueue.GetItemCount();
	for (unsigned int i = 0; i < s_nDebugKeys; ++i)
		s_debugKeys[i] = s_debugKeyQueue[i];
	s_debugKeyQueue.Clear(false);
}

void TIF_Input_Implement::Update(int lMinFrames) // FUNCTION: SHH 0x10f49f60
{
	s_fUpdating = 1;
	TIF_Input::Update(lMinFrames);
	UpdateDebugKeys();
	if (!IStandard->base.pIF->pStaticParams->useDirectInputAPI)
		m_XNAControllerManager.HandleDeviceChanges(m_rgdlpDevices[INPUT_DEVICE_CONTROLLER], this, m_pCallback);
	s_fUpdating = 0;
}

































unsigned int TIF_Input_Implement::GetDebugKeys(unsigned char** lplpcKeys) // FUNCTION: SHH 0x10f49fe0 // Verify the debug buffer and count referents.
{
	ASSERT(lplpcKeys);
	if (s_nDebugKeys)
		*lplpcKeys = s_debugKeys;
	else
		*lplpcKeys = 0;
	return s_nDebugKeys;
}

bool TIF_Input_Implement::SetMotorSpeed(INPUT_DEVICE device, unsigned char bDevID, float rMotor1, float rMotor2) // FUNCTION: SHH 0x10f4a040
{
	if (device != INPUT_DEVICE_CONTROLLER || bDevID == INPUT_DEVICE_INVALID ||
		bDevID >= m_rgdlpDevices[device].Length() || !m_rgdlpDevices[device][bDevID])
		return false;

	TInputDeviceXboxController* lpController = static_cast<TInputDeviceXboxController*>(m_rgdlpDevices[device].At(bDevID));








	ASSERT(lpController);
	if (rMotor1 < 0.0)
		rMotor1 = 0.0f;
	if (rMotor1 > 1.0)
		rMotor1 = 1.0f;
	lpController->m_vibrationInfo.wLeftMotorSpeed = static_cast<WORD>(rMotor1 * static_cast<double>(USHRT_MAX));
	if (rMotor2 < 0.0)
		rMotor2 = 0.0f;
	if (rMotor2 > 1.0)
		rMotor2 = 1.0f;
	lpController->m_vibrationInfo.wRightMotorSpeed = static_cast<WORD>(rMotor2 * static_cast<double>(USHRT_MAX));

	if (XInputSetState(lpController->m_bDevID, &lpController->m_vibrationInfo) != ERROR_SUCCESS)
		return false;
	return true;
}

TInputDevice_DI::TInputDevice_DI(INPUT_DEVICE device, unsigned char bDevID, TIF_Input_Implement* lpInput, IDirectInputDevice8A* lpdid) // FUNCTION: SHH 0x10f4a1d0 // Verify the DirectInput device layout and base constructor.
	: TInputDevice(device, bDevID, lpInput), m_lpdid(lpdid)
{
}

TInputDevice_DI::~TInputDevice_DI() // FUNCTION: SHH 0x10f4a210 // Verify the COM calls and unwind state.
{
	if (m_lpdid)
	{
		m_lpdid->Unacquire();
		m_lpdid->Release();
	}
	m_lpdid = 0;
}






















bool TInputDevice_DI::Poll() // FUNCTION: SHH 0x10f4a2b0 // Verify the poll assertion at the documented PC source line.
{
	ASSERT(m_lpdid);
	HRESULT hr = m_lpdid->Poll();
	if (hr != DI_OK && hr != DI_NOEFFECT)
	{
		m_lpdid->Acquire();
		hr = m_lpdid->Poll();
		if (hr != DI_OK && hr != DI_NOEFFECT)
			return false;
	}
	return true;
}

TInputDeviceKeyboard::TInputDeviceKeyboard(unsigned char bDevID, TIF_Input_Implement* lpInput, IDirectInputDevice8A* lpdid) // FUNCTION: SHH 0x10f4a370 // Verify the default object-state construction.
	: TInputDevice_DI(INPUT_DEVICE_KEYBOARD, bDevID, lpInput, lpdid)
{
	m_dStates.SetLength(MAX_NUM_KEYS, TObjectState());
}

void TInputDeviceKeyboard::UpdateState(TInputFrame* lpFrame) // FUNCTION: SHH 0x10f4a400
{
	for (int i = 0; i < m_dStates.Length(); ++i)
	{
		m_dStates[i].Update(lpFrame->m_rgdEvents[m_device][m_bDevID].IsKeyDown(static_cast<unsigned char>(i)) != 0);
	}
}

TObjectState* TInputDeviceKeyboard::GetObjectState(INPUT_OBJECT object, unsigned int ulIdentifier) // FUNCTION: SHH 0x10f4a520 // Verify the array accessor expansion.
{
	if (object >= INPUT_OBJECT_COUNT)
		return 0;
	if (ulIdentifier >= MAX_NUM_KEYS)
		return 0;
	return &m_dStates[ulIdentifier];
}

bool TInputDeviceKeyboard::CanUnblock(TInputData& data) // FUNCTION: SHH 0x10f4a560 // Verify the inline key test and loop frame.
{
	for (int i = 0; i < MAX_NUM_KEYS; ++i)
	{
		if (data.IsKeyDown(static_cast<unsigned char>(i)) && i != DIK_CAPITAL)
			return false;
	}
	return true;
}

bool TInputDeviceKeyboard::Poll() // FUNCTION: SHH 0x10f4a5e0
{
	if (!TInputDevice_DI::Poll())
		return false;
	if (m_lEvents >= MAX_INPUT_FRAMES)
		return true;

	unsigned char keyState[MAX_NUM_KEYS];
	m_lpdid->GetDeviceState(sizeof(keyState), keyState);
	TInputData* lpData = &m_rgEvents[m_lEvents++];
	lpData->Clear();
	if (GetKeyState(VK_CAPITAL) & 1)
		keyState[DIK_CAPITAL] = BUTTON_PRESSED;
	else
		keyState[DIK_CAPITAL] = 0;

	for (int i = 0; i < MAX_NUM_KEYS; ++i)
	{
		// The original shifts the masked key state before converting it to bool.
		lpData->SetKeyState(static_cast<unsigned char>(i), (keyState[i] & BUTTON_PRESSED) >> 4);
	}

	unsigned int minFrames = UINT_MAX;
	unsigned char key;
	for (int i = 0; i < MAX_NUM_KEYS; ++i)
	{
		if (keyState[i] & BUTTON_PRESSED)
		{
			++s_keyHoldFrames[i];
			if (i == DIK_LSHIFT || i == DIK_RSHIFT || i == DIK_LCONTROL || i == DIK_RCONTROL)
				continue;
			if (minFrames > s_keyHoldFrames[i])
			{
				minFrames = s_keyHoldFrames[i];
				key = static_cast<unsigned char>(i);
			}
		}
		else
			s_keyHoldFrames[i] = 0;
	}

	if (s_debugKeyDelay > 0)
		--s_debugKeyDelay;
	if (minFrames == UINT_MAX)
		return true;
	if (minFrames == 1 || (key == s_lastDebugKey && s_debugKeyDelay == 0))
	{
		s_lastDebugKey = key;
		s_debugKeyQueue.Add(key);
		s_debugKeyDelay = minFrames == 1 ? DEBUG_KEY_FIRST_DELAY : DEBUG_KEY_REPEAT_DELAY;
	}
	return true;
}

TInputDeviceMouse::TInputDeviceMouse(unsigned char bDevID, TIF_Input_Implement* lpInput, IDirectInputDevice8A* lpdid) // FUNCTION: SHH 0x10f4a870 // Verify the default object-state construction.
	: TInputDevice_DI(INPUT_DEVICE_MOUSE, bDevID, lpInput, lpdid)
{
	m_dStates.SetLength(MOUSE_AXES + MOUSE_BUTTONS, TObjectState());
}

void TInputDeviceMouse::UpdateState(TInputFrame* lpFrame) // STUB: SHH 0x10f4a900 // each Update(float) site reserves its extra 4-byte slot above the this/param pair in ours, below it in retail (frame 0x48 vs 0x44); At(0..2) instead of [] does not move it
{
	TInputData& data = lpFrame->m_rgdEvents[m_device][m_bDevID];
	m_dStates[0].Update(static_cast<float>(data.MOUSE.lAxisX));
	m_dStates[1].Update(static_cast<float>(data.MOUSE.lAxisY));
	m_dStates[2].Update(static_cast<float>(data.MOUSE.lAxisZ));

	for (int i = MOUSE_AXES; i < m_dStates.Length(); ++i)
	{
		m_dStates.At(i).Update((data.MOUSE.ulButtons & (1 << (i - MOUSE_AXES))) != 0);

	}
}

TObjectState* TInputDeviceMouse::GetObjectState(INPUT_OBJECT object, unsigned int ulIdentifier) // FUNCTION: SHH 0x10f4ab40 // Verify the array accessor expansion.
{
	if (object >= INPUT_OBJECT_COUNT)
		return 0;
	if (object == INPUT_OBJECT_AXIS)
	{
		if (ulIdentifier > MOUSE_AXES - 1)
			return 0;
		return &m_dStates[ulIdentifier];
	}
	// BUG: The original also accepts the button index one past the end.
	if (ulIdentifier > MOUSE_BUTTONS)
		return 0;
	return &m_dStates[ulIdentifier + MOUSE_AXES];
}

bool TInputDeviceMouse::CanUnblock(TInputData& data) // FUNCTION: SHH 0x10f4abb0 // Verify the boolean return branch.
{
	if (data.MOUSE.ulButtons)
		return false;
	return true;
}

bool TInputDeviceMouse::Poll() // FUNCTION: SHH 0x10f4abd0
{
	DIMOUSESTATE diMouseState;
	MemSet(&diMouseState, 0, sizeof(diMouseState));
	if (!TInputDevice_DI::Poll())
		return false;
	if (m_lEvents >= MAX_INPUT_FRAMES)
		return true;

	TInputData* lpData = &m_rgEvents[m_lEvents++];
	lpData->Clear();
	m_lpdid->GetDeviceState(sizeof(diMouseState), &diMouseState);
	lpData->MOUSE.lAxisX = diMouseState.lX;
	lpData->MOUSE.lAxisY = diMouseState.lY;
	lpData->MOUSE.lAxisZ = diMouseState.lZ;
	lpData->MOUSE.ulButtons = 0;
	for (int i = 0; i < MOUSE_BUTTONS; ++i)
	{
		if (diMouseState.rgbButtons[i] & BUTTON_PRESSED)
			lpData->MOUSE.ulButtons |= 1 << i;
	}
	return true;
}

TInputDeviceController::TInputDeviceController(unsigned char bDevID, TIF_Input_Implement* lpInput, IDirectInputDevice8A* lpdid) // FUNCTION: SHH 0x10f4ace0 // Verify the zone setters and default object-state construction.
	: TInputDevice_DI(INPUT_DEVICE_CONTROLLER, bDevID, lpInput, lpdid)
{
	SetDeadZone(0.1f);
	SetSaturationZone(0.85f);
	m_dStates.SetLength(CONTROLLER_AXES + CONTROLLER_BUTTONS, TObjectState());
}

bool TInputDeviceController::EnumAxes(const DIDEVICEOBJECTINSTANCEA* lpddoi) // FUNCTION: SHH 0x10f4ada0 // Verify the DirectInput property frames.
{
	DIPROPRANGE range;
	range.diph.dwSize = sizeof(range);
	range.diph.dwHeaderSize = sizeof(range.diph);
	range.diph.dwHow = DIPH_BYID;
	range.diph.dwObj = lpddoi->dwType;
	range.lMin = -CONTROLLER_AXIS_RANGE;
	range.lMax = CONTROLLER_AXIS_RANGE;
	if (FAILED(m_lpdid->SetProperty(DIPROP_RANGE, &range.diph)))
		return false;

	DIPROPDWORD deadZone;
	deadZone.diph.dwSize = sizeof(deadZone);
	deadZone.diph.dwHeaderSize = sizeof(deadZone.diph);
	deadZone.diph.dwHow = DIPH_BYID;
	deadZone.diph.dwObj = lpddoi->dwType;
	deadZone.dwData = CONTROLLER_AXIS_RANGE;
	if (FAILED(m_lpdid->SetProperty(DIPROP_DEADZONE, &deadZone.diph)))
		return false;
	return true;
}

void TInputDeviceController::UpdateState(TInputFrame* lpFrame) // STUB: SHH 0x10f4ae60 // Recover the Joy accessors and final inlined state update.
{
	const TInputData& data = lpFrame->m_rgdEvents[m_device][m_bDevID];
	m_dStates.At(0).Update(TInputData::MapChar(data.CONTROLLER.m_rJoyLX));
	m_dStates.At(1).Update(TInputData::MapChar(data.CONTROLLER.m_rJoyLY));
	m_dStates.At(2).Update(TInputData::MapChar(data.CONTROLLER.m_rJoyLZ));
	m_dStates.At(3).Update(TInputData::MapChar(data.CONTROLLER.m_rJoyRX));
	m_dStates.At(4).Update(TInputData::MapChar(data.CONTROLLER.m_rJoyRY));
	m_dStates.At(5).Update(TInputData::MapChar(data.CONTROLLER.m_rJoyRZ));

	for (int i = CONTROLLER_AXES; i < m_dStates.Length(); ++i)
		m_dStates.At(i).Update(data.GetControllerButtonValue(i - CONTROLLER_AXES));
}

TObjectState* TInputDeviceController::GetObjectState(INPUT_OBJECT object, unsigned int ulIdentifier) // FUNCTION: SHH 0x10f4b2d0 // Verify the array accessor expansion.
{
	if (object >= INPUT_OBJECT_COUNT)
		return 0;
	if (object == INPUT_OBJECT_AXIS)
	{
		if (ulIdentifier >= CONTROLLER_AXES)
			return 0;
		return &m_dStates[ulIdentifier];
	}
	if (ulIdentifier >= CONTROLLER_BUTTONS)
		return 0;
	return &m_dStates[ulIdentifier + CONTROLLER_AXES];
}

bool TInputDeviceController::CanUnblock(TInputData& data) // FUNCTION: SHH 0x10f4b340
{
	for (int i = 0; i < CONTROLLER_BUTTONS; ++i)
	{
		if (data.GetControllerButtonValue(i) > 0.0f)
			return false;
	}
	return true;
}

bool TInputDeviceController::Poll() // STUB: SHH 0x10f4b390 // The axis normalization frame and local slots still differ.
{
	DIJOYSTATE diJoyState;
	MemSet(&diJoyState, 0, sizeof(diJoyState));
	if (!TInputDevice_DI::Poll())
		return false;
	if (m_lEvents >= MAX_INPUT_FRAMES)
		return true;
	TInputData* lpData = &m_rgEvents[m_lEvents++];
	lpData->ClearController();
	m_lpdid->GetDeviceState(sizeof(diJoyState), &diJoyState);
	float rX = (float)((float)diJoyState.lX / 1000.0);
	float rY = (float)((float)-diJoyState.lY / 1000.0);
	float rZ = (float)((float)diJoyState.lZ / 1000.0);
	float rRx = (float)((float)diJoyState.lRx / 1000.0);
	float rRy = (float)((float)-diJoyState.lRy / 1000.0);
	float rRz = (float)((float)diJoyState.lRz / 1000.0);
	AdjustValueToZones(rX);
	AdjustValueToZones(rY);
	AdjustValueToZones(rZ);
	AdjustValueToZones(rRx);
	AdjustValueToZones(rRy);
	AdjustValueToZones(rRz);
	lpData->JoyLX(rX);
	lpData->JoyLY(rY);
	lpData->JoyLZ(rZ);
	lpData->JoyRX(rRx);
	lpData->JoyRY(rRy);
	lpData->JoyRZ(rRz);
	for (int i = 0; i < 32; ++i)
	{
		if (diJoyState.rgbButtons[i] & BUTTON_PRESSED)
			lpData->SetControllerButtonValue(i, 1.0f);
	}
	if ((diJoyState.rgdwPOV[0] <= 4500 && diJoyState.rgdwPOV[0] >= 0) || (diJoyState.rgdwPOV[0] >= 31500 && diJoyState.rgdwPOV[0] < 36000))
		lpData->SetControllerButtonValue(28, 1.0f);
	else if (diJoyState.rgdwPOV[0] <= 22500 && diJoyState.rgdwPOV[0] >= 13500)
		lpData->SetControllerButtonValue(29, 1.0f);
	else if (diJoyState.rgdwPOV[0] >= 22500 && diJoyState.rgdwPOV[0] <= 31500)
		lpData->SetControllerButtonValue(30, 1.0f);
	else if (diJoyState.rgdwPOV[0] >= 4500 && diJoyState.rgdwPOV[0] <= 13500)
		lpData->SetControllerButtonValue(31, 1.0f);
	return true;
}
// FUNCTION: SHH 0x10f4c1b0 _IsEqualGUID
// FUNCTION: SHH 0x10f4c2f0 ??_GTIF_Input_Implement@@UAEPAXI@Z // Verify the generated deleting destructor.
// FUNCTION: SHH 0x10f4c330 ??_ETInputDevice_DI@@UAEPAXI@Z // Verify the generated deleting destructor.
// FUNCTION: SHH 0x10f4c370 ??_GTInputDeviceKeyboard@@UAEPAXI@Z // Verify the generated deleting destructor.
// FUNCTION: SHH 0x10f4c550 ??_GTInputDeviceMouse@@UAEPAXI@Z // Verify the generated deleting destructor.
// FUNCTION: SHH 0x10f4c590 ??_ETInputDeviceController@@UAEPAXI@Z // Verify the generated deleting destructor.

// FUNCTION: SHH 0x10f4c720 ?Add@?$TArray@PAUTInputDevice@@@@QAEHABQAUTInputDevice@@@Z
// FUNCTION: SHH 0x10f4c880 ?MoveToNewBuffer@?$TArray@PAUTInputDevice@@@@AAEXXZ

template int TArray<TInputDevice*>::Add(TInputDevice* const&);
template void TArray<TInputDevice*>::MoveToNewBuffer();

template TCircularQueue<unsigned char, 60>::TCircularQueue();
template void TCircularQueue<unsigned char, 60>::Add(const unsigned char&);
template unsigned char& TCircularQueue<unsigned char, 60>::operator[](int);
