#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "ICharacter.h"
#include "ICharacterPhysics.h"
#include "GameCharState.h"
#include "GO.h"
#include "GOTypes.h"
#include "../../GMesh/GMAnimMeshAHO.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "CharScriptImplement.h"
#include "AI.h"
#include "../AIAttackMgr.h"
#include "../../../Slayer/StdGlobal/EGlobalConsoleInterface.h"
#include "../../GScriptCore/ScriptCharacter.h"
#include "TargetFinder.h"
enum { CHARRUNMODE_CINEMATIC = 3 }; // Named by the TickCinematic assert text; the other run modes are not named in the evidence.

static inline TEInterface* IEngine() { return IStandard->base.pIF; }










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

void ICharacter::TickDialog() // FUNCTION: SHH 0x10582b00
{
	if (DLG.m_bufferTicks > 0 && !DLG.m_bufferDialog.IsEmpty())
	{
		DLG.m_bufferTicks--;
		if (DLG.m_bufferTicks <= 0)
		{
			PlayDialogLine(*DLG.m_bufferDialog, 0, false, false, 0);
			DLG.m_bufferDialog = "";
			DLG.m_bufferTicks = 0;
		}
	}

	if (DLG.m_lastHitClearTicks > 0)
	{
		DLG.m_lastHitClearTicks--;
		if (DLG.m_lastHitClearTicks <= 0)
		{
			DLG.m_lastHitClearTicks = 0;
			DLG.m_lastAttackItemHit = 0;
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








void ICharacter::TickScript(const TGTickParams& params) // FUNCTION: SHH 0x1057f1b0
{


	m_bUpdateProspects = true;
	if (pState->IsCurCategory(22) && !TGO::Cine_IsCutsceneRunning())
	{
		TriggerToSequence(m_script->GetDefaultSequence(), 0.15f, 0, false, 1.0f);
	}

	TTimerManager::PushGroup(__FILE__, __LINE__, TIMERCAT_SCRIPT);








	if (params.elapsed > 0.0)
	{
		pState->ClearBufferedTrans();
	}


	TTimerManager::SetTimer("ScriptData");


	pScriptData->PreAITick(params.elapsed);

	TTimerManager::SetTimer("Script");


	if (ai)
		ai->Tick(params.elapsed);


	m_script->Tick(params.elapsed);


	pScriptData->PostAITick(params.elapsed);


	ai->GetAttackMgr()->Update();


	if (params.elapsed > 0.0)
		pState->SearchTransOptions();




	TTimerManager::PopGroup(TIMERCAT_SCRIPT);


	TTimerManager::PushTimer(__FILE__, __LINE__, "PhysicsPreAnimTranslation");


	if (m_pPhysicsControl)
		m_pPhysicsControl->PreAnimTranslation();
	TTimerManager::PopTimer(__FILE__, __LINE__);





	TVector translation(0.0f, 0.0f, 0.0f);
	TRotation rotation;
	if (params.elapsed != 0.0) { TTimerManager::PushTimer(__FILE__, __LINE__, "GetAnimTickMovement");
		bool bNoMove = !GetAnimTickMovement(params.elapsed, translation, rotation); // Original quirk (R36): unused return value kept by /Od
		translation *= Render_GetScale();
		TTimerManager::PopTimer(__FILE__, __LINE__);
	}

	TTimerManager::PushTimer(__FILE__, __LINE__, "ApplyAnimationDelta");




	if (!m_pMesh->IsAHOActive())
		ApplyAnimationDelta(translation, rotation.angle, params.elapsed);

	TTimerManager::PopTimer(__FILE__, __LINE__);


	if (pState->IsCurCategory(12) && !m_script->IsTweening(0))
	{
		m_idleOffsetPositionTarget += translation;
		translation.Set(0.0f, 0.0f, 0.0f);
	}
	else
	{
		m_renderOffsetPosition += m_idleOffsetPositionCurrent;
		m_idleOffsetPositionTarget.Set(0.0f, 0.0f, 0.0f);
		m_idleOffsetPositionCurrent.Set(0.0f, 0.0f, 0.0f);
	}



	pScriptData->physical.lastMotion = translation;
	m_animationTranslationLastApplied += translation;

	TTimerManager::PushTimer(__FILE__, __LINE__, "SetupCharMotion");







	if (rotation.angle != 0.0)
	{
		if (m_pMesh->IsAHOActive())
			TGO::MoveRotate(this, rotation);
		else
			TGO::MoveRotatePan(this, rotation.angle);
	}

	TTimerManager::PopTimer(__FILE__, __LINE__);

	TTimerManager::PushTimer(__FILE__, __LINE__, "Special");


	if (m_pPhysicsControl && m_pPhysicsControl->RequiresFixedTick())
	{
		TickPhysicsController(params.elapsed);
	}

	TTimerManager::PopTimer(__FILE__, __LINE__);

}



void ICharacter::TickCinematic(const TGTickParams& params) // FUNCTION: SHH 0x1057f760
{
	ASSERT(pState->m_runMode == CHARRUNMODE_CINEMATIC);

	m_pMesh->Update_Base(Mtx_GetWorld(), 0.0f, Render_GetScale(), m_vRndBoundOffset);
}




















void ICharacter::HackTickInitCalls(const TGTickParams& params) // FUNCTION: SHH 0x1057f840
{
	if (m_hackInitialized)
		return;
	m_hackInitialized = true;
	TGO::GetPlayer();
	if (TGO::GetPrimaryCharacter() == this)
	{
		if (!IStandard->base.pIF->pStaticParams->spawnEntities.IsEmpty())
		{
			TArray<TString> dList;
			IStandard->base.pIF->pStaticParams->spawnEntities.GetDelimited(dList, ',', false);
			for (int i = 0; i < dList.Length(); ++i)
			{
				IEngine()->Console()->ExecLine((TString("spawn ") + dList[i]).GetBufPtr(), true);
			}
		}
	}
}































bool ICharacter::TickCheckForEarlyExit(const TGTickParams& params) // FUNCTION: SHH 0x1057fa10
{

	if (PlayingCinematic())
	{

		AnimateHead(params.elapsed);
		return true;
	}

	if (pState->m_runMode == CHARRUNMODE_CINEMATIC || m_bTickDisabledViaCinematics)
		return true;


	if (IStandard->base.pIF->pDynamicParams->deathMode && this != TGO::GetPlayer()
		&& !m_isDeathInitiated && !TGO::Cine_IsCutsceneRunning()
		&& !Cine_IsPlaying() && GetEnemy(false) == TGO::GetPlayer())
	{

		TGO::Object_DestroyDelayed(this, 1.0f, TGDamage());
		return true;
	}

	return false;
}
























bool ICharacter::EnableGrowingBound(bool bEnable, int boundSet, float speed) // FUNCTION: SHH 0x10580110
{
	if (boundSet >= m_ddGrowingBound.Length() || boundSet < 0)
		return false;

	if (m_ddGrowingBound[boundSet].Length() == 0)
		return false;

	if (speed <= 0.0)
		return false;

	m_growingBoundTime = 0.0f;
	m_growingBoundSet = -1;
	m_growingBound = -1;

	for (unsigned int i = 0, num = m_ddGrowingBound.Length(); i < num; ++i)
	{
		for (unsigned int j = 0, numBounds = m_ddGrowingBound[i].Length(); j < numBounds; ++j)
		{
			if (BoundInWorld(m_ddGrowingBound[i][j]))
				RemoveBoundFromWorld(m_ddGrowingBound[i][j]);
		}
	}

	if (!bEnable)
		return true;

	m_growingBoundSet = boundSet;
	m_growingBound = 0;
	m_growingBoundTimer = 0.0f;
	m_growingBoundTime = speed / m_ddGrowingBound[m_growingBoundSet].Length();
	return true;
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

bool ICharacter::GetAnimTickMovement(float dt, TVector& translation, TRotation& rotation) // STUB: SHH 0x1057ef30 // StdMathTransform.h inlines TRotation::Set(const TQuat&) instead of calling 0x10583b60.
{
	TQuat Q(false);
	TVector T;
	TMatrix4 charmat;
	charmat = Mtx_GetWorld();
	m_pMesh->ComputeAccumulatedMatrixDelta(Q, T, charmat, dt, m_animTranslationOnlyScalingFactor);

	if (pScriptData->flags & 0x10000)
		T.x = 0.0f;
	if (pScriptData->flags & 0x20000)
		T.y = 0.0f;
	if (pScriptData->flags & 0x40000)
		T.z = 0.0f;

	Matrix3Transform(&translation, charmat.Get_Matrix3(), &T);

	if (IsQuatNotIdentity(Q))
	{
		rotation.Set(Q);
		if (Q.y < 0.0)
		{
			rotation.axis *= -1.0f;
			rotation.angle *= -1.0;
		}
	}
	else
	{
		rotation.axis.x = 0.0f;
		rotation.axis.y = 1.0f;
		rotation.axis.z = 0.0f;
		rotation.angle = 0.0f;
	}
	return true;
}

int ICharacter::CreateGrowingBoundSet(float innerRadius, float outerRadius, float innerHeight, float outerHeight, int numBounds, float YOffset) // FUNCTION: SHH 0x1057fb20
{
	innerRadius = (innerRadius < 0.0) ? -innerRadius : innerRadius;
	outerRadius = (outerRadius < 0.0) ? -outerRadius : outerRadius;
	innerHeight = (innerHeight < 0.0) ? -innerHeight : innerHeight;
	outerHeight = (outerHeight < 0.0) ? -outerHeight : outerHeight;

	if (innerRadius > outerRadius)
	{
		float tmp = innerRadius;
		innerRadius = outerRadius;
		outerRadius = tmp;
	}
	if (innerHeight > outerHeight)
	{
		float tmp = innerHeight;
		innerHeight = outerHeight;
		outerHeight = tmp;
	}
	if (innerRadius < 0.1f)
		innerRadius = 1.0f;
	if (outerRadius < innerRadius + 0.1f)
		outerRadius = innerRadius + 1.0;
	if (innerHeight < 0.1f)
		innerHeight = 1.0f;
	if (outerHeight < innerHeight + 0.1f)
		outerHeight = innerHeight + 1.0;
	if (numBounds < 1)
		numBounds = 1;

	float heightStep = (float)((outerHeight - innerHeight) / (float)numBounds);
	float radiusStep = (float)((outerRadius - innerRadius) / (float)numBounds);

	TArray<int>& dBounds = m_ddGrowingBound.AddAndGet(TArray<int>());

	for (unsigned int i = 0, num = numBounds; i < num; ++i)
	{
		float rad = innerRadius + (i + 1) * radiusStep;
		TVector BottomEndPoint(0.0f, YOffset + rad, 0.0f);
		TVector UpperEndPoint(0.0f, (YOffset + innerHeight) + heightStep * (i + 1), 0.0f);
		dBounds.Add(CreateBoundToOffsetCharacterProxyBoundCapsule(true, rad, BottomEndPoint, UpperEndPoint, TVector::ZERO));
	}
	return m_ddGrowingBound.Length() - 1;
}

void ICharacter::TickGrowingBounds(float elapsed) // FUNCTION: SHH 0x10580320
{
	if (m_growingBound > -1 && m_growingBoundSet > -1 &&
		m_growingBoundSet < m_ddGrowingBound.Length() &&
		m_growingBound < m_ddGrowingBound[m_growingBoundSet].Length())
	{
		m_growingBoundTimer += elapsed;
		if (m_growingBoundTimer > m_growingBoundTime)
		{
			m_growingBoundTimer = 0.0f;
			if (m_growingBound + 1 < m_ddGrowingBound[m_growingBoundSet].Length())
				m_growingBound++;
			if (m_growingBound < m_ddGrowingBound[m_growingBoundSet].Length())
			{
				for (unsigned int i = 0, num = m_ddGrowingBound[m_growingBoundSet].Length(); i < num; ++i)
				{
					if (BoundInWorld(m_ddGrowingBound[m_growingBoundSet][i]))
						RemoveBoundFromWorld(m_ddGrowingBound[m_growingBoundSet][i]);
				}
				AddBoundToWorld(m_ddGrowingBound[m_growingBoundSet][m_growingBound]);
			}
		}
	}
	else if (m_growingBoundSet > m_ddGrowingBound.Length() &&
		m_growingBound > m_ddGrowingBound[m_growingBoundSet].Length())
	{
		for (unsigned int i = 0, num = m_ddGrowingBound.Length(); i < num; ++i)
		{
			for (unsigned int j = 0, numBounds = m_ddGrowingBound[i].Length(); j < numBounds; ++j)
			{
				if (BoundInWorld(m_ddGrowingBound[i][j]))
					RemoveBoundFromWorld(m_ddGrowingBound[i][j]);
			}
		}
	}
	else
	{
		m_growingBound = -1;
		m_growingBoundSet = -1;
		m_growingBoundTimer = 0.0f;
	}
}


























































































































































































































































void ICharacter::HandleCharacterBumping(float deltaTime) // FUNCTION: SHH 0x10582290
{	if (m_dBumpList.Length() == 0)
		return;

	if (pScriptData->flags & 0x300)
		return;

	if (pState->IsCurCategory(10))
		return;

	if (m_pPhysicsControl && (m_pPhysicsControl->GetType() == GCOMMIT_MAGNET || !m_pPhysicsControl->AllowWallBumping()))
		return;

	ICharacter* pIgnore = 0;

	if (pState->IsCurCategory(7))
	{
		ICharacter* pChar = rtti_cast<ICharacter>(TGO::GetObject(pScriptData->m_pTargetFinder->GetTarget(), false));
		if (pChar && pChar->pState->IsCurCategory(14))
			pIgnore = pChar;
	}


	int bumpCount = 0;

	for (int i = 0; i < m_dBumpList.Length(); ++i)
	{
		ICharacter* pCharacter = static_cast<ICharacter*>(TGO::GetObject(m_dBumpList[i], false));

		if (!pCharacter)
			continue;

		if (pIgnore == pCharacter)
			continue;
		// R36: original repeats the null check on pCharacter
		if (!pCharacter)
			continue;

		if (pCharacter->pScriptData->flags & 0x300)
			continue;

		if (pCharacter->pState->IsCurCategory(10))
			continue;

		if (pCharacter->m_pPhysicsControl && (pCharacter->m_pPhysicsControl->GetType() == GCOMMIT_MAGNET || !pCharacter->m_pPhysicsControl->AllowWallBumping()))
			continue;

		TVector delta;
		if (VerticalIntersection(pCharacter, delta))
		{
			if (delta.Length() == 0.0f)
				delta = Mtx_GetWorld().rz * -1.0;

			TVector relVelocity = GetVelocity() - pCharacter->GetVelocity();
			relVelocity.y = 0.0f;

			if (relVelocity.Length() < 20.0)
			{
				TVector deltaVel = delta.Normal() * 50.0;

				AddVelocity(deltaVel);
				pCharacter->AddVelocity(-deltaVel);


				ASSERTMSG((pCharacter->GetVelocity()).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (pCharacter->GetVelocity()).x, (pCharacter->GetVelocity()).y, (pCharacter->GetVelocity()).z, __LINE__, __FILE__));
			}


			++bumpCount;
		}
	}

	if (bumpCount == 0)
		m_dBumpList.Clear();
}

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
