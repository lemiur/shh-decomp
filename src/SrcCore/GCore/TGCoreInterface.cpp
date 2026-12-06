#include "StdDynArray.hpp"
#include "AIXML.h"
#include "TXMLPropertyFormatter.hpp"
#include "AIDatabase.h"
#include "AIConditions.h"
#include "AIEvents.h"
#include "AITriggers.h"
#include "GO.h"
#include "ICharacter.h"
#include "TWeaponManager.h"
#include "StdMem_Helper.h"
#include "StdSimple.h"
#include "TSystemsManager.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"
#include "AIConditionMgr.h"
#include "TGCoreInterface.h"
#include "../GMesh/GMBoneGroup.h"
#include "../../Slayer/StdGlobal/StdMapSequencer.h"
#include "gameexec.h"
#include "GameMapManager.h"
#include "NetworkManager.h"
static inline TEInterface* IEngine()
{
	return IStandard->base.pIF;
}
#include "../../Slayer/StdGlobal/StdGlobalLocalizedText.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "ICameraControl.h"
#include "IUIManager.h"
#include "ReactionSystem.h"
#include "AIEnumStrings.h"
#include "../../Slayer/Tools/HavokTools/SurfaceMaterial.h"
#include "../GScriptCore/ScriptBind.h"
#include "GObjects/TMeshInfo.h"
#include "AIStateGoto.h"
#include "AIStateSequence.h"
#include "AIStateUseHint.h"
#include "AIStateStalk.h"
#include "AIActivityCoverNow.h"
#include "AIActivityBrawl.h"
#include "AIActivityOrderlySearch.h"
#include "AIMovementControllerAvoidCharacters.h"
#include "AIMovementControllerIMSInteract.h"
#include "GObjects/InstanceManager.h"





// GLOBAL: SHH 0x11aa5024
TGCoreInterface* TGCoreInterface::sm_pGCoreInterface;

void TGCoreInterface::SetGCoreInterface(TGCoreInterface* pGCoreInterface) // FUNCTION: SHH 0x10883040
{
	sm_pGCoreInterface = pGCoreInterface;
}


void TGCoreInterface::GlobalPreCache() // FUNCTION: SHH 0x10883050
{
	IStandard->base.pIF->pRes->PreCacheGlobalResources();
}


void TGCoreInterface::Init() // FUNCTION: SHH 0x10883070
{
	InitPropertyFiles();



	ICameraControlManager::SetCameraControlManager(GetGCoreInterface()->CreateCameraManager());



	_AI_DEBUG_ValidateSizes();


	for (int i = 0; i < AI_GetNumberOfStates(); i++)
	{
		m_dStateCache.Add(TArray<TAIStateBase *>());
	}

	AI_PreAllocateStates();
}


void TGCoreInterface::InstanceInit() // FUNCTION: SHH 0x10883140
{
	TWeaponManager::CreateInstance();
}


void TGCoreInterface::DeInit() // FUNCTION: SHH 0x10883150
{
	for (int i = 0; i < m_dStateCache.Length(); i++)
	{
		TArray<TAIStateBase *>& dStates = m_dStateCache.At(i);

		for (int j = 0; j < dStates.Length(); j++)
		{
			delete dStates.At(j);
		}
	}

	m_dStateCache.Clear();

	TReactionTable::Term();
	DeInitPropertyFiles();

	TWeaponManager::DeleteInstance();
	TSurfaceEdgePropertyManager::DeleteInstance();
}


void TGCoreInterface::InitPropertyFiles() // FUNCTION: SHH 0x10883220
{
}


void TGCoreInterface::DeInitPropertyFiles() // FUNCTION: SHH 0x10883230
{
}


void TGCoreInterface::SlayEd_Init() // FUNCTION: SHH 0x10883240
{
	InitPropertyFiles();




	ICameraControlManager::SetCameraControlManager(CreateCameraManager());


}

void TGCoreInterface::SlayEd_Deinit() // FUNCTION: SHH 0x10883280
{
	DeInitPropertyFiles();
}

ICameraControlManager* TGCoreInterface::CreateCameraManager() // FUNCTION: SHH 0x108832a0
{
	return new ICameraControlManager;
}

void TGCoreInterface::ScriptAllocatorInit(TIF_Standard* pStandard, const TString&) // FUNCTION: SHH 0x10883320
{
	StdInterfaceAssign(pStandard->base);
	TSystemsManager::InitSystemManager(esmtGame);
}

void TGCoreInterface::ScriptAllocatorDeinit(TIF_Standard* pStandard) // FUNCTION: SHH 0x10883350
{
	TSystemsManager::DeinitSystemManager(esmtGame);
	StdInterfaceAssign(pStandard->base);
}
void TGCoreInterface::DisplayDialogText(int, localization::TText speaker, localization::TText text, IObject*, int, const char*, float) // FUNCTION: SHH 0x10883380 // Verify text and color temporary lifetimes.
{
	if (!IStandard->base.pIF->pDynamicParams->showNoText)
	{
		TGO::UIMessage(speaker.ASCIIString() + TString(" - ") + text.ASCIIString(), false, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), true);
	}
}



void TGCoreInterface::KillDialogText() // FUNCTION: SHH 0x10883510
{
}


void TGCoreInterface::GetAllBoneGroups(void* model, TArray<TCBoneAnimTarget>& dGroups) // FUNCTION: SHH 0x10883520 // Verify the inline bone-target lifetime and factory calls.
{
	if (model)
	{
		dGroups.SetLength(CBG_MAX, TCBoneAnimTarget());
		for (int i = 0; i < CBG_MAX; i++)
			TGMBoneGroupFactory::GetBoneGroup(model, static_cast<TCBoneGroup>(i), dGroups.At(i));
	}
}

_UI::ILoadingScreenManager* TGCoreInterface::CreateLoadingScreen() // FUNCTION: SHH 0x10883600
{
	return new _UI::ILoadingScreenManager;
}

void TGCoreInterface::GetRelaunchParameters(TArray<TString>& dParam, TArray<TString>& dClearParam, const TString& mapname) // FUNCTION: SHH 0x10883680
{
	Log(TString("GetRelaunchParameters: relaunching with checkpoint spawn index %d...", IStandard->base.pIF->pStaticParams->checkpoint));
	IStandard->base.pIF->pStaticParams->sessionName.ReplaceCharacter(' ', '_');

	dParam.Add(TString("controller:%d", IStandard->base.pIF->pStaticParams->idxController));
	dParam.Add(TString("memoryunit:%d", IStandard->base.pIF->pStaticParams->idxMemoryUnit));
	dParam.Add(TString("pack:%d", IStandard->base.pIF->pStaticParams->setPackMode));
	dParam.Add(TString("session:%s", *IStandard->base.pIF->pStaticParams->sessionName));
	dParam.Add(TString("nextmap:%d", IStandard->base.pIF->pStaticParams->nextmap));
	dParam.Add(TString("preservebackbuffer:0"));
	dParam.Add(TString("useSelectScreen:0"));
	dParam.Add(TString("preservelogfile:1"));

	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->SpecialDemoMode)
	{
		bool MapSet = false;
		if (IStandard->base.pIF->pStaticParams->SpecialDemoMode == 1)
		{
			IStandard->base.pIF->pStaticParams->loadPersistentData = false;
			if (StrICmp(*mapname, "shell") && StrICmp(*mapname, "m01_nightmare"))
			{
				dParam.Add(TString("map:shell"));
				MapSet = true;
			}
		}
		else if (IStandard->base.pIF->pStaticParams->SpecialDemoMode == 2)
		{
			IStandard->base.pIF->pStaticParams->loadPersistentData = false;
			if (!StrICmp(*mapname, "M02_SGTown1"))
			{
				dParam.Add(TString("map:m05_hotel"));
				MapSet = true;
			}
			else if (StrICmp(*mapname, "shell") && StrICmp(*mapname, "m01_nightmare") && StrICmp(*mapname, "m05_hotel"))
			{
				dParam.Add(TString("map:shell"));
				MapSet = true;
			}
		}
		else if (IStandard->base.pIF->pStaticParams->SpecialDemoMode == 3 || IStandard->base.pIF->pStaticParams->SpecialDemoMode == 4)
		{
			IStandard->base.pIF->pStaticParams->loadPersistentData = false;
		}
		else if (IStandard->base.pIF->pStaticParams->SpecialDemoMode == 5)
		{
			IStandard->base.pIF->pStaticParams->loadPersistentData = false;
			if (StrICmp(*mapname, "shell") && StrICmp(*mapname, "m05_hotel"))
			{
				dParam.Add(TString("map:shell"));
				MapSet = true;
			}
		}

		if (!MapSet)
		{
			dParam.Add(TString("map:%s", *mapname));
		}
	}
	else
	{
		dParam.Add(TString("map:%s", *mapname));
	}

	dParam.Add(TString("loadpersistentdata:%d", IStandard->base.pIF->pStaticParams->loadPersistentData));
	dParam.Add(TString("previousmap:%s", *IStandard->base.pIF->pStaticParams->levelName));
	dParam.Add(TString("cheats:%d", IStandard->base.pIF->pStaticParams->cheatsEnabled));
	dParam.Add(TString("resurrected:%d", IStandard->base.pIF->pStaticParams->resurrected));
	dParam.Add(TString("checkpoint:%d", IStandard->base.pIF->pStaticParams->checkpoint));
	dParam.Add(TString("spawnindex:%d", IStandard->base.pIF->pStaticParams->spawnIndex));
	dParam.Add(TString("language:%s", *IStandard->base.pIF->pStaticParams->strLanguage));
	dParam.Add(TString("detectdirectlaunch:%d", IStandard->base.pIF->pStaticParams->detectDirectLaunch));
}










