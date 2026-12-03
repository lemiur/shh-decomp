#ifndef GPHYSICSDATA_H
#define GPHYSICSDATA_H

#include "../../../Slayer/Standard/StdString.h"
#include "../../../Slayer/Standard/StdMathVector.h"
#include "../../../Slayer/Standard/StdCollision.h"
#include "../../../Slayer/Standard/StdRTTI.h"

class hkpRigidBody;
struct IObject;
struct TBaseProperty;
struct TScriptDef;

enum EBoundType {
	BOUND_TYPE_SPHERE = 0,
	BOUND_TYPE_CAPSULE = 1,
	BOUND_TYPE_CYLINDER = 2,
	BOUND_TYPE_NONE = 3,
	BOUND_TYPE_INVALID = 4,
};

// The X360 PDB records no home for the enum; it is kept with the physics data here.
enum PHYSICS_CLASS {
	PHYSICS_CLASS_ALL = 0,
	PHYSICS_CLASS_NONE = 1,
	PHYSICS_CLASS_SCENE = 2,
	PHYSICS_CLASS_KEYFRAMED = 3,
	PHYSICS_CLASS_DYNAMIC = 4,
	PHYSICS_CLASS_PLAYER = 5,
	PHYSICS_CLASS_AI = 6,
	PHYSICS_CLASS_DISABLED_CHARACTER = 7,
	PHYSICS_CLASS_DEFENSIVECAPSULE = 8,
	PHYSICS_CLASS_PROJECTILE = 9,
	PHYSICS_CLASS_PROJECTILEBLOCKER = 10,
	PHYSICS_CLASS_CAMERABLOCKER = 11,
	PHYSICS_CLASS_COMBATBOUND = 12,
	PHYSICS_CLASS_DYNAMICBOUND = 13,
	PHYSICS_CLASS_RAGDOLL = 14,
	PHYSICS_CLASS_DEBRIS = 15,
	PHYSICS_CLASS_ALL_CHARACTERS_TRIGGER = 16,
	PHYSICS_CLASS_ALL_CHARACTERS_SOLID = 17,
	PHYSICS_CLASS_ALL_CHARACTERS_INVISIBLE = 18,
	PHYSICS_CLASS_PLAYER_ONLY = 19,
	PHYSICS_CLASS_DYNAMICS_ONLY = 20,
	PHYSICS_CLASS_AI_ONLY = 21,
	PHYSICS_CLASS_MELEE_WEAPON = 22,
	PHYSICS_CLASS_PICKUP = 23,
	PHYSICS_CLASS_CHARACTER_PHANTOM = 24,
	PHYSICS_CLASS_NPC_CHARACTER_PHANTOM = 25,
	PHYSICS_CLASS_DEAD_CHARACTER = 26,
	PHYSICS_CLASS_TEST = 27,
	PHYSICS_CLASS_MAX = 28,
}; // sizeof 0x4

namespace physics
{
struct TObjectInterface;

struct TCollisionRep : public TRTTI
{
	RTTI_DECLARE(TCollisionRep, TRTTI)

	virtual void Enable() = 0;
	virtual void Disable() = 0;
	virtual bool IsEnabled() const { return m_enabled; }
	void SetEnabled(bool enable) { m_enabled = enable; }
	int GetID() const { return m_id; }
	IObject* GetOwner() { return m_owner; }
	const IObject* GetOwner() const { return m_owner; }
	virtual unsigned int GetPhysClass() const = 0;
	virtual void* GetUserData() const = 0;

	bool m_enableCollisionEvents;
	const TBaseProperty* m_pSurfaceMaterial;

protected:
	TCollisionRep(IObject* owner);
	virtual ~TCollisionRep();

	IObject* m_owner;
	int m_id;
	bool m_enabled;
	TObjectInterface* m_physics;
};

namespace tests
{
struct TWorldTraceOutput
{
	TWorldTraceOutput() : m_hitObject(0), m_rep(0), m_pRidigBody(0) {}

	TCollision m_details;
	IObject* m_hitObject;
	TCollisionRep* m_rep;
	hkpRigidBody* m_pRidigBody;
};
}

struct TRigidBodyData {
	TRigidBodyData(); // gphysicsdata.h:110
	void Prop_Serialize(TScriptDef* scriptDef); // gphysicsdata.cpp:15
	enum {
		CalculateMass = 1,
		InitiallyAsleep = 4,
	};
	TVector m_centerOfMass; /* +0x000 */
	TString m_name; /* +0x010 */
	unsigned int m_options; /* +0x014 */
	float m_mass; /* +0x018 */
	float m_linearDamping; /* +0x01C */
	float m_angularDamping; /* +0x020 */
	float m_friction; /* +0x024 */
	float m_restitution; /* +0x028 */
	float m_maxLinearVelocity; /* +0x02C */
}; // sizeof 0x30
}

#endif
