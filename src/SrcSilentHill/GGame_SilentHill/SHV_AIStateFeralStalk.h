#ifndef SHV_AISTATEFERALSTALK_H
#define SHV_AISTATEFERALSTALK_H

#include "../../SrcCore/GCore/AIStateStalk.h"

struct TAI;
struct TAIStateBase;
template <class T> struct TArray;
struct TString;




























// Stalking as the Feral does it: it circles its enemy, closes in when too far away and backs off when too
// close.
struct TAIStateFeralStalk : public TAIStateStalk
{
	typedef TAIStateStalk Parent;

	TAIStateFeralStalk();
	virtual ~TAIStateFeralStalk();

	enum FeralStalkState
	{
		STALKSTATE_Stalking = 0,
		STALKSTATE_Advancing = 1,
		STALKSTATE_Retreating = 2,
		LAST_STALKSTATE = 3,
	};

	virtual bool Initialize(TAI* pAI);
	virtual void Uninitialize();
	virtual void Update();
	virtual TAIStateBase* Clone();
	float GetMinStalkRadius();
	void SetMinStalkRadius(float fMinRadius) { m_fMinStalkRadius = fMinRadius; }
	// Reads the inner stalking distance again after the AI database has been reloaded.
	virtual void NotifyDatabaseRefreshed() { RefreshCustomData(); } // FUNCTION: SHH 0x10df8c80

	virtual void DebugText(TArray<TString>& debugText, TAI* pAI) const;

	const TVector& GetRetreatDir() { return m_vRetreatDir; }

	bool IsRetreatEnabled() const { return m_bRetreatEnabled; }
	void EnableRetreat(bool bEnabled) { m_bRetreatEnabled = bEnabled; }

protected:
	virtual bool IsStalkDirectionValid(const TVector& origin, const TVector& dir, float height, float length);
	void DetermineStalkState();
	void StalkEnemy();
	void RefreshCustomData();
	void UpdateMotionChangeTime();

	TAIStateFeralStalk::FeralStalkState m_state; /* +0x040 */
	float m_fMoveOuterRadius; /* +0x044 */
	float m_fMoveInnerRadius; /* +0x048 */
	float m_fMinStalkRadius; /* +0x04C */
	TVector m_vRetreatDir; /* +0x050 */
	bool m_bRetreatEnabled; /* +0x060 */
}; // sizeof 0x70

#endif