int TGCoreInterface::ConvertStringToRank(const char*) // FUNCTION: SHH 0x108840f0
{
	return -1;
}

const char* TGCoreInterface::ConvertRankToString(int) // FUNCTION: SHH 0x10884100
{
	return 0;
}

void TGCoreInterface::PrecacheCharacters() // FUNCTION: SHH 0x10884110
{
	if (bCachedCharacters)
		return;
	bCachedCharacters = true;
	TArray<TString> dNames;
	TGO::List_GetTypeNames(dNames, ICharacter::GetRTTI(), true);
	for (int i = 0; i < dNames.Length(); i++)
	{
		TScriptDef* pDef = TInstanceManager::FindScriptDef(*dNames[i]);
		ICharacter* pCharacter = rtti_cast<ICharacter>(pDef->CreateInstance());













		ASSERTMSG(pCharacter, "Internal Error - Tell Nathan - Default instance could not be casted to a character.");
		if (pCharacter->pBaseInformation)
		{
			TScriptBindInstanceCounter* pCounter = TScriptBindSystem::GetSingleton()->GetInstanceCounter();
			if (pCounter)
				pCounter->m_CharacterNames.AddName(pCharacter->pBaseInformation->m_ScriptName);
			pCharacter->PreCache();
		}
	}
}







void TGCoreInterface::UncacheCharacters() // FUNCTION: SHH 0x108842c0
{
	bCachedCharacters = false;
}
bool TGCoreInterface::SetSequencerMap(const char* pMap, int spawnIndex) // FUNCTION: SHH 0x108842e0
{
	return IEngine()->pMapSequencer->SetCurrentMap(pMap, spawnIndex);
}
void TGCoreInterface::Nextmap() // FUNCTION: SHH 0x10884360
{
	gGame->m_pManager_Map->Queue_MapChange("", false, true, "", false);
}

void TGCoreInterface::GetGameModeNames(TArray<TString>& dModeNames, TArray<int>& dModeFlags) // FUNCTION: SHH 0x108843f0
{
	dModeNames.Add(TString(static_cast<const char*>("Shell")));
	dModeFlags.Add(1);
	dModeNames.Add(TString(static_cast<const char*>("Action")));
	dModeFlags.Add(2);
}



TGPropertyReader* TGCoreInterface::GetPropReader(int readerID) // FUNCTION: SHH 0x108844c0
{
	switch (readerID)
	{
	case 1:
		return m_weaponPropertyReader;
	default:
		return 0;
	}
}


void TGCoreInterface::QueryMemoryBudgets(float* pDst, bool forcePS2, bool forceXbox) // FUNCTION: SHH 0x108844f0
{
	const float* pBudgets = QueryMemoryBudgets(forcePS2, forceXbox);
	MemCpy(pDst, pBudgets, 11 * sizeof(float));
}


void TGCoreInterface::PlayGlobalRumble(const char* rumbleName, float duration, float fadeUpTime, float fadeDownTime, bool loop, int rumbleSource, float range) // FUNCTION: SHH 0x10884530
{
	TGO::GetPrimaryCharacter()->Rumble(rumbleName, duration, fadeUpTime, fadeDownTime, loop, rumbleSource, range);
}

void TGCoreInterface::StopGlobalRumble(const char* rumbleName) // FUNCTION: SHH 0x10884580
{
	TGO::GetPrimaryCharacter()->StopRumble(rumbleName);
}

void TGCoreInterface::Query_Players(TArray<IObject*>& players) // FUNCTION: SHH 0x108845a0
{
	if (TGO::GetPlayer())
		players.Add(TGO::GetPlayer());
}






TAIConditionMgr* TGCoreInterface::AI_AllocateConditionManager() // FUNCTION: SHH 0x108845d0
{
	return new TAIConditionMgr;
}






















































TAIStateBase* TGCoreInterface::AI_AllocateState(int eState, TIDString stateName) // FUNCTION: SHH 0x10886a30
{
	ASSERTMSG(m_dStateCache.Length() == AI_GetNumberOfStates(), "State cache size is incorrect. Tell Graeme.");
	for (int i = 0; i < m_dStateCache[eState].Length(); i++)
	{
		if (m_dStateCache[eState][i]->m_sStateName == stateName)
		{
			TAIStateBase* pState = m_dStateCache[eState][i]->Clone();
			pState->m_eStateType = m_dStateCache[eState][i]->m_eStateType;
			pState->m_sStateName = m_dStateCache[eState][i]->m_sStateName;
			return pState;
		}
	}
	return 0;
}


#define PREALLOCATE_STATE(id, cls, name) { ASSERTMSG(id < AI_GetNumberOfStates(), "State out of range!"); TAIStateBase* pState = new cls; pState->m_eStateType = id; pState->m_sStateName = TIDStringLiteral(name); m_dStateCache.At(id).Add(pState); }


void TGCoreInterface::AI_PreAllocateStates() // FUNCTION: SHH 0x10886cc0
{
	ASSERTMSG(m_dStateCache.Length() == AI_GetNumberOfStates(), "State cache size is incorrect. Tell Graeme.");

	PREALLOCATE_STATE(STATE_Goto, TAIStateGoto, "Goto");
	PREALLOCATE_STATE(STATE_Sequence, TAIStateSequence, "Sequence");
	PREALLOCATE_STATE(STATE_UseHint, TAIStateUseHint, "UseHint");
	PREALLOCATE_STATE(STATE_Stalk, TAIStateStalk, "Stalk");
}

TAIActivity* TGCoreInterface::AI_AllocateActivity(int eActivityType) // FUNCTION: SHH 0x108872a0
{
	switch (eActivityType)
	{
	case ACTIVITYTYPE_CoverNow: { TAIActivity* p = new TAIActivityCoverNow; p->m_eActivityType = ACTIVITYTYPE_CoverNow; return p; } break;
	case ACTIVITYTYPE_Brawl: { TAIActivity* p = new TAIActivityBrawl; p->m_eActivityType = ACTIVITYTYPE_Brawl; return p; } break;
	case ACTIVITYTYPE_OrderlySearch: { TAIActivity* p = new TAIActivityOrderlySearch; p->m_eActivityType = ACTIVITYTYPE_OrderlySearch; return p; }
	}
	return 0;
}

TAIMovementControllerBase* TGCoreInterface::AI_AllocateMovementController(int eController) // FUNCTION: SHH 0x10887430
{
	switch (eController)
	{
	case MOVEMENTCONTROLLER_AvoidCharacters: { TAIMovementControllerBase* p = new TAIMovementControllerAvoidCharacters; p->m_eController = MOVEMENTCONTROLLER_AvoidCharacters; return p; } break;
	case MOVEMENTCONTROLLER_IMSInteract: { TAIMovementControllerBase* p = new TAIMovementControllerIMSInteract; p->m_eController = MOVEMENTCONTROLLER_IMSInteract; return p; }
	}
	return 0;
}
TAIXMLAttributeSetList* TGCoreInterface::AI_AllocateAttributeXmlTemplate() // FUNCTION: SHH 0x10887540
{
	return new TAIDatabaseMgr::TAIXMLAttributeSetListCore;
}

TAIDB_AttributeSetRecord* TGCoreInterface::AI_AllocateAttributeDBRecord() // FUNCTION: SHH 0x108875e0
{
	return new TAIDB_AttributeSetRecord;
}

TAIDB_ConstantsRecord* TGCoreInterface::AI_AllocateConstantsRecord() // FUNCTION: SHH 0x10887660
{
	return new TAIDB_ConstantsRecord;
}

int TGCoreInterface::AI_GetNumberOfActions() // FUNCTION: SHH 0x108876e0
{
	return ACTIONTYPE_MAX_CORE;
}

int TGCoreInterface::AI_GetNumberOfSensors() // FUNCTION: SHH 0x108876f0
{
	return SENSORTYPE_MAX_CORE;
}

int TGCoreInterface::AI_GetNumberOfGoals() // FUNCTION: SHH 0x10887700
{
	return GOALTYPE_MAX_CORE;
}

int TGCoreInterface::AI_GetNumberOfCharacterClasses() // FUNCTION: SHH 0x10887710
{
	return CHARCLASS_MAX_CORE;
}

int TGCoreInterface::AI_GetNumberOfStates() // FUNCTION: SHH 0x10887720
{
	return STATE_MAX_CORE;
}

int TGCoreInterface::AI_GetNumberOfActivities() // FUNCTION: SHH 0x10887730
{
	return ACTIVITYTYPE_MAX_CORE;
}

int TGCoreInterface::AI_GetNumberOfWorldStateProps() // FUNCTION: SHH 0x10887740
{
	return 20;
}

void TGCoreInterface::AI_GetEvents(TArray<TAIEventDef>& dEventDefs) // FUNCTION: SHH 0x10887750
{
	dEventDefs.Clear();

	for (unsigned int i = 0; i < 15; ++i)
	{
		TAIEventDef eventDef;
		eventDef.idsEventName = TIDString(s_AIEventNamesCore[i]);
		dEventDefs.Add(eventDef);
	}

	dEventDefs.At(0).szDlgType = "FSE";
}












