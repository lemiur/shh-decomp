#include "AIWeaponMgr.h"
#include "AITools.h"
#include "StdAssert.h"





































TAIWeaponMgr::TAIWeaponMgr() // FUNCTION: SHH 0x10618ea0
{
	m_pAI = 0;
}

TAIWeaponMgr::~TAIWeaponMgr() // FUNCTION: SHH 0x10618ec0
{

}









bool TAIWeaponMgr::Initialize(TAI* pAI) // FUNCTION: SHH 0x10618ed0
{
	if (!pAI)
	{
		ASSERTMSG(0, "TAIWeaponMgr::Initialize(): Invalid AI pointer.");
		return false;
	}

	m_pAI = pAI;

	return true;
}









void TAIWeaponMgr::Update() // FUNCTION: SHH 0x10618f80
{
	float fElapsed = TAITools::GetElapsedTime(); // R36: The original reads the clock even though this build only refreshes weapon status.

	UpdateArmAndLoadStatus(m_pAI);



}










void TAIWeaponMgr::UpdateArmAndLoadStatus(TAI* pAI) // STUB: SHH 0x10618fb0
{
	// Requires the weapon and world-state predicates.




























}
