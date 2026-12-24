#include "GameConsoleCommands.h"
#include "AIDatabase.h"
#include "GO.h"
#include "StdSimple.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "StdGlobalResource.h"
#include "ICameraControl.h"
#include "VariableSystem.h"
#include "StdDynArray.hpp"
#include "IMapTrigger.h"
#include "gameexec.h"
#include "../../Slayer/Engine/ENet/networkimplement.h"
#include "IInteractiveMesh.h"
#include "ScriptSequenceEditor.h"
#include "GameMapManager.h"
#include "ReactionSystem.h"
#include "../../Slayer/StdAudio/Compat/TSoundAPI.h"
#include "StdIDString.hpp"
#include "TWeaponManager.h"
#include "ICharacter.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "NetworkManager.h"
#include "CommandManager.h"
#undef GetObject
#include "AI.h"
#include "AIWorkingMemory.h"
#include "StdTimer.h"
#include "StdFile.h"
#include "DialogueEngine.h"
#include "../../Slayer/StdOS/PC/pcStdFile.h"
#include "ICinematicsManager.h"
#include "ICutscene.h"
#include "IPoint.h"
#include "InstanceManager.h"
// include: c:\slayer\PC
#include "Slayer\standard\StdHashString.h"
#include "IStreamedCinematicManager.h"
#include "IRumbleRecorder.h"
#include "CharacterInventory.h"
static inline TEInterface* IEngine()
{
	return IStandard->base.pIF;
}
#include "Manager_Object.h"
#include "CharScriptImplement.h"
#include <stdio.h>
#include "StdMem_util.h"
#include "IInstancePtr.hpp"
#include "IPickup.h"
#include "IStatic.h"
#include "IDynamicMesh.h"
#include "IAnimatedMesh.h"
#include "HitLocations.h"
#include "CameraPriorityNames.h"
#include "CameraDebugModes.h"
#include "AIDebugStateNames.h"
#include "CharTickEventTypeNames.h"
#include "CharLoadEventTypeNames.h"



// Console command "setbind <stream> <command> <device> <device number or ANY> <key, axis or button> [min] [max]
// [scale]": adds a binding to a command; earlier ones stay. Unlike "addbind", it lets the inventory and stalk
// commands of the first stream stay on after a short tap. For the device DEVICE_INVALID, the target is not
// read.
bool TConsoleCommandSetBind::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10148c20
{
	if (dArgs.Length() < 6)
		return false;

	unsigned char stream = (unsigned char)AToI(*dArgs[1]);
	if (stream >= INPUT_STREAM_COUNT)
	{
		IStandard->base.pIF->lpConsole->printf(TString("Invalid input stream ID %d", stream));
		return false;
	}

	unsigned char cmd;
	if (!static_cast<TCommandManager*>(TCommandManager::GetSingleton())->StringToCommand(&cmd, *dArgs[2]))
	{
		IStandard->base.pIF->lpConsole->printf(TString("Invalid command ID %d", cmd));
		return false;
	}

	unsigned char id;
	if (!static_cast<TCommandManager*>(TCommandManager::GetSingleton())->StringToInputDevice(&id, *dArgs[3]))
	{
		id = (unsigned char)AToI(*dArgs[3]);
		if (id >= INPUT_DEVICE_COUNT)
		{
			IStandard->base.pIF->lpConsole->printf(TString("Invalid input device %d", id));
			return false;
		}
	}

	if (!IEngine()->Input()->GetPortCount(id) && id != INPUT_DEVICE_COUNT)
	{
		IStandard->base.pIF->lpConsole->printf(TString("No devices of type %d available", id));
		return false;
	}

	unsigned char bDevID;
	if (StrICmp(*dArgs[4], "ANY") == 0)
		bDevID = INPUT_DEVID_ANY;
	else
		bDevID = (unsigned char)AToI(*dArgs[4]);

	unsigned char bBinding;
	unsigned char object;
	if (id != INPUT_DEVICE_COUNT)
	{
		if (!static_cast<TCommandManager*>(TCommandManager::GetSingleton())->StringToBindTarget(&bBinding, &object, id, *dArgs[5]))
		{
			IStandard->base.pIF->lpConsole->printf(TString("Invalid bind target %s", *dArgs[5]));
			return false;
		}
	}

	float rMinRange = -1.0f;
	float rMaxRange = 1.0f;
	float rScaler = 1.0f;
	if (dArgs.Length() > 6)
	{
		rMinRange = AToF(*dArgs[6]);
		if (dArgs.Length() > 7)
		{
			rMaxRange = AToF(*dArgs[7]);
			if (dArgs.Length() > 8)
				rScaler = AToF(*dArgs[8]);
		}
	}

	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->SetBinding(stream, cmd, id, bDevID, object, bBinding, rMinRange, rMaxRange, rScaler);
	return true;
}


















// Console command "addbind": adds a binding, with the same arguments as "setbind". Returns false if one of them
// is invalid or if no device of that type is connected.
bool TConsoleCommandAddBind::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10149190
{
	if (dArgs.Length() < 6)
		return false;

	unsigned char stream = (unsigned char)AToI(*dArgs[1]);
	if (stream >= INPUT_STREAM_COUNT)
	{
		IStandard->base.pIF->lpConsole->printf(TString("Invalid input stream ID %d", stream));
		return false;
	}

	unsigned char cmd;
	if (!static_cast<TCommandManager*>(TCommandManager::GetSingleton())->StringToCommand(&cmd, *dArgs[2]))
	{
		IStandard->base.pIF->lpConsole->printf(TString("Invalid command ID %d", cmd));
		return false;
	}

	unsigned char id;
	if (!static_cast<TCommandManager*>(TCommandManager::GetSingleton())->StringToInputDevice(&id, *dArgs[3]))
	{
		id = (unsigned char)AToI(*dArgs[3]);
		if (id >= INPUT_DEVICE_COUNT)
		{
			IStandard->base.pIF->lpConsole->printf(TString("Invalid input device %d", id));
			return false;
		}
	}

	if (!IEngine()->Input()->GetPortCount(id))
	{
		IStandard->base.pIF->lpConsole->printf(TString("No devices of type %d available", id));
		return false;
	}

	unsigned char bDevID;
	if (StrICmp(*dArgs[4], "ANY") == 0)
		bDevID = INPUT_DEVID_ANY;
	else
		bDevID = (unsigned char)AToI(*dArgs[4]);

	unsigned char bBinding;
	unsigned char object;
	if (!static_cast<TCommandManager*>(TCommandManager::GetSingleton())->StringToBindTarget(&bBinding, &object, id, *dArgs[5]))
	{
		IStandard->base.pIF->lpConsole->printf(TString("Invalid bind target %s", *dArgs[5]));
		return false;
	}

	float rMinRange = -1.0f;
	float rMaxRange = 1.0f;
	float rScaler = 1.0f;
	if (dArgs.Length() > 6)
	{
		rMinRange = AToF(*dArgs[6]);
		if (dArgs.Length() > 7)
		{
			rMaxRange = AToF(*dArgs[7]);
			if (dArgs.Length() > 8)
				rScaler = AToF(*dArgs[8]);
		}
	}

	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->AddBinding(stream, cmd, id, bDevID, object, bBinding, rMinRange, rMaxRange, rScaler);
	return true;
}






















// Console command "setconfig <device type> <layout> <command> <device> <key, axis or button> [min] [max]
// [scale]": adds a binding to a stored controller layout. It has no effect, as nothing activates a layout.
bool TConsoleCommandSetConfig::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x101496f0
{
	if (dArgs.Length() < 5)
		return false;

	int deviceUID = AToI(*dArgs[1]);
	int configID = AToI(*dArgs[2]);

	unsigned char cmd;
	if (!static_cast<TCommandManager*>(TCommandManager::GetSingleton())->StringToCommand(&cmd, *dArgs[3]))
	{
		IStandard->base.pIF->lpConsole->printf(TString("[TConsoleCommandSetConfig] Invalid command ID %d", cmd));
		return false;
	}

	unsigned char device;
	if (!static_cast<TCommandManager*>(TCommandManager::GetSingleton())->StringToInputDevice(&device, *dArgs[4]))
	{
		device = (unsigned char)AToI(*dArgs[4]);
		if (device >= INPUT_DEVICE_COUNT)
		{
			IStandard->base.pIF->lpConsole->printf(TString("[TConsoleCommandSetConfig] Invalid input device %d", device));
			return false;
		}
	}

	unsigned char binding;
	unsigned char inputObject;
	if (!static_cast<TCommandManager*>(TCommandManager::GetSingleton())->StringToBindTarget(&binding, &inputObject, device, *dArgs[5]))
	{
		IStandard->base.pIF->lpConsole->printf(TString("Invalid bind target %s", *dArgs[5]));
		return false;
	}

	float minRange = -1.0f;
	float maxRange = 1.0f;
	float scalar = 1.0f;
	if (dArgs.Length() > 6)
	{
		minRange = AToF(*dArgs[6]);
		if (dArgs.Length() > 7)
		{
			maxRange = AToF(*dArgs[7]);
			if (dArgs.Length() > 8)
				scalar = AToF(*dArgs[8]);
		}
	}

	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->SetConfigBinding(deviceUID, configID, cmd, device, inputObject, binding, minRange, maxRange, scalar);
	return true;
}




// TConsoleCommandQuit::Execute
bool TConsoleCommandQuit::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10149ad0
{
	return true;

}




// Console command "ghost <id or "name"> [-g or -u]": hides an object and stops its collision and ticking, or
// brings it back with -u. A name must be in quotes.
bool TConsoleCommandGhost::Execute(const TArray<TString>& dArguments) // FUNCTION: SHH 0x10149ae0
{
	if (dArguments.Length() < 2)
	{
		IStandard->base.pIF->lpConsole->printf("Ghost: (Default:Ghost)/UnGhost an IObject.");
		IStandard->base.pIF->lpConsole->printf("Usage: ghost <Object ID>\" [options]");
		IStandard->base.pIF->lpConsole->printf("       tick \"<Object Name>\" [options]");
		IStandard->base.pIF->lpConsole->printf("  -g -ghost  : Ghosts the IObject.");
		IStandard->base.pIF->lpConsole->printf("  -u -unghost : Unghosts the IObject.");
		return true;
	}

	IObject* pObject = NULL;
	TString strObject(dArguments[1]);
	if ((*strObject)[0] == '"')
	{
		strObject = *strObject + 1;
		strObject.SetLength(strObject.Length() - 1);
		pObject = TGO::GetObjectByName(TIDString(strObject));
	}
	else
		pObject = TGO::GetObject(strObject.ToInt(), false);

	if (pObject)
	{
		bool bGhost = true;
		int i = 2;
		while (dArguments.Length() > i && (*dArguments[i])[0] == '-')
		{
			switch ((*dArguments[i++])[1])
			{
			case 'g':
			case 'G':
				bGhost = true;
				break;
			case 'u':
			case 'U':
				bGhost = false;
				break;
			default:
				IStandard->base.pIF->lpConsole->printf(TString("ERROR: unknown option '%c'.", (*dArguments[i - 1])[1]));
				return false;
			}
		}
		if (bGhost)
			pObject->Ghost();
		else
			pObject->UnGhost();
	}
	else
	{
		IStandard->base.pIF->lpConsole->printf("Object not found.");
		return false;
	}
	return true;
}










