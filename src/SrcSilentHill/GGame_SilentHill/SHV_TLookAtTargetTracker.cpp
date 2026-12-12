#include "SHV_TLookAtTargetTracker.h"
#include "ICharacter.h"
#include "StdDynArray.hpp"
#include "StdMathTrig.h"
namespace
{
	const double PREFERRED_ANGLE = 15.0;
	const double PREFERRED_RANGE_DELTA = 2.25;
}
#include "SHV_ICharacterSilentHill.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "../../SrcCore/GCore/TUtilityMatrix.h"
#include "StdMathTransform.h"
#include "../../SrcCore/GCore/GObjects/GO.h"
#include "../../SrcCore/GCore/GObjects/GPhysicsData.h"
#include "StdAssert.h"


bool TObjectTrackingInfo::IsVisible() // FUNCTION: SHH 0x10df16d0
{
	if (m_pTarget.GetPtr() && !m_bTrackGhosted)
		return !m_pTarget->Ghosted();
	else
		return true;
}









TLookAtTargetTracker::TLookAtTargetTracker() // FUNCTION: SHH 0x10df1730
	: TTargetConditionBase(UPDATE_WHEN_TESTED), m_currentTarget(0), m_fTimer(0.0f)
{
}


void TLookAtTargetTracker::Reset() // FUNCTION: SHH 0x10df17e0
{
	m_dTargetList.Clear();
	m_fTimer = 0.0f;

	if (m_currentTarget && m_currentTarget->m_pBlurTarget)
		m_TargetBlurrer.Stop();

	m_currentTarget = 0;

}


void TLookAtTargetTracker::UpdateCondition(ICharacter* pChar, float elapsed) // FUNCTION: SHH 0x10df1850
{
	m_MasterTrackingInfo.m_pTarget = rtti_cast<IObject>(pChar);
	TickHeadTracker(elapsed);
}


bool TLookAtTargetTracker::IsConditionGood() // FUNCTION: SHH 0x10df18c0
{
	if (GetCurrentTarget())
		return true;

	return false;
}


IObject* TLookAtTargetTracker::GetTarget(ICharacter* pChar) // FUNCTION: SHH 0x10df18e0
{
	return GetCurrentTarget();
}

void TLookAtTargetTracker::RenderDebug() // FUNCTION: SHH 0x10df1900
{
	ICharacterSilentHill* pCharSHV = rtti_cast<ICharacterSilentHill>(m_MasterTrackingInfo.m_pTarget.GetPtr());


	if (!pCharSHV)
		return;

	TVector vCharPos = pCharSHV->Mtx_GetPosition();
	vCharPos += TVector(0.0f, 8.0f, 0.0f);

	TObjectTrackingInfo* it = m_dTargetList.Begin();

	while (it != m_dTargetList.End())
	{
		TVector vTargetPos = it->m_pTarget->Mtx_GetPosition();

		TRnd3DPrim::Line(TMatrix4(true), vCharPos, vTargetPos, 0.1f, TRGBA(1.0f, 0.6235f, 0.70588f, 0.9176f), false, -1);

		++it;
	}
}





void TLookAtTargetTracker::AddTrackable(TObjectTrackingInfo& NewTarget) // FUNCTION: SHH 0x10df1b10
{
	if (!NewTarget.m_pTarget.GetPtr())
		return;





	NewTarget.Deactivate();














	AddTargetToList(NewTarget);
	m_fTimer = 0.0f;
}

void TLookAtTargetTracker::RemoveTrackable(TObjectTrackingInfo& NewTarget) // FUNCTION: SHH 0x10df1b80
{
	if (!NewTarget.m_pTarget)
		return;
	RemoveAllMatchingTarget(NewTarget);
}





















