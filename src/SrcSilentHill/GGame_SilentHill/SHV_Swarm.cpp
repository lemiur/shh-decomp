#include "RenderAPI.h"
#include "XMLHeader.h"
#include "SHV_CharClassNames.h"
#include "SHV_Swarm.h"
#include <StdDynArray.hpp>
#include "../../SrcCore/GCore/GObjects/CameraTools.h"
#include "ICharacter.h"
#include "GO.h"
#include "SHV_IType.h"
TArray<TSwarmAttachmentManager::TSwarmBone> TSwarmAttachmentManager::sm_bones;
bool TSwarmAttachmentManager::sm_bonesSetup = false;
bool TSwarmAttachmentManager::TSwarmBone::IsOccupied() // FUNCTION: SHH 0x10ce9020
{
	if (GetOccupant() == 0)
	{
		return false;
	}
	return true;
}
// Records which bug sits on this point; 0 frees it.
void TSwarmAttachmentManager::TSwarmBone::SetOccupant(int occupantID) // FUNCTION: SHH 0x10ce9050
{
	m_occupantID = occupantID;
}
// Starts without an attachment point. The points themselves are shared by all swarm bugs.
TSwarmAttachmentManager::TSwarmAttachmentManager(int ownerID) // FUNCTION: SHH 0x10ce9070
	: m_ownerID(ownerID), m_flyingToBone(-1)
{
}
// Frees the attachment point if the bug still sits on it. A point that is only claimed stays claimed.
TSwarmAttachmentManager::~TSwarmAttachmentManager() // FUNCTION: SHH 0x10ce90a0
{
	if (!sm_bones.IsEmpty() && m_flyingToBone >= 0 && sm_bones[m_flyingToBone].GetOccupant() == m_ownerID)
	{
		sm_bones[m_flyingToBone].SetOccupant(0);
		sm_bones[m_flyingToBone].SetClaimed(0);
	}
}
// Adds a bone to the shared list, sorted by priority. Ignored once the list has been closed.
void TSwarmAttachmentManager::RegisterAttachment(const char* pBoneName, float priLowerIsHigherPri, short attachSeq, const char* detachSeq) // FUNCTION: SHH 0x10ce9140
{
	if (sm_bonesSetup)
		return;

	int insertionNdx;
	for (insertionNdx = 0; insertionNdx < sm_bones.Length(); ++insertionNdx)
	{
		if (sm_bones[insertionNdx].GetPriority() > priLowerIsHigherPri)
			break;
	}

	sm_bones.InsertAtIndex(insertionNdx, TSwarmBone(TIDString(pBoneName), priLowerIsHigherPri, attachSeq, detachSeq));
}
// Closes the shared list of attachment points, so that later bugs do not add them again.
void TSwarmAttachmentManager::AllAttachmentsRegistered() // FUNCTION: SHH 0x10ce9260
{
	sm_bonesSetup = true;
}
// Returns true if at least one attachment point is neither occupied nor claimed.
bool TSwarmAttachmentManager::AreAttachmentPointsAvailable() const // FUNCTION: SHH 0x10ce9280
{
	for (int i = 0; i < sm_bones.Length(); ++i)
	{
		if (!sm_bones[i].IsOccupied() && !sm_bones[i].IsClaimed())
			return true;
	}
	return false;
}
#include "HavokCharacterPhysics.h"
#include "../../SrcCore/GCore/AITools.h"
#include "./PC/StdMathMatrix_pc.hpp"
bool TSwarmAttachmentManager::IsAnyAttachmentPointOccupied() const // FUNCTION: SHH 0x10ce9300
{
	int count = 0;
	for (int i = 0; i < sm_bones.Length(); ++i)
	{
		if (sm_bones[i].IsOccupied())
		{
			ISwarm* pBug = rtti_cast<ISwarm>(TGO::GetObject(sm_bones[i].GetOccupant(), false));
			if (!pBug || pBug->m_health.current <= 0.0f || pBug->m_health.isDead)
			{
				sm_bones[i].SetClaimed(0);
				sm_bones[i].SetOccupant(0);
			}
			else
				++count;
		}
	}
	return count > 0;
}
// Returns true if a living bug has claimed a point. Points claimed by dead or missing bugs are freed.
bool TSwarmAttachmentManager::IsAnyAttachmentPointClaimed() const // FUNCTION: SHH 0x10ce9410
{
	int count = 0;
	for (int i = 0; i < sm_bones.Length(); ++i)
	{
		if (sm_bones[i].IsClaimed())
		{
			ISwarm* pBug = rtti_cast<ISwarm>(TGO::GetObject(sm_bones[i].GetClaimed(), false));
			if (!pBug || pBug->m_health.current <= 0.0f || pBug->m_health.isDead)
			{
				sm_bones[i].SetClaimed(0);
				sm_bones[i].SetOccupant(0);
			}
			else
				++count;
		}
	}
	return count > 0;
}
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
static inline TEInterface* IEngine() { return IStandard->base.pIF; }








































































