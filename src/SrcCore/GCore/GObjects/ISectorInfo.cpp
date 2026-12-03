#include "ISectorInfo.h"
#include "InstanceManager.h"
#include "ICharacter.h"
#include "GO.h"





























































TWaterProcess::TWaterProcess() : pWaterSurface(0), pSafeExit(0), pNPCTeleport(0), m_destroyNPCs(false) // FUNCTION: SHH 0x1037e660
{
}
void TWaterProcess::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1037e700
{
	pScriptDef->Prop_AddInstPtr("Water surface", pWaterSurface, 0)->SetHelpText("This should be a brush, and if it is a water brush it will receive splash events");
	pScriptDef->Prop_AddInstPtr("NPC teleport", pNPCTeleport, 0);
	pScriptDef->Prop_AddBool("Destroys npcs?", m_destroyNPCs, 0);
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
}









bool ISectorInfo::QueryReactionClassify(TArray<TString>& dList) const // FUNCTION: SHH 0x1037f2e0
{
	dList.Add(TEnvironmentalAttackProperty::GetEnvAttackTypeName(m_aEnvAttack.m_nType));
	return true;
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