void TLookAtTargetTracker::TickHeadTracker(float elapsed) // STUB: SHH 0x10df1bc0 // The inline target validation path reserves eight extra frame bytes. // /Ob1 probe: frame 0xb0 vs retail 0xa8; no single budget step gives it (first-site charge 1-64: b0,b0,b0,b0,b0,b0,b0; caller IL 1-64: b0,b0,b0,b0,b0,b0,b0; extra later site: b0,b0,b0,b0,b0,b0,b0)
{
	ICharacterSilentHill* pCharSHV = rtti_cast<ICharacterSilentHill>(m_MasterTrackingInfo.m_pTarget.GetPtr());

	if (!pCharSHV)
		return;

	if (!m_dTargetList.Length())
		return;



	TObjectTrackingInfo* skipTarget = m_currentTarget;
	if (m_currentTarget)
	{
		bool bTargetPtrValid = (m_currentTarget->m_pTarget.GetPtr() != 0);

		if (bTargetPtrValid)
		{
			m_currentTarget->InRange(TargetInTrackingRange(pCharSHV, m_currentTarget));
			if (m_currentTarget->InRange())
			{
				m_currentTarget->InFOV(TargetInFOV(pCharSHV, m_currentTarget));
				if (m_currentTarget->InFOV())
				{
					if (m_currentTarget->m_bTestLineOfSight)
						m_currentTarget->HasLineOfSight(TargetInLineOfSight(pCharSHV, m_currentTarget));
					else
						m_currentTarget->HasLineOfSight(true);
				}
				else
				{
					m_currentTarget->HasLineOfSight(false);
				}
			}
			else
			{
				m_currentTarget->InFOV(false);
				m_currentTarget->HasLineOfSight(false);
			}
		}

		if (!bTargetPtrValid || !m_currentTarget->IsGoodTarget(pCharSHV))
		{
			if (!bTargetPtrValid)
			{
				m_TargetBlurrer.Reset();
			}
			else if (m_currentTarget && m_currentTarget->m_pTarget.GetPtr() && m_currentTarget->m_pBlurTarget)
			{
				m_TargetBlurrer.Stop();
			}
			m_currentTarget->Deactivate();
			m_currentTarget = 0;
		}
	}

	TObjectTrackingInfo* NewTarget = m_currentTarget;
	TObjectTrackingInfo* target = m_dTargetList.Begin();
	bool bValidTargetFound = false;

	while (target != m_dTargetList.End())
	{
		if (!m_currentTarget && skipTarget && target == skipTarget)
		{
			target++;
			continue;
		}

		if (m_currentTarget && target == m_currentTarget)
		{
			bValidTargetFound = true;
			if (NewTarget != m_currentTarget && IsBestTarget(*target, NewTarget))
				NewTarget = target;
			target++;
			continue;
		}

		if (!target->m_pTarget.GetPtr())
		{
			m_dTargetList.Erase(target, target + 1);
			continue;
		}

		if (!m_currentTarget || m_currentTarget->TimeToLookAway())
		{
			IObject* pTarget = target->m_pTarget.GetPtr();

			target->InRange(TargetInTrackingRange(pCharSHV, target));
			if (target->InRange())
			{
				target->InFOV(TargetInFOV(pCharSHV, target));
				if (target->InFOV())
				{
					if (target->m_bTestLineOfSight)
						target->HasLineOfSight(TargetInLineOfSight(pCharSHV, target));
					else
						target->HasLineOfSight(true);
				}
				else
				{
					target->HasLineOfSight(false);
				}
			}
			else
			{
				target->InRange(false);
				target->HasLineOfSight(false);
			}

			if (!target->IsActive() && target->IsGoodTarget(pCharSHV))
			{
				target->Activate();
			}
			else if (target->IsActive() && !target->IsGoodTarget(pCharSHV))
			{
				target->Deactivate();
			}

			if ((target->NoLookDelay() || target->TimeToLook()) && target->IsActive() && target->IsGoodTarget(pCharSHV))
			{
				if (IsBestTarget(*target, NewTarget))
				{
					NewTarget = target;
					bValidTargetFound = true;
				}
			}
			else if (target == m_currentTarget && target->InFOV() && target->InRange())
			{
				bValidTargetFound = true;
			}
		}
		target++;
	}

	if (NewTarget && NewTarget != m_currentTarget)
	{
		if (m_currentTarget && m_currentTarget->m_pBlurTarget)
			m_TargetBlurrer.Stop();
		if (NewTarget && NewTarget->m_pBlurTarget)
			m_TargetBlurrer.Start((IObject*)NewTarget->m_pBlurTarget);
		if (m_currentTarget)
			m_currentTarget->ResetTimeAsCurrent();
		m_currentTarget = NewTarget;
	}

	if (bValidTargetFound)
		m_TargetBlurrer.Tick(elapsed);

	target = m_dTargetList.Begin();
	while (target != m_dTargetList.End())
	{
		if (target->IsActive())
			target->AgeActiveTimer(elapsed);
		target++;
	}

	if (m_currentTarget)
		m_currentTarget->AgeCurrentTimer(elapsed);

	m_fTimer += elapsed;
}




































