TNetworkManager* TGCoreInterface::CreateNetworkManager() // FUNCTION: SHH 0x10887850
{
	return new TNetworkManager;
}








unsigned int TGCoreInterface::StateNameToBit(const char* StateName) // FUNCTION: SHH 0x108878d0
{
	if (!StrICmp(StateName, "ALL")) return ~0u;
	if (!StrICmp(StateName, "IDLE")) return 1u << 0;
	if (!StrICmp(StateName, "FALL")) return 1u << 1;
	if (!StrICmp(StateName, "WALK")) return 1u << 2;
	if (!StrICmp(StateName, "RUN")) return 1u << 3;
	if (!StrICmp(StateName, "STALK")) return 1u << 4;
	if (!StrICmp(StateName, "WALL_HUGGING")) return 1u << 5;
	if (!StrICmp(StateName, "SWIMMING")) return 1u << 6;
	if (!StrICmp(StateName, "SLIDING")) return 1u << 7;
	if (!StrICmp(StateName, "STUN")) return 1u << 8;

	if (!StrICmp(StateName, "OTHER")) return 1u << 28;




	return 0;
}










unsigned int TGCoreInterface::SequenceCategoryToBit(const char* pCategoryName) // FUNCTION: SHH 0x10887a30
{
	if (!StrICmp(pCategoryName, "fullycommitted")) return _sqcat_fullycommitted;
	if (!StrICmp(pCategoryName, "attack")) return _sqcat_attack;
	if (!StrICmp(pCategoryName, "grab")) return _sqcat_grab;
	if (!StrICmp(pCategoryName, "grabreact")) return _sqcat_grabreact;
	if (!StrICmp(pCategoryName, "reaction")) return _sqcat_reaction;
	if (!StrICmp(pCategoryName, "block")) return _sqcat_block;
	if (!StrICmp(pCategoryName, "counter")) return _sqcat_counter;
	if (!StrICmp(pCategoryName, "dodge")) return _sqcat_dodge;
	if (!StrICmp(pCategoryName, "stunned")) return _sqcat_stunned;
	if (!StrICmp(pCategoryName, "falling")) return _sqcat_falling;
	if (!StrICmp(pCategoryName, "stalk")) return _sqcat_stalk;
	if (!StrICmp(pCategoryName, "optional")) return _sqcat_optional;
	if (!StrICmp(pCategoryName, "inair")) return _sqcat_inair;
	if (!StrICmp(pCategoryName, "suspended")) return _sqcat_suspended;
	if (!StrICmp(pCategoryName, "looped")) return _sqcat_looped;
	if (!StrICmp(pCategoryName, "idle")) return _sqcat_idle;
	if (!StrICmp(pCategoryName, "interaction")) return _sqcat_interaction;
	if (!StrICmp(pCategoryName, "knockdown")) return _sqcat_knockdown;
	if (!StrICmp(pCategoryName, "knockedfacedown")) return _sqcat_knockedfacedown;
	if (!StrICmp(pCategoryName, "wallsplat")) return _sqcat_wallsplat;
	if (!StrICmp(pCategoryName, "onehit")) return _sqcat_onehit;
	if (!StrICmp(pCategoryName, "nolayer")) return _sqcat_nolayer;
	if (!StrICmp(pCategoryName, "locked")) return _sqcat_locked;
	if (!StrICmp(pCategoryName, "doNotSetFriction")) return _sqcat_doNotSetFriction;
	if (!StrICmp(pCategoryName, "AND")) return _sqcat_AND;
	if (!StrICmp(pCategoryName, "low")) return _sqcat_low;
	if (!StrICmp(pCategoryName, "ceiling")) return _sqcat_ceiling;
	if (!StrICmp(pCategoryName, "smoothinterp")) return _sqcat_smoothinterp;
	if (!StrICmp(pCategoryName, "cinematic")) return _sqcat_cinematic;
	if (!StrICmp(pCategoryName, "idletrans")) return _sqcat_idletrans;
	if (!StrICmp(pCategoryName, "headmove")) return _sqcat_headmove;
	if (!StrICmp(pCategoryName, "notmoving")) return _sqcat_notmoving;
	if (!StrICmp(pCategoryName, "run")) return _sqcat_run;
	if (!StrICmp(pCategoryName, "walk")) return _sqcat_walk;
	if (!StrICmp(pCategoryName, "ignoreguard")) return _sqcat_ignoreguard;
	if (!StrICmp(pCategoryName, "jump")) return _sqcat_jump;
	return 0;
}


















TString TGCoreInterface::BitsToSequenceCategoryString(TBitField<96> cats) // FUNCTION: SHH 0x10887e90
{
	TString str;

	if (cats.IsSet(_sqcat_fullycommitted)) str.Append(TString("%s%s", str.Length() ? ", " : "", "fullycommitted"));
	if (cats.IsSet(_sqcat_reaction)) str.Append(TString("%s%s", str.Length() ? ", " : "", "reaction"));
	if (cats.IsSet(_sqcat_reactionHitsOtherChars)) str.Append(TString("%s%s", str.Length() ? ", " : "", "reactionHitsOtherChars"));
	if (cats.IsSet(_sqcat_block)) str.Append(TString("%s%s", str.Length() ? ", " : "", "block"));
	if (cats.IsSet(_sqcat_falling)) str.Append(TString("%s%s", str.Length() ? ", " : "", "falling"));
	if (cats.IsSet(_sqcat_stalk)) str.Append(TString("%s%s", str.Length() ? ", " : "", "stalk"));
	if (cats.IsSet(_sqcat_attack)) str.Append(TString("%s%s", str.Length() ? ", " : "", "attack"));
	if (cats.IsSet(_sqcat_optional)) str.Append(TString("%s%s", str.Length() ? ", " : "", "optional"));
	if (cats.IsSet(_sqcat_inair)) str.Append(TString("%s%s", str.Length() ? ", " : "", "inair"));
	if (cats.IsSet(_sqcat_suspended)) str.Append(TString("%s%s", str.Length() ? ", " : "", "suspended"));
	if (cats.IsSet(_sqcat_looped)) str.Append(TString("%s%s", str.Length() ? ", " : "", "looped"));
	if (cats.IsSet(_sqcat_idle)) str.Append(TString("%s%s", str.Length() ? ", " : "", "idle"));
	if (cats.IsSet(_sqcat_interaction)) str.Append(TString("%s%s", str.Length() ? ", " : "", "interaction"));
	if (cats.IsSet(_sqcat_knockdown)) str.Append(TString("%s%s", str.Length() ? ", " : "", "knockdown"));
	if (cats.IsSet(_sqcat_grab)) str.Append(TString("%s%s", str.Length() ? ", " : "", "grab"));
	if (cats.IsSet(_sqcat_grabreact)) str.Append(TString("%s%s", str.Length() ? ", " : "", "grabreact"));
	if (cats.IsSet(_sqcat_knockedfacedown)) str.Append(TString("%s%s", str.Length() ? ", " : "", "knockedfacedown"));
	if (cats.IsSet(_sqcat_wallsplat)) str.Append(TString("%s%s", str.Length() ? ", " : "", "wallsplat"));
	if (cats.IsSet(_sqcat_counter)) str.Append(TString("%s%s", str.Length() ? ", " : "", "counter"));
	if (cats.IsSet(_sqcat_onehit)) str.Append(TString("%s%s", str.Length() ? ", " : "", "onehit"));
	if (cats.IsSet(_sqcat_smoothinterp)) str.Append(TString("%s%s", str.Length() ? ", " : "", "smoothinterp"));
	if (cats.IsSet(_sqcat_cinematic)) str.Append(TString("%s%s", str.Length() ? ", " : "", "cinematic"));
	if (cats.IsSet(_sqcat_idletrans)) str.Append(TString("%s%s", str.Length() ? ", " : "", "idletrans"));
	if (cats.IsSet(_sqcat_nolayer)) str.Append(TString("%s%s", str.Length() ? ", " : "", "nolayer"));
	if (cats.IsSet(_sqcat_headmove)) str.Append(TString("%s%s", str.Length() ? ", " : "", "headmove"));
	if (cats.IsSet(_sqcat_locked)) str.Append(TString("%s%s", str.Length() ? ", " : "", "locked"));
	if (cats.IsSet(_sqcat_notmoving)) str.Append(TString("%s%s", str.Length() ? ", " : "", "notmoving"));
	if (cats.IsSet(_sqcat_run)) str.Append(TString("%s%s", str.Length() ? ", " : "", "run"));
	if (cats.IsSet(_sqcat_walk)) str.Append(TString("%s%s", str.Length() ? ", " : "", "walk"));
	if (cats.IsSet(_sqcat_ignoreguard)) str.Append(TString("%s%s", str.Length() ? ", " : "", "ignoreguard"));
	if (cats.IsSet(_sqcat_doNotSetFriction)) str.Append(TString("%s%s", str.Length() ? ", " : "", "doNotSetFriction"));
	if (cats.IsSet(_sqcat_aiunreachable)) str.Append(TString("%s%s", str.Length() ? ", " : "", "aiunreachable"));
	if (cats.IsSet(_sqcat_allowInventoryLayers)) str.Append(TString("%s%s", str.Length() ? ", " : "", "allowInventoryLayers"));
	if (cats.IsSet(_sqcat_jump)) str.Append(TString("%s%s", str.Length() ? ", " : "", "jump"));
	if (cats.IsSet(_sqcat_allowIK)) str.Append(TString("%s%s", str.Length() ? ", " : "", "allowIK"));
	if (cats.IsSet(_sqcat_AND)) str.Append(TString("%s%s", str.Length() ? ", " : "", "AND"));
	if (cats.IsSet(_sqcat_dodge)) str.Append(TString("%s%s", str.Length() ? ", " : "", "dodge"));
	if (cats.IsSet(_sqcat_stunned)) str.Append(TString("%s%s", str.Length() ? ", " : "", "stunned"));
	if (cats.IsSet(_sqcat_nonReactive)) str.Append(TString("%s%s", str.Length() ? ", " : "", "nonReactive"));
	if (cats.IsSet(_sqcat_low)) str.Append(TString("%s%s", str.Length() ? ", " : "", "low"));
	if (cats.IsSet(_sqcat_ceiling)) str.Append(TString("%s%s", str.Length() ? ", " : "", "ceiling"));
	return str;
}

