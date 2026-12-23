#include "EnvAttackTypes.h"
#include "../TGCoreInterface.h"
#include "InstanceManager.h"

// Returns the name of an environmental attack type, or null if the number is out of range.
const char* TEnvironmentalAttackProperty::GetEnvAttackTypeName(unsigned int nType) // FUNCTION: SHH 0x1030ed20
{
	unsigned int nTypeCount = TGCoreInterface::GetGCoreInterface()->GetEnvAttackCount();
	if (nType >= nTypeCount)
		return 0;

	return TGCoreInterface::GetGCoreInterface()->GetEnvAttackNames()[nType];
}
// Exposes the attack type to the editor as a list of the game's environmental attacks.
void TEnvironmentalAttackProperty::Prop_Serialize(TScriptDef* pDef) // FUNCTION: SHH 0x1030ed70
{
	pDef->Prop_AddDrp("Attack Type", m_nType, 0, TGCoreInterface::GetGCoreInterface()->GetEnvAttackNames(), 7);
}