// Console command "tick <id or "name"> [-e or -d]": turns the regular update of an object on, or off with -d. A
// name must be in quotes.
bool TConsoleCommandTick::Execute(const TArray<TString>& dArguments) // FUNCTION: SHH 0x10149e80
{
	if (dArguments.Length() < 2)
	{
		IStandard->base.pIF->lpConsole->printf("Tick: (Default:Enables)/Disables the MANAGERFLAGS_TICK for an IObject.");
		IStandard->base.pIF->lpConsole->printf("Usage: tick <Object ID>\" [options]");
		IStandard->base.pIF->lpConsole->printf("       tick \"<Object Name>\" [options]");
		IStandard->base.pIF->lpConsole->printf("  -e -enable  : Enables the tick flag.");
		IStandard->base.pIF->lpConsole->printf("  -d -disable : Disables the tick flag.");
		return true;
	}

	IObject* pObject = NULL;
	TString strObject = dArguments[1];
	if (strObject.GetBufPtr()[0] == '"')
	{
		strObject = strObject.GetBufPtr() + 1;
		strObject.SetLength(strObject.Length() - 1);
		pObject = TGO::GetObjectByName(TIDString(strObject));
	}
	else
		pObject = TGO::GetObject(strObject.ToInt(), false);
	if (pObject)
	{
		bool bDisableTick = false;
		int nArgumentIndex = 2;
		while (dArguments.Length() > nArgumentIndex && (*dArguments[nArgumentIndex])[0] == '-')
		{
			switch ((*dArguments[nArgumentIndex++])[1])
			{
			case 'e':
			case 'E':
				bDisableTick = false;
				break;
			case 'd':
			case 'D':
				bDisableTick = true;
				break;
			default:
				IStandard->base.pIF->lpConsole->printf(TString("ERROR: unknown option '%c'.", (*dArguments[nArgumentIndex - 1])[1]));
				return false;
			}
		}
		if (bDisableTick)
			pObject->SetManagerFlags(pObject->managerFlags & ~MANAGERFLAG_UNK8);
		else
			pObject->SetManagerFlags(pObject->managerFlags | MANAGERFLAG_UNK8);
	}
	else
	{
		IStandard->base.pIF->lpConsole->printf("Object not found.");
		return false;
	}
	return true;
}











// Console command "bugsave <name>": writes the map name and the camera's position and orientation to the file
// <name>.bug in ../Bugs. Returns true even if that fails.
bool TConsoleCommandBugsave::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x1014a210
{
	if (dArgs.Length() <= 1)
	{
		IStandard->base.pIF->lpConsole->printf("You must specify the name of the bug file to save to");
		return true;
	}

	TString fname("%s\\%s.bug", "..\\Bugs", *dArgs[1]);

	Dir_Create("..\\Bugs");

	const TStdFileHandle* hFile = StdFile::Open(CreateAccess, *fname, false);
	if (StdFile::GetError(hFile))
	{
		IStandard->base.pIF->lpConsole->printf(TString("Couldn't create file '%s'", *fname));
		return true;
	}

	TString mapName;
	TGO::Map_QueryName(mapName);
	TMatrix4 mtx = TGO::GetCamera()->Mtx_GetWorld();
	TString str("\"%s\" <%.5f, %.5f, %.5f> <%.5f, %.5f, %.5f> <%.5f, %.5f, %.5f> <%8.3f, %8.3f, %8.3f>", *mapName,
		mtx.rx.x, mtx.rx.y, mtx.rx.z,
		mtx.ry.x, mtx.ry.y, mtx.ry.z,
		mtx.rz.x, mtx.rz.y, mtx.rz.z,
		mtx.rl.x, mtx.rl.y, mtx.rl.z);

	StdFile::Serialize(hFile, str.Length(), (void*)*str);
	StdFile::Close(hFile);

	return true;
}

// Console command "bugload": prints the camera position saved in a .bug file, but doesn't move the camera.
bool TConsoleCommandBugload::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x1014a550
{
	if (dArgs.Length() <= 1)
	{
		IStandard->base.pIF->lpConsole->printf("You must specify the name of the bug file to load from");
		return true;
	}

	TString fname("%s\\%s.bug", "..\\Bugs", *dArgs[1]);

	if (!StdFile::Exists(*fname, false))
	{
		IStandard->base.pIF->lpConsole->printf(TString("Couldn't find bug file '%s'", *fname));
		return true;
	}

	char* pBuffer;
	int size;
	StdFile::ReadAll(*fname, (void*&)pBuffer, size, 0);

	TString str(size, pBuffer);





	TArray<TString> dInfo;
	str.GetMultiDelimited(dInfo, 5, "<> ,\n", false);
	if (dInfo.Length() < 13)
	{

		IStandard->base.pIF->lpConsole->printf("Data in file appears to be in incorrect format");

		return false;
	}
	TString mapName;


	TGO::Map_QueryName(mapName);
	if (!EqualsI(mapName, dInfo[0]))
		IStandard->base.pIF->lpConsole->printf(TString("This point is associated with map '%s', but you are running map '%s': info may not be valid", *dInfo[0], *mapName));

	TMatrix4 mtx;


	mtx.rx.x = dInfo[1].ToFloat();
	mtx.rx.y = dInfo[2].ToFloat();
	mtx.rx.z = dInfo[3].ToFloat();
	mtx.ry.x = dInfo[4].ToFloat();
	mtx.ry.y = dInfo[5].ToFloat();
	mtx.ry.z = dInfo[6].ToFloat();
	mtx.rz.x = dInfo[7].ToFloat();
	mtx.rz.y = dInfo[8].ToFloat();
	mtx.rz.z = dInfo[9].ToFloat();
	mtx.rl.x = dInfo[10].ToFloat();
	mtx.rl.y = dInfo[11].ToFloat();
	mtx.rl.z = dInfo[12].ToFloat();

	IStandard->base.pIF->lpConsole->printf(TString("Swithchec to location <%8.3f, %8.3f, %8.3f>", mtx.rl.x, mtx.rl.y, mtx.rl.z));

	return true;
}
// Console command "e": (un)triggers or (un)ghosts an object. A name picks the first object NOT called that.
bool TConsoleCommandEvent::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x1014abc0
{
	if (dArgs.Length() < 3)
	{
		IStandard->base.pIF->lpConsole->printf("Usage: e eventname object");
		IStandard->base.pIF->lpConsole->printf("Where object is either a name of an object or an id (could be hex or dec)");
		IStandard->base.pIF->lpConsole->printf("Where eventname is one of the following:");
		IStandard->base.pIF->lpConsole->printf("   trigger");
		IStandard->base.pIF->lpConsole->printf("   untrigger");
		IStandard->base.pIF->lpConsole->printf("   ghost");
		IStandard->base.pIF->lpConsole->printf("   unghost");
		return false;
	}

	IObject* pObject = NULL;
	char firstChar = (*dArgs[2])[0];



	if (firstChar >= '0' && firstChar <= '9')
	{
		int id;
		if (dArgs[2].Length() > 1 && (*dArgs[2])[1] == 'x')
		{
			const char* pStr = (*dArgs[2]) + 2;
			id = 0;

			while (*pStr)
			{
				int digit = -1;
				switch (*pStr)
				{
				case '0': case '1': case '2': case '3': case '4':
				case '5': case '6': case '7': case '8': case '9':
					digit = *pStr - '0';
					break;
				case 'a': case 'A': digit = 10; break;
				case 'b': case 'B': digit = 11; break;
				case 'c': case 'C': digit = 12; break;
				case 'd': case 'D': digit = 13; break;
				case 'e': case 'E': digit = 14; break;
				case 'f': case 'F': digit = 15; break;
				}
				if (digit == -1)
					break;
				id = (id << 4) + digit;
				++pStr;
			}
		}













		else
			id = dArgs[2].ToInt();


		pObject = TGO::GetObject(id, false);

		if (!pObject)
		{

			IStandard->base.pIF->lpConsole->printf(TString("Couldn't find object of id %d (hex %X)", id, id));
			return false;
		}
	}
	else
	{

		TArray<IObject*> dList;
		TGO::List_GetAllObjects(dList);
		for (int i = 0; i < dList.Length(); ++i)
		{
			if (dList[i]->m_instanceName != TIDString(dArgs[2])) // original bug: != instead of ==
			{
				pObject = dList[i];
				break;
			}
		}
		if (!pObject)
		{
			IStandard->base.pIF->lpConsole->printf(TString("Couldn't find an object of name '%s'", *dArgs[2]));
		}
	}

	ASSERT(pObject);





	if (false) {} else // original disabled guard preserved from retail
	{
		if (StrICmp(*dArgs[1], "trigger") == 0)
			IObject::GlobalSendTrigger(pObject, false, NULL, false, NULL, false);

		else if (StrICmp(*dArgs[1], "untrigger") == 0)

			IObject::GlobalSendTrigger(pObject, true, NULL, false, NULL, false);

		else if (StrICmp(*dArgs[1], "ghost") == 0)

			pObject->Ghost();

		else if (StrICmp(*dArgs[1], "unghost") == 0)

			pObject->UnGhost();

		else
		{
			IStandard->base.pIF->lpConsole->printf(TString("Unrecognized command '%s'", *dArgs[1]));
			return false;
		}
	}
	return true;
}
// Console command "rumble": records, plays and logs controller rumbles. Needs a player or other character.
bool TConsoleCommandRumble::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x1014b360
{
	ICharacter* pPlayer = gGame->GetPrimaryCharacter();
	if (!pPlayer)
		return false;

	if (dArgs.Length() == 3 && StrICmp(*dArgs[1], "record") == 0)
	{
		static_cast<IRumbleRecorder*>(IRumbleRecorder::GetSingleton())->StartRecording(pPlayer->QueryInputStreamId(), *dArgs[2]);
		return true;
	}
	if (dArgs.Length() == 2 && StrICmp(*dArgs[1], "log") == 0)
	{
		static_cast<IRumbleRecorder*>(IRumbleRecorder::GetSingleton())->LogData();
		return true;
	}
	if (dArgs.Length() == 2 && StrICmp(*dArgs[1], "quit") == 0)
	{
		static_cast<IRumbleRecorder*>(IRumbleRecorder::GetSingleton())->Quit();
		return true;
	}
	if (dArgs.Length() == 2 && StrICmp(*dArgs[1], "stop") == 0)
	{
		static_cast<IRumbleRecorder*>(IRumbleRecorder::GetSingleton())->StopRecording();
		return true;
	}
	if (dArgs.Length() == 3 && StrICmp(*dArgs[1], "resolution") == 0)
	{
		static_cast<IRumbleRecorder*>(IRumbleRecorder::GetSingleton())->SetResolution(dArgs[2].ToFloat());
		return true;
	}
	if (StrICmp(*dArgs[1], "test") == 0)
	{
		if (dArgs.Length() == 3)
			static_cast<IRumbleRecorder*>(IRumbleRecorder::GetSingleton())->SetTestString(*dArgs[2]);
		else
			static_cast<IRumbleRecorder*>(IRumbleRecorder::GetSingleton())->SetTestString(NULL);
		return true;
	}
	if ((dArgs.Length() == 3 || dArgs.Length() == 4) && StrICmp(*dArgs[1], "play") == 0)
	{
		// The original parses the play time and then passes 0 for it.
		float time = 0.0f;
		if (dArgs.Length() == 4)
			time = dArgs[3].ToFloat();
		static_cast<IRumbleRecorder*>(IRumbleRecorder::GetSingleton())->PlayRumble(pPlayer->QueryInputStreamId(), *dArgs[2], 0.0f, 0.0f, 0.0f, false, 0, 0.0f);
		return true;
	}
	return false;
}













// Console command "rumbleScale [scale]": sets the strength of all controller rumble, limited to 0 to 1, and
// prints it. Without a number, only prints it.
bool TConsoleCommandRumbleScale::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x1014b760
{
	if (dArgs.Length() > 1)
	{
		float fScale = dArgs[1].ToFloat();

		if (fScale > 1.0f)
			fScale = 1.0f;
		else if (fScale < 0.0f)
			fScale = 0.0f;
		IStandard->base.pIF->pDynamicParams->rumbleScale = fScale;
	}
	IStandard->base.pIF->lpConsole->printf(TString("Rumble scale: %f", IStandard->base.pIF->pDynamicParams->rumbleScale));
	return true;
}


