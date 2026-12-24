// include: c:\slayer\PC
#include "ScriptCharacter.h"
#include "CharScriptImplement.h"
#include "StdDynArray.hpp"
#include "../../GScriptCore/Style.h"
#include "../IInstancePtr.hpp"
#include "GO.h"
#include "ICharacter.h"
#include "GameCharState.h"
#include "TargetFinder.h"
#include "ICameraAnim.h"
#include "TargetProspect.h"
#include "StdTime.h"
#include "StdAssert.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "./PC/StdMathMatrix_pc.hpp"
#include "GCharGrappling.h"
#include "AIBrain.h"
#include "AI.h"
#include "../AITools.h"
#include "ILetterBox.h"
#include "TargetHoming.h"
#include "AttackTable.h"
#include "ScriptSequenceEditor.h"
#include "../TGameFacialAnimation.h"
#include "../../GMesh/GMAnimMeshAHO.h"
#include "../AIAttributes.h"
#include "CharacterInventory.h"
#include "IPickup.h"
#undef GetObject

#include "Slayer\standard\StdBitField.h"
#include "../AIAttackMgr.h"
#include "AIMgr.h"
#include "../AIPathFinder.h"
#include "CameraPriorityNames.h"
#include "CameraDebugModes.h"
#include "CharTickEventTypeNames.h"
#include "CharLoadEventTypeNames.h"
#define GTARGETMODE_COMBAT 0
















// Stores the index of the return sequence for interactive meshes (IMS). Nothing in the game uses it.
void scripting::TScriptCharacter::SetIMSReturnSeq(short retSeq) // FUNCTION: SHH 0x105a1f40
{
	imsReturnSeq = retSeq;
}
// Returns the index of the return sequence that SetIMSReturnSeq() stored.
short scripting::TScriptCharacter::GetIMSReturnSeq() // FUNCTION: SHH 0x105a1f60
{
	return imsReturnSeq;
}

// Names the facial animations for eyeballs, brows, eyes, mouth and head. Call it in define_classinfo only.
void scripting::TScriptCharacter::FacialAnimation_Setup(const char* EyeBalls, const char* EyeBrows, const char* Eyes, const char* Mouth, const char* Head) // FUNCTION: SHH 0x105a1f80
{


	ASSERTMSG((IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->bDisablePrecache) || IStandard->base.pIF->pRes->IsDebugLockEnabled() || IStandard->base.pIF->pRes->IsPackMode() || IStandard->base.pIF->pRes->IsPreCaching(), "FacialAnimation_Setup must now be called in define_classinfo.");

	m_classInfo->m_facialAnims[0] = EyeBalls;
	m_classInfo->m_facialAnims[1] = EyeBrows;
	m_classInfo->m_facialAnims[2] = Eyes;
	m_classInfo->m_facialAnims[3] = Mouth;
	m_classInfo->m_facialAnims[4] = Head;


}
// Names the joints that head tracking uses for this character class.
void scripting::TScriptCharacter::FacialAnimation_SetupHeadTracking(const char* SightJoint, const char* HeadJoint, const char* LeftShoulder, const char* RightShoulder) // FUNCTION: SHH 0x105a20e0 // Pending comparison with the retail body.
{
	m_classInfo->m_headbone = HeadJoint;
	m_classInfo->m_sightbone = SightJoint;
	m_classInfo->m_lshoulderbone = LeftShoulder;
	m_classInfo->m_rshoulderbone = RightShoulder;
}




// Returns true if head tracking is on and has a target, unless it is blocked.
bool scripting::TScriptCharacter::IsHeadTracking() // FUNCTION: SHH 0x105a2130
{
	return m_owner->GetFA().GetHeadTrackOn() && m_owner->GetFA().IsHeadTrackEnabled() && !m_owner->GetFA().IsHeadTrackBlocked() && m_owner->GetFA().HasATarget();
}
// Returns true if head tracking has a target but is blocked. Nothing sets the blocked state.
bool scripting::TScriptCharacter::IsHeadTrackingOutOfAngleRange() // FUNCTION: SHH 0x105a21e0
{
	return m_owner->GetFA().GetHeadTrackOn() && m_owner->GetFA().IsHeadTrackEnabled() && m_owner->GetFA().HasATarget() && m_owner->GetFA().IsHeadTrackBlocked();
}

// Fills in homing data from an attack table entry, so that the attacker turns towards the target.
void scripting::TScriptCharacter::L_SetupHomingFromAttack(THoming& homing, int idTarget, const TAttackEntry* pInfo, int boneIndex) // FUNCTION: SHH 0x105a2290
{
	homing.idTarget = idTarget;
	homing.m_homeTime = pInfo->aiTrans.homing.nTicks * TTickTime::m_tickTime;
	homing.nDegsOffset = pInfo->aiTrans.homing.offset * 360 / 256;
	homing.nDegsPerSec = pInfo->aiTrans.homing.degreesPerSecond;
	homing.boneIndex = boneIndex;
	homing.priority = 5;
}
// Copies the homing data of an interaction and aims it at the selected interaction prospect.
void scripting::TScriptCharacter::L_SetupHomingFromInteraction(THoming& out, const TGCharInteraction* pRec) // FUNCTION: SHH 0x105a2310
{
	out = pRec->homing;

	TTargetFinder* pTargeter = m_scriptData->m_pTargetFinder;
	out.idTarget = pTargeter->GetProspectId(1, m_scriptData->m_pTargetFinder->m_Search);
}


















// Returns the character that this one is targeting, or NULL. An AI-controlled character uses the enemy chosen
// by its AI, any other one the result of its target finder.
ICharacter* scripting::TScriptCharacter::L_Target() // FUNCTION: SHH 0x105a23a0
{

	if (m_owner->IsAIControlled() && m_owner->GetAI())

		return m_owner->GetAI()->Enemy();


	ICharacter* pTarget = rtti_cast<ICharacter>(TGO::GetObject(m_scriptData->m_pTargetFinder->GetTarget(), false));

	return pTarget;
}
// Converts a facing number into degrees. Each step is 45 degrees, clockwise from straight ahead.
float scripting::TScriptCharacter::L_EnumToFacing(const int facing) // FUNCTION: SHH 0x105a2420
{
	return static_cast<float>(facing * 45.0);
}
// Returns true if a direction lies in an arc around angleCenter degrees, measured clockwise from the facing.
bool scripting::TScriptCharacter::L_Target_IsInAngle(const TVector& targetDir, float angleCenter, float angleRange) // FUNCTION: SHH 0x105a2440
{
	float half = angleRange * 0.5;
	float minAngle = angleCenter - half;
	float maxAngle = angleCenter + half;
	float ownerAngle = MATan(m_owner->Mtx_GetWorld().rz.x, m_owner->Mtx_GetWorld().rz.z) * 57.29578f;
	float angle = ownerAngle - MATan(targetDir.x, targetDir.z) * 57.29578f;

	while (angle > maxAngle)
		angle -= 360.0;
	while (angle < minAngle)
		angle += 360.0;

	return minAngle <= angle && maxAngle >= angle;
}
// Returns true if pChar stands in the given arc, measured from the direction the target is facing.
bool scripting::TScriptCharacter::L_Target_IsFacing(ICharacter* pChar, const TVector& targetPos, const TVector& targetFacing, float angleCenter, float angleRange) // FUNCTION: SHH 0x105a2630
{
	float half = angleRange * 0.5;
	float minAngle = angleCenter - half;
	float maxAngle = angleCenter + half;

	TVector toChar = pChar->Mtx_GetPosition() - targetPos;
	float charAngle = MATan(toChar.x, toChar.z) * 57.29578f;
	float facingAngle = MATan(targetFacing.x, targetFacing.z) * 57.29578f;
	float angle = charAngle - facingAngle;

	while (angle > maxAngle)
		angle -= 360.0;
	while (angle < minAngle)
		angle += 360.0;

	return minAngle <= angle && maxAngle >= angle;
}
// Returns true if the target lies in the given arc around the direction pChar intends to face.
bool scripting::TScriptCharacter::L_Target_IsInIntendedAngle(ICharacter* pChar, const TVector& targetPos, float angleCenter, float angleRange) // FUNCTION: SHH 0x105a2860
{
	float half = angleRange * 0.5;
	float minAngle = angleCenter - half;
	float maxAngle = angleCenter + half;


	TVector toTarget = targetPos - pChar->Mtx_GetPosition();
	const TVector& intendedDir = pChar->m_intendedFacingDir;

	float targetAngle = MATan(toTarget.x, toTarget.z) * 57.29578f;
	float intendedAngle = MATan(intendedDir.x, intendedDir.z) * 57.29578f;
	float angle = targetAngle - intendedAngle;

	while (angle > maxAngle)
		angle -= 360.0;
	while (angle < minAngle)
		angle += 360.0;

	return minAngle <= angle && maxAngle >= angle;
}
// Checks horizontal and vertical distance. Bits 30 and 31 of targetable waive the minimum and maximum range.
bool scripting::TScriptCharacter::L_Target_IsInRange(const TVector& targetPos, float distMin, float distMax, float vertMin, float vertMax, int targetable) // FUNCTION: SHH 0x105a2aa0
{


	TVector diff = targetPos - m_owner->Mtx_GetPosition();
	float yDist = diff.y;

	diff.y = 0.0f;
	float xzDistSq = diff.LengthSquared();



	if (vertMin <= yDist && vertMax >= yDist)
	{
		float minRangeSq = distMin * distMin;
		float maxRangeSq = distMax * distMax;

		if (xzDistSq < minRangeSq && !(targetable & 0x40000000))
			return false;

		if (xzDistSq > maxRangeSq && !(targetable & 0x80000000))
			return false;

		return true;
	}

	return false;
}
// Returns true if the prospect is a character that is knocked down, on its back or face down.
bool scripting::TScriptCharacter::L_Target_IsOnGround(const TGTargetProspect* pProspect) // FUNCTION: SHH 0x105a2b90
{


	ASSERT(pProspect != NULL);

	if (pProspect->type == GTARGETTYPE_CHARACTER)
	{
		ICharacter* pCharacter = static_cast<ICharacter*>(TGO::GetObject(pProspect->id, false));

		if (pCharacter)
		{
			return pCharacter->pState->IsCurCategory(_sqcat_knockdown, _sqcat_knockedfacedown);
		}
	}

	return false;
}
// Returns true if a point is within the distance (0 = any) and inside the character's or its head's view arc.
bool scripting::TScriptCharacter::L_Target_IsInRange(const TVector& targetPos, float angleCenter, float angleRange, float distance, bool useHeadDirection) // FUNCTION: SHH 0x105a2c50
{


	TVector diff = targetPos - m_owner->Mtx_GetPosition();
	diff.y = 0.0f;

	if (distance <= 0.0 || diff.LengthSquared() < distance * distance)

		return m_owner->VectorInFOVForScript(targetPos, angleCenter, angleRange, useHeadDirection);


	return false;
}
// Returns the enemy's homing bone that is nearest to pChar horizontally, or -1. Also outputs the distance.
short scripting::TScriptCharacter::L_GetClosestHomingBone(ICharacter* pChar, ICharacter* pEnemy, float& closestDistHoriz, float& closestDeltaY) // FUNCTION: SHH 0x105a2ce0
{
	short bone = -1;

	closestDistHoriz = FLT_MAX;
	closestDeltaY = FLT_MAX;


	for (int i = 0; i < pEnemy->pState->NumHomingBones(); i++)
	{
		short idx = pEnemy->pState->GetHomingBones().At(i);
		TMatrix4 boneWorld;

		if (pEnemy->GetBoneWorldMatrixByIndex(idx, boneWorld))
		{
			float boneDist = (boneWorld.rl - pChar->Mtx_GetPosition()).LengthHoriz();

			if (boneDist < closestDistHoriz)
			{
				closestDistHoriz = boneDist;
				closestDeltaY = pChar->Mtx_GetPosition().y - pEnemy->Mtx_GetPosition().y;
				bone = idx;
			}
		}
	}

	return bone;
}
// Returns this character's homing bone that is nearest to the given character, or -1.
int scripting::TScriptCharacter::GetNearestHomingBone(int target) // FUNCTION: SHH 0x105a2e20 // Verify locals and character lookup.
{
	ICharacter* pTarget = rtti_cast<ICharacter>(TGO::GetObject(target, false));

	if (pTarget)
	{
		float closestDeltaY;
		float closestDistHoriz;
		return L_GetClosestHomingBone(pTarget, m_owner, closestDistHoriz, closestDeltaY);
	}

	return -1;
}

