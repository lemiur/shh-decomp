#include "SHV_ControllerRemap.h"
#include "InstanceManager.h"
#include "StdArchive.h"
#include "CommandManager.h"
#include "StdDynArray.hpp"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"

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
		REMAPPABLE_STREAMS = 2
	};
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




























































TInputStream* ISilentHillControllerRemapManager::GetInputStream() const // STUB: SHH 0x10e1ff90 // The remap and input-stream temporaries occupy different frame slots.
{
	TCommandManager* pCommandManager;
	unsigned char stream = GetInputStreamID();
	pCommandManager = static_cast<TCommandManager*>(TCommandManager::GetSingleton());
	return pCommandManager->GetInputStream(stream);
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















































// STUB: SHH 0x10e20380 // UpdateManager requires the PC input stream rebinding loop.





































bool ISilentHillControllerRemapManager::AreAllCommandsMapped() const // STUB: SHH 0x10e20790 // The unmapped-command loop and its static roster still need an exact comparison.
{
	static unsigned char commands[] =
	{
		COMMAND_FORWARD, COMMAND_BACKWARD, COMMAND_RIGHT, COMMAND_LEFT,
		COMMAND_ROLL, COMMAND_STALK, COMMAND_KICK, COMMAND_PUNCH,
		COMMAND_CLIMB_UP, COMMAND_EXT_6, COMMAND_EXT_5, COMMAND_RELOAD,
		COMMAND_BLOCK, COMMAND_USE, COMMAND_EXT_3, COMMAND_RIGHT_THUMBSTICK_BUTTON,
	};
	unsigned char device = INPUT_DEVICE_COUNT;
	unsigned char deviceID = INPUT_DEVICE_COUNT;
	unsigned char object = INPUT_OBJECT_COUNT;
	const unsigned char UNBOUND = INPUT_OBJECT_INVALID;
	const int commandCount = sizeof(commands) / sizeof(commands[0]);

	// The original returns true on the first required command without a binding.
	for (int i = 0; i < commandCount; ++i)
	{
		if (GetCurrentBinding(GetInputStreamID(), commands[i], device, deviceID, object) == UNBOUND)
			return true;
	}
	return false;
}






























































































void ISilentHillControllerRemapManager::ResetAllCommandsToDefault() // FUNCTION: SHH 0x10e20c20
{
	for (int i = 0; i < m_dBindingList.Length(); ++i)
		ResetCommandToDefault(m_dBindingList.At(i).GetCommand());
}



unsigned char ISilentHillControllerRemapManager::GetInputStreamID() const // FUNCTION: SHH 0x10e1ff70
{
	return static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream);
}
// STUB: SHH 0x10e20220 // CreateBindingByCommand requires the PC command-state index lookup.
// STUB: SHH 0x10e205f0 // RemapCommand requires the PC stream and input remapping path.

bool ISilentHillControllerRemapManager::IsStickCommand(unsigned char command) const // FUNCTION: SHH 0x10e20810
{
	if (command == COMMAND_FORWARD || command == COMMAND_BACKWARD || command == COMMAND_LEFT ||
		command == COMMAND_RIGHT || command == COMMAND_CAMERA_X || command == COMMAND_CAMERA_Y)
		return true;
	return false;
}
// STUB: SHH 0x10e20860 // Recover the PC command-to-icon table.
// STUB: SHH 0x10e20c80 // Recover the PC reset-and-rebind sequence.
// STUB: SHH 0x10e20ea0 // Recover the input binding lookup predicate.
// STUB: SHH 0x10e20ff0 // Recover the PC command-name mapping.
unsigned char ISilentHillControllerRemapManager::GetCurrentBinding(unsigned char stream, unsigned char command,
	unsigned char& device, unsigned char& deviceID, unsigned char& object) const // STUB: SHH 0x10e212c0 // The current-binding lookup differs in its inlined accessors and frame.
{
	for (int i = 0, numBindings = m_dBindingList.Length(); i < numBindings; ++i)
	{
		if (m_dBindingList.At(i).GetCommand() == command && m_dBindingList.At(i).GetStream() == stream)
		{
			device = m_dBindingList.At(i).GetCurrentDevice();
			deviceID = m_dBindingList.At(i).GetCurrentDeviceID();
			object = m_dBindingList.At(i).GetCurrentObject();
			return m_dBindingList.At(i).GetCurrentBinding();
		}
	}
	return INPUT_OBJECT_INVALID;
}
unsigned char ISilentHillControllerRemapManager::GetDefaultBinding(unsigned char command, unsigned char& device,
	unsigned char& deviceID, unsigned char& object) const // STUB: SHH 0x10e213f0 // The default-binding lookup differs in its inlined accessors and frame.
{
	for (int i = 0, numBindings = m_dBindingList.Length(); i < numBindings; ++i)
	{
		if (m_dBindingList.At(i).GetCommand() == command && m_dBindingList.At(i).GetStream() == GetInputStreamID())
		{
			device = m_dBindingList.At(i).GetDefaultDevice();
			deviceID = m_dBindingList.At(i).GetDefaultDeviceID();
			object = m_dBindingList.At(i).GetDefaultObject();
			return m_dBindingList.At(i).GetDefaultBinding();
		}
	}
	return INPUT_OBJECT_INVALID;
}
// FUNCTION: SHH 0x10e21be0
// FUNCTION: SHH 0x10e21c10
// FUNCTION: SHH 0x10e21ca0
// FUNCTION: SHH 0x10e21cd0
// FUNCTION: SHH 0x10e21cf0
// FUNCTION: SHH 0x10e21d00 ??_EISilentHillControllerRemapManager@@UAEPAXI@Z
// FUNCTION: SHH 0x10e21f20
// FUNCTION: SHH 0x10e220e0
// FUNCTION: SHH 0x10e22b00
// FUNCTION: SHH 0x10e22c80
// FUNCTION: SHH 0x10e22cb0











