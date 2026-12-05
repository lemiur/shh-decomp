#include "IPain.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "ICharacter.h"
#include "GO.h"
#include "../../GHavokPhysics/HavokCollisionSystem.h"
// macro expansion (lines 28-28): IPain::GetClassScriptDef, IPain::GetScriptDef, IPain::GetScriptSize, IPain::GetScriptName, IPain::GetSingleton
INSTANCE_IMPLEMENT(IPain, IEntity) // FUNCTION: SHH 0x104d4ca0 // FUNCTION: SHH 0x104d4cb0 // FUNCTION: SHH 0x104d4cc0 // FUNCTION: SHH 0x104d4cd0 // FUNCTION: SHH 0x104d4ce0

IPain::IPain() // STUB: SHH 0x104d4d20
{
}

IPain::~IPain() // FUNCTION: SHH 0x104d4f20
{
}

bool IPain::Init() // STUB: SHH 0x104d4fa0
{
	return false;
}

bool IPain::InitModifyNetworkOn() // FUNCTION: SHH 0x104d50d0
{
	return m_enabled && !Ghosted();
}

void IPain::InitInLevel() // FUNCTION: SHH 0x104d5120
{
	IObject::InitInLevel();
	if (!m_enabled)
		GetPhysics()->EnableAllCollision(false);
}

void IPain::Prop_Serialize() // STUB: SHH 0x104d5160
{
}

bool IPain::QueryReactionClassify(TArray<TString>& dList) const // FUNCTION: SHH 0x104d5530
{
	dList.Add(TEnvironmentalAttackProperty::GetEnvAttackTypeName(m_aAttackType.m_nType));
	return true;
}

void IPain::Tick(const TGTickParams& params) // STUB: SHH 0x104d55a0
{
}

void IPain::Trigger() // FUNCTION: SHH 0x104d5e80
{
	if (TGO::RunningEditor())
		return;

	if (m_AffectsTargetOnTrigger && m_pTargetOnTrigger)
	{
		SetState(true);
		TEventParams_Touch Params; // The original trigger leaves the collision-representation pointers unset.
		Params.m_pObject = m_pTargetOnTrigger;
		Params.m_handle = 0;
		Params.m_subIndex = 0;
		Params.m_otherHandle = 0;
		Params.m_otherSubIndex = 0;
		Event_Touch(Params);
	}
	else if (!m_enabled || m_triggerToggles)
		SetState(!m_enabled);
}

void IPain::UnTrigger() // FUNCTION: SHH 0x104d5f60
{
	if (TGO::RunningEditor())
		return;

	if (m_AffectsTargetOnTrigger && m_pTargetOnTrigger)
	{
		TEventParams_UnTouch Params; // The original trigger supplies only the object.
		Params.m_pObject = m_pTargetOnTrigger;
		Event_UnTouch(Params);
	}

	if (m_enabled)
		SetState(false);
}

void IPain::SetState(bool bState) // FUNCTION: SHH 0x104d5ff0
{
	m_enabled = bState;
	if (!Ghosted())
		GetPhysics()->EnableAllCollision(m_enabled);
}

void IPain::Ghost() // FUNCTION: SHH 0x104d6040
{
	IObject::Ghost();
	GetPhysics()->EnableAllCollision(false);
}

void IPain::UnGhost() // FUNCTION: SHH 0x104d6070
{
	IObject::UnGhost();
	SetState(m_enabled);
}

void IPain::Event_Delete() // FUNCTION: SHH 0x104d60a0
{
	IObject::Event_Delete();
}

void IPain::Event_Touch(const TEventParams_Touch& params) // STUB: SHH 0x104d60c0
{
}

void IPain::Event_UnTouch(const TEventParams_UnTouch& params) // FUNCTION: SHH 0x104d6300
{
	if (m_damageMode == DAMAGEMODE_INSTANTATTACK)
		return;

	for (int i = m_dDamaging.Length() - 1; i >= 0; --i)
	{
		if (m_dDamaging[i].m_object == params.m_pObject->GetID())
		{
			Object_Exit(params.m_pObject);
			m_dDamaging.Remove(i);
		}
	}
}

void IPain::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // STUB: SHH 0x104d63b0
{
}

