// include: c:\slayer\pc\srccore\ghavokphysics
#include "HavokPhantom.h"
#include <HavokPhysicsManager.h>
#include "IObject.h"
#include "StdDynArray.hpp"
#include "HavokCharacterProxyApi.h"
#include "HavokUtilities.h"
#include "../../Slayer/Tools/HavokTools/HavokFactory.h"
#include "HavokShapeClasses.h"
#include "StdOperatorNew.h"
#include "../GCore/GObjects/GOTypes.h"
#include "StdTimer.h"
namespace physics { TPhantomOverlapListener g_PhantomOverlapListener; } // GLOBAL: SHH 0x11df510c
inline void physics::TPhantomOverlapListener::collidableAddedCallback(const hkpCollidableAddedEvent& event) // FUNCTION: SHH 0x10f947a0
{
	TPhantom* pPhantom = reinterpret_cast<TPhantom*>(event.m_phantom->getUserData());
	TCollisionRep* pOtherRep = 0;
	IObject* pMe = pPhantom->GetOwner();
	IObject* pOther = 0;

	int collidableType = event.m_collidable->getType();
	const_cast<hkpCollidableAddedEvent&>(event).m_collidableAccept = HK_COLLIDABLE_REJECT;

	if (collidableType == hkpWorldObject::BROAD_PHASE_ENTITY)
	{
		hkpEntity* myEntity = reinterpret_cast<hkpEntity*>(event.m_collidable->getOwner());
		pOtherRep = reinterpret_cast<TCollisionRep*>(myEntity->getUserData());
	}
	else if (collidableType == hkpWorldObject::BROAD_PHASE_PHANTOM)
	{
		hkpPhantom* myPhantom = reinterpret_cast<hkpPhantom*>(event.m_collidable->getOwner());
		pOtherRep = reinterpret_cast<TCollisionRep*>(myPhantom->getUserData());
	}
	else
	{
		return;
	}

	const_cast<hkpCollidableAddedEvent&>(event).m_collidableAccept = HK_COLLIDABLE_ACCEPT;
	pPhantom->SetActive();
	hkDebugDisplay::getInstance().setGeometryColor(hkColor::rgbFromChars(0xff, 0, 0, 0xff), (hkUlong)event.m_collidable, 0);
}
// Counts one overlapping body less. A phantom without any is no longer updated in each step.
inline void physics::TPhantomOverlapListener::collidableRemovedCallback(const hkpCollidableRemovedEvent& event) // FUNCTION: SHH 0x10f948d0
{
	if (!event.m_collidableWasAdded)
		return;

	TPhantom* pPhantom = reinterpret_cast<TPhantom*>(event.m_phantom->getUserData());
	TCollisionRep* pOtherRep = 0;
	IObject* pMe = pPhantom->GetOwner();
	IObject* pOther = 0;

	int collidableType = event.m_collidable->getType();

	if (collidableType == hkpWorldObject::BROAD_PHASE_ENTITY)
	{
		hkpEntity* myEntity = reinterpret_cast<hkpEntity*>(event.m_collidable->getOwner());
		pOtherRep = reinterpret_cast<TCollisionRep*>(myEntity->getUserData());
	}
	else if (collidableType == hkpWorldObject::BROAD_PHASE_PHANTOM)
	{
		hkpPhantom* myPhantom = reinterpret_cast<hkpPhantom*>(event.m_collidable->getOwner());
		pOtherRep = reinterpret_cast<TCollisionRep*>(myPhantom->getUserData());
	}
	else
	{
		return;
	}

	pPhantom->SetPassive();
	hkDebugDisplay::getInstance().setGeometryColor(hkColor::rgbFromChars(0xff, 0xff, 0xff, 0xff), (hkUlong)event.m_collidable, 0);
}







