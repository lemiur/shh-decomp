#ifndef HAVOKPHANTOM_H
#define HAVOKPHANTOM_H

#include "../GCore/GObjects/GPhysicsData.h"
#include "../GCore/GOPhysics.h"
#include "StdDynArray.h"

class hkpShape;
class hkpShapePhantom;
class hkTransform;
struct TMatrix4;

namespace physics
{
struct TPhantom : public TCollisionRep, public TEntityNode<TPhantom>
{
	RTTI_DECLARE_NO_ID(TPhantom, TCollisionRep)
	TPhantom(IObject* owner, const TPhantomProps& props, hkpShape* shape); // havokphantom.cpp:95
	virtual ~TPhantom(); // override, havokphantom.cpp:156
	void Init(); // havokphantom.cpp:170
	void Teleport(const TMatrix4& transform, bool translation); // havokphantom.cpp:176
	void Teleport(const hkTransform& transform, bool translation); // havokphantom.cpp:187
	virtual void Enable(); // override, havokphantom.cpp:195
	virtual void Disable(); // override, havokphantom.cpp:216
	void PostStep(float elapsed); // havokphantom.cpp:252
	void UpdateProps(const TPhantomProps& props); // havokphantom.cpp:260
	void SetWorldTransform(const TMatrix4& world); // havokphantom.cpp:269
	void UpdateTouchList(); // havokphantom.cpp:387
	void SetPassive(); // havokphantom.cpp:464
	void SetActive(); // havokphantom.cpp:478
	bool IsOffset() const; // havokphantom.h:29
	const TPhantomProps& GetProps() const { return m_props; } // havokphantom.h:31
	virtual unsigned int GetPhysClass() const { return m_props.m_myClass; } // override, havokphantom.h:32
	virtual void* GetUserData() const { return m_props.m_userData; } // override, havokphantom.h:33
	hkpShape* GetShape() const { return m_shape; } // havokphantom.h:35
	hkpShapePhantom* GetPhantom() const { return m_phantom; } // havokphantom.h:36
	bool GetActiveListFlag() const { return m_bActiveListCount > 0; } // havokphantom.h:38
	TMatrix4 GetWorldTransform() const; // havokphantom.cpp:165
private:
	static void GenerateTouchEvent(TCollisionRep* rep, TCollisionRep* otherRep); // havokphantom.cpp:274
	static void GenerateUnTouchEvent(TCollisionRep* rep, TCollisionRep* otherRep); // havokphantom.cpp:316
	TPhantomProps m_props;
	TArray<int> m_touchList;
	hkpShapePhantom* m_phantom;
	hkpShape* m_shape;
	int m_bActiveListCount;
};

inline bool TPhantom::IsOffset() const
{
	const TVector& offset = m_props.m_offset;
	return offset.x != 0.0 || offset.y != 0.0 || offset.z != 0.0;
}
}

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

namespace physics
{
struct TPhantomOverlapListener : public hkpPhantomOverlapListener
{
	virtual void collidableAddedCallback(const hkpCollidableAddedEvent& event);
	virtual void collidableRemovedCallback(const hkpCollidableRemovedEvent& event);
};

extern TPhantomOverlapListener g_PhantomOverlapListener;
}

#endif