// Tests an attack against one target: its type, animation category, class, angle and range. On the way it fills
// in the transition's ranges and the homing that brings the attacker to the target.
bool scripting::TScriptCharacter::L_CheckAttack(TAITrans& trans, ICharacter* pChar, const TAttackEntry* pInfo, const TGTargetProspect* pProspect, float boostRange, float overrideMinRange, const TIDString& pTargetBone, int targetable) // FUNCTION: SHH 0x105a2e80
{


	ASSERTMSG(pProspect->type != GTARGETTYPE_NONE, "Internal Error - Target Type is NONE.");


	IObject* pTarget = TGO::GetObject(pProspect->id, false);

	if (!pTarget)
	{
		if (IStandard->base.pIF->pDynamicParams->logTransInfo)
			Log("Invalid Target.");
		return false;
	}

	short boneIndex = -1;

	if (IStandard->base.pIF->pDynamicParams->logTransInfo)
	{
		if (IStandard->base.pIF->pDynamicParams->logTransInfo)
			Log(TString("Checking Attack against: %s", pTarget->GetScriptName()));
	}

	ICharacter* pTargetChar = 0;
	TVector targetPos;
	if (pProspect->type & GTARGETTYPE_CHARACTER)
	{
		pTargetChar = static_cast<ICharacter*>(pTarget);
		targetPos = pTargetChar->GetAimAtPosition();
	}
	else
	{
		targetPos = pTarget->Mtx_GetPosition();
	}

	bool bIsAI = pChar->IsAIControlled();

	if (pTarget)
	{
		if ((pProspect->type & GTARGETTYPE_BREAKABLE) && !(pInfo->flags & 0x2000000))
		{
			if (IStandard->base.pIF->pDynamicParams->logTransInfo)
				Log("We won't target the nearbye breakable because this move not flagged as 'HitObjects'.");
			return false;
		}

		float angleCenter = static_cast<float>(pInfo->aiTrans.targetAngle * 360 / 256);
		float angleRange = static_cast<float>(pInfo->aiTrans.arcLength);
		float enemyFacingAngle = static_cast<float>(pInfo->aiTrans.enemyFacingAngle * 360 / 256);
		float enemyFacingRange = static_cast<float>(pInfo->aiTrans.facingArcLength);
		float minRange = static_cast<float>(pInfo->aiTrans.minRange);
		if (!bIsAI)
			minRange = static_cast<float>(pInfo->aiTrans.minPlayerRange);
		if (overrideMinRange >= 0.0f)
			minRange = overrideMinRange;
		float maxRange = static_cast<float>(pInfo->aiTrans.maxRange) + boostRange;
		float minVRange = static_cast<float>(pInfo->aiTrans.minVRange);
		float maxVRange = static_cast<float>(pInfo->aiTrans.maxVRange);
		if (minVRange == 0.0f && maxVRange == 0.0f)
		{
			minVRange = -32.0f;
			maxVRange = 68.0f;
		}

		if (boostRange > 0.0f || !pTargetChar || pInfo->enemyCategories.IsZero() || pInfo->enemyCategories.IsSet(pTargetChar->pState->CurCategoryWithOverrides()))
		{
			if (!pTargetChar || pInfo->notEnemyCategories.IsZero() || !pInfo->notEnemyCategories.IsSet(pTargetChar->pState->CurCategoryWithOverrides()))
			{
				TVector targetFacing = pTarget->Mtx_GetWorld().rz;

				bool bInAngle;
				if (targetable & 4)
				{
					bInAngle = L_Target_IsInIntendedAngle(pChar, targetPos, angleCenter, angleRange);
				}
				else
				{
					const TVector& charPos = pChar->Mtx_GetPosition();
					TVector toTarget(targetPos.x - charPos.x, targetPos.y - charPos.y, targetPos.z - charPos.z);
					bInAngle = L_Target_IsInAngle(toTarget, angleCenter, angleRange) && L_Target_IsFacing(pChar, targetPos, targetFacing, enemyFacingAngle, enemyFacingRange);
				}

				if (pTargetChar && !pTargetChar->CanBeATarget())
					bInAngle = false;

				if (bInAngle)
				{
					bool bInBaseRange = L_Target_IsInRange(targetPos, minRange, static_cast<float>(pInfo->aiTrans.maxRange), minVRange, maxVRange, targetable);
					const TVector& charPos = pChar->Mtx_GetPosition();
					TVector toTarget(targetPos.x - charPos.x, targetPos.y - charPos.y, targetPos.z - charPos.z);
					float distHorizSq = toTarget.LengthHorizSquared();

					if (pTargetChar)
					{
						if (pTargetChar && pTargetChar->pState->NumHomingBones() != 0)
						{
							float closestDistHoriz;
							float closestDeltaY;
							short bone = L_GetClosestHomingBone(pChar, pTargetChar, closestDistHoriz, closestDeltaY);
							if (bone != -1)
							{
								if (closestDeltaY < maxVRange && closestDeltaY > minVRange && closestDistHoriz > minRange && closestDistHoriz < maxRange)
									trans.bValidRange = true;
								else
									trans.bValidRange = false;

								distHorizSq = closestDistHoriz * closestDistHoriz;
								bInBaseRange = (closestDistHoriz <= static_cast<float>(pInfo->aiTrans.maxRange));
								boneIndex = bone;
							}
							else
							{






























































								ASSERTMSG(bone != -1, "WTF? This should never happen!");
								trans.bValidRange = false;
								bInBaseRange = false;
							}
						}
						else
						{
							trans.bValidRange = L_Target_IsInRange(targetPos, minRange, maxRange, minVRange, maxVRange, targetable);
						}

						if (bInBaseRange && pTargetChar->pState->IsCurCategory(7) && pTargetChar->pState->m_pScriptData->m_pTargetHomer->IsHoming())
							bInBaseRange = false;
					}
					else
					{
						trans.bValidRange = L_Target_IsInRange(targetPos, minRange, maxRange, minVRange, maxVRange, targetable);
					}

					trans.minRange = minRange;
					trans.maxRange = maxRange;
					trans.minVertRange = minVRange;
					trans.maxVertRange = maxVRange;

					if (trans.bValidRange)
					{
						L_SetupHomingFromAttack(trans.homing, pProspect->id, pInfo, boneIndex);
					}

					trans.homing.distance = -1;
					bool bForceScoot = pInfo->enemyCategories.IsSet(17, 14);
					if (pInfo->aiTrans.homing.scootDistance >= 0 && bInBaseRange)
					{
						float distHoriz = sqrtf(distHorizSq);
						if (bIsAI || bForceScoot || (pInfo->flags & 0x80000) || distHoriz > static_cast<float>(pInfo->aiTrans.homing.scootDistance))
						{
							trans.homing.distance = pInfo->aiTrans.homing.scootDistance;
							if (pInfo->aiTrans.homing.maxScootMove >= 0)
							{
								float delta = distHoriz - static_cast<float>(trans.homing.distance);
								float excess = ((delta < 0.0f) ? -delta : delta) - static_cast<float>(pInfo->aiTrans.homing.maxScootMove);
								if (delta > static_cast<float>(pInfo->aiTrans.homing.maxScootMove))
								{
									trans.homing.distance += static_cast<short>(excess);
								}
								else if (delta < static_cast<float>(-pInfo->aiTrans.homing.maxScootMove))
								{
									trans.homing.distance -= static_cast<short>(excess);
								}
							}
						}
					}

					if (trans.bValidRange && bInAngle)
					{
						if (pTargetChar && !pInfo->enemyClasses.IsEmpty())
						{
							bool bClassMatch = false;
							TArray<TString> dList;
							pInfo->enemyClasses.GetDelimited(dList, ',', false);
							for (int i = 0; i < dList.Length() && !bClassMatch; ++i)
							{
								for (int j = 0; j < pTargetChar->m_script->GetClassificationList().Length() && !bClassMatch; ++j)
								{
									if (StrICmp(*pTargetChar->m_script->GetClassificationList().At(j), *dList.At(i)) == 0)
										bClassMatch = true;
								}
							}
							if (!bClassMatch)
							{
								if (IStandard->base.pIF->pDynamicParams->logTransInfo)
									Log(TString("This move has the requirement that the enemy be of type: %s. However, the enemy is a %s.", *pInfo->enemyClasses, pTargetChar->GetScriptName()));
								return false;
							}
						}

						if (bInAngle)
							return true;
					}
					else
					{
						if (IStandard->base.pIF->pDynamicParams->logTransInfo)
							Log("This is a player controlled character and the move is not in range.");
						return false;
					}
				}

				if (!bInAngle)
				{
					if (IStandard->base.pIF->pDynamicParams->logTransInfo)
						Log(TString("The target is not in the specified facing direction %.2f and fov %.2f.", angleCenter, angleRange));
					return false;
				}
			}
		}
		else
		{
			if (!pInfo->enemyCategories.IsZero() && !pTargetChar->pState->IsCurCategory(pInfo->enemyCategories))
			{
				if (IStandard->base.pIF->pDynamicParams->logTransInfo)
					Log("The attack table has enemy category requirements which don't match the enemy's category, so we can't do this move.");
				return false;
			}
			if (!pInfo->notEnemyCategories.IsZero() && pTargetChar->pState->IsCurCategory(pInfo->notEnemyCategories))
			{
				if (IStandard->base.pIF->pDynamicParams->logTransInfo)
					Log("The attack table has NOT enemy category requirements which match the enemy's category, so we can't do this move.");
				return false;
			}
		}
	}

	return false;
}














// Converts a tick of one sequence into the tick at the same relative position of another, so that a blend
// between two looping sequences stays in step.
int scripting::TScriptCharacter::GetSeemlessTweenFrame(int animFrame, TSequence* from, TSequence* to) // FUNCTION: SHH 0x105a45d0
{
	ASSERTMSG(from, "No from sequence for GetSeemlessTweenFrame.");
	ASSERTMSG(to, "No to sequence for GetSeemlessTweenFrame.");

	if (!from || !to)
		return 0;

	animFrame %= from->GetAnimTicks();
	return static_cast<int>(static_cast<float>(animFrame) / static_cast<float>(from->GetAnimTicks()) * to->GetAnimTicks());
}
// Returns true during a scripted goto or a cinematic, or while the letterbox bars are closing or closed.
bool scripting::TScriptCharacter::CinematicMode() // FUNCTION: SHH 0x105a4770
{
	if (m_owner->ExecutingGoto(0))
		return true;

	return m_owner->Cine_IsPlaying() || static_cast<ILetterBox*>(ILetterBox::GetSingleton())->IsClosed();
}
// Returns true while a cinematic moves the character along a spline.
bool scripting::TScriptCharacter::OnSpline() // FUNCTION: SHH 0x105a47e0
{
	return m_owner->Cine_IsOnSpline();
}
// Overrides blend time, start frame and animation speed while blending for the next Trans(). -1 = keep.
void scripting::TScriptCharacter::ForceTransParameters(int forceTween, int forceSkip, float forceAnimSpeed) // FUNCTION: SHH 0x105a4810 // Pending comparison with the retail body.
{
	if (!m_scriptData || !m_scriptData->pState) return;
	m_scriptData->pState->m_iForceTweenTime = forceTween;
	m_scriptData->pState->m_iForceSkipTime = forceSkip;
	m_scriptData->pState->m_iForceTweenAnimSpeed = forceAnimSpeed;
}
void scripting::TScriptCharacter::AI_ClearCurrentTransList() // FUNCTION: SHH 0x105a4870 // Pending comparison with the retail body.
{
	m_scriptData->pState->ClearCurrentTransList();
}
// Starts a transition to a sequence by index, using and then clearing any ForceTransParameters() override.
void scripting::TScriptCharacter::Trans(short seqIndex, int tween, int skip, float tweenAnimSpeed, bool allowTransToSelf) // FUNCTION: SHH 0x105a4890
{
	if (seqIndex < 0)
		return;


	if (m_scriptData->pState->m_iForceTweenTime != -1)
	{
		tween = m_scriptData->pState->m_iForceTweenTime;
		m_scriptData->pState->m_iForceTweenTime = -1;
	}
	if (m_scriptData->pState->m_iForceSkipTime != -1)
	{
		skip = m_scriptData->pState->m_iForceSkipTime;
		m_scriptData->pState->m_iForceSkipTime = -1;
	}
	if (m_scriptData->pState->m_iForceTweenAnimSpeed != -1.0f)
	{
		tweenAnimSpeed = m_scriptData->pState->m_iForceTweenAnimSpeed;
		m_scriptData->pState->m_iForceTweenAnimSpeed = -1.0f;
	}

	ExecuteTransition(seqIndex, tween, skip, 0, 6, tweenAnimSpeed, false, allowTransToSelf);
}








// Starts a transition to a sequence by name. An unknown name raises an assertion and nothing is played.
void scripting::TScriptCharacter::TransByName(const char* name, int tween, int skip, float tweenAnimSpeed, bool allowTransToSelf) // FUNCTION: SHH 0x105a4980
{
	if (TSequence* seq = FindSequence(name))
		Trans(seq->GetSeqIndex(), tween, skip, tweenAnimSpeed, allowTransToSelf);
	else
		ASSERTMSG(NULL, TErrorString("Cannot find sequence %s", name));
}
int scripting::TScriptCharacter::Sequence_GetTick(int slot) // FUNCTION: SHH 0x105a4a60
{
	return static_cast<int>(m_frameManagers[slot].GetFrame());
}
int scripting::TScriptCharacter::Target_Sequence_GetTick(int optionalID, int slot) // FUNCTION: SHH 0x105a4a90
{
	ICharacter* pTarget = 0;

	if (optionalID <= 0)
		pTarget = L_Target();
	else
		pTarget = rtti_cast<ICharacter>(TGO::GetObject(optionalID, false));

	if (!pTarget)
		return 0;

	return static_cast<int>(pTarget->m_script->m_frameManagers[slot].GetFrame());
}

// Returns the ticks left in a blend as a negative number if the blend freezes the animation, else the tick.
int scripting::TScriptCharacter::Sequence_GetTweenTick(int slot) // FUNCTION: SHH 0x105a4b00
{
	return GetTweenTick(slot);
}
// Returns the current position in the slot's sequence in seconds.
float scripting::TScriptCharacter::Sequence_GetTime(int slot) // FUNCTION: SHH 0x105a4b20
{
	return m_frameManagers[slot].GetTime();
}
// Returns how many seconds the slot's sequence has run, loops included; a blend that freezes it doesn't count.
float scripting::TScriptCharacter::Sequence_GetTotalElapsed(int slot) // FUNCTION: SHH 0x105a4b50
{
	return m_frameManagers[slot].GetTotalElapsed();
}
// Returns the last frame of the sequence in the slot.
int scripting::TScriptCharacter::Sequence_GetLength(int slot) // FUNCTION: SHH 0x105a4b80
{
	return m_frameManagers[slot].GetLastFrame();
}
// Returns the first frame of the animation played by the slot's sequence.
int scripting::TScriptCharacter::Anim_GetFirstFrame(int slot) // FUNCTION: SHH 0x105a4bb0
{
	return GetAnimFirstFrame(slot);
}
// Returns the last frame of the animation played by the slot's sequence.
int scripting::TScriptCharacter::Anim_GetLastFrame(int slot) // FUNCTION: SHH 0x105a4bf0
{
	return GetAnimLastFrame(slot);
}
int scripting::TScriptCharacter::GetAnimationLastFrame(int seqIndex) // FUNCTION: SHH 0x105a4c40
{
	const TSequenceMapping& seqMap = m_mySequences.At(seqIndex);

	return seqMap.GetSequence()->GetLastAnimFrame();

}
// Returns the animation frame that corresponds to the current tick of the slot's sequence.
int scripting::TScriptCharacter::Anim_GetTick(int slot) // FUNCTION: SHH 0x105a4ca0
{
	return GetAnimTick(slot);
}
// Returns the animation time that corresponds to the current time of the slot's sequence.
float scripting::TScriptCharacter::Anim_GetTime(int slot) // FUNCTION: SHH 0x105a4cc0
{
	return GetSeqPtrAtSlot(slot)->GetRemappedAnimationTime(m_frameManagers[slot].GetTime());
}

// Targets the nearest other character within 600 units, or none. Given an ID, that character targets itself.
bool scripting::TScriptCharacter::Target_ForceUpdate(int id) // FUNCTION: SHH 0x105a4d20
{
	TTargetFinder* pFinder;
	ICharacter* pChar = 0;
	if (id != 0)
	{
		pChar = rtti_cast<ICharacter>(TGO::GetObject(id, false));






		ASSERT(pChar != NULL);
		if (pChar)
			pFinder = pChar->m_script->m_scriptData->m_pTargetFinder;
	}
	else
	{
		pChar = m_owner;
		pFinder = m_scriptData->m_pTargetFinder;
	}
	TArray<IObject*> dObjects;
	TGO::List_GetNearObject(dObjects, TProximity(pChar->Mtx_GetPosition(), 600.0f, 60.0f), ICharacter::GetClassScriptDef(), true, (unsigned int)-1, false);
	if (dObjects.Length() != 0)
	{
		float closestDist = 3.402823466e+38f;
		int closestID = 0;
		for (int i = 0; i < dObjects.Length(); i++)
		{
			if (dObjects[i] != m_owner)
			{
				float distSq = (dObjects[i]->Mtx_GetPosition() - pChar->Mtx_GetPosition()).LengthHorizSquared();
				if (distSq < closestDist)
				{
					closestDist = distSq;
					closestID = dObjects[i]->GetID();
				}
			}
		}
		pFinder->SetTarget(closestID);
		return true;
	}
	return false;
}


























// Makes a target play the named sequence: the given character, or else the grapple partner, the current target
// or the stalk target. If the sequence is an attack, the target also homes in on its own target. Returns false
// if there is no enabled target, if it lacks the sequence, or if it must be targeting this character and is
// not.
bool scripting::TScriptCharacter::Target_Trans(const char* sequenceName, int tween, int skip, bool bTargetMustTargetUs, int optionalTargetID, float tweenAnimSpeed, bool allowTransToSelf, int slot) // FUNCTION: SHH 0x105a50e0
{
	if (ScriptFunc_GetStreamMode())
		return false;
	ICharacter* pTarget = 0;
	if (optionalTargetID <= 0)
	{
		pTarget = m_scriptData->m_grappleManager->GetPartner(0);
		if (!pTarget)
			pTarget = rtti_cast<ICharacter>(TGO::GetObject(m_scriptData->m_pTargetFinder->GetTarget(), false));
	}
	else
	{
		pTarget = rtti_cast<ICharacter>(TGO::GetObject(optionalTargetID, false));
		if (!pTarget)
			return false;
	}
	if (!pTarget)
	{
		pTarget = rtti_cast<ICharacter>(TGO::GetObject(GetStalkTarget(false), false));
		if (!pTarget)
			return false;
	}
	if (bTargetMustTargetUs)
	{
		ICharacter* pTargetTarget = rtti_cast<ICharacter>(TGO::GetObject(pTarget->pScriptData->m_pTargetFinder->GetTarget(), false));
		if (pTargetTarget != m_owner)
			return false;
	}
	if (pTarget->Disabled())
		return false;
	scripting::TSequence* pSequence = 0;
	pSequence = pTarget->m_script->FindSequence(sequenceName);
	if (!pSequence)
		return false;
	scripting::TScrSequenceInstanceData* pSequenceData = pTarget->m_script->GetSequenceData(pSequence->GetSeqIndex());
	if (m_scriptData->pState->IsCategory(pSequence, 7))
	{
		const TAttackEntry* pInfo = 0;
		pInfo = pTarget->m_script->m_attackTable[pSequenceData->tableIndex]->GetAttackEntry(pSequenceData->attackTableEntry);
		if (pInfo)
		{
			int idTarg = pTarget->pScriptData->m_pTargetFinder->GetTarget();
			if (idTarg != 0)
			{
				THoming homing;
				L_SetupHomingFromAttack(homing, idTarg, pInfo, -1);
























				ASSERTMSG(homing.idTarget != pTarget->GetID(), "func.Target_Trans() Targeting Self - Tell Michel.");
				pTarget->pScriptData->m_pTargetFinder->SetTarget(homing.idTarget);
				pTarget->pScriptData->m_pTargetHomer->LockOnTarget(homing);
			}
		}
	}
	if (false) // Original disabled branch for grapple reactor pending transition.
	{
		pTarget->m_script->m_pendingTransForGrappleReactor.m_seq = pSequence;
		pTarget->m_script->m_pendingTransForGrappleReactor.m_tweenTicks = tween;
		pTarget->m_script->m_pendingTransForGrappleReactor.m_skipTicks = skip;
		pTarget->m_script->m_pendingTransForGrappleReactor.m_shouldTransAfterTick = true;
		pTarget->m_script->m_pendingTransForGrappleReactor.m_tweenAnimSpeed = tweenAnimSpeed;
	}
	else
	{
		pTarget->m_script->ExecuteTransition(pSequence, tween, skip, slot, 6, tweenAnimSpeed, false, allowTransToSelf);
	}
	return true;
}










// Runs a script on the character's target after the given number of ticks. Does nothing without a target.
void scripting::TScriptCharacter::Target_ExecuteScript(const TIDString& script, int delayTicks) // FUNCTION: SHH 0x105a5480
{
	ICharacter* pTarget;
	TCharScriptData* pSave = m_scriptData; // RULE-EXCEPTION: R36, the PC build stores the script data pointer without reading it.

	pTarget = L_Target();
	if (pTarget)
		pTarget->ExecuteScript(script, TTickTime::TicksToTime(delayTicks), 0);
}
// Runs a script on this character after the given number of ticks.
void scripting::TScriptCharacter::ExecuteScript(const TIDString& ScriptName, int delayTicks) // FUNCTION: SHH 0x105a54e0 // Pending comparison with the retail body.
{
	m_owner->ExecuteScript(ScriptName, TTickTime::TicksToTime(delayTicks), 0);


}


