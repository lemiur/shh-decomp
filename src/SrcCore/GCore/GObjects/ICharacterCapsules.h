#ifndef ICHARACTERCAPSULES_H
#define ICHARACTERCAPSULES_H

#include "IObject.h"
#include "StdDynArray.h"
#include "../../../Slayer/StdGlobal/StdGlobalMeshProperties.h"

struct ICharacter;
namespace scripting { struct TCollisionDef; }
namespace scripting { struct TStickyCapsule; }

struct TRegisterCapsule
{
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

struct ICharacterCapsules : public IObject
{
	void Cap_DefenseStatus(int index, bool enabled);
	void Cap_OffenseStatus(int index, bool enabled);
	void Cap_DefenseStatusAll(bool enabled); // icharactercapsules.cpp:604
	void Cap_OffenseStatusAll(bool enabled);
	void Cap_HomingState(int index, bool enabled);
	ICharacter* m_pOwner; /* +0x220 */
	TArray<TRegisterCapsule> m_dList; /* +0x224 */
};

#endif
