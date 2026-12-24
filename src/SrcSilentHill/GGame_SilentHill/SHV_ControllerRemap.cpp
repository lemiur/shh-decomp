#include "SHV_ControllerRemap.h"
#include "InstanceManager.h"
#include "StdArchive.h"
#include "CommandManager.h"
#include "StdAssert.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../SrcCore/GCore/MouseCursor.h"
#include "SHV_CharClassNames.h"
#define INPUT_STREAM_INVALID INPUT_STREAM_COUNT // the PC remap assertion uses the past-the-end stream value, as in CommandManager.cpp
namespace
{
	enum
	{
		COMMAND_FORWARD = 0,
		COMMAND_BACKWARD = 1,
		COMMAND_RIGHT = 3,
		COMMAND_LEFT = 2,
		COMMAND_ROLL = 34,
		COMMAND_STALK = 7,
		COMMAND_KICK = 5,
		COMMAND_PUNCH = 4,
		COMMAND_CLIMB_UP = 63,
		COMMAND_EXT_6 = 29,
		COMMAND_EXT_5 = 28,
		COMMAND_RELOAD = 10,
		COMMAND_BLOCK = 8,
		COMMAND_USE = 9,
		COMMAND_EXT_3 = 26,
		COMMAND_RIGHT_THUMBSTICK_BUTTON = 68,
		COMMAND_JUMP = 6,
		COMMAND_CAMERA_X = 19,
		COMMAND_CAMERA_Y = 20,
		COMMAND_SHOWHUD = 37,
		COMMAND_PC_UNK79 = 79,
		COMMAND_PC_UNK80 = 80,
		COMMAND_PC_UNK89 = 89,
		COMMAND_PC_UNK90 = 90,
		COMMAND_PC_UNK91 = 91,
		COMMAND_PC_UNK92 = 92,
		COMMAND_INVENTORY = 11,
		COMMAND_GAME_START = 22,
		COMMAND_EXT_1 = 24,
		COMMAND_UI_STICK_UP = 44,
		COMMAND_UI_STICK_DOWN = 45,
		COMMAND_UI_STICK_RIGHT = 43,
		COMMAND_UI_STICK_LEFT = 42,
		COMMAND_UI_SELECT = 46,
		COMMAND_UI_X = 54,
		COMMAND_UI_BACK = 49,
		COMMAND_UI_TABNEXT = 50,
		COMMAND_UI_TABPREV = 51,
		COMMAND_UI_Y = 55,
		COMMAND_UI_START = 48,
		COMMAND_SKIP_CUTSCENE = 69,
		COMMAND_INVALID = 93,
		REMAPPABLE_STREAMS = 2
	};
}
void TSilentHillControllerBinding::Create(unsigned char command, unsigned char stream, unsigned char device,
	unsigned char deviceID, unsigned char object, unsigned char binding) // FUNCTION: SHH 0x10e1fa80
{
	m_command = command;
	m_stream = stream;
	m_defaultDevice = device;
	m_currentDevice = device;
	m_previousDevice = device;
	m_defaultDeviceID = deviceID;
	m_currentDeviceID = deviceID;
	m_previousDeviceID = deviceID;
	m_defaultObject = object;
	m_currentObject = object;
	m_previousObject = object;
	m_defaultBinding = binding;
	m_currentBinding = binding;
	m_previousBinding = binding;
}
bool TSilentHillControllerBinding::Serialize(TArchive& arch) // FUNCTION: SHH 0x10e1fb10
{
	arch << m_command;
	arch << m_stream;
	arch << m_currentDevice;
	arch << m_defaultDevice;
	arch << m_previousDevice;
	arch << m_currentDeviceID;
	arch << m_defaultDeviceID;
	arch << m_previousDeviceID;
	arch << m_currentObject;
	arch << m_previousObject;
	arch << m_defaultObject;
	arch << m_currentBinding;
	arch << m_defaultBinding;
	arch << m_previousBinding;

	return arch.errorMessage == 0;
}
void TSilentHillControllerBinding::ClearBinding() // FUNCTION: SHH 0x10e1fc40
{
	m_previousDevice = m_currentDevice;
	m_currentDevice = m_defaultDevice;
	m_previousDeviceID = m_currentDeviceID;
	m_currentDeviceID = m_defaultDeviceID;
	m_previousObject = m_currentObject;
	m_currentObject = m_defaultObject;
	m_previousBinding = m_currentBinding;
	m_currentBinding = m_defaultBinding;
}
void TSilentHillControllerBinding::UpdateBinding(unsigned char device, unsigned char deviceID,
	unsigned char object, unsigned char binding) // FUNCTION: SHH 0x10e1fcb0
{
	m_previousDevice = m_currentDevice;
	m_currentDevice = device;
	m_previousDeviceID = m_currentDeviceID;
	m_currentDeviceID = deviceID;
	m_previousObject = m_currentObject;
	m_currentObject = object;
	m_previousBinding = m_currentBinding;
	m_currentBinding = binding;
}
INSTANCE_IMPLEMENT(ISilentHillControllerRemapManager, IEntity) // FUNCTION: SHH 0x10e1fd20 // FUNCTION: SHH 0x10e1fd30 // FUNCTION: SHH 0x10e1fd40 // FUNCTION: SHH 0x10e1fd50 // FUNCTION: SHH 0x10e1fd60
ISilentHillControllerRemapManager::ISilentHillControllerRemapManager() // FUNCTION: SHH 0x10e1fda0
{
	managerFlags |= MANAGERFLAG_SINGLETON;
}
bool ISilentHillControllerRemapManager::SerializePersistentData(TArchive& arch) // FUNCTION: SHH 0x10e1fe10
{
	if (m_dBindingList.Length() < 1)
		CreateBindingList();
	int numBindings = m_dBindingList.Length();
	arch << numBindings;
	if (arch.IsReading() && numBindings != m_dBindingList.Length())
	{
		m_dBindingList.Clear();
		m_dBindingList.SetLength(numBindings, TSilentHillControllerBinding());
	}
	for (int i = 0; i < m_dBindingList.Length(); ++i)
		m_dBindingList.At(i).Serialize(arch);
	return arch.errorMessage == 0;
}
bool ISilentHillControllerRemapManager::Init() // FUNCTION: SHH 0x10e1ff00
{
	if (!Parent::Init())
		return false;

	if (m_dBindingList.Length() < 1)
		CreateBindingList();

	return true;
}
void ISilentHillControllerRemapManager::InitInLevel() // FUNCTION: SHH 0x10e1ff40
{
	UpdateManager();
}
void ISilentHillControllerRemapManager::Object_Remove() // FUNCTION: SHH 0x10e1ff60
{
}
unsigned char ISilentHillControllerRemapManager::GetInputStreamID() const // FUNCTION: SHH 0x10e1ff70
{
	return static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream);
}