// Looks for an attachment point from the given one on, wrapping around at the end: an unclaimed one if
// available is true, else an occupied one. Returns the start value if there is none. Oddly, the random choice
// between neighbors of equal priority adds points in the opposite state, so the result can be a claimed or an
// empty point.
int TSwarmAttachmentManager::GetNextAttachment(bool available, int startingSwarmAttachPtID) const // FUNCTION: SHH 0x10ce9520
{
	int maxIters = sm_bones.Length();
	int SwarmAttachPtID = startingSwarmAttachPtID;
	if (SwarmAttachPtID >= sm_bones.Length() || SwarmAttachPtID == -1)
		SwarmAttachPtID = 0;

	for (int numIters = 0; numIters < maxIters; ++numIters)
	{
		if (available)
		{
			if (available == sm_bones[SwarmAttachPtID].IsClaimed())
			{
				++SwarmAttachPtID;
				if (SwarmAttachPtID >= sm_bones.Length())
					SwarmAttachPtID = 0;
			}
			else
			{
				const int MAX_CANDIDATES = 16;
				int canAttPtID[MAX_CANDIDATES];
				int curCan = 0;
				float minPriority = sm_bones[SwarmAttachPtID].GetPriority();
				canAttPtID[curCan++] = SwarmAttachPtID++;
				while (SwarmAttachPtID < sm_bones.Length() && available == sm_bones[SwarmAttachPtID].IsClaimed()
					&& curCan < MAX_CANDIDATES && sm_bones[SwarmAttachPtID].GetPriority() <= minPriority)
				{
					canAttPtID[curCan++] = SwarmAttachPtID++;
				}
				int theNdx = (int)(curCan == 1 ? 0.0f : TGO::RandInRange(0.0f, (float)(curCan - 1)));
				return canAttPtID[theNdx];
			}
		}
		else
		{
			if (available == sm_bones[SwarmAttachPtID].IsOccupied())
			{
				++SwarmAttachPtID;
				if (SwarmAttachPtID >= sm_bones.Length())
					SwarmAttachPtID = 0;
			}
			else
			{
				const int MAX_CANDIDATES = 16;
				int canAttPtID[MAX_CANDIDATES];
				int curCan = 0;
				float minPriority = sm_bones[SwarmAttachPtID].GetPriority();
				canAttPtID[curCan++] = SwarmAttachPtID++;
				while (SwarmAttachPtID < sm_bones.Length() && available == sm_bones[SwarmAttachPtID].IsOccupied()
					&& curCan < MAX_CANDIDATES && sm_bones[SwarmAttachPtID].GetPriority() <= minPriority)
				{
					canAttPtID[curCan++] = SwarmAttachPtID++;
				}
				int theNdx = (int)(curCan == 1 ? 0.0f : TGO::RandInRange(0.0f, (float)(curCan - 1)));
				return canAttPtID[theNdx];
			}
		}
	}
	return startingSwarmAttachPtID;
}









// Fixes the bug to the point it was flying to and marks the point as occupied. Returns false if the bug has no
// point, has not claimed it, or another bug already sits there.
bool TSwarmAttachmentManager::Attach() // FUNCTION: SHH 0x10ce98f0
{
	int bone = m_flyingToBone;
	if (bone < 0 || bone >= sm_bones.Length())
		return false;
	TSwarmBone& theBone = sm_bones[bone];


	ASSERT(theBone.IsClaimed() && theBone.GetClaimed() == m_ownerID);
	if (theBone.IsClaimed() && theBone.GetClaimed() == m_ownerID)
	{
		if (theBone.IsOccupied() && theBone.GetOccupant() != m_ownerID)
		{
			Log(TString("TSwarmAttachmentManager::Attach(): swarm attempted to attach to the wrong bone.  Occupied: %c OccupantID: %d OwnerID: %d", theBone.IsOccupied() ? 'Y' : 'N', theBone.GetOccupant(), m_ownerID));
			return false;
		}





		ICharacter* pMe = rtti_cast<ICharacter>(TGO::GetObject(m_ownerID, false));
		ASSERT(pMe);
		if (!pMe)
			return false;

		TCommit_FlyToTarget* pPhys = rtti_cast<TCommit_FlyToTarget>(pMe->m_pPhysicsControl);

		ASSERT(pPhys);
		if (!pPhys)
			return false;

		pPhys->Attach();
		theBone.SetOccupant(m_ownerID);
		return true;
	}
	return false;
}




