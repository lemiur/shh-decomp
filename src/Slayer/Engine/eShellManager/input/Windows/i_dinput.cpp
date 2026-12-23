// include: c:\slayer\PC
// include: c:\slayer\pc\slayer\engine\eshellmanager\input\windows\..
#include <input.h>
#include "i_dinput.h"
#include "Slayer\standard\circularqueue.h"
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

	// One object: retail stores these in declaration order with the queue's constructor call between them, which
	// separate statics would not give. The map does not name it, so the names are invented.
	// GLOBAL: SHH 0x11df47c8
	struct TDirectInputState
	{
		HWND m_hWnd;
		UINT m_uTimer;
		IDirectInput8A* m_lpdi;
		int m_fUpdating;
		TCircularQueue<unsigned char, MAX_INPUT_FRAMES> m_debugKeyQueue;
		unsigned char m_lastDebugKey;
		unsigned int m_debugKeyDelay;
		unsigned int m_keyHoldFrames[MAX_NUM_KEYS];
		unsigned int m_nDebugKeys;
		unsigned char m_debugKeys[MAX_INPUT_FRAMES];
	};
	static TDirectInputState s_state;


}
void L_RemapControllers(TIF_Input_Implement* lpInput) // FUNCTION: SHH 0x10f48cf0
{
	HKEY hKey = 0;
	if (RegOpenKeyExA(HKEY_CURRENT_USER, "SOFTWARE\\Konami\\Silent Hill Homecoming\\1.0", 0, KEY_READ, &hKey) == ERROR_SUCCESS)
	{
		char szGuid[MAX_PATH];
		DWORD dwValueType;
		DWORD cbData = MAX_PATH;
		if (RegQueryValueExA(hKey, "InstanceGUID", 0, &dwValueType, (LPBYTE)szGuid, &cbData) == ERROR_SUCCESS)
		{
			wchar_t* pWideGuid = 0;
			pWideGuid = new wchar_t[cbData + 1];
			swprintf(pWideGuid, sizeof(pWideGuid), L"%S", szGuid); // R36: the original passes the pointer's size (4) as the buffer count.
			GUID guid;
			if (CLSIDFromString(pWideGuid, &guid) == NOERROR)
			{
				for (unsigned int i = 0; i < lpInput->m_nControllers; ++i)
				{
					TInputDeviceController* lpController = static_cast<TInputDeviceController*>(lpInput->m_rgdlpDevices[INPUT_DEVICE_CONTROLLER][i]);
					if (IsEqualGUID(lpController->GetInstanceGUID(), guid))
					{
						if (i != 0)
						{
							TInputDeviceController* lpFirst = static_cast<TInputDeviceController*>(lpInput->m_rgdlpDevices[INPUT_DEVICE_CONTROLLER][0]);
							lpInput->m_rgdlpDevices[INPUT_DEVICE_CONTROLLER][0] = lpController;
							lpInput->m_rgdlpDevices[INPUT_DEVICE_CONTROLLER][i] = lpFirst;
							unsigned char bOldId = lpFirst->GetID();
							lpFirst->SetID(lpController->GetID());
							lpController->SetID(bOldId);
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












































































































// Timer callback that Windows calls about every 16 ms. It no longer polls any device; it only checks its input
// pointer, and not even that while the game is minimized.
void CALLBACK InputTimerProc(UINT uTimer, UINT, DWORD_PTR dwUser, DWORD_PTR, DWORD_PTR) // FUNCTION: SHH 0x10f48f90 // Verify the timer and window referents.
{
	if (uTimer != s_state.m_uTimer || IsIconic(s_state.m_hWnd))
		return;
	TIF_Input_Implement* lpInput = reinterpret_cast<TIF_Input_Implement*>(dwUser);
	// The retail callback validates the input pointer without polling.
	ASSERT(lpInput);
}








// DirectInput calls this for each connected game controller, and it opens the controller. Returning false ends
// the search.
BOOL CALLBACK CreateControllers(const DIDEVICEINSTANCEA* lpddi, void* lpv) // FUNCTION: SHH 0x10f48ff0 // Verify the controller enumeration callback's assertion referent.
{
	TIF_Input_Implement* lpInput = static_cast<TIF_Input_Implement*>(lpv);
	ASSERT(lpInput);
	return lpInput->CreateController(lpddi);
}

// DirectInput calls this for each axis of a controller, and it sets the axis up. Returning false ends the
// search.
BOOL CALLBACK EnumAxesCallback(const DIDEVICEOBJECTINSTANCEA* lpddoi, void* lpv) // FUNCTION: SHH 0x10f49040 // Verify the axis callback's assertion referent.
{
	TInputDeviceController* lpidc = static_cast<TInputDeviceController*>(lpv);
	ASSERT(lpidc);
	return lpidc->EnumAxes(lpddoi);
}
// Ends the search at the first force feedback effect. Nothing uses the result.
BOOL CALLBACK EnumEffectsCallback(const DIEFFECTINFOA*, void* lpv) // FUNCTION: SHH 0x10f49090 // Verify the effect callback's assertion referent.
{
	IDirectInputDevice8A* device = static_cast<IDirectInputDevice8A*>(lpv);
	ASSERT(device);
	return DIENUM_STOP;
}



// Sets up an axis, like EnumAxesCallback(). Nothing passes this version to DirectInput.
BOOL CALLBACK EnumEffectsCallback(const DIDEVICEOBJECTINSTANCEA* lpddoi, void* lpv) // FUNCTION: SHH 0x10f490e0 // Verify the effect-object callback's assertion referent.
{
	TInputDeviceController* lpidc = static_cast<TInputDeviceController*>(lpv);
	ASSERT(lpidc);
	// The original effect-object callback delegates to the axis enumerator.
	return lpidc->EnumAxes(lpddoi);
}
// Creates the input system for Windows, which reads the devices through DirectInput and XInput.
TIF_Input* Input_ConstructInterface() // FUNCTION: SHH 0x10f49130 // Verify the engine allocator expansion.
{
	return new TIF_Input_Implement;
}
// Starts without any controllers; Init() finds the devices.
TIF_Input_Implement::TIF_Input_Implement() // FUNCTION: SHH 0x10f491b0 // Verify the XInput manager member offset.
{
	m_nControllers = 0;
}
// Stops the timer and releases DirectInput. The base class deletes the devices.
TIF_Input_Implement::~TIF_Input_Implement() // FUNCTION: SHH 0x10f49220 // Verify the unit-local DirectInput and timer referents.
{
	if (s_state.m_uTimer)
		timeKillEvent(s_state.m_uTimer);
	s_state.m_uTimer = 0;
	if (s_state.m_lpdi)
	{
		s_state.m_lpdi->Release();
		s_state.m_lpdi = 0;
	}
}















// Opens a game controller through DirectInput. Returns false once there are four, which ends the search. A
// controller that cannot be opened is skipped.
bool TIF_Input_Implement::CreateController(const DIDEVICEINSTANCEA* lpddi) // FUNCTION: SHH 0x10f492d0
{
	if (m_nControllers < XUSER_MAX_COUNT)
	{
		TInputDeviceController* lpDevice;
		IDirectInputDevice8A* lpdid;
		HRESULT hr = s_state.m_lpdi->CreateDevice(lpddi->guidInstance, &lpdid, 0);
		if (hr != DI_OK || !lpdid)
			return true;

		hr = lpdid->SetDataFormat(&c_dfDIJoystick);
		if (hr != DI_OK)
		{
			lpdid->Release();
			return true;
		}

		hr = lpdid->SetCooperativeLevel(s_state.m_hWnd, DISCL_EXCLUSIVE | DISCL_FOREGROUND);
		if (hr != DI_OK)
		{
			lpdid->Release();
			return true;
		}

		lpDevice = new TInputDeviceController(static_cast<unsigned char>(m_nControllers), this, lpdid);
		ASSERT(lpDevice);
		lpDevice->SetInstanceGUID(lpddi->guidInstance);
		++m_nControllers;
		lpDevice->m_caps.dwSize = sizeof(lpDevice->m_caps);
		lpDevice->m_lpdid->GetCapabilities(&lpDevice->m_caps);
		m_rgdlpDevices[INPUT_DEVICE_CONTROLLER].Add(lpDevice);
		return true;
	}
	return false;
}
// Opens the keyboard. It is read only while the game window has the focus. Returns false on failure.
bool TIF_Input_Implement::InitKeyboard() // FUNCTION: SHH 0x10f494e0
{
	IDirectInputDevice8A* lpdid;
	HRESULT hr = s_state.m_lpdi->CreateDevice(GUID_SysKeyboard, &lpdid, 0);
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

	hr = lpdid->SetCooperativeLevel(s_state.m_hWnd, DISCL_NONEXCLUSIVE | DISCL_FOREGROUND);
	if (hr != DI_OK)
	{
		Warning(WARNING_Programming, TString("SetCooperativeLevel"));
		return false;
	}

	lpdid->Acquire();
	m_rgdlpDevices[INPUT_DEVICE_KEYBOARD].Add(new TInputDeviceKeyboard(0, this, lpdid));
	return true;
}
// Opens the mouse. It is read only while the game window has the focus. Returns false on failure.
bool TIF_Input_Implement::InitMouse() // FUNCTION: SHH 0x10f497c0
{
	IDirectInputDevice8A* lpdid;
	HRESULT hr = s_state.m_lpdi->CreateDevice(GUID_SysMouse, &lpdid, 0);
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

	hr = lpdid->SetCooperativeLevel(s_state.m_hWnd, DISCL_NONEXCLUSIVE | DISCL_FOREGROUND);
	if (hr != DI_OK)
	{
		Warning(WARNING_Programming, TString("SetCooperativeLevel"));
		return false;
	}

	lpdid->Acquire();
	m_rgdlpDevices[INPUT_DEVICE_MOUSE].Add(new TInputDeviceMouse(0, this, lpdid));
	return true;
}
// Finds the game controllers through DirectInput. Does nothing if XInput is in use.
bool TIF_Input_Implement::InitControllers() // FUNCTION: SHH 0x10f49aa0
{
	if (IStandard->base.pIF->pStaticParams->useDirectInputAPI)
	{
		HRESULT hr = s_state.m_lpdi->EnumDevices(DI8DEVCLASS_GAMECTRL, CreateControllers, this, DIEDFL_ATTACHEDONLY);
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
// Opens keyboard, mouse and controllers. Uses DirectInput for controllers if XInput finds none.
bool TIF_Input_Implement::Init(void* lpvWindowHandle) // FUNCTION: SHH 0x10f49c90
{
	s_state.m_hWnd = static_cast<HWND>(lpvWindowHandle);
	HRESULT hr = DirectInput8Create(GetModuleHandleA(0), DIRECTINPUT_VERSION, IID_IDirectInput8A, (void**)&s_state.m_lpdi, 0);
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
	s_state.m_uTimer = timeSetEvent(16, 0, InputTimerProc, (DWORD_PTR)this, TIME_PERIODIC);
	if (!s_state.m_uTimer)
		Warning(WARNING_Programming, TString("Input could not initialize polling timer for keyboard"));
	return TIF_Input::Init(lpvWindowHandle);
}
// Hands the keys that were typed since the last update to GetDebugKeys().
void TIF_Input_Implement::UpdateDebugKeys() // FUNCTION: SHH 0x10f49ed0 // Verify the debug queue and its inlined reset.
{
	s_state.m_nDebugKeys = s_state.m_debugKeyQueue.GetItemCount();
	for (unsigned int i = 0; i < s_state.m_nDebugKeys; ++i)
		s_state.m_debugKeys[i] = s_state.m_debugKeyQueue[i];
	s_state.m_debugKeyQueue.Clear(false);
}
// Reads all devices for this frame and checks whether an XInput controller was plugged in or removed.
void TIF_Input_Implement::Update(int lMinFrames) // FUNCTION: SHH 0x10f49f60
{
	s_state.m_fUpdating = 1;
	TIF_Input::Update(lMinFrames);
	UpdateDebugKeys();
	if (!IStandard->base.pIF->pStaticParams->useDirectInputAPI)
		m_XNAControllerManager.HandleDeviceChanges(m_rgdlpDevices[INPUT_DEVICE_CONTROLLER], this, m_pCallback);
	s_state.m_fUpdating = 0;
}































// Returns how many keys were typed for the console in this frame, and points lplpcKeys to their DIK_* codes, or
// to null if there are none.
unsigned int TIF_Input_Implement::GetDebugKeys(unsigned char** lplpcKeys) // FUNCTION: SHH 0x10f49fe0 // Verify the debug buffer and count referents.
{
	ASSERT(lplpcKeys);
	if (s_state.m_nDebugKeys)
		*lplpcKeys = s_state.m_debugKeys;
	else
		*lplpcKeys = 0;
	return s_state.m_nDebugKeys;
}
// Sets the left and right rumble motor of an XInput controller, each from 0 to 1. False on failure.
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
// Wraps a DirectInput device that is already open; the destructor releases it.
TInputDevice_DI::TInputDevice_DI(INPUT_DEVICE device, unsigned char bDevID, TIF_Input_Implement* lpInput, IDirectInputDevice8A* lpdid) // FUNCTION: SHH 0x10f4a1d0 // Verify the DirectInput device layout and base constructor.
	: TInputDevice(device, bDevID, lpInput), m_lpdid(lpdid)
{
}
// Gives the device back to Windows and releases it.
TInputDevice_DI::~TInputDevice_DI() // FUNCTION: SHH 0x10f4a210 // Verify the COM calls and unwind state.
{
	if (m_lpdid)
	{
		m_lpdid->Unacquire();
		m_lpdid->Release();
	}
	m_lpdid = 0;
}




















// Gets fresh data from the device. If it was lost, for example to another window, it is acquired again first.
// Returns false if that fails.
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
// Keeps one state per key, 256 in total.
TInputDeviceKeyboard::TInputDeviceKeyboard(unsigned char bDevID, TIF_Input_Implement* lpInput, IDirectInputDevice8A* lpdid) // FUNCTION: SHH 0x10f4a370 // Verify the default object-state construction.
	: TInputDevice_DI(INPUT_DEVICE_KEYBOARD, bDevID, lpInput, lpdid)
{
	m_dStates.SetLength(MAX_NUM_KEYS, TObjectState());
}
// Updates for each key how many frames it has been held down or released.
void TInputDeviceKeyboard::UpdateState(TInputFrame* lpFrame) // FUNCTION: SHH 0x10f4a400
{
	for (int i = 0; i < m_dStates.Length(); ++i)
	{
		m_dStates[i].Update(lpFrame->m_rgdEvents[m_device][m_bDevID].IsKeyDown(static_cast<unsigned char>(i)) != 0);
	}
}
// Returns the state of the key with the given DIK_* code, or null if the code is out of range.
TObjectState* TInputDeviceKeyboard::GetObjectState(INPUT_OBJECT object, unsigned int ulIdentifier) // FUNCTION: SHH 0x10f4a520 // Verify the array accessor expansion.
{
	if (object >= INPUT_OBJECT_COUNT)
		return 0;
	if (ulIdentifier >= MAX_NUM_KEYS)
		return 0;
	return &m_dStates[ulIdentifier];
}
// Returns true once no key is held down. Caps Lock does not count, because it reports its toggle state.
bool TInputDeviceKeyboard::CanUnblock(TInputData& data) // FUNCTION: SHH 0x10f4a560 // Verify the inline key test and loop frame.
{
	for (int i = 0; i < MAX_NUM_KEYS; ++i)
	{
		if (data.IsKeyDown(static_cast<unsigned char>(i)) && i != DIK_CAPITAL)
			return false;
	}
	return true;
}
// Reads the keyboard for one frame and queues newly pressed or repeated keys for the console.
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
			++s_state.m_keyHoldFrames[i];
			if (i == DIK_LSHIFT || i == DIK_RSHIFT || i == DIK_LCONTROL || i == DIK_RCONTROL)
				continue;
			if (minFrames > s_state.m_keyHoldFrames[i])
			{
				minFrames = s_state.m_keyHoldFrames[i];
				key = static_cast<unsigned char>(i);
			}
		}
		else
			s_state.m_keyHoldFrames[i] = 0;
	}

	if (s_state.m_debugKeyDelay > 0)
		--s_state.m_debugKeyDelay;
	if (minFrames == UINT_MAX)
		return true;
	if (minFrames == 1 || (key == s_state.m_lastDebugKey && s_state.m_debugKeyDelay == 0))
	{
		s_state.m_lastDebugKey = key;
		s_state.m_debugKeyQueue.Add(key);
		s_state.m_debugKeyDelay = minFrames == 1 ? DEBUG_KEY_FIRST_DELAY : DEBUG_KEY_REPEAT_DELAY;
	}
	return true;
}
// Keeps one state for each of the three axes and four buttons.
TInputDeviceMouse::TInputDeviceMouse(unsigned char bDevID, TIF_Input_Implement* lpInput, IDirectInputDevice8A* lpdid) // FUNCTION: SHH 0x10f4a870 // Verify the default object-state construction.
	: TInputDevice_DI(INPUT_DEVICE_MOUSE, bDevID, lpInput, lpdid)
{
	m_dStates.SetLength(MOUSE_AXES + MOUSE_BUTTONS, TObjectState());
}
// Updates the state of the three axes and four buttons from the first frame.
void TInputDeviceMouse::UpdateState(TInputFrame* lpFrame) // FUNCTION: SHH 0x10f4a900
{
	TInputData& data = lpFrame->m_rgdEvents[m_device][m_bDevID];
	m_dStates[0].Update(static_cast<float>(data.MOUSE.lAxisX));
	m_dStates[1].Update(static_cast<float>(data.MOUSE.lAxisY));
	m_dStates[2].Update(static_cast<float>(data.MOUSE.lAxisZ));

	for (int i = MOUSE_AXES; i < m_dStates.Length(); ++i)
	{
		m_dStates[i].Update(data.IsMouseButtonDown(i - MOUSE_AXES));

	}
}
// Returns the state of an axis (0 to 2) or a button, or null if the number is out of range.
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
// Returns true once no mouse button is held down.
bool TInputDeviceMouse::CanUnblock(TInputData& data) // FUNCTION: SHH 0x10f4abb0 // Verify the boolean return branch.
{
	if (data.MOUSE.ulButtons)
		return false;
	return true;
}
// Reads mouse movement, wheel and buttons for one frame. Returns false if the mouse is not available.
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
// Starts with a dead zone of 10 percent; the full value is reached at 85 percent of the way.
TInputDeviceController::TInputDeviceController(unsigned char bDevID, TIF_Input_Implement* lpInput, IDirectInputDevice8A* lpdid) // FUNCTION: SHH 0x10f4ace0 // Verify the zone setters and default object-state construction.
	: TInputDevice_DI(INPUT_DEVICE_CONTROLLER, bDevID, lpInput, lpdid)
{
	SetDeadZone(0.1f);
	SetSaturationZone(0.85f);
	m_dStates.SetLength(CONTROLLER_AXES + CONTROLLER_BUTTONS, TObjectState());
}
// Sets an axis to a range of -1000 to 1000 with a dead zone of 10 percent. Returns false on failure.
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
// Updates the state of the 6 axes and 32 buttons from the first frame.
void TInputDeviceController::UpdateState(TInputFrame* lpFrame) // FUNCTION: SHH 0x10f4ae60
{
	const TInputData& data = lpFrame->m_rgdEvents[m_device][m_bDevID];
	m_dStates[0].Update(data.JoyLX());
	m_dStates[1].Update(data.JoyLY());
	m_dStates[2].Update(data.JoyLZ());
	m_dStates[3].Update(data.JoyRX());
	m_dStates[4].Update(data.JoyRY());
	m_dStates[5].Update(data.JoyRZ());

	for (int i = CONTROLLER_AXES; i < m_dStates.Length(); ++i)
		m_dStates[i].Update(data.GetControllerButtonValue(i - CONTROLLER_AXES));
}
// Returns the state of an axis (0 to 5) or a button (0 to 31), or null if the number is out of range.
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
// Returns true once no button is held down; the sticks do not count.
bool TInputDeviceController::CanUnblock(TInputData& data) // FUNCTION: SHH 0x10f4b340
{
	for (int i = 0; i < CONTROLLER_BUTTONS; ++i)
	{
		if (data.GetControllerButtonValue(i) > 0.0f)
			return false;
	}
	return true;
}
// Reads sticks and buttons for one frame. The direction pad becomes buttons 28 to 31.
bool TInputDeviceController::Poll() // FUNCTION: SHH 0x10f4b390
{
	DIJOYSTATE dijs;
	MemSet(&dijs, 0, sizeof(dijs));
	if (!TInputDevice_DI::Poll())
		return false;
	if (m_lEvents >= MAX_INPUT_FRAMES)
		return true;
	TInputData* lpie = &m_rgEvents[m_lEvents++];
	lpie->ClearController();
	m_lpdid->GetDeviceState(sizeof(dijs), &dijs);
	float lx = (float)((float)dijs.lX / 1000.0);
	float ly = (float)((float)-dijs.lY / 1000.0);
	float lz = (float)((float)dijs.lZ / 1000.0);
	float rx = (float)((float)dijs.lRx / 1000.0);
	float ry = (float)((float)-dijs.lRy / 1000.0);
	float rz = (float)((float)dijs.lRz / 1000.0);
	AdjustValueToZones(lx);
	AdjustValueToZones(ly);
	AdjustValueToZones(lz);
	AdjustValueToZones(rx);
	AdjustValueToZones(ry);
	AdjustValueToZones(rz);
	lpie->JoyLX(lx);
	lpie->JoyLY(ly);
	lpie->JoyLZ(lz);
	lpie->JoyRX(rx);
	lpie->JoyRY(ry);
	lpie->JoyRZ(rz);
	for (int i = 0; i < 32; ++i)
	{
		if (dijs.rgbButtons[i] & BUTTON_PRESSED)
			lpie->SetControllerButtonValue(i, 1.0f);
	}
	if ((dijs.rgdwPOV[0] <= 4500 && dijs.rgdwPOV[0] >= 0) || (dijs.rgdwPOV[0] >= 31500 && dijs.rgdwPOV[0] < 36000))
		lpie->SetControllerButtonValue(28, 1.0f);
	else if (dijs.rgdwPOV[0] <= 22500 && dijs.rgdwPOV[0] >= 13500)
		lpie->SetControllerButtonValue(29, 1.0f);
	else if (dijs.rgdwPOV[0] >= 22500 && dijs.rgdwPOV[0] <= 31500)
		lpie->SetControllerButtonValue(30, 1.0f);
	else if (dijs.rgdwPOV[0] >= 4500 && dijs.rgdwPOV[0] <= 13500)
		lpie->SetControllerButtonValue(31, 1.0f);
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