// Creates a phantom at the owner's place, but does not add it to the world yet; Init() or Enable() does. It
// takes over the shape, and moves it by the offset in props if there is one. Spheres and capsules without an
// offset get Havok's simple phantom, everything else the caching one.
physics::TPhantom::TPhantom(IObject* owner, const TPhantomProps& props, hkpShape* shape) // FUNCTION: SHH 0x10f92450
	: TCollisionRep(owner), m_props(props), m_phantom(0), m_shape(shape), m_bActiveListCount(0)
{
	SetEntityNodeData(this);
	SetAllocationMark(10);
	Instance()->RegisterEntity(this);

	hkTransform transform;
	transform.setIdentity();
	if (owner)
	{
		transform = ToHavokTransform(owner->Mtx_GetWorld());
	}

	if (props.m_offset.IsNonZero())
	{
		if (physics::IsTypeOf(shape, hkpConvexShapeClass))
		{
			hkpConvexShape* convexShape = static_cast<hkpConvexShape*>(shape);
			hkVector4 translation = ToHavokVector(props.m_offset);
			shape = operator_new::Instantiate<hkpConvexTranslateShape>(convexShape, translation);
			convexShape->removeReference();
		}
		else
		{
			hkTransform tm;
			tm.setIdentity();
			tm.setTranslation(ToHavokVector(props.m_offset));
			hkpTransformShape* transformShape = operator_new::Instantiate<hkpTransformShape>(shape, tm);
			shape->removeReference();
			shape = transformShape;
		}
	}

	if (shape->getType() == HK_SHAPE_CAPSULE || shape->getType() == HK_SHAPE_SPHERE)
	{
		m_phantom = factory::InstantiateHavokClass<hkpSimpleShapePhantom>(shape, transform, m_props.m_myClass);
	}
	else
	{
		m_phantom = factory::InstantiateHavokClass<hkpCachingShapePhantom>(shape, transform, m_props.m_myClass);
	}

	while (shape->m_referenceCount > 1)
	{
		shape->removeReference();
	}

	m_phantom->setUserData(reinterpret_cast<unsigned long>(this));
	m_phantom->addPhantomOverlapListener(&g_PhantomOverlapListener);
	m_phantom->getCollidableRw()->setCollisionFilterInfo(m_props.m_myClass);
	ClearAllocationMark();
}










// Takes the phantom out of the world, which ends its touches, and releases it.
physics::TPhantom::~TPhantom() // FUNCTION: SHH 0x10f92970
{
	Disable();
	TPhysicsManager::Instance()->UnregisterEntity(this);
	m_phantom->removePhantomOverlapListener(&g_PhantomOverlapListener);
	m_phantom->removeReference();
	m_phantom = 0;
}
TMatrix4 physics::TPhantom::GetWorldTransform() const // FUNCTION: SHH 0x10f92a50
{
	return ToSlayerTransform(m_phantom->getTransform());
}
// Adds the phantom to the world if it is enabled.
void physics::TPhantom::Init() // FUNCTION: SHH 0x10f92a90
{
	if (IsEnabled())
		AddToWorld(m_phantom);
}
// Moves the phantom; without an offset it is not turned. Updates the touches if translation is true.
void physics::TPhantom::Teleport(const TMatrix4& transform, bool translation) // FUNCTION: SHH 0x10f92ad0
{
	if (IsOffset())
		m_phantom->setTransform(ToHavokTransform(transform));
	else
		m_phantom->setPosition(ToHavokVector(transform.rl), 0.0f);

	if (translation)
		UpdateTouchList();
}
// Moves and turns the phantom, and updates the touches if translation is true.
void physics::TPhantom::Teleport(const hkTransform& transform, bool translation) // FUNCTION: SHH 0x10f92bb0
{
	m_phantom->setTransform(transform);

	if (translation)
		UpdateTouchList();
}








// Moves the phantom to its owner, adds it to the world if it was disabled, and updates the touches.
void physics::TPhantom::Enable() // FUNCTION: SHH 0x10f92be0
{
	const TMatrix4& transform = m_owner->Mtx_GetWorld();

	if (IsOffset())
		m_phantom->setTransform(ToHavokTransform(transform));
	else
		m_phantom->setPosition(ToHavokVector(transform.rl), 0.0f);

	if (!m_enabled)
	{
		ASSERT(m_bActiveListCount == 0);
		m_enabled = true;
		AddToWorld(m_phantom);
	}


	UpdateTouchList();
}