// Frees an attachment point and ends the flight controller of the bug that claimed it. Also forgets which point
// this manager's own character was flying to. Returns false for an invalid point.
bool TSwarmAttachmentManager::DetachBugOnAttachment(int bone) // FUNCTION: SHH 0x10ce9b80
{
	if (bone < 0)
		return false;
	ASSERTMSG(bone >= 0 && bone < sm_bones.Length(), "invalid bone id in TSwarmAttachmentManager::DetachBugOnAttachment");
	if (bone < 0 || bone >= sm_bones.Length())
		return false;
	TSwarmBone& theBone = sm_bones[bone];
	if (theBone.GetClaimed())
	{
		ICharacter* pBug = rtti_cast<ICharacter>(TGO::GetObject(theBone.GetClaimed(), false));
		if (pBug)
			pBug->Phys_RemoveController();
	}
	theBone.SetOccupant(0);
	theBone.SetClaimed(0);
	m_flyingToBone = -1;
	return true;
}





// Reserves an attachment point for this bug, or clears the reservation, no matter which bug made it. An invalid
// point is ignored.
void TSwarmAttachmentManager::ClaimOrUnClaimBone(bool claim, int bone) // FUNCTION: SHH 0x10ce9cd0
{
	ASSERTMSG(bone >= 0 && bone < sm_bones.Length(), "invalid bone id in TSwarmAttachmentManager::ClaimBone");
	if (bone < 0 || bone >= sm_bones.Length())
		return;
	TSwarmBone& theBone = sm_bones[bone];
	if (claim)
		theBone.SetClaimed(m_ownerID);
	else
		theBone.SetClaimed(0);
}






// Claims an attachment point on the player and gives the bug a flight controller that takes it there in the
// given number of seconds. Returns false if the point or the bug does not exist.
bool TSwarmAttachmentManager::StartFlyingToAttachment(int bone, float travelTimeInSecs) // FUNCTION: SHH 0x10ce9dd0
{
	ASSERTMSG(bone >= 0 && bone < sm_bones.Length(), "invalid bone id in TSwarmAttachmentManager::StartFlyingToAttachment");
	if (bone < 0 || bone >= sm_bones.Length())
		return false;

	TSwarmBone& theBone = sm_bones[bone];
	m_flyingToBone = bone;



	ASSERT(!theBone.IsOccupied() || (theBone.GetClaimed() != 0 && theBone.GetClaimed() == m_ownerID));
	theBone.SetClaimed(m_ownerID);


	ICharacter* pMe = rtti_cast<ICharacter>(TGO::GetObject(m_ownerID, false));
	ASSERT(pMe);
	if (!pMe)
		return false;

	pMe->Phys_RemoveController();
	pMe->m_pPhysicsControl = new TCommit_FlyToTarget(pMe, travelTimeInSecs, theBone.GetBoneName(), TGO::GetPlayer()->GetID());
	return true;
}


// Sends the character to a spot near a target at a constant speed instead of in a set time. Unlike a flight to
// an attachment point, it keeps its collisions, and the flight does not turn it. Only two attacks of the Blood
// Boss use this; the swarm bugs do not.
void TSwarmAttachmentManager::StartFlyingToCharacter(int targetID, const TVector& offset, float speed) // FUNCTION: SHH 0x10cea060
{
	ICharacter* pMe = rtti_cast<ICharacter>(TGO::GetObject(m_ownerID, false));
	ASSERT(pMe);
	if (!pMe)
		return;
	pMe->Phys_RemoveController();
	TCommit_FlyToTarget* pPhys = new TCommit_FlyToTarget(pMe, 1.0f, TIDString("origin"), targetID);
	pMe->m_pPhysicsControl = pPhys;
	SetOffset(false, offset, 0.0f);
	pPhys->SetUseSpeedNotTravelTime(speed);
	pPhys->SetFaceFlightPath(false);
	pMe->m_worldCollisionRep->Enable();
	pMe->Phys_SetCharacterCollisions(true);
	pMe->Phys_SetEnvironCollisions(true);
	pPhys->Tick(0.00001f);
}




// Removes the flight controller of a bug that is still alive. A dead one keeps it.
void TSwarmAttachmentManager::StopFlying() // FUNCTION: SHH 0x10cea230
{
	ICharacter* pMe = rtti_cast<ICharacter>(TGO::GetObject(m_ownerID, false));
	ASSERT(pMe);
	if (!pMe)
		return;

	if (!pMe->m_health.isDead && pMe->m_health.current > 0.0f)
		pMe->Phys_RemoveController();
}






// Changes how the flight path curves near its start or its end. The change eases in, more slowly with a larger
// blendTime. The bug must be in flight.
void TSwarmAttachmentManager::SetTangentOffset(bool startTangent, const TVector& value, float blendTime) // FUNCTION: SHH 0x10cea2d0
{
	ICharacter* pMe = rtti_cast<ICharacter>(TGO::GetObject(m_ownerID, false));
	ASSERT(pMe);
	if (!pMe)
		return;

	TCommit_FlyToTarget* pPhys = rtti_cast<TCommit_FlyToTarget>(pMe->m_pPhysicsControl);

	ASSERT(pPhys);
	if (!pPhys)
		return;

	pPhys->SetTangentOffset(startTangent, value, blendTime);
}