// FUNCTION: SHH 0x10e22e50 ??_G?$TScriptDefTemplate@UISilentHillControllerRemapManager@@@@UAEPAXI@Z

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


// FUNCTION: SHH 0x10e21d90 ??0?$TArray@UTSilentHillControllerBinding@@@@QAE@XZ
template TArray<TSilentHillControllerBinding>::TArray();
// FUNCTION: SHH 0x10e21e10 ??1?$TArray@UTSilentHillControllerBinding@@@@UAE@XZ
template TArray<TSilentHillControllerBinding>::~TArray();
// FUNCTION: SHH 0x10e21fc0 ?OnHeapSwitch@?$TArray@UTSilentHillControllerBinding@@@@UAEXXZ
template void TArray<TSilentHillControllerBinding>::OnHeapSwitch();
// FUNCTION: SHH 0x10e22000 ?OnHeapReset@?$TArray@UTSilentHillControllerBinding@@@@UAEXXZ
template void TArray<TSilentHillControllerBinding>::OnHeapReset();
// FUNCTION: SHH 0x10e22200 ?Add@?$TArray@UTSilentHillControllerBinding@@@@QAEHABUTSilentHillControllerBinding@@@Z
template int TArray<TSilentHillControllerBinding>::Add(TSilentHillControllerBinding const&);
// FUNCTION: SHH 0x10e223d0 ?At@?$TArray@UTSilentHillControllerBinding@@@@QAEAAUTSilentHillControllerBinding@@H@Z
template TSilentHillControllerBinding& TArray<TSilentHillControllerBinding>::At(int);
// FUNCTION: SHH 0x10e224c0 ?At@?$TArray@UTSilentHillControllerBinding@@@@QBEABUTSilentHillControllerBinding@@H@Z
template TSilentHillControllerBinding const& TArray<TSilentHillControllerBinding>::At(int)const ;
// FUNCTION: SHH 0x10e225b0 ?Erase@?$TArray@UTSilentHillControllerBinding@@@@QAEXPAUTSilentHillControllerBinding@@0@Z
template void TArray<TSilentHillControllerBinding>::Erase(TSilentHillControllerBinding*, TSilentHillControllerBinding*);
// FUNCTION: SHH 0x10e226d0 ?Expand@?$TArray@UTSilentHillControllerBinding@@@@AAEXH@Z
template void TArray<TSilentHillControllerBinding>::Expand(int);
// FUNCTION: SHH 0x10e22770 ?MoveToNewBuffer@?$TArray@UTSilentHillControllerBinding@@@@AAEXXZ
template void TArray<TSilentHillControllerBinding>::MoveToNewBuffer();
// FUNCTION: SHH 0x10e22860 ?SetAllocLength@?$TArray@UTSilentHillControllerBinding@@@@QAEXH@Z
template void TArray<TSilentHillControllerBinding>::SetAllocLength(int);
// FUNCTION: SHH 0x10e22ab0 ?Allocate@?$TArray@UTSilentHillControllerBinding@@@@CAPAUTSilentHillControllerBinding@@H@Z
template TSilentHillControllerBinding* TArray<TSilentHillControllerBinding>::Allocate(int);
// FUNCTION: SHH 0x10e22390
