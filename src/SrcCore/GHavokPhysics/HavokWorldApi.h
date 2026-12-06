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
	hkVector4 m_normal;
	float m_hitFraction;
	int m_extraInfo;
};
struct hkpShapeRayCastOutput : public hkpShapeRayCastCollectorOutput
{
	enum { MAX_HIERARCHY_DEPTH = 8 };
	hkpShapeRayCastOutput() : m_shapeKeyIndex(0) { m_shapeKeys[0] = 0xffffffff; }
	unsigned int m_shapeKeys[MAX_HIERARCHY_DEPTH];
	int m_shapeKeyIndex;
};
struct hkpWorldRayCastOutput : public hkpShapeRayCastOutput
{
	hkpWorldRayCastOutput() : m_rootCollidable(0) {}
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
class hkpCdPointCollector
{
public:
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
	void castRay(const hkpWorldRayCastInput& input, hkpWorldRayCastOutput& output) const;
	void castRay(const hkpWorldRayCastInput& input, hkpRayHitCollector& collector) const;
	void linearCast(const hkpCollidable* collA, const hkpLinearCastInput& input, hkpCdPointCollector& castCollector, hkpCdPointCollector* startCollector = 0) const;

	const hkVector4& getGravity() const { return m_gravity; }
	unsigned char m_padWorld[0x10]; /* +0x000..+0x00F */
	hkVector4 m_gravity; /* +0x010 */
	class hkpSimulationIsland* m_fixedIsland; /* +0x020 */
	hkpRigidBody* m_fixedRigidBody; /* +0x024 */
	hkpRigidBody* getFixedRigidBody() const { return m_fixedRigidBody; }
	unsigned char unk28[0xB8]; /* +0x028..+0x0DF */
	hkArray<hkpPhantom*> m_phantoms; /* +0x0E0 */
	const hkArray<hkpPhantom*>& getPhantoms() const { return m_phantoms; }
	unsigned char unkEC[0x1E4]; /* +0x0EC..+0x2CF */
	hkVector4 m_broadPhaseExtents[2]; /* +0x2D0 */
};
#endif