#include "AIGoalIdle.h"
#include "AIGoalKillEnemy.h"
#include "AIGoalSatisfyInterest.h"
#include "AIGoalUseHint.h"
#include "AIGoalEscapeDanger.h"
#include "AIGoalSearchForLostTarget.h"
#include "AIGoalReload.h"
#include "AIGoalSuppressWhileExposed.h"
#include "AIGoalInvestigate.h"
#include "AIGoalReacquireTarget.h"
#include "AIGoalAmbush.h"
#include "AIGoalReactToWeaponDrawn.h"
#include "AIGoalFlee.h"
#include "AIGoalPatrol.h"
#include "AIGoalAcquireWeapon.h"
#include "AIGoalCover.h"
#include "AIGoalObeyMoveOrder.h"
#include "AIGoalAttackOpportunity.h"

#include "AISensorDamage.h"
#include "AISensorLostTarget.h"
#include "AISensorSeeCharacter.h"
#include "AISensorInterestPoint.h"
#include "AISensorMeleeTargetStatus.h"
#include "AISensorCoverPoint.h"
#include "AISensorSuppressed.h"
#include "AISensorCoverRegion.h"
#include "AISensorFleeToRegion.h"
#include "AISensorTargetInContainmentRegion.h"
#include "AISensorTargetWeaponDrawn.h"
#include "AISensorTargetIsAimingAtMe.h"
#include "AISensorHearCharacter.h"
#include "AISensorHearDisturbance.h"
#include "AISensorNearbyWeapons.h"
#include "AISensorInfoBounds.h"
#include "AISensorSquadAggression.h"
#include "AISensorAttackOpportunities.h"

#include "AIActionIdle.h"
#include "AIActionAttack.h"
#include "AIActionArmWeapon.h"
#include "AIActionRushEnemy.h"
#include "AIActionAttackMelee.h"
#include "AIActionAttackMeleeWait.h"
#include "AIActionGotoHint.h"
#include "AIActionUseHint.h"
#include "AIActionStalkEnemy.h"
#include "AIActionLoadWeapon.h"
#include "AIActionCoverIn.h"
#include "AIActionCoverOut.h"
#include "AIActionCoverInSuppressed.h"
#include "AIActionFindSquadTarget.h"
#include "AIActionSearch.h"
#include "AIActionSearchFromCover.h"
#include "AIActionLoadWeaponCovered.h"
#include "AIActionAttackExposed.h"
#include "AIActionAttackFromCover.h"
#include "AIActionMoveInCoverRegion.h"
#include "AIActionPeekFromHint.h"
#include "AIActionLookAtDisturbance.h"
#include "AIActionGotoDisturbance.h"
#include "AIActionGotoObject.h"
#include "AIActionUseObject.h"
#include "AIActionApproachEnemy.h"
#include "AIActionObeyMoveOrder.h"
#include "AIActionAttackObject.h"
#include "AIActionFaceTarget.h"
#include "AIActionTargetSquadEnemy.h"
#include "AIActionTargetCharacter.h"
#include "AIActionTargetDisturbance.h"
#include "AIActionTargetScripted.h"

#define AI_ALLOC_ACTION(id, cls) case id: { TAIActionBase* p = new cls; p->m_eActionType = id; return p; } break;
#define AI_ALLOC_GOAL(id, cls) case id: { TAIGoalBase* p = new cls; p->m_eGoalType = id; return p; } break;
#define AI_ALLOC_SENSOR(id, cls) case id: { TAISensorBase* p = new cls; p->m_eSensorType = id; return p; } break;

TAIActionBase* TGCoreInterface::AI_AllocateAction(int eAction) // FUNCTION: SHH 0x10884650
{
	switch (eAction)
	{
	AI_ALLOC_ACTION(ACTIONTYPE_Idle, TAIActionIdle)
	AI_ALLOC_ACTION(ACTIONTYPE_Attack, TAIActionAttack)
	AI_ALLOC_ACTION(ACTIONTYPE_ArmWeapon, TAIActionArmWeapon)
	AI_ALLOC_ACTION(ACTIONTYPE_RushEnemy, TAIActionRushEnemy)
	AI_ALLOC_ACTION(ACTIONTYPE_AttackMelee, TAIActionAttackMelee)
	AI_ALLOC_ACTION(ACTIONTYPE_AttackMeleeWait, TAIActionAttackMeleeWait)
	AI_ALLOC_ACTION(ACTIONTYPE_GotoHint, TAIActionGotoHint)
	AI_ALLOC_ACTION(ACTIONTYPE_UseHint, TAIActionUseHint)
	AI_ALLOC_ACTION(ACTIONTYPE_StalkEnemy, TAIActionStalkEnemy)
	AI_ALLOC_ACTION(ACTIONTYPE_LoadWeapon, TAIActionLoadWeapon)
	AI_ALLOC_ACTION(ACTIONTYPE_CoverIn, TAIActionCoverIn)
	AI_ALLOC_ACTION(ACTIONTYPE_CoverOut, TAIActionCoverOut)
	AI_ALLOC_ACTION(ACTIONTYPE_CoverInSuppressed, TAIActionCoverInSuppressed)
	AI_ALLOC_ACTION(ACTIONTYPE_FindSquadTarget, TAIActionFindSquadTarget)
	AI_ALLOC_ACTION(ACTIONTYPE_Search, TAIActionSearch)
	AI_ALLOC_ACTION(ACTIONTYPE_SearchFromCover, TAIActionSearchFromCover)
	AI_ALLOC_ACTION(ACTIONTYPE_LoadWeaponCovered, TAIActionLoadWeaponCovered)
	AI_ALLOC_ACTION(ACTIONTYPE_AttackExposed, TAIActionAttackExposed)
	AI_ALLOC_ACTION(ACTIONTYPE_AttackFromCover, TAIActionAttackFromCover)
	AI_ALLOC_ACTION(ACTIONTYPE_MoveInCoverRegion, TAIActionMoveInCoverRegion)
	AI_ALLOC_ACTION(ACTIONTYPE_PeekFromHint, TAIActionPeekFromHint)
	AI_ALLOC_ACTION(ACTIONTYPE_LookAtDisturbance, TAIActionLookAtDisturbance)
	AI_ALLOC_ACTION(ACTIONTYPE_GotoDisturbance, TAIActionGotoDisturbance)
	AI_ALLOC_ACTION(ACTIONTYPE_GotoObject, TAIActionGotoObject)
	AI_ALLOC_ACTION(ACTIONTYPE_UseObject, TAIActionUseObject)
	AI_ALLOC_ACTION(ACTIONTYPE_ApproachEnemy, TAIActionApproachEnemy)
	AI_ALLOC_ACTION(ACTIONTYPE_ObeyMoveOrder, TAIActionObeyMoveOrder)
	AI_ALLOC_ACTION(ACTIONTYPE_AttackObject, TAIActionAttackObject)
	AI_ALLOC_ACTION(ACTIONTYPE_FaceTarget, TAIActionFaceTarget)
	AI_ALLOC_ACTION(ACTIONTYPE_TargetSquadEnemy, TAIActionTargetSquadEnemy)
	AI_ALLOC_ACTION(ACTIONTYPE_TargetCharacter, TAIActionTargetCharacter)
	AI_ALLOC_ACTION(ACTIONTYPE_TargetDisturbance, TAIActionTargetDisturbance)
	case ACTIONTYPE_TargetScripted: { TAIActionBase* p = new TAIActionTargetScripted; p->m_eActionType = ACTIONTYPE_TargetScripted; return p; }
	}
	return 0;
}

