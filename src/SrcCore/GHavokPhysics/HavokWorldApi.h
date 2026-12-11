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

class hkpRayHitCollector;
struct hkpWorldRayCastInput
{
	hkpWorldRayCastInput() : m_enableShapeCollectionFilter(false), m_filterInfo(0) {}
	hkVector4 m_from;
	hkVector4 m_to;
	hkBool m_enableShapeCollectionFilter;
	unsigned int m_filterInfo;
};
struct hkpShapeRayCastCollectorOutput
{
	hkpShapeRayCastCollectorOutput() : m_hitFraction(1.0f), m_extraInfo(-1) {}
	inline void reset() { m_hitFraction = 1.0f; m_extraInfo = -1; }
	hkVector4 m_normal;
	float m_hitFraction;
	int m_extraInfo;
};
struct hkpShapeRayCastOutput : public hkpShapeRayCastCollectorOutput
{
	enum { MAX_HIERARCHY_DEPTH = 8 };
	hkpShapeRayCastOutput() : m_shapeKeyIndex(0) { m_shapeKeys[0] = 0xffffffff; }
	inline void reset() { hkpShapeRayCastCollectorOutput::reset(); m_shapeKeyIndex = 0; m_shapeKeys[0] = 0xffffffff; }
	unsigned int m_shapeKeys[MAX_HIERARCHY_DEPTH];
	int m_shapeKeyIndex;
};
struct hkpWorldRayCastOutput : public hkpShapeRayCastOutput
{
	hkpWorldRayCastOutput() : m_rootCollidable(0) {}
	inline void reset() { m_rootCollidable = 0; hkpShapeRayCastOutput::reset(); }
	hkBool hasHit() const { return m_rootCollidable != 0; }
	const hkpCollidable* m_rootCollidable;
};
class hkContactPoint
{
public:
	const hkVector4& getPosition() const { return m_position; }
	const hkVector4& getNormal() const { return m_separatingNormal; }
	float getDistance() const { return m_separatingNormal(3); }
	void setDistance(float d) { m_separatingNormal(3) = d; }
protected:
	hkVector4 m_position;
	hkVector4 m_separatingNormal;
};
struct hkpRootCdPoint
{
	hkContactPoint m_contact;
	const hkpCollidable* m_rootCollidableA;
	unsigned int m_shapeKeyA;
	const hkpCollidable* m_rootCollidableB;
	unsigned int m_shapeKeyB;
};

struct hkpCdPoint;
class hkpRayHitCollector
{
public:
	hkpRayHitCollector() : m_earlyOutHitFraction(1.0f) {}
	virtual void addRayHit(const hkpCdBody& cdBody, const hkpShapeRayCastCollectorOutput& hitInfo) = 0;
	virtual ~hkpRayHitCollector() {}
	inline void reset() { m_earlyOutHitFraction = 1.0f; }
	float m_earlyOutHitFraction;
};
class hkpAllRayHitCollector : public hkpRayHitCollector
{
public:
	hkpAllRayHitCollector() { reset(); }
	virtual ~hkpAllRayHitCollector() {}
	void sortHits();
	inline void reset() { m_hits.clear(); hkpRayHitCollector::reset(); }
	inline const hkArray<hkpWorldRayCastOutput>& getHits() const { return m_hits; }
	hkInplaceArray<hkpWorldRayCastOutput, 8> m_hits;
protected:
	virtual void addRayHit(const hkpCdBody& cdBody, const hkpShapeRayCastCollectorOutput& hitInfo);
};
class hkpClosestRayHitCollector : public hkpRayHitCollector
{
public:
	inline hkpClosestRayHitCollector() { reset(); }
	inline virtual ~hkpClosestRayHitCollector() {}
	inline void reset() { m_rayHit.reset(); hkpRayHitCollector::reset(); }
	inline hkBool hasHit() const { return m_rayHit.hasHit(); }
	inline const hkpWorldRayCastOutput& getHit() const { return m_rayHit; }
protected:
	virtual void addRayHit(const hkpCdBody& cdBody, const hkpShapeRayCastCollectorOutput& hitInfo);
	hkpWorldRayCastOutput m_rayHit;
};
class hkpCdPointCollector
{
public:
	HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CDINFO, hkpCdPointCollector);
	hkpCdPointCollector() { reset(); }
	virtual ~hkpCdPointCollector() {}
	virtual void addCdPoint(const hkpCdPoint& point) = 0;
	inline void reset() { m_earlyOutDistance = 3.40282e38f; }
	float m_earlyOutDistance;
};
class hkpClosestCdPointCollector : public hkpCdPointCollector
{
public:
	HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CDINFO, hkpClosestCdPointCollector);
	hkpClosestCdPointCollector() { reset(); }
	virtual ~hkpClosestCdPointCollector() {}
	inline void reset()
	{
		m_hitPoint.m_rootCollidableA = 0;
		m_hitPoint.m_contact.setDistance(3.40282e38f);
		hkpCdPointCollector::reset();
	}
	inline hkBool hasHit() const { return m_hitPoint.m_rootCollidableA != 0; }
	inline const hkpRootCdPoint& getHit() const { return m_hitPoint; }
	hkpRootCdPoint m_hitPoint;
