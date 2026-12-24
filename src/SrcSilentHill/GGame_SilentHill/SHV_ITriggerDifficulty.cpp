#include "SHV_ITriggerDifficulty.h"
#include "InstanceManager.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "SHV_CharClassNames.h"



INSTANCE_IMPLEMENT(ITriggerDifficulty, ITrigger) // FUNCTION: SHH 0x10e38780 // FUNCTION: SHH 0x10e38790 // FUNCTION: SHH 0x10e387a0 // FUNCTION: SHH 0x10e387b0 // FUNCTION: SHH 0x10e387c0
// Exposes the difficulty level, Normal or Hard, on which the trigger works.
void ITriggerDifficulty::Prop_Serialize() // FUNCTION: SHH 0x10e38800
{
	Parent::Prop_Serialize();
	const char* difficultyNames[] = { "Normal", "Hard" };
	GetClassScriptDef()->Prop_AddDrp("Trigger on Difficulty", m_difficulty, 0, difficultyNames,
		sizeof(difficultyNames) / sizeof(difficultyNames[0]))
		->SetHelpText("Triggers are only sent if the difficulty is equal to this level.");
}
// Lets the trigger fire only on the chosen difficulty, and only if the base trigger rules allow it too.
bool ITriggerDifficulty::ShouldObjectRespondToTrigger() // FUNCTION: SHH 0x10e38860
{
	if (m_difficulty != static_cast<unsigned int>(IStandard->base.pIF->pDynamicParams->nDifficultyLevel))
		return false;

	return Parent::ShouldObjectRespondToTrigger();

}

// Returns the name of the icon that marks the trigger in the editor.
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
