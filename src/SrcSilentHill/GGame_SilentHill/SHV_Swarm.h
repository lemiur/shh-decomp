#ifndef SHV_SWARM_H
#define SHV_SWARM_H

#include "../../Slayer/Standard/StdIDString.hpp"
#include "../../Slayer/Standard/StdDynArray.h"
#include "../../Slayer/Standard/StdMathVector.h"

struct TSwarmAttachmentManager
{
	typedef int SwarmAttachPtID;

	TSwarmAttachmentManager(int ownerID);
	~TSwarmAttachmentManager();
	void RegisterAttachment(const char* pBoneName, float priLowerIsHigherPri, short attachSeq, const char* detachSeq);
	bool AreAttachmentPointsAvailable() const;
	bool IsAnyAttachmentPointOccupied() const;
	bool IsAnyAttachmentPointClaimed() const;
	bool CanSeeAttachmentPoint(int bone);
	int GetNextAttachment(bool available, int startingSwarmAttachPtID) const;
	bool StartFlyingToAttachment(int bone, float travelTimeInSecs);
	void StartFlyingToCharacter(int targetID, const TVector& offset, float speed);
	bool DetachBugOnAttachment(int bone);
	bool DetachMyself() { return DetachBugOnAttachment(m_flyingToBone); }
	void StopFlying();
	void AllAttachmentsRegistered();
	float HowMuchFlightIsComplete() const;
	void SetFlightSpeed(float speed0to1);
	void ClaimOrUnClaimBone(bool claim, int bone);
	void SetTangentOffset(bool startTangent, const TVector& value, float blendTime);
	void SetOffset(bool start, const TVector& value, float blendTime);
	void SetBlendToAttachment(bool blendToAttachment);
	void SetBlendAmount(float amount);
	bool MidairCollision();
	const char* GetDetachSequence(int attachID) const;
	short GetAttachSequence(int attachID) const;
	float GetDistanceSqFromPlayer() const;
	bool Attach();
	int GetFlyingToBone() const { return m_flyingToBone; }
	int GetBugOnAttachment(int attachmentID) const;
	int GetBugOnClaimedAttachment(int attachmentID) const;
	int GetNumAttachmentPoints() const;
	bool IsBugOnAttachment(int attachmentID) const;
	bool IsCharacterAttached(int characterID) const;

	struct TSwarmBone
	{
		friend struct TSwarmAttachmentManager;
		TSwarmBone(const TIDString& boneName, float pri, short attachSeq, const char* detachSeq)
			: m_claimID(0), m_occupantID(0), m_boneName(boneName), m_detachSeq(detachSeq), m_attachSeq(attachSeq), m_priority(pri) {}
		TIDString GetBoneName() const { return m_boneName; } // STUB: SHH 0x10ced580 // The inline getter needs a reconstructed caller that emits it.
		const char* GetDetachSeq() const { return m_detachSeq; }
		short GetAttachSeq() const { return m_attachSeq; }
		float GetPriority() const { return m_priority; }
		void SetOccupant(int occupantID);
		int GetOccupant() const { return m_occupantID; }
		bool IsOccupied();
		bool IsClaimed() const { return m_claimID != 0; }
		void SetClaimed(int claimID) { m_claimID = claimID; }
		int GetClaimed() const { return m_claimID; }
	protected:
		int m_claimID; /* +0x000 */
		int m_occupantID; /* +0x004 */
		TIDString m_boneName; /* +0x008 */
		const char* m_detachSeq; /* +0x014 */
		short m_attachSeq; /* +0x018 */
		float m_priority; /* +0x01C */
	}; // sizeof 0x20

protected:
	int m_ownerID; /* +0x000 */
	static TArray<TSwarmAttachmentManager::TSwarmBone> sm_bones;
	static bool sm_bonesSetup;
	int m_flyingToBone; /* +0x004 */
public:
	static void OnMapUnload();
}; // sizeof 0x8

#endif
