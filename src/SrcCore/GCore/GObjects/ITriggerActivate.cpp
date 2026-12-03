#include "ITriggerActivate.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "ICharacter.h"
#include "IPickup.h"
#include "GO.h"

// macro expansion (lines 28-28): ITriggerActivate::GetClassScriptDef, ITriggerActivate::GetScriptDef, ITriggerActivate::GetScriptSize, ITriggerActivate::GetScriptName, ITriggerActivate::GetSingleton
INSTANCE_IMPLEMENT(ITriggerActivate, ITriggerBound) // FUNCTION: SHH 0x104ee110 // FUNCTION: SHH 0x104ee120 // FUNCTION: SHH 0x104ee130 // FUNCTION: SHH 0x104ee140 // FUNCTION: SHH 0x104ee150

ITriggerActivate::ITriggerActivate() // STUB: SHH 0x104ee190
{
}

ITriggerActivate::~ITriggerActivate() // FUNCTION: SHH 0x104ee5a0
{
}

bool ITriggerActivate::Init() // STUB: SHH 0x104ee840
{
	return false;
}

bool ITriggerActivate::GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin) // STUB: SHH 0x104ee730 // 2 bytes of jump layout differ from retail (the || form)
{
	if (IObject::GetDebugWatchInfo(dList, mode, worldOrigin) || !mode)
		return true;
	return false;
}

void ITriggerActivate::Prop_Serialize() // STUB: SHH 0x104ef4a0
{
}

void ITriggerActivate::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // STUB: SHH 0x104eec90
{
}

void ITriggerActivate::Tick(const TGTickParams& params) // STUB: SHH 0x104f13b0
{
}

void ITriggerActivate::Start(ICharacter* pCharacter) // STUB: SHH 0x104f0d30
{
}

bool ITriggerActivate::CanApplyTo(ICharacter* pCharacter) // STUB: SHH 0x104f0b60
{
	return false;
}

void ITriggerActivate::Ghost() // FUNCTION: SHH 0x104efbc0
{
	if (m_waitTime > 0.0)
		m_bGhostAfterTrigger = true;
	else
		IObject::Ghost();
}

void ITriggerActivate::Completed() // STUB: SHH 0x104f1ab0
{
}

void ITriggerActivate::Event_Touch(const TEventParams_Touch& params) // STUB: SHH 0x104f1010
{
}

void ITriggerActivate::Event_UnTouch(const TEventParams_UnTouch& params) // STUB: SHH 0x104f12b0
{
}

scripting::TSequence* ITriggerActivate::GetSequence(ICharacter* pCharacter) // STUB: SHH 0x104f17f0
{
	return 0;
}

void ITriggerActivate::GetAsTarget(TGTargetProspect& aProspect, const IObject* pTriggerer, const TGTargeterTransform& aTransform) const // STUB: SHH 0x104f1520
{
}

bool ITriggerActivate::ValidTouch(IObject* pRequiredMatch) // STUB: SHH 0x104f02e0
{
	return false;
}

bool ITriggerActivate::ItemReady(ICharacter* pCharacter) // STUB: SHH 0x104f0c50
{
	return false;
}

bool ITriggerActivate::FadeHeldItem(ICharacter* pCharacter) // STUB: SHH 0x104f0be0
{
	return false;
}

IPickup* ITriggerActivate::RequireTakeOut(ICharacter* pCharacter) // STUB: SHH 0x104f0cb0
{
	return 0;
}

void ITriggerActivate::Mtx_SetWorld(const TMatrix4& input, bool bUpdateRigidBodies) // STUB: SHH 0x104eeb90
{
}

TString ITriggerActivate::GetSequenceName() // STUB: SHH 0x104f1670
{
	return TString();
}

void ITriggerActivate::RestoreItem(IPickup* pPickup) // FUNCTION: SHH 0x104f02b0
{
	m_restoreItemID = pPickup->GetID();
}

void ITriggerActivate::SetMeshToTriggerMat(const TMatrix4& input) // FUNCTION: SHH 0x104ee7e0
{
	m_meshToTriggerMat = input;
}

bool ITriggerActivate::Mesh_Get(TGMMeshSpec*& spec, TGMMesh*& mesh) // STUB: SHH 0x104ee810 // blocked: TGMAnimMesh has no definition on main
{
	return false;
}

void ITriggerActivate::SerializeProperties(TArchive& aArchive) // FUNCTION: SHH 0x104eec50
{
	controller.Serialize();
	controllerDeactivate.Serialize();
	IObject::SerializeProperties(aArchive);
}

void ITriggerActivate::GatherSequences(TSequenceUsageTracker* pSequences) // STUB: SHH 0x104f1870
{
}

void ITriggerActivate::Trigger() // STUB: SHH 0x104ef2b0
{
}

void ITriggerActivate::Event_Delete() // STUB: SHH 0x104ee770
{
}

bool ITriggerActivate::SerializeSaveGame(TArchive& aArchive) // STUB: SHH 0x104f1cd0
{
	return false;
}

bool ITriggerActivate::ShouldObjectRespondToTrigger() // STUB: SHH 0x104ef1e0
{
	return false;
}

void ITriggerActivate::RenderSetup(const TGTickParams& params) // STUB: SHH 0x104eeae0
{
}

const char* ITriggerActivate::GetIconName() // FUNCTION: SHH 0x104f1d90
{
	return "TriggerActivate";
}

void ITriggerActivate::Execute(ICharacter* pCharacter) // STUB: SHH 0x104f1950
{
}

IPickup* ITriggerActivate::ItemToEquip(ICharacter* pCharacter) // STUB: SHH 0x104f0070
{
	return 0;
}

bool ITriggerActivate::EquipItem(ICharacter* pCharacter) // STUB: SHH 0x104f0210
{
	return false;
}

bool ITriggerActivate::SatisfyInventoryRequirements(ICharacter* pCharacter) // STUB: SHH 0x104efc00
{
	return false;
}

void ITriggerActivate::SlideCharacter(float deltaTime) // STUB: SHH 0x104f0390
{
}

// FUNCTION: SHH 0x104f2f20 ??_EITriggerActivate@@UAEPAXI@Z

// FUNCTION: SHH 0x104f2ff0 ?CreateInstance@?$TScriptDefTemplate@UITriggerActivate@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x104f3170 ?GetTypeInfo@?$TScriptDefTemplate@UITriggerActivate@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104f31a0 ?CreateDefaultInstance@?$TScriptDefTemplate@UITriggerActivate@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x104f3340 ??_G?$TScriptDefTemplate@UITriggerActivate@@@@UAEPAXI@Z