// Console command "delete <class>": destroys all objects of a class and of the classes derived from it, after a
// quarter of a second. The "I" at the start of the class name can be left out.
bool TConsoleCommandDelete::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x1014b880
{
	if (dArgs.Length() >= 2)
	{
		TScriptDef* pDef = TInstanceManager::FindScriptDef(*dArgs[1]);
		if (!pDef)
			pDef = TInstanceManager::FindScriptDef(*TString("i%s", *dArgs[1]));
		if (pDef)
		{
			TArray<IObject*> dList;
			TGO::List_GetAllObjects(dList);
			int count = 0;
			for (int i = 0; i < dList.Length(); i++)
			{
				if (dList[i]->IsTypeOf(pDef->GetTypeInfo()))
				{
					count++;
					TGO::Object_DestroyDelayed(dList[i], 0.25f, TGDamage());
				}
			}
			IStandard->base.pIF->lpConsole->printf(TString("Total %s deleted: %i:", *dArgs[1], count));
			return true;
		}
		else
		{
			IStandard->base.pIF->lpConsole->printf(TString("Can't find type %s:", *dArgs[1]));
			return false;
		}
	}
	else
	{
		IStandard->base.pIF->lpConsole->printf(TString("Must enter 'delete itype'"));
		return false;
	}
}

// Console command "spawn <class> [mesh]", or "s": creates an object 36 units in front of the player, facing
// him; without a player, of another character or the camera. The class is given without its leading "I". The
// mesh is a number for characters and a file name for mesh objects. An unknown class becomes the character or
// mesh class with the closest name. "spawn -h <class>" only lists the class and those derived from it.
bool TConsoleCommandSpawn::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x1014bc90
{
	if (dArgs.Length() < 2)
	{
		return true;
	}

	if (EqualsI(*dArgs[1], "-h"))
	{
		if (dArgs.Length() == 2)
		{
			return false;
		}

		IStandard->base.pIF->lpConsole->printf(TString("Valid child types of %s:", *dArgs[2]));

		TString message;
		TArray<TString> dList;

		TTypeInfoPrim id = TGO::TypeIdFromString(*dArgs[2]);
		if (id == TTypeInfoPrim())
			id = TGO::TypeIdFromString(*TString("I%s", *dArgs[2]));

		TGO::List_GetTypeNames(dList, id, false);
		for (int i = 0; i < dList.Length() - 1; i++)
		{
			for (int j = i + 1; j < dList.Length(); j++)
			{
				if (dList[i] > dList[j])
				{
					TString temp = dList[i];
					dList[i] = dList[j];
					dList[j] = temp;
				}
			}
		}


		int base = 0;
		TString line;


		for (;;)
		{
			int column;
			for (column = 0; column < 4 && base + column < dList.Length(); column++)
			{
				if (column == 0)
					line = TString("  %-18s", *dList[column + base]);
				else
					line.Append(TString(" %-18s", *dList[column + base]));
			}
			IStandard->base.pIF->lpConsole->printf(line.GetBufPtr());

			if (base + column == dList.Length())
				break;

			base += column;
		}
		IStandard->base.pIF->lpConsole->printf("");
		return false;
	}

	TString instanceName("i%s", *dArgs[1]);

	TScriptDef* pScriptDef = TInstanceManager::FindScriptDef(*instanceName);
	if (!pScriptDef)
	{
		TArray<TTypeInfoPrim> dTypes;
		dTypes.Add(GETID(IMesh));
		dTypes.Add(GETID(ICharacter));

		pScriptDef = TInstanceManager::FindEstimatedScriptDef(*instanceName, dTypes);
	}

	IInstance* pInstance = NULL;
	if (pScriptDef)
		pInstance = TInstanceManager::CreateInstance(pScriptDef->GetTypeInfo());

	TString returnMsg;
	bool bSuccess = false;

	IObject* pObject = rtti_cast<IObject>(pInstance);

	if (pObject)
	{
		ICharacter* pCharacter = rtti_cast<ICharacter>(pObject);
		if (pCharacter && dArgs.Length() > 2)
		{
			pCharacter->m_MeshIdentifier = dArgs[2].ToInt();

			if (dArgs.Length() > 3)
				pCharacter->DynamicSpawnSetIndex(dArgs[3].ToInt());
		}
		if (dArgs.Length() > 2)
		{
			IPickup* pPickup = rtti_cast<IPickup>(pObject);
			// The original never reads pPickup; /Od keeps the dead store.
			IMesh* pMesh = rtti_cast<IStatic>(pObject);
			if (!pMesh)
				pMesh = rtti_cast<IDynamicMesh>(pObject);
			if (!pMesh)
				pMesh = rtti_cast<IAnimatedMesh>(pObject);

			if (pMesh)
			{
				TGMMeshSpec* pSpec = NULL;
				TGMMesh* pGMesh = NULL;
				pMesh->Mesh_Get(pSpec, pGMesh);
				pSpec->m_file = TFileName(*dArgs[2], LOWERCASE);
			}
		}

		ICharacter* pPlayer = gGame->GetPrimaryCharacter();
		TMatrix4 m = pPlayer ? pPlayer->Mtx_GetWorld() : TGO::GetCamera()->Mtx_GetWorld();


		m.rl += m.rz * 36.0f;
		m.rx = -m.rx;
		m.rz = -m.rz;

		if (rtti_cast<IPickup>(pObject))
			m.rl.y += 48.0f;

		pObject->Mtx_SetWorld(m, true);

		IEngine()->pRes->BeginDebugLock();
		bool bAdded = gGame->m_pManagerObject->Add_Dynamic(pObject, false, true);
		IEngine()->pRes->EndDebugLock();
		if (bAdded)
		{
			pObject->UnGhost();
			returnMsg.Set("Spawned an instance of type '%s'.", pObject->GetScriptName());
			bSuccess = true;
		}
		else
		{
			returnMsg.Set("Attempted and failed to spawn instance of type '%s'.", pObject->GetScriptName());
		}
	}
	else
	{
		returnMsg.Set("Attempted and failed to spawn instance of type '%s'.", pScriptDef->m_szScript);
	}

	IStandard->base.pIF->lpConsole->printf(returnMsg);

	TGO::UIMessage(returnMsg, false, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);


	return bSuccess;



}

// Console command "condition <text>": shows whether a dialogue condition is true for the player.
bool TConsoleCommandTestCondition::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x1014cbd0
{
	TString x;

	for (int i = 1; i < dArgs.Length(); i++)
	{
		x.Append(*dArgs[i]);
		x.Append(" ");
	}

	ICharacter* pPlayer = gGame->GetPrimaryCharacter();

	if (!pPlayer)
		return false;

	int result = TGO::Interface_DialogueEngine()->Conditional(pPlayer, *x, NULL);
	if (result == -1)
		TGO::UIMessage("FAILED", false, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);
	else if (result == 1)
		TGO::UIMessage("TRUE", false, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);
	else if (result == 0)
		TGO::UIMessage("FALSE", false, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);

	return true;
}

// TConsoleCommandKill::Execute
bool TConsoleCommandKill::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x1014ce10
{
	gGame->KillNearestCharacterToCamera(true);









	return true;
}
// TConsoleCommandKillAll::Execute
bool TConsoleCommandKillAll::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x1014ce30
{
	gGame->KillAllVisibleCharacters();

	return true;
}
// Prints the names of the files with this extension in a directory, three per line, or that there are none.
void ShowFiles(const char* directory, const char* extension, const char* desc) // FUNCTION: SHH 0x1014ce50
{
	ASSERT(directory);
	ASSERT(extension);
	ASSERT(desc);

	IStandard->base.pIF->lpConsole->printf("");

	TString filespec("%s\\*.%s", directory, extension);
	TArray<TRefFile*> dRef;
	Dir_Find(dRef, filespec, true, false, false);
	if (dRef.Length())
	{

		for (int i = 0; i < dRef.Length(); )
		{
			TString message;

			for (int j = 0; j < 3 && i < dRef.Length(); j++, i++)
			{
				TString append(dRef[i]->name);
				append.Path_StripExt();
				message += TString("%-24s", *append);
			}

			IStandard->base.pIF->lpConsole->printf(*message);
		}
		ClearAndDelete(dRef);
	}
	else
	{
		IStandard->base.pIF->lpConsole->printf(TString("<no valid %s in directory>", desc));
	}

	IStandard->base.pIF->lpConsole->printf("");
}
bool TConsoleCommandChangeMap::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x1014d180
{
	if (dArgs.Length() == 1)
	{
		TString strMap;
		if (gGame->m_pManager_Map->Query_Name(strMap))
			IStandard->base.pIF->lpConsole->printf(TString("   (current map is '%s')", *strMap));
		else
			IStandard->base.pIF->lpConsole->printf("   (currently no map is loaded)");

		ShowFiles("Levels", "ses", "maps");
		return true;
	}


	IMapTrigger::s_mapWasCompleted = true;


	TVariableSystem::GetInstance()->LoadVariableDefinitions(0);

	TGO::Map_Set(TParamsMapSet(*dArgs[1], -1));

	return true;
}
// TConsoleCommandReload::Execute
bool TConsoleCommandReload::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x1014d300
{
	return TGO::PlayerDeathReload("");
}
// Console command "die": kills the player or, without one, another character. Returns false if there is none.
bool TConsoleCommandDie::Execute(const TArray<TString>&) // FUNCTION: SHH 0x1014d320
{
	TEventParams_Die params;
	params.m_allowDeath = true;
	params.m_pDamage = 0;
	params.m_pKilledBy = 0;

	ICharacter* pPlayer = gGame->GetPrimaryCharacter();
	if (!pPlayer)
		return false;
	pPlayer->Event_Die(params);
	return true;
}
bool TConsoleCommandNextmap::Execute(const TArray<TString>&) // FUNCTION: SHH 0x1014d370
{
	if (!gGame->m_pManager_Map->Queue_MapChange("", false, true, "", false))
	{
		TString curName;
		gGame->m_pManager_Map->Query_Name(curName);

		IStandard->base.pIF->lpConsole->printf(TString("Couldn't find 'next' map past map '%s'", *curName));
	}
	else
	{

		gGame->Map_Completed();
	}
	return true;
}
bool TConsoleCommandSay::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x1014d4c0
{
	if (dArgs.Length() != 2 || EqualsI(*dArgs[1], "-h"))
	{
		IStandard->base.pIF->lpConsole->printf("<Help> Enter a recording ID (eg.BFY001), or type text you want to say surrounded by quotes.");
		return true;
	}

	ICharacter* pChar = gGame->GetPrimaryCharacter();
	if (!pChar)
		return false;

	int played = 0;
	if (dArgs[1].Length() == 6 && IsDigit((*dArgs[1])[3]) && IsDigit((*dArgs[1])[4]) && IsDigit((*dArgs[1])[5]))
	{
		played = TGO::Interface_DialogueEngine()->StartExplicitLine(pChar, dArgs[1]);
	}
	else if (dArgs[1].Length() == 3 && IsAlpha((*dArgs[1])[0]) && IsAlpha((*dArgs[1])[1]) && IsAlpha((*dArgs[1])[2]))
	{
		TString Uppercase = dArgs[1];
		Uppercase.ToUpper();
		played = pChar->PlayDialogLine(*Uppercase, NULL, false, false, NULL);
	}
	else
	{
		TString Dummy = "";
		TString DialogueType;
		TString SpeakerTag;
		for (int i = 0, numLines = TGO::Interface_DialogueEngine()->Lines.Length(); i < numLines; ++i)
		{
			TDialogueLine& line = TGO::Interface_DialogueEngine()->Lines[i];
			if (StrICmp(*line.Tag, *dArgs[1]) == 0)
			{
				SpeakerTag.Set(*line.Name.Mid(3, 3));
				line.LastTimePlayed = 0.0f;
				DialogueType.Set(*TGO::Interface_DialogueEngine()->Types[line.TypeIndex].m_name);
				DialogueType.ToUpper();
				break;
			}
		}
		if (!Dummy.IsEmpty()) // original bug: checks Dummy instead of DialogueType
		{
			TGO::Interface_DialogueEngine()->ClearTypeTimer(pChar, Dummy);
			played = TGO::Interface_DialogueEngine()->PlayDialog(pChar, DialogueType, Dummy, Dummy, SpeakerTag, dArgs[1]);
		}
	}
	if (!played)
		IStandard->base.pIF->lpConsole->printf("Could not find dialogue to play.");
	return true;
}