// Returns the playback speed of the slot's animation, where 1 is normal speed.
float scripting::TScriptCharacter::Anim_GetSpeed(int slot) // FUNCTION: SHH 0x105a5530
{
	return m_frameManagers[slot].GetSpeed();
}



// Sets the playback speed of the slot's animation, where 1 is normal speed.
void scripting::TScriptCharacter::Anim_SetSpeed(float speed, int slot) // FUNCTION: SHH 0x105a5560
{
	ASSERT(speed > -1000.0f && speed < 1000.0f);
	m_frameManagers[slot].SetSpeed(speed);
}

// Sets the playback speed for another character. It asserts that it is not implemented, but still works.
void scripting::TScriptCharacter::Anim_SetTargetSpeed(int target, float speed, int slot) // FUNCTION: SHH 0x105a55d0
{
	ASSERTMSG(0, "Anim_SetTargetSpeed is not implemented yet.");

	ICharacter* pTarget = rtti_cast<ICharacter>(TGO::GetObject(target, false));
	ASSERT(pTarget);

	if (pTarget)

		pTarget->m_script->m_frameManagers[slot].SetSpeed(speed);


}
// Returns true if the slot has a sequence that is still blending in.
bool scripting::TScriptCharacter::SlotIsTweening(int slot) // FUNCTION: SHH 0x105a56e0
{
	ASSERT(slot >= 0 && slot < MaxSequences);

	if (m_sequences[slot] && m_frameManagers[slot].IsTweening())
		return true;

	return false;
}
// Returns true if the slot has a sequence that is blending out.
bool scripting::TScriptCharacter::SlotIsTweeningOut(int slot) // FUNCTION: SHH 0x105a5770
{
	ASSERT(slot >= 0 && slot < MaxSequences);

	if (m_sequences[slot] && m_frameManagers[slot].IsTweeningOut())
		return true;
	return false;
}
bool scripting::TScriptCharacter::CurSequence_IsCategory(unsigned int category, int slot) // FUNCTION: SHH 0x105a5800
{
	return CurSequence_IsCategories(TBitField<96>(category), slot);
}

// Returns true if the sequence in the slot (in any slot if negative) has at least one of the categories.
bool scripting::TScriptCharacter::CurSequence_IsCategories(const TBitField<96>& categories, int slot) // FUNCTION: SHH 0x105a5830
{
	return DoCategoryCheck(m_owner, categories, slot);
}

// Returns true if the target's sequence in the slot has the given category. A negative slot checks all of them,
// and an optional ID replaces the current target.
bool scripting::TScriptCharacter::Target_CurSequence_IsCategory(unsigned int category, int slot, int optionalID) // FUNCTION: SHH 0x105a5860
{
	return Target_CurSequence_IsCategories(TBitField<96>(category), slot, optionalID);
}
// Returns true if the sequence of the target, or of the given character, has at least one of the categories.
bool scripting::TScriptCharacter::Target_CurSequence_IsCategories(const TBitField<96>& categories, int slot, int optionalID) // FUNCTION: SHH 0x105a5890
{
	ICharacter* target = 0;
	if (!optionalID)
	{
		target = L_Target();
	}
	else
	{
		target = rtti_cast<ICharacter>(TGO::GetObject(optionalID, false));
	}

	return DoCategoryCheck(target, categories, slot);
}
// Tests a character's sequence in one slot, or in any slot if negative, for at least one of the categories.
bool scripting::TScriptCharacter::DoCategoryCheck(ICharacter* pTarget, const TBitField<96>& categories, int slot) // FUNCTION: SHH 0x105a58f0
{
	if (!pTarget)
		return false;

	if (slot < 0)
	{

		for (int i = 0; i < MaxSequences; ++i)
		{
			if (pTarget->m_script->m_sequences[i] && pTarget->m_script->m_scriptData->pState->IsCategory(pTarget->m_script->m_sequences[i], categories))
				return true;
		}
		return false;
	}
	else
	{




		ASSERT(slot >= 0);
		ASSERT(slot < MaxSequences);
		if (pTarget->m_script->m_sequences[slot] && pTarget->m_script->m_scriptData->pState->IsCategory(pTarget->m_script->m_sequences[slot], categories))
			return true;
	}
	return false;
}
// Returns true if the target, or the given character, is playing the sequence with this index in slot 0.
bool scripting::TScriptCharacter::Target_CurSequence_IsSeqIndex(short seqIndex, int optionalID) // FUNCTION: SHH 0x105a5a30
{


	ICharacter* pTarget = NULL;


	if (optionalID <= 0)
		pTarget = L_Target();
	else
		pTarget = rtti_cast<ICharacter>(TGO::GetObject(optionalID, false));

	if (pTarget)
	{
		if (pTarget->m_script->IsCurSequence(pTarget->m_script->GetSeqPtr(seqIndex)))
			return true;
	}

	return false;

}
// Returns true if the target, or the given character, is playing or changing to the named sequence.
bool scripting::TScriptCharacter::Target_CurSequence_Named(const char* name, int optionalID) // FUNCTION: SHH 0x105a5af0
{


	ICharacter* pTarget = NULL;


	if (optionalID <= 0)
		pTarget = L_Target();
	else
		pTarget = rtti_cast<ICharacter>(TGO::GetObject(optionalID, false));

	if (pTarget && StrICmp(pTarget->pState->NextSequence()->GetName(), name) == 0)
		return true;

	return false;
}
// Adds or removes categories on a character's slot 0 sequence. The given slot only has to be in use.
void scripting::TScriptCharacter::SetOrUnsetCatOverride(bool shouldSet, int targetID, const TBitField<96>& categories, int slot) // FUNCTION: SHH 0x105a5b90
{
	ICharacter* pTarget = rtti_cast<ICharacter>(TGO::GetObject(targetID, false));

	if (!pTarget)
	{
		return;
	}

	if (slot < 0) slot = 0;


	if (shouldSet)
	{
		pTarget->m_script->m_scriptData->pState->AddCatOverrideToSeq(pTarget->m_script->m_sequences[slot], categories);
	}
	else
	{
		pTarget->m_script->m_scriptData->pState->RemoveCatOverrideFromSeq(pTarget->m_script->m_sequences[slot], categories);
	}
	pTarget->UpdateLayerRule();
}
// Adds or removes one category on the sequence played by the target. Without an ID there must be a target.
void scripting::TScriptCharacter::Target_CurSequence_SetCategory(unsigned int category, bool bAdd, int optionalID, int slot) // FUNCTION: SHH 0x105a5ca0 // Verify the category temporary and virtual target lookup.
{

	SetOrUnsetCatOverride(bAdd, optionalID ? optionalID : L_Target()->GetID(), TBitField<96>(category), slot);
}
// Adds or removes categories on the sequence played by the target. Without an ID there must be a target.
void scripting::TScriptCharacter::Target_CurSequence_SetCategories(const TBitField<96>& categories, bool bAdd, int optionalID, int slot) // FUNCTION: SHH 0x105a5d00 // Verify the virtual target lookup.
{

	SetOrUnsetCatOverride(bAdd, optionalID ? optionalID : L_Target()->GetID(), categories, slot);
}
// Adds or removes one category on this character's slot 0 sequence. The given slot only has to be in use.
void scripting::TScriptCharacter::CurSequence_SetCategory(unsigned int category, bool bAdd, int slot) // FUNCTION: SHH 0x105a5d60
{
	SetOrUnsetCatOverride(bAdd, m_owner->GetID(), TBitField<96>(category), slot);

}
// Adds or removes categories on this character's slot 0 sequence. The given slot only has to be in use.
void scripting::TScriptCharacter::CurSequence_SetCategories(const TBitField<96>& categories, bool bAdd, int slot) // FUNCTION: SHH 0x105a5db0
{
	SetOrUnsetCatOverride(bAdd, m_owner->GetID(), categories, slot);

}
// Returns true if slot 0 plays the sequence with this index, or one mapped to the same name.
bool scripting::TScriptCharacter::CurSequence_MatchOverrideClass(short index) // FUNCTION: SHH 0x105a5df0
{


	TSequence* curSeq = m_sequences[0];
	if (curSeq->GetSeqIndex() == index)
		return true;
	const TSequenceMapping& seqMap = m_mySequences.At(index);
	return seqMap.GetName() == TIDStringLiteral(curSeq->GetName());
}
// Like CurSequence_MatchOverrideClass(), but for the sequence the character is changing to, if any.
bool scripting::TScriptCharacter::NextSequence_MatchOverrideClass(short index) // FUNCTION: SHH 0x105a5f30
{


	TSequence* nextSeq = m_owner->pState->NextSequence();
	if (nextSeq->GetSeqIndex() == index)
		return true;
	const TSequenceMapping& seqMap = m_mySequences.At(index);
	return seqMap.GetName() == TIDStringLiteral(nextSeq->GetName());
}
// Returns the sequence in the given slot, or NULL if the slot is empty.
scripting::TSequence* scripting::TScriptCharacter::CurSequence_Get(int slot) // FUNCTION: SHH 0x105a60a0
{
	return m_sequences[slot];
}
// Returns the sequence the character is changing to, or the current one if no transition is under way.
scripting::TSequence* scripting::TScriptCharacter::NextSequence_Get() // FUNCTION: SHH 0x105a60c0
{
	return m_scriptData->pState->NextSequence();
}
// Returns true if the given character is dead; -1 means the current target. No character counts as alive.
bool scripting::TScriptCharacter::Target_Dead(int id) // FUNCTION: SHH 0x105a6110 // Pending comparison with the retail body.
{


	if (id == -1)
		id = m_scriptData->m_pTargetFinder->GetTarget();

	ICharacter* pCharacter = rtti_cast<ICharacter>(TGO::GetObject(id, false));
	if (pCharacter)
		return pCharacter->m_health.isDead;
	return false;
}
// Returns the power level of the last attack that hit this character.
int scripting::TScriptCharacter::GetLastReactionPowerLevel() // FUNCTION: SHH 0x105a6170
{
	return m_owner->m_storedAttackPowerLevel; // PC reads the stored attack power level; X360 read m_lastReactionPowerLevel (R36)


}
// Replaces the stored power level of the last attack that hit this character.
void scripting::TScriptCharacter::SetLastReactionPowerLevel(int powerlevel) // FUNCTION: SHH 0x105a6190
{
	m_owner->m_storedAttackPowerLevel = powerlevel; // PC writes the stored attack power level; X360 wrote m_lastReactionPowerLevel (R36)


}
// Returns the power level of the last attack that hit the target or the given character, or 0 without one.
int scripting::TScriptCharacter::Target_GetLastReactionPowerLevel(int optionalID) // FUNCTION: SHH 0x105a61b0
{
	ICharacter* pTarget = 0;
	if (optionalID <= 0)
		pTarget = L_Target();
	else
		pTarget = rtti_cast<ICharacter>(TGO::GetObject(optionalID, false));
	if (pTarget)
		return pTarget->m_storedAttackPowerLevel; // PC reads the stored attack power level (R36)
	return 0;





}

// Returns true if the character is in the state with this name.
bool scripting::TScriptCharacter::CurState(const char* name) // FUNCTION: SHH 0x105a6210
{
	return m_owner->IsCurrentState(name);
}
// Returns true if the character's target is in the state with this name.
bool scripting::TScriptCharacter::Target_CurState(const char* name) // FUNCTION: SHH 0x105a6230 // Pending comparison with the retail body.
{
	ICharacter* target = L_Target();
	return target && target->IsCurrentState(name);

}

// Turns the character towards a direction at a speed in degrees per second, optionally only left or right.
void scripting::TScriptCharacter::Rotate_TowardsFacing(const TVector& facing, float speed, bool forceLeftTurn, bool forceRightTurn) // FUNCTION: SHH 0x105a6280
{




	ASSERT( MValidFloat( speed ) );
	m_scriptData->nav.vScriptDir = facing;
	m_scriptData->nav.fScriptOffset = 0.0f;
	m_scriptData->nav.fScriptSpeed = speed * 0.017453292f;
	m_scriptData->nav.iScriptDir = forceLeftTurn ? -1 : (forceRightTurn ? 1 : 0);
}

// Turns the character towards an object at the given speed. Returns false if the object does not exist.
bool scripting::TScriptCharacter::Rotate_FaceTarget(int idToFace, float degreesPerSecond, int priority, float offsetAngle) // FUNCTION: SHH 0x105a6360
{
	if (idToFace == 0)
		return false;

	IObject* pTarget = TGO::GetObject(idToFace, false);
	if (!pTarget)
		return false;

	TVector tarPosition = pTarget->Mtx_GetPosition();
	ICharacter* pCharTarget = 0;
	if (m_owner->pState->pLocals->stalkTarget == pTarget->GetID())
	{
		pCharTarget = rtti_cast<ICharacter>(pTarget);
		if (pCharTarget)
			tarPosition = pCharTarget->GetAimAtPosition();
	}

	TVector delta = tarPosition - m_owner->Mtx_GetPosition();
	delta.y = 0.0f;

	TVector facing = m_owner->Mtx_GetWorld().rz;
	facing.y = 0.0f;

	float targetAngle = MATan(delta.x, delta.z);
	float facingAngle = MATan(facing.x, facing.z);
	float deltaAngle = (targetAngle * 57.29578f + offsetAngle) - facingAngle * 57.29578f;

	while (deltaAngle <= -180.0f)
		deltaAngle += 360.0f;
	while (deltaAngle > 180.0f)
		deltaAngle -= 360.0f;

	float fTicks = MAbs(deltaAngle) / degreesPerSecond;


















	ASSERTMSG(MValidFloat(fTicks), "Rotate_FaceTarget() - degreesPerSecond is probably 0, causing a divide by 0. Hooray!");

	short nTicks = static_cast<short>(TTickTime::TimeToTicks(fTicks) + 1);
	if (nTicks > 254)
		nTicks = 254;

	if (TInGameSequenceEditor::Instance()->GetVisible())
		return true;









	ASSERTMSG(idToFace != m_owner->GetID(), TErrorString("func.Rotate_FaceTarget() Targeting Self. id: %i. Type: %s. Tell Kevin", idToFace, *m_owner->m_className));

	THoming homing;
	homing.idTarget = idToFace;
	homing.boneIndex = pCharTarget ? pCharTarget->GetTargetingBoneIndex() : -1;
	homing.m_homeTime = TTickTime::TicksToTime(nTicks);
	homing.nDegsOffset = static_cast<short>(offsetAngle);
	homing.nDegsPerSec = static_cast<short>(degreesPerSecond);
	homing.priority = static_cast<short>(priority);

	m_scriptData->m_pTargetHomer->LockOnTarget(homing);

	return true;
}









// Turns the character towards an object but slows the turn down so that it covers at most maxAngle degrees.
// Returns false if the object does not exist.
bool scripting::TScriptCharacter::Rotate_FaceTargetNowWithMaxRotation_tm(int idToFace, float degreesPerSecond, float maxAngle, int priority, float offsetAngle) // FUNCTION: SHH 0x105a6960
{




	ASSERTMSG(maxAngle >= 0.0f, "Can't have negative maximum angles.");

	if (idToFace == 0)
		return false;

	IObject* pTarget = TGO::GetObject(idToFace, false);
	if (!pTarget)
		return false;

	TVector tarPosition = pTarget->Mtx_GetPosition();
	if (m_owner->pState->pLocals->stalkTarget == pTarget->GetID() && pTarget->IsTypeOf(ICharacter::GetRTTI()))
	{
		ICharacter* pCharTarget = static_cast<ICharacter*>(pTarget);
		tarPosition = pCharTarget->GetAimAtPosition();
	}
	// Original quirk: tarPosition is computed above but pTarget->Mtx_GetPosition() is used here.
	TVector delta = pTarget->Mtx_GetPosition() - m_owner->Mtx_GetPosition();
	delta.y = 0.0f;

	TVector facing = m_owner->Mtx_GetWorld().rz;
	facing.y = 0.0f;

	float targetAngle = MATan(delta.x, delta.z);
	float facingAngle = MATan(facing.x, facing.z);
	float deltaAngle = (targetAngle * 57.29578f + offsetAngle) - facingAngle * 57.29578f;

	while (deltaAngle <= -180.0f)
		deltaAngle += 360.0f;
	while (deltaAngle > 180.0f)
		deltaAngle -= 360.0f;

	float absDelta = MAbs(deltaAngle);
	float fTicks = absDelta / static_cast<float>(degreesPerSecond * TTickTime::m_tickTime);







	ASSERTMSG(MValidFloat(fTicks), "Rotate_FaceTargetNowWithMaxRotation_tm() - degreesPerSecond is probably 0, causing a divide by 0. Hooray!");

	if (absDelta - maxAngle > 0.0f)
	{
		float duration = fTicks * TTickTime::m_tickTime;
		degreesPerSecond = maxAngle / duration;
	}

	if (TInGameSequenceEditor::Instance()->GetVisible())
		return true;










	ASSERTMSG(idToFace != m_owner->GetID(), TErrorString("Rotate_FaceTargetNowWithMaxRotation_tm() Targeting Self. id: %i. Type: %s. Tell Kevin", idToFace, *m_owner->m_className));

	THoming homing;
	homing.idTarget = idToFace;
	homing.m_homeTime = fTicks * TTickTime::m_tickTime;
	homing.nDegsOffset = static_cast<short>(offsetAngle);
	homing.nDegsPerSec = static_cast<short>(degreesPerSecond);
	homing.priority = static_cast<short>(priority);

	m_scriptData->m_pTargetHomer->LockOnTarget(homing);

	return true;
}