TAIGoalBase* TGCoreInterface::AI_AllocateGoal(int eGoal) // FUNCTION: SHH 0x10885830
{
	switch (eGoal)
	{
	AI_ALLOC_GOAL(GOALTYPE_Idle, TAIGoalIdle)
	AI_ALLOC_GOAL(GOALTYPE_KillEnemy, TAIGoalKillEnemy)
	AI_ALLOC_GOAL(GOALTYPE_SatisfyInterest, TAIGoalSatisfyInterest)
	AI_ALLOC_GOAL(GOALTYPE_UseHint, TAIGoalUseHint)
	AI_ALLOC_GOAL(GOALTYPE_EscapeDanger, TAIGoalEscapeDanger)
	AI_ALLOC_GOAL(GOALTYPE_SearchForLostTarget, TAIGoalSearchForLostTarget)
	AI_ALLOC_GOAL(GOALTYPE_Reload, TAIGoalReload)
	AI_ALLOC_GOAL(GOALTYPE_SuppressWhileExposed, TAIGoalSuppressWhileExposed)
	AI_ALLOC_GOAL(GOALTYPE_Investigate, TAIGoalInvestigate)
	AI_ALLOC_GOAL(GOALTYPE_ReacquireTarget, TAIGoalReacquireTarget)
	AI_ALLOC_GOAL(GOALTYPE_Ambush, TAIGoalAmbush)
	AI_ALLOC_GOAL(GOALTYPE_ReactToWeaponDrawn, TAIGoalReactToWeaponDrawn)
	AI_ALLOC_GOAL(GOALTYPE_Flee, TAIGoalFlee)
	AI_ALLOC_GOAL(GOALTYPE_Patrol, TAIGoalPatrol)
	AI_ALLOC_GOAL(GOALTYPE_AcquireWeapon, TAIGoalAcquireWeapon)
	AI_ALLOC_GOAL(GOALTYPE_Cover, TAIGoalCover)
	AI_ALLOC_GOAL(GOALTYPE_ObeyMoveOrder, TAIGoalObeyMoveOrder)
	case GOALTYPE_AttackOpportunity: { TAIGoalBase* p = new TAIGoalAttackOpportunity; p->m_eGoalType = GOALTYPE_AttackOpportunity; return p; }
	}
	return 0;
}

TAISensorBase* TGCoreInterface::AI_AllocateSensor(int eSensor) // FUNCTION: SHH 0x10886130
{
	switch (eSensor)
	{
	AI_ALLOC_SENSOR(SENSORTYPE_Damage, TAISensorDamage)
	AI_ALLOC_SENSOR(SENSORTYPE_LostTarget, TAISensorLostTarget)
	AI_ALLOC_SENSOR(SENSORTYPE_SeeCharacter, TAISensorSeeCharacter)
	AI_ALLOC_SENSOR(SENSORTYPE_InterestPoint, TAISensorInterestPoint)
	AI_ALLOC_SENSOR(SENSORTYPE_MeleeTargetStatus, TAISensorMeleeTargetStatus)
	AI_ALLOC_SENSOR(SENSORTYPE_CoverPoint, TAISensorCoverPoint)
	AI_ALLOC_SENSOR(SENSORTYPE_Suppressed, TAISensorSuppressed)
	AI_ALLOC_SENSOR(SENSORTYPE_CoverRegion, TAISensorCoverRegion)
	AI_ALLOC_SENSOR(SENSORTYPE_FleeToRegion, TAISensorFleeToRegion)
	AI_ALLOC_SENSOR(SENSORTYPE_TargetInContainmentRegion, TAISensorTargetInContainmentRegion)
	AI_ALLOC_SENSOR(SENSORTYPE_TargetWeaponDrawn, TAISensorTargetWeaponDrawn)
	AI_ALLOC_SENSOR(SENSORTYPE_TargetIsAimingAtMe, TAISensorTargetIsAimingAtMe)
	AI_ALLOC_SENSOR(SENSORTYPE_HearCharacter, TAISensorHearCharacter)
	AI_ALLOC_SENSOR(SENSORTYPE_HearDisturbance, TAISensorHearDisturbance)
	AI_ALLOC_SENSOR(SENSORTYPE_NearbyWeapons, TAISensorNearbyWeapons)
	AI_ALLOC_SENSOR(SENSORTYPE_InfoBounds, TAISensorInfoBounds)
	AI_ALLOC_SENSOR(SENSORTYPE_SquadAggression, TAISensorSquadAggression)
	case SENSORTYPE_AttackOpportunities: { TAISensorBase* p = new TAISensorAttackOpportunities; p->m_eSensorType = SENSORTYPE_AttackOpportunities; return p; }
	}
	return 0;
}

// FUNCTION: SHH 0x1088c4e0 ?Clear@?$TArray@U?$TArray@PAUTAIStateBase@@@@@@QAEXXZ
// FUNCTION: SHH 0x1088c5a0 ?Add@?$TArray@U?$TArray@PAUTAIStateBase@@@@@@QAEHABU?$TArray@PAUTAIStateBase@@@@@Z
// FUNCTION: SHH 0x1088dcb0 ?At@?$TArray@U?$TArray@PAUTAIStateBase@@@@@@QAEAAU?$TArray@PAUTAIStateBase@@@@H@Z
// FUNCTION: SHH 0x1088dda0 ?Expand@?$TArray@U?$TArray@PAUTAIStateBase@@@@@@AAEXH@Z
// FUNCTION: SHH 0x1088de40 ?MoveToNewBuffer@?$TArray@U?$TArray@PAUTAIStateBase@@@@@@AAEXXZ
// FUNCTION: SHH 0x1088dec0 ??0?$TArray@PAUTAIStateBase@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10890b20 ?SetAllocLength@?$TArray@U?$TArray@PAUTAIStateBase@@@@@@QAEXH@Z
// FUNCTION: SHH 0x10890c80 ?Allocate@?$TArray@U?$TArray@PAUTAIStateBase@@@@@@CAPAU?$TArray@PAUTAIStateBase@@@@H@Z
// FUNCTION: SHH 0x108922b0 ?Erase@?$TArray@U?$TArray@PAUTAIStateBase@@@@@@QAEXPAU?$TArray@PAUTAIStateBase@@@@0@Z
// FUNCTION: SHH 0x108924a0 ??$Add@PBQAUTAIStateBase@@@?$TArray@PAUTAIStateBase@@@@QAEXPBQAUTAIStateBase@@0@Z
// FUNCTION: SHH 0x10893ee0 ?Reset@?$TArray@PAUTAIStateBase@@@@QAEXXZ

template void TArray<TArray<TAIStateBase*> >::Clear();
template int TArray<TArray<TAIStateBase*> >::Add(TArray<TAIStateBase*> const&);
template TArray<TAIStateBase*>& TArray<TArray<TAIStateBase*> >::At(int);
template void TArray<TArray<TAIStateBase*> >::Expand(int);
template void TArray<TArray<TAIStateBase*> >::MoveToNewBuffer();
template TArray<TAIStateBase*>::TArray(TArray<TAIStateBase*> const&);
template void TArray<TArray<TAIStateBase*> >::SetAllocLength(int);
template TArray<TAIStateBase*>* TArray<TArray<TAIStateBase*> >::Allocate(int);
template void TArray<TArray<TAIStateBase*> >::Erase(TArray<TAIStateBase*>*, TArray<TAIStateBase*>*);
template void TArray<TAIStateBase*>::Add<TAIStateBase* const*>(TAIStateBase* const*, TAIStateBase* const*);
template void TArray<TAIStateBase*>::Reset();
// FUNCTION: SHH 0x10890d90 ?Add@?$TArray@PAUTAIStateBase@@@@QAEXABU1@@Z
template void TArray<TAIStateBase*>::Add(TArray<TAIStateBase*> const&);
// FUNCTION: SHH 0x10893800 ??4?$TArray@PAUTAIStateBase@@@@QAEAAU0@ABU0@@Z
template TArray<TAIStateBase*>& TArray<TAIStateBase*>::operator=(TArray<TAIStateBase*> const&);

