#include "SHV_Swarm.h"
#include <StdDynArray.hpp>
#include "../../Slayer/Standard/StdColor.h"
#include "../../SrcCore/GCore/GObjects/CameraTools.h"
#include "../../SrcCore/GCore/GObjects/ICharacter.h"
#include "GO.h"
#include "StdAssert.h"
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

void TSwarmAttachmentManager::TSwarmBone::SetOccupant(int occupantID) // FUNCTION: SHH 0x10ce9050
{
	m_occupantID = occupantID;
}

TSwarmAttachmentManager::TSwarmAttachmentManager(int ownerID) // FUNCTION: SHH 0x10ce9070
	: m_ownerID(ownerID), m_flyingToBone(-1)
{
}

TSwarmAttachmentManager::~TSwarmAttachmentManager() // FUNCTION: SHH 0x10ce90a0
{
	if (!sm_bones.IsEmpty() && m_flyingToBone >= 0 && sm_bones[m_flyingToBone].GetOccupant() == m_ownerID)
	{
		sm_bones[m_flyingToBone].SetOccupant(0);
		sm_bones[m_flyingToBone].SetClaimed(0);
	}
}

void TSwarmAttachmentManager::RegisterAttachment(const char* pBoneName, float priLowerIsHigherPri, short attachSeq, const char* detachSeq) // STUB: SHH 0x10ce9140 // Priority getter and record temporary await byte verification.
{
	if (sm_bonesSetup)
		return;

	int i;
	for (i = 0; i < sm_bones.Length(); ++i)
	{
		if (sm_bones[i].GetPriority() > priLowerIsHigherPri)
			break;
	}

	sm_bones.InsertAtIndex(i, TSwarmBone(TIDString(pBoneName), priLowerIsHigherPri, attachSeq, detachSeq));
}

void TSwarmAttachmentManager::AllAttachmentsRegistered() // FUNCTION: SHH 0x10ce9260
{
	sm_bonesSetup = true;
}

bool TSwarmAttachmentManager::AreAttachmentPointsAvailable() const // FUNCTION: SHH 0x10ce9280
{
	for (int i = 0; i < sm_bones.Length(); ++i)
	{
		if (!sm_bones[i].IsOccupied() && !sm_bones[i].IsClaimed())
			return true;
	}
	return false;
}
#include "../../SrcCore/GHavokPhysics/HavokCharacterPhysics.h"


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
















































































int TSwarmAttachmentManager::GetNextAttachment(bool available, int startingSwarmAttachPtID) const // STUB: SHH 0x10ce9520 // The two priority searches and their local placement await byte verification.
{
	int nBones = sm_bones.Length();
	int attachPtID = startingSwarmAttachPtID;
	if (attachPtID >= sm_bones.Length() || attachPtID == -1)
		attachPtID = 0;

	for (int i = 0; i < nBones; ++i)
	{
		if (available)
		{
			if (available == sm_bones[attachPtID].IsClaimed())
			{
				++attachPtID;
				if (attachPtID >= sm_bones.Length())
					attachPtID = 0;
				continue;
			}

			const int MAX_CANDIDATES = 16;
			int canAttPtID[MAX_CANDIDATES];
			int nCandidates = 0;
			float priority = sm_bones[attachPtID].GetPriority();
			canAttPtID[nCandidates++] = attachPtID++;
			while (attachPtID < sm_bones.Length() && available == sm_bones[attachPtID].IsClaimed()
				&& nCandidates < MAX_CANDIDATES && sm_bones[attachPtID].GetPriority() <= priority)
			{
				canAttPtID[nCandidates++] = attachPtID++;
			}
			int randomIndex = (int)(nCandidates == 1 ? 0.0f : TGO::RandInRange(0.0f, (float)(nCandidates - 1)));
			return canAttPtID[randomIndex];
		}
		else
		{
			if (available == sm_bones[attachPtID].IsOccupied())
			{
				++attachPtID;
				if (attachPtID >= sm_bones.Length())
					attachPtID = 0;
				continue;
			}

			const int MAX_CANDIDATES = 16;
			int canAttPtID[MAX_CANDIDATES];
			int nCandidates = 0;
			float priority = sm_bones[attachPtID].GetPriority();
			canAttPtID[nCandidates++] = attachPtID++;
			while (attachPtID < sm_bones.Length() && available == sm_bones[attachPtID].IsOccupied()
				&& nCandidates < MAX_CANDIDATES && sm_bones[attachPtID].GetPriority() <= priority)
			{
				canAttPtID[nCandidates++] = attachPtID++;
			}
			int randomIndex = (int)(nCandidates == 1 ? 0.0f : TGO::RandInRange(0.0f, (float)(nCandidates - 1)));
			return canAttPtID[randomIndex];
		}
	}
	return startingSwarmAttachPtID;
}

























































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







void TSwarmAttachmentManager::ClaimOrUnClaimBone(bool claim, int bone) // FUNCTION: SHH 0x10ce9cd0
{
	ASSERTMSG(bone >= 0 && bone < sm_bones.Length(), "invalid bone id in TSwarmAttachmentManager::ClaimOrUnClaimBone");
	if (bone < 0 || bone >= sm_bones.Length())
		return;
	TSwarmBone& theBone = sm_bones[bone];
	if (claim)
		theBone.SetClaimed(m_ownerID);
	else
		theBone.SetClaimed(0);
}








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