// Shifts the start or the end of the flight path. A larger blendTime makes the shift ease in more slowly.
void TSwarmAttachmentManager::SetOffset(bool start, const TVector& value, float blendTime) // FUNCTION: SHH 0x10cea3a0
{
	ICharacter* pMe = rtti_cast<ICharacter>(TGO::GetObject(m_ownerID, false));
	ASSERT(pMe);
	if (!pMe)
		return;

	TCommit_FlyToTarget* pPhys = rtti_cast<TCommit_FlyToTarget>(pMe->m_pPhysicsControl);

	ASSERT(pPhys);
	if (!pPhys)
		return;

	pPhys->SetOffset(start, value, blendTime);
}

// Stores whether to turn towards the attachment point or the ground. The value is never used.
void TSwarmAttachmentManager::SetBlendToAttachment(bool blendToAttachment) // FUNCTION: SHH 0x10cea470
{
	ICharacter* pMe = rtti_cast<ICharacter>(TGO::GetObject(m_ownerID, false));
	ASSERT(pMe);
	if (!pMe)
		return;

	TCommit_FlyToTarget* pPhys = rtti_cast<TCommit_FlyToTarget>(pMe->m_pPhysicsControl);

	ASSERT(pPhys);
	if (!pPhys)
		return;

	pPhys->SetBlendToAttachment(blendToAttachment);
}

// Stores how far to blend the facing. The value is never used.
void TSwarmAttachmentManager::SetBlendAmount(float amount) // FUNCTION: SHH 0x10cea530
{
	ICharacter* pMe = rtti_cast<ICharacter>(TGO::GetObject(m_ownerID, false));
	ASSERT(pMe);
	if (!pMe)
		return;

	TCommit_FlyToTarget* pPhys = rtti_cast<TCommit_FlyToTarget>(pMe->m_pPhysicsControl);

	ASSERT(pPhys);
	if (!pPhys)
		return;

	pPhys->SetBlendAmount(amount);
}


// Returns the flight controller's collision flag. Nothing ever sets the flag, so the result is always false.
bool TSwarmAttachmentManager::MidairCollision() // FUNCTION: SHH 0x10cea5f0
{
	ICharacter* pMe = rtti_cast<ICharacter>(TGO::GetObject(m_ownerID, false));
	ASSERT(pMe);
	if (!pMe)
		return false;

	TCommit_FlyToTarget* pPhys = rtti_cast<TCommit_FlyToTarget>(pMe->m_pPhysicsControl);

	ASSERT(pPhys);
	if (!pPhys)
		return false;

	return pPhys->MidairCollision();
}

// Returns how much of the flight is done, from 0 to 1, or -1 if the bug is not flying.
float TSwarmAttachmentManager::HowMuchFlightIsComplete() const // FUNCTION: SHH 0x10cea6b0
{
	ICharacter* pMe = rtti_cast<ICharacter>(TGO::GetObject(m_ownerID, false));
	ASSERT(pMe);
	if (!pMe)
		return -1.0f;

	TCommit_FlyToTarget* pPhys = rtti_cast<TCommit_FlyToTarget>(pMe->m_pPhysicsControl);
	if (!pPhys)
		return -1.0f;

	return pPhys->HowMuchFlightIsComplete();
}

// Returns true if the bug's eyes have a clear view of the player's bone at this attachment point.
bool TSwarmAttachmentManager::CanSeeAttachmentPoint(int bone) // FUNCTION: SHH 0x10cea760
{
	ICharacter* pMe = rtti_cast<ICharacter>(TGO::GetObject(m_ownerID, false));
	ASSERT(pMe);
	if (!pMe)
		return false;


	ASSERTMSG(bone >= 0 && bone < sm_bones.Length(), "invalid bone id in TSwarmAttachmentManager::CanSeeAttachmentPoint");
	if (bone < 0 || bone >= sm_bones.Length())
		return false;
	TSwarmBone& theBone = sm_bones[bone];

	ICharacter* pTargetAlex = rtti_cast<ICharacter>(TGO::GetPlayer());
	ASSERT(pTargetAlex);
	if (!pTargetAlex)
		return false;

	TMatrix4 boneMtx;
	pTargetAlex->GetBoneWorldMatrixByName(theBone.GetBoneName(), boneMtx);
	TVector eyePos = TGO::GetEyeLocation(pMe);
	return TAITools::TargetVisibleFrom(pMe->GetAI(), &eyePos, &boneMtx.rl, 0, 0);
}



