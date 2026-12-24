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
#include "ScriptCharacter.h"
#include "TargetFinder.h"
enum { CHARRUNMODE_CINEMATIC = 3 }; // Named by the TickCinematic assert text; the other run modes are not named in the evidence.
// Shortcut to the engine interface.
static inline TEInterface* IEngine() { return IStandard->base.pIF; }
#include "ICharacterProfile.h"
#include "StdTimer.h"
#include "CharacterInventory.h"
#include "TNavMeshOccupier.h"
#include "../../GHavokPhysics/HavokCollisionSystem.h"
#include "HavokCharacterPhysics.h"
inline TActiveProfilerGuard::TActiveProfilerGuard(ICharacter* pCharacter, EActiveCharacterProfiler type) { m_pCharacter = pCharacter; m_type = type; m_pCharacter->m_profile->Begin(m_type); }
inline TActiveProfilerGuard::~TActiveProfilerGuard() { m_pCharacter->m_profile->End(m_type); }
#include "../gameexec.h"






























// Returns true if the quaternion rotates at all. The test is exact, with no tolerance, and does not look at w.
bool IsQuatNotIdentity(const TQuat& q) // FUNCTION: SHH 0x1057eed0
{
	return q.x != 0.0 || q.y != 0.0 || q.z != 0.0;
}




// Takes the movement and rotation of the animations since the last call. While a reference object (AHO) guides
// the character, takes the step to the right place instead; only then dt counts. The movement is in world axes.
// Script flags can suppress its x, y or z part in the character's own axes. Always returns true.
bool ICharacter::GetAnimTickMovement(float dt, TVector& translation, TRotation& rotation) // FUNCTION: SHH 0x1057ef30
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
	const TMatrix3* pMat = charmat.Get_Matrix3();
	Matrix3Transform(&translation, pMat, &T);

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






// Ticks the active physics controller, and removes it when its tick returns false or its removal was requested.
// If m_physicsControlDone is set, removes it without a tick.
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





// Runs the AI and the character script, then applies the movement and turn of the playing animation. Movement
// in an idle animation only shifts the drawn mesh, not the character. A character left in a cinematic sequence
// without a cutscene goes back to its default sequence.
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

// Moves the mesh to the character's position. Unused: nothing calls it, and no character ever enters the
// cinematic run mode.
void ICharacter::TickCinematic(const TGTickParams& params) // FUNCTION: SHH 0x1057f760
{
	ASSERT(pState->m_runMode == CHARRUNMODE_CINEMATIC);

	m_pMesh->Update_Base(Mtx_GetWorld(), 0.0f, Render_GetScale(), m_vRndBoundOffset);
}


// Returns true if the active physics controller asks for fixed ticks, as the one for grappling does.
bool ICharacter::CharRequiresFixedTick() // FUNCTION: SHH 0x1057f800
{
	if (m_pPhysicsControl && m_pPhysicsControl->RequiresFixedTick())
		return true;
	return false;
}









// On the first tick only, lets the primary character spawn the entities listed in the "spawn" startup
// parameter, by running a console command for each.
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





























// Returns true if the rest of the tick must be skipped, because a cinematic controls the character or the death
// mode cheat has just struck. That cheat destroys any character whose enemy is the player, after one second.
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





// Creates a set of capsule bounds that grow in steps from the current body size by the extra radius and height.
// Returns the index of the set for EnableGrowingBound(). No bound is in the world yet.
int ICharacter::CreateGrowingBoundSet(float extraRadius, float extraHeight, int numBounds, float YOffset) // FUNCTION: SHH 0x1057ff70
{
	return CreateGrowingBoundSet(GetPrimaryBoundRadius(), GetPrimaryBoundRadius() + extraRadius,
		GetPrimaryBoundHeight(), GetPrimaryBoundHeight() + extraHeight, numBounds, YOffset);
}
bool ICharacter::IsGrowingBoundActive() // FUNCTION: SHH 0x1057fff0
{
	return m_growingBound > -1 && m_growingBoundSet > -1;
}
// Returns the radius of the growing bound that is now in use, or 0 if there is none.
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

// Starts a growing bound set, or stops them all. Despite its name, speed is the total time in seconds.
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
// Replaces the active growing bound with the next larger one at each interval, up to the largest.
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