// Takes the phantom out of the world and sends an untouch event for everything that it was touching.
void physics::TPhantom::Disable() // FUNCTION: SHH 0x10f92d20
{
	if (m_enabled)
	{
		RemoveFromWorld(m_phantom);

		for (int i = 0; i < m_touchList.Length(); ++i)
		{
			TCollisionRep* pOtherRep = TPhysicsManager::Instance()->GetInstance(m_touchList[i]);
			if (pOtherRep)
			{
				GenerateUnTouchEvent(this, pOtherRep);
				TPhantom* pPhantom = rtti_cast<TPhantom>(pOtherRep);
				if (pPhantom)
				{
					pPhantom->m_touchList.RemoveItem(GetID());
				}
			}
		}
		m_touchList.Clear();
		m_enabled = false;
		if (GetActiveListFlag())
		{
			TPhysicsManager::Instance()->MoveToPassiveList(this);
		}
		m_bActiveListCount = 0;
	}
}







// Updates the touches after a physics step, but only for a phantom that has an owner and something near it.
void physics::TPhantom::PostStep(float elapsed) // FUNCTION: SHH 0x10f92eb0
{
	if (m_owner && IsEnabled() && GetActiveListFlag())
	{
		UpdateTouchList();
	}
}
// Stores new settings. The collision class and offset of the Havok phantom itself don't change.
void physics::TPhantom::UpdateProps(const TPhantomProps& props) // FUNCTION: SHH 0x10f92f00
{
	m_props = props;
}




// Moves and turns the phantom without updating the touches.
void physics::TPhantom::SetWorldTransform(const TMatrix4& world) // FUNCTION: SHH 0x10f92f30
{
	m_phantom->setTransform(ToHavokTransform(world));
}
// Tells both objects that they touch, unless they already know it for this pair of bounds.
void physics::TPhantom::GenerateTouchEvent(TCollisionRep* rep, TCollisionRep* otherRep) // FUNCTION: SHH 0x10f92f70
{
	TTimerManager::PushTimer(__FILE__, __LINE__, "PostStep_Phantoms_GenTouchEvent");
	IObject* pMe = rep->GetOwner();
	IObject* pOther = otherRep->GetOwner();

	TEventParams_Touch event;
	event.m_pObject = pOther;
	event.m_rep = rep;
	event.m_otherRep = otherRep;
	event.m_handle = 0;
	event.m_subIndex = 0;
	event.m_otherHandle = 0;
	event.m_otherSubIndex = 0;

	TOverlapData OverlapData;
	OverlapData.myBoundIndex = rep->GetID();
	OverlapData.objectId = pOther->GetID();
	OverlapData.otherBoundIndex = otherRep->GetID();

	if (!pMe->m_dTouching.Contains(OverlapData))
	{
		pMe->m_dTouching.Add(OverlapData);
		pMe->Event_Touch(event);
	}

	event.m_pObject = pMe;
	event.m_rep = otherRep;
	event.m_otherRep = rep;

	OverlapData.myBoundIndex = otherRep->GetID();
	OverlapData.objectId = pMe->GetID();
	OverlapData.otherBoundIndex = rep->GetID();

	if (!pOther->m_dTouching.Contains(OverlapData))
	{
		pOther->m_dTouching.Add(OverlapData);
		pOther->Event_Touch(event);
	}
	TTimerManager::PopTimer(__FILE__, __LINE__);
}
// Tells both objects that this pair of bounds no longer touches, if they were told that it did.
void physics::TPhantom::GenerateUnTouchEvent(TCollisionRep* rep, TCollisionRep* otherRep) // FUNCTION: SHH 0x10f930e0
{
	TTimerManager::PushTimer(__FILE__, __LINE__, "PostStep_Phantoms_GenUntouch");
	IObject* pMe = rep->GetOwner();
	IObject* pOther = otherRep->GetOwner();

	TEventParams_UnTouch event;
	event.m_pObject = pOther;
	event.m_rep = rep;
	event.m_otherRep = otherRep;
	event.m_handle = 0;
	event.m_subIndex = 0;

	TOverlapData OverlapData;
	OverlapData.myBoundIndex = rep->GetID();
	OverlapData.objectId = pOther->GetID();
	OverlapData.otherBoundIndex = otherRep->GetID();

	for (int i = pMe->m_dTouching.Length() - 1; i >= 0; --i)
	{
		TOverlapData& curData = pMe->m_dTouching.At(i);
		if (curData.myBoundIndex == OverlapData.myBoundIndex &&
			curData.otherBoundIndex == OverlapData.otherBoundIndex &&
			curData.objectId == OverlapData.objectId)
		{
			pMe->m_dTouching.Remove(i);
			pMe->Event_UnTouch(event);
		}
	}

	event.m_pObject = pMe;
	event.m_rep = otherRep;
	event.m_otherRep = rep;

	OverlapData.myBoundIndex = otherRep->GetID();
	OverlapData.objectId = pMe->GetID();
	OverlapData.otherBoundIndex = rep->GetID();

	for (int i = pOther->m_dTouching.Length() - 1; i >= 0; --i)
	{
		TOverlapData& curData = pOther->m_dTouching.At(i);
		if (curData.myBoundIndex == OverlapData.myBoundIndex &&
			curData.otherBoundIndex == OverlapData.otherBoundIndex &&
			curData.objectId == OverlapData.objectId)
		{
			pOther->m_dTouching.Remove(i);
			pOther->Event_UnTouch(event);
		}
	}





	TTimerManager::PopTimer(__FILE__, __LINE__);
}