// FUNCTION: SHH 0x1088c760 ??0?$TArray@UTAIXMLAttributeSetStanceData@@@@QAE@XZ
template TArray<TAIXMLAttributeSetStanceData>::TArray();
// FUNCTION: SHH 0x1088df90 ?At@?$TArray@UTAIXMLAttributeSetStanceData@@@@QAEAAUTAIXMLAttributeSetStanceData@@H@Z
template TAIXMLAttributeSetStanceData& TArray<TAIXMLAttributeSetStanceData>::At(int);
// FUNCTION: SHH 0x10890e20 ?SetLength@?$TArray@UTAIXMLAttributeSetStanceData@@@@QAEXHABUTAIXMLAttributeSetStanceData@@@Z
template void TArray<TAIXMLAttributeSetStanceData>::SetLength(int, TAIXMLAttributeSetStanceData const&);
// FUNCTION: SHH 0x108924e0 ??0?$TArray@UTAIXMLAttributeSetStanceData@@@@QAE@ABU0@@Z
template TArray<TAIXMLAttributeSetStanceData>::TArray(TArray<TAIXMLAttributeSetStanceData> const&);
// FUNCTION: SHH 0x108925b0 ?Add@?$TArray@UTAIXMLAttributeSetStanceData@@@@QAEHABUTAIXMLAttributeSetStanceData@@@Z
template int TArray<TAIXMLAttributeSetStanceData>::Add(TAIXMLAttributeSetStanceData const&);
// FUNCTION: SHH 0x108927f0 ?Erase@?$TArray@UTAIXMLAttributeSetStanceData@@@@QAEXPAUTAIXMLAttributeSetStanceData@@0@Z
template void TArray<TAIXMLAttributeSetStanceData>::Erase(TAIXMLAttributeSetStanceData*, TAIXMLAttributeSetStanceData*);
// FUNCTION: SHH 0x108928f0 ?SetAllocLength@?$TArray@UTAIXMLAttributeSetStanceData@@@@QAEXH@Z
template void TArray<TAIXMLAttributeSetStanceData>::SetAllocLength(int);
// FUNCTION: SHH 0x10892a60 ?Expand@?$TArray@UTAIXMLAttributeSetStanceData@@@@AAEXH@Z
template void TArray<TAIXMLAttributeSetStanceData>::Expand(int);
// FUNCTION: SHH 0x108938e0 ??4?$TArray@UTAIXMLAttributeSetStanceData@@@@QAEAAU0@ABU0@@Z
template TArray<TAIXMLAttributeSetStanceData>& TArray<TAIXMLAttributeSetStanceData>::operator=(TArray<TAIXMLAttributeSetStanceData> const&);
// FUNCTION: SHH 0x108939c0 ?Add@?$TArray@UTAIXMLAttributeSetStanceData@@@@QAEXABU1@@Z
template void TArray<TAIXMLAttributeSetStanceData>::Add(TArray<TAIXMLAttributeSetStanceData> const&);
// FUNCTION: SHH 0x10893a50 ?Allocate@?$TArray@UTAIXMLAttributeSetStanceData@@@@CAPAUTAIXMLAttributeSetStanceData@@H@Z
template TAIXMLAttributeSetStanceData* TArray<TAIXMLAttributeSetStanceData>::Allocate(int);
// FUNCTION: SHH 0x10893aa0 ?MoveToNewBuffer@?$TArray@UTAIXMLAttributeSetStanceData@@@@AAEXXZ
template void TArray<TAIXMLAttributeSetStanceData>::MoveToNewBuffer();
// FUNCTION: SHH 0x10893f90 ?Reset@?$TArray@UTAIXMLAttributeSetStanceData@@@@QAEXXZ
template void TArray<TAIXMLAttributeSetStanceData>::Reset();
// FUNCTION: SHH 0x10894050 ??$Add@PBUTAIXMLAttributeSetStanceData@@@?$TArray@UTAIXMLAttributeSetStanceData@@@@QAEXPBUTAIXMLAttributeSetStanceData@@0@Z
template void TArray<TAIXMLAttributeSetStanceData>::Add<TAIXMLAttributeSetStanceData const*>(TAIXMLAttributeSetStanceData const*, TAIXMLAttributeSetStanceData const*);

// FUNCTION: SHH 0x1088c7e0 ??0?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@QAE@XZ
template TArray<TAIDB_ConstantsRecord::TDBInterestPointType>::TArray();
// FUNCTION: SHH 0x1088c860 ??0?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@QAE@XZ
template TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>::TArray();
// FUNCTION: SHH 0x1088e760 ?At@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@QAEAAUTDBInterestPointType@TAIDB_ConstantsRecord@@H@Z
template TAIDB_ConstantsRecord::TDBInterestPointType& TArray<TAIDB_ConstantsRecord::TDBInterestPointType>::At(int);
// FUNCTION: SHH 0x1088e850 ?At@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@QAEAAUTDBAggressionLevel@TAIDB_ConstantsRecord@@H@Z
template TAIDB_ConstantsRecord::TDBAggressionLevel& TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>::At(int);
// FUNCTION: SHH 0x1088e940 ??$XML_ElementList@UTDBInterestPointType@TAIDB_ConstantsRecord@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIDB_ConstantsRecord::TDBInterestPointType>(TXMLPropertyFormatter&, char const*, TArray<TAIDB_ConstantsRecord::TDBInterestPointType>&, int);
// FUNCTION: SHH 0x1088eae0 ??$XML_ElementList@UTDBInterestPointType@TAIDB_ConstantsRecord@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIDB_ConstantsRecord::TDBInterestPointType>(TXMLPropertyFormatter&, char const*, TArray<TAIDB_ConstantsRecord::TDBInterestPointType>&, int);
// FUNCTION: SHH 0x1088ec10 ??$XML_ElementList@UTDBInterestPointType@TAIDB_ConstantsRecord@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIDB_ConstantsRecord::TDBInterestPointType>(TXMLPropertyFormatter&, char const*, TArray<TAIDB_ConstantsRecord::TDBInterestPointType>&, int);
// FUNCTION: SHH 0x1088ede0 ??$XML_ElementList@UTDBInterestPointType@TAIDB_ConstantsRecord@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@H@Z
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TAIDB_ConstantsRecord::TDBInterestPointType>(TXMLPropertyFormatter&, char const*, TArray<TAIDB_ConstantsRecord::TDBInterestPointType>&, int);
// FUNCTION: SHH 0x1088ee70 ??$XML_ElementList@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIDB_ConstantsRecord::TDBAggressionLevel>(TXMLPropertyFormatter&, char const*, TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>&, int);
// FUNCTION: SHH 0x1088f010 ??$XML_ElementList@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIDB_ConstantsRecord::TDBAggressionLevel>(TXMLPropertyFormatter&, char const*, TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>&, int);
// FUNCTION: SHH 0x1088f140 ??$XML_ElementList@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIDB_ConstantsRecord::TDBAggressionLevel>(TXMLPropertyFormatter&, char const*, TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>&, int);
// FUNCTION: SHH 0x1088f310 ??$XML_ElementList@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@H@Z
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TAIDB_ConstantsRecord::TDBAggressionLevel>(TXMLPropertyFormatter&, char const*, TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>&, int);
// FUNCTION: SHH 0x10890f90 ?SetLength@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@QAEXHABUTDBInterestPointType@TAIDB_ConstantsRecord@@@Z
template void TArray<TAIDB_ConstantsRecord::TDBInterestPointType>::SetLength(int, TAIDB_ConstantsRecord::TDBInterestPointType const&);
// FUNCTION: SHH 0x108910c0 ?SetLength@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@QAEXHABUTDBAggressionLevel@TAIDB_ConstantsRecord@@@Z
template void TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>::SetLength(int, TAIDB_ConstantsRecord::TDBAggressionLevel const&);

