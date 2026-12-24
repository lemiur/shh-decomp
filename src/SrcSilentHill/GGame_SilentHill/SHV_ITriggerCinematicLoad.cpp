#include "SHV_ITriggerCinematicLoad.h"
#include "InstanceManager.h"
#include "../../SrcCore/GCore/ICinematicLoader.h"
INSTANCE_IMPLEMENT(ITriggerCinematicLoad, IEntity) // FUNCTION: SHH 0x10ee1ff0 // FUNCTION: SHH 0x10ee2000 // FUNCTION: SHH 0x10ee2010 // FUNCTION: SHH 0x10ee2020 // FUNCTION: SHH 0x10ee2030
#include "IStreamedCinematicManager.h"
#include "StdDynArray.hpp"
ITriggerCinematicLoad::ITriggerCinematicLoad() : m_pTriggerCinematic(0) // FUNCTION: SHH 0x10ee2070
{

}
// Fails if no cinematic is linked, or if the linked one has no place in the loading order.
bool ITriggerCinematicLoad::Init() // FUNCTION: SHH 0x10ee20b0
{
	if (!Parent::Init())
		return false;

	if (!m_pTriggerCinematic)
		return false;

	if (m_pTriggerCinematic->GetCinematicOrder() <= 0)
		return false;

	return true;
}
// Exposes the streamed cinematic to load.
void ITriggerCinematicLoad::Prop_Serialize() // FUNCTION: SHH 0x10ee2130
{
	Parent::Prop_Serialize();

	TProperty* pProp = GetClassScriptDef()->Prop_AddInstPtr("Cinematic", m_pTriggerCinematic, 0);
	pProp->SetHelpText("Attach to a streamed IStreamedCinematicManager (w/ 'CinematicOrder' != 0).  When this ITriggerCinematicLoad is triggered, the attached cinematic will be loaded asynchronously and made ready to play.");
}
// Loads the linked cinematic ahead of time, in the background if possible. Ignores the first in the order.
void ITriggerCinematicLoad::Trigger() // FUNCTION: SHH 0x10ee2180
{
	Parent::Trigger();

	if (m_pTriggerCinematic)
	{
		int cinematicOrder = m_pTriggerCinematic->GetCinematicOrder();
		LoadCinematicAtIndex(cinematicOrder - 1);
	}
}
// Loads the cinematic at this place in the loading order. Index 0, the first one, is ignored.
void ITriggerCinematicLoad::LoadCinematicAtIndex(int index) // FUNCTION: SHH 0x10ee21e0
{
	if (index && GetCinematicLoader())
		GetCinematicLoader()->LoadNext(index, true);


}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10ee23b0 ??_EITriggerCinematicLoad@@UAEPAXI@Z
// FUNCTION: SHH 0x10ee2800 ??_E?$TScriptDefTemplate@UITriggerCinematicLoad@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ee23f0
// FUNCTION: SHH 0x10ee24b0
// FUNCTION: SHH 0x10ee2630
// FUNCTION: SHH 0x10ee2660
