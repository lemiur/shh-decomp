#ifndef SHV_SWARM_H
#define SHV_SWARM_H

#include "../../Slayer/Standard/StdIDString.hpp"
#include "../../Slayer/Standard/StdDynArray.h"
#include "../../Slayer/Standard/StdMathVector.h"
#include "../../Slayer/Standard/StdMathMatrix.h"
#include "../../SrcCore/GCore/GObjects/ICharacterPhysics.h"
#include "../../SrcCore/GCore/GObjects/CameraTools.h"

struct TCommit_FlyToTarget : public TCommitCharacterPhysics /* +0x0 */
{
	RTTI_DECLARE(TCommit_FlyToTarget, TCommitCharacterPhysics) // FUNCTION: SHH 0x10ced600 // FUNCTION: SHH 0x10ced630 // FUNCTION: SHH 0x10ced6b0 // FUNCTION: SHH 0x10ced6e0

	TCommit_FlyToTarget(ICharacter* pChar, float travelTime, TIDString targetBone, int targetID);
	virtual ~TCommit_FlyToTarget();
	virtual bool Tick(float elapsed);
	virtual void ApplyAnimationDelta(TVector& translation, float& rotationAngle, float t);
	virtual TGCommitCharacterPhysicsType GetType() const { return GCOMMIT_UserType; } // FUNCTION: SHH 0x10ced700
	virtual const char* Desc() { return "Fly to target"; } // FUNCTION: SHH 0x10ced720

	void SetTangentOffset(bool startTangent, const TVector& value, float blendTime);
	void SetOffset(bool start, const TVector& value, float blendTime);
	void SetBlendToAttachment(bool blendToAttachment) { m_blendToAttachment = blendToAttachment; }
	void SetBlendAmount(float amount) { m_blendAmount = amount; }
	bool MidairCollision() const { return m_midairCollision; }
	float HowMuchFlightIsComplete() const { return m_elapsedTime / m_travelTime; }
	void Attach() { m_elapsedTime = m_travelTime; m_isAttached = true; }
	bool IsAttached() const { return m_isAttached; }
	void SetFlightSpeed(float speed) { m_speedModifier = speed; }
	float GetDistanceSqFromPlayer();
	void SetFaceFlightPath(bool face) { m_bFaceFlightPath = face; }
	bool GetFaceFlightPath() const { return m_bFaceFlightPath; }
	void SetUseSpeedNotTravelTime(float speed) { m_useSpeed = true; m_speed = speed; }
	int GetTargetObjId() { return m_targetID; }
	TIDString GetTargetBone() { return m_targetBone; }

protected:
	TMatrix4 m_MoveToMtx; /* +0x010 */
	float m_travelDist; /* +0x050 */
	bool m_bFaceFlightPath; /* +0x054 */
	bool m_midairCollision; /* +0x055 */
	float m_blendAmount; /* +0x058 */
	bool m_blendToAttachment; /* +0x05C */
	float m_speed; /* +0x060 */
	bool m_useSpeed; /* +0x064 */
	TSmoother<TVector> m_startTan; /* +0x070 */
	TSmoother<TVector> m_endTan; /* +0x0C0 */
	TSmoother<TVector> m_startOffset; /* +0x110 */
	TSmoother<TVector> m_endOffset; /* +0x160 */
	TMatrix3 m_mtxAtLiftoff; /* +0x1B0 */
	TIDString m_targetBone; /* +0x1E0 */
	int m_targetID; /* +0x1EC */
	float m_travelTime; /* +0x1F0 */
	float m_elapsedTime; /* +0x1F4 */
	TVector m_targetWorldPos; /* +0x200 */
	bool m_hasTickedOnce; /* +0x210 */
	bool m_isAttached; /* +0x211 */
	TVector m_startPos; /* +0x220 */
	float m_speedModifier; /* +0x230 */
}; // sizeof 0x240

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
		TIDString GetBoneName() const { return m_boneName; } // FUNCTION: SHH 0x10ced580
		const char* GetDetachSeq() const { return m_detachSeq; }
		short GetAttachSeq() const { return m_attachSeq; }
		float GetPriority() const { return (m_priority); }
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
	static void OnMapUnload() { sm_bones.Clear(); sm_bonesSetup = false; }
}; // sizeof 0x8

#endif