// Returns the name of a memory group in angle brackets, or "?" for an unknown group.
static inline const char* GetBudgetMemoryGroupName(TMemoryGroup group)
{
	switch (group)
	{
	case MEMORYGROUP_ENVIRONMENT_ART: return "<EnvironmentArt>";
	case MEMORYGROUP_CHARACTER_ART: return "<CharacterArt>";
	case MEMORYGROUP_SCRIPT_ANIMATION: return "<Script/Animation>";
	case MEMORYGROUP_LEVEL_DESIGN: return "<LevelDesign>";
	case MEMORYGROUP_CINEMATIC: return "<Cinematic>";
	case MEMORYGROUP_FX_UI: return "<FX/UI>";
	case MEMORYGROUP_AUDIO: return "<Audio>";
	case MEMORYGROUP_PROGRAMMING: return "<Code>";
	case MEMORYGROUP_RENDERER_SYSTEM: return "<RendererSystem>";
	case MEMORYGROUP_FIXED_OVERHEAD: return "<FixedOverhead>";
	case MEMORYGROUP_UNCATEGORIZED: return "<Uncategorized>";
	default: return "?";
	}
}


// Console command "video": does nothing. With a width and a height, it only prints that switching to that
// resolution failed.
bool TConsoleCommandVideo::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x1014da10
{
	bool bShowUsage = false;
	if (dArgs.Length() == 2)
	{
		// Retail compiles no code for the single-argument form.
	}
	else if (dArgs.Length() == 3)
	{
		int nWidth = dArgs[1].ToInt();
		int nHeight = dArgs[2].ToInt();
		if (nWidth > 0 && nHeight > 0)
			IStandard->base.pIF->lpConsole->printf(TString("   Failed to switch to window mode resolution %d x %d", nWidth, nHeight));
	}
	else
		bShowUsage = true;
	return true;
}










// Console command "watch <number>": selects which debug information is drawn for objects, such as health or
// physics. Without a valid number, it lists the modes and returns false.
bool TConsoleCommandWatch::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x1014db10
{
	// Counts the watch modes; the original tests each entry twice.

	int newMode = -1;

	if (dArgs.Length() > 1)
	{
		newMode = dArgs[1].ToInt();

		if (newMode < 0)
			newMode = -1;
		else
		{
			int count;
			for (count = 0; pWatchDesc[count]; count++)
			{
				if (!pWatchDesc[count])
					break;
			}
			if (newMode >= count)
				newMode = -1;
		}
	}

	if (newMode == -1)
	{
		IStandard->base.pIF->lpConsole->printf("Watch modes:");
		for (int i = 0; pWatchDesc[i]; i++)
			IStandard->base.pIF->lpConsole->printf(TString("  %d - %s", i, pWatchDesc[i]));
		return false;
	}

	if (newMode == IStandard->base.pIF->pDynamicParams->watchMode)
	{
		IStandard->base.pIF->lpConsole->printf(TString("Watch mode already set to %s", pWatchDesc[newMode]));
		return true;
	}

	int oldMode = IStandard->base.pIF->pDynamicParams->watchMode;
	IStandard->base.pIF->lpConsole->Variables().SetDelayed("watchmode", *dArgs[1], false);
	IStandard->base.pIF->lpConsole->printf(TString("Watch mode changed from %s to %s", pWatchDesc[oldMode], pWatchDesc[newMode]));
	return true;
}
bool TConsoleCommandCutscene::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x1014ddc0
{

	int index = -1;
	TArray<ICutscene*> dCutscene;
	static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->GetCutsceneList(dCutscene);

	if (dArgs.Length() > 1)
	{
		index = dArgs[1].ToInt();
		if (index < 0)
			index = -1;
		else if (index >= dCutscene.Length())
			index = -1;
	}

	if (index == -1)
	{
		IStandard->base.pIF->lpConsole->printf("Cutscenes:");
		for (int i = 0; i < dCutscene.Length(); i++)
			IStandard->base.pIF->lpConsole->printf(TString("%d - '%s'", i, dCutscene[i]->m_instanceName.ToString().GetBufPtr()));
		return false;
	}
	else
	{
		dCutscene[index]->SendTrigger(dCutscene[index], false);
		return true;
	}
}














// Console command "god [0 or 1]": turns god mode on or off and prints the setting. The printed value is a
// meaningless number, because the text "on" or "off" is formatted as an integer.
bool TConsoleCommandGod::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x1014e010
{
	if (dArgs.Length() > 1)
		IStandard->base.pIF->pDynamicParams->godMode = dArgs[1].ToInt() != 0;

	IStandard->base.pIF->lpConsole->printf(TString("God mode : %d", IStandard->base.pIF->pDynamicParams->godMode ? "on" : "off"));

	return true;
}

// Console command "warp [index]": teleports the player to a warp point. Without an index, lists them.
bool TConsoleCommandWarp::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x1014e100
{

	if (dArgs.Length() == 1)
	{
		TArray<IPointWarp::TWarpData> dList;
		IPointWarp::GetList(dList);
		if (dList.Length() == 0)
			IStandard->base.pIF->lpConsole->printf("Couldn't find any warp-to location!");
		else
		{
			IStandard->base.pIF->lpConsole->printf("The following are valid warp locations:");
			for (int i = 0; i < dList.Length(); i++)
			{
				IPointWarp::TWarpData data = dList[i];
				IStandard->base.pIF->lpConsole->printf(TString("  (idx%4d), (object id %08X), Desc: %s", data.index, data.id, *data.pData->m_desc));
			}
		}
	}
	else
	{
		int idx = AToI(*dArgs[1]);
		IPointWarp* pTarget = IPointWarp::Get(idx);
		if (pTarget)
			IPointWarp::WarpTo(pTarget);
		else
			IStandard->base.pIF->lpConsole->printf(TString("Couldn't find warp index %d", idx));
	}
	return true;
}

// Console command "loginstances": prints and logs the number of objects of each class, sorted by name.
bool TConsoleCommandLogInstances::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x1014e350
{
	TArray<IObject*>* objects = &gGame->m_pManagerObject->QueryObjects();
	THashString<unsigned int, 101> dHash;
	unsigned int* value;
	for (int i = 0; i < objects->Length(); ++i)
	{
		const char* pName = (*objects)[i]->GetScriptName();
		if (dHash.Find(value, pName))
			(*value)++;
		else
			dHash.Insert(pName, 1);
	}
	TArray<const char*> dName;
	TArray<unsigned int> dCount;
	dHash.AccumulateNames(dName);
	dHash.AccumulateData(dCount);
	for (int i = 0; i < dName.Length() - 1; ++i)
	{
		for (int j = i + 1; j < dName.Length(); ++j)
		{
			if (StrICmp(dName[i], dName[j]) > 0)
			{
				const char* temp = dName[i];
				dName[i] = dName[j];
				dName[j] = temp;
				unsigned int tempCount = dCount[i];
				dCount[i] = dCount[j];
				dCount[j] = tempCount;
			}
		}
	}
	int total = 0;
	for (int i = 0; i < dCount.Length(); ++i)
		total += dCount[i];
	Log(TString("---> Logging instance count (%d total)", total));
	IStandard->base.pIF->lpConsole->printf("---------------------");
	for (int i = 0; i < dName.Length(); ++i)
	{
		char buffer[256];
		sprintf(buffer, "%3d %s", dCount[i], dName[i]);
		IStandard->base.pIF->lpConsole->printf(buffer);
		IStandard->base.pLog(buffer);
	}
	IStandard->base.pIF->lpConsole->printf("---------------------");
	IStandard->base.pIF->lpConsole->printf("%d instances logged");
	return true;
}









// Console command "logCharMem": writes three lists of characters to the log: loaded but ghosted, loaded and
// active, and not loaded. A character counts as loaded if it has hit capsules. Disabled ones are left out.
bool TConsoleCommandLogCharMem::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x1014e960
{
	TArray<IObject*> dChar;
	TArray<IObject*> dUnloaded;
	TArray<IObject*> dLoaded;
	TArray<IObject*> dGhostedLoaded;

	TProximity proximity;
	TGO::List_GetNearObject(dChar, proximity, ICharacter::GetClassScriptDef(), true, (unsigned int)-1, true);
	for (int i = 0; i < dChar.Length(); i++)
	{
		if (static_cast<ICharacter*>(dChar[i])->pCapsules)
		{
			if (dChar[i]->Ghosted())
				dGhostedLoaded.Add(dChar[i]);
			else
				dLoaded.Add(dChar[i]);
		}
		else
			dUnloaded.Add(dChar[i]);
	}

	Log(TString("---------------------------------"));
	Log(TString("   Logging Characters In Memory  "));
	Log(TString("---------------------------------"));
	Log(TString(""));
	Log(TString("These characters are ghosted and loaded - possibly we can optimize them:"));
	for (int i = 0; i < dGhostedLoaded.Length(); i++)
		Log(TString("    %s", dGhostedLoaded[i]->GetScriptName()));
	Log(TString(""));
	Log(TString("These characters are active and loaded:"));
	for (int i = 0; i < dLoaded.Length(); i++)
		Log(TString("    %s", dLoaded[i]->GetScriptName()));
	Log(TString(""));
	Log(TString("These characters are not loaded:"));
	for (int i = 0; i < dUnloaded.Length(); i++)
		Log(TString("    %s", dUnloaded[i]->GetScriptName()));
	Log(TString(""));
	Log(TString("---------------------------------"));

	return true;

}

// Console command "logobjectmem [class]": counts the objects of a class, or logs the memory of all classes.
bool TConsoleCommandLogObjectMem::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x1014f780
{
	if (dArgs.Length() >= 2)
	{
		TScriptDef* pDef = TInstanceManager::FindScriptDef(*dArgs[1]);
		if (!pDef)
			pDef = TInstanceManager::FindScriptDef(TString("i%s", *dArgs[1]).GetBufPtr());
		if (pDef)
		{
			TArray<IObject*> dList;
			TGO::List_GetAllObjects(dList);
			int numGhosted = 0;
			int countUnghosted = 0;
			for (int i = 0; i < dList.Length(); ++i)
			{
				if (dList[i]->IsTypeOf(pDef->GetTypeInfo()))
				{
					if (dList[i]->Ghosted())
						++numGhosted;
					else
						++countUnghosted;
				}
			}
			IStandard->base.pIF->lpConsole->printf(TString("Counting %s", *dArgs[1]));
			Log(TString("Counting %s", *dArgs[1]));
			IStandard->base.pIF->lpConsole->printf(TString("-------Total: %i", numGhosted + countUnghosted));
			Log(TString("       Total: %i", numGhosted + countUnghosted));
			IStandard->base.pIF->lpConsole->printf(TString("-----Ghosted: %i", numGhosted));
			Log(TString("     Ghosted: %i", numGhosted));
			IStandard->base.pIF->lpConsole->printf(TString("---Unghosted: %i", countUnghosted));
			Log(TString("   Unghosted: %i", countUnghosted));
		}
		else
		{
			IStandard->base.pIF->lpConsole->printf(TString("Can't find type %s:", *dArgs[1]));
			return false;
		}
	}
	else
		gGame->m_pManagerObject->LogMemory();
	return true;
}

