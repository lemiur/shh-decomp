#ifndef ICHARACTERGOTO_H
#define ICHARACTERGOTO_H

#include "../IAIHint.h"
#include "StdMathVector.h"

struct ICharacterGoto : public IAIHint
{
	enum SKIP_ACTION
	{
		SKIP_NONE = 0,
		SKIP_ABORT = 1,
		SKIP_TELEPORT = 2
	};

	INSTANCE_DECLARE(ICharacterGoto, IAIHint, true) // FUNCTION: SHH 0x107562e0 // FUNCTION: SHH 0x10756310 // FUNCTION: SHH 0x107563b0 // FUNCTION: SHH 0x107563e0 // FUNCTION: SHH 0x10756400 // The RTTI and editor-type methods await byte and vtable checks.
	ICharacterGoto();
	virtual void Prop_Serialize();
	virtual bool GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin);
	virtual bool Init();
	virtual bool Activate(ICharacter* pCharacter);
	virtual bool Deactivate(ICharacter* pCharacter);
	virtual bool CancelOnArrival() const { return true; } // FUNCTION: SHH 0x10756410 // The inline return awaits matching.
	virtual TString GetSequence();
	virtual void TriggerCharacter(ICharacter* pCharacter);
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void Tick(const TGTickParams& params);
	virtual void SerializeProperties(TArchive& aArchive);
	virtual void StopMoving(ICharacter* pCharacter);
	virtual void OnSkip(ICharacter* pCharacter);
	virtual void OnReachedGoto(ICharacter* pCharacter);
	virtual TMatrix4 SkipLocation(ICharacter* pCharacter);
	virtual void Pausing(ICharacter* pCharacter);
	virtual void GatherSequences(TSequenceUsageTracker* pSequences);
	virtual void TriggerWhenReached(ICharacter* pCharacter);
	virtual ICharacter* GetPrimaryCharacter() const;
	virtual void AddFactoryCharacter(ICharacter* pCharacter);
	virtual void ResetOneTimeEvents(ICharacter* pCharacter);
	virtual void HandleArrival(TAI* pAI);
	virtual void HandleUseComplete(TAI* pAI);
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	virtual const char* SlayEd_QueryDrawSpriteID();

	bool m_bKill; /* +0x390 */
	bool m_bKillOffScreen; /* +0x391 */
	bool m_bWaitingForKill; /* +0x392 */
	bool m_bInitSkipLocation; /* +0x393 */
	SKIP_ACTION m_nSkipAction; /* +0x394 */
	TArray<unsigned int> m_dDeleteCharacters; /* +0x398 */
	TArray<unsigned int> m_dMovingCharacters; /* +0x3B8 */
	TArray<unsigned int> m_dMoreCharacters; /* +0x3D8 */
	IInstancePtr<IObject> m_pTriggeredWhenReached; /* +0x3F8 */
	IInstancePtr<ICharacterGoto> m_pNextPoint; /* +0x3FC */
	TSequenceController controller; /* +0x400 */
	TVector m_groundPoint; /* +0x420 */
	TArray<unsigned int> m_dDidTriggerWhenReachedForTheseCharacters; /* +0x430 */
	TArray<unsigned int> m_dDidOnReachedGotoForTheseCharacters; /* +0x450 */
}; // sizeof 0x470 (X360: 0x460)

#endif
