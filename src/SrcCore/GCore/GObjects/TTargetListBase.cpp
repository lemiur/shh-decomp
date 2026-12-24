#include "TTargetListBase.h"
#include "StdDynArray.hpp"
#include <exception>


// Empties the list of targets. The selected index is left as it was.
void TTargetListBase::Reset() // FUNCTION: SHH 0x106f2010
{
	m_dTargetList.Clear();
}
// Returns the selected target, or 0 if none is selected.
IObject* TTargetListBase::GetTarget() // FUNCTION: SHH 0x106f2030
{
	if (m_nSelectedTarget != static_cast<unsigned int>(-1))
		return m_dTargetList[m_nSelectedTarget];
	return 0;
}



// Does nothing; the list of nearby characters is never filled.
void TTargetListOfNeabyCharacters::UpdateList() // FUNCTION: SHH 0x106f2070
{

}
// Does nothing; no nearby character is ever selected.
void TTargetListOfNeabyCharacters::SelectBestTarget() // FUNCTION: SHH 0x106f2080
{

}



// Does nothing; the list of cinematic focus objects is never filled.
void TTargetListOfCinematicFocusObjects::UpdateList() // FUNCTION: SHH 0x106f2090
{

}
// Does nothing; no cinematic focus object is ever selected.
void TTargetListOfCinematicFocusObjects::SelectBestTarget() // FUNCTION: SHH 0x106f20a0
{

}