// FUNCTION: SHH 0x1088d2d0 ??0?$TArray@UTAIDB_AttributeSetRecord@@@@QAE@XZ
template TArray<TAIDB_AttributeSetRecord>::TArray();
// FUNCTION: SHH 0x1088d350 ??1?$TArray@UTAIDB_AttributeSetRecord@@@@UAE@XZ
template TArray<TAIDB_AttributeSetRecord>::~TArray();
// FUNCTION: SHH 0x1088d450 ?OnHeapSwitch@?$TArray@UTAIDB_AttributeSetRecord@@@@UAEXXZ
template void TArray<TAIDB_AttributeSetRecord>::OnHeapSwitch();
// FUNCTION: SHH 0x1088d490 ?OnHeapReset@?$TArray@UTAIDB_AttributeSetRecord@@@@UAEXXZ
template void TArray<TAIDB_AttributeSetRecord>::OnHeapReset();
// FUNCTION: SHH 0x1088d7c0 ?Clear@?$TArray@UTAIEventDef@@@@QAEXXZ
template void TArray<TAIEventDef>::Clear();
// FUNCTION: SHH 0x1088d850 ?Add@?$TArray@UTAIEventDef@@@@QAEHABUTAIEventDef@@@Z
template int TArray<TAIEventDef>::Add(TAIEventDef const&);
// FUNCTION: SHH 0x1088e080 ??$XML_ElementList@UTAIXMLAttributeSetStanceData@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLAttributeSetStanceData@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIXMLAttributeSetStanceData>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLAttributeSetStanceData>&, int);
// FUNCTION: SHH 0x1088e260 ??$XML_ElementList@UTAIXMLAttributeSetStanceData@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLAttributeSetStanceData@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIXMLAttributeSetStanceData>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLAttributeSetStanceData>&, int);
// FUNCTION: SHH 0x1088e3d0 ??$XML_ElementList@UTAIXMLAttributeSetStanceData@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLAttributeSetStanceData@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIXMLAttributeSetStanceData>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLAttributeSetStanceData>&, int);
// FUNCTION: SHH 0x1088e5c0 ??$XML_ElementList@UTAIXMLAttributeSetStanceData@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIXMLAttributeSetStanceData@@@@H@Z
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TAIXMLAttributeSetStanceData>(TXMLPropertyFormatter&, char const*, TArray<TAIXMLAttributeSetStanceData>&, int);
// FUNCTION: SHH 0x1088fd40 ?At@?$TArray@UTAIDB_AttributeSetRecord@@@@QAEAAUTAIDB_AttributeSetRecord@@H@Z
template TAIDB_AttributeSetRecord& TArray<TAIDB_AttributeSetRecord>::At(int);
// FUNCTION: SHH 0x1088fe40 ??$Destroy@PAUTAIDB_AttributeSetRecord@@@opt@@YAXPAUTAIDB_AttributeSetRecord@@0@Z
template void opt::Destroy<TAIDB_AttributeSetRecord*>(TAIDB_AttributeSetRecord*, TAIDB_AttributeSetRecord*);
// FUNCTION: SHH 0x10890270 ?At@?$TArray@UTAIEventDef@@@@QAEAAUTAIEventDef@@H@Z
template TAIEventDef& TArray<TAIEventDef>::At(int);
// FUNCTION: SHH 0x10890360 ?Expand@?$TArray@UTAIEventDef@@@@AAEXH@Z
template void TArray<TAIEventDef>::Expand(int);
// FUNCTION: SHH 0x10890400 ?MoveToNewBuffer@?$TArray@UTAIEventDef@@@@AAEXXZ
template void TArray<TAIEventDef>::MoveToNewBuffer();
// FUNCTION: SHH 0x10890480 ??$Destroy@PAUTAIEventDef@@@opt@@YAXPAUTAIEventDef@@0@Z
template void opt::Destroy<TAIEventDef*>(TAIEventDef*, TAIEventDef*);
// FUNCTION: SHH 0x10890530 ??$XML_ElementList@UTAIDB_AttributeSetRecord@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIDB_AttributeSetRecord@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIDB_AttributeSetRecord>(TXMLPropertyFormatter&, char const*, TArray<TAIDB_AttributeSetRecord>&, int);
// FUNCTION: SHH 0x10890700 ??$XML_ElementList@UTAIDB_AttributeSetRecord@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIDB_AttributeSetRecord@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIDB_AttributeSetRecord>(TXMLPropertyFormatter&, char const*, TArray<TAIDB_AttributeSetRecord>&, int);
// FUNCTION: SHH 0x10890860 ??$XML_ElementList@UTAIDB_AttributeSetRecord@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIDB_AttributeSetRecord@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIDB_AttributeSetRecord>(TXMLPropertyFormatter&, char const*, TArray<TAIDB_AttributeSetRecord>&, int);
// FUNCTION: SHH 0x10890a30 ??$XML_ElementList@UTAIDB_AttributeSetRecord@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAIDB_AttributeSetRecord@@@@H@Z
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TAIDB_AttributeSetRecord>(TXMLPropertyFormatter&, char const*, TArray<TAIDB_AttributeSetRecord>&, int);
// FUNCTION: SHH 0x10891310 ?SetLength@?$TArray@UTAIDB_AttributeSetRecord@@@@QAEXHABUTAIDB_AttributeSetRecord@@@Z
template void TArray<TAIDB_AttributeSetRecord>::SetLength(int, TAIDB_AttributeSetRecord const&);
// FUNCTION: SHH 0x108915c0 ?SetAllocLength@?$TArray@UTAIEventDef@@@@QAEXH@Z
template void TArray<TAIEventDef>::SetAllocLength(int);
// FUNCTION: SHH 0x10891730 ?Allocate@?$TArray@UTAIEventDef@@@@CAPAUTAIEventDef@@H@Z
template TAIEventDef* TArray<TAIEventDef>::Allocate(int);
// FUNCTION: SHH 0x10892b00 ??0?$TArray@UTMovementControllerEntry@@@@QAE@ABU0@@Z
template TArray<TMovementControllerEntry>::TArray(TArray<TMovementControllerEntry> const&);
// FUNCTION: SHH 0x10892bd0 ??0?$TArray@UTEventConfidenceEffect@@@@QAE@ABU0@@Z
template TArray<TEventConfidenceEffect>::TArray(TArray<TEventConfidenceEffect> const&);
// FUNCTION: SHH 0x10892e40 ?Add@?$TArray@UTAIDB_AttributeSetRecord@@@@QAEHABUTAIDB_AttributeSetRecord@@@Z
template int TArray<TAIDB_AttributeSetRecord>::Add(TAIDB_AttributeSetRecord const&);
// FUNCTION: SHH 0x108930b0 ?Erase@?$TArray@UTAIDB_AttributeSetRecord@@@@QAEXPAUTAIDB_AttributeSetRecord@@0@Z
template void TArray<TAIDB_AttributeSetRecord>::Erase(TAIDB_AttributeSetRecord*, TAIDB_AttributeSetRecord*);
// FUNCTION: SHH 0x108931b0 ?SetAllocLength@?$TArray@UTAIDB_AttributeSetRecord@@@@QAEXH@Z
template void TArray<TAIDB_AttributeSetRecord>::SetAllocLength(int);
// FUNCTION: SHH 0x10893330 ?Expand@?$TArray@UTAIDB_AttributeSetRecord@@@@AAEXH@Z
template void TArray<TAIDB_AttributeSetRecord>::Expand(int);
// FUNCTION: SHH 0x108935b0 ?Erase@?$TArray@UTAIEventDef@@@@QAEXPAUTAIEventDef@@0@Z
template void TArray<TAIEventDef>::Erase(TAIEventDef*, TAIEventDef*);
// FUNCTION: SHH 0x10893c00 ?Allocate@?$TArray@UTAIDB_AttributeSetRecord@@@@CAPAUTAIDB_AttributeSetRecord@@H@Z
template TAIDB_AttributeSetRecord* TArray<TAIDB_AttributeSetRecord>::Allocate(int);
// FUNCTION: SHH 0x10893c50 ?MoveToNewBuffer@?$TArray@UTAIDB_AttributeSetRecord@@@@AAEXXZ
template void TArray<TAIDB_AttributeSetRecord>::MoveToNewBuffer();
// FUNCTION: SHH 0x1088dc70 ??_E?$TArray@UTAIDB_AttributeSetRecord@@@@UAEPAXI@Z

// FUNCTION: SHH 0x1088b170 ??1TAIXMLAttributeSetList@@UAE@XZ
// FUNCTION: SHH 0x1088b190 ?XML_Serialize@TAIXMLAttributeSetList@@UAEXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH 0x1088b1a0 ?GetNumAttribSets@TAIXMLAttributeSetList@@UAEHXZ
// FUNCTION: SHH 0x1088b1b0 ??_ETAIXMLAttributeSetList@@UAEPAXI@Z
// FUNCTION: SHH 0x1088b1f0 ??_GTAIXMLAttributeSetListCore@TAIDatabaseMgr@@UAEPAXI@Z
// FUNCTION: SHH 0x1088b270 ??_E?$TAIXMLAttributeSetListBase@UTAIDB_AttributeSetRecord@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1088c050 ??0TAIDB_ConstantsRecord@@QAE@XZ
// FUNCTION: SHH 0x1088c1d0 ?XML_Serialize@TAIDB_ConstantsRecord@@UAEXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH 0x1088c440 ?XML_Serialize@?$TAIXMLAttributeSetListBase@UTAIDB_AttributeSetRecord@@@@UAEXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH 0x1088c490 ?GetNumAttribSets@?$TAIXMLAttributeSetListBase@UTAIDB_AttributeSetRecord@@@@UAEHXZ
// FUNCTION: SHH 0x1088c4b0 ?GetRecordByIndex@?$TAIXMLAttributeSetListBase@UTAIDB_AttributeSetRecord@@@@UAEPAUTAIDB_AttributeSetRecord@@H@Z
// FUNCTION: SHH 0x10891860 ??0TAIDB_AttributeSetRecord@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10891a80 ??0TAIAttributes_Data@TAIAttributes@@QAE@ABU01@@Z
// FUNCTION: SHH 0x10893690 ??4TAIDB_AttributeSetRecord@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x108937a0 ??4TAIEventDef@@QAEAAU0@ABU0@@Z

















