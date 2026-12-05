#include "ISectorInfo.h"
#include "InstanceManager.h"
#include "ICharacter.h"
#include "GO.h"
#include "TInstRenderData.h"

// GLOBAL: SHH 0x118e4290
const char* pSoundDesc[] =
{
	"ROOM_ENVIRONMENT_GENERIC",
	"ROOM_ENVIRONMENT_PADDEDCELL",
	"ROOM_ENVIRONMENT_ROOM",
	"ROOM_ENVIRONMENT_BATHROOM",
	"ROOM_ENVIRONMENT_LIVINGROOM",
	"ROOM_ENVIRONMENT_STONEROOM",
	"ROOM_ENVIRONMENT_AUDITORIUM",
	"ROOM_ENVIRONMENT_CONCERTHALL",
	"ROOM_ENVIRONMENT_CAVE",
	"ROOM_ENVIRONMENT_ARENA",
	"ROOM_ENVIRONMENT_HANGAR",
	"ROOM_ENVIRONMENT_CARPETEDHALLWAY",
	"ROOM_ENVIRONMENT_HALLWAY",
	"ROOM_ENVIRONMENT_STONECORRIDOR",
	"ROOM_ENVIRONMENT_ALLEY",
	"ROOM_ENVIRONMENT_FOREST",
	"ROOM_ENVIRONMENT_CITY",
	"ROOM_ENVIRONMENT_MOUNTAINS",
	"ROOM_ENVIRONMENT_QUARRY",
	"ROOM_ENVIRONMENT_PLAIN",
	"ROOM_ENVIRONMENT_PARKINGLOT",
	"ROOM_ENVIRONMENT_SEWERPIPE",
	"ROOM_ENVIRONMENT_UNDERWATER",
	"ROOM_ENVIRONMENT_DRUGGED",
	"ROOM_ENVIRONMENT_DIZZY",
	"ROOM_ENVIRONMENT_PSYCHOTIC",
	0
};



