// Compares what the phantom overlaps with the last check, and sends touch and untouch events for the changes.
// Bounds of the same owner or without an owner don't count. Does nothing if the settings ask for no touch
// events.
void physics::TPhantom::UpdateTouchList() // FUNCTION: SHH 0x10f932b0
{
	if (!m_props.m_generateTouchEvents)
		return;
	if (!m_phantom->getWorld())
		return;

	TTimerManager::PushTimer(__FILE__, __LINE__, "TPhantom_UpdateTouchList_GetPenetrations");
	hkpAllCdBodyPairCollector collector;
	m_phantom->getPenetrations(collector);
	const hkArray<hkpRootCdBodyPair>& hits = collector.getHits();
	static TArray<TCollisionRep*> currentTouches;
	currentTouches.Clear();

	TTimerManager::PopTimer(__FILE__, __LINE__);

	TTimerManager::PushTimer(__FILE__, __LINE__, "TPhantom_UpdateTouchList");
	for (int i = 0; i < hits.getSize(); ++i)
	{
		const hkpRootCdBodyPair& hit = hits[i];
		TCollisionRep* otherRep = GetRep(hit.m_rootCollidableB);
		IObject* owner = GetOwner();
		IObject* otherOwner = otherRep->GetOwner();
		if (owner == otherOwner || !owner || !otherOwner)
			continue;

		currentTouches.Add(otherRep);
		if (!m_touchList.Contains(otherRep->GetID()))
		{
			m_touchList.Add(otherRep->GetID());
			TPhantom* p = rtti_cast<TPhantom>(otherRep);
			if (p && !p->m_touchList.Contains(GetID()))
			{
				p->m_touchList.Add(GetID());
			}
			GenerateTouchEvent(this, otherRep);
		}
	}

	for (int i = m_touchList.Length() - 1; i >= 0; --i)
	{
		TCollisionRep* otherRep = TPhysicsManager::Instance()->GetInstance(m_touchList[i]);
		if (!otherRep)
		{
			m_touchList.Remove(i);
			continue;
		}
		if (!currentTouches.Contains(otherRep))
		{
			GenerateUnTouchEvent(this, otherRep);
			m_touchList.Remove(i);
			TPhantom* p = rtti_cast<TPhantom>(otherRep);
			if (p)
			{
				p->m_touchList.RemoveItem(GetID());
			}
		}
	}













	TTimerManager::PopTimer(__FILE__, __LINE__);
}











// Counts one overlapping body less. After the last one has gone, updates the touches one final time and stops
// the updates in each step.
void physics::TPhantom::SetPassive() // FUNCTION: SHH 0x10f937c0
{
	if (m_bActiveListCount)
	{
		--m_bActiveListCount;
		if (m_bActiveListCount == 0)
		{
			UpdateTouchList();
			TPhysicsManager::Instance()->MoveToPassiveList(this);
		}
	}
}