bool IPain::Affects(IObject* pObject) // STUB: SHH 0x104d66c0 // frame: the PC locals differ (retail sub esp,0x20)
{
	for (int i = 0; i < m_dpAllowedCharacters.Length(); i++)
	{
		if (m_dpAllowedCharacters.At(i).GetPtr() == pObject)
			return false;
	}
	if (pObject == TGO::GetPlayer())
		return m_affectsPlayer;
	ICharacter* pCharacter = rtti_cast<ICharacter>(pObject);
	if (pCharacter)
		return m_affectsEnemies;
	return m_affectsEnemies;
}

float IPain::Multisample(IObject* pObject, int handle) // FUNCTION: SHH 0x104d6770
{
	// Both retail paths use full damage.
	if (!m_multisample)
		return 1.0f;
	return 1.0f;
}

// FUNCTION: SHH 0x104d6fb0 ??_EIPain@@UAEPAXI@Z

// FUNCTION: SHH 0x104d7bc0 ?CreateInstance@?$TScriptDefTemplate@UIPain@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x104d7d40 ?GetTypeInfo@?$TScriptDefTemplate@UIPain@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104d7d70 ?CreateDefaultInstance@?$TScriptDefTemplate@UIPain@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x104d7f10 ??_G?$TScriptDefTemplate@UIPain@@@@UAEPAXI@Z

// FUNCTION: SHH 0x104d6ff0 ??0?$TArray@UTTrackObject@IPain@@@@QAE@XZ
// FUNCTION: SHH 0x104d7070 ??1?$TArray@UTTrackObject@IPain@@@@UAE@XZ
// FUNCTION: SHH 0x104d7180 ?OnHeapSwitch@?$TArray@UTTrackObject@IPain@@@@UAEXXZ
// FUNCTION: SHH 0x104d71c0 ?OnHeapReset@?$TArray@UTTrackObject@IPain@@@@UAEXXZ
// FUNCTION: SHH 0x104d72a0 ?Add@?$TArray@UTTrackObject@IPain@@@@QAEHABUTTrackObject@IPain@@@Z
// FUNCTION: SHH 0x104d7420 ?Remove@?$TArray@UTTrackObject@IPain@@@@QAE_NH@Z
// FUNCTION: SHH 0x104d7550 ??_E?$TArray@UTTrackObject@IPain@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104d7590 ?At@?$TArray@UTTrackObject@IPain@@@@QAEAAUTTrackObject@IPain@@H@Z
// FUNCTION: SHH 0x104d7680 ?Erase@?$TArray@UTTrackObject@IPain@@@@QAEXPAUTTrackObject@IPain@@0@Z
// FUNCTION: SHH 0x104d7790 ?Expand@?$TArray@UTTrackObject@IPain@@@@AAEXH@Z
// FUNCTION: SHH 0x104d7830 ?MoveToNewBuffer@?$TArray@UTTrackObject@IPain@@@@AAEXXZ
// FUNCTION: SHH 0x104d7920 ?SetAllocLength@?$TArray@UTTrackObject@IPain@@@@QAEXH@Z
// FUNCTION: SHH 0x104d7b70 ?Allocate@?$TArray@UTTrackObject@IPain@@@@CAPAUTTrackObject@IPain@@H@Z

template TArray<IPain::TTrackObject>::TArray();
template TArray<IPain::TTrackObject>::~TArray();
template void TArray<IPain::TTrackObject>::OnHeapSwitch();
template void TArray<IPain::TTrackObject>::OnHeapReset();
template int TArray<IPain::TTrackObject>::Add(IPain::TTrackObject const&);
template bool TArray<IPain::TTrackObject>::Remove(int);
template IPain::TTrackObject& TArray<IPain::TTrackObject>::At(int);
template void TArray<IPain::TTrackObject>::Erase(IPain::TTrackObject*, IPain::TTrackObject*);
template void TArray<IPain::TTrackObject>::Expand(int);
template void TArray<IPain::TTrackObject>::MoveToNewBuffer();
template void TArray<IPain::TTrackObject>::SetAllocLength(int);
template IPain::TTrackObject* TArray<IPain::TTrackObject>::Allocate(int);
// FUNCTION: SHH 0x104d7490 ??$Prop_AddInstPtrList@UICharacter@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$TArray@U?$IInstancePtr@UICharacter@@@@@@FG@Z
template TProperty* TScriptDef::Prop_AddInstPtrList<ICharacter>(const char*, TArray<IInstancePtr<ICharacter> >&, short, unsigned short);