IObject* TLookAtTargetTracker::GetCurrentTarget() // FUNCTION: SHH 0x10df2440
{
	if (m_dTargetList.Length() == 0 || !m_currentTarget)
		return 0;
	return m_currentTarget->m_pTarget.GetPtr();
}




bool TLookAtTargetTracker::TargetInFOV(ICharacter* pChar, TObjectTrackingInfo* target) // FUNCTION: SHH 0x10df2490
{
	ASSERT(pChar);
	ASSERT(target);
	ASSERT(target->m_pTarget.GetPtr());
	TMatrix4 charMtx = pChar->Mtx_GetWorld();

	TUtilityMatrix TargetLocal;

	TMatrix4 targetMtx = target->m_pTarget->Mtx_GetWorld();
	targetMtx.rl += target->Offset();
	TargetLocal.StoreAsWorldRelative(targetMtx);
	TargetLocal.ConvertToCharacterRelative(pChar);

	TVector vLocalDir = TargetLocal.GetCurrentRelMtx().rl;
	vLocalDir.y = 0.0f;
	TRotator rot;

	rot.Set(&vLocalDir);

	target->AngleToChar(rot.m_yaw * 57.29578f);
	if (MAbs(target->AngleToChar()) < MAbs(target->m_fFOV))
		return true;

	return false;
}

bool TLookAtTargetTracker::TargetInTrackingRange(ICharacter* pChar, TObjectTrackingInfo* target) // FUNCTION: SHH 0x10df27c0
{

	if (target->m_fTrackingDistSq == 0.0f)
		return true;

	TMatrix4 charMtx = pChar->Mtx_GetWorld();
	TVector targetPos = target->m_pTarget->Mtx_GetPosition() + target->m_offset;
	TVector vDirToTarget = targetPos - charMtx.rl;
	float fDistSqToTarget = vDirToTarget.LengthHorizSquared();

	target->RangeToChar(fDistSqToTarget);

	if (fDistSqToTarget <= target->m_fTrackingDistSq && vDirToTarget.y > -20.0f && vDirToTarget.y < 120.0f)
		return true;

	return false;
}

bool TLookAtTargetTracker::TargetInLineOfSight(ICharacter* pChar, TObjectTrackingInfo* target) // FUNCTION: SHH 0x10df28d0
{
	TCollision CollisionInfo;
	physics::tests::TWorldTraceOutput traceOut;
	TMatrix4 charMtx = pChar->Mtx_GetWorld();
	TVector traceFrom = charMtx.rl + TVector(0.0f, 72.0f, 0.0f);
	TVector traceTo = target->m_pTarget->Mtx_GetPosition() + target->m_offset;
	IObject* pHitObj = 0;
	TArray<IObject*> dIgnore;
	dIgnore.Add(pChar);
	dIgnore.Add(target->m_pTarget.GetPtr());

	if (TGO::TestCollision_LineTrace(CollisionInfo, traceFrom, traceTo, 0.0f, 4, &pHitObj, &dIgnore) || pHitObj)
		return false;

	return true;
}













bool TLookAtTargetTracker::IsBestTarget(TObjectTrackingInfo& NewTarget, TObjectTrackingInfo* CurrentBestTarget) // FUNCTION: SHH 0x10df2a90
{
	if (!CurrentBestTarget)
		return true;
	bool bBetterAngleToNewTarget;
	bool bNewTargetIsCloser = false;
	float distanceDiff = 1.0e38f;
	if (m_dTargetList.Length())
	{
		float DistNewSq = NewTarget.RangeToChar();
		float DistCurSq = CurrentBestTarget->RangeToChar();
		distanceDiff = DistCurSq - DistNewSq;
		if (DistNewSq <= DistCurSq)
			bNewTargetIsCloser = true;
	}
	else
	{
		bNewTargetIsCloser = true;
	}

	bBetterAngleToNewTarget = false;
	if (MAbs(NewTarget.AngleToChar()) < MAbs(CurrentBestTarget->AngleToChar()))


























	{
		if (bNewTargetIsCloser)
		{


			if (NewTarget.AngleToChar() < PREFERRED_ANGLE && distanceDiff > PREFERRED_RANGE_DELTA)
				bBetterAngleToNewTarget = true;
		}
		else
		{
			bBetterAngleToNewTarget = true;
		}
	}

	if (bBetterAngleToNewTarget)
		return true;
	return false;






}