// Returns the name of the sequence for removing a bug from this point, or 0 for an invalid point.
const char* TSwarmAttachmentManager::GetDetachSequence(int attachID) const // FUNCTION: SHH 0x10cea9c0
{
	ASSERTMSG(attachID >= 0 && attachID < sm_bones.Length(), "invalid bone id in TSwarmAttachmentManager::GetDetachSequence");
	if (attachID < 0 || attachID >= sm_bones.Length())
		return 0;

	TSwarmBone& theBone = sm_bones[attachID];
	ASSERT(theBone.IsOccupied());
	return theBone.GetDetachSeq();
}


// Scales how fast a timed flight runs; 1 is normal. A flight at constant speed is not affected.
void TSwarmAttachmentManager::SetFlightSpeed(float speed0to1) // FUNCTION: SHH 0x10ceaae0
{
	ICharacter* pMe = rtti_cast<ICharacter>(TGO::GetObject(m_ownerID, false));
	ASSERT(pMe);
	if (!pMe)
		return;

	TCommit_FlyToTarget* pPhys = rtti_cast<TCommit_FlyToTarget>(pMe->m_pPhysicsControl);


	ASSERT(pPhys);
	if (!pPhys)
		return;

	pPhys->SetFlightSpeed(speed0to1);
}
// Returns the squared distance between the bug and the player, or -1 if either one does not exist.
float TSwarmAttachmentManager::GetDistanceSqFromPlayer() const // FUNCTION: SHH 0x10ceaba0
{	ICharacter* pMe = rtti_cast<ICharacter>(TGO::GetObject(m_ownerID, false));
	ASSERT(pMe);
	if (!pMe)
		return -1.0f;


	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	ASSERT(pPlayer);
	if (!pPlayer)
		return -1.0f;

	TVector dist = pPlayer->Mtx_GetPosition() - pMe->Mtx_GetPosition();
	return dist.LengthSquared();
}

// Returns the index of the sequence for settling on this point, or 0 for an invalid point.
short TSwarmAttachmentManager::GetAttachSequence(int attachID) const // FUNCTION: SHH 0x10ceac90
{
	ASSERTMSG(attachID >= 0 && attachID < sm_bones.Length(), "invalid bone id in TSwarmAttachmentManager::GetAttachSequence");
	if (attachID < 0 || attachID >= sm_bones.Length())
		return 0;

	TSwarmBone& theBone = sm_bones[attachID];
	ASSERT(theBone.IsClaimed());
	return theBone.GetAttachSeq();
}


// Returns the object ID of the bug that sits on this point, or 0. Asserts if the point is empty.
int TSwarmAttachmentManager::GetBugOnAttachment(int attachmentID) const // FUNCTION: SHH 0x10ceadc0
{
	ASSERTMSG(sm_bones.Length() == 0 || (attachmentID >= 0 && attachmentID < sm_bones.Length()), "invalid bone id in TSwarmAttachmentManager::GetBugOnAttachment");
	if (sm_bones.Length() == 0 || attachmentID < 0 || attachmentID >= sm_bones.Length())
		return 0;

	TSwarmBone& theBone = sm_bones[attachmentID];

	ASSERT(theBone.IsOccupied());
	return theBone.GetOccupant();
}

// Returns the object ID of the bug that has claimed this point, or 0. The bug may still be on its way.
int TSwarmAttachmentManager::GetBugOnClaimedAttachment(int attachmentID) const // FUNCTION: SHH 0x10ceaf00
{
	ASSERTMSG(sm_bones.Length() == 0 || (attachmentID >= 0 && attachmentID < sm_bones.Length()), "invalid bone id in TSwarmAttachmentManager::GetBugOnAttachment");
	if (sm_bones.Length() == 0 || attachmentID < 0 || attachmentID >= sm_bones.Length())
		return 0;
	TSwarmBone& theBone = sm_bones[attachmentID];
	return theBone.GetClaimed();
}
// Returns how many attachment points have been registered.
int TSwarmAttachmentManager::GetNumAttachmentPoints() const // FUNCTION: SHH 0x10ceb000
{
	return sm_bones.Length();
}


// Returns true if a bug sits on this point; false for an empty or invalid one.
bool TSwarmAttachmentManager::IsBugOnAttachment(int attachmentID) const // FUNCTION: SHH 0x10ceb020
{
	ASSERTMSG(sm_bones.Length() == 0 || (attachmentID >= 0 && attachmentID < sm_bones.Length()), "invalid bone id in TSwarmAttachmentManager::GetBugOnAttachment");
	if (sm_bones.Length() == 0 || attachmentID < 0 || attachmentID >= sm_bones.Length())
		return false;
	TSwarmBone& theBone = sm_bones[attachmentID];
	return theBone.IsOccupied();
}
// Returns true if the character with this object ID sits on any of the points.
bool TSwarmAttachmentManager::IsCharacterAttached(int characterID) const // FUNCTION: SHH 0x10ceb120
{
	bool attached = false;
	for (TSwarmBone* it = sm_bones.Begin(); it != sm_bones.End(); ++it)
	{
		if (it->GetOccupant() == characterID)
		{
			attached = true;
			break;
		}
	}
	return attached;
}







