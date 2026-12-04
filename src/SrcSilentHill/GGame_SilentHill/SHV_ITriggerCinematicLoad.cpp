#include "SHV_ITriggerCinematicLoad.h"
#include "InstanceManager.h"
#include "../../SrcCore/GCore/ICinematicLoader.h"
INSTANCE_IMPLEMENT(ITriggerCinematicLoad, IEntity) // FUNCTION: SHH 0x10ee1ff0 // FUNCTION: SHH 0x10ee2000 // FUNCTION: SHH 0x10ee2010 // FUNCTION: SHH 0x10ee2020 // FUNCTION: SHH 0x10ee2030


ITriggerCinematicLoad::ITriggerCinematicLoad() : m_pTriggerCinematic(0) // FUNCTION: SHH 0x10ee2070
{

}

bool ITriggerCinematicLoad::Init() // STUB: SHH 0x10ee20b0
{
	// Pending the complete IStreamedCinematicManager type.
	return false;








}

void ITriggerCinematicLoad::Prop_Serialize() // STUB: SHH 0x10ee2130
{
	// Pending the IStreamedCinematicManager instance property.



}

void ITriggerCinematicLoad::Trigger() // STUB: SHH 0x10ee2180
{
	// Pending the IStreamedCinematicManager loader index.






}

void ITriggerCinematicLoad::LoadCinematicAtIndex(int index) // FUNCTION: SHH 0x10ee21e0
{
	if (index && GetCinematicLoader())
		GetCinematicLoader()->LoadNext(index, true);


}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10ee23b0 ??_EITriggerCinematicLoad@@UAEPAXI@Z
// FUNCTION: SHH 0x10ee2800 ??_E?$TScriptDefTemplate@UITriggerCinematicLoad@@@@UAEPAXI@Z
// STUB: SHH 0x10ee23f0 // Pending the complete IStreamedCinematicManager type.
// FUNCTION: SHH 0x10ee24b0
// FUNCTION: SHH 0x10ee2630
// FUNCTION: SHH 0x10ee2660
