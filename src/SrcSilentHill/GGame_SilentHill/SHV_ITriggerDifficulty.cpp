#include "SHV_ITriggerDifficulty.h"
#include "InstanceManager.h"






INSTANCE_IMPLEMENT(ITriggerDifficulty, ITrigger) // FUNCTION: SHH 0x10e38780 // FUNCTION: SHH 0x10e38790 // FUNCTION: SHH 0x10e387a0 // FUNCTION: SHH 0x10e387b0 // FUNCTION: SHH 0x10e387c0

void ITriggerDifficulty::Prop_Serialize() // STUB: SHH 0x10e38800
{
	// Pending the original property registrations and defaults.




}

bool ITriggerDifficulty::ShouldObjectRespondToTrigger() // STUB: SHH 0x10e38860
{
	// Pending the configured difficulty accessor.
	return false;



}


const char* ITriggerDifficulty::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10e38890
{
	return "TriggerBound";
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e38d90 ??_GITriggerDifficulty@@UAEPAXI@Z
// FUNCTION: SHH 0x10e38dd0 ??_G?$TScriptDefTemplate@UITriggerDifficulty@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e388f0 ?CreateInstance@?$TScriptDefTemplate@UITriggerDifficulty@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e38a70 ?GetTypeInfo@?$TScriptDefTemplate@UITriggerDifficulty@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e38aa0 ?CreateDefaultInstance@?$TScriptDefTemplate@UITriggerDifficulty@@@@MAEPAUIInstance@@XZ
