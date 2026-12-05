#ifndef HAVOKWORLDAPI_H
#define HAVOKWORLDAPI_H
#include "HavokRigidBodyApi.h"
class hkpCollisionListener;
class hkpEntity;
class hkpPhantom;
class hkpConstraintInstance;
class hkBool;

enum hkpStepResult
{
	HK_STEP_RESULT_SUCCESS,
	HK_STEP_RESULT_MEMORY_FAILURE_BEFORE_INTEGRATION,
	HK_STEP_RESULT_MEMORY_FAILURE_DURING_COLLIDE,
	HK_STEP_RESULT_MEMORY_FAILURE_DURING_TOI_SOLVE
};

enum hkpUpdateCollectionFilterMode
{
	HK_UPDATE_COLLECTION_FILTER_IGNORE_SHAPE_COLLECTIONS = 0,
	HK_UPDATE_COLLECTION_FILTER_PROCESS_SHAPE_COLLECTIONS = 1
};

// Methods used by the engine's world wrapper.
class hkpWorld
{
public:
	void addCollisionListener(hkpCollisionListener* listener);
	void removeCollisionListener(hkpCollisionListener* listener);
	hkpPhantom* addPhantom(hkpPhantom* phantom);
	void removePhantom(hkpPhantom* phantom);
	hkpConstraintInstance* addConstraint(hkpConstraintInstance* constraint);
	hkBool removeConstraint(hkpConstraintInstance* constraint);
	hkpStepResult stepDeltaTime(float elapsed);
	void updateCollisionFilterOnPhantom(hkpPhantom* phantom, hkpUpdateCollectionFilterMode updateCollectionFilter);

	hkpEntity* addEntity(hkpEntity* entity, hkpEntityActivation activation);
	hkBool removeEntity(hkpEntity* entity);

	const hkVector4& getGravity() const { return m_gravity; }
	unsigned char m_padWorld[0x10]; /* +0x000..+0x00F */
	hkVector4 m_gravity; /* +0x010 */
	class hkpSimulationIsland* m_fixedIsland; /* +0x020 */
	hkpRigidBody* m_fixedRigidBody; /* +0x024 */
	hkpRigidBody* getFixedRigidBody() const { return m_fixedRigidBody; }
	unsigned char unk28[0xB8]; /* +0x028..+0x0DF */
	hkArray<hkpPhantom*> m_phantoms; /* +0x0E0 */
	const hkArray<hkpPhantom*>& getPhantoms() const { return m_phantoms; }
};
#endif