TWaterProcess::TWaterProcess() : pWaterSurface(0), pSafeExit(0), pNPCTeleport(0), m_destroyNPCs(false) // FUNCTION: SHH 0x1037e660
{
}
void TWaterProcess::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1037e700
{
	pScriptDef->Prop_AddInstPtr("Water surface", pWaterSurface, 0)->SetHelpText("This should be a brush, and if it is a water brush it will receive splash events");
	pScriptDef->Prop_AddInstPtr("NPC teleport", pNPCTeleport, 0);
	pScriptDef->Prop_AddBool("Destroys npcs?", m_destroyNPCs, 0);
}void TWaterProcess::SlayEd_QueryDrawInfo(IObject* pObject, TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x1037e780
{
	if (pSafeExit)
		dList.Add(new TInstRenderDataLink(pObject, pSafeExit, TRGB(1.0f, 0.0f, 1.0f), true, 1.0f, false));
	if (pWaterSurface)
		dList.Add(new TInstRenderDataLink(pObject, pWaterSurface, TRGB(0.0f, 0.0f, 1.0f), true, 1.0f, false));
	if (pNPCTeleport)
		dList.Add(new TInstRenderDataLink(pObject, pNPCTeleport, TRGB(0.0f, 1.0f, 0.0f), true, 1.0f, false));
}




void TWaterProcess::ProcessEntry(IObject* pObject, int indexSector, const ISectorInfo* pOldSector) // FUNCTION: SHH 0x1037eba0
{
	ICharacter* pCharacter = rtti_cast<ICharacter>(pObject);
	if (!pCharacter)
		return;

	if (pObject == TGO::GetPlayer())
		return;





	if (m_destroyNPCs || pNPCTeleport.GetPtr())
	{
		TDelayedAction activity;
		activity.m_id = pCharacter->id;
		activity.m_timeRemaining = 0.5f;
		m_dAction.Add(activity);
	}




}

void TWaterProcess::ProcessExit(IObject* pObject, const ISectorInfo* pNewSector) // FUNCTION: SHH 0x1037ec20
{
}

void TWaterProcess::ProcessFootstep(IObject* pObject, int indexSector) // FUNCTION: SHH 0x1037ec30
{
}void TWaterProcess::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1037ec40
{
	for (int i = m_dAction.Length() - 1; i >= 0; --i)
	{
		m_dAction[i].m_timeRemaining -= params.elapsed;
		if (m_dAction[i].m_timeRemaining <= 0.0)
		{
			ICharacter* pChar = (ICharacter*)TGO::GetObject(m_dAction[i].m_id, false);
			if (!pChar)
			{
			}
			else if (m_destroyNPCs)
			{
				TGO::Object_Destroy(pChar, 0, TGDamage(), false);
			}
			else if (pNPCTeleport)
			{
				pChar->SetVelocity(TVector(0.0f, 0.0f, 0.0f));
				pChar->Teleport(pNPCTeleport->Mtx_GetWorld(), true, false, true, false, true, true);
			}
			m_dAction.Remove(i);
		}
	}
}






INSTANCE_IMPLEMENT(ISectorInfo, IEntity) // FUNCTION: SHH 0x1037ee00 // FUNCTION: SHH 0x1037ee10 // FUNCTION: SHH 0x1037ee20 // FUNCTION: SHH 0x1037ee30 // FUNCTION: SHH 0x1037ee40


ISectorInfo::ISectorInfo() // FUNCTION: SHH 0x1037ee80
{
	m_bUseAutomaticSectorAssignment = true;
	descOfSector = "Automatic";
	unk15D = true;
	descOfSkybox = "Main";

	scrollSpeedU = 3.0f;
	scrollSpeedV = 3.0f;
	disableFog = false;
	sound_typeRoom = 0;
	sound_effectFactor = 0.0f;

	indexSector = -1;
	indexStreamGroup = -1;
	m_triggerOnceOnly = false;
	m_alreadyTriggered = false;
	m_EnableBloom = false;
	Sleep_Allow(false);
}

ISectorInfo::~ISectorInfo() // FUNCTION: SHH 0x1037eff0
{
}
bool ISectorInfo::Init() // FUNCTION: SHH 0x1037f070
{
	m_sleepData.inSector = static_cast<short>(indexSector);
	return Parent::Init();
}
void ISectorInfo::Trigger() // FUNCTION: SHH 0x1037f0a0
{
	Parent::Trigger();
}void ISectorInfo::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x1037f0c0
{
	dList.Add(new TInstRenderDataSprite("SectorInfo", 32.0f));
	dList.Add(new TInstRenderDataLink(this, m_tieToStreamGroup, TRGB(0.5f, 1.0f, 1.0f), true, 1.0f, false));
}




bool ISectorInfo::QueryReactionClassify(TArray<TString>& dList) const // FUNCTION: SHH 0x1037f2e0
{
	dList.Add(TEnvironmentalAttackProperty::GetEnvAttackTypeName(m_aEnvAttack.m_nType));
	return true;
}






void ISectorInfo::Prop_Serialize() // FUNCTION: SHH 0x1037f350
{
	Parent::Prop_Serialize();

	GetClassScriptDef()->Prop_AddBool("Use auto sector assignment?", m_bUseAutomaticSectorAssignment, 2);
	GetClassScriptDef()->Prop_AddStr("Assign to sector", descOfSector, 2);

	TProperty* pProp = GetClassScriptDef()->Prop_AddFltrGrpBegin_("Auto assign sector", m_bUseAutomaticSectorAssignment, 0, __FILE__, __LINE__);
	if (pProp)
	{
		pProp->SetHelpText("If \"Yes\" then SlayEd assigns this ISectorInfo to a sector based on the placement (location) of this entity within a sector bound.");
		GetClassScriptDef()->Prop_AddFltrGrp_Label("No");
		GetClassScriptDef()->Prop_AddComp("Attach to sector", descOfSector, 0, esctSector)->SetHelpText("When automatic sector assignment is disabled, the game assigns this ISectorInfo to named sector.");
		GetClassScriptDef()->Prop_AddFltrGrp_Label("Yes");
		GetClassScriptDef()->Prop_AddFltrGrp_End();
	}

	GetClassScriptDef()->Prop_AddStr("Use Skybox", descOfSkybox, 0);
	GetClassScriptDef()->Prop_AddFlt("Scroll U", scrollSpeedU, 0, -10000.0f, 10000.0f);
	GetClassScriptDef()->Prop_AddFlt("Scroll V", scrollSpeedV, 0, -10000.0f, 10000.0f);
	m_aEnvAttack.Prop_Serialize(GetClassScriptDef());
	GetClassScriptDef()->Prop_AddInstPtrList("Trigger when player enters", m_dTriggerWhenPlayerEnters, 256, 0);
	GetClassScriptDef()->Prop_AddBool("Trigger once only?", m_triggerOnceOnly, 0)->SetHelpText("This applies to the trigger list (the previous property)");
	GetClassScriptDef()->Prop_AddDrp("Sound Room Type", sound_typeRoom, 0, pSoundDesc, 26);
	GetClassScriptDef()->Prop_AddFlt("Sound Effect Factor", sound_effectFactor, 0, 0.0f, 1.0f);
	GetClassScriptDef()->Prop_AddInt("__indexSector", indexSector, 2, INT_MIN, INT_MAX);
	GetClassScriptDef()->Prop_AddInt("__indexStreamBucket", indexStreamGroup, 2, INT_MIN, INT_MAX);
	GetClassScriptDef()->Prop_AddBool("Enable Bloom?", m_EnableBloom, 0);
}







void ISectorInfo::Event_ObjectEntered(IObject* pObject, const ISectorInfo* pOldSectorOfObject) // FUNCTION: SHH 0x1037f6a0
{
	if (TGO::GetPlayer() == pObject)
	{
		// R36: The shipped once-only flag permits repeat triggers.
		if (!m_alreadyTriggered || m_triggerOnceOnly)
		{
			for (int i = 0; i < m_dTriggerWhenPlayerEnters.Length(); ++i)
			{
				SendTrigger(m_dTriggerWhenPlayerEnters[i], false);
			}



			m_alreadyTriggered = true;
		}
	}

	if (m_aEnvAttack.m_nType > 0)
	{
		TGO::EnvironmentalAttack(pObject, this, TEnvironmentalAttackProperty::GetEnvAttackTypeName(m_aEnvAttack.m_nType),
			Mtx_GetPosition(), 0, 0.0f, true, 0);
	}


}



// FUNCTION: SHH 0x1037fd10 ??_GISectorInfo@@UAEPAXI@Z




// FUNCTION: SHH 0x10380800 ?CreateInstance@?$TScriptDefTemplate@UISectorInfo@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10380980 ?GetTypeInfo@?$TScriptDefTemplate@UISectorInfo@@@@UAE?AUTTypeInfoPrim@@XZ

template IInstance* TScriptDefTemplate<ISectorInfo>::CreateInstance();
template TTypeInfoPrim TScriptDefTemplate<ISectorInfo>::GetTypeInfo();
// FUNCTION: SHH 0x1037fd50 ??0?$TArray@UTDelayedAction@TWaterProcess@@@@QAE@XZ
template TArray<TWaterProcess::TDelayedAction>::TArray();
// FUNCTION: SHH 0x1037fdd0 ?OnHeapSwitch@?$TArray@UTDelayedAction@TWaterProcess@@@@UAEXXZ
template void TArray<TWaterProcess::TDelayedAction>::OnHeapSwitch();
// FUNCTION: SHH 0x1037fe10 ?OnHeapReset@?$TArray@UTDelayedAction@TWaterProcess@@@@UAEXXZ
template void TArray<TWaterProcess::TDelayedAction>::OnHeapReset();
// FUNCTION: SHH 0x1037fef0 ?Add@?$TArray@UTDelayedAction@TWaterProcess@@@@QAEHABUTDelayedAction@TWaterProcess@@@Z
template int TArray<TWaterProcess::TDelayedAction>::Add(TWaterProcess::TDelayedAction const&);
// FUNCTION: SHH 0x10380050 ?Remove@?$TArray@UTDelayedAction@TWaterProcess@@@@QAE_NH@Z
template bool TArray<TWaterProcess::TDelayedAction>::Remove(int);
// FUNCTION: SHH 0x10380100 ??1?$TArray@UTDelayedAction@TWaterProcess@@@@UAE@XZ
template TArray<TWaterProcess::TDelayedAction>::~TArray();
// FUNCTION: SHH 0x10380210 ?At@?$TArray@UTDelayedAction@TWaterProcess@@@@QAEAAUTDelayedAction@TWaterProcess@@H@Z
template TWaterProcess::TDelayedAction& TArray<TWaterProcess::TDelayedAction>::At(int);
// FUNCTION: SHH 0x10380300 ?Erase@?$TArray@UTDelayedAction@TWaterProcess@@@@QAEXPAUTDelayedAction@TWaterProcess@@0@Z
template void TArray<TWaterProcess::TDelayedAction>::Erase(TWaterProcess::TDelayedAction*, TWaterProcess::TDelayedAction*);
// FUNCTION: SHH 0x10380400 ?Expand@?$TArray@UTDelayedAction@TWaterProcess@@@@AAEXH@Z
template void TArray<TWaterProcess::TDelayedAction>::Expand(int);
// FUNCTION: SHH 0x103804a0 ?MoveToNewBuffer@?$TArray@UTDelayedAction@TWaterProcess@@@@AAEXXZ
template void TArray<TWaterProcess::TDelayedAction>::MoveToNewBuffer();
// FUNCTION: SHH 0x10380580 ?SetAllocLength@?$TArray@UTDelayedAction@TWaterProcess@@@@QAEXH@Z
template void TArray<TWaterProcess::TDelayedAction>::SetAllocLength(int);
// FUNCTION: SHH 0x103807b0 ?Allocate@?$TArray@UTDelayedAction@TWaterProcess@@@@CAPAUTDelayedAction@TWaterProcess@@H@Z
template TWaterProcess::TDelayedAction* TArray<TWaterProcess::TDelayedAction>::Allocate(int);
// FUNCTION: SHH 0x103800c0 ??_G?$TArray@UTDelayedAction@TWaterProcess@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103809b0 ?CreateDefaultInstance@?$TScriptDefTemplate@UISectorInfo@@@@MAEPAUIInstance@@XZ // The harvested instance needs byte verification.
template IInstance* TScriptDefTemplate<ISectorInfo>::CreateDefaultInstance();
// FUNCTION: SHH 0x10380b50 ??_G?$TScriptDefTemplate@UISectorInfo@@@@UAEPAXI@Z