void TLookAtTargetTracker::AddTargetToList(TObjectTrackingInfo& NewTarget) // FUNCTION: SHH 0x10df2c00
{






	IObject* pCurTarget = 0;
	if (m_currentTarget)
		pCurTarget = m_currentTarget->m_pTarget;





	TObjectTrackingInfo* frontitem = m_dTargetList.Begin();
	m_dTargetList.Insert(frontitem, NewTarget);


	if (pCurTarget)
	{
		TObjectTrackingInfo* target = m_dTargetList.Begin();

		while (target != m_dTargetList.End())
		{
			if (target->m_pTarget.GetPtr() == pCurTarget)
			{
				m_currentTarget = target;
				return;
			}

			++target;
		}



		ASSERT(m_currentTarget);
		m_currentTarget = 0;
	}

}



void TLookAtTargetTracker::RemoveAllMatchingTarget(TObjectTrackingInfo& TargetToRemove) // FUNCTION: SHH 0x10df2d10
{
	TObjectTrackingInfo* target = m_dTargetList.Begin();

	while (target != m_dTargetList.End())
	{
		if (target->m_pTarget.GetPtr() == TargetToRemove.m_pTarget.GetPtr())
		{
			if (m_currentTarget == target)
			{
				m_TargetBlurrer.Stop();
				m_currentTarget->Deactivate();
				m_currentTarget = 0;
			}





			m_dTargetList.Erase(target, target + 1);
		}
		else
		{
			++target;
		}
	}
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10df3650 ??_ETLookAtTargetTracker@@UAEPAXI@Z
// FUNCTION: SHH 0x10df3c70 ??0TObjectTrackingInfo@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10df40f0 ??4TObjectTrackingInfo@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x10df38d0 ?Insert@?$TArray@UTObjectTrackingInfo@@@@QAEPAUTObjectTrackingInfo@@PAU2@ABU2@@Z
// FUNCTION: SHH 0x10df4020
template void opt::MoveBackwards(TObjectTrackingInfo*, TObjectTrackingInfo*, TObjectTrackingInfo*);
// FUNCTION: SHH 0x10df4400 // Pending the nontrivial record copy instantiation.
// FUNCTION: SHH 0x10df44c0 // Pending the nontrivial record move instantiation.

// FUNCTION: SHH 0x10df3790 ??0?$TArray@UTObjectTrackingInfo@@@@QAE@XZ
template TArray<TObjectTrackingInfo>::TArray();
// FUNCTION: SHH 0x10df3810 ?Clear@?$TArray@UTObjectTrackingInfo@@@@QAEXXZ
template void TArray<TObjectTrackingInfo>::Clear();
// FUNCTION: SHH 0x10df3de0 ?Erase@?$TArray@UTObjectTrackingInfo@@@@QAEXPAUTObjectTrackingInfo@@0@Z
template void TArray<TObjectTrackingInfo>::Erase(TObjectTrackingInfo*, TObjectTrackingInfo*);
// FUNCTION: SHH 0x10df3f00 ?Expand@?$TArray@UTObjectTrackingInfo@@@@AAEXH@Z
template void TArray<TObjectTrackingInfo>::Expand(int);
// FUNCTION: SHH 0x10df3fa0 ?MoveToNewBuffer@?$TArray@UTObjectTrackingInfo@@@@AAEXXZ
template void TArray<TObjectTrackingInfo>::MoveToNewBuffer();
// FUNCTION: SHH 0x10df4250 ?SetAllocLength@?$TArray@UTObjectTrackingInfo@@@@QAEXH@Z
template void TArray<TObjectTrackingInfo>::SetAllocLength(int);
// FUNCTION: SHH 0x10df43b0 ?Allocate@?$TArray@UTObjectTrackingInfo@@@@CAPAUTObjectTrackingInfo@@H@Z
template TObjectTrackingInfo* TArray<TObjectTrackingInfo>::Allocate(int);