// Turns the character at once by the given number of degrees around the vertical axis. Always returns true.
bool scripting::TScriptCharacter::Rotate(float degrees) // FUNCTION: SHH 0x105a7030
{
	TGO::MoveRotatePan(m_owner, degrees);
	return true;


}
// Turns the character towards the player at the given speed in degrees per second.
bool scripting::TScriptCharacter::Rotate_FacePlayer(float degreesPerSecond, int priority, float offsetAngle) // FUNCTION: SHH 0x105a7060
{

	return Rotate_FaceTarget(TGO::GetPlayer()->GetID(), degreesPerSecond, priority, offsetAngle);

}
// Stops the given character, or this one if the ID is 0, from homing in on its target.
void scripting::TScriptCharacter::CancelHoming(int target) // FUNCTION: SHH 0x105a70b0
{
	ICharacter* pTarget = NULL;

	if (target)

		pTarget = rtti_cast<ICharacter>(TGO::GetObject(target, false));
	else
		pTarget = m_owner;

	if (pTarget)
	{

		pTarget->m_script->m_scriptData->m_pTargetHomer->UnlockTarget();

	}

}
// Converts an angle in radians into a horizontal unit direction. Angle 0 points along the X axis.
TVector scripting::TScriptCharacter::ConvertAngleToFacing(float angle) // FUNCTION: SHH 0x105a7140
{
	return TVector(MCos(angle), 0.0f, MSin(angle));
}















// Deprecated: raises an assertion and does nothing else.
void scripting::TScriptCharacter::Target_Set(int target) // FUNCTION: SHH 0x105a71a0
{
	ASSERTMSG(0, "Deprecated! See Graeme.");
}
int scripting::TScriptCharacter::Target_GetID() // FUNCTION: SHH 0x105a7240 // Pending comparison with the retail body.
{
	return m_scriptData->m_pTargetFinder->GetTarget();
}
// Looks for the nearest enemy and returns true if there is one, but no longer sets it as the target.
bool scripting::TScriptCharacter::ForceTarget_Enemy() // FUNCTION: SHH 0x105a7260
{
	TArray<ICharacter*> dChar;
	TGO::List_GetNearObject(reinterpret_cast<TArray<IObject*>&>(dChar), TProximity(), ICharacter::GetClassScriptDef(), true, 1, false);
	float bestDistSq = 1.0e38f;
	ICharacter* pTarget = 0;
	for (int n = 0; n < dChar.Length(); n++)
	{
		bool bValid = true;
		if (m_owner != dChar[n] && m_owner->GetAI()->Targets(dChar[n], false))
		{
			float rangeSq = (dChar[n]->Mtx_GetPosition() - m_owner->Mtx_GetPosition()).LengthSquared();
			if (rangeSq < bestDistSq)
			{
				bestDistSq = rangeSq;
				pTarget = dChar[n];
			}
		}
	}
	if (!pTarget)
		return false;
	Target_Set(pTarget->GetID());
	return true;
}































































































// Deprecated: raises an assertion and always returns 0.
int scripting::TScriptCharacter::AcquireTarget(float distance, float angle, int direction, bool UseHeadDirection, int ignoreID, float verticalDist, bool includeFriendlyTargets) // FUNCTION: SHH 0x105a7540
{
	ASSERTMSG(0, "Deprecated. See Graeme");

	return 0;

}









































































// Moves and turns the character towards its current target, to end up at the given distance. A maxMove above 0
// limits how far it slides, and the time is capped at 1000 ticks. Returns false if there is no target.
bool scripting::TScriptCharacter::Home(int ticks, int degreesPerSecond, int offsetAngle, float distance, float maxMove, int priority) // FUNCTION: SHH 0x105a75e0
{
	int targetID = m_scriptData->m_pTargetFinder->GetTarget();
	IObject* pTarget = TGO::GetObject(targetID, false);
	if (!pTarget)
		return false;
	if (ticks > 1000)
		ticks = 1000;
	if (maxMove > 0.0f)
	{
		float moveTotal = (pTarget->Mtx_GetPosition() - m_owner->Mtx_GetPosition()).Length() - distance;
		float removeScoot = MAbs(moveTotal) - maxMove;
		if (moveTotal > maxMove)
			distance += removeScoot;
		else if (moveTotal < -maxMove)
			distance -= removeScoot;
	}
	if (TInGameSequenceEditor::Instance()->GetVisible())
		return true;
	ASSERTMSG(targetID != m_owner->GetID(), "func.Home() Targeting Self - Tell Michel.");
	THoming homing;
	homing.idTarget = targetID;
	homing.m_homeTime = static_cast<float>(ticks) * TTickTime::m_tickTime;
	homing.nDegsPerSec = static_cast<short>(degreesPerSecond);
	homing.nDegsOffset = static_cast<short>(offsetAngle);
	homing.priority = static_cast<short>(priority);
	homing.distance = static_cast<short>(distance);
	m_scriptData->m_pTargetHomer->LockOnTarget(homing);
	return true;
}











// Makes the first character on the target finder's list the current target and returns its ID. The parameter is
// not used.
int scripting::TScriptCharacter::GetCharacterTarget(bool indexNext) // FUNCTION: SHH 0x105a78e0
{
	int id = m_scriptData->m_pTargetFinder->GetCharacterId(0);
	m_scriptData->m_pTargetFinder->SetTarget(id);
	return id;
}






// Returns the ID of the enemy to the left that is closest to straight ahead, or 0. Enemies more than 120
// degrees off the facing are ignored.
int scripting::TScriptCharacter::GetTargetLeft(int excludeTarget) // FUNCTION: SHH 0x105a7950 // Pending comparison with the retail body.
{
	return m_scriptData->m_pTargetFinder->GetClosestTarget(-m_owner->Mtx_GetWorld().rx, -0.5f, excludeTarget);
}



// Returns the ID of the enemy to the right that is closest to straight ahead, or 0. Enemies more than 120
// degrees off the facing are ignored.
int scripting::TScriptCharacter::GetTargetRight(int excludeTarget) // FUNCTION: SHH 0x105a7a00 // Pending comparison with the retail body.
{
	return m_scriptData->m_pTargetFinder->GetClosestTarget(m_owner->Mtx_GetWorld().rx, -0.5f, excludeTarget);
}



// Drops dead, distant and no longer hostile characters from the target finder's list and adds newly known
// enemies.
void scripting::TScriptCharacter::UpdateCharacters() // FUNCTION: SHH 0x105a7a40 // Pending comparison with the retail body.
{
	m_scriptData->m_pTargetFinder->UpdateCharacters();

}








// Rebuilds the list of characters that can be targeted, best first. Returns true if there is at least one.
bool scripting::TScriptCharacter::Target_FindCharacterProspects() // FUNCTION: SHH 0x105a7a60
{
	ICharacter* pMe = m_owner;

	pMe->pState->pLocals->bCharacterTarget = false;

	m_scriptData->m_pTargetFinder->FindCharacters();

	TSortProspectsDefault sorter(m_owner);
	m_scriptData->m_pTargetFinder->SortCharacters(sorter);

	if (m_scriptData->m_pTargetFinder->NumCharacters() > 0)
	{
		pMe->pState->pLocals->bCharacterTarget = true;
	}

	return pMe->pState->pLocals->bCharacterTarget;
}













// Rebuilds the list of possible targets, best first, if it was marked as out of date. Returns true if the best
// target is a character and not a breakable object.
bool scripting::TScriptCharacter::Target_FindProspects() // FUNCTION: SHH 0x105a7b30
{
	ICharacter* pMe = m_owner;

	if (!pMe->m_bUpdateProspects)
		return pMe->pState->pLocals->bCharacterTarget;
	pMe->m_bUpdateProspects = false;
	pMe->pState->pLocals->bCharacterTarget = false;

	unsigned int types = pMe->GetTargetTypes();
	m_scriptData->m_pTargetFinder->FindProspects(0, types);

	TSortProspectsDefault sorter(m_owner);
	m_scriptData->m_pTargetFinder->SortProspects(0, sorter);

	if (m_scriptData->m_pTargetFinder->NumProspects(0) > 0)
	{
		const TGTargetProspect* pProspect = m_scriptData->m_pTargetFinder->GetProspect(0, 0);
		if (pProspect && TGO::GetObject(pProspect->id, false)->IsTypeOf(ICharacter::GetRTTI()))
		{
			pMe->pState->pLocals->bCharacterTarget = true;
		}
	}

	return pMe->pState->pLocals->bCharacterTarget;
}














// Returns the ID of the current target, taken from the AI if it controls the character and else from the target
// finder.
int scripting::TScriptCharacter::Target_Get() // FUNCTION: SHH 0x105a7cc0 ?Target_Get@TScriptCharacter@scripting@@QAEHXZ
{
	if (m_owner->IsAIControlled())
	{
		TAI* unk2 = m_owner->GetAI(); TAIBrain* unk1 = unk2->GetBrain();
		return unk1->Get_TargetObject();
	}
	return m_scriptData->m_pTargetFinder->GetTarget();
}
// Returns the character's own object ID.
int scripting::TScriptCharacter::GetMyID() // FUNCTION: SHH 0x105a7d20
{
	return m_owner->GetID();
}





























// Deprecated: raises an assertion and always returns 0.
float scripting::TScriptCharacter::Target_GetDist(int target) // FUNCTION: SHH 0x105a7d50
{
	ASSERTMSG(0, "Deprecated. This function was implemented retardedly.");
	return 0.0f;
}
bool scripting::TScriptCharacter::Target_IsInFOV(float fov, int target) // FUNCTION: SHH 0x105a7df0
{


	IObject* pTarg = TGO::GetObject(target, false);
	ICharacter* pMe = m_owner;

	if (pTarg && pMe)
	{
		TVector pathToTarget = pTarg->Mtx_GetWorld().rl - pMe->Mtx_GetWorld().rl;
		pathToTarget.y = 0.0f;

		float dot = pathToTarget.Normal() ^ pMe->Mtx_GetWorld().rz;
		float angleError = MACos(dot) * 57.29578f;

		if (angleError <= fov * 0.5)

			return true;
	}


	return false;
}
// Returns true if the object can be seen by the current camera, taken as a sphere of 50 units radius.
bool scripting::TScriptCharacter::Target_IsInCameraFrustum(int target) // FUNCTION: SHH 0x105a7ed0 // Pending comparison with the retail body.
{
	IObject* pTarget = TGO::GetObject(target, false);
	return TGO::InViewFrustum(pTarget->Mtx_GetPosition(), 50.0f);



}
// Returns true if any possible target lies within the given arc, distance and height limits.
bool scripting::TScriptCharacter::Target_IsInRange(float angleCenter, float angleRange, float distMin, float distMax, float vertMin, float vertMax) // FUNCTION: SHH 0x105a7f10
{

	int numProspects = m_scriptData->m_pTargetFinder->NumProspects(0);

	for (int i = 0; i < numProspects; i++)
	{
		const TGTargetProspect* pProspect = m_scriptData->m_pTargetFinder->GetProspect(0, i);

		IObject* pObject = TGO::GetObject(pProspect->id, false);

		if (pObject)
		{
			if (L_Target_IsInAngle(pObject->Mtx_GetPosition() - m_owner->Mtx_GetPosition(), angleCenter, angleRange) &&
				L_Target_IsInRange(pObject->Mtx_GetPosition(), distMin, distMax, vertMin, vertMax, 0))
				return true;
		}
	}
	return false;
}

// Stops the character from homing in on its target. Always returns true.
bool scripting::TScriptCharacter::StopHoming() // FUNCTION: SHH 0x105a8070 // Verify the inline target release against the retail body.
{



	m_scriptData->m_pTargetHomer->UnlockTarget();




	return true;
}
// Stops other characters from homing in on this one when level is 1. Any lower level has no effect.
bool scripting::TScriptCharacter::AntiHoming(float level) // FUNCTION: SHH 0x105a80c0
{



	if (level < 0.0f || level > 1.0f)
	{
		if (level > 1.0f)
			level = 1.0f;
		if (level < 0.0f)
			level = 0.0f;

		Warning(WARNING_Scripting, TString("AntiHoming needs to be set between 0 and 1. The value was clamped to this range."));
	}

	m_owner->m_antiHoming = level;

	return true;
}
// Moves the character to a world position at once and keeps its orientation.
void scripting::TScriptCharacter::Teleport(const TVector& vPosWorld) // FUNCTION: SHH 0x105a8200
{
	TMatrix4 mCurrent = m_owner->Mtx_GetWorld();
	mCurrent.rl = vPosWorld;
	m_owner->Teleport(mCurrent, true, false, false, false, true, true);
}

// Moves the character at once to a position given in the target's own space and turns it to face the target.
// Does nothing if the target does not exist.
void scripting::TScriptCharacter::TeleportRelativeToTarget(int id, const TVector& vRelative) // FUNCTION: SHH 0x105a8270
{
	IObject* pTarget = TGO::GetObject(id, false);
	if (pTarget)
	{


		const TMatrix4& mTarget = pTarget->Mtx_GetWorld();
		TVector vRelativeWorld = mTarget * vRelative;

		TMatrix4 mDestMtx;


		mDestMtx.rz = (mTarget.rl - vRelativeWorld).Normal();
		mDestMtx.ry = mTarget.ry;
		mDestMtx.rx = (mDestMtx.ry % mDestMtx.rz).Normal();

		mDestMtx.rl = vRelativeWorld;
		m_owner->Teleport(mDestMtx, true, false, false, false, true, true);
	}
}



// Returns true if the character is grabbing or being grabbed.
bool scripting::TScriptCharacter::IsInGrapple() // FUNCTION: SHH 0x105a8410
{
	if (m_owner->pState->IsCurCategory(_sqcat_grab, _sqcat_grabreact))
		return true;

	return false;
}
// Returns the ID of the first grapple partner, or 0 if the character is not in a grapple.
int scripting::TScriptCharacter::Grapple_Target() // FUNCTION: SHH 0x105a8480 ?Grapple_Target@TScriptCharacter@scripting@@QAEHXZ
{
	ICharacter* unk1 = m_scriptData->m_grappleManager->GetPartner(0);
	if (unk1)
		return unk1->GetID();
	return 0;
}
void scripting::TScriptCharacter::Grapple_Grab(bool bKeepAtSameHeight, bool bDontAllowAttakerMovement, bool bSetMinimumY) // FUNCTION: SHH 0x105a84c0 ?Grapple_Grab@TScriptCharacter@scripting@@QAEX_N00@Z
{


	m_scriptData->m_grappleManager->GrabTarget(bKeepAtSameHeight, bDontAllowAttakerMovement, bSetMinimumY, false);
}
// Starts a grapple with the given character, or with the last attacker or victim if there is no such character.
void scripting::TScriptCharacter::Grapple_GrabTarget(int target, bool bKeepAtSameHeight, bool bDontAllowAttakerMovement, bool bSetMinimumY) // FUNCTION: SHH 0x105a84f0 ?Grapple_GrabTarget@TScriptCharacter@scripting@@QAEXH_N00@Z
{


	m_scriptData->m_grappleManager->Grab(target, bKeepAtSameHeight, bDontAllowAttakerMovement, bSetMinimumY, false);
}
// Lets go of the grapple partner.
void scripting::TScriptCharacter::Grapple_Release() // FUNCTION: SHH 0x105a8520 ?Grapple_Release@TScriptCharacter@scripting@@QAEXXZ
{


	m_scriptData->m_grappleManager->Release();
}
// Swaps the roles in a grapple between two characters, so that the partner takes the lead.
void scripting::TScriptCharacter::Grapple_FlipAttackerAndDefender() // FUNCTION: SHH 0x105a8540 ?Grapple_FlipAttackerAndDefender@TScriptCharacter@scripting@@QAEXXZ
{


	m_scriptData->m_grappleManager->FlipAttackerAndDefender();
}
void scripting::TScriptCharacter::Target_SetTarget(int id) // FUNCTION: SHH 0x105a8560 // Pending comparison with the retail body.
{
	m_scriptData->m_pTargetFinder->SetTarget(id);
}











