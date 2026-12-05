#include "GameConsoleCommands.h"
#include "AIDatabase.h"
#include "GO.h"
#include "StdSimple.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"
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


















































































































































































































































































// TConsoleCommandQuit::Execute
bool TConsoleCommandQuit::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10149ad0
{
	return true;

}















































































































































































































































































































































































































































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

void ShowFiles(const char* directory, const char* extension, const char* desc);



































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





































































































bool TConsoleCommandGod::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x1014e010
{
	if (dArgs.Length() > 1)
		IStandard->base.pIF->pDynamicParams->godMode = dArgs[1].ToInt() != 0;

	IStandard->base.pIF->lpConsole->printf(TString("God mode : %d", IStandard->base.pIF->pDynamicParams->godMode ? "on" : "off"));

	return true;
}





























































































































































































































































































// TConsoleCommandReportMem::Execute
bool TConsoleCommandReportMem::Execute(const TArray<TString>& dArgs) // FUNCTION: SHH 0x10150680
{
	IStandard->base.pIF->pRes->LogMemoryStats();
	return true;
}







































// TConsoleCommandCrash::Execute
bool TConsoleCommandCrash::Execute(const TArray<TString>&) // FUNCTION: SHH 0x10150a10
{
	*(int*)0 = 0; // the crash command writes through a null pointer on purpose

	return true;
}






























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




































































// TConsoleLogStrings::Execute
bool TConsoleLogStrings::Execute(const TArray<TString>& dArguments) // FUNCTION: SHH 0x10151880
{
	IStandard->base.LogStrings();
	return true;
}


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




































































































































































































































// TConsoleCommandMessageBox::Execute
bool TConsoleCommandMessageBox::Execute(const TArray<TString>& dArguments) // FUNCTION: SHH 0x10152e70
{
	return true;









}





































































// TConsoleCommandAnimState::Execute
bool TConsoleCommandAnimState::Execute(const TArray<TString>& dArguments) // FUNCTION: SHH 0x10153570
{
	return true;







}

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

bool TConsoleCommandSetCameraFrame::Execute(const TArray<TString>& dParams) // FUNCTION: SHH 0x10153920
{
	if (dParams.Length() < 2)
		TGO::Interface_GameMapManager()->m_performanceTracker.SetCameraFrame(-1);
	else
		TGO::Interface_GameMapManager()->m_performanceTracker.SetCameraFrame(dParams[1].ToInt());
	return true;
}




























































































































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

bool TConsoleCommandReverbPreset::Execute(const TArray<TString>& params) // FUNCTION: SHH 0x10154f40
{
	if (params.Length() == 2)
	{
		TSoundAPI::GetSingleton()->SetReverbPreset(TIDString(params[1]));
		return true;
	}
	return false;
}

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
#include "StdHashString.h"
#include "StdDynArray.hpp"
#include "StdContainerManager.h"
#include "IObject.h"
#include "StdRTTI.h"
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

template THashString<unsigned int, 101>::~THashString();
template void THashString<unsigned int, 101>::AccumulateNames(TArray<char const*>&)const ;
template unsigned int THashString<unsigned int, 101>::HashKey(char const*)const ;
template void THashString<unsigned int, 101>::Clear();
template THashAllocator<unsigned int>::~THashAllocator();
template THashNode<unsigned int>* THashAllocator<unsigned int>::Free(THashNode<unsigned int>*);
template TArray<ICutscene*>::TArray();
template TArray<ICutscene*>::~TArray();
template void TArray<ICutscene*>::OnHeapSwitch();
template void TArray<ICutscene*>::OnHeapReset();
template TArray<IStreamedCinematicManager*>::~TArray();
template void TArray<IStreamedCinematicManager*>::OnHeapSwitch();
template void TArray<IStreamedCinematicManager*>::OnHeapReset();
template bool TArray<IStreamedCinematicManager*>::Remove(int);
template IObject* rtti_cast<IObject>(TRTTI*);
template IPickup* rtti_cast<IPickup>(TRTTI*);
template IStatic* rtti_cast<IStatic>(TRTTI*);
template TArray<TRefFile*>::TArray();
template TArray<TRefFile*>::~TArray();
template void TArray<TRefFile*>::OnHeapSwitch();
template void TArray<TRefFile*>::OnHeapReset();
template void ClearAndDelete<TArray<TRefFile*> >(TArray<TRefFile*>&);
template IWeapon* rtti_cast<IWeapon>(TRTTI*);
template IInstancePtr<IObject>& TArray<IInstancePtr<IObject> >::At(int);
template ICutscene*& TArray<ICutscene*>::At(int);
template IStreamedCinematicManager*& TArray<IStreamedCinematicManager*>::At(int);
template void TArray<IStreamedCinematicManager*>::Erase(IStreamedCinematicManager**, IStreamedCinematicManager**);
template void TArray<TRefFile*>::Clear();
template TRefFile*& TArray<TRefFile*>::At(int);

#include "IPoint.h"

// FUNCTION: SHH 0x10159a40 ??0?$TArray@UTWarpData@IPointWarp@@@@QAE@XZ
template TArray<IPointWarp::TWarpData>::TArray();
// FUNCTION: SHH 0x10159ac0 ??1?$TArray@UTWarpData@IPointWarp@@@@UAE@XZ
template TArray<IPointWarp::TWarpData>::~TArray();
// FUNCTION: SHH 0x10159bd0 ?OnHeapSwitch@?$TArray@UTWarpData@IPointWarp@@@@UAEXXZ
template void TArray<IPointWarp::TWarpData>::OnHeapSwitch();
// FUNCTION: SHH 0x10159c10 ?OnHeapReset@?$TArray@UTWarpData@IPointWarp@@@@UAEXXZ
template void TArray<IPointWarp::TWarpData>::OnHeapReset();
// FUNCTION: SHH 0x10159e20 ??_G?$TArray@UTWarpData@IPointWarp@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1015a470 ?At@?$TArray@UTWarpData@IPointWarp@@@@QAEAAUTWarpData@IPointWarp@@H@Z
template IPointWarp::TWarpData& TArray<IPointWarp::TWarpData>::At(int);

#include "IDynamicMesh.h"
#include "StdRTTI.h"
#include "CharScriptImplement.h"
#include "StdDynArray.hpp"

struct TRTTI;

// FUNCTION: SHH 0x10159680 ??$rtti_cast@UIDynamicMesh@@@@YAPAUIDynamicMesh@@PAUTRTTI@@@Z
template IDynamicMesh* rtti_cast<IDynamicMesh>(TRTTI*);
// FUNCTION: SHH 0x1015a210 ?At@?$TArray@PAUHPGroup@TCharScript_LocalHealth@@@@QAEAAPAUHPGroup@TCharScript_LocalHealth@@H@Z
template TCharScript_LocalHealth::HPGroup*& TArray<TCharScript_LocalHealth::HPGroup*>::At(int);

// FUNCTION: SHH 0x101589e0 ?Find@?$THashString@I$0GF@@@QBE_NAAPAIPBD@Z
template bool THashString<unsigned int, 101>::Find(unsigned int*&, char const*) const;
// FUNCTION: SHH 0x10158aa0 ?Insert@?$THashString@I$0GF@@@QAEXPBDI@Z
template void THashString<unsigned int, 101>::Insert(char const*, unsigned int);
// STUB: SHH 0x10158f20 ?Allocate@?$THashAllocator@I@@QAEPAU?$THashNode@I@@XZ
template THashNode<unsigned int>* THashAllocator<unsigned int>::Allocate();
