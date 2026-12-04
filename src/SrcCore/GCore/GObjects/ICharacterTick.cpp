#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "ICharacter.h"
#include "ICharacterPhysics.h"
// FUNCTION: SHH 0x10583d80 ?At@?$TArray@U?$TArray@H@@@@QAEAAU?$TArray@H@@H@Z
// FUNCTION: SHH 0x10583e70 ?Add@?$TArray@U?$TArray@H@@@@QAEHABU?$TArray@H@@@Z
// FUNCTION: SHH 0x10584030 ?Expand@?$TArray@U?$TArray@H@@@@AAEXH@Z
// FUNCTION: SHH 0x105840d0 ?MoveToNewBuffer@?$TArray@U?$TArray@H@@@@AAEXXZ
// FUNCTION: SHH 0x10584150 ?SetAllocLength@?$TArray@U?$TArray@H@@@@QAEXH@Z
// FUNCTION: SHH 0x105842b0 ?Allocate@?$TArray@U?$TArray@H@@@@CAPAU?$TArray@H@@H@Z
// FUNCTION: SHH 0x10584300 ??$UninitializedCopy@PAU?$TArray@H@@PAU1@@opt@@YAXPAU?$TArray@H@@00@Z
// FUNCTION: SHH 0x105843c0 ?Erase@?$TArray@U?$TArray@H@@@@QAEXPAU?$TArray@H@@0@Z
// FUNCTION: SHH 0x105844e0 ??$Move@PAU?$TArray@H@@PAU1@@opt@@YAXPAU?$TArray@H@@00@Z

template TArray<int>& TArray<TArray<int> >::At(int);
template int TArray<TArray<int> >::Add(TArray<int> const&);
template void TArray<TArray<int> >::Expand(int);
template void TArray<TArray<int> >::MoveToNewBuffer();
template void TArray<TArray<int> >::SetAllocLength(int);
template TArray<int>* TArray<TArray<int> >::Allocate(int);
template void opt::UninitializedCopy<TArray<int>*, TArray<int>*>(TArray<int>*, TArray<int>*, TArray<int>*);
template void TArray<TArray<int> >::Erase(TArray<int>*, TArray<int>*);
template void opt::Move<TArray<int>*, TArray<int>*>(TArray<int>*, TArray<int>*, TArray<int>*);

// FUNCTION: SHH 0x10583c20 ?Remove@?$TArray@UTDelayedScript@@@@QAE_NH@Z
template bool TArray<TDelayedScript>::Remove(int);
// FUNCTION: SHH 0x10583c90 ?At@?$TArray@UTDelayedScript@@@@QAEAAUTDelayedScript@@H@Z
template TDelayedScript& TArray<TDelayedScript>::At(int);

bool ICharacter::CharRequiresFixedTick() // FUNCTION: SHH 0x1057f800
{
	if (m_pPhysicsControl && m_pPhysicsControl->RequiresFixedTick())
		return true;
	return false;
}

bool ICharacter::IsGrowingBoundActive() // FUNCTION: SHH 0x1057fff0
{
	return m_growingBound > -1 && m_growingBoundSet > -1;
}

bool IsQuatNotIdentity(const TQuat& q) // FUNCTION: SHH 0x1057eed0
{
	return q.x != 0.0 || q.y != 0.0 || q.z != 0.0;
}

int ICharacter::CreateGrowingBoundSet(float extraRadius, float extraHeight, int numBounds, float YOffset) // FUNCTION: SHH 0x1057ff70
{
	return CreateGrowingBoundSet(GetPrimaryBoundRadius(), GetPrimaryBoundRadius() + extraRadius,
		GetPrimaryBoundHeight(), GetPrimaryBoundHeight() + extraHeight, numBounds, YOffset);
}

void ICharacter::TickDeath(float deltaTime) // FUNCTION: SHH 0x10582970
{
	if (m_isDeathInitiated)
	{
		m_timeSinceDeathInitiated += deltaTime;
		if (m_delayDestroy != -1.0 && m_timeSinceDeathInitiated > m_delayDestroy &&
			m_timeSinceDeathInitiated - deltaTime <= m_delayDestroy)
			Event_InitiateDeathFade();
	}
}

void ICharacter::TickDelayedScripts(float deltaTime) // FUNCTION: SHH 0x10582a20
{
	for (int i = 0; i < m_dDelayedScripts.Length(); ++i)
	{
		m_dDelayedScripts[i].m_delayTime -= deltaTime;
		if (m_dDelayedScripts[i].m_delayTime <= 0.0)
		{
			ExecuteScript(m_dDelayedScripts.At(i).m_ScriptName, 0.0f, 0);
			m_dDelayedScripts.Remove(i--);
		}
	}
}






































void ICharacter::TickPhysicsController(float elapsed) // FUNCTION: SHH 0x1057f110
{














	if (m_physicsControlDone)
	{
		m_physicsControlDone = false;
		Phys_RemoveController();
	}
	else
	{
		m_AllowPhysicsControllerToDelete = false;
		bool bRemove = !m_pPhysicsControl->Tick(elapsed);
		m_AllowPhysicsControllerToDelete = true;
		if (bRemove || m_DeletePhysicsController)
			Phys_RemoveController();
	}
}

















































































































































































































































































































float ICharacter::GetGrowingBoundRadius() // FUNCTION: SHH 0x10580030
{
	if (m_growingBound > -1 && m_growingBoundSet > -1 &&
		m_growingBoundSet < m_ddGrowingBound.Length())
	{
		if (m_growingBound < m_ddGrowingBound[m_growingBoundSet].Length())
			return GetBoundRadius(m_ddGrowingBound[m_growingBoundSet][m_growingBound]);
	}
	return 0.0f;
}