// Returns true if the target is inside an arc of the character's view, turned by facing steps of 45 degrees. An
// AI-controlled character that has an enemy always tests that enemy, whatever ID is given.
bool scripting::TScriptCharacter::TargetInFOV(float angleRange, int facing, bool bUseHeadAlignment, int iOptionalTargetID) // FUNCTION: SHH 0x105a8590
{


	float angleCenter = facing ? L_EnumToFacing(facing) : 0.0f;

	IObject* pObject = 0;
	if (iOptionalTargetID == -1)
		pObject = TGO::GetObject(m_scriptData->m_pTargetFinder->GetTarget(), false);
	else
		pObject = TGO::GetObject(iOptionalTargetID, false);

	ICharacter* pEnemy = m_owner->GetAI()->Enemy();
	if (m_owner->AI() && pEnemy)

		pObject = m_owner->GetAI()->Enemy();


	if (!pObject)
		return false;

	return m_owner->ObjectInFOV(pObject, angleCenter, angleRange, bUseHeadAlignment);
}
// Returns true if this character is inside an arc of its target's view, turned by steps of 45 degrees.
bool scripting::TScriptCharacter::InTargetFOV(float angleRange, int facing, bool bUseHeadAlignment) // FUNCTION: SHH 0x105a8690
{


	float angleCenter = facing ? L_EnumToFacing(facing) : 0.0f;

	ICharacter* pTarget = rtti_cast<ICharacter>(TGO::GetObject(m_scriptData->m_pTargetFinder->GetTarget(), false));
	if (!pTarget && m_owner->AI())
		pTarget = m_owner->GetAI()->Enemy();
	if (!pTarget)
		return false;

	return pTarget->ObjectInFOV(m_owner, angleCenter, angleRange, bUseHeadAlignment);
}
// Returns true if this character is inside an arc of the player's view, turned by steps of 45 degrees.
bool scripting::TScriptCharacter::InPlayerFOV(float angleRange, int facing, bool bUseHeadAlignment) // FUNCTION: SHH 0x105a8760
{


	float angleCenter = facing ? L_EnumToFacing(facing) : 0.0f;

	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (!pPlayer)
		return false;

	return pPlayer->ObjectInFOV(m_owner, angleCenter, angleRange, bUseHeadAlignment);
}

// Returns the horizontal distance to a target, or to a point offset in its own axes; 1.0e38 without one.
float scripting::TScriptCharacter::Target_Distance(int TargetId, float dx, float dy, float dz) // FUNCTION: SHH 0x105a87e0
{





	IObject* pTarget = NULL;

	if (TargetId == -1)
	{
		pTarget = TGO::GetObject(m_scriptData->m_pTargetFinder->GetTarget(), false);
		if (m_owner->AI())
			pTarget = m_owner->AI()->Enemy();
	}
	else pTarget = TGO::GetObject(TargetId, false);

	if (!pTarget)
		return 1.0e38f;


	TVector pos = pTarget->Mtx_GetPosition();
	const TMatrix4& mtx = pTarget->Mtx_GetWorld();

	pos += mtx.rx * dx + mtx.ry * dy + mtx.rz * dz;
	TVector diff = pos - m_owner->Mtx_GetWorld().rl;
	diff.y = 0.0f;
	return diff.Length();
}
// Returns how much higher the target is than this character, or 1.0e38 if there is no target.
float scripting::TScriptCharacter::Target_GetVertDistanceToTarget(int targetId) // FUNCTION: SHH 0x105a89b0
{
	IObject* pTarget = NULL;
	if (targetId == -1)
	{
		pTarget = TGO::GetObject(m_scriptData->m_pTargetFinder->GetTarget(), false);
		if (m_owner->AI())
			pTarget = m_owner->AI()->Enemy();
	}
	else
		pTarget = TGO::GetObject(targetId, false);

	if (!pTarget)
		return 1.0e38f;
	return pTarget->Mtx_GetPosition().y - m_owner->Mtx_GetPosition().y;
}






// Returns the squared horizontal distance to a target, or to a point offset in the target's own axes. An ID of
// -1 means the current target. Returns 1.0e38 if there is no target.
float scripting::TScriptCharacter::Target_DistanceSquared(int TargetId, float dx, float dy, float dz) // FUNCTION: SHH 0x105a8a70
{






	IObject* pTarget = NULL;

	if (TargetId == -1)
	{
		pTarget = TGO::GetObject(m_scriptData->m_pTargetFinder->GetTarget(), false);
		if (m_owner->AI())
			pTarget = m_owner->AI()->Enemy();
	}
	else pTarget = TGO::GetObject(TargetId, false);

	if (!pTarget)
		return 1.0e38f;


	TVector pos = pTarget->Mtx_GetPosition();
	const TMatrix4& mtx = pTarget->Mtx_GetWorld();

	pos += mtx.rx * dx + mtx.ry * dy + mtx.rz * dz;
	TVector diff = pos - m_owner->Mtx_GetWorld().rl;
	diff.y = 0.0f;
	return diff.LengthSquared();
}
// Returns true if the target is horizontally closer than the threshold. An ID of -1 means the current target.
bool scripting::TScriptCharacter::Target_DistanceWithin(float rThreshold, int TargetId) // FUNCTION: SHH 0x105a8c40
{
	const float rThresholdSquared = rThreshold * rThreshold;

	return rThresholdSquared > Target_DistanceSquared(TargetId, 0.0f, 0.0f, 0.0f);
}
// Returns true if the target is horizontally farther away than the threshold, or if there is no target.
bool scripting::TScriptCharacter::Target_DistanceBeyond(float rThreshold, int TargetId) // FUNCTION: SHH 0x105a8ca0
{
	const float rThresholdSquared = rThreshold * rThreshold;

	return Target_DistanceSquared(TargetId, 0.0f, 0.0f, 0.0f) > rThresholdSquared;
}
// Returns true if the horizontal distance to the target lies between the two thresholds.
bool scripting::TScriptCharacter::Target_DistanceBetween(float rMinThreshold, float rMaxThreshold, int TargetId) // FUNCTION: SHH 0x105a8d10
{
	return Target_DistanceBeyond(rMinThreshold, TargetId) && Target_DistanceWithin(rMaxThreshold, TargetId);
}

// Returns true if nothing blocks a move by this local offset and, on request, there is ground at its end.
bool scripting::TScriptCharacter::MoveSafe(float x, float z, bool bCheckGround) // FUNCTION: SHH 0x105a8d70
{


	TVector delta(x, 0.0f, z);
	TVector target = m_owner->Mtx_GetWorld() * delta;
	return m_owner->GetAI()->IsMoveSafe(target, bCheckGround, 8.0f);
}
// Returns the horizontal world direction to a target, or a zero vector if there is none.
TVector scripting::TScriptCharacter::Target_Dir(int optionalTarget) // FUNCTION: SHH 0x105a8e20
{


	int targetID = optionalTarget ? optionalTarget : m_scriptData->m_pTargetFinder->GetTarget();

	IObject* pTarget = TGO::GetObject(targetID, false);

	if (!pTarget && m_scriptData->pState->pLocals->stalkTarget)
		pTarget = TGO::GetObject(m_scriptData->pState->pLocals->stalkTarget, false);

	if (!pTarget)
		return TVector(0.0f, 0.0f, 0.0f);

	TVector delta = pTarget->Mtx_GetPosition() - m_owner->Mtx_GetPosition();
	delta.y = 0.0f;

	return delta.Normal();
}
// Returns the horizontal direction to a target in this character's own space, or a zero vector without one.
TVector scripting::TScriptCharacter::Target_DirLocal(int optionalTarget) // FUNCTION: SHH 0x105a8f40
{


	int targetID = optionalTarget ? optionalTarget : m_scriptData->m_pTargetFinder->GetTarget();

	IObject* pTarget = TGO::GetObject(targetID, false);

	if (!pTarget && m_scriptData->pState->pLocals->stalkTarget)
		pTarget = TGO::GetObject(m_scriptData->pState->pLocals->stalkTarget, false);

	if (!pTarget)
		return TVector(0.0f, 0.0f, 0.0f);

	TVector delta = pTarget->Mtx_GetPosition() - m_owner->Mtx_GetPosition();
	delta.y = 0.0f;
	delta.Normalize();

	TMatrix3 mCharMat = *m_owner->Mtx_GetWorld().Get_Matrix3();
	TMatrix3 mCharMatInv;
	Matrix3Inverse(&mCharMatInv, &mCharMat);

	TVector deltaLocal;
	Matrix3Transform(&deltaLocal, &mCharMatInv, &delta);

	return deltaLocal;
}
// Returns true if the target is within an arc of angleRange degrees centred behind the character.
bool scripting::TScriptCharacter::Target_Behind(float angleRange, int optionalTarget) // FUNCTION: SHH 0x105a9160
{


	int targetID = optionalTarget ? optionalTarget : m_scriptData->m_pTargetFinder->GetTarget();

	IObject* pTarget = TGO::GetObject(targetID, false);

	if (!pTarget && m_scriptData->pState->pLocals->stalkTarget)
		pTarget = TGO::GetObject(m_scriptData->pState->pLocals->stalkTarget, false);

	if (pTarget)
	{
		TVector facing = m_owner->Mtx_GetWorld().rz;
		TVector delta = pTarget->Mtx_GetPosition() - m_owner->Mtx_GetPosition();

		facing.y = 0.0f;
		facing.Normalize();
		delta.y = 0.0f;
		delta.Normalize();

		float angle = MCos(angleRange * 0.5 * 0.017453292f);

		if ((facing ^ delta) <= -angle)
		{
			return true;
		}
	}


	return false;
}
// Returns the turn towards a target in degrees, -180 to 180 and positive to the right; 0 without a target.
float scripting::TScriptCharacter::Target_Angle(int optionalTarget) // FUNCTION: SHH 0x105a92e0
{
	int targetID = optionalTarget ? optionalTarget : m_scriptData->m_pTargetFinder->GetTarget();
	IObject* pTarget = TGO::GetObject(targetID, false);
	if (!pTarget && m_scriptData->pState->pLocals->stalkTarget)
		pTarget = TGO::GetObject(m_scriptData->pState->pLocals->stalkTarget, false);
	if (!pTarget)
		return 0.0f;
	TVector tarPosition = pTarget->Mtx_GetPosition();
	ICharacter* pCharTarget = 0;
	if (m_owner->pState->pLocals->stalkTarget == pTarget->GetID())
	{
		pCharTarget = rtti_cast<ICharacter>(pTarget);
		if (pCharTarget)
			tarPosition = pCharTarget->GetAimAtPosition();
	}
	TVector delta = tarPosition - m_owner->Mtx_GetPosition();
	delta.y = 0.0f;
	const TVector& path = m_owner->Mtx_GetWorld().rz;
	float angle = MATan(delta.x, delta.z) * 57.29578f;
	float pathAngle = MATan(path.x, path.z) * 57.29578f;
	float deltaAngle = angle - pathAngle;
	while (deltaAngle > 180.0f)
		deltaAngle -= 360.0f;
	while (deltaAngle < -180.0f)
		deltaAngle += 360.0f;
	return -deltaAngle;
}



















// Finds the nearest squad member within an arc around the given direction, stores it as this character's buddy
// and returns its ID, or 0 if there is none. A distance of 0 or less means the AI's outer wait radius.
int scripting::TScriptCharacter::AI_GetBuddyTransID(float direction, float angle, float distance) // FUNCTION: SHH 0x105a9650
{


	TAI* pMyAI = m_owner->GetAI();

	if (pMyAI)
	{

		if (distance <= 0.0f)
		{
			distance = pMyAI->GetAttributes()->Get_OuterWaitRadius();
		}

		TRotation rotation(pMyAI->m_pCharacter->Mtx_GetWorld().ry, direction);
		TVector dir = rotation.ToMatrix() * pMyAI->m_pCharacter->Mtx_GetWorld().rz;

		ICharacter* pBuddy = NULL;

		pBuddy = TAITools::GetClosestSquadMember(pMyAI, dir, angle, distance);

		if (pBuddy)
		{

			m_owner->m_buddyCharacterID = pBuddy->GetID();

			return pBuddy->GetID();
		}
	}

	return 0;
}
// Offers an attack to an AI-controlled squad member nearby. Returns true if the attack can reach the target.
bool scripting::TScriptCharacter::AI_BuddyTrans(float direction, float angle, const char* sequenceName, int tween, int skip, float distance, float bias, float tweenAnimSpeed) // FUNCTION: SHH 0x105a9800
{


	TAI* pMyAI = m_owner->GetAI();

	if (pMyAI)
	{

		if (distance <= 0.0f)
		{
			distance = pMyAI->GetAttributes()->Get_OuterWaitRadius();
		}


		TRotation rotation(pMyAI->m_pCharacter->Mtx_GetWorld().ry, direction);
		TVector dir = rotation.ToMatrix() * pMyAI->m_pCharacter->Mtx_GetWorld().rz;



		ICharacter* pBuddy = 0;

		if (m_owner->m_buddyCharacterID)
		{
			pBuddy = rtti_cast<ICharacter>(TGO::GetObject(m_owner->m_buddyCharacterID, false));
		}
		else
		{
			pBuddy = TAITools::GetClosestSquadMember(pMyAI, dir, angle, distance);
			if (pBuddy)
			{
				m_owner->m_buddyCharacterID = pBuddy->GetID();
			}
		}

		if (pBuddy)
		{
			ASSERTMSG(pBuddy != m_owner, "Character is his own buddy! Not good! Tell Graeme!");


			if (pBuddy->Disabled())
				return false;


			if (!pBuddy->IsAIControlled())
				return false;


			if (pBuddy->m_script->m_scriptData->pState->IsCurCategory(1))
				return false;


			scripting::TSequence* pSequence = pBuddy->m_script->FindSequence(sequenceName);
			if (!pSequence)
				return false;

			if (pBuddy->m_script->m_scriptData->pState->IsCategory(pSequence, 7))
			{
				short overrideIndex = pBuddy->m_script->GetOverriddenSeqIndex(pSequence);
				if (overrideIndex != -1)
				{
					pSequence = scripting::TSequenceTable::GetSequence(overrideIndex);
					ASSERT(pSequence);
				}

				scripting::TScrSequenceInstanceData* pSequenceData = GetSequenceData(pSequence->GetSeqIndex());
				const TAttackEntry* pInfo = m_attackTable[pSequenceData->tableIndex]->GetAttackEntry(pSequenceData->attackTableEntry);
				if (!pInfo)
				{
					if (IStandard->base.pIF->pStaticParams->assertScriptErrors)
					{
						Log(TString("Can't find sequence %s in attack table for %s.", pSequence->GetName(), pBuddy->GetScriptName()));
					}
					return false;
				}






				if (pInfo->weaponName.Length() != 0)
				{
					TCharacterInventory* pInv = pBuddy->Inventory();
					IPickup* pItem = pInv->HeldItem();
					if (!pItem || !pItem->ReadyToUse() || StrICmp(pItem->GetName(), *pInfo->weaponName) != 0)
						return false;
				}





				TAITrans trans(pSequence, true, tween, skip, bias, tweenAnimSpeed);
				trans.power = pInfo->slayerPower;
				trans.states = pInfo->states;
				trans.openLevel = pInfo->aiTrans.open;

				IObject* pTarget = TGO::GetObject(m_owner->GetAI()->GetBrain()->Get_TargetObject(), false);
				if (pTarget)
				{
					TGTargeterTransform aTransform;
					aTransform.pos = pBuddy->Mtx_GetPosition();
					Matrix3Inverse(&aTransform.invRotation, pBuddy->Mtx_GetWorld().Get_Matrix3());
					TGTargetProspect aProspect;
					pTarget->GetAsTarget(aProspect, pBuddy, aTransform);

					if (L_CheckAttack(trans, pBuddy, pInfo, &aProspect, 0.0f, -1.0f, TIDString(), 0))
					{
						pBuddy->pState->AddAIBuddyTrans(trans);
						return true;
					}
				}
			}
		}
	}

	return false;
}