// Console command "logmem": logs the memory used by each group and category. With "physics" or "havok", writes
// the physics memory statistics to a file. The name of a category or group logs nothing, because the functions
// for that are empty; an unknown name prints the list of categories.
bool TConsoleCommandLogMem::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x1014fe60
{
	if (dArgs.Length() < 2)
	{
		MainReportMemory(NULL);
		return true;
	}
	bool showStacks = false;
	int arg = 1;
	if (dArgs.Length() > 2 && StrICmp(*dArgs[arg], "showstacks") == 0)
	{
		showStacks = true;
		++arg;
	}
	TString compare = dArgs[arg++];
	if (StrICmp(*compare, "physics") == 0 || StrICmp(*compare, "havok") == 0)
	{
		physics::CreateMemorySnapshot();
		return true;
	}
	for (; arg < dArgs.Length(); ++arg)
		compare.Append(TString(" %s", *dArgs[arg]));
	int bytesPerDebugAlloc;
	const TMemoryCategory* pCat = Mem_QueryCategory(bytesPerDebugAlloc);
	while (pCat)
	{
		if (StrICmp(pCat->pName, *compare) == 0)
		{
			Mem_LogCategory(pCat, showStacks);
			IStandard->base.pIF->lpConsole->printf(TString("Logging memory category '%s'", pCat->pName));
			break;
		}
		pCat = pCat->pNext;
	}
	if (!pCat)
	{
		pCat = Mem_QueryCategory(bytesPerDebugAlloc);
		while (pCat)
		{
			if (StrNICmp(pCat->pName, *compare, compare.Length()) == 0)
			{
				Mem_LogCategory(pCat, showStacks);
				IStandard->base.pIF->lpConsole->printf(TString("Logging memory category '%s'", pCat->pName));
				break;
			}
			pCat = pCat->pNext;
		}
	}
	if (dArgs.Length() >= 3 && StrICmp(*dArgs[1], "r") == 0)
	{
		int refGroup = dArgs[2].ToInt();
		Mem_LogRefinementGroup(refGroup);
	}
	int seq = dArgs[1].ToInt();
	if (seq)
	{
		Mem_LogSequenceGroup(seq);
		return true;
	}
	if (!pCat)
	{
		for (int i = 0; i < 11; ++i)
		{
			if (StrICmp(*compare, GetBudgetMemoryGroupName((TMemoryGroup)i)) == 0)
			{
				Mem_LogGroup((TMemoryGroup)i, GetBudgetMemoryGroupName((TMemoryGroup)i));
				return true;
			}
		}
	}
	if (!pCat)
	{
		IStandard->base.pIF->lpConsole->printf(TString("Failed to find memory category '%s'", *compare));
		IStandard->base.pIF->lpConsole->printf(TString("Select From:"));
		pCat = Mem_QueryCategory(bytesPerDebugAlloc);
		while (pCat)
		{
			IStandard->base.pIF->lpConsole->printf(TString("     %s", pCat->pName));
			pCat = pCat->pNext;
		}
		IStandard->base.pIF->lpConsole->printf(TString("Failed to find memory category '%s'", *compare));
		return false;
	}
	return true;
}
















// TConsoleCommandReportMem::Execute
bool TConsoleCommandReportMem::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10150680
{
	IStandard->base.pIF->pRes->LogMemoryStats();
	return true;
}
// Adds the names of a class and of all classes derived from it, with one leading dot per level of depth.
static void L_FindScriptDefs(TArray<TString>& dString, TScriptDef* pRoot, int indent) // FUNCTION: SHH 0x10150920 static L_FindScriptDefs
{
	if (!pRoot)
		return;

	TString output;
	for (int i = 0; i < indent; i++)
		output.Append('.');
	output.Append(pRoot->m_szScript);
	dString.Add(output);

	for (TScriptDef* pChild = pRoot->m_pScriptDefChild; pChild; pChild = pChild->m_pScriptDefNextSibling)

		L_FindScriptDefs(dString, pChild, indent + 1);

}
bool TConsoleCommandLogClass::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x101506a0
{
	TString name("IObject");
	if (dArgs.Length() >= 2)
		name = dArgs[1];

	TScriptDef* pDef = TInstanceManager::FindScriptDef(*name);
	if (!pDef)
	{
		IStandard->base.pIF->lpConsole->printf(TString("Couldn't find class of name '%s'", *name));
		return false;
	}

	TArray<TString> dString;
	L_FindScriptDefs(dString, pDef, 0);
	for (int i = 0; i < dString.Length(); i++)
		Log(TString("%s", *dString[i]));

	IStandard->base.pIF->lpConsole->printf(TString("Classes starting at root '%s' (%d items)were logged to your message.log file", *name, dString.Length()));

	return true;
}
// TConsoleCommandCrash::Execute
bool TConsoleCommandCrash::Execute(const TArray<TString>&) // FUNCTION: SHH 0x10150a10
{
	*(int*)0 = 0; // the crash command writes through a null pointer on purpose

	return true;
}
// Console command "trans <sequence> [tween ticks] [skip ticks]": starts a sequence on the player.
bool TConsoleTrans::Execute(const TArray<TString>& dArguments) // FUNCTION: SHH 0x10150a30
{
	if (dArguments.Length() < 2)
	{
		IStandard->base.pIF->lpConsole->printf(TString("Usage: %s <sequencename> [tween ticks] [skip ticks]", *dArguments[0]));
		return true;
	}

	ICharacter* pPlayer = gGame->GetPrimaryCharacter();
	if (!pPlayer)
		return true;

	int tween = 0;
	int skip = 0;
	if (dArguments.Length() >= 3)
		tween = dArguments[2].ToInt();
	if (dArguments.Length() >= 4)
		skip = dArguments[3].ToInt();

	if (!pPlayer->TriggerToSequence(NULL, *dArguments[1], static_cast<float>(tween) * static_cast<double>(TTickTime::m_tickTime), skip, false, 1.0f, false))
		IStandard->base.pIF->lpConsole->printf(TString("Couldn't find sequence %s to transition to", *dArguments[1]));

	return true;
}



// Console command "script <name> [object id]": runs a script on the player, or on the character with this id.
// Does nothing if there is no such character.
bool TConsoleCommandExecuteScript::Execute(const TArray<TString>& dArguments) // FUNCTION: SHH 0x10150c20
{
	if (dArguments.Length() < 2)
	{
		IStandard->base.pIF->lpConsole->printf(TString("Usage: %s <scriptname>", *dArguments[0]));
		return true;
	}

	ICharacter* pCharacter = gGame->GetPrimaryCharacter();
	if (dArguments.Length() > 2)
		pCharacter = rtti_cast<ICharacter>(TGO::GetObject(AToI(*dArguments[2]), false));
	if (pCharacter)
		pCharacter->ExecuteScript(TIDString(dArguments[1]), 0.0f, NULL);

	return true;
}
// Console command "transtarget": like "trans", for the nearest living character known to the player's AI.
bool TConsoleTransTarget::Execute(const TArray<TString>& dArguments) // FUNCTION: SHH 0x10150d80
{
	if (dArguments.Length() < 2)
	{
		IStandard->base.pIF->lpConsole->printf(TString("Usage: %s <sequencename> [tween ticks]", *dArguments[0]));
		return true;
	}

	ICharacter* pPlayer = gGame->GetPrimaryCharacter();
	if (!pPlayer)
		return true;

	TAIWMFact* pFact = pPlayer->GetAI()->GetWorkingMemory()->FindFactCharacterNearest(pPlayer->GetAI(), pPlayer->Mtx_GetPosition(), false, false);
	ICharacter* pTarget = pFact ? (ICharacter*)TGO::GetObject(pFact->GetTargetObject(), false) : NULL;
	if (!pTarget)
	{
		IStandard->base.pIF->lpConsole->printf(TString("Couldn't find valid target"));
		return true;
	}

	int tween = 0;
	if (dArguments.Length() >= 3)
		tween = dArguments[2].ToInt();

	if (!pTarget->TriggerToSequence(NULL, *dArguments[1], static_cast<float>(tween) * static_cast<double>(TTickTime::m_tickTime), 0, false, 1.0f, false))
		IStandard->base.pIF->lpConsole->printf(TString("Couldn't find sequence %s to transition to", *dArguments[1]));

	return true;
}

// Console command "scripttarget <name>": runs a script on the nearest living character known to the player's
// AI, whether enemy or friend. Does nothing if there is none.
bool TConsoleCommandExecuteScriptTarget::Execute(const TArray<TString>& dArguments) // FUNCTION: SHH 0x10151010
{
	if (dArguments.Length() < 2)
	{
		IStandard->base.pIF->lpConsole->printf(TString("Usage: %s <scriptname>", *dArguments[0]));
		return true;
	}

	ICharacter* pPlayer = gGame->GetPrimaryCharacter();
	if (!pPlayer)
		return true;

	TAIWMFact* pFact = pPlayer->GetAI()->GetWorkingMemory()->FindFactCharacterNearest(pPlayer->GetAI(), pPlayer->Mtx_GetPosition(), false, false);
	ICharacter* pTarget = pFact ? (ICharacter*)TGO::GetObject(pFact->GetTargetObject(), false) : NULL;

	if (pTarget)
		pTarget->ExecuteScript(TIDString(dArguments[1]), 0.0f, NULL);

	return true;
}

// Console command "dismember <hex mask>": sets the player's chosen body parts to 0 hit points. A-F, not a-f.
bool TConsoleDismember::Execute(const TArray<TString>& dArguments) // FUNCTION: SHH 0x101511a0
{
	ICharacter* pPrimaryChar = gGame->GetPrimaryCharacter();
	if (!pPrimaryChar)
		return false;
	if (!pPrimaryChar->pScriptData)
		return false;
	if (!pPrimaryChar->pScriptData->m_pLocalHealthManager)
		return false;
	TIDString pMask[40];
	int count = 0;
	for (int i = 0; i < pPrimaryChar->pScriptData->m_pLocalHealthManager->m_dHPGroups.Length(); ++i)
	{
		if (pPrimaryChar->pScriptData->m_pLocalHealthManager->m_dHPGroups[i]->m_HitPoints != 0.0)
			pMask[count++] = pPrimaryChar->pScriptData->m_pLocalHealthManager->m_dHPGroups[i]->m_GroupName;
	}
	if (!count)
		return true;
	if (dArguments.Length() < 2)
	{
		IStandard->base.pIF->lpConsole->printf("Usage: dismember bitmask");
		for (int i = 0; !pMask[i].IsEmpty(); ++i)
			IStandard->base.pIF->lpConsole->printf(TString("  0x%03X %s", 1 << i, pMask[i].ToString().GetBufPtr()));
		return true;
	}
	int mask = 0;
	int maskIdx = 0;
	while ((*dArguments[1])[maskIdx])
	{
		mask <<= 4;
		switch ((*dArguments[1])[maskIdx])
		{
		case '0': case '1': case '2': case '3': case '4':
		case '5': case '6': case '7': case '8': case '9':
			mask += (*dArguments[1])[maskIdx] - '0';
			break;
		case 'A': case 'B': case 'C': case 'D': case 'E': case 'F':
			mask += (*dArguments[1])[maskIdx] - 'A' + 10;
			break;
		case 'a': case 'b': case 'c': case 'd': case 'e': case 'f':
			mask += (*dArguments[1])[maskIdx] - 'A' + 10; // original bug: 'A' instead of 'a'
			break;
		}
		++maskIdx;
	}
	for (int i = 0; !pMask[i].IsEmpty(); ++i)
	{
		if ((1 << i) & mask)
			pPrimaryChar->pScriptData->m_pLocalHealthManager->SetGroupHitPoints(pMask[i], 0.0f);
	}
	Log(TString("Processed 0x%03X", mask));
	return true;
}