void TSwarmAttachmentManager::StopFlying() // FUNCTION: SHH 0x10cea230
{
	ICharacter* pMe = rtti_cast<ICharacter>(TGO::GetObject(m_ownerID, false));
	ASSERT(pMe);
	if (!pMe)
		return;

	if (!pMe->m_health.isDead && pMe->m_health.current > 0.0f)
		pMe->Phys_RemoveController();
}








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





























const char* TSwarmAttachmentManager::GetDetachSequence(int attachID) const // FUNCTION: SHH 0x10cea9c0
{
	ASSERTMSG(attachID >= 0 && attachID < sm_bones.Length(), "invalid bone id in TSwarmAttachmentManager::GetDetachSequence");
	if (attachID < 0 || attachID >= sm_bones.Length())
		return 0;

	TSwarmBone& theBone = sm_bones[attachID];
	ASSERT(theBone.IsOccupied());
	return theBone.GetDetachSeq();
}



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


















short TSwarmAttachmentManager::GetAttachSequence(int attachID) const // FUNCTION: SHH 0x10ceac90
{
	ASSERTMSG(attachID >= 0 && attachID < sm_bones.Length(), "invalid bone id in TSwarmAttachmentManager::GetAttachSequence");
	if (attachID < 0 || attachID >= sm_bones.Length())
		return 0;

	TSwarmBone& theBone = sm_bones[attachID];
	ASSERT(theBone.IsClaimed());
	return theBone.GetAttachSeq();
}



int TSwarmAttachmentManager::GetBugOnAttachment(int attachmentID) const // FUNCTION: SHH 0x10ceadc0
{
	ASSERTMSG(sm_bones.Length() == 0 || (attachmentID >= 0 && attachmentID < sm_bones.Length()), "invalid bone id in TSwarmAttachmentManager::GetBugOnAttachment");
	if (sm_bones.Length() == 0 || attachmentID < 0 || attachmentID >= sm_bones.Length())
		return 0;

	TSwarmBone& theBone = sm_bones[attachmentID];

	ASSERT(theBone.IsOccupied());
	return theBone.GetOccupant();
}


int TSwarmAttachmentManager::GetBugOnClaimedAttachment(int attachmentID) const // FUNCTION: SHH 0x10ceaf00
{
	ASSERTMSG(sm_bones.Length() == 0 || (attachmentID >= 0 && attachmentID < sm_bones.Length()), "invalid bone id in TSwarmAttachmentManager::GetBugOnAttachment");
	if (sm_bones.Length() == 0 || attachmentID < 0 || attachmentID >= sm_bones.Length())
		return 0;
	TSwarmBone& theBone = sm_bones[attachmentID];
	return theBone.GetClaimed();
}

int TSwarmAttachmentManager::GetNumAttachmentPoints() const // FUNCTION: SHH 0x10ceb000
{
	return sm_bones.Length();
}



bool TSwarmAttachmentManager::IsBugOnAttachment(int attachmentID) const // FUNCTION: SHH 0x10ceb020
{
	ASSERTMSG(sm_bones.Length() == 0 || (attachmentID >= 0 && attachmentID < sm_bones.Length()), "invalid bone id in TSwarmAttachmentManager::GetBugOnAttachment");
	if (sm_bones.Length() == 0 || attachmentID < 0 || attachmentID >= sm_bones.Length())
		return false;
	TSwarmBone& theBone = sm_bones[attachmentID];
	return theBone.IsOccupied();
}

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

TCommit_FlyToTarget::~TCommit_FlyToTarget() // FUNCTION: SHH 0x10ceb760
{
	pCharacter->m_canBeATarget = true;
	if (pCharacter->m_worldCollisionRep)
		pCharacter->m_worldCollisionRep->Enable();
	pCharacter->SetVelocityZero();
	pCharacter->Phys_SetStickToGround(false);
}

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
// STUB: SHH 0x10ced780 ??GTVector@@QBE?AU0@XZ // The unary operator is unreferenced by the reconstructed bodies.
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

template ISwarm* rtti_cast<ISwarm>(TRTTI*);
template TSwarmAttachmentManager::TSwarmBone* TArray<TSwarmAttachmentManager::TSwarmBone>::Insert(TSwarmAttachmentManager::TSwarmBone*, const TSwarmAttachmentManager::TSwarmBone&);
template void TArray<TSwarmAttachmentManager::TSwarmBone>::Expand(int);
template void TArray<TSwarmAttachmentManager::TSwarmBone>::MoveToNewBuffer();
template void opt::MoveBackwards<TSwarmAttachmentManager::TSwarmBone*, TSwarmAttachmentManager::TSwarmBone*>(TSwarmAttachmentManager::TSwarmBone*, TSwarmAttachmentManager::TSwarmBone*, TSwarmAttachmentManager::TSwarmBone*);
template void TArray<TSwarmAttachmentManager::TSwarmBone>::SetAllocLength(int);
template TSwarmAttachmentManager::TSwarmBone* TArray<TSwarmAttachmentManager::TSwarmBone>::Allocate(int);
template void TArray<TSwarmAttachmentManager::TSwarmBone>::Erase(TSwarmAttachmentManager::TSwarmBone*, TSwarmAttachmentManager::TSwarmBone*);
template void opt::Move<TSwarmAttachmentManager::TSwarmBone*, TSwarmAttachmentManager::TSwarmBone*>(TSwarmAttachmentManager::TSwarmBone*, TSwarmAttachmentManager::TSwarmBone*, TSwarmAttachmentManager::TSwarmBone*);
template TSmoother<TVector>::~TSmoother();
template void TSmoother<TVector>::Update(float);
template TVector Smooth<TVector>(const TVector&, const TVector&, TVector&, float, float);