// Offers an attack sequence with default settings: no target options, no preferred bone and a bias of 1.
bool scripting::TScriptCharacter::AI_Trans(bool inputCondition, short seqIndex, int tween, int skip) // FUNCTION: SHH 0x105aa100 // Pending comparison with the retail body.
{
	return AI_Trans(inputCondition, seqIndex, tween, skip, 0, TIDString(), 1.0f, 0.0f, false);
}
// Offers an attack sequence with the given target options and bias, and without a preferred target bone.
bool scripting::TScriptCharacter::AI_Trans(bool inputCondition, short seqIndex, int tween, int skip, int target, float bias) // FUNCTION: SHH 0x105aa190 // Pending comparison with the retail body.
{
	return AI_Trans(inputCondition, seqIndex, tween, skip, target, TIDString(), bias, 0.0f, false);
}
// Offers an attack to the AI or, on request, the player. True if a target is in reach or none is needed.
bool scripting::TScriptCharacter::AI_Trans(bool inputCondition, short seqIndex, int tween, int skip, int targetable, const TIDString& pPreferredTargetBone, float bias, float tweenAnimSpeed, bool testStraightPath) // FUNCTION: SHH 0x105aa220
{


	ICharacter* pChar = m_owner;
	bool bIsAI = pChar->IsAIControlled();

	if (!bIsAI && !inputCondition)
	{
		return false;
	}

	if (bIsAI && IStandard->base.pIF->pDynamicParams->aiDisabled)
		return false;

	TAI* pAI = m_owner->GetAI();
	TAIAttackMgr* pAttackMgr = pAI->GetAttackMgr();
	short overriddenIndex;
	scripting::TSequence* pSequence = pAttackMgr->GetAttackSequence(seqIndex, overriddenIndex);


	if (!pSequence)
	{
		if (IStandard->base.pIF->pDynamicParams->logTransInfo)
			Log("EXIT: AI_Trans was given a NULL sequence or sequence was not marked _sqcat_attack!");
		return false;
	}

	scripting::TScrSequenceInstanceData* pSequenceData = GetSequenceData(overriddenIndex);
	if (bIsAI && IStandard->base.pIF->pDynamicParams->logTransInfo)
		Log(TString("*** AI_Trans: %s", pSequence->GetName()));
	TCharState* pMyState = pChar->pState;

	if (bIsAI)
		targetable = 0;

	if (!bIsAI && IStandard->base.pIF->pDynamicParams->logTransInfo)
		Log(TString("*** AI_Trans: %s", pSequence->GetName()));


	unsigned int curStateId = pMyState->GetCurrentStateId();



	if (bIsAI && pMyState->IsCategory(pSequence, 19) && pChar->GetAI() && pChar->GetAI()->m_counterCharacterID == 0)
	{
		if (IStandard->base.pIF->pDynamicParams->logTransInfo)
			Log(TString("EXIT: This move is a _counter move but no counter is currently offered."));
		return false;
	}

	const TAttackEntry* pInfo = m_attackTable[pSequenceData->tableIndex]->GetAttackEntry(pSequenceData->attackTableEntry);

	if (!pInfo)
	{






		ASSERTMSG(FALSE, TErrorString("Can't find %s in attack table ( table_attack ) for %s.", pSequence->GetName(), pChar->GetScriptName()));
		return false;
	}


	bool bValid = true;
	if (!bIsAI && !pChar->m_script->m_scriptData->pState->IsCurCategory(1) && pInfo->states != 0 && !(curStateId & pInfo->states))
	{
		bValid = false;
	}







	if (pInfo->weaponName.Length() != 0)
	{
		TArray<TString> dList;
		pInfo->weaponName.GetMultiDelimited(dList, 3, ", ", false);

		bool bFound = false;
		for (int i = 0; i < dList.Length(); i++)
		{
			TString matchName("I");
			matchName.Append(dList.At(i));

			if (bIsAI)
			{
				if (pChar->Inventory()->Find(matchName, 0))
					bFound = true;
			}
			else
			{
				TCharacterInventory* pInv = pChar->Inventory();
				IPickup* pItem = pInv->HeldItem();
				if (pItem && pItem->ReadyToUse() && StrICmp(pItem->GetName(), *dList.At(i)) == 0)
					bFound = true;
			}
		}

		if (!bFound)
		{
			bValid = false;
			if (IStandard->base.pIF->pDynamicParams->logTransInfo)
				Log(TString("EXIT: This move requires the character to be holding: %s", *pInfo->weaponName));
			return false;
		}
	}

	if (!pAttackMgr->TestConfidence(pInfo->aggression, pInfo->confidenceMin, pInfo->confidenceMax))
	{
		bValid = false;
		if (IStandard->base.pIF->pDynamicParams->logTransInfo)
			Log(TString("EXIT: This move requires a different aggression/confidence than what the character has."));
		return false;
	}

	if (testStraightPath)
	{
		TVector offset;
		pSequence->GetAnimTranslationDelta(offset);
		const TVector& fwd = pChar->Mtx_GetWorld().rz;
		TVector destination = pChar->Mtx_GetPosition() + TVector(fwd.x * offset.x, fwd.y * offset.y, fwd.z * offset.z);

		if (!TAIMgr::GetPathFinder()->StraightPathExists(pChar->GetAI(), destination, 0, 0))
		{
			bValid = false;
			if (IStandard->base.pIF->pDynamicParams->logTransInfo)
				Log(TString("EXIT: This attack cannot translate in a straight line without being blocked."));
			return false;
		}
	}





	if (bValid)
	{



		if (m_owner->m_bUpdateProspects && bIsAI)
		{
			Target_FindProspects();
		}





		TAITrans trans(pSequence, !bIsAI && inputCondition, tween, skip, bias, tweenAnimSpeed);










		trans.power = pInfo->slayerPower;
		trans.states = pInfo->states;
		trans.openLevel = pInfo->aiTrans.open;





		TTargetFinder* pTargeter = m_scriptData->m_pTargetFinder;
		int nProspects = pTargeter->NumProspects(GTARGETMODE_COMBAT);
		for (int i = 0; i < nProspects; i++)
		{
			const TGTargetProspect* pProspect = pTargeter->GetProspect(GTARGETMODE_COMBAT, i);

			if ((targetable & 8) && pProspect->id != pMyState->pLocals->stalkTarget)
			{
				continue;
			}

			if (L_CheckAttack(trans, m_owner, pInfo, pProspect, 0.0f, -1.0f, pPreferredTargetBone, targetable))
			{
				if (IStandard->base.pIF->pDynamicParams->logTransInfo)
				{
					Log(TString("AI Trans was accepted at the script level. %s",
						m_owner->AI() ? "AI will consider this move for selection." : "This is a player character and this move will be used."));
				}

				bool bAccept = true;
				if (m_owner->m_script->m_scriptData->pState->IsCategory(pSequence, 19))
				{
					bAccept = false;
					TAI* pAI2 = pChar->GetAI();
					TCharState* pState2 = pChar->pState;
					if (pAI2->m_counterCharacterID == pProspect->id)
					{
						for (int j = 0; j < pAI2->m_dCounterRuleIndex.Length(); j++)
						{
							int ruleIndex = pAI2->m_dCounterRuleIndex.At(j);
							scripting::TSequence* pCounterSeq = pAI2->m_dCounterRule.At(ruleIndex).m_pCounterSequence;
							int defaultIdx = GetDefaultSeqIndex(pCounterSeq);
							if (pSequence == pCounterSeq || (defaultIdx >= 0 && pSequence == GetDefaultSeqPtr(static_cast<short>(defaultIdx))))
							{
								bAccept = true;
							}
						}
					}
				}

				if (bAccept)
				{
					pMyState->AddAITrans(trans);
				}
				else
				{
					if (IStandard->base.pIF->pDynamicParams->logTransInfo)
						Log(TString("%s is a counter only move.", pSequence->GetName()));
					if (IStandard->base.pIF->pDynamicParams->logTransInfo)
						Log("EXIT: AI_Trans not accepted.");
					return false;
				}
				return true;
			}
			if ((targetable & 2) || (targetable & 8))
			{
				if (IStandard->base.pIF->pDynamicParams->logTransInfo)
					Log("This is a TARG_PRIMARY move and will only check the primary target - the current enemy.");
				break;
			}
		}

		if (!bIsAI && (targetable & 0x10) && !TGO::UseAttackRanges())
		{
			if (!pMyState->IsCategory(pSequence, 19))
			{
				if (IStandard->base.pIF->pDynamicParams->logTransInfo)
					Log("This is a TARG_ALL move used by a player - this move will always succeed even if no enemies are around.");











				ASSERT(nProspects == pTargeter->NumProspects(GTARGETMODE_COMBAT));
				if (nProspects) {
					const TGTargetProspect* pProspect = pTargeter->GetProspect(GTARGETMODE_COMBAT, 0);
					if (L_CheckAttack(trans, m_owner, pInfo, pProspect, 120.0f, 0.0f, pPreferredTargetBone, targetable)) {
						if (IStandard->base.pIF->pDynamicParams->logTransInfo)
							Log(TString("TARG_ALL moves will home on targets up to RADIUS_FOR_TARGALL_HOMING_WHEN_OUT_OF_RANGE: %.2f ( radius * 10 ) units away when out of range.", 120.0f));
						if (!trans.bValidRange)
							L_SetupHomingFromAttack(trans.homing, pProspect->id, pInfo, -1);
					}
				}
				pMyState->AddAITrans(trans);
				return true;
			}
			else if (nProspects == 0) {
				if (IStandard->base.pIF->pDynamicParams->logTransInfo)
					Log(TString("EXIT: %s has no targets to attack.", m_owner->GetScriptName()));
				return false;
			}
		}
	}

	if (IStandard->base.pIF->pDynamicParams->logTransInfo)
		Log("EXIT: AI_Trans not accepted.");
	return false;
}
// Turns the animation's own movement on or off (yOnly keeps height changes when off), or only its rotation.
bool scripting::TScriptCharacter::Anim_Translate(bool enabled, bool yOnly, bool RotationOnly) // FUNCTION: SHH 0x105abaf0
{


	if (RotationOnly)
	{
		if (enabled)
			m_scriptData->flags |= 0x10;
		else
			m_scriptData->flags &= ~0x10;

		return (m_scriptData->flags & 0x10) == 0x10;
	}

	bool ret = (m_scriptData->flags & 8) != 0;

	if (enabled)
		m_scriptData->flags |= 8;
	else
		m_scriptData->flags &= ~8;

	if (yOnly)
		m_scriptData->flags |= 4;
	else
		m_scriptData->flags &= ~4;

	return ret;
}
// Meant to weight the additive part of a blend, but only sets the balance that Setup2AnimBlend() uses.
void scripting::TScriptCharacter::Setup1AnimAnd1AdditiveBlend(float additiveweight) // FUNCTION: SHH 0x105abbe0
{
	TStyle::SetParams1AnimAnd1Additive(additiveweight);
}
// Sets the balance of a blend of two animations: 0 plays only the first one, 1 only the second.
void scripting::TScriptCharacter::Setup2AnimBlend(float ratio) // FUNCTION: SHH 0x105abc00
{
	TStyle::SetParams2Anim(ratio);
}

// Aims a two-pose blend up or down at a point, seen from a bone. The aim moves by at most maxChange a call.
float scripting::TScriptCharacter::Setup2PoseBlend(const TVector& targetLoc, float& lastAimY, float maxChange, float yRange, TIDString boneID, float weight) // FUNCTION: SHH 0x105abc20
{
	float xResult, yResult;
	Test5AnimBlend(targetLoc, 0.0f, yRange, boneID, 0.0f, &xResult, &yResult);

	float change = yResult - lastAimY;
	if (MAbs(change) > maxChange)
	{
		if (change > 0)
			change = maxChange;
		else
			change = -maxChange;
		yResult = lastAimY + change;
	}
	lastAimY = yResult;

	TStyle::SetParams2Pose(yResult);
	return yResult;
}

















// Aims a two-pose blend up or down at a point, seen from sourceLoc. yRange is the angle that gives the full
// pose, and the aim moves by at most maxChange per call. Returns the new aim, which is also kept in lastAimY.
float scripting::TScriptCharacter::Setup2PoseBlend(const TVector& targetLoc, float& lastAimY, float maxChange, float yRange, const TVector& sourceLoc, float weight) // FUNCTION: SHH 0x105abd70
{
	float xResult, yResult;
	Test5AnimBlend(targetLoc, 0.0f, yRange, sourceLoc, 0.0f, &xResult, &yResult);

	float change = yResult - lastAimY;
	if (MAbs(change) > maxChange)
	{
		if (change > 0)
			change = maxChange;
		else
			change = -maxChange;
		yResult = lastAimY + change;
	}
	lastAimY = yResult;

	TStyle::SetParams2Pose(yResult);
	return yResult;
}


















// Sets a two-pose blend directly, from -1 to 1. The sign selects the pose and the size sets its weight.
void scripting::TScriptCharacter::SetParams2Pose(float targetAimY) // FUNCTION: SHH 0x105abe70
{
	TStyle::SetParams2Pose(targetAimY);
}
// Sets the position of a three-animation blend, from -1 to 1 with the middle animation at 0.
void scripting::TScriptCharacter::Setup3AnimBlend(float ratio) // FUNCTION: SHH 0x105abe90
{
	TStyle::SetParams3Anim(ratio);
}

// Not implemented: only raises an assertion. Setup4AnimAndCenterBlend() is the working version.
void scripting::TScriptCharacter::Setup4AnimBlend(float movex, float movey, float& lastx, float& lasty, float innerRadius, float elapsed, float smoothness) // FUNCTION: SHH 0x105abeb0 // Verify the retail assertion and source line.
{



	ASSERT(0);
}
void scripting::TScriptCharacter::Setup4AnimAndCenterBlend(float movex, float movey, float& lastx, float& lasty, float innerRadius, float elapsed, float smoothness) // FUNCTION: SHH 0x105abef0
{







	float dx = movex - lastx;
	float dy = movey - lasty;


	float lenSq = dx * dx + dy * dy;
	float maxStep = elapsed * smoothness;
	if (lenSq > maxStep * maxStep)
	{




		float dist = sqrtf(lenSq);
		dx /= dist;
		dy /= dist;



		dx *= maxStep;
		dy *= maxStep;
		movex = lastx + dx;
		movey = lasty + dy;
	}









	float total = MAbs(movex) + MAbs(movey);



	if (total > innerRadius)
	{




		float x = movex / total;
		float y = movey / total;
		TStyle::SetParams4AnimAndCenter(x, y);
	}
	else
	{
		float x = movex / innerRadius;
		float y = movey / innerRadius;
		TStyle::SetParams4AnimAndCenter(x, y);
	}
	lastx = movex;
	lasty = movey;
}
float scripting::TScriptCharacter::Setup5AnimBlend(const TVector& targetLoc, float& lastAimX, float& lastAimY, float maxChange, float xRange, float yRange, TIDString boneID, float elapsed, float xBias, float weight) // FUNCTION: SHH 0x105ac160
{







	maxChange *= elapsed * 30.0f;
	float targetAimX;
	float targetAimY;
	Test5AnimBlend(targetLoc, xRange, yRange, boneID, xBias, &targetAimX, &targetAimY);



	float dx = targetAimX - lastAimX;
	float dy = targetAimY - lastAimY;
	float diffSq = dx * dx + dy * dy;
	if (diffSq > maxChange * maxChange)
	{
		float invDist = 1.0f / sqrtf(diffSq);
		dx *= maxChange * invDist;
		dy *= maxChange * invDist;
		targetAimX = lastAimX + dx;
		targetAimY = lastAimY + dy;
	}
	targetAimX *= weight;
	targetAimY *= weight;
	lastAimX = targetAimX;
	lastAimY = targetAimY;
	TStyle::SetParams5Anim(targetAimX, targetAimY);





	return targetAimX;
}

// Aims a blend of a base animation and four corner poses along a look direction. The aim moves by at most
// maxChange per 1/30 second, xRange and yRange are the angles that give the full pose, and weight scales the
// result. Returns the new horizontal aim.
float scripting::TScriptCharacter::Setup5AnimBlendLookDir(const TVector& lookDir, float& lastAimX, float& lastAimY, float maxChange, float xRange, float yRange, float elapsed, float xBias, float weight) // FUNCTION: SHH 0x105ac380
{







	maxChange *= elapsed * 30.0f;
	float targetAimX;
	float targetAimY;
	Test5AnimBlendLookDir(lookDir, xRange, yRange, xBias, &targetAimX, &targetAimY);



	float dx = targetAimX - lastAimX;
	float dy = targetAimY - lastAimY;
	float diffSq = dx * dx + dy * dy;
	if (diffSq > maxChange * maxChange)
	{
		float invDist = 1.0f / sqrtf(diffSq);
		dx *= maxChange * invDist;
		dy *= maxChange * invDist;
		targetAimX = lastAimX + dx;
		targetAimY = lastAimY + dy;
	}
	targetAimX *= weight;
	targetAimY *= weight;
	lastAimX = targetAimX;
	lastAimY = targetAimY;
	TStyle::SetParams5Anim(targetAimX, targetAimY);





	return targetAimX;
}

// Works out how far a five-animation blend must turn to aim from a bone at a point. The results are fractions
// of xRange and yRange, and may go beyond 1.
float scripting::TScriptCharacter::Test5AnimBlend(const TVector& targetLoc, float xRange, float yRange, TIDString boneID, float xBias, float* xResult, float* yResult) // FUNCTION: SHH 0x105ac550
{
	short blendPivotIndex = 0;
	if (!m_owner->GetBoneIndex(boneID, blendPivotIndex)) // RULE-EXCEPTION: R17, original has empty if body (Slayer_d.pdb 5-line gap 3143-3147 with no debug code)
	{
	}
	TMatrix4 aimBone;
	TAnimationAPI::Skel_GetBoneTransformInWorldSpace(m_owner->m_pMesh->GetSkelInst(), blendPivotIndex, aimBone);
	TVector toTarget;
	toTarget = TVector(targetLoc.x - aimBone.rl.x, targetLoc.y - aimBone.rl.y, targetLoc.z - aimBone.rl.z);
	return Test5AnimBlendLookDir(toTarget, xRange, yRange, xBias, xResult, yResult);
}



// FUNCTION: SHH 0x105ac6e0 // Verify the look direction temporary and forwarding arguments.



// Same as above, but aims from a given point instead of a bone.
float scripting::TScriptCharacter::Test5AnimBlend(const TVector& targetLoc, float xRange, float yRange, const TVector& sourceloc, float xBias, float* xResult, float* yResult)
{
	TVector toTarget = targetLoc - sourceloc;
	return Test5AnimBlendLookDir(toTarget, xRange, yRange, xBias, xResult, yResult);
}