// Returns the input stream that the player is using now: keyboard and mouse (0) or controller.
TInputStream* ISilentHillControllerRemapManager::GetInputStream() const // FUNCTION: SHH 0x10e1ff90
{
	return static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetInputStream(GetInputStreamID());
}
void ISilentHillControllerRemapManager::CreateBindingList() // FUNCTION: SHH 0x10e1ffd0
{
	for (unsigned char stream = 0; stream < REMAPPABLE_STREAMS; ++stream)
	{
		CreateBindingByCommand(COMMAND_FORWARD, stream);
		CreateBindingByCommand(COMMAND_BACKWARD, stream);
		CreateBindingByCommand(COMMAND_RIGHT, stream);
		CreateBindingByCommand(COMMAND_LEFT, stream);
		CreateBindingByCommand(COMMAND_ROLL, stream);
		CreateBindingByCommand(COMMAND_STALK, stream);
		CreateBindingByCommand(COMMAND_KICK, stream);
		CreateBindingByCommand(COMMAND_PUNCH, stream);
		CreateBindingByCommand(COMMAND_CLIMB_UP, stream);
		CreateBindingByCommand(COMMAND_EXT_6, stream);
		CreateBindingByCommand(COMMAND_EXT_5, stream);
		CreateBindingByCommand(COMMAND_RELOAD, stream);
		CreateBindingByCommand(COMMAND_BLOCK, stream);
		CreateBindingByCommand(COMMAND_USE, stream);
		CreateBindingByCommand(COMMAND_EXT_3, stream);
		CreateBindingByCommand(COMMAND_RIGHT_THUMBSTICK_BUTTON, stream);
		CreateBindingByCommand(COMMAND_JUMP, stream);
		CreateBindingByCommand(COMMAND_CAMERA_X, stream);
		CreateBindingByCommand(COMMAND_CAMERA_Y, stream);
		CreateBindingByCommand(COMMAND_PC_UNK89, stream);
		CreateBindingByCommand(COMMAND_PC_UNK90, stream);
		CreateBindingByCommand(COMMAND_PC_UNK91, stream);
		CreateBindingByCommand(COMMAND_PC_UNK92, stream);
		CreateBindingByCommand(COMMAND_INVENTORY, stream);
		CreateBindingByCommand(COMMAND_GAME_START, stream);
		CreateBindingByCommand(COMMAND_EXT_1, stream);
		CreateBindingByCommand(COMMAND_UI_STICK_UP, stream);
		CreateBindingByCommand(COMMAND_UI_STICK_DOWN, stream);
		CreateBindingByCommand(COMMAND_UI_STICK_RIGHT, stream);
		CreateBindingByCommand(COMMAND_UI_STICK_LEFT, stream);
		CreateBindingByCommand(COMMAND_UI_SELECT, stream);
		CreateBindingByCommand(COMMAND_UI_X, stream);
		CreateBindingByCommand(COMMAND_UI_BACK, stream);
		CreateBindingByCommand(COMMAND_UI_TABNEXT, stream);
		CreateBindingByCommand(COMMAND_UI_TABPREV, stream);
		CreateBindingByCommand(COMMAND_UI_Y, stream);
		CreateBindingByCommand(COMMAND_UI_START, stream);
		CreateBindingByCommand(COMMAND_SKIP_CUTSCENE, stream);
	}
}
void ISilentHillControllerRemapManager::CreateBindingByCommand(unsigned char command, unsigned char stream) // FUNCTION: SHH 0x10e20220
{
	ASSERT(stream < INPUT_STREAM_INVALID);
	ASSERT(command < COMMAND_INVALID);
	TInputStream* pStream = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetInputStream(stream);
	if (!pStream)
		return;
	TCommandStateContainer* pStateContainer = &pStream->m_CommandBindsIndex[command];
	for (int i = 0; i < TCommandStateContainer::MAX_BINDINGS; ++i)
	{
		TSilentHillControllerBinding controllerBinding;
		if (pStateContainer->m_CommandStateIndex[i] != 0xFF)
		{
			int bindingIndex = pStateContainer->m_CommandStateIndex[i];
			TCommandBinding commandBinding = pStream->m_CommandBinds[bindingIndex];
			controllerBinding.Create(command, stream, commandBinding.input.device, commandBinding.input.bDevID, commandBinding.input.object, commandBinding.input.binding);
		}
		else
		{
			controllerBinding.Create(command, stream, INPUT_DEVICE_COUNT, 0, 0, 0);
		}
		m_dBindingList.Add(controllerBinding);
	}
}


