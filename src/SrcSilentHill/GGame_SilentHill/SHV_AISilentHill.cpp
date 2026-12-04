#include "SHV_AISilentHill.h"
#include "SHV_AIEnumValues.h"
#include "InstanceManager.h"




































TAISilentHill::TAISilentHill() // FUNCTION: SHH 0x10e067a0
{
	m_pBrain = &m_AIBrain;
	m_pAttributes = &m_AIAttributes;
	m_pEvents = &m_AIEvents;

	m_AIBrain.Initialize(this);
	m_AIEvents.Initialize(this);

}

bool TAISilentHill::Initialize(ICharacter* pCharacter) // FUNCTION: SHH 0x10e06890
{
	if (!TAI::Initialize(pCharacter))

		return false;


	m_pWorldState->SetWSProp(static_cast<EAIWorldStatePropKey>(WSK_BreakableDestroyed), GetHOBJECT(), WST_HObject, 0);
	m_pWorldState->SetWSProp(static_cast<EAIWorldStatePropKey>(WSK_AtRetreatPosition), GetHOBJECT(), WST_Bool, 0);

	return true;
}

void TAISilentHill::NotifyScript_NoiseHeard(const TVector& pos, int severity, float fVolume) // STUB: SHH 0x10e06900
{

	// Pending the noise-heard script payload and notification.


}




void TAISilentHill::NotifyScript_NearMiss(const TVector& pos) // STUB: SHH 0x10e06a40
{
	// Pending the near-miss script payload and notification.
}




void TAISilentHill::NotifyScript_FirstEnemySighted() // STUB: SHH 0x10e06ac0
{
	// Pending the first-enemy-sighted script notification.
}

void TAISilentHill::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10e06b40
{
	pScriptDef->Prop_AddGrp_("AI Attributes", m_AIAttributes, 0, __FILE__, __LINE__);
	pScriptDef->Prop_AddGrp_("AI Events", m_AIEvents, 0, __FILE__, __LINE__);
}


float TAISilentHill::GetSightRange() const // STUB: SHH 0x10e06b90
{
	// Pending sight-range selection by awareness state.
	return TAI::GetSightRange();



}


float TAISilentHill::GetHearingRange() const // STUB: SHH 0x10e06c30
{
	// Pending hearing-range selection by awareness state.
	return TAI::GetHearingRange();



}






void TAISilentHill::Script_Setup() // FUNCTION: SHH 0x10e06cd0
{






























}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e06e30 ??_ETAIBrainSHV@@UAEPAXI@Z
// FUNCTION: SHH 0x10e06e70
// FUNCTION: SHH 0x10e06f10
