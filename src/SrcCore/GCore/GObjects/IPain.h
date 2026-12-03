#ifndef IPAIN_H
#define IPAIN_H

#include "IEntity.h"
#include "../IInstancePtr.hpp"
#include "StdDynArray.hpp"
#include "GOTypes.h"
#include "EnvAttackTypes.h"

struct TTypeInfoPrim;
struct TScriptDef;
struct IInstance;
struct IObject;
struct ICharacter;
struct TGTickParams;
struct TString;
struct TEventParams_Touch;
struct TEventParams_UnTouch;
struct TInstRenderData;
namespace scripting { struct TSequence; }

struct IPain : public IEntity /* +0x0 */ {
	struct TTrackObject {
		int m_object; /* +0x000 */
		float m_timeUntilAttack; /* +0x004 */
		scripting::TSequence* m_pSequence; /* +0x008 */
		int m_handle; /* +0x00C */
	}; // sizeof 0x10
	INSTANCE_DECLARE(IPain, IEntity, true) // FUNCTION: SHH 0x104d6e50 // FUNCTION: SHH 0x104d6e80 // FUNCTION: SHH 0x104d6f10 // FUNCTION: SHH 0x104d6f40 // FUNCTION: SHH 0x104d6f60
	bool m_enabled; /* +0x210 */
	bool m_triggerToggles; /* +0x211 */
	bool m_TurnOffAfterHit; /* +0x212 */
	bool m_AffectsTargetOnTrigger; /* +0x213 */
	IInstancePtr<IObject> m_pTargetOnTrigger; /* +0x214 */
	unsigned int m_orFlags; /* +0x218 */
	unsigned int m_andFlags; /* +0x21C */
	bool m_affectsPlayer; /* +0x220 */
	bool m_affectsEnemies; /* +0x221 */
	TArray<IInstancePtr<ICharacter> > m_dpAllowedCharacters; /* +0x224 */
	TCollisionBound m_bound; /* +0x244 */
	bool m_multisample; /* +0x264 */
	TDamageMode m_damageMode; /* +0x268 */
	int m_damageAmount; /* +0x26C */
	float m_attackDelay; /* +0x270 */
	TEnvironmentalAttackProperty m_aAttackType; /* +0x274 */
	IInstancePtr<IObject> m_pTriggerWhenInflicting; /* +0x278 */
	bool m_allowRetrigger; /* +0x27C */
	bool m_alreadyTriggered; /* +0x27D */
	TArray<IPain::TTrackObject> m_dDamaging; /* +0x280 */
	float m_elapsedSinceUpdate; /* +0x2A0 */

	IPain(); // ipain.cpp:49
	virtual ~IPain(); // override, ipain.cpp:79
	virtual bool Init(); // override, ipain.cpp:83
	virtual void Prop_Serialize(); // override, ipain.cpp:111
	virtual void Tick(const TGTickParams& params); // override, ipain.cpp:142
	virtual void Trigger(); // override, ipain.cpp:306
	virtual void Ghost(); // override, ipain.cpp:356
	virtual void UnGhost(); // override, ipain.cpp:363
	virtual void Event_Delete(); // override, ipain.cpp:370
	virtual void InitInLevel(); // override, ipain.cpp:101
	virtual void SetState(bool bState); // ipain.cpp:345
	virtual bool ModifiesPaths() { return m_affectsEnemies; } // FUNCTION: SHH 0x104d6f70
	virtual bool InitModifyNetworkOn(); // ipain.cpp:96
	virtual void UnTrigger(); // override, ipain.cpp:329
	virtual bool QueryReactionClassify(TArray<TString>& dList) const; // override, ipain.cpp:136
	virtual void Event_Touch(const TEventParams_Touch& params); // override, ipain.cpp:375
	virtual void Event_UnTouch(const TEventParams_UnTouch& params); // override, ipain.cpp:424
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // ipain.cpp:439
protected:
	virtual bool Affects(IObject* pObject); // ipain.cpp:453
	virtual float Multisample(IObject* pObject, int handle); // ipain.cpp:472
	virtual void Object_Enter(IObject* pObject) { } // FUNCTION: SHH 0x104d6f90
	virtual void Object_Exit(IObject* pObject) { } // FUNCTION: SHH 0x104d6fa0
}; // sizeof 0x2B0

#endif