// Has the command manager replace the previous input of every binding with the current one. That does nothing
// where the manager doesn't hold the previous input, so a saved control that was remapped more than once may
// not be restored. Also notes for each camera axis whether buttons of the controller turn it instead of a
// stick; the last entry in the list decides, even if it is unbound.
void ISilentHillControllerRemapManager::UpdateManager() // FUNCTION: SHH 0x10e20380
{
	for (int i = 0, numBindings = m_dBindingList.Length(); i < numBindings; ++i)
	{
		static_cast<TCommandManager*>(TCommandManager::GetSingleton())->ModifyBinding(
			m_dBindingList[i].GetStream(),
			m_dBindingList[i].GetCommand(),
			m_dBindingList[i].GetPreviousDevice(),
			m_dBindingList[i].GetCurrentDevice(),
			m_dBindingList[i].GetPreviousDeviceID(),
			m_dBindingList[i].GetCurrentDeviceID(),
			m_dBindingList[i].GetPreviousObject(),
			m_dBindingList[i].GetCurrentObject(),
			m_dBindingList[i].GetPreviousBinding(),
			m_dBindingList[i].GetCurrentBinding());

		if (m_dBindingList[i].GetStream() == 1)
		{
			unsigned char command = m_dBindingList[i].GetCommand();
			unsigned char device = m_dBindingList[i].GetCurrentDevice();
			if (command == COMMAND_PC_UNK89 || command == COMMAND_PC_UNK90)
				IStandard->base.pIF->pStaticParams->totallySweetHack_CamX = (device != INPUT_DEVICE_COUNT);
			if (command == COMMAND_PC_UNK91 || command == COMMAND_PC_UNK92)
				IStandard->base.pIF->pStaticParams->totallySweetHack_CamY = (device != INPUT_DEVICE_COUNT);
		}
	}
}