// Counts one more overlapping body. From the first one on, the phantom is updated after each step.
void physics::TPhantom::SetActive() // FUNCTION: SHH 0x10f93840
{
	++m_bActiveListCount;
	if (m_bActiveListCount == 1)
	{
		TPhysicsManager::Instance()->MoveToActiveList(this);
	}
}



// Compiler-generated in this object:
// FUNCTION: SHH 0x10f93f00 ??_GTPhantom@physics@@UAEPAXI@Z
// FUNCTION: SHH 0x10f93f40 ??_GhkpCdBodyPairCollector@@UAEPAXI@Z
// FUNCTION: SHH 0x10f94060 ??_GhkpAllCdBodyPairCollector@@UAEPAXI@Z
// FUNCTION: SHH 0x10f94760 ??_EhkpPhantomOverlapListener@@UAEPAXI@Z
// FUNCTION: SHH 0x10f94a10 ??_GTPhantomOverlapListener@physics@@UAEPAXI@Z


struct TOverlapData;
namespace physics { struct TCollisionRep; }

// FUNCTION: SHH 0x10f941a0 ?Remove@?$TArray@UTOverlapData@@@@QAE_NH@Z
// FUNCTION: SHH 0x10f94610 ?Clear@?$TArray@PAUTCollisionRep@physics@@@@QAEXXZ
// FUNCTION: SHH 0x10f94690 ?Contains@?$TArray@PAUTCollisionRep@physics@@@@QBE_NABQAUTCollisionRep@physics@@@Z






// FUNCTION: SHH 0x10f94210 ?Contains@?$TArray@UTOverlapData@@@@QBE_NABUTOverlapData@@@Z

// FUNCTION: SHH 0x10f93dc0 ?GetTypeInfo@TPhantom@physics@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10f93df0 ?IsTypeOf@TPhantom@physics@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10f93e70 ?GetParentTypeInfo@TPhantom@physics@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10f93ea0 ?GetTypeName@TPhantom@physics@@UAEPBDXZ
// FUNCTION: SHH 0x10f93ec0 ?GetPhysClass@TPhantom@physics@@UBEIXZ
// FUNCTION: SHH 0x10f93ee0 ?GetUserData@TPhantom@physics@@UBEPAXXZ
// FUNCTION: SHH 0x10f93fa0 ??1hkpCdBodyPairCollector@@UAE@XZ
// FUNCTION: SHH 0x10f93fc0 ??0hkpAllCdBodyPairCollector@@QAE@XZ
// FUNCTION: SHH 0x10f94120 ??1hkpAllCdBodyPairCollector@@UAE@XZ
// FUNCTION: SHH 0x10f942c0 ??$Instantiate@VhkpConvexTranslateShape@@PAVhkpConvexShape@@VhkVector4@@@operator_new@@YAPAVhkpConvexTranslateShape@@AAPAVhkpConvexShape@@AAVhkVector4@@@Z
// FUNCTION: SHH 0x10f94380 ??3hkpConvexTranslateShape@@SAXPAX@Z
// FUNCTION: SHH 0x10f943d0 ??$Instantiate@VhkpTransformShape@@PAVhkpShape@@VhkTransform@@@operator_new@@YAPAVhkpTransformShape@@AAPAVhkpShape@@AAVhkTransform@@@Z
// FUNCTION: SHH 0x10f94490 ??$InstantiateHavokClass@VhkpSimpleShapePhantom@@PAVhkpShape@@VhkTransform@@W4PHYSICS_CLASS@@@factory@physics@@YAPAVhkpSimpleShapePhantom@@AAPAVhkpShape@@AAVhkTransform@@AAW4PHYSICS_CLASS@@@Z
// FUNCTION: SHH 0x10f94550 ??$InstantiateHavokClass@VhkpCachingShapePhantom@@PAVhkpShape@@VhkTransform@@W4PHYSICS_CLASS@@@factory@physics@@YAPAVhkpCachingShapePhantom@@AAPAVhkpShape@@AAVhkTransform@@AAW4PHYSICS_CLASS@@@Z
// FUNCTION: SHH 0x10f946f0 ?releaseMemory@?$hkArray@UhkpRootCdBodyPair@@@@IAEXXZ