// TConsoleLogStrings::Execute
bool TConsoleLogStrings::Execute(const TArray<TString>& dArguments) // FUNCTION: SHH 0x10151880
{
	IStandard->base.LogStrings();
	return true;
}

// Console command "profile [timer]": selects the timer to profile. Without a name, prints the current one.
bool TConsoleProfile::Execute(const TArray<TString>& dArguments) // FUNCTION: SHH 0x101518a0
{
	if (dArguments.Length() < 2)
	{
		if (!TTimerManager::GetProfileName())
			IStandard->base.pIF->lpConsole->printf("Not current profiling...");
		else
			IStandard->base.pIF->lpConsole->printf(TString("Currently profiling timer '%s'", TTimerManager::GetProfileName()));
		return true;
	}


	if (!TTimerManager::SetProfileTimerName(*dArguments[1]))
		IStandard->base.pIF->lpConsole->printf(TString("Timer '%s' could not be found for profiling", *dArguments[1]));
	else
		IStandard->base.pIF->lpConsole->printf(TString("Profile timer set to '%s'", *dArguments[1]));

	return true;
}








// Console command "moveto x y z": puts the player at a position in the world. He keeps facing the same way.
bool TConsoleMoveto::Execute(const TArray<TString>& dArguments) // FUNCTION: SHH 0x10151a80
{
	if (dArguments.Length() < 4)
	{
		IStandard->base.pIF->lpConsole->printf("Format: moveto x y z");
		return true;
	}
	TVector v(dArguments[1].ToFloat(), dArguments[2].ToFloat(), dArguments[3].ToFloat());

	IStandard->base.pIF->lpConsole->printf(TString("Moving to %.2f %.2f %.2f", v.x, v.y, v.z));

	ICharacter* pPlayer = gGame->GetPrimaryCharacter();
	if (!pPlayer)
		return false;

	TMatrix4 matrix = pPlayer->Mtx_GetWorld();
	matrix.rl = v;
	pPlayer->Mtx_SetWorld(matrix, true);
	return true;
}

// Console command "face x y z": turns the player to face a direction, not a point. y is ignored.
bool TConsoleFace::Execute(const TArray<TString>& dArguments) // FUNCTION: SHH 0x10151c60
{
	if (dArguments.Length() < 4)
	{
		IStandard->base.pIF->lpConsole->printf("Format: face x y z (y is ignored)");
		return true;
	}

	TVector v(dArguments[1].ToFloat(), dArguments[2].ToFloat(), dArguments[3].ToFloat());

	ICharacter* pCharacter = gGame->GetPrimaryCharacter();
	if (!pCharacter)
	{
		IStandard->base.pIF->lpConsole->printf(TString("pCharacter is NULL!"));
		return false;
	}

	v.y = 0.0f;
	v.Normalize();
	if (v.Length() == 0.0f)
	{
		IStandard->base.pIF->lpConsole->printf("Don't be dumb.");
		return false;
	}

	IStandard->base.pIF->lpConsole->printf(TString("Making player face %.2f %.2f %.2f", v.x, v.y, v.z));

	TMatrix4 matrix = pCharacter->Mtx_GetWorld();

	matrix.rz = v;
	matrix.ry = TVector::UNITY;
	matrix.rx = TVector::UNITY % matrix.rz;

	pCharacter->Mtx_SetWorld(matrix, true);
	return true;
}

// Console command "lockstream <stream> [true or false]": adds or removes a command lock on its character.
bool TConsoleLockStream::Execute(const TArray<TString>& dArguments) // FUNCTION: SHH 0x10151f90
{
	if (dArguments.Length() < 2)
	{
		IStandard->base.pIF->lpConsole->printf("Format: lockstream <stream> <true/false>");
		return true;
	}
	unsigned char stream = (unsigned char)AToI(*dArguments[1]);
	bool bLock = true;
	if (dArguments.Length() > 2)
	{
		if (StrICmp(*dArguments[2], "true") == 0)
			bLock = true;
		else if (StrICmp(*dArguments[2], "false") == 0)
			bLock = false;
		else
			bLock = AToI(*dArguments[2]) > 0;
	}
	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream(stream, bLock, true);
	return true;
}






// Sets a property of an object from the words of a console command. Works for bool ("t", "f" or a number),
// integer, float, string and color properties; a color needs exactly three numbers. Returns false if nothing
// was set.
bool SetProperty(TProperty* pProperty, IObject* pObject, const TArray<TString>& dValues) // FUNCTION: SHH 0x101520c0
{
	if (dValues.Length() == 0)
		return false;

	bool bResult = false;
	switch (pProperty->GetPropType())
	{
	case eptBool:
		{
			const char* pValue = dValues[0].GetBufPtr();
			bool bValue = false;
			if (*pValue == 't' || *pValue == 'T')
				bValue = true;
			else if (*pValue == 'f' || *pValue == 'F')
				bValue = false;
			else
				bValue = AToI(pValue) != 0;
			*(bool*)pProperty->GetPropertyDataPtr(pObject) = bValue;
			bResult = true;
		}
		break;
	case eptInteger:
		*(int*)pProperty->GetPropertyDataPtr(pObject) = AToI(*dValues[0]);
		bResult = true;
		break;
	case eptFloat:
		*(float*)pProperty->GetPropertyDataPtr(pObject) = AToF(*dValues[0]);
		bResult = true;
		break;
	case eptString:
		((TString*)pProperty->GetPropertyDataPtr(pObject))->Set(*dValues[0]);
		bResult = true;
		break;
	case eptColor:
		if (dValues.Length() == 3)
		{
			((TRGB*)pProperty->GetPropertyDataPtr(pObject))->Set(AToF(*dValues[0]), AToF(*dValues[1]), AToF(*dValues[2]));
			bResult = true;
		}
		break;
	}
	return bResult;
}











// Console command "setprop [-c] <class> "<property>" <value>": sets a property on all objects of a class and of
// the classes derived from it, with or without -c. The property name needs quotes and is case-sensitive.
// Ghosted objects are included, disabled ones are not.
bool TConsoleCommandSetProp::Execute(const TArray<TString>& dArguments) // FUNCTION: SHH 0x10152340
{
	if (dArguments.Length() < 4)
	{
		IStandard->base.pIF->lpConsole->printf("SETPROP: Sets a property for all instances of a class.");
		IStandard->base.pIF->lpConsole->printf("     Note that the property name is case-sensitive.");
		IStandard->base.pIF->lpConsole->printf("     -c option specifies to include child classes.");
		IStandard->base.pIF->lpConsole->printf("Usage: setprop [-c] <classname> \"<property>\" <value>");
		return true;
	}

	bool bIncludeChildren = false;
	int i = 1;
	while ((*dArguments[i])[0] == '-')
	{
		switch ((*dArguments[i])[1])
		{
		case 'C':
		case 'c':
			bIncludeChildren = true;
			break;
		default:
			IStandard->base.pIF->lpConsole->printf(TString("ERROR: unknown option '%c'.", (*dArguments[i])[1]));
			return false;
		}
		i++;
	}
	TScriptDef* pDef = TInstanceManager::FindScriptDef(*dArguments[i]);
	if (pDef)
	{
		TString strProperty(*dArguments[i + 1] + 1);
		strProperty.SetLength(strProperty.Length() - 1);
		TProperty* pProperty = pDef->FindProperty(*strProperty, true);
		if (pProperty)
		{
			TArray<IObject*> dList;
			TProximity proximity;
			TGO::List_GetNearObject(dList, proximity, pDef, bIncludeChildren, (unsigned int)-1, true);
			if (dList.Length())
			{
				TArray<TString> dValues;
				for (int j = i + 2; j < dArguments.Length(); j++)
					dValues.Add(dArguments[j]);

				for (int k = 0; k < dList.Length(); k++)
				{
					IObject* pObject = dList[k];
					if (SetProperty(pProperty, pObject, dValues))
						IStandard->base.pIF->lpConsole->printf(*TString("%s(%d'%s')::\"%s\" Type='%s' set", pObject->GetScriptName(), pObject->id, pObject->m_instanceName, *strProperty, pProperty->GetTypeName()));
					else
						IStandard->base.pIF->lpConsole->printf(*TString("ERROR %s(%d:'%s')::\"%s\" Type='%s' NOT set", pObject->GetScriptName(), pObject->id, pObject->m_instanceName, *strProperty, pProperty->GetTypeName()));
				}
			}
			else
				IStandard->base.pIF->lpConsole->printf("No instances of that class exist");
		}
		else
		{
			IStandard->base.pIF->lpConsole->printf("Class does not contain that property");
			return false;
		}
	}
	else
	{
		IStandard->base.pIF->lpConsole->printf("No class found by that name");
		return false;
	}
	return true;
}

















// Console command "trigger <id or "name"> [-u] [-c [cinematic]]": triggers an object, or untriggers it with -u.
// -c makes it a cinematic trigger; the cinematic's name is only read if another argument follows it.
bool TConsoleCommandTrigger::Execute(const TArray<TString>& dArguments) // FUNCTION: SHH 0x10152a10
{
	if (dArguments.Length() < 2)
	{
		IStandard->base.pIF->lpConsole->printf("TRIGGER: Sends a trigger event to an object.");
		IStandard->base.pIF->lpConsole->printf("Usage: trigger <Object ID>\" [options]");
		IStandard->base.pIF->lpConsole->printf("       trigger \"<Object Name>\" [options]");
		IStandard->base.pIF->lpConsole->printf("  -u : sends an untrigger.");
		IStandard->base.pIF->lpConsole->printf("  -c : sends a cinematic trigger.  Cinematic name is optional but must be in quotes.");
		return true;
	}

	IObject* pObject = NULL;
	TString strObject(dArguments[1]);
	if ((*strObject)[0] == '"')
	{
		strObject = *strObject + 1;
		strObject.SetLength(strObject.Length() - 1);
		pObject = TGO::GetObjectByName(TIDString(strObject));
	}
	else
		pObject = TGO::GetObject(strObject.ToInt(), false);

	if (pObject)
	{
		bool bUntrigger = false;
		bool bCinematic = false;
		TString strCinematic;
		int iArg = 2;
		while (dArguments.Length() > iArg && (*dArguments[iArg])[0] == '-')
		{
			switch ((*dArguments[iArg++])[1])
			{
			case 'u':
			case 'U':
				bUntrigger = true;
				break;
			case 'c':
			case 'C':
				bCinematic = true;
				if (iArg < dArguments.Length() - 1 && (*dArguments[iArg])[0] != '-')
				{
					strCinematic = dArguments[iArg++];
				}
				break;
			default:
				IStandard->base.pIF->lpConsole->printf(TString("ERROR: unknown option '%c'.", (*dArguments[iArg - 1])[1]));
				return false;
			}
		}
		IObject::GlobalSendTrigger(pObject, bUntrigger, NULL, bCinematic, strCinematic.Length() ? &strCinematic : NULL, false);
	}
	else
	{
		IStandard->base.pIF->lpConsole->printf("Object not found.");
		return false;
	}
	return true;
}














