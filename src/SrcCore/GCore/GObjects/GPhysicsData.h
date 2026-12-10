#ifndef GPHYSICSDATA_H
#define GPHYSICSDATA_H

#include "../../../Slayer/Standard/StdString.h"
#include "../../../Slayer/Standard/StdMathVector.h"
#include "../../../Slayer/Standard/StdCollision.h"
#include "../../../Slayer/Standard/StdRTTI.h"
#include "../../../Slayer/Standard/StdColor.h"
#include "../../../Slayer/StdGlobal/StdGlobalMeshProperties.h"

class hkpRigidBody;
struct IObject;
struct TBaseProperty;
struct TScriptDef;
struct IObject;
struct TBaseProperty;
class hkpRigidBody;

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
struct TRigidBodyData {
	TRigidBodyData() : m_centerOfMass(0.0f, 0.0f, 0.0f), m_options(0), m_mass(1.0f), m_linearDamping(0.0f), m_angularDamping(0.05f), m_friction(0.5f), m_restitution(0.4f), m_maxLinearVelocity(6000.0f) {} // FUNCTION: SHH 0x1023bc90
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

struct IObject;
struct TBaseProperty;
class hkpRigidBody;

namespace physics
{
struct TObjectInterface;

struct TMeshProps
{
	TMeshProps(const TString& meshPath) : m_meshPath(meshPath) {}
	TMeshProps(const TString& meshPath, const TIDString& boundName);
	TMeshProps(const TMeshBoundInfo::TMesh* meshData);

	const TString& GetMeshPath() const { return m_meshPath; }
	const TMeshBoundInfo::TMesh* GetMeshData() const { return m_meshData; }

private:
	TString m_meshPath;
	TIDString m_boundName;
	// The path-only constructor leaves the embedded mesh pointer untouched.
	const TMeshBoundInfo::TMesh* m_meshData;
};

struct TObjectParams
{
	TObjectParams() { m_updateOwnerPosition = true; }

	bool m_updateOwnerPosition;
};

struct TEntityProps
{
	TEntityProps(PHYSICS_CLASS myClass) : m_userData(0), m_offset(0.0f, 0.0f, 0.0f), m_debugColor(1.0f, 1.0f, 1.0f, 1.0f), m_myClass(myClass) {}

	void* m_userData;
	TVector m_offset;
	TRGBA m_debugColor;
	PHYSICS_CLASS m_myClass;
};

struct TPhantomProps : public TEntityProps
{
	TPhantomProps(PHYSICS_CLASS myClass = PHYSICS_CLASS_ALL) : TEntityProps(myClass), m_generateTouchEvents(true) {} // gphysicsdata.h:97

	bool m_generateTouchEvents;
};

struct TCharacterProxyProps : public TEntityProps /* +0x0 */ {
	TCharacterProxyProps(PHYSICS_CLASS myClass = PHYSICS_CLASS_ALL) : TEntityProps(myClass) {} // gphysicsdata.h:103
}; // sizeof 0x40

struct TRigidBodyProps : public TEntityProps /* +0x0 */ {
	enum TMotionType {
		Dynamic = 0,
		Keyframed = 1,
		Fixed = 2,
		Projectile = 3,
	}; // sizeof 0x4
	bool IsKeyframed() const { return m_motionType == Keyframed; } // gphysicsdata.h:135
	TRigidBodyProps(PHYSICS_CLASS myClass = PHYSICS_CLASS_ALL) : TEntityProps(myClass), m_overrideData(false), m_motionType(Dynamic), m_pSurfaceMaterial(0) {}
	bool m_overrideData; /* +0x040 */
	TRigidBodyData m_data; /* +0x050 */
	TMotionType m_motionType; /* +0x080 */
	const TBaseProperty* m_pSurfaceMaterial; /* +0x084 */
}; // sizeof 0x90

struct TShapeProps {
	TShapeProps() { m_myPhysicsClass = 0; } // gphysicsdata.h:179
	unsigned int m_myPhysicsClass; /* +0x000 */
}; // sizeof 0x4

struct TSphereProps {
	TSphereProps(float radius) : m_radius(radius) {} // gphysicsdata.h:186
	float GetRadius() const { return m_radius; } // gphysicsdata.h:187
private:
	float m_radius; /* +0x000 */
}; // sizeof 0x4

struct TPhysicsManager;

struct TCollisionRep : public TRTTI
{
	friend struct TPhysicsManager; friend struct TObjectInterface;
	RTTI_DECLARE_NO_ID(TCollisionRep, TRTTI)
	virtual void Enable() = 0;
	virtual void Disable() = 0;
	virtual bool IsEnabled() const { return m_enabled; }
	void SetEnabled(bool enable) { if (enable) Enable(); else Disable(); }
	int GetID() const { return m_id; }
	IObject* GetOwner() { return m_owner; }
	const IObject* GetOwner() const { return m_owner; }
	virtual unsigned int GetPhysClass() const = 0;
	virtual void* GetUserData() const = 0;

	bool m_enableCollisionEvents;
	const TBaseProperty* m_pSurfaceMaterial;

protected:
	TCollisionRep(IObject* owner);
	virtual ~TCollisionRep() {}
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
}
namespace physics
{
struct TCylinderProps
{
	TCylinderProps(float radius, float height)
		: m_endPoint1(0.0f, 0.0f, 0.0f), m_endPoint2(0.0f, height, 0.0f), m_radius(radius) {}
	TCylinderProps(const TVector&, const TVector&, float);
	float GetRadius() const { return m_radius; }
	float GetHeight() const;
	const TVector& GetEndPoint1() const { return m_endPoint1; }
	const TVector& GetEndPoint2() const { return m_endPoint2; }

private:
	TVector m_endPoint1;
	TVector m_endPoint2;
	float m_radius;
};

struct TBoxProps
{
	TBoxProps(const TVector& halfExtents) : m_halfExtents(halfExtents) {}
	const TVector& GetHalfExtents() const { return m_halfExtents; }

private:
	TVector m_halfExtents;
};

struct TCapsuleProps
{
	TCapsuleProps(const TVector& endPoint1, const TVector& endPoint2, float radius) : m_endPoint1(endPoint1), m_endPoint2(endPoint2), m_radius(radius) {}
	const TVector& GetEndPoint1() const { return m_endPoint1; }
	const TVector& GetEndPoint2() const { return m_endPoint2; }
	float GetRadius() const { return m_radius; }

private:
	TVector m_endPoint1;
	TVector m_endPoint2;
	float m_radius;
};

struct TTriangleProps
{
	TTriangleProps(const TVector&, const TVector&, const TVector&);
	const TVector* GetVertices() const { return m_v; }

private:
	TVector m_v[3];
};

struct TConvexPolygonProps
{
	TConvexPolygonProps(TArray<TVector>& verts);
	const TArray<TVector>& GetVertices() const { return m_verts; }

private:
	TArray<TVector> m_verts;
};

struct TConvexHullProps
{
	TConvexHullProps(const TMeshBoundInfo::THull* hullData);
	TConvexHullProps(const TString& meshPath, const TIDString& boundName);
	TConvexHullProps(const TString& meshPath);
	const TString& GetConvexHullPath() const { return m_meshPath; }
	const TMeshBoundInfo::THull* GetConvexHullData() const { return m_hullData; }

private:
	TString m_meshPath;
	TIDString m_boundName;
	const TMeshBoundInfo::THull* m_hullData;
};
}

#endif
