#include "TTargetListBase.h"
#include "StdDynArray.hpp"
#include <exception>



void TTargetListBase::Reset() // FUNCTION: SHH 0x106f2010
{
	m_dTargetList.Clear();
}

IObject* TTargetListBase::GetTarget() // FUNCTION: SHH 0x106f2030
{
	if (m_nSelectedTarget != static_cast<unsigned int>(-1))
		return m_dTargetList[m_nSelectedTarget];
	return 0;
}




void TTargetListOfNeabyCharacters::UpdateList() // FUNCTION: SHH 0x106f2070
{

}

void TTargetListOfNeabyCharacters::SelectBestTarget() // FUNCTION: SHH 0x106f2080
{

}




void TTargetListOfCinematicFocusObjects::UpdateList() // FUNCTION: SHH 0x106f2090
{

}

void TTargetListOfCinematicFocusObjects::SelectBestTarget() // FUNCTION: SHH 0x106f20a0
{

}
