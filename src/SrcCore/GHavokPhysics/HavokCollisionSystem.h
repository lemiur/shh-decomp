#ifndef HAVOKCOLLISIONSYSTEM_H
#define HAVOKCOLLISIONSYSTEM_H
#include "../GCore/GOPhysics.h"
#include "../GCore/GObjects/GPhysicsData.h"
#include "StdDynArray.h"
struct TMatrix4;
struct TRotation;
namespace physics {
struct TRigidBodyProps;
struct TMeshCollisionData;
struct TRigidBody;
struct TShape;
struct TPhantom;
struct TCharacterProxyProps;
struct TCharacterProxy;
struct TRagdoll;
struct TConstraint;
struct TObjectInterface : public TEntityNode<TObjectInterface>
{
	TObjectInterface(IObject* parent, const TObjectParams& params); // havokcollisionsystem.cpp:33
	~TObjectInterface(); // havokcollisionsystem.cpp:38
	void Init(); // havokcollisionsystem.cpp:54
	void DestroyAllCollision(); // havokcollisionsystem.cpp:44
	void EnableAllCollision(bool enable); // havokcollisionsystem.cpp:73
	void Teleport(const TMatrix4& transform, bool translation); // havokcollisionsystem.cpp:108
	void SetPostVelocityDelta(const TVector& linearDelta)
	{
		ASSERT(linearDelta.ValidNumbers());
		m_linearDelta += linearDelta;
	}
	const TVector& GetPostVelocityDelta() { return m_linearDelta; } // havokcollisionsystem.h:31
	void SetPostAngularDelta(const TRotation& angularDelta); // havokcollisionsystem.cpp:119
	void AllowInterEntityCollision(bool allow) { m_allowInterEntityCollision = allow; }
	void NotifyUpdate(); // havokcollisionsystem.cpp:447
	bool IsCollisionEnabled() const; // havokcollisionsystem.cpp:99
	bool LoadPhysicsData(const TRigidBodyProps& props, const TMeshCollisionData* data, TArray<TCollisionRep*>* entityList); // havokcollisionsystem.cpp:170
	TRigidBody* CreateRigidBodyFromData(const char* entityName, const TRigidBodyProps& props, const TMeshCollisionData* data); // havokcollisionsystem.cpp:248
	TRigidBody* CreateRigidBody(const TRigidBodyProps& props, const TShape& shape); // havokcollisionsystem.cpp:276
	TPhantom* CreatePhantom(const TPhantomProps& props, const TShape& shape); // havokcollisionsystem.cpp:284
	TCharacterProxy* CreateCharacterProxy(const TCharacterProxyProps& props); // havokcollisionsystem.cpp:295
	const TVector& GetDesiredVelocity() const;
	void CreateRagdollSystem(const TRagdoll* ragdoll, const TRigidBodyProps& props); // havokcollisionsystem.cpp:332
	void DeleteCollision(TCollisionRep* rep); // havokcollisionsystem.cpp:373
	bool m_allowInterEntityCollision;
	TArray<TRigidBody*>& GetRigidBodies() { return m_rigidBodies; } // havokcollisionsystem.h:56
	const TArray<TRigidBody*>& GetRigidBodies() const { return m_rigidBodies; } // havokcollisionsystem.h:57
	TArray<TPhantom*>& GetPhantoms() { return m_phantoms; } // havokcollisionsystem.h:58
	const TArray<TPhantom*>& GetPhantoms() const { return m_phantoms; }
	TCharacterProxy* GetCharacterProxy() { return m_characterProxy; } // havokcollisionsystem.h:60
	const TCharacterProxy* GetCharacterProxy() const;
	bool RequiresSimulationUpdate() const; // havokcollisionsystem.cpp:434
	unsigned int AddRigidBody(TRigidBody* body); // havokcollisionsystem.cpp:394
	unsigned int AddPhantom(TPhantom* phantom); // havokcollisionsystem.cpp:414
	void SetCharacterProxy(TCharacterProxy* proxy); // havokcollisionsystem.cpp:326
	void DeactivateRigidBodies();
private: friend struct TPhysicsManager;
	void PreStepSimulation(float invElapsed); // havokcollisionsystem.cpp:424
	void PostStepSimulation(float elapsed); // havokcollisionsystem.cpp:429
	bool m_initialized;
	bool m_updating;
	TVector m_linearDelta;
	TVector m_desiredVelocity;
	TObjectParams m_params;
	TArray<TRigidBody*> m_rigidBodies;
	TArray<TPhantom*> m_phantoms;
	TCharacterProxy* m_characterProxy;
	TArray<TConstraint*> m_ragdollConstraints;
	IObject* m_parent;
};
}
#endif
