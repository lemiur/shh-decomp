#ifndef ICHARACTERCAPSULES_H
#define ICHARACTERCAPSULES_H
#include "VariableOperationNames.h"
#include "IObject.h"
#include "TCapsuleDef.h"
#include "StdDynArray.hpp"
#include "../../../Slayer/StdGlobal/StdGlobalMeshProperties.h"

namespace scripting { struct TCollisionDef; struct TStickyCapsule; }
namespace physics { struct TCollisionRep; struct TRigidBody; }
struct TAITrans;
struct ICharacter;

struct TRegisterCapsule {
	TRegisterCapsule(); // icharactercapsules.cpp:55
	int index; /* +0x000 */
	bool valid; /* +0x004 */
	short boneIndex; /* +0x006 */
	bool enabledOffensive; /* +0x008 */
	bool enabledDefensive; /* +0x009 */
	bool m_bhomingTarget; /* +0x00A */
	float radiusScale; /* +0x00C */
	float lengthScale; /* +0x010 */
	const TMeshCapsuleInfo::TCapsule* pCreatedFrom; /* +0x014 */
	const scripting::TCollisionDef* m_scriptDef; /* +0x018 */
	const scripting::TStickyCapsule* m_stickyDef; /* +0x01C */
}; // sizeof 0x20

struct ICharacterCapsules : public IObject /* +0x0 */ {
	INSTANCE_DECLARE(ICharacterCapsules, IObject, false) // FUNCTION: SHH 0x10562ab0 // FUNCTION: SHH 0x10562ae0 // FUNCTION: SHH 0x10562b60 // FUNCTION: SHH 0x10562b90 // FUNCTION: SHH 0x10562bb0
	ICharacterCapsules(); // icharactercapsules.cpp:61
	virtual ~ICharacterCapsules(); // override, icharactercapsules.cpp:72
	virtual bool Init(); // override, icharactercapsules.cpp:85
	virtual void UnGhost(); // override, icharactercapsules.cpp:254
	virtual void Ghost(); // override, icharactercapsules.cpp:241
	virtual void Tick(const TGTickParams& params); // override, icharactercapsules.cpp:271
	virtual void Render_Debug(const TDebugDrawOptions& options); // override, icharactercapsules.cpp:392
	virtual void Event_HitDefensiveCapsule(TRegisterCapsule* attacker, const TEventParams_Bump& params); // vtbl slot 129, icharactercapsules.cpp:432
	void Cap_DefenseStatus(int index, bool enabled); // icharactercapsules.cpp:575
	void Cap_OffenseStatus(int index, bool enabled); // icharactercapsules.cpp:596
	void Cap_DefenseStatusAll(bool enabled); // icharactercapsules.cpp:604
	void Cap_OffenseStatusAll(bool enabled); // icharactercapsules.cpp:610
	void Cap_SetPermanent(TRegisterCapsule* capsule, bool enabled); // icharactercapsules.cpp:616
	void Cap_EnablePermanent(TRegisterCapsule* capsule); // icharactercapsules.cpp:621
	void Cap_DisablePermanent(TRegisterCapsule* capsule); // icharactercapsules.cpp:626
	void Cap_HomingState(int index, bool enabled); // icharactercapsules.cpp:641
	int GetHomingCapsule(const TVector& v, const TAITrans& trans) const; // icharactercapsules.cpp:667
	int GetCapsuleIndex(const physics::TCollisionRep* rep); // icharactercapsules.cpp:696
	int GetCapsuleIndex(short BoneIndex); // icharactercapsules.cpp:706
	TVector GetCapsuleCenter(int index) const; // icharactercapsules.cpp:723
	physics::TRigidBody* GetCapsuleRigidBody(int capsuleIndex); // icharactercapsules.cpp:716
	bool GetCameraShotLocation(TMatrix4& m) const { return false; } // icharactercapsules.h:79
	bool AnyOffensiveEnabled() const { return m_offensiveEnabled > 0; }
	bool HasHomingCapsules() const { return m_homingEnabled > 0; }
	int GetOffensiveEnabledCount() const { return m_offensiveEnabled; }
	const TCapsuleDef& DefensiveCapsule(int index) const { return m_defensiveCapsuleDefs.At(index); } // icharactercapsules.h:83
	const TCapsuleDef& OffensiveCapsule(int index) const { return m_offensiveCapsuleDefs.At(index); }
	TRegisterCapsule* GetRegisterCapsule(const physics::TCollisionRep* rep); // icharactercapsules.cpp:631
	void ScaleOriginalBoundHeight(float);
	void ScaleOriginalBoundWidth(float);
	void ScaleTrivialBoundHeight(float);
	void ScaleTrivialBoundWidth(float);
	void ResetTrivialBoundHeight(); // icharactercapsules.h:91
	void ResetTrivialBoundWidth(); // icharactercapsules.h:92
	ICharacter* m_pOwner; /* +0x210 (PC: +0x220) */
	TArray<TRegisterCapsule> m_dList; /* +0x214 (PC: +0x224) */
private:
	void UpdateCapsules(const TGTickParams& params, bool bUpdateOffensive); // icharactercapsules.cpp:293
	void UpdateOffensive(const TGTickParams& params); // icharactercapsules.cpp:335
public:
	struct TOffensiveCapsuleState {
		TOffensiveCapsuleState() : m_enabled(false), m_dirty(false), m_lastPosition(0.0f, 0.0f, 0.0f), m_position(0.0f, 0.0f, 0.0f) {} // icharactercapsules.h:103
		bool m_enabled; /* +0x000 */
		bool m_dirty; /* +0x001 */
		float m_radius; /* +0x004 */
		float m_length; /* +0x008 */
		TVector m_lastPosition; /* +0x010 */
		TVector m_position; /* +0x020 */
	}; // sizeof 0x30
private:
	int m_offensiveEnabled; /* +0x234 (PC: +0x244) */
	int m_defensiveEnabled; /* +0x238 (PC: +0x248) */
	int m_homingEnabled; /* +0x23C (PC: +0x24C) */
	int m_handleOffensive; /* +0x240 (PC: +0x250) */
	int m_handleDefensive; /* +0x244 (PC: +0x254) */
	TArray<TCapsuleDef> m_offensiveCapsuleDefs; /* +0x248 (PC: +0x258) */
	TArray<TCapsuleDef> m_defensiveCapsuleDefs; /* +0x268 (PC: +0x278) */
	TArray<ICharacterCapsules::TOffensiveCapsuleState> m_offensiveCapsules; /* +0x288 (PC: +0x298) */
	TArray<physics::TRigidBody *> m_defensiveCapsules; /* +0x2A8 (PC: +0x2B8) */
	TArray<TRegisterCapsule *> m_homingCapsules; /* +0x2C8 (PC: +0x2D8) */
}; // sizeof 0x300 (X360: 0x2F0)

#endif