void ISilentHillControllerRemapManager::RemapCommand(unsigned char stream, unsigned char command, unsigned char device,
	unsigned char deviceID, unsigned char object, unsigned char binding) // FUNCTION: SHH 0x10e205f0
{
	for (int i = 0, numBindings = m_dBindingList.Length(); i < numBindings; ++i)
	{
		if (m_dBindingList[i].GetCommand() == command && m_dBindingList[i].GetStream() == stream)
		{
			static_cast<TCommandManager*>(TCommandManager::GetSingleton())->ModifyBinding(
				stream,
				command,
				m_dBindingList[i].GetCurrentDevice(),
				device,
				m_dBindingList[i].GetCurrentDeviceID(),
				deviceID,
				m_dBindingList[i].GetCurrentObject(),
				object,
				m_dBindingList[i].GetCurrentBinding(),
				binding);
			m_dBindingList[i].UpdateBinding(device, deviceID, object, binding);
			return;
		}
	}

	ASSERT(FALSE);
}
// Despite its name, returns true if a gameplay command has no entry. Entries without a key count as mapped.
bool ISilentHillControllerRemapManager::AreAllCommandsMapped() const // FUNCTION: SHH 0x10e20790
{
	static unsigned char commands[] =
	{
		COMMAND_FORWARD, COMMAND_BACKWARD, COMMAND_RIGHT, COMMAND_LEFT,
		COMMAND_ROLL, COMMAND_STALK, COMMAND_KICK, COMMAND_PUNCH,
		COMMAND_CLIMB_UP, COMMAND_EXT_6, COMMAND_EXT_5, COMMAND_RELOAD,
		COMMAND_BLOCK, COMMAND_USE, COMMAND_EXT_3, COMMAND_RIGHT_THUMBSTICK_BUTTON,
	};
	unsigned char device = INPUT_DEVICE_COUNT;
	unsigned char devIdx = INPUT_DEVICE_COUNT;
	unsigned char object = INPUT_OBJECT_COUNT;
	const unsigned char UNBOUND = INPUT_OBJECT_INVALID;
	const int commandCount = sizeof(commands) / sizeof(commands[0]);

	// The original returns true on the first required command without a binding.
	for (int i = 0; i < commandCount; ++i)
	{
		if (GetCurrentBinding(GetInputStreamID(), commands[i], device, devIdx, object) == UNBOUND)
			return true;
	}
	return false;
}
// Returns true for the commands that a stick steers: moving in the four directions and turning the camera.
bool ISilentHillControllerRemapManager::IsStickCommand(unsigned char command) const // FUNCTION: SHH 0x10e20810
{
	if (command == COMMAND_FORWARD || command == COMMAND_BACKWARD || command == COMMAND_LEFT ||
		command == COMMAND_RIGHT || command == COMMAND_CAMERA_X || command == COMMAND_CAMERA_Y)
		return true;
	return false;
}
// Picks the button icon for a command on the current input device. Null, with a warning, if there is none.
const char* ISilentHillControllerRemapManager::GetIconFileNameFromCommand(unsigned char command, bool bStruggleIcon) const // FUNCTION: SHH 0x10e20860
{
	if (!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
	{
		switch (command)
		{
		case COMMAND_KICK:
		case COMMAND_PC_UNK79:
			if (bStruggleIcon)
				return "pc_mouseleftflash";
			else
				return "shv_buttonpcmouseleft_32";
		case COMMAND_PUNCH:
		case COMMAND_PC_UNK80:
			if (bStruggleIcon)
				return "pc_mouserightflash";
			else
				return "shv_buttonpcmouseright_32";
		case COMMAND_JUMP:
		case COMMAND_BLOCK:
		case COMMAND_ROLL:
		case COMMAND_UI_SELECT:
			if (bStruggleIcon)
				return "pc_dodgeflash";
			else
				return "shv_buttonactionpc";
		}
	}
	else
	{
		if (command == COMMAND_KICK)
		{
			unsigned char dev, devIndex, object;
			unsigned char binding = GetCurrentBinding(GetInputStreamID(), COMMAND_KICK, dev, devIndex, object);
			unsigned char commands[] = { COMMAND_ROLL, COMMAND_JUMP, COMMAND_PUNCH, COMMAND_USE };
			const int count = sizeof(commands) / sizeof(commands[0]);
			for (int i = 0; i < count; ++i)
			{
				unsigned char checkDevice, checkDevID, checkObject;
				unsigned char checkBinding = GetCurrentBinding(GetInputStreamID(), commands[i], checkDevice, checkDevID, checkObject);
				if (binding == checkBinding && dev == checkDevice && devIndex == checkDevID && object == checkObject)
				{
					command = commands[i];
					break;
				}
			}
		}

		switch (command)
		{
		case COMMAND_ROLL:
		case COMMAND_UI_SELECT:
			if (bStruggleIcon)
				return "pc_1flash";
			else
				return "shv_buttonpccontrol1";
		case COMMAND_JUMP:
		case COMMAND_UI_BACK:
			if (bStruggleIcon)
				return "pc_2flash";
			else
				return "shv_buttonpccontrol2";
		case COMMAND_PUNCH:
		case COMMAND_UI_X:
			if (bStruggleIcon)
				return "pc_3flash";
			else
				return "shv_buttonpccontrol3";
		case COMMAND_USE:
		case COMMAND_UI_Y:
			if (bStruggleIcon)
				return "pc_4flash";
			else
				return "shv_buttonpccontrol4";
		case COMMAND_BLOCK:
			if (bStruggleIcon)
				return "pc_dodgeflash";
			else
				return "shv_buttonactionpc";
		}
	}

	Warning(WARNING_Programming, TString("Command #%d not associated with button icon", command));
	return 0;
}
// Puts the controls of the current input device back to their defaults, one binding per command.
void ISilentHillControllerRemapManager::ResetAllCommandsToDefault() // FUNCTION: SHH 0x10e20c20
{
	for (int i = 0; i < m_dBindingList.Length(); ++i)
		ResetCommandToDefault(m_dBindingList.At(i).GetCommand());
}
// Puts the first binding of a command on the current input device back to its default.
void ISilentHillControllerRemapManager::ResetCommandToDefault(unsigned char command) // FUNCTION: SHH 0x10e20c80
{
	for (int i = 0, numBindings = m_dBindingList.Length(); i < numBindings; ++i)
	{
		if (m_dBindingList[i].GetCommand() == command && m_dBindingList[i].GetStream() == GetInputStreamID())
		{
			static_cast<TCommandManager*>(TCommandManager::GetSingleton())->ModifyBinding(
				GetInputStreamID(),
				command,
				m_dBindingList[i].GetCurrentDevice(),
				m_dBindingList[i].GetDefaultDevice(),
				m_dBindingList[i].GetCurrentDeviceID(),
				m_dBindingList[i].GetDefaultDeviceID(),
				m_dBindingList[i].GetCurrentObject(),
				m_dBindingList[i].GetDefaultObject(),
				m_dBindingList[i].GetCurrentBinding(),
				m_dBindingList[i].GetDefaultBinding());
			m_dBindingList[i].ClearBinding();
			return;
		}
	}























	ASSERT(FALSE);
}

unsigned char ISilentHillControllerRemapManager::FindCommandWithBinding(unsigned char device,
	unsigned char deviceID, unsigned char object, unsigned char binding) const // FUNCTION: SHH 0x10e20ea0
{
	for (int i = 0, numBindings = m_dBindingList.Length(); i < numBindings; ++i)
	{
		if (m_dBindingList[i].GetCurrentBinding() == binding &&
			m_dBindingList[i].GetCurrentDevice() == device &&
			m_dBindingList[i].GetCurrentDeviceID() == deviceID &&
			m_dBindingList[i].GetCurrentObject() == object &&
			m_dBindingList[i].GetStream() == GetInputStreamID())
		{
			return m_dBindingList[i].GetCommand();
		}
	}
	return COMMAND_INVALID;
}
// Turns a command name, as written in the tip texts, into its number. Unknown names give COMMAND_INVALID.
unsigned char ISilentHillControllerRemapManager::GetCommandFromString(const TString& commandString) const // FUNCTION: SHH 0x10e20ff0
{
	if (commandString == "COMMAND_KICK")
		return COMMAND_KICK;
	else if (commandString == "COMMAND_JUMP")
		return COMMAND_JUMP;
	else if (commandString == "COMMAND_PUNCH")
		return COMMAND_PUNCH;
	else if (commandString == "COMMAND_USE")
		return COMMAND_USE;
	else if (commandString == "COMMAND_STALK")
		return COMMAND_STALK;
	else if (commandString == "COMMAND_CAMERA_X")
		return COMMAND_CAMERA_X;
	else if (commandString == "COMMAND_FORWARD")
		return COMMAND_FORWARD;
	else if (commandString == "COMMAND_SHOWHUD")
		return COMMAND_SHOWHUD;
	else if (commandString == "COMMAND_MOVEMENT")
		return COMMAND_FORWARD;
	else if (commandString == "COMMAND_CAMERA")
		return COMMAND_CAMERA_X;

	if (commandString == "ACTION")
		return COMMAND_ROLL;
	else if (commandString == "LIGHT_ATTACK")
		return COMMAND_KICK;
	else if (commandString == "HEAVY_ATTACK")
		return COMMAND_PUNCH;
	else if (commandString == "DEFENSE")
		return COMMAND_JUMP;
	else if (commandString == "TARGETING")
		return COMMAND_STALK;
	else if (commandString == "INVENTORY_WHEEL")
		return COMMAND_BLOCK;
	else if (commandString == "FIRE")
		return COMMAND_EXT_1;
	else if (commandString == "COMBAT_WHEEL")
		return COMMAND_RELOAD;
	else if (commandString == "UI_TOGGLE_MAP")
		return COMMAND_USE;

	if (commandString == "COMMAND_UI_SELECT")
		return COMMAND_UI_SELECT;
	else if (commandString == "COMMAND_UI_BACK")
		return COMMAND_UI_BACK;
	else if (commandString == "COMMAND_RIGHT_THUMBSTICK_BUTTON")
		return COMMAND_RIGHT_THUMBSTICK_BUTTON;
	else if (commandString == "COMMAND_UI_X")
		return COMMAND_UI_X;
	else if (commandString == "COMMAND_UI_Y")
		return COMMAND_UI_Y;

	return COMMAND_INVALID;
}

unsigned char ISilentHillControllerRemapManager::GetCurrentBinding(unsigned char stream, unsigned char command,
	unsigned char& device, unsigned char& deviceID, unsigned char& object) const // FUNCTION: SHH 0x10e212c0
{
	for (int i = 0, numBindings = m_dBindingList.Length(); i < numBindings; ++i)
	{
		if (m_dBindingList[i].GetCommand() == command && m_dBindingList[i].GetStream() == stream)
		{
			device = m_dBindingList[i].GetCurrentDevice();
			deviceID = m_dBindingList[i].GetCurrentDeviceID();
			object = m_dBindingList[i].GetCurrentObject();
			return m_dBindingList[i].GetCurrentBinding();
		}
	}
	return INPUT_OBJECT_INVALID;
}

unsigned char ISilentHillControllerRemapManager::GetDefaultBinding(unsigned char command, unsigned char& device,
	unsigned char& deviceID, unsigned char& object) const // FUNCTION: SHH 0x10e213f0
{
	for (int i = 0, numBindings = m_dBindingList.Length(); i < numBindings; ++i)
	{
		if (m_dBindingList[i].GetCommand() == command && m_dBindingList[i].GetStream() == GetInputStreamID())
		{
			device = m_dBindingList[i].GetDefaultDevice();
			deviceID = m_dBindingList[i].GetDefaultDeviceID();
			object = m_dBindingList[i].GetDefaultObject();
			return m_dBindingList[i].GetDefaultBinding();
		}
	}
	return INPUT_OBJECT_INVALID;
}

// FUNCTION: SHH 0x10e21be0
// FUNCTION: SHH 0x10e21c10
// FUNCTION: SHH 0x10e21ca0
// FUNCTION: SHH 0x10e21cd0
// FUNCTION: SHH 0x10e21cf0

// FUNCTION: SHH 0x10e21f20
// FUNCTION: SHH 0x10e220e0
// FUNCTION: SHH 0x10e22b00
// FUNCTION: SHH 0x10e22c80
// FUNCTION: SHH 0x10e22cb0


































#include "StdDynArray.hpp"

























// FUNCTION: SHH 0x10e22390

// FUNCTION: SHH 0x10e21d00 ??_EISilentHillControllerRemapManager@@UAEPAXI@Z
// FUNCTION: SHH 0x10e22e50 ??_G?$TScriptDefTemplate@UISilentHillControllerRemapManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e21d90 ??0?$TArray@UTSilentHillControllerBinding@@@@QAE@XZ
// FUNCTION: SHH 0x10e21e10 ??1?$TArray@UTSilentHillControllerBinding@@@@UAE@XZ
// FUNCTION: SHH 0x10e21fc0 ?OnHeapSwitch@?$TArray@UTSilentHillControllerBinding@@@@UAEXXZ
// FUNCTION: SHH 0x10e22000 ?OnHeapReset@?$TArray@UTSilentHillControllerBinding@@@@UAEXXZ
// FUNCTION: SHH 0x10e22200 ?Add@?$TArray@UTSilentHillControllerBinding@@@@QAEHABUTSilentHillControllerBinding@@@Z
// FUNCTION: SHH 0x10e223d0 ?At@?$TArray@UTSilentHillControllerBinding@@@@QAEAAUTSilentHillControllerBinding@@H@Z
// FUNCTION: SHH 0x10e224c0 ?At@?$TArray@UTSilentHillControllerBinding@@@@QBEABUTSilentHillControllerBinding@@H@Z
// FUNCTION: SHH 0x10e225b0 ?Erase@?$TArray@UTSilentHillControllerBinding@@@@QAEXPAUTSilentHillControllerBinding@@0@Z
// FUNCTION: SHH 0x10e226d0 ?Expand@?$TArray@UTSilentHillControllerBinding@@@@AAEXH@Z
// FUNCTION: SHH 0x10e22770 ?MoveToNewBuffer@?$TArray@UTSilentHillControllerBinding@@@@AAEXXZ
// FUNCTION: SHH 0x10e22860 ?SetAllocLength@?$TArray@UTSilentHillControllerBinding@@@@QAEXH@Z
// FUNCTION: SHH 0x10e22ab0 ?Allocate@?$TArray@UTSilentHillControllerBinding@@@@CAPAUTSilentHillControllerBinding@@H@Z