// Splits a look direction, turned by xBias degrees, into sideways and upward angles from the character's
// facing. Each angle is returned as a fraction of its range: positive to the right and up, beyond 1 when out of
// range.
float scripting::TScriptCharacter::Test5AnimBlendLookDir(const TVector& lookDir, float xRange, float yRange, float xBias, float* xResult, float* yResult) // FUNCTION: SHH 0x105ac730
{
	TVector facing;
	facing = m_owner->Mtx_GetWorld().rz;
	TVector dir;
	dir.x = lookDir.x; dir.y = lookDir.y; dir.z = lookDir.z;
	TMatrix3 biasrot;
	Matrix3Construct(biasrot, 0.0f, -xBias * 0.017453292f, 0.0f);
	TVector tmp;
	tmp.x = dir.x; tmp.y = dir.y; tmp.z = dir.z;
	Matrix3Transform(&dir, &biasrot, &tmp);
	dir.Normalize();
	TVector up;
	up.x = 0.0f; up.y = 1.0f; up.z = 0.0f;
	TVector right;
	right = facing % up;
	float fwdDot = dir ^ facing;
	float rightDot = dir ^ right;
	float upDot = dir ^ up;
	float xAngle = MATan(fwdDot, rightDot) * 57.29578f;
	if (xAngle > 180.0f)
		xAngle -= 360.0f;
	xAngle /= -xRange;
	float yAngle = MATan(fwdDot, upDot) * 57.29578f;
	if (yAngle > 180.0f)
		yAngle -= 360.0f;
	yAngle /= yRange;
	if (xResult)
		*xResult = xAngle;
	if (yResult)
		*yResult = yAngle;
	return xAngle;
}





















// Sets the horizontal and vertical position, each from -1 to 1, of a five-animation blend. Same as
// Setup5AnimRatio().
void scripting::TScriptCharacter::SetupNPoseBlendRatios(float x, float y) // FUNCTION: SHH 0x105aca80
{
	TStyle::SetParams5Anim(x, y);
}

// Sets the horizontal and vertical position, each from -1 to 1, of a five-animation blend.
void scripting::TScriptCharacter::Setup5AnimRatio(float x, float y) // FUNCTION: SHH 0x105acab0 // Awaiting comparison of the style wrapper.
{
	TStyle::SetParams5Anim(x, y);
}
// Applies the current blend settings to the animation that is playing in the slot.
void scripting::TScriptCharacter::UpdateBlendRatio(int slot, float weight) // FUNCTION: SHH 0x105acae0
{

	if (slot >= m_owner->m_pMesh->GetNumSlots() || !m_sequences[slot])
		return;

	TAnimPlayState* playstate = &m_owner->m_pMesh->GetSlotState(slot).GetPlayState();

	TStyle* remappedanim = GetRemappedSequence(m_sequences[slot]->GetSeqIndex());

	if (remappedanim)
		remappedanim->UpdateWeight(playstate, weight);
	else
		m_sequences[slot]->GetStyleData()->UpdateWeight(playstate, weight);
}



// Applies the current blend settings to the animation of the grapple partner, or of the target if there is no
// partner.
void scripting::TScriptCharacter::UpdateGrappleTargetBlendRatio(int slot, float weight) // FUNCTION: SHH 0x105acbc0
{
	ASSERT(!ScriptFunc_GetStreamMode());

	ICharacter* pTarget = 0;




	pTarget = m_scriptData->m_grappleManager->GetPartner(0);

	if (!pTarget)
		pTarget = rtti_cast<ICharacter>(TGO::GetObject(m_scriptData->m_pTargetFinder->GetTarget(), false));

	ASSERT((pTarget != NULL) && !pTarget->Disabled());

	pTarget->m_script->UpdateBlendRatio(slot, weight);
}
void scripting::TScriptCharacter::GetPositionOfTarget(int id, TVector* vec) // FUNCTION: SHH 0x105accb0
{
	if (IObject* o = TGO::GetObject(id, false))
	{
		if (ICharacter* c = rtti_cast<ICharacter>(o))
		{



			TMatrix4 headMat;

			c->GetHeadBoneWorldMatrix(headMat);

			*vec = headMat.rl;
		}
		else
			*vec = o->Mtx_GetWorld().rl;
	}
	else
		vec->Set(1.0e38f, 1.0e38f, 1.0e38f);
}
// Outputs the position of an object's origin, or 1.0e38 on each axis if the object does not exist.
void scripting::TScriptCharacter::GetFeetPositionOfTarget(int id, TVector* vec) // FUNCTION: SHH 0x105acd80
{
	if (IObject* o = TGO::GetObject(id, false))

		*vec = o->Mtx_GetWorld().rl;
	else

		vec->Set(1.0e38f, 1.0e38f, 1.0e38f);
}

// Adds an animation with its category conditions to a layer rule. Nothing plays the animations of layer rules.
void scripting::TScriptCharacter::LayerRule(int layerID, const char* pAnimName, int boneGroup, float speed, int startFrame, const TBitField<96>& requiredCategory, const TBitField<96>& preventCategory) // FUNCTION: SHH 0x105ace00
{



	TArray<TRule_LayerRule>& dRule = m_scriptData->nav.dRule_LayerRule;

	TRule_LayerRuleData newData(pAnimName, static_cast<TCBoneGroup>(boneGroup), speed, startFrame, requiredCategory, preventCategory);


	for (int n = 0; n < dRule.Length(); ++n)
	{
		if (dRule[n].m_id == layerID)
		{
			dRule.At(n).m_dData.Add(newData);
			return;
		}
	}


	dRule.Add(TRule_LayerRule(layerID));
	dRule.At(dRule.Length() - 1).m_dData.Add(newData);
}
// Turns a layer rule on or off and gives it a free slot, though nothing plays the animations of layer rules.
void scripting::TScriptCharacter::SetLayerRule(int layerID, bool bStatus) // FUNCTION: SHH 0x105acf50
{
	TArray<TRule_LayerRule>& dRule = m_scriptData->nav.dRule_LayerRule;
	TRule_LayerRule* pRule = 0;
	for (int n = 0; n < dRule.Length(); n++)
	{
		if (dRule[n].m_id == layerID)
		{
			pRule = &dRule[n];
			break;
		}
	}










	ASSERTMSG(pRule, TErrorString("Cannot find a layer rule with id %i", layerID));
	if (pRule)
	{
		pRule->m_bStatus = bStatus;
		if (bStatus)
		{
			if (pRule->m_animSlot <= 0)
			{
				int validSlot = 0;
				for (int slotTest = 31; slotTest > 0; slotTest--)
				{
					bool bUsed = false;
					for (int n = 0; n < dRule.Length(); n++)
					{
						if (dRule[n].m_bStatus && dRule[n].m_animSlot == slotTest)
							bUsed = true;
					}
					if (!bUsed)
					{
						validSlot = slotTest;
						break;
					}
				}
				if (validSlot != 0)
				{
					m_owner->UpdateLayerRule();
					pRule->m_animSlot = validSlot;
				}
				else
				{





					ASSERTMSG(FALSE, TErrorString("Tried to activate a layer rule but ran out of empty anim slots. Tell Michel if this is not a script error."));
				}
			}
		}
		else { m_owner->UpdateLayerRule(); }
	} }
const TVector& scripting::TScriptCharacter::GetBonePos(TIDString boneID) // FUNCTION: SHH 0x105ad1b0
{


	short blendPivotIndex = 0;

	if (!m_owner->GetBoneIndex(boneID, blendPivotIndex)) // RULE-EXCEPTION: R17, original has empty if body (Slayer_d.pdb 5-line gap 3404-3408 with no debug code)
	{
	}
	TMatrix4 aimBone;



	TAnimationAPI::Skel_GetBoneTransformInWorldSpace(m_owner->m_pMesh->GetSkelInst(), blendPivotIndex, aimBone);

	return aimBone.rl;
}
const TVector& scripting::TScriptCharacter::GetBonePosByIndex(short boneIndex, int targetID) // FUNCTION: SHH 0x105ad260
{




	TMatrix4 boneWorld;


	ASSERTMSG(targetID, "Trying to get a bone pos for an invalid target.");

	if (targetID > 0)
	{
		ICharacter* pTarget = rtti_cast<ICharacter>(TGO::GetObject(targetID, false));
		ASSERT(pTarget);
		pTarget->GetBoneWorldMatrixByIndex(boneIndex, boneWorld);
	}
	else
		m_owner->GetBoneWorldMatrixByIndex(boneIndex, boneWorld);
	return boneWorld.rl;
}
TMatrix4 scripting::TScriptCharacter::GetBoneMat(TIDString boneID) // FUNCTION: SHH 0x105ad3a0
{


	short blendPivotIndex = 0;

	if (!m_owner->GetBoneIndex(boneID, blendPivotIndex)) // RULE-EXCEPTION: R17, original has empty if body (Slayer_d.pdb 5-line gap 3442-3446 with no debug code)
	{
	}
	TMatrix4 aimBone;


	TAnimationAPI::Skel_GetBoneTransformInWorldSpace(m_owner->m_pMesh->GetSkelInst(), blendPivotIndex, aimBone);

	return aimBone;
}
// Converts an offset in the character's own space into a world position.
TVector scripting::TScriptCharacter::GetOffsetWorldPos(float xOffset, float yOffset, float zOffset) // FUNCTION: SHH 0x105ad450
{


	TMatrix4 mWorldMat = GetCharacterMatrix(-1);
	TVector vOffset(xOffset, yOffset, zOffset);

	TVector vOffsetWorldLoc;
	Matrix4TransformList(&vOffsetWorldLoc, &mWorldMat, &vOffset, 1, sizeof(TVector));
	return vOffsetWorldLoc;
}
// Converts an offset in a bone's own space into a world position.
TVector scripting::TScriptCharacter::GetOffsetBonePos(TIDString boneID, float xOffset, float yOffset, float zOffset) // FUNCTION: SHH 0x105ad4e0
{


	TMatrix4 mBoneMat = GetBoneMat(boneID);
	TVector vOffset(xOffset, yOffset, zOffset);
	TVector vOffsetBoneLoc;
	Matrix4TransformList(&vOffsetBoneLoc, &mBoneMat, &vOffset, 1, sizeof(TVector));

	return vOffsetBoneLoc;
}
// Adds a bone that attackers can home in on. The list is cleared again at every tick of the character.
void scripting::TScriptCharacter::AddHomingBone(TIDString boneID) // FUNCTION: SHH 0x105ad5c0
{
	short bone = -1;

	if (m_owner->GetBoneIndex(boneID, bone))

		m_owner->pState->AddHomingBone(bone);

}
// Names the bone group that belongs to an animation slot. Call it in define_classinfo only.
void scripting::TScriptCharacter::RegisterBoneGroup(int slot, const char* boneGroup) // FUNCTION: SHH 0x105ad650 // Pending comparison with the retail body.
{









	ASSERTMSG((IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->bDisablePrecache) || IStandard->base.pIF->pRes->IsDebugLockEnabled() || IStandard->base.pIF->pRes->IsPackMode() || IStandard->base.pIF->pRes->IsPreCaching(), "RegisterBoneGroups must now be done in define_classinfo");
	m_classInfo->m_boneGroups.Add(TScriptCharacterInfo::TBoneGroup(slot, boneGroup));
}
// Starts a sequence on one bone group, on top of whatever plays in the other slots.
void scripting::TScriptCharacter::PlayLayeredSequence(short seqIndex, int boneGroup, int tweenTicks, int tweenOutTicks, int startTick, float tweenAnimSpeed, bool allowTransToSelf) // FUNCTION: SHH 0x105ad780
{
	TSequence* seq = GetSeqPtr(seqIndex);
	ExecuteTransition(seq, tweenTicks, startTick, boneGroup, tweenOutTicks, tweenAnimSpeed, false, allowTransToSelf);
}

// Fades out the sequence in a slot over the given number of ticks. Its Exit event is sent at once. Gives a
// warning if the slot is empty.
void scripting::TScriptCharacter::StopLayeredSequence(int slot, int tweenOutTicks) // FUNCTION: SHH 0x105ad800
{



	if (slot < 0)
		slot = 0;

	if (!m_sequences[slot])
	{
		Warning(WARNING_Scripting, TString("Warning Trying to stop a layered sequence and there isn't one being layered"));
		return;
	}

	m_sequences[slot]->OnEvent(this, TAnimEventCondition::Exit);
	m_owner->InformLeavingSequence(m_sequences[slot], slot);


	float tweenOutLength = MMax(0.0001f, tweenOutTicks * TTickTime::m_tickTime);

	m_frameManagers[slot].SetTweenOutLength(tweenOutLength);



}
// Returns true if the slot plays a sequence, or the given one, optionally not counting one that fades out.
bool scripting::TScriptCharacter::IsLayeredSequencePlaying(int slot, bool bIgnoreTweeningOut, short optionalSequenceMatchIndex) // FUNCTION: SHH 0x105ad980
{


	if (optionalSequenceMatchIndex < 0)
		return m_sequences[slot] && (!bIgnoreTweeningOut || !m_frameManagers[slot].IsTweeningOut());
	return m_sequences[slot] == GetSeqPtr(optionalSequenceMatchIndex) && (!bIgnoreTweeningOut || !m_frameManagers[slot].IsTweeningOut());
}
// Returns true if the slot plays exactly this sequence, optionally not counting one that is fading out.
bool scripting::TScriptCharacter::IsLayeredSeqPtrPlaying(int slot, bool bIgnoreTweeningOut, scripting::TSequence* seqPtrMatchIndex) // FUNCTION: SHH 0x105ada90
{


	if (!m_sequences[slot])
		return false;

	return m_sequences[slot] == seqPtrMatchIndex && (!bIgnoreTweeningOut || !m_frameManagers[slot].IsTweeningOut());
}
// Adds to the power level of this character's unblocked attacks, for this sequence or permanently.
void scripting::TScriptCharacter::ShiftAttackPowerLevel(int shift, bool bPermanent) // FUNCTION: SHH 0x105adb10
{
	m_owner->m_shiftAttackPowerLevel = shift;

	if (bPermanent)
		m_scriptData->flags |= 0x1000;
	else
		m_scriptData->flags &= ~0x1000;
}
// Lowers the power level of attacks that hit this character while it is not blocking.
void scripting::TScriptCharacter::ShiftDefensePowerLevel(int shift, bool bPermanent) // FUNCTION: SHH 0x105adb70
{
	m_owner->m_shiftDefensePowerLevel = shift;

	if (bPermanent)
		m_scriptData->flags |= 0x800;
	else
		m_scriptData->flags &= ~0x800;
}
// Lowers the power level of attacks that this character blocks, for this sequence or permanently.
void scripting::TScriptCharacter::ShiftDefenseBlockPowerLevel(int shift, bool bPermanent) // FUNCTION: SHH 0x105adbd0
{
	m_owner->m_shiftDefenseBlockPowerLevel = shift;

	if (bPermanent)
		m_scriptData->flags |= 0x2000;
	else
		m_scriptData->flags &= ~0x2000;
}
// Adds to the power level of this character's attacks when they are blocked.
void scripting::TScriptCharacter::ShiftAttackBlockPowerLevel(int shift, bool bPermanent) // FUNCTION: SHH 0x105adc30
{
	m_owner->m_shiftAttackBlockPowerLevel = shift;

	if (bPermanent)
		m_scriptData->flags |= 0x4000;
	else
		m_scriptData->flags &= ~0x4000;
}
// Protects against attacks up to a power level. The percentages are the damage and push that still get through.
void scripting::TScriptCharacter::Immunity(int powerLevel, float immuneDamagePercent, float immuneMomentumPercent, const char* pScript, bool bPlayReaction, int options) // FUNCTION: SHH 0x105adc90
{


	m_owner->Immunity_Add(TImmunityEntry(powerLevel, 0, immuneDamagePercent, immuneMomentumPercent, pScript, bPlayReaction, options, 0));
}
// Removes the immunities that have any of these options, or with 0 all except those marked to be kept.
void scripting::TScriptCharacter::ClearImmunity(int options) // FUNCTION: SHH 0x105adcf0
{
	m_owner->Immunity_Clear(options);

}

