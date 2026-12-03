#ifndef GOPHYSICS_H
#define GOPHYSICS_H

#include "StdAssert.h"

struct TString;

namespace physics
{
namespace system {
	void Init();
	void UnInit();
	void StartSimulation();
}

namespace world {
	void PreCache(const TString& map);
	void Init(const TString& map);
}

namespace debug {
	bool DrawWorldCollision();
	void RenderScene(int eRenderFlags);
	void DumpObjectsToLog();
	bool SnapshotWorld();
}
}
template <class T>
struct TEntityNode
{
	TEntityNode() : m_data(0), m_next(0), m_prev(0) {}

	TEntityNode* GetNext() const { return m_next; }
	TEntityNode* GetPrev() const { return m_prev; }





	void SetEntityNodeData(T* pObject)
	{
		m_data = pObject;
	}

	T* GetEntityNodeData() const
	{
		return m_data;
	}

	bool IsInList() const { return m_prev != 0; }


	void RemoveFromList()
	{
		if (!IsInList())
		{
			return;
		}

		TEntityNode* previous = m_prev;
		TEntityNode* successor = m_next;
		if (successor)
		{
			successor->m_prev = previous;
		}
		previous->m_next = successor;
		m_prev = 0;
		m_next = 0;
	}










	void AddToList(TEntityNode* node)
	{
		ASSERT(node);
		if (node->IsInList())
		{
			node->RemoveFromList();
		}

		TEntityNode* next = m_next;
		if (next)
		{
			next->m_prev = node;
		}
		node->m_next = next;
		node->m_prev = this;
		m_next = node;
	}

private:
	T* m_data;
	TEntityNode* m_next;
	TEntityNode* m_prev;
};

struct IObject;
struct TVector;
struct TRotation;

namespace physics
{
struct TObjectParams;
struct TRigidBody;
struct TRigidBodyProps;
struct TShape;
struct TPhantom;
struct TPhantomProps;
struct TCharacterProxy;
struct TCharacterProxyProps;
struct TCollisionRep;

void InitPhysics(IObject* object, const TObjectParams& params);
void ReleasePhysics(IObject* object);

namespace collision {
	TRigidBody* CreateRigidBody(IObject* object, const TRigidBodyProps& props, const TShape& shape);
	TPhantom* CreatePhantom(IObject* object, const TPhantomProps& props, const TShape& shape);
	TCharacterProxy* CreateCharacterProxy(IObject* object, const TCharacterProxyProps& props);
	void DeletePhysicsEntity(TCollisionRep* rep);
}

namespace sim {
	void AllowInterEntityCollision(IObject* object, bool allow);
	void SetPostVelocityDelta(IObject* object, const TVector& linearDelta);
	void SetPostVelocityDelta(IObject* object, const TRotation& angularDelta);
}
}

#endif
