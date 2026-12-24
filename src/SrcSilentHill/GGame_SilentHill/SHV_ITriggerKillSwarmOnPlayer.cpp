#include "XMLHeader.h"
#include "SHV_CharClassNames.h"
#include "SHV_ITriggerKillSwarmOnPlayer.h"
#include "InstanceManager.h"
#include "SHV_IAlex.h"
#include "SHV_Swarm.h"
#include "GO.h"
#include "StdRtti.h"



INSTANCE_IMPLEMENT(ITriggerKillSwarmOnPlayer, IEntity) // FUNCTION: SHH 0x10e38e20 // FUNCTION: SHH 0x10e38e30 // FUNCTION: SHH 0x10e38e40 // FUNCTION: SHH 0x10e38e50 // FUNCTION: SHH 0x10e38e60
// Kills the swarm bugs on or flying to the player, one shortly after the other. Only works while playing Alex.
void ITriggerKillSwarmOnPlayer::Trigger() // FUNCTION: SHH 0x10e38ea0
{
	Parent::Trigger();

	IAlex* pAlex = rtti_cast<IAlex>(TGO::GetPlayer());

	if (pAlex)
	{
		for (int i = 0; i < pAlex->GetSwarmAttachmentManager()->GetNumAttachmentPoints(); i++)
		{
			ICharacterSilentHill* pBug = rtti_cast<ICharacterSilentHill>(TGO::GetObject(pAlex->GetSwarmAttachmentManager()->GetBugOnClaimedAttachment(i), false));

			if (pBug)
			{
				pBug->ExecuteScript(TIDStringLiteral("ExplodeBug"), i * (TGO::Rand(0.1f) + 0.1f), 0);
			}
		}
	}
}
// Returns the name of the icon that marks the trigger in the editor.
const char* ITriggerKillSwarmOnPlayer::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10e38fc0
{
	return "TriggerBound";
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e394c0 ??_EITriggerKillSwarmOnPlayer@@UAEPAXI@Z
// FUNCTION: SHH 0x10e39500 ??_E?$TScriptDefTemplate@UITriggerKillSwarmOnPlayer@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e39040 ?CreateInstance@?$TScriptDefTemplate@UITriggerKillSwarmOnPlayer@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10e391c0 ?GetTypeInfo@?$TScriptDefTemplate@UITriggerKillSwarmOnPlayer@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10e391f0 ?CreateDefaultInstance@?$TScriptDefTemplate@UITriggerKillSwarmOnPlayer@@@@MAEPAUIInstance@@XZ