// TConsoleCommandMessageBox::Execute
bool TConsoleCommandMessageBox::Execute(const TArray<TString>& dArguments) // FUNCTION: SHH 0x10152e70
{
	return true;









}

// Console command "playcin <name>": plays a cinematic of this level, through the cutscene that triggers it if
// there is one. Without a name, lists the cinematics and returns false.
bool TConsoleCommnadPlaycin::Execute(const TArray<TString>& dArguments) // FUNCTION: SHH 0x10152e80
{
	TArray<IStreamedCinematicManager*> dCinematic;
	TProximity proximity;
	TGO::List_GetNearObject((TArray<IObject*>&)dCinematic, proximity, IStreamedCinematicManager::GetClassScriptDef(), true, (unsigned int)-1, false);
	for (int i = dCinematic.Length() - 1; i >= 0; i--)
	{
		IStreamedCinematicManager* pCinematic = dCinematic[i];
		if (pCinematic->m_strCinematicStream.Length())
			continue;
		dCinematic.Remove(i);
	}

	if (dArguments.Length() < 2)
	{
		if (dCinematic.Length() == 0)
			IStandard->base.pIF->lpConsole->printf("No valid loaded cinematics on this level!");
		else
		{
			IStandard->base.pIF->lpConsole->printf("You must specify a cin name.  Valid names are:");
			for (int i = 0; i < dCinematic.Length(); i++)
				IStandard->base.pIF->lpConsole->printf(TString("   %s", *dCinematic[i]->m_strCinematicStream));
		}
		return false;
	}

	for (int i = 0; i < dCinematic.Length(); i++)
	{
		if (StrICmp(*dCinematic[i]->m_strCinematicStream, *dArguments[1]) == 0)
		{
			IStreamedCinematicManager* pCinematic = dCinematic[i];
			ICutscene* pCutscene = NULL;
			if (pCinematic->IsPlaying())
				pCinematic->UnTrigger();

			TArray<ICutscene*> dCutscene;
			TProximity cutsceneProximity;
			TGO::List_GetNearObject((TArray<IObject*>&)dCutscene, cutsceneProximity, ICutscene::GetClassScriptDef(), true, (unsigned int)-1, false);
			for (int j = 0; j < dCutscene.Length(); j++)
			{
				for (int k = 0; k < dCutscene[j]->m_dPassthroughTrigger.Length(); k++)
				{
					if (dCutscene[j]->m_dPassthroughTrigger[k].GetPtr() == pCinematic)
					{
						pCutscene = dCutscene[j];
						break;
					}
				}
			}

			if (pCutscene)
				IObject::GlobalSendTrigger(pCutscene, false, NULL, false, NULL, false);
			else
				pCinematic->Trigger();

			IStandard->base.pIF->lpConsole->printf("Triggering cinematic!");
			return true;
		}
	}

	IStandard->base.pIF->lpConsole->printf(TString("Couldn't find that cinematic named '%s'.  Valid names are:", *dArguments[1]));
	for (int i = 0; i < dCinematic.Length(); i++)
		IStandard->base.pIF->lpConsole->printf(TString("   %s", *dCinematic[i]->m_strCinematicStream));
	return true;
}

// TConsoleCommandAnimState::Execute
bool TConsoleCommandAnimState::Execute(const TArray<TString>& dArguments) // FUNCTION: SHH 0x10153570
{
	return true;







}
// Console command "funcprofile": only prints that the function profiler is disabled.
bool TConsoleCommandStartFunctionProfiler::Execute(const TArray<TString>& args) // FUNCTION: SHH 0x10153580
{
	// The usage string remains in the PC build with the profiler disabled.
	const char* pUsage = "funcprofile [num frames]";
	IStandard->base.pIF->lpConsole->printf("Function profiler is currently disabled.");
	return true;
}


















// TConsoleCommandFastCAP::Execute
bool TConsoleCommandFastCAP::Execute(const TArray<TString>& args) // FUNCTION: SHH 0x101535c0
{
	return true;






}

// Console command "reloadtable <name>": reloads a cached reaction table from its .csv file.
bool TConsoleCommandReloadTable::Execute(const TArray<TString>& args) // FUNCTION: SHH 0x101535d0
{
	if (args.Length() <= 1)
	{
		IStandard->base.pIF->lpConsole->printf("reloadtable <tablename>");
		return false;
	}

	bool bResult = TReactionTable::ReCache(*args[1]);

	if (!bResult)
		IStandard->base.pIF->lpConsole->printf("reloadtable failed.  Check to make sure the table exists.");

	return bResult;
}
// Console command "reloadweapon <all or name>": reloads the XML data of one weapon or of all weapons.
bool TConsoleCommandReloadWeapon::Execute(const TArray<TString>& args) // FUNCTION: SHH 0x10153670
{
	if (args.Length() <= 1)
	{
		IStandard->base.pIF->lpConsole->printf("reloadweapon <all,weaponname>");
		return false;
	}

	bool bResult = TWeaponManager::GetInstance()->ReloadWeaponXML(*args[1]);

	if (!bResult)
		IStandard->base.pIF->lpConsole->printf("reloadweapon failed.  Check to make sure the weapon exists.");

	return bResult;
}
bool TConsoleCommandReloadCameras::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10153710
{
	TGO::GetCameraManager()->ReloadDefaultCameras();

	return true;
}
// TConsoleCommandReloadAI::Execute
bool TConsoleCommandReloadAI::Execute(const TArray<TString>&) // FUNCTION: SHH 0x10153740
{
	return TAIDatabaseMgr::GetInstance()->LoadAIData();
}
// Prints that the network simulator starts, but has no effect: the simulator calls in TNetwork are stubs.
bool TConsoleCommandNetSimulator::Execute(const TArray<TString>& args) // FUNCTION: SHH 0x10153760
{
	if (TNetwork::IsNetworkSimulatorActive())
	{
		TNetwork::ApplyNetworkSimulator(0, 0, 0);
		IStandard->base.pIF->lpConsole->printf("Stopping network simulator.");
	}
	else
	{
		enum
		{
			MAX_PACKETS_ON_WIRE = 100,
			MIN_EXTRA_PING = 300,
			EXTRA_PING_VARIANCE = 300
		};
		TNetwork::ApplyNetworkSimulator(MAX_PACKETS_ON_WIRE, MIN_EXTRA_PING, EXTRA_PING_VARIANCE);
		IStandard->base.pIF->lpConsole->printf("Starting network simulator on outgoing data.");
	}

	return true;
}
bool TConsoleCommandNetChat::Execute(const TArray<TString>& args) // FUNCTION: SHH 0x101537f0
{
	if (args.Length() != 2)
	{
		IStandard->base.pIF->lpConsole->printf("Broadcast a chat message.");
		return true;
	}
	TGO::NetworkManager()->Chat(TString(*args[1]));
	return true;
}
bool TConsoleCommandVariableOutput::Execute(const TArray<TString>& dParams) // FUNCTION: SHH 0x101538c0
{
	if (dParams.Length() <= 1)
		TVariableSystem::GetInstance()->SaveVariableDefinitions(0);
	else
		TVariableSystem::GetInstance()->SaveVariableDefinitions(dParams[1].GetBufPtr());
	return true;
}
// Moves the camera to the given frame of the recorded camera log; without a number, puts it back.
bool TConsoleCommandSetCameraFrame::Execute(const TArray<TString>& dParams) // FUNCTION: SHH 0x10153920
{
	if (dParams.Length() < 2)
		TGO::Interface_GameMapManager()->m_performanceTracker.SetCameraFrame(-1);
	else
		TGO::Interface_GameMapManager()->m_performanceTracker.SetCameraFrame(dParams[1].ToInt());
	return true;
}
// Command "wound": reloads, resets or ends wounds, or wounds the player or his target. "test" has no effect.
bool TConsoleCommandWound::Execute(const TArray<TString>& dParams) // FUNCTION: SHH 0x10153980
{
	if (dParams.Length() < 2)
	{
		IStandard->base.pIF->lpConsole->printf(TString("Ex: wound reload"));
		IStandard->base.pIF->lpConsole->printf(TString("Ex: wound reset"));
		IStandard->base.pIF->lpConsole->printf(TString("Ex: wound test damage"));
		IStandard->base.pIF->lpConsole->printf(TString("Ex: wound killall"));
		IStandard->base.pIF->lpConsole->printf(TString("Ex: wound player reset"));
		IStandard->base.pIF->lpConsole->printf(TString("Ex: wound target reset"));
		IStandard->base.pIF->lpConsole->printf(TString("Ex: wound player head damage bind_head"));
		IStandard->base.pIF->lpConsole->printf(TString("Ex: wound target head damage bind_head"));
		return false;
	}

	if (StrICmp(*dParams[1], "test") == 0)
	{
		if (dParams.Length() > 2)
			GetWoundManager()->Test(dParams[2]);
		else
		{
			TString empty;
			GetWoundManager()->Test(empty);
		}
		IStandard->base.pIF->lpConsole->printf(TString("WoundManager: test Successful"));
		return true;
	}

	if (StrICmp(*dParams[1], "killall") == 0)
	{
		GetWoundManager()->KillAll(-1);
		IStandard->base.pIF->lpConsole->printf(TString("WoundManager: killall Successful"));
		return true;
	}

	if (StrICmp(*dParams[1], "reload") == 0)
	{
		IStandard->base.pIF->lpConsole->printf(TString("WoundManager: reload Successful"));
		GetWoundManager()->Reload();
	}

	if (StrICmp(*dParams[1], "reset") == 0 || StrICmp(*dParams[1], "reload") == 0)
	{
		TArray<ICharacter*> dChar;
		TProximity proximity;
		TGO::List_GetNearObject((TArray<IObject*>&)dChar, proximity, ICharacter::GetClassScriptDef(), true, (unsigned int)-1, false);
		for (unsigned int i = 0, count = dChar.Length(); i < count; i++)
		{
			static_cast<ICharacterVariationManager*>(ICharacterVariationManager::GetSingleton())->InitCharacterVariation(dChar[i]);
			GetWoundManager()->InitCharacterWounds(dChar[i]);
			GetWoundManager()->ResetCharacterWounds(dChar[i], false);
			IStandard->base.pIF->lpConsole->printf(TString("WoundManager: %s reset Successful", dChar[i]->GetName()));
		}
		return true;
	}

	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (!pPlayer)
		return false;

	if (dParams.Length() > 2)
	{
		if (StrICmp(*dParams[1], "player") == 0)
		{
			if (StrICmp(*dParams[2], "reset") == 0)
			{
				static_cast<ICharacterVariationManager*>(ICharacterVariationManager::GetSingleton())->InitCharacterVariation(pPlayer);
				GetWoundManager()->InitCharacterWounds(pPlayer);
				GetWoundManager()->ResetCharacterWounds(pPlayer, false);
				IStandard->base.pIF->lpConsole->printf(TString("WoundManager: wound player reset Successful"));
				return true;
			}
			if (dParams.Length() >= 5)
			{
				GetWoundManager()->WoundCharacter(pPlayer, THitLocations::NameToFlag(*dParams[2]), TIDString(*dParams[3]), TIDString(*dParams[4]));
				IStandard->base.pIF->lpConsole->printf(TString("WoundManager: wound player Successful"));
				return true;
			}
		}

		if (StrICmp(*dParams[1], "target") == 0)
		{
			ICharacter* pTarget = rtti_cast<ICharacter>(TGO::GetObject(pPlayer->m_script->GetStalkTarget(false), false));
			if (!pTarget)
			{
				IStandard->base.pIF->lpConsole->printf(TString("Can't find a target."));
				return false;
			}

			if (StrICmp(*dParams[2], "reset") == 0)
			{
				static_cast<ICharacterVariationManager*>(ICharacterVariationManager::GetSingleton())->InitCharacterVariation(pTarget);
				GetWoundManager()->InitCharacterWounds(pTarget);
				GetWoundManager()->ResetCharacterWounds(pTarget, false);
				IStandard->base.pIF->lpConsole->printf(TString("WoundManager: wound target reset Successful"));
				return true;
			}
			if (dParams.Length() >= 5)
			{
				GetWoundManager()->WoundCharacter(pTarget, THitLocations::NameToFlag(*dParams[2]), TIDString(*dParams[3]), TIDString(*dParams[4]));
				IStandard->base.pIF->lpConsole->printf(TString("WoundManager: wound target Successful"));
				return true;
			}
		}
	}

	IStandard->base.pIF->lpConsole->printf(TString("WoundManager: wound FAILED. Check your command for errors."));
	IStandard->base.pIF->lpConsole->printf(TString("Ex: wound reload"));
	IStandard->base.pIF->lpConsole->printf(TString("Ex: wound reset"));
	IStandard->base.pIF->lpConsole->printf(TString("Ex: wound test damage"));
	IStandard->base.pIF->lpConsole->printf(TString("Ex: wound killall"));
	IStandard->base.pIF->lpConsole->printf(TString("Ex: wound player reset"));
	IStandard->base.pIF->lpConsole->printf(TString("Ex: wound target reset"));
	IStandard->base.pIF->lpConsole->printf(TString("Ex: wound player head damage bind_head"));
	IStandard->base.pIF->lpConsole->printf(TString("Ex: wound target head damage bind_head"));
	return false;





}
// Interrupts the interactive mesh the player is using. Returns false if there is no player or mesh.
bool TConsoleCommandIMSInterrupt::Execute(const TArray<TString>& dParams) // FUNCTION: SHH 0x10154e50
{
	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (pPlayer)
	{
		IInteractiveMesh* pIMS = pPlayer->GetInteractiveMesh();
		if (pIMS)
		{
			pIMS->Interrupt();
			pPlayer->ExecuteScript(TIDStringLiteral("CallBlendFromCommittedState"), 0.0f, NULL);
			return true;
		}
	}
	return false;
}

