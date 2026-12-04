#include "SHV_ISepulcher.h"
#include "SHV_TBossGlass.h"
#include "StdRTTI.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
#include "StdDynArray.hpp"

struct IParticleSynthEffect;
struct TRTTI;

// FUNCTION: SHH 0x10cd8d60 ??0?$TArray@U?$IInstancePtr@UIParticleSynthEffect@@@@@@QAE@XZ
template TArray<IInstancePtr<IParticleSynthEffect> >::TArray();
// FUNCTION: SHH 0x10cd8de0 ??1?$TArray@U?$IInstancePtr@UIParticleSynthEffect@@@@@@UAE@XZ
template TArray<IInstancePtr<IParticleSynthEffect> >::~TArray();
// FUNCTION: SHH 0x10cd8f10 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIParticleSynthEffect@@@@@@UAEXXZ
template void TArray<IInstancePtr<IParticleSynthEffect> >::OnHeapSwitch();
// FUNCTION: SHH 0x10cd8f50 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIParticleSynthEffect@@@@@@UAEXXZ
template void TArray<IInstancePtr<IParticleSynthEffect> >::OnHeapReset();
// FUNCTION: SHH 0x10cd91c0 ?At@?$TArray@U?$IInstancePtr@UIParticleSynthEffect@@@@@@QAEAAU?$IInstancePtr@UIParticleSynthEffect@@@@H@Z
template IInstancePtr<IParticleSynthEffect>& TArray<IInstancePtr<IParticleSynthEffect> >::At(int);
// FUNCTION: SHH 0x10cd9180 ??_G?$TArray@U?$IInstancePtr@UIParticleSynthEffect@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10cd9110 ??$rtti_cast@UTBossGlass@@@@YAPAUTBossGlass@@PAUTRTTI@@@Z
template TBossGlass* rtti_cast<TBossGlass>(TRTTI*);

bool ISepulcher::Init() // FUNCTION: SHH 0x10cd74d0
{
	if (ICharacterSilentHill::Init())
		return true;
	return false;
}

bool ISepulcher::QueueGlassAttack(scripting::TSequence* pAttack, int blend, int skip) // FUNCTION: SHH 0x10cd7a20
{
	if (m_pGlassAttack == 0)
	{
		m_pGlassAttack = pAttack;
		m_nGlassAttackBlend = blend;
		m_nGlassAttackSkip = skip;
		return true;
	}
	return false;
}

void ISepulcher::UnqueueGlassAttack() // FUNCTION: SHH 0x10cd7a70
{
	m_pGlassAttack = 0;
}

void ISepulcher::Kill() // FUNCTION: SHH 0x10cd7eb0
{
	TEventParams_Die params;

	params.m_allowDeath = true;
	params.m_pDamage = 0;
	params.m_pKilledBy = 0;
	ICharacterSilentHill::Health_Change(-10000.0f, false, 0);
	Event_Die(params);
}