protected:
	virtual void addCdPoint(const hkpCdPoint& point);
};
class hkpAllCdPointCollector : public hkpCdPointCollector
{
public:
	HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CDINFO, hkpAllCdPointCollector);
	hkpAllCdPointCollector() { reset(); }
	virtual ~hkpAllCdPointCollector() {}
	void sortHits();
	inline void reset() { m_hits.clear(); hkpCdPointCollector::reset(); }
	inline const hkArray<hkpRootCdPoint>& getHits() const { return m_hits; }
	hkInplaceArray<hkpRootCdPoint, 8> m_hits;
protected:
	virtual void addCdPoint(const hkpCdPoint& point);
};
struct hkpLinearCastInput
{
	hkpLinearCastInput() : m_maxExtraPenetration(1.192092896e-07f), m_startPointTolerance(1.192092896e-07f) {}
	hkVector4 m_to;
	float m_maxExtraPenetration;
	float m_startPointTolerance;
};

enum hkpUpdateCollisionFilterOnWorldMode
{
	HK_UPDATE_FILTER_ON_WORLD_FULL_CHECK = 0,
	HK_UPDATE_FILTER_ON_WORLD_DISABLE_ENTITY_ENTITY_COLLISIONS_ONLY = 1
};

class hkAabb
{
public:
	hkVector4 m_min;
	hkVector4 m_max;
};

class hkpWorldCinfo : public hkReferencedObject
{
public:
	enum SolverType
	{
		SOLVER_TYPE_INVALID = 0,
		SOLVER_TYPE_2ITERS_SOFT = 1,
		SOLVER_TYPE_2ITERS_MEDIUM = 2,
		SOLVER_TYPE_2ITERS_HARD = 3,
		SOLVER_TYPE_4ITERS_SOFT = 4,
		SOLVER_TYPE_4ITERS_MEDIUM = 5,
		SOLVER_TYPE_4ITERS_HARD = 6,
		SOLVER_TYPE_8ITERS_SOFT = 7,
		SOLVER_TYPE_8ITERS_MEDIUM = 8,
		SOLVER_TYPE_8ITERS_HARD = 9
	};
	enum SimulationType
	{
		SIMULATION_TYPE_INVALID = 0,
		SIMULATION_TYPE_DISCRETE = 1,
		SIMULATION_TYPE_CONTINUOUS = 2,
		SIMULATION_TYPE_MULTITHREADED = 3
	};
	enum BroadPhaseBorderBehaviour
	{
		BROADPHASE_BORDER_ASSERT = 0,
		BROADPHASE_BORDER_FIX_ENTITY = 1,
		BROADPHASE_BORDER_REMOVE_ENTITY = 2,
		BROADPHASE_BORDER_DO_NOTHING = 3
	};
	hkpWorldCinfo();
	virtual ~hkpWorldCinfo() {}
	void setupSolverInfo(SolverType st);
	void setBroadPhaseWorldSize(float size);

	unsigned char m_padAlign0[0x08]; /* +0x008..+0x00F */
	hkVector4 m_gravity; /* +0x010 */
	int m_broadPhaseQuerySize; /* +0x020 */
	float m_contactRestingVelocity; /* +0x024 */
	signed char m_broadPhaseBorderBehaviour; /* +0x028 */
	unsigned char m_padAlign1[0x07]; /* +0x029..+0x02F */
	hkAabb m_broadPhaseWorldAabb; /* +0x030 */
	float m_collisionTolerance; /* +0x050 */
	hkpCollisionFilter* m_collisionFilter; /* +0x054 */
	unsigned char m_padRest[0x59]; /* +0x058..+0x0B0 */
	signed char m_simulationType; /* +0x0B1 */
	unsigned char m_padEnd[0x0E]; /* +0x0B2..+0x0BF */
};

class hkpWorldDeletionListener
{
public:
	virtual ~hkpWorldDeletionListener() {}
	virtual void worldDeletedCallback(hkpWorld* world) {}
};

struct hkpCollidableAddedEvent;
struct hkpCollidableRemovedEvent;

#ifndef HKP_PHANTOM_OVERLAP_LISTENER_DEFINED
#define HKP_PHANTOM_OVERLAP_LISTENER_DEFINED
class hkpPhantomOverlapListener
{
public:
	virtual void collidableAddedCallback(const hkpCollidableAddedEvent& event) = 0;
	virtual void collidableRemovedCallback(const hkpCollidableRemovedEvent& event) = 0;
	virtual ~hkpPhantomOverlapListener() {}
};
#endif