// TConsoleCommandIMSGenScriptBind::Execute
bool TConsoleCommandIMSGenScriptBind::Execute(const TArray<TString>& dParams) // FUNCTION: SHH 0x10154f00
{
	TInteractiveMeshManager* unk1 = TInteractiveMeshManager::GetSingleton();
	unk1->GenerateScriptBindInfoFile();
	return false;
}
// TConsoleCommandReloadPackage::Execute
bool TConsoleCommandReloadPackage::Execute(const TArray<TString>& params) // FUNCTION: SHH 0x10154f30
{
	return false;








}
// Applies the named preset to the global reverb. Returns false unless there is exactly one argument.
bool TConsoleCommandReverbPreset::Execute(const TArray<TString>& params) // FUNCTION: SHH 0x10154f40
{
	if (params.Length() == 2)
	{
		TSoundAPI::GetSingleton()->SetReverbPreset(TIDString(params[1]));
		return true;
	}
	return false;
}
// Marks the map as completed, reloads the default variable definitions and queues the same map again.
bool TConsoleCommandReloadMap::Execute(const TArray<TString>& params) // FUNCTION: SHH 0x10154fd0
{




	IMapTrigger::s_mapWasCompleted = true;

	TVariableSystem::GetInstance()->LoadVariableDefinitions(0);
	gGame->Map_QueueReset();
	return true;
}
bool TConsoleCommandStartSequenceEditor::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10155010
{

	TInGameSequenceEditor::Instance()->ExecuteConsoleCommand();
	return true;
}
// Adds ammo to the player's named weapon, or to the held item if no name is given.
bool TConsoleCommandAddAmmoToWeapon::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10155030
{
	TString realWeaponName;
	realWeaponName.Empty();
	if (dArgs.Length() < 2 || !dArgs[1].IsInt())
	{
		IStandard->base.pIF->lpConsole->printf(TString("Usage: AddAmmoToWeapon <ammo amount> [weapon name]"));
		return true;
	}

	int nAmmo = dArgs[1].ToInt();
	if (dArgs.Length() > 2)
		realWeaponName = dArgs[2];

	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (!pPlayer)
		return false;

	if (realWeaponName.IsEmpty() && pPlayer->Inventory()->HeldItem())
		realWeaponName = pPlayer->Inventory()->HeldItem()->GetName();
	else if (realWeaponName.IsEmpty())
	{
		IStandard->base.pIF->lpConsole->printf(TString("Usage: AddAmmoToWeapon <ammo amount> [weapon name]"));
		IStandard->base.pIF->lpConsole->printf(TString("No Weapon specified and no in hand weapon"));
		return true;
	}

	IWeapon* pWeapon = rtti_cast<IWeapon>(pPlayer->Inventory()->FindByName(realWeaponName));
	if (pWeapon)
	{
		pWeapon->Weapon_AddAmmo(nAmmo);
		return true;
	}
	else
	{
		IStandard->base.pIF->lpConsole->printf(TString("Usage: AddAmmoToWeapon <ammo amount> [weapon name]"));
		IStandard->base.pIF->lpConsole->printf(TString("No Weapon with the specified name"));
	}
	return true;
}










#include "StdHashString.h"
#include "StdDynArray.hpp"
#include "StdContainerManager.h"
#include "IObject.h"
#include "StdRtti.h"
#include "IPickup.h"
#include "IStatic.h"
#include "../../Slayer/StdOS/PC/pcStdFile.h"
#include "IWeapon.h"
#include "IInstancePtr.hpp"

struct ICutscene;
struct IStreamedCinematicManager;
struct TRTTI;
struct TRefFile;
// FUNCTION: SHH 0x10158730 ?GetInstance@TVariableSystem@@SAPAU1@XZ
// FUNCTION: SHH 0x101588b0 ??1?$THashString@I$0GF@@@UAE@XZ
// FUNCTION: SHH 0x10158970 ?AccumulateNames@?$THashString@I$0GF@@@QBEXAAU?$TArray@PBD@@@Z
// FUNCTION: SHH 0x10158c60 ??_E?$THashString@I$0GF@@@UAEPAXI@Z
// FUNCTION: SHH 0x10158ca0 ?HashKey@?$THashString@I$0GF@@@QBEIPBD@Z
// FUNCTION: SHH 0x10158d70 ?Clear@?$THashString@I$0GF@@@QAEXXZ
// FUNCTION: SHH 0x10158ec0 ??1?$THashAllocator@I@@QAE@XZ
// FUNCTION: SHH 0x10158fe0 ?Free@?$THashAllocator@I@@QAEPAU?$THashNode@I@@PAU2@@Z
// FUNCTION: SHH 0x10159060 ??0?$TArray@PAUICutscene@@@@QAE@XZ
// FUNCTION: SHH 0x101590e0 ??1?$TArray@PAUICutscene@@@@UAE@XZ
// FUNCTION: SHH 0x101591d0 ?OnHeapSwitch@?$TArray@PAUICutscene@@@@UAEXXZ
// FUNCTION: SHH 0x10159210 ?OnHeapReset@?$TArray@PAUICutscene@@@@UAEXXZ
// FUNCTION: SHH 0x101592d0 ??1?$TArray@PAUIStreamedCinematicManager@@@@UAE@XZ
// FUNCTION: SHH 0x101593c0 ?OnHeapSwitch@?$TArray@PAUIStreamedCinematicManager@@@@UAEXXZ
// FUNCTION: SHH 0x10159400 ?OnHeapReset@?$TArray@PAUIStreamedCinematicManager@@@@UAEXXZ
// FUNCTION: SHH 0x101594c0 ?Remove@?$TArray@PAUIStreamedCinematicManager@@@@QAE_NH@Z
// FUNCTION: SHH 0x10159530 ??$rtti_cast@UIObject@@@@YAPAUIObject@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x101595a0 ??$rtti_cast@UIPickup@@@@YAPAUIPickup@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x10159610 ??$rtti_cast@UIStatic@@@@YAPAUIStatic@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x101596f0 ??0?$TArray@PAUTRefFile@@@@QAE@XZ
// FUNCTION: SHH 0x10159770 ??1?$TArray@PAUTRefFile@@@@UAE@XZ
// FUNCTION: SHH 0x10159860 ?OnHeapSwitch@?$TArray@PAUTRefFile@@@@UAEXXZ
// FUNCTION: SHH 0x101598a0 ?OnHeapReset@?$TArray@PAUTRefFile@@@@UAEXXZ
// FUNCTION: SHH 0x10159960 ??$ClearAndDelete@U?$TArray@PAUTRefFile@@@@@@YAXAAU?$TArray@PAUTRefFile@@@@@Z
// FUNCTION: SHH 0x10159cf0 ??$rtti_cast@UIWeapon@@@@YAPAUIWeapon@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x10159d60 ??_G?$TArray@PAUICutscene@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10159da0 ??_E?$TArray@PAUIStreamedCinematicManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10159de0 ??_G?$TArray@PAUTRefFile@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10159e60 ?At@?$TArray@U?$IInstancePtr@UIObject@@@@@@QAEAAU?$IInstancePtr@UIObject@@@@H@Z
// FUNCTION: SHH 0x10159f50 ?At@?$TArray@PAUICutscene@@@@QAEAAPAUICutscene@@H@Z
// FUNCTION: SHH 0x1015a040 ?At@?$TArray@PAUIStreamedCinematicManager@@@@QAEAAPAUIStreamedCinematicManager@@H@Z
// FUNCTION: SHH 0x1015a130 ?Erase@?$TArray@PAUIStreamedCinematicManager@@@@QAEXPAPAUIStreamedCinematicManager@@0@Z
// FUNCTION: SHH 0x1015a300 ?Clear@?$TArray@PAUTRefFile@@@@QAEXXZ
// FUNCTION: SHH 0x1015a380 ?At@?$TArray@PAUTRefFile@@@@QAEAAPAUTRefFile@@H@Z































#include "IPoint.h"

// FUNCTION: SHH 0x10159a40 ??0?$TArray@UTWarpData@IPointWarp@@@@QAE@XZ

// FUNCTION: SHH 0x10159ac0 ??1?$TArray@UTWarpData@IPointWarp@@@@UAE@XZ

// FUNCTION: SHH 0x10159bd0 ?OnHeapSwitch@?$TArray@UTWarpData@IPointWarp@@@@UAEXXZ

// FUNCTION: SHH 0x10159c10 ?OnHeapReset@?$TArray@UTWarpData@IPointWarp@@@@UAEXXZ

// FUNCTION: SHH 0x10159e20 ??_G?$TArray@UTWarpData@IPointWarp@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1015a470 ?At@?$TArray@UTWarpData@IPointWarp@@@@QAEAAUTWarpData@IPointWarp@@H@Z


#include "IDynamicMesh.h"
#include "StdRtti.h"
#include "CharScriptImplement.h"
#include "StdDynArray.hpp"

struct TRTTI;

// FUNCTION: SHH 0x10159680 ??$rtti_cast@UIDynamicMesh@@@@YAPAUIDynamicMesh@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x1015a210 ?At@?$TArray@PAUHPGroup@TCharScript_LocalHealth@@@@QAEAAPAUHPGroup@TCharScript_LocalHealth@@H@Z


// FUNCTION: SHH 0x101589e0 ?Find@?$THashString@I$0GF@@@QBE_NAAPAIPBD@Z

// FUNCTION: SHH 0x10158aa0 ?Insert@?$THashString@I$0GF@@@QAEXPBDI@Z

// FUNCTION: SHH 0x10158f20 ?Allocate@?$THashAllocator@I@@QAEPAU?$THashNode@I@@XZ