// FUNCTION: SHH 0x1088ae60 ??1TCBoneAnimTarget@@QAE@XZ // Needs the animation lane's TCBoneAnimTarget declaration and special members.
// FUNCTION: SHH 0x1088aeb0 ??_GTAIActionLookAtDisturbance@@UAEPAXI@Z
// FUNCTION: SHH 0x1088af00 ??_ETAIActionObeyMoveOrder@@UAEPAXI@Z
// FUNCTION: SHH 0x1088af40 ??_ETAIActionAttackObject@@UAEPAXI@Z
// FUNCTION: SHH 0x1088af80 ??_GTAIGoalCover@@UAEPAXI@Z
// FUNCTION: SHH 0x1088afc0 ??_GTAIGoalObeyMoveOrder@@UAEPAXI@Z
// FUNCTION: SHH 0x1088b000 ?Save@TAISensorTargetWeaponDrawn@@UAEXXZ
// FUNCTION: SHH 0x1088b010 ?Load@TAISensorTargetWeaponDrawn@@UAEXXZ
// FUNCTION: SHH 0x1088b020 ??_GTAISensorTargetWeaponDrawn@@UAEPAXI@Z
// FUNCTION: SHH 0x1088b070 ??_ETAISensorMeleeTargetStatus@@UAEPAXI@Z
// FUNCTION: SHH 0x1088b0b0 ??_ETAISensorInfoBounds@@UAEPAXI@Z
// FUNCTION: SHH 0x1088b0f0 ??_ETAIActivityOrderlySearch@@UAEPAXI@Z
// FUNCTION: SHH 0x1088b490 ?XML_Serialize@TAIDB_AttributeSetRecord@@UAEXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH 0x1088c8e0 ??$XML_ElementList@UTDBInterestPointType@TAIDB_ConstantsRecord@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@H@Z
// FUNCTION: SHH 0x1088ca40 ??$XML_ElementList@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@H@Z
// FUNCTION: SHH 0x1088cba0 ??$XML_Element@UTAIXMLAttributeSetStanceList@@@TXMLPropertyFormatter@@QAEXPBDAAUTAIXMLAttributeSetStanceList@@00@Z
#include "XMLDataLoader.hpp"
template void TXMLPropertyFormatter::XML_Element<TAIXMLAttributeSetStanceList>(char const*, TAIXMLAttributeSetStanceList&, char const*, char const*);
// FUNCTION: SHH 0x1088cd40 ??$XML_ElementList@UTAIXMLAttributeSetStanceData@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIXMLAttributeSetStanceData@@@@H@Z // Needs a recovered template body, its full element type or a retail caller to emit it.
template void TXMLPropertyFormatter::XML_ElementList<TAIXMLAttributeSetStanceData>(char const*, TArray<TAIXMLAttributeSetStanceData>&, int);
// FUNCTION: SHH 0x1088cea0 ??$XML_Element@UTEventConfidenceEffectList@@@TXMLPropertyFormatter@@QAEXPBDAAUTEventConfidenceEffectList@@00@Z // Needs a recovered template body, its full element type or a retail caller to emit it.
template void TXMLPropertyFormatter::XML_Element<TEventConfidenceEffectList>(char const*, TEventConfidenceEffectList&, char const*, char const*);
// FUNCTION: SHH 0x1088cff0 ??$XML_Element@UTMovementControllerEntryList@@@TXMLPropertyFormatter@@QAEXPBDAAUTMovementControllerEntryList@@00@Z // Needs a recovered template body, its full element type or a retail caller to emit it.
template void TXMLPropertyFormatter::XML_Element<TMovementControllerEntryList>(char const*, TMovementControllerEntryList&, char const*, char const*);
// FUNCTION: SHH 0x1088d140 ??$XML_ChildValue@I@TXMLPropertyFormatter@@QAEXPBDAAI@Z // Needs a recovered template body, its full element type or a retail caller to emit it.
template void TXMLPropertyFormatter::XML_ChildValue<unsigned int>(char const*, unsigned int&);
// FUNCTION: SHH 0x1088d560 ?SetLength@?$TArray@UTCBoneAnimTarget@@@@QAEXHABUTCBoneAnimTarget@@@Z
template void TArray<TCBoneAnimTarget>::SetLength(int, const TCBoneAnimTarget&);
// FUNCTION: SHH 0x1088d6a0 ??0TCBoneAnimTarget@@QAE@ABU0@@Z // Needs the animation lane's TCBoneAnimTarget declaration and special members.
// FUNCTION: SHH 0x1088db00 ??$XML_ElementList@UTAIDB_AttributeSetRecord@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAIDB_AttributeSetRecord@@@@H@Z
// FUNCTION: SHH 0x1088e670 ?At@?$TArray@W4EAIStance@@@@QAEAAW4EAIStance@@H@Z
// FUNCTION: SHH 0x1088f3a0 ??$XML_Element@UTAIXMLAttributeSetStanceList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTAIXMLAttributeSetStanceList@@11@Z
template void TXMLPropertyTextStreamWriter::XML_Element<TAIXMLAttributeSetStanceList>(TXMLPropertyFormatter&, char const*, TAIXMLAttributeSetStanceList&, char const*, char const*);
// FUNCTION: SHH 0x1088f670 ??$XML_Element@UTEventConfidenceEffectList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTEventConfidenceEffectList@@11@Z // Needs a recovered template body, its full element type or a retail caller to emit it.
template void TXMLPropertyTextStreamWriter::XML_Element<TEventConfidenceEffectList>(TXMLPropertyFormatter&, char const*, TEventConfidenceEffectList&, char const*, char const*);
// FUNCTION: SHH 0x1088f910 ??$XML_Element@UTMovementControllerEntryList@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTMovementControllerEntryList@@11@Z // Needs a recovered template body, its full element type or a retail caller to emit it.
template void TXMLPropertyTextStreamWriter::XML_Element<TMovementControllerEntryList>(TXMLPropertyFormatter&, char const*, TMovementControllerEntryList&, char const*, char const*);
// FUNCTION: SHH 0x1088fbb0 ??$XML_ChildValue@I@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAI@Z // Needs a recovered template body, its full element type or a retail caller to emit it.
template void TXMLPropertyTextStreamWriter::XML_ChildValue<unsigned int>(TXMLPropertyFormatter&, char const*, unsigned int&);
// FUNCTION: SHH 0x1088fec0 ?At@?$TArray@UTCBoneAnimTarget@@@@QAEAAUTCBoneAnimTarget@@H@Z
template TCBoneAnimTarget& TArray<TCBoneAnimTarget>::At(int);
// FUNCTION: SHH 0x1088ffb0 ?Erase@?$TArray@UTCBoneAnimTarget@@@@QAEXPAUTCBoneAnimTarget@@0@Z
template void TArray<TCBoneAnimTarget>::Erase(TCBoneAnimTarget*, TCBoneAnimTarget*);
// FUNCTION: SHH 0x108900d0 ??4TCBoneAnimTarget@@QAEAAU0@ABU0@@Z // Needs the animation lane's TCBoneAnimTarget declaration and special members.
// FUNCTION: SHH 0x108901d0 ?Expand@?$TArray@UTCBoneAnimTarget@@@@AAEXH@Z
template void TArray<TCBoneAnimTarget>::Expand(int);
// FUNCTION: SHH 0x10890ac0 ??1TAIXMLAttributeSetStanceData@@QAE@XZ // Needs its owning class layout and the retail constructor, destructor or assignment expansion.
// FUNCTION: SHH 0x10890cd0 ??$UninitializedCopy@PAU?$TArray@PAUTAIStateBase@@@@PAU1@@opt@@YAXPAU?$TArray@PAUTAIStateBase@@@@00@Z // Needs a recovered template body, its full element type or a retail caller to emit it.
// FUNCTION: SHH 0x108911f0 ??$SerializeValue@I@TXMLPropNodeLink@@QAEXABI@Z
// FUNCTION: SHH 0x10891460 ?SetAllocLength@?$TArray@UTCBoneAnimTarget@@@@QAEXH@Z
template void TArray<TCBoneAnimTarget>::SetAllocLength(int);
// FUNCTION: SHH 0x10891780 ??$UninitializedCopy@PAUTAIEventDef@@PAU1@@opt@@YAXPAUTAIEventDef@@00@Z // Needs a recovered template body, its full element type or a retail caller to emit it.
// FUNCTION: SHH 0x108919d0 ??_GTCBoneAnimTarget@@QAEPAXI@Z // Needs the animation lane's TCBoneAnimTarget declaration and special members.
// FUNCTION: SHH 0x108923d0 ??$Move@PAU?$TArray@PAUTAIStateBase@@@@PAU1@@opt@@YAXPAU?$TArray@PAUTAIStateBase@@@@00@Z // Needs a recovered template body, its full element type or a retail caller to emit it.
// FUNCTION: SHH 0x10892ca0 ??0?$TArray@W4EAIStance@@@@QAE@ABU0@@Z // Needs a recovered template body, its full element type or a retail caller to emit it.
// FUNCTION: SHH 0x10892d70 ??0?$TArray@W4EAISensorType@@@@QAE@ABU0@@Z // Needs a recovered template body, its full element type or a retail caller to emit it.
// FUNCTION: SHH 0x108933d0 ?Allocate@?$TArray@UTCBoneAnimTarget@@@@CAPAUTCBoneAnimTarget@@H@Z
template TCBoneAnimTarget* TArray<TCBoneAnimTarget>::Allocate(int);
// FUNCTION: SHH 0x10893420 ??$UninitializedCopy@PAUTCBoneAnimTarget@@PAU1@@opt@@YAXPAUTCBoneAnimTarget@@00@Z
template void opt::UninitializedCopy<TCBoneAnimTarget*, TCBoneAnimTarget*>(TCBoneAnimTarget*, TCBoneAnimTarget*, TCBoneAnimTarget*);
// FUNCTION: SHH 0x108934e0 ??$Move@PAUTCBoneAnimTarget@@PAU1@@opt@@YAXPAUTCBoneAnimTarget@@00@Z
template void opt::Move<TCBoneAnimTarget*, TCBoneAnimTarget*>(TCBoneAnimTarget*, TCBoneAnimTarget*, TCBoneAnimTarget*);
// FUNCTION: SHH 0x10893b20 ??$UninitializedCopy@PAUTAIXMLAttributeSetStanceData@@PAU1@@opt@@YAXPAUTAIXMLAttributeSetStanceData@@00@Z // Needs a recovered template body, its full element type or a retail caller to emit it.
// FUNCTION: SHH 0x10893cd0 ??$UninitializedCopy@PAUTAIDB_AttributeSetRecord@@PAU1@@opt@@YAXPAUTAIDB_AttributeSetRecord@@00@Z // Needs the retail record serializer or its remaining special-member expansion.
// FUNCTION: SHH 0x10893da0 ??$MoveOpt@PAUTAIEventDef@@PAU1@@detail@opt@@YAXPAUTAIEventDef@@00U?$IsPODTag@$0A@@01@@Z // Needs a recovered template body, its full element type or a retail caller to emit it.
// FUNCTION: SHH 0x10894090 ??$MoveOpt@PAUTAIXMLAttributeSetStanceData@@PAU1@@detail@opt@@YAXPAUTAIXMLAttributeSetStanceData@@00U?$IsPODTag@$0A@@01@@Z // Needs a recovered template body, its full element type or a retail caller to emit it.
// FUNCTION: SHH 0x108941a0 ??$MoveOpt@PAUTAIDB_AttributeSetRecord@@PAU1@@detail@opt@@YAXPAUTAIDB_AttributeSetRecord@@00U?$IsPODTag@$0A@@01@@Z // Needs the retail record serializer or its remaining special-member expansion.