// Template and compiler-generated instances in this object:
// Starts a flight to a bone of the target. Turns off the bug's collisions, and nobody can target it.
TCommit_FlyToTarget::TCommit_FlyToTarget(ICharacter* pCharacter, float travelTime, TIDString boneName, int targetID) // FUNCTION: SHH 0x10ceb180
	: TCommitCharacterPhysics(pCharacter)
	, m_travelDist(0.0f)
	, m_bFaceFlightPath(true)
	, m_midairCollision(false)
	, m_blendAmount(0.0f)
	, m_blendToAttachment(false)
	, m_speed(0.0f)
	, m_useSpeed(false)
	, m_targetBone(boneName)
	, m_targetID(targetID)
	, m_travelTime(travelTime)
	, m_elapsedTime(0.0f)
	, m_targetWorldPos(0.0f, 0.0f, 0.0f)
	, m_hasTickedOnce(false)
	, m_isAttached(false)
	, m_speedModifier(1.0f)
{
	pCharacter->m_canBeATarget = false;
	m_startTan.Reset(TVector(0.0f, 0.0f, 0.0f));
	m_startTan.SetSmoothTime(0.1f);
	m_endTan.Reset(TVector(0.0f, 0.0f, 0.0f));
	m_endTan.SetSmoothTime(0.1f);
	m_startOffset.Reset(TVector(0.0f, 0.0f, 0.0f));
	m_startOffset.SetSmoothTime(0.1f);
	m_endOffset.Reset(TVector(0.0f, 0.0f, 0.0f));
	m_endOffset.SetSmoothTime(0.1f);
	m_mtxAtLiftoff.Identity();
	m_MoveToMtx.Identity();
	m_startPos = pCharacter->Mtx_GetPosition();
	pCharacter->m_worldCollisionRep->Disable();
	TGO::SetRelativeObjectTickOrder(TGO::GetObject(m_targetID, false), pCharacter);
}
// Ends the flight: the bug can be targeted and collides again, and it stops moving.
TCommit_FlyToTarget::~TCommit_FlyToTarget() // FUNCTION: SHH 0x10ceb760
{
	pCharacter->m_canBeATarget = true;
	if (pCharacter->m_worldCollisionRep)
		pCharacter->m_worldCollisionRep->Enable();
	pCharacter->SetVelocityZero();
	pCharacter->Phys_SetStickToGround(false);
}
// Moves the bug along its curved path, or keeps it fixed to the bone after landing. Always returns true.
bool TCommit_FlyToTarget::Tick(float elapsed) // FUNCTION: SHH 0x10ceb890
{
	bool shouldGetDeleted = false;
	if (m_useSpeed)
	{
		m_travelDist += m_speed * elapsed;
	}
	else
	{
		elapsed *= m_speedModifier;
		m_elapsedTime += elapsed;
		if (m_elapsedTime >= m_travelTime)
		{
			m_elapsedTime = m_travelTime;
			m_isAttached = true;
		}
	}

	if (!m_hasTickedOnce)
	{
		m_mtxAtLiftoff = *pCharacter->Mtx_GetWorld().Get_Matrix3();
		if (m_useSpeed)
			m_travelDist = 0.0f;
	}

	ICharacter* pTargetAlex = rtti_cast<ICharacter>(TGO::GetObject(m_targetID, false));
	ASSERT(pTargetAlex);

	if (!pTargetAlex)
		return true;

	TMatrix4 flyToMtx;
	pTargetAlex->GetBoneWorldMatrixByName(m_targetBone, flyToMtx);

	if (m_isAttached)
	{
		pCharacter->SetVelocityZero();
		pCharacter->Mtx_SetWorldNoInterp(flyToMtx, true);
		return !shouldGetDeleted;
	}

	m_startTan.Update(elapsed);
	m_endTan.Update(elapsed);
	m_startOffset.Update(elapsed);
	m_endOffset.Update(elapsed);

	TMatrix3 alexOrient(*TGO::GetPlayer()->Mtx_GetWorld().Get_Matrix3());
	TVector startOffsetWorld;
	Matrix3Transform(&startOffsetWorld, &m_mtxAtLiftoff, m_startOffset.GetCurPtr());
	TVector endOffsetWorld;
	Matrix3Transform(&endOffsetWorld, &alexOrient, m_endOffset.GetCurPtr());
	TVector startTanWorld;
	Matrix3Transform(&startTanWorld, &m_mtxAtLiftoff, m_startTan.GetCurPtr());
	TVector endTanWorld;
	Matrix3Transform(&endTanWorld, &alexOrient, m_endTan.GetCurPtr());

	TVector startPos = m_startPos + startOffsetWorld;
	TVector endPos = flyToMtx.rl + endOffsetWorld;
	TVector startTan = startPos + startTanWorld;
	TVector endTan = endPos + endTanWorld;

	TBezierCurve curve(startPos, endPos, startTan, endTan);


	if (m_useSpeed)
	{
		TVector delta = endPos - startPos;
		float totalDist = delta.Length();
		m_elapsedTime = m_travelDist / totalDist;
		if (m_elapsedTime > 1.0f)
			m_elapsedTime = 1.0f;
	}

	curve.GetPointAtT(m_elapsedTime / m_travelTime, m_targetWorldPos);

	if (IEngine()->pDynamicParams->drawDebug.drawFacing)
	{
		TRGBA startColor(1.0f, 0.0f, 1.0f, 1.0f);
		TRGBA endColor(1.0f, 0.5f, 0.5f, 1.0f);
		for (float q = 0.05f; q < 1.0f; q += 0.05f)
		{
			TVector lastPos;
			curve.GetPointAtT(q - 0.05f, lastPos);
			TVector thisPos;
			curve.GetPointAtT(q, thisPos);
			TRnd3DPrim::RealLine(lastPos, thisPos, (m_elapsedTime / m_travelTime > q) ? startColor : endColor, false, -1);
		}
		TRnd3DPrim::Sphere(m_startPos, 1.0f, startColor / 2.0f, 5, 5, true, false, -1);
		TRnd3DPrim::Sphere(flyToMtx.rl, 1.0f, endColor / 2.0f, 5, 5, true, false, -1);
		TRnd3DPrim::Sphere(startPos, 1.0f, startColor, 5, 5, true, false, -1);
		TRnd3DPrim::Sphere(endPos, 1.0f, endColor, 5, 5, true, false, -1);
	}

	m_hasTickedOnce = true;

	float slightlyBehindTime = m_elapsedTime / m_travelTime;
	slightlyBehindTime -= 0.01f;
	if (slightlyBehindTime < 0.0f)
		slightlyBehindTime = 0.0f;

	TMatrix4 newMtx;
	if (m_bFaceFlightPath)
	{
		TVector slightlyBehind;
		curve.GetPointAtT(slightlyBehindTime, slightlyBehind);
		newMtx.rz = m_targetWorldPos - slightlyBehind;
		newMtx.rz.Normalize();
		newMtx.ry.Set(0.0f, 1.0f, 0.0f);
		if (newMtx.rz.Compare(newMtx.ry, 0.01f))
			newMtx.ry.Set(0.0f, 0.0f, 1.0f);
		newMtx.rx = (-newMtx.rz) % newMtx.ry;
		newMtx.ry = newMtx.rz % newMtx.rx;
		newMtx.rl = m_targetWorldPos;
	}
	else
	{
		TVector endPoint;
		curve.GetPointAtT(1.0f, endPoint);
		newMtx.rz = endPoint - pCharacter->Mtx_GetPosition();
		newMtx.rz.y = 0.0f;
		newMtx.rz.Normalize();
		newMtx.ry.Set(0.0f, 1.0f, 0.0f);
		if (newMtx.rz.Compare(newMtx.ry, 0.01f))
			newMtx.ry.Set(0.0f, 0.0f, 1.0f);
		newMtx.rx = (-newMtx.rz) % newMtx.ry;
		newMtx.ry = newMtx.rz % newMtx.rx;
		newMtx.rl = m_targetWorldPos;
	}

	if (!m_useSpeed)
		pCharacter->Mtx_SetWorldNoInterp(newMtx, true);

	m_MoveToMtx = newMtx;
	return !shouldGetDeleted;
}
// For a flight at constant speed, supplies the movement to the next point on the path.
void TCommit_FlyToTarget::ApplyAnimationDelta(TVector& translation, float& rotationAngle, float t) // FUNCTION: SHH 0x10cec610
{
	if (!m_isAttached && m_useSpeed)
	{
		translation = m_MoveToMtx.rl - pCharacter->Mtx_GetPosition();
	}
}
// Sets a new bend for the start or the end of the path. A larger blendTime makes it ease in more slowly.
void TCommit_FlyToTarget::SetTangentOffset(bool startTangent, const TVector& value, float blendTime) // FUNCTION: SHH 0x10cec680
{
	if (startTangent)
	{
		m_startTan.SetNewTarget(value);
		m_startTan.SetSmoothTime(blendTime);
	}
	else
	{
		m_endTan.SetNewTarget(value);
		m_endTan.SetSmoothTime(blendTime);
	}
}
// Sets a new shift for the start or the end of the path. A larger blendTime makes it ease in more slowly.
void TCommit_FlyToTarget::SetOffset(bool start, const TVector& value, float blendTime) // FUNCTION: SHH 0x10cec700
{
	if (start)
	{
		m_startOffset.SetNewTarget(value);
		m_startOffset.SetSmoothTime(blendTime);
	}
	else
	{
		m_endOffset.SetNewTarget(value);
		m_endOffset.SetSmoothTime(blendTime);
	}
}