// Loads an animated camera file and returns its handle, or -1 if the file does not exist.
int scripting::TScriptCharacter::AnimCam_Load(const char* filename) // FUNCTION: SHH 0x105add10
{
	return static_cast<IAnimCamManager*>(IAnimCamManager::GetSingleton())->Load(filename);

}
// Asks for an animated camera file to be loaded in advance. Returns false if the file does not exist.
bool scripting::TScriptCharacter::AnimCam_PreCache(const char* filename) // FUNCTION: SHH 0x105add40
{
	return static_cast<IAnimCamManager*>(IAnimCamManager::GetSingleton())->PreCacheAnim(filename);

}
// Returns the handle of an animated camera file that has been loaded, or -1.
int scripting::TScriptCharacter::AnimCam_GetId(const char* filename) // FUNCTION: SHH 0x105add60
{
	return static_cast<IAnimCamManager*>(IAnimCamManager::GetSingleton())->GetCameraIndex(filename);

}
// Plays the best path of a set, relative to this character. Returns its index in the set, or -1.
int scripting::TScriptCharacter::AnimCam_Play(const TAnimatedCameraPotentialPathSet& pathSet) // FUNCTION: SHH 0x105add80
{


	if (TInGameSequenceEditor::Instance()->CharacterSelected() && TInGameSequenceEditor::Instance()->GetSelectedCharacterScriptCharacter() == this)

		return 0;



	pathSet.SetRelativeToCharacterID(m_owner->GetID());

	return static_cast<IAnimCamManager*>(IAnimCamManager::GetSingleton())->Play(pathSet);
}
// Plays the last animated camera path again, still relative to the character it was first played for.
int scripting::TScriptCharacter::AnimCam_PlayLast() // FUNCTION: SHH 0x105ade00
{


	if (TInGameSequenceEditor::Instance()->CharacterSelected() && TInGameSequenceEditor::Instance()->GetSelectedCharacterScriptCharacter() == this)

		return 0;



	TAnimatedCameraPotentialPathSet lastPath = static_cast<IAnimCamManager*>(IAnimCamManager::GetSingleton())->GetLastPathSet();
	lastPath.SetRelativeToCharacterID(m_owner->GetID());
	return static_cast<IAnimCamManager*>(IAnimCamManager::GetSingleton())->PlayLast();
}
// Stops the animated camera.
void scripting::TScriptCharacter::AnimCam_Stop() // FUNCTION: SHH 0x105adf20
{
	static_cast<IAnimCamManager*>(IAnimCamManager::GetSingleton())->StopAll();

}



// Returns true if something blocks the view from this camera path to the character for 0.1 seconds or longer.
// The ray length has no effect.
bool scripting::TScriptCharacter::AnimCam_IsPathObscured(int handle, int path, float rayLength0to1) // FUNCTION: SHH 0x105adf50
{
	ASSERT(handle != -1);
	if (handle == -1)
		return false;
	return static_cast<IAnimCamManager*>(IAnimCamManager::GetSingleton())->IsObscured(handle, path, m_owner, 0.1f, rayLength0to1);
}
int scripting::TScriptCharacter::AnimCam_GetNumPaths(int handle) // FUNCTION: SHH 0x105adfd0
{
	ASSERT(handle != -1);
	if (handle == -1)
		return 0;
	return static_cast<IAnimCamManager*>(IAnimCamManager::GetSingleton())->GetNumPaths(handle);
}
// Ranks camera paths 0 to 3 (one per quadrant) so that the one nearest the camera comes first; path 4 is last.
void scripting::TScriptCharacter::AnimCam_FillInPathSetBasedOnQuadrant(TAnimatedCameraPotentialPathSet& pathSet, float blendIn, float blendOut, bool bMoveWhileBlending, TINTERPTYPE interpType) // FUNCTION: SHH 0x105ae030
{
	pathSet.RemoveAllPotentialPaths();
	switch (static_cast<IAnimCamManager*>(IAnimCamManager::GetSingleton())->GetCurrentCameraQuadrant())
	{
	case 0:
		pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 0, blendIn, blendOut, bMoveWhileBlending, interpType));
		pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(2, 1, blendIn, blendOut, bMoveWhileBlending, interpType));
		pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(3, 2, blendIn, blendOut, bMoveWhileBlending, interpType));
		pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(4, 3, blendIn, blendOut, bMoveWhileBlending, interpType));
		break;
	case 1:
		pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(2, 0, blendIn, blendOut, bMoveWhileBlending, interpType));
		pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 1, blendIn, blendOut, bMoveWhileBlending, interpType));
		pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(4, 2, blendIn, blendOut, bMoveWhileBlending, interpType));
		pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(3, 3, blendIn, blendOut, bMoveWhileBlending, interpType));
		break;
	case 2:
		pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(3, 0, blendIn, blendOut, bMoveWhileBlending, interpType));
		pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(4, 1, blendIn, blendOut, bMoveWhileBlending, interpType));
		pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 2, blendIn, blendOut, bMoveWhileBlending, interpType));
		pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(2, 3, blendIn, blendOut, bMoveWhileBlending, interpType));
		break;
	case 3:
		pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(4, 0, blendIn, blendOut, bMoveWhileBlending, interpType));
		pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(3, 1, blendIn, blendOut, bMoveWhileBlending, interpType));
		pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(2, 2, blendIn, blendOut, bMoveWhileBlending, interpType));
		pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, 3, blendIn, blendOut, bMoveWhileBlending, interpType));
		break;
	}
	pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(5, 4, blendIn, blendOut, bMoveWhileBlending, interpType));
}










// Returns the index of the path that would be chosen from the set right now, or -1, without playing it.
int scripting::TScriptCharacter::AnimCam_WhichPathWouldYouPlayNow(TAnimatedCameraPotentialPathSet& pathSet) // FUNCTION: SHH 0x105ae870
{
	return static_cast<IAnimCamManager*>(IAnimCamManager::GetSingleton())->Choose(pathSet);
}
// Plays one path of an animated camera relative to this character, or returns -1 if its view is blocked.
int scripting::TScriptCharacter::AnimCam_PlayPath(int animCamHandle, int path, float blendInSecs, float blendOutSecs, bool bMoveWhileTweening, TINTERPTYPE interpType) // FUNCTION: SHH 0x105ae8a0
{


	if (TInGameSequenceEditor::Instance()->CharacterSelected() && TInGameSequenceEditor::Instance()->GetSelectedCharacterScriptCharacter() == this)

		return 0;


	TAnimatedCameraPotentialPathSet pathSet(animCamHandle);
	pathSet.AddPotentialPath(TAnimatedCameraPotentialPath(1, path, blendInSecs, blendOutSecs, bMoveWhileTweening, interpType));
	return AnimCam_Play(pathSet);
}
// Plays the animated camera path for the camera's quadrant around the player, or the next with a clear view.
int scripting::TScriptCharacter::AnimCam_PlayBestPathBasedOnQuadrant(int animCamHandle, float blendInSecs, float blendOutSecs, bool bMoveWhileTweening, TINTERPTYPE interpType) // FUNCTION: SHH 0x105ae9e0
{


	if (TInGameSequenceEditor::Instance()->CharacterSelected() && TInGameSequenceEditor::Instance()->GetSelectedCharacterScriptCharacter() == this)

		return 0;


	TAnimatedCameraPotentialPathSet pathSet(animCamHandle);
	AnimCam_FillInPathSetBasedOnQuadrant(pathSet, blendInSecs, blendOutSecs, bMoveWhileTweening, interpType);
	return AnimCam_Play(pathSet);
}
// Returns the setting that ties animated cameras to the character's animation speed. No camera code uses it.
bool scripting::TScriptCharacter::AnimCam_IsLockedToCharAnimTimeScale() // FUNCTION: SHH 0x105aead0
{
	return IAnimCamManager::IsCamLockedToCharAnimTimeScale();
}
void scripting::TScriptCharacter::AnimCam_SetLockedToCharAnimTimeScale(bool locked) // FUNCTION: SHH 0x105aeae0
{
	IAnimCamManager::SetLockedToCharAnimTimeScale(locked);
}
// Scales the movement, not the rotation, of an animation placed by an animation helper object (AHO).
void scripting::TScriptCharacter::SetAnimTranslationOnlyScalingFactor(float factor) // FUNCTION: SHH 0x105aeb00 // Verify the owner accessor and member offset.
{

	m_owner->SetAnimTranslationOnlyScalingFactor(factor);
}
// Sets whether the animated camera that is playing loops. Playing or stopping a camera turns looping off.
void scripting::TScriptCharacter::AnimCam_SetLooping(bool bLooping) // FUNCTION: SHH 0x105aeb30
{
	static_cast<IAnimCamManager*>(IAnimCamManager::GetSingleton())->SetLooping(bLooping);
}
// Returns true if an animated camera is playing.
bool scripting::TScriptCharacter::AnimCam_IsAnyPlaying() // FUNCTION: SHH 0x105aeb50
{
	return static_cast<IAnimCamManager*>(IAnimCamManager::GetSingleton())->IsPlaying();
}


// FUNCTION: SHH 0x105b2620 ?Add@?$TArray@UTBoneGroup@TScriptCharacterInfo@scripting@@@@QAEHABUTBoneGroup@TScriptCharacterInfo@scripting@@@Z
// FUNCTION: SHH 0x105b2d10 ?Expand@?$TArray@UTBoneGroup@TScriptCharacterInfo@scripting@@@@AAEXH@Z
// FUNCTION: SHH 0x105b2db0 ?MoveToNewBuffer@?$TArray@UTBoneGroup@TScriptCharacterInfo@scripting@@@@AAEXXZ
// FUNCTION: SHH 0x105b2e90 ?At@?$TArray@UTSequenceMapping@scripting@@@@QAEAAUTSequenceMapping@scripting@@H@Z
// FUNCTION: SHH 0x105b3800 ?SetAllocLength@?$TArray@UTBoneGroup@TScriptCharacterInfo@scripting@@@@QAEXH@Z
// FUNCTION: SHH 0x105b3a30 ?Allocate@?$TArray@UTBoneGroup@TScriptCharacterInfo@scripting@@@@CAPAUTBoneGroup@TScriptCharacterInfo@scripting@@H@Z
// FUNCTION: SHH 0x105b41a0 ?Erase@?$TArray@UTBoneGroup@TScriptCharacterInfo@scripting@@@@QAEXPAUTBoneGroup@TScriptCharacterInfo@scripting@@0@Z









// FUNCTION: SHH 0x105b2140 ??0?$TArray@UTRule_LayerRuleData@@@@QAE@XZ

// FUNCTION: SHH 0x105b21c0 ?Add@?$TArray@UTRule_LayerRuleData@@@@QAEHABUTRule_LayerRuleData@@@Z

// FUNCTION: SHH 0x105b23d0 ?Add@?$TArray@UTRule_LayerRule@@@@QAEHABUTRule_LayerRule@@@Z

// FUNCTION: SHH 0x105b29c0 ??0?$TArray@UTRule_LayerRuleData@@@@QAE@ABU0@@Z

// FUNCTION: SHH 0x105b2a90 ?Expand@?$TArray@UTRule_LayerRuleData@@@@AAEXH@Z

// FUNCTION: SHH 0x105b2b30 ?MoveToNewBuffer@?$TArray@UTRule_LayerRuleData@@@@AAEXXZ

// FUNCTION: SHH 0x105b2bb0 ?Expand@?$TArray@UTRule_LayerRule@@@@AAEXH@Z

// FUNCTION: SHH 0x105b2c50 ?MoveToNewBuffer@?$TArray@UTRule_LayerRule@@@@AAEXXZ

// FUNCTION: SHH 0x105b3310 ?Add@?$TArray@UTRule_LayerRuleData@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x105b33a0 ?SetAllocLength@?$TArray@UTRule_LayerRuleData@@@@QAEXH@Z

// FUNCTION: SHH 0x105b3500 ?Allocate@?$TArray@UTRule_LayerRuleData@@@@CAPAUTRule_LayerRuleData@@H@Z

// FUNCTION: SHH 0x105b3610 ?SetAllocLength@?$TArray@UTRule_LayerRule@@@@QAEXH@Z

// FUNCTION: SHH 0x105b37b0 ?Allocate@?$TArray@UTRule_LayerRule@@@@CAPAUTRule_LayerRule@@H@Z

// FUNCTION: SHH 0x105b3df0 ?Erase@?$TArray@UTRule_LayerRuleData@@@@QAEXPAUTRule_LayerRuleData@@0@Z

// FUNCTION: SHH 0x105b3ef0 ??$Add@PBUTRule_LayerRuleData@@@?$TArray@UTRule_LayerRuleData@@@@QAEXPBUTRule_LayerRuleData@@0@Z

// FUNCTION: SHH 0x105b3ff0 ?Erase@?$TArray@UTRule_LayerRule@@@@QAEXPAUTRule_LayerRule@@0@Z

// FUNCTION: SHH 0x105b44a0 ??4?$TArray@UTRule_LayerRuleData@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x105b47d0 ?Reset@?$TArray@UTRule_LayerRuleData@@@@QAEXXZ


// FUNCTION: SHH 0x105b2780 ?Add@?$TArray@UTAITrans@@@@QAEHABUTAITrans@@@Z

// FUNCTION: SHH 0x105b2f80 ?Expand@?$TArray@UTAITrans@@@@AAEXH@Z

// FUNCTION: SHH 0x105b3020 ?MoveToNewBuffer@?$TArray@UTAITrans@@@@AAEXXZ

// FUNCTION: SHH 0x105b3100 ?At@?$TArray@UTAICounterRule@@@@QAEAAUTAICounterRule@@H@Z

// FUNCTION: SHH 0x105b3a80 ?SetAllocLength@?$TArray@UTAITrans@@@@QAEXH@Z

// FUNCTION: SHH 0x105b3cb0 ?Allocate@?$TArray@UTAITrans@@@@CAPAUTAITrans@@H@Z

// FUNCTION: SHH 0x105b3d00 ?At@?$TArray@UTGTargetProspect@@@@QAEAAUTGTargetProspect@@H@Z

// FUNCTION: SHH 0x105b42a0 ?Erase@?$TArray@UTAITrans@@@@QAEXPAUTAITrans@@0@Z


// FUNCTION: SHH 0x105b2120 ??1TRule_LayerRule@@QAE@XZ
// FUNCTION: SHH 0x105b28d0 ??0TRule_LayerRuleData@@QAE@ABU0@@Z
// FUNCTION: SHH 0x105b3550 ??$UninitializedCopy@PAUTRule_LayerRuleData@@PAU1@@opt@@YAXPAUTRule_LayerRuleData@@00@Z
// FUNCTION: SHH 0x105b3f30 ??$Move@PAUTRule_LayerRuleData@@PAU1@@opt@@YAXPAUTRule_LayerRuleData@@00@Z
// FUNCTION: SHH 0x105b4110 ??$Move@PAUTRule_LayerRule@@PAU1@@opt@@YAXPAUTRule_LayerRule@@00@Z
// FUNCTION: SHH 0x105b43b0 ??4TRule_LayerRuleData@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x105b4580 ??$placement_new@UTRule_LayerRule@@U1@@@YAPAUTRule_LayerRule@@PAXABU0@@Z

// FUNCTION: SHH 0x105b31f0 ??$SortProspects@UTSortProspectsDefault@@@TTargetFinder@@IAEXAAU?$TArray@UTGTargetProspect@@@@AAUTSortProspectsDefault@@@Z // Verify the comparator and VC8 sort expansion.

// FUNCTION: SHH 0x105b4640 ??$_Sort@PAUTGTargetProspect@@HUTSortProspectsDefault@@@std@@YAXPAUTGTargetProspect@@0HUTSortProspectsDefault@@@Z // Verify the comparator and VC8 sort expansion.
// FUNCTION: SHH 0x105b48a0 ??$_Unguarded_partition@PAUTGTargetProspect@@UTSortProspectsDefault@@@std@@YA?AU?$pair@PAUTGTargetProspect@@PAU1@@0@PAUTGTargetProspect@@0UTSortProspectsDefault@@@Z // Verify the comparator and VC8 sort expansion.
// FUNCTION: SHH 0x105b5200 ??$make_heap@PAUTGTargetProspect@@UTSortProspectsDefault@@@std@@YAXPAUTGTargetProspect@@0UTSortProspectsDefault@@@Z // Verify the comparator and VC8 sort expansion.
// FUNCTION: SHH 0x105b5300 ??$_Insertion_sort@PAUTGTargetProspect@@UTSortProspectsDefault@@@std@@YAXPAUTGTargetProspect@@0UTSortProspectsDefault@@@Z // Verify the comparator and VC8 sort expansion.
// FUNCTION: SHH 0x105b5530 ??$_Median@PAUTGTargetProspect@@UTSortProspectsDefault@@@std@@YAXPAUTGTargetProspect@@00UTSortProspectsDefault@@@Z // Verify the comparator and VC8 sort expansion.
// FUNCTION: SHH 0x105b5670 ??$_Sort_heap@PAUTGTargetProspect@@UTSortProspectsDefault@@@std@@YAXPAUTGTargetProspect@@0UTSortProspectsDefault@@@Z // Verify the comparator and VC8 sort expansion.
// FUNCTION: SHH 0x105b57b0 ??$_Med3@PAUTGTargetProspect@@UTSortProspectsDefault@@@std@@YAXPAUTGTargetProspect@@00UTSortProspectsDefault@@@Z // Verify the comparator and VC8 sort expansion.
// FUNCTION: SHH 0x105b5a20 ??$_Adjust_heap@PAUTGTargetProspect@@HU1@UTSortProspectsDefault@@@std@@YAXPAUTGTargetProspect@@HHU1@UTSortProspectsDefault@@@Z // Verify the comparator and VC8 sort expansion.
// FUNCTION: SHH 0x105b5bc0 ??$_Push_heap@PAUTGTargetProspect@@HU1@UTSortProspectsDefault@@@std@@YAXPAUTGTargetProspect@@HHU1@UTSortProspectsDefault@@@Z // Verify the comparator and VC8 sort expansion.








// FUNCTION: SHH 0x105b5cc0 ??$_Rotate@PAUTGTargetProspect@@HU1@@std@@YAXPAUTGTargetProspect@@00PAH0@Z // The VC8 STL instance still needs byte verification.






























