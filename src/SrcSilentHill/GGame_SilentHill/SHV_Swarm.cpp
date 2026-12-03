#include "SHV_Swarm.h"
#include <StdDynArray.hpp>
#include "../../Slayer/Standard/StdColor.h"
#include "../../SrcCore/GCore/GObjects/CameraTools.h"
#include "../../SrcCore/GCore/GObjects/ICharacter.h"
#include "GO.h"
#include "StdAssert.h"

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

























































































































































void TSwarmAttachmentManager::StopFlying() // STUB: SHH 0x10cea230 // The character lookup, assertion and physics-controller removal await byte verification.
{
	ICharacter* pMe = rtti_cast<ICharacter>(TGO::GetObject(m_ownerID, false));
	ASSERT(pMe);
	if (!pMe)
		return;

	if (!pMe->m_health.isDead && pMe->m_health.current > 0.0f)
		pMe->Phys_RemoveController();
}








































































































































const char* TSwarmAttachmentManager::GetDetachSequence(int attachID) const // STUB: SHH 0x10cea9c0 // Attachment bounds and occupancy asserts await byte verification.
{
	ASSERTMSG(attachID >= 0 && attachID < sm_bones.Length(), "invalid bone id in TSwarmAttachmentManager::GetDetachSequence");
	if (attachID < 0 || attachID >= sm_bones.Length())
		return 0;

	TSwarmBone& theBone = sm_bones[attachID];
	ASSERT(theBone.IsOccupied());
	return theBone.GetDetachSeq();
}





































short TSwarmAttachmentManager::GetAttachSequence(int attachID) const // STUB: SHH 0x10ceac90 // Attachment bounds and claim asserts await byte verification.
{
	ASSERTMSG(attachID >= 0 && attachID < sm_bones.Length(), "invalid bone id in TSwarmAttachmentManager::GetAttachSequence");
	if (attachID < 0 || attachID >= sm_bones.Length())
		return 0;

	TSwarmBone& theBone = sm_bones[attachID];
	ASSERT(theBone.IsClaimed());
	return theBone.GetAttachSeq();
}



int TSwarmAttachmentManager::GetBugOnAttachment(int attachmentID) const // STUB: SHH 0x10ceadc0 // Attachment bounds and occupancy asserts await byte verification.
{
	ASSERTMSG(sm_bones.Length() == 0 || (attachmentID >= 0 && attachmentID < sm_bones.Length()), "invalid bone id in TSwarmAttachmentManager::GetBugOnAttachment");
	if (sm_bones.Length() == 0 || attachmentID < 0 || attachmentID >= sm_bones.Length())
		return 0;

	TSwarmBone& theBone = sm_bones[attachmentID];

	ASSERT(theBone.IsOccupied());
	return theBone.GetOccupant();
}


int TSwarmAttachmentManager::GetBugOnClaimedAttachment(int attachmentID) const // STUB: SHH 0x10ceaf00 // Attachment bounds assert and claim accessor await byte verification.
{
	ASSERTMSG(sm_bones.Length() == 0 || (attachmentID >= 0 && attachmentID < sm_bones.Length()), "invalid bone id in TSwarmAttachmentManager::GetBugOnAttachment");
	if (sm_bones.Length() == 0 || attachmentID < 0 || attachmentID >= sm_bones.Length())
		return 0;

	return sm_bones[attachmentID].GetClaimed();
}

int TSwarmAttachmentManager::GetNumAttachmentPoints() const // FUNCTION: SHH 0x10ceb000
{
	return sm_bones.Length();
}



bool TSwarmAttachmentManager::IsBugOnAttachment(int attachmentID) const // STUB: SHH 0x10ceb020 // Attachment bounds assert and occupancy query await byte verification.
{
	ASSERTMSG(sm_bones.Length() == 0 || (attachmentID >= 0 && attachmentID < sm_bones.Length()), "invalid bone id in TSwarmAttachmentManager::GetBugOnAttachment");
	if (sm_bones.Length() == 0 || attachmentID < 0 || attachmentID >= sm_bones.Length())
		return false;

	return sm_bones[attachmentID].IsOccupied();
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
// FUNCTION: SHH 0x10ced560 ??1TSwarmBone@TSwarmAttachmentManager@@QAE@XZ
// STUB: SHH 0x10ced780 ??GTVector@@QBE?AU0@XZ // The unary operator is unreferenced by the reconstructed bodies.
// FUNCTION: SHH 0x10ced900 ??1?$TSmoother@UTVector@@@@QAE@XZ
// FUNCTION: SHH 0x10ced910 ?Update@?$TSmoother@UTVector@@@@QAEXM@Z
// FUNCTION: SHH 0x10ced9e0 ?InsertAtIndex@?$TArray@UTSwarmBone@TSwarmAttachmentManager@@@@QAEXHABUTSwarmBone@TSwarmAttachmentManager@@@Z
// FUNCTION: SHH 0x10cedbc0 ??$Smooth@UTVector@@@@YA?AUTVector@@ABU0@0AAU0@MM@Z
// FUNCTION: SHH 0x10cede30 ?At@?$TArray@UTSwarmBone@TSwarmAttachmentManager@@@@QAEAAUTSwarmBone@TSwarmAttachmentManager@@H@Z
// STUB: SHH 0x10cedf20 ?Insert@?$TArray@UTSwarmBone@TSwarmAttachmentManager@@@@QAEPAUTSwarmBone@TSwarmAttachmentManager@@PAU23@ABU23@@Z // The shared array insert expansion differs.
// FUNCTION: SHH 0x10cee1d0 ?Expand@?$TArray@UTSwarmBone@TSwarmAttachmentManager@@@@AAEXH@Z
// FUNCTION: SHH 0x10cee270 ?MoveToNewBuffer@?$TArray@UTSwarmBone@TSwarmAttachmentManager@@@@AAEXXZ
// STUB: SHH 0x10cee350 ??$MoveBackwards@PAUTSwarmBone@TSwarmAttachmentManager@@PAU12@@opt@@YAXPAUTSwarmBone@TSwarmAttachmentManager@@00@Z // The shared backwards-move expansion differs.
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
