#ifndef GCHARGRAPPLING_H
#define GCHARGRAPPLING_H

#include "ICharacterPhysics.h"
#include "StdDynArray.hpp"
#include "../../../Slayer/Standard/StdMathVector.h"
struct ICharacter;
struct TReactionExt;
struct TCommit_GrappleFollow;
// Starts, updates and ends the grapples of one character, who is either the attacker (driver) or a victim.
struct TGrappleManager
{

	TGrappleManager(ICharacter* self);
	~TGrappleManager();
	ICharacter* GetPartner(int index);
	ICharacter* GetDriver();
	void Reset();
	void Tick();
	void GrabTarget(bool bKeepAtSameHeights, bool bDontAllowAttakerMovement, bool bSetMinimumY, bool bSetMaximumXZ);
	void Grab(int targetId, bool bKeepAtSameHeights, bool bDontAllowAttakerMovement, bool bSetMinimumY, bool bSetMaximumXZ);
	void FlipAttackerAndDefender();
	void Release();
	void OnReaction(const TReactionExt& reaction);
	void Break();









	bool IsGrappling() const { return m_enabled; }
	bool IsDriver() const { return IsGrappling() && m_driver; }
	bool IsFollower() const { return IsGrappling() && !m_driver; }
	bool IsPartner(int id) const { return m_partners.Contains(id); }
	int GetNumPartners() const { return m_partners.Length(); }
	float GetTimeUngrappled() const;
private:
	void Grabbed(ICharacter* attacker, bool bDontAllowAttakerMovement, bool bSetMinimumY, bool bSetMaximumXZ);
	bool InGrappleSequence() const;
	void ReleaseAll();
	void ReleasePartner(int partnerId);
	void OnGrappleBroken();
	bool m_enabled; /* +0x000 */
	bool m_driver; /* +0x001 */
	float m_timeUngrappled; /* +0x004 */
	ICharacter* m_self; /* +0x008 */
	TCommit_GrappleFollow* m_physics; /* +0x00C */
	TArray<int> m_partners; /* +0x010 */
	bool m_bFirstTick; /* +0x030 */
	bool m_bKeepAtSameHeights; /* +0x031 */
	bool m_bDontAllowAttakerMovement; /* +0x032 */
	bool m_bShouldHeadAnimateOnRelease; /* +0x033 */
	bool m_bSetMinimumY; /* +0x034 */
	float m_minimumY; /* +0x038 */
}; // sizeof 0x3C


// Physics controller for a grabbed character: keeps it at the attacker's grapple bone while the grapple lasts.
struct TCommit_GrappleFollow : public TCommitCharacterPhysics /* +0x0 */
{
	friend struct TGrappleManager;
	RTTI_DECLARE(TCommit_GrappleFollow, TCommitCharacterPhysics) // FUNCTION: SHH 0x106e9bf0 // FUNCTION: SHH 0x106e9c20 // FUNCTION: SHH 0x106e9ca0 // FUNCTION: SHH 0x106e9cd0

	TCommit_GrappleFollow(ICharacter* owner);
protected:
	virtual ~TCommit_GrappleFollow();
	virtual bool Tick(float elapsed);
	// Returns false so that the controller survives its removal; the grapple manager owns it.
	virtual bool Removed() { return false; } // FUNCTION: SHH 0x106e9cf0
	virtual const char* Desc() { return "Grapple Follow"; } // FUNCTION: SHH 0x106e9d00
	virtual TGCommitCharacterPhysicsType GetType() const { return GCOMMIT_GRAPPLEDEFEND; } // FUNCTION: SHH 0x106e9d20
	virtual void SetDriver(ICharacter* driver);
	virtual bool RequiresFixedTick() { return true; } // FUNCTION: SHH 0x106e9d40
	virtual bool RequiresBoneUpdates() { return true; } // FUNCTION: SHH 0x106e9d50
	virtual void Event_PostPhysics(TEventParams_PostPhysics& params);

	void DisablePositioningForThisFrameOnly() { m_bDisableForThisFrameOnly = true; }
	void FindGrappleBone();
	void SetKeepAtSameHeights(bool bEnable) { m_bKeepAtSameHeights = bEnable; }
private:
	float CalcDefenderDeltaY(float origDelta) const;
	bool m_bKeepAtSameHeights; /* +0x008 */
	bool m_bDontAllowAttakerMovement; /* +0x009 */
	bool m_bSetMinimumY; /* +0x00A */
	float m_minimumY; /* +0x00C */
	bool m_bDisableForThisFrameOnly; /* +0x010 */
	ICharacter* GetDriver() const;
	int m_driver; /* +0x014 */
	int m_grappleBone; /* +0x018 */
	bool m_bShouldHeadAnimateOnRelease; /* +0x01C */
	TVector m_debugReactorStart; /* +0x020 */
	TVector m_debugReactorEnd; /* +0x030 */
	TVector m_debugReactorContactPoint; /* +0x040 */
	bool m_bDebugReactorCollided; /* +0x050 */
	TVector m_debugAttackerStart; /* +0x060 */
	TVector m_debugAttackerEnd; /* +0x070 */
	TVector m_debugAttackerContactPoint; /* +0x080 */
	bool m_bDebugAttackerCollided; /* +0x090 */
	virtual void Render_Debug(const TDebugDrawOptions& options);
}; // sizeof 0xA0

#endif