class hkpBroadPhaseBorder : public hkReferencedObject,
	protected hkpWorldDeletionListener,
	protected hkpPhantomOverlapListener
{
public:
	HK_DECLARE_CLASS_ALLOCATOR((HK_MEMORY_CLASS)0x0d);
	hkpBroadPhaseBorder(hkpWorld* world, hkpWorldCinfo::BroadPhaseBorderBehaviour type = hkpWorldCinfo::BROADPHASE_BORDER_ASSERT);
	virtual ~hkpBroadPhaseBorder();
	virtual void maxPositionExceededCallback(hkpEntity* body);
	virtual void deactivate();
	virtual void collidableAddedCallback(const hkpCollidableAddedEvent& event);
	virtual void collidableRemovedCallback(const hkpCollidableRemovedEvent& event);
	virtual void worldDeletedCallback(hkpWorld* world);
	hkpWorld* m_world; /* +0x010 */
	hkpPhantom* m_phantoms[6]; /* +0x014 */
	hkpWorldCinfo::BroadPhaseBorderBehaviour m_type; /* +0x02C */
};

class hkpCollisionDispatcher;
class hkpAgentRegisterUtil
{
public:
	static void registerAllAgents(hkpCollisionDispatcher* dis);
};

// Methods used by the engine's world wrapper.
class hkpWorld : public hkReferencedObject
{
public:
	HK_DECLARE_CLASS_ALLOCATOR((HK_MEMORY_CLASS)0x2e);
	hkpWorld(const hkpWorldCinfo& info, unsigned int sdkversion = 0xc3b4);
	void addCollisionListener(hkpCollisionListener* listener);
	void removeCollisionListener(hkpCollisionListener* listener);
	hkpPhantom* addPhantom(hkpPhantom* phantom);
	void removePhantom(hkpPhantom* phantom);
	hkpConstraintInstance* addConstraint(hkpConstraintInstance* constraint);
	hkBool removeConstraint(hkpConstraintInstance* constraint);
	hkpStepResult stepDeltaTime(float elapsed);
	void updateCollisionFilterOnPhantom(hkpPhantom* phantom, hkpUpdateCollectionFilterMode updateCollectionFilter);
	void setBroadPhaseBorder(hkpBroadPhaseBorder* bpb);
	hkpBroadPhaseBorder* getBroadPhaseBorder() const;
	void setCollisionFilter(hkpCollisionFilter* filter, hkBool runUpdateCollisionFilterOnWorld = true, hkpUpdateCollisionFilterOnWorldMode updateFilterMode = HK_UPDATE_FILTER_ON_WORLD_FULL_CHECK, hkpUpdateCollectionFilterMode updateCollectionFilter = HK_UPDATE_COLLECTION_FILTER_PROCESS_SHAPE_COLLECTIONS);
	void updateCollisionFilterOnEntity(hkpEntity* entity, hkpUpdateCollisionFilterOnEntityMode updateMode, hkpUpdateCollectionFilterMode updateShapeCollectionFilter);
	hkpCollisionDispatcher* getCollisionDispatcher() const { return m_collisionDispatcher; }

	hkpEntity* addEntity(hkpEntity* entity, hkpEntityActivation activation);
	hkBool removeEntity(hkpEntity* entity);
	void castRay(const hkpWorldRayCastInput& input, hkpWorldRayCastOutput& output) const;
	void castRay(const hkpWorldRayCastInput& input, hkpRayHitCollector& collector) const;
	void linearCast(const hkpCollidable* collA, const hkpLinearCastInput& input, hkpCdPointCollector& castCollector, hkpCdPointCollector* startCollector = 0) const;

	const hkVector4& getGravity() const { return m_gravity; }
	unsigned char m_padWorld[0x08]; /* +0x008..+0x00F */
	hkVector4 m_gravity; /* +0x010 */
	class hkpSimulationIsland* m_fixedIsland; /* +0x020 */
	hkpRigidBody* m_fixedRigidBody; /* +0x024 */
	hkpRigidBody* getFixedRigidBody() const { return m_fixedRigidBody; }
	unsigned char unk28[0x4C]; /* +0x028..+0x073 */
	hkpCollisionDispatcher* m_collisionDispatcher; /* +0x074 */
	unsigned char unk78[0x68]; /* +0x078..+0x0DF */
	hkArray<hkpPhantom*> m_phantoms; /* +0x0E0 */
	const hkArray<hkpPhantom*>& getPhantoms() const { return m_phantoms; }
	unsigned char unkEC[0x1E4]; /* +0x0EC..+0x2CF */
	hkVector4 m_broadPhaseExtents[2]; /* +0x2D0 */
	unsigned char unk2F0[0x20]; /* +0x2F0..+0x30F */
};
#endif