// Updates the character for one frame: AI and script, inventory, physics, dialog, head tracking, death and
// inverse kinematics. Also eases the mesh offset, the scale and the script-driven values towards their targets.
// Cinematics and horde control skip most of this. A character that falls below -25000 units is deleted.
void ICharacter::Tick(const TGTickParams& params) // FUNCTION: SHH 0x105807f0 // MATCH-PENDING: R17, one code-free statement (line 658) at X360 _d lines 647-658 (no code there; owner ruling 2026-12-11)
{
	TScopeTimer st_ICharacterTick(__FILE__, __LINE__, "ICharacterTick");

	if (TGO::InTimeFreezeMode() && 0.0f == params.elapsed)
		return;

	TickGrowingBounds(params.elapsed);

	if (IsHordeManaged())
	{
		return;
	}



	EnablePhysicsDebugMode(L_QueryInputDebugMode(this) && !IStandard->base.pIF->lpConsole->GetActive());


	if (m_bInvincible)
		m_health.current = m_health.max;

	TActiveProfilerGuard tmp_activeProfilerObj(this, ACTIVEPROF_TICK);

	ASSERTMSG((GetVelocity()).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", GetVelocity().x, GetVelocity().y, GetVelocity().z, __LINE__, __FILE__));

	m_parentMovement.Zero();

	m_firstFixedTickPassTimeElapse = params.elapsed;

	HackTickInitCalls(params);




	if (m_deathCountdown > 0.0f && !m_pInteractiveMesh)
	{
		m_deathCountdown -= params.elapsed;
		if (m_deathCountdown <= 0.0f)
		{
			m_delayDestroy = 0.0f;
			m_health.current = 0.0f;
			m_deathCountdown = 0.0f;
		}
	}






	if (m_nIdleTransitionCountdown)
	{
		m_nIdleTransitionCountdown--;
		if (m_nIdleTransitionCountdown <= 0)
		{
			m_nIdleTransitionCountdown = 0;

			TriggerToSequence(m_script->GetDefaultSequence(), 0.0f, 0, false, 1.0f);
		}
	}


	if (m_pInteractiveMesh && m_health.current <= 0.0f)
	{
		m_deathCountdown = 2.0f;
		m_health.current = 1.0f;

		if (m_physicsRep && m_physicsRep->GetCharacterProxy())
			m_physicsRep->GetCharacterProxy()->SetEnabled(false);
	}

	if (!m_notifiedKillerOfDeath && m_health.current <= 0.0f && !m_pInteractiveMesh)
	{


		TGDamage dmg;
		TEventParams_InitiateDeath death;
		death.m_delayTime = 0.0f;
		death.m_disallow = false;
		death.m_pDamage = &dmg;
		Event_InitiateDeath(death);
		m_notifiedKillerOfDeath = true;
	}

	if (TickCheckForEarlyExit(params))
	{
		ASSERTMSG((GetVelocity()).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", GetVelocity().x, GetVelocity().y, GetVelocity().z, __LINE__, __FILE__));
		return;
	}

	TickDelayedScripts(params.elapsed);

	if (IStandard->base.pIF->pDynamicParams->logTransInfo)
	{
		Log(TString(""));
		Log(TString("*** ------------------- %s ( %s ) -------------------- ***", GetScriptName(), AI() ? "AI" : "Player"));
		Log(TString(""));
	}

	if (m_pNavMeshBlocker)
		m_pNavMeshBlocker->ManagedTick(this);

	TickScript(params);











	if (0) {}
	if (Mtx_GetPosition().y < -25000.0f)
	{
		Warning(WARNING_Programming, TString("Character %s of type %s, mesh %s, id %d seems to have fallen outside the world!", m_instanceName.ToString().GetBufPtr(), GetScriptName(), m_meshSpec.m_file.GetFile(REMOVE_EXT), id));
		TGO::Object_Delete(this);
	}




	ASSERT(!Disabled());

	if (Inventory())
		Inventory()->Tick(params.elapsed);










	IObject::Tick(params);

	ResetPhysics(params);




	TVector animTranslation = pScriptData->physical.lastMotion;
	pScriptData->physical.queuedMotion += animTranslation;

	ASSERTMSG((GetVelocity()).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", GetVelocity().x, GetVelocity().y, GetVelocity().z, __LINE__, __FILE__));
	HandleCharacterBumping(params.elapsed);

	TTimerManager::PushTimer(__FILE__, __LINE__, "TickPhysicsController");
	if (m_pPhysicsControl)
		TickPhysicsController(params.elapsed);
	TTimerManager::PopTimer(__FILE__, __LINE__);


	TTimerManager::PushTimer(__FILE__, __LINE__, "MiscPhysics");
	TickPhysics(params);
	TTimerManager::PopTimer(__FILE__, __LINE__);

	TickDialog();

	AnimateHead(params.elapsed);

	TickDeath(params.elapsed);



	if (m_health.current <= 0.0f)
	{
		if (m_pMesh)
			m_pMesh->m_updateIK = false;
	}

	if (!pState)
	{
		ASSERTMSG((GetVelocity()).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", GetVelocity().x, GetVelocity().y, GetVelocity().z, __LINE__, __FILE__));
		return;
	}











	if (m_pTriggerWhenStunned && pState->pLocals->isStunned && pState->IsCurCategory(14, 17))
	{
		SendTrigger(m_pTriggerWhenStunned, false);
		m_pTriggerWhenStunned = NULL;
	}



	if (m_timeToTargetScale != 0.0f)
	{
		float scale = Render_GetScale();
		if (m_timeToTargetScale <= params.elapsed)
		{

			scale = m_targetScale;
			m_timeToTargetScale = 0.0f;
		}
		else
		{
			float percent = params.elapsed / m_timeToTargetScale;
			scale += percent * (m_targetScale - scale);
			m_timeToTargetScale -= params.elapsed;
		}
		Render_SetScale(scale);
	}


	DoIK_Tick(params);


	TVector diff1 = m_renderOffsetIntendedPosition - m_renderOffsetPosition;
	TVector diff2 = m_idleOffsetPositionTarget - m_idleOffsetPositionCurrent;

	if (diff1.LengthSquared() > 0.001f || diff2.LengthSquared() > 0.001f)
	{
		float standardExponent = params.elapsed / 0.01f;

		float pow_standard = 1.0f;
		float pow_exp = 1.0f;

		if (standardExponent != 0.0f)
			pow_standard = pow(0.5f, standardExponent);
		if (pState->IsCurCategory(21))
		{
			float exponent = params.elapsed / 0.05f;
			pow_exp = pow(0.5f, exponent);
		}
		else
			pow_exp = pow_standard;

		m_renderOffsetPosition.x += diff1.x * (1.0f - pow_standard);
		m_renderOffsetPosition.y += diff1.y * (1.0f - pow_exp);
		m_renderOffsetPosition.z += diff1.z * (1.0f - pow_standard);

		m_idleOffsetPositionCurrent.x += diff2.x * (1.0f - pow_standard);
		m_idleOffsetPositionCurrent.y += diff2.y * (1.0f - pow_exp);
		m_idleOffsetPositionCurrent.z += diff2.z * (1.0f - pow_standard);
	}
	else
	{
		m_renderOffsetPosition = m_renderOffsetIntendedPosition;
		m_idleOffsetPositionCurrent = m_idleOffsetPositionTarget;
	}

	for (int i = 0; i < 4; i++)
	{

		if (m_scriptInterpCurrent[i] < m_scriptInterpTarget[i])
		{
			m_scriptInterpCurrent[i] += m_scriptInterpDelta[i] * params.elapsed;
			if (m_scriptInterpCurrent[i] > m_scriptInterpTarget[i])
				m_scriptInterpCurrent[i] = m_scriptInterpTarget[i];
		}
		else if (m_scriptInterpCurrent[i] > m_scriptInterpTarget[i])
		{
			m_scriptInterpCurrent[i] -= m_scriptInterpDelta[i] * params.elapsed;
			if (m_scriptInterpCurrent[i] < m_scriptInterpTarget[i])
				m_scriptInterpCurrent[i] = m_scriptInterpTarget[i];
		}
	}


	if (m_StunCurrentPoints >= 0.0f)
	{

		if (m_StunCurrentPoints < m_StunMaxPoints)
		{
			m_StunCurrentPoints += m_StunRegenRate * params.elapsed;


			if (m_StunCurrentPoints > m_StunMaxPoints)
				m_StunCurrentPoints = m_StunMaxPoints;
		}
	}

	ASSERTMSG((GetVelocity()).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", GetVelocity().x, GetVelocity().y, GetVelocity().z, __LINE__, __FILE__));
}

// Has no effect: nothing adds to the bump list, and the overlap test always returns false.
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
// Starts the death fade once the delay after dying has passed. With a delay of -1 it never starts.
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
// Runs the queued scripts whose delay has run out, and removes them from the queue.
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
// Counts down to playing the buffered dialog line, and separately to forgetting the last attack item that hit.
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

// FUNCTION: SHH 0x10583d80 ?At@?$TArray@U?$TArray@H@@@@QAEAAU?$TArray@H@@H@Z
// FUNCTION: SHH 0x10583e70 ?Add@?$TArray@U?$TArray@H@@@@QAEHABU?$TArray@H@@@Z
// FUNCTION: SHH 0x10584030 ?Expand@?$TArray@U?$TArray@H@@@@AAEXH@Z
// FUNCTION: SHH 0x105840d0 ?MoveToNewBuffer@?$TArray@U?$TArray@H@@@@AAEXXZ
// FUNCTION: SHH 0x10584150 ?SetAllocLength@?$TArray@U?$TArray@H@@@@QAEXH@Z
// FUNCTION: SHH 0x105842b0 ?Allocate@?$TArray@U?$TArray@H@@@@CAPAU?$TArray@H@@H@Z
// FUNCTION: SHH 0x10584300 ??$UninitializedCopy@PAU?$TArray@H@@PAU1@@opt@@YAXPAU?$TArray@H@@00@Z
// FUNCTION: SHH 0x105843c0 ?Erase@?$TArray@U?$TArray@H@@@@QAEXPAU?$TArray@H@@0@Z
// FUNCTION: SHH 0x105844e0 ??$Move@PAU?$TArray@H@@PAU1@@opt@@YAXPAU?$TArray@H@@00@Z











// FUNCTION: SHH 0x10583c20 ?Remove@?$TArray@UTDelayedScript@@@@QAE_NH@Z

// FUNCTION: SHH 0x10583c90 ?At@?$TArray@UTDelayedScript@@@@QAEAAUTDelayedScript@@H@Z