// FUNCTION: SHH 0x10ced5d0 ??1TCommitCharacterPhysics@@UAE@XZ
// FUNCTION: SHH 0x10ced740 ??_GTCommit_FlyToTarget@@UAEPAXI@Z
// FUNCTION: SHH 0x10cedb50 ??$rtti_cast@UTCommit_FlyToTarget@@@@YAPAUTCommit_FlyToTarget@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x10ced560 ??1TSwarmBone@TSwarmAttachmentManager@@QAE@XZ
// FUNCTION: SHH 0x10ced780 ??GTVector@@QBE?AU0@XZ // emitted once Tick declines its second unary minus (same Matrix3Transform body)
// FUNCTION: SHH 0x10ced900 ??1?$TSmoother@UTVector@@@@QAE@XZ
// FUNCTION: SHH 0x10ced910 ?Update@?$TSmoother@UTVector@@@@QAEXM@Z
// FUNCTION: SHH 0x10ced9e0 ?InsertAtIndex@?$TArray@UTSwarmBone@TSwarmAttachmentManager@@@@QAEXHABUTSwarmBone@TSwarmAttachmentManager@@@Z
// FUNCTION: SHH 0x10cedae0 ??$rtti_cast@UISwarm@@@@YAPAUISwarm@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x10cedbc0 ??$Smooth@UTVector@@@@YA?AUTVector@@ABU0@0AAU0@MM@Z
// FUNCTION: SHH 0x10cede30 ?At@?$TArray@UTSwarmBone@TSwarmAttachmentManager@@@@QAEAAUTSwarmBone@TSwarmAttachmentManager@@H@Z
// FUNCTION: SHH 0x10cedf20 ?Insert@?$TArray@UTSwarmBone@TSwarmAttachmentManager@@@@QAEPAUTSwarmBone@TSwarmAttachmentManager@@PAU23@ABU23@@Z
// FUNCTION: SHH 0x10cee1d0 ?Expand@?$TArray@UTSwarmBone@TSwarmAttachmentManager@@@@AAEXH@Z
// FUNCTION: SHH 0x10cee270 ?MoveToNewBuffer@?$TArray@UTSwarmBone@TSwarmAttachmentManager@@@@AAEXXZ
// FUNCTION: SHH 0x10cee350 ??$MoveBackwards@PAUTSwarmBone@TSwarmAttachmentManager@@PAU12@@opt@@YAXPAUTSwarmBone@TSwarmAttachmentManager@@00@Z
// FUNCTION: SHH 0x10cee400 ?SetAllocLength@?$TArray@UTSwarmBone@TSwarmAttachmentManager@@@@QAEXH@Z
// FUNCTION: SHH 0x10cee5d0 ?Allocate@?$TArray@UTSwarmBone@TSwarmAttachmentManager@@@@CAPAUTSwarmBone@TSwarmAttachmentManager@@H@Z
// FUNCTION: SHH 0x10cee620 ?Erase@?$TArray@UTSwarmBone@TSwarmAttachmentManager@@@@QAEXPAUTSwarmBone@TSwarmAttachmentManager@@0@Z
// FUNCTION: SHH 0x10cee700 ??$Move@PAUTSwarmBone@TSwarmAttachmentManager@@PAU12@@opt@@YAXPAUTSwarmBone@TSwarmAttachmentManager@@00@Z
// FUNCTION: SHH 0x10cee7b0 ??4TSwarmBone@TSwarmAttachmentManager@@QAEAAU01@ABU01@@Z
// FUNCTION: SHH 0x10cee830 ??0?$TArray@UTSwarmBone@TSwarmAttachmentManager@@@@QAE@XZ
// FUNCTION: SHH 0x10cee8b0 ?OnHeapSwitch@?$TArray@UTSwarmBone@TSwarmAttachmentManager@@@@UAEXXZ
// FUNCTION: SHH 0x10cee8f0 ?OnHeapReset@?$TArray@UTSwarmBone@TSwarmAttachmentManager@@@@UAEXXZ
// FUNCTION: SHH 0x10cee9c0 ??_E?$TArray@UTSwarmBone@TSwarmAttachmentManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10ceea00 ??1?$TArray@UTSwarmBone@TSwarmAttachmentManager@@@@UAE@XZ













