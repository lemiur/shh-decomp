// include: c:\slayer\pc\srccore\ghavokphysics
#include "HavokPhantom.h"
#include <HavokPhysicsManager.h>
#include "IObject.h"
#include "StdDynArray.hpp"
#include "HavokCharacterProxyApi.h"
#include "HavokUtilities.h"








// STUB: SHH 0x10f947a0 // void physics::TPhantomOverlapListener::collidableAddedCallback(const hkpCollidableAddedEvent& event). Body reconstruction is open.

































// STUB: SHH 0x10f948d0 // void physics::TPhantomOverlapListener::collidableRemovedCallback(const hkpCollidableRemovedEvent& event). Body reconstruction is open.











































// STUB: SHH 0x10f92450 // physics::TPhantom::TPhantom(IObject* owner, const physics::TPhantomProps& props, hkpShape* shape). Body reconstruction is open.




























































// STUB: SHH 0x10f92970 // physics::TPhantom::~TPhantom(). Body reconstruction is open.








// STUB: SHH 0x10f92a50 // TMatrix4 physics::TPhantom::GetWorldTransform() const. Body reconstruction is open.




void physics::TPhantom::Init() // FUNCTION: SHH 0x10f92a90
{
	if (IsEnabled())
		AddToWorld(m_phantom);
}

void physics::TPhantom::Teleport(const TMatrix4& transform, bool translation) // FUNCTION: SHH 0x10f92ad0
{
	if (IsOffset())
		m_phantom->setTransform(ToHavokTransform(transform));
	else
		m_phantom->setPosition(ToHavokVector(transform.rl), 0.0f);

	if (translation)
		UpdateTouchList();
}

void physics::TPhantom::Teleport(const hkTransform& transform, bool translation) // FUNCTION: SHH 0x10f92bb0
{
	m_phantom->setTransform(transform);

	if (translation)
		UpdateTouchList();
}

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


// STUB: SHH 0x10f92d20 // void physics::TPhantom::Disable(). Body reconstruction is open.



































void physics::TPhantom::PostStep(float elapsed) // FUNCTION: SHH 0x10f92eb0
{
	if (m_owner && IsEnabled() && GetActiveListFlag())
	{
		UpdateTouchList();
	}
}

void physics::TPhantom::UpdateProps(const TPhantomProps& props) // FUNCTION: SHH 0x10f92f00
{
	m_props = props;
}





void physics::TPhantom::SetWorldTransform(const TMatrix4& world) // FUNCTION: SHH 0x10f92f30
{
	m_phantom->setTransform(ToHavokTransform(world));
}

// STUB: SHH 0x10f92f70 // void physics::TPhantom::GenerateTouchEvent(physics::TCollisionRep* rep, physics::TCollisionRep* otherRep). Body reconstruction is open.









































// STUB: SHH 0x10f930e0 // void physics::TPhantom::GenerateUnTouchEvent(physics::TCollisionRep* rep, physics::TCollisionRep* otherRep). Body reconstruction is open.






































































// STUB: SHH 0x10f932b0 // void physics::TPhantom::UpdateTouchList(). Body reconstruction is open.












































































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


void physics::TPhantom::SetActive() // FUNCTION: SHH 0x10f93840
{
	++m_bActiveListCount;
	if (m_bActiveListCount == 1)
	{
		TPhysicsManager::Instance()->MoveToActiveList(this);
	}
}



// Compiler-generated in this object:
// STUB: SHH 0x10f93f00 ??_GTPhantom@physics@@UAEPAXI@Z
// STUB: SHH 0x10f93f40 ??_EhkpCdBodyPairCollector@@UAEPAXI@Z
// STUB: SHH 0x10f94060 ??_GhkpAllCdBodyPairCollector@@UAEPAXI@Z
// STUB: SHH 0x10f94760 ??_EhkpPhantomOverlapListener@@UAEPAXI@Z
// STUB: SHH 0x10f94a10 ??_GTPhantomOverlapListener@physics@@UAEPAXI@Z


struct TOverlapData;
namespace physics { struct TCollisionRep; }

// FUNCTION: SHH 0x10f941a0 ?Remove@?$TArray@UTOverlapData@@@@QAE_NH@Z
// FUNCTION: SHH 0x10f94610 ?Clear@?$TArray@PAUTCollisionRep@physics@@@@QAEXXZ
// FUNCTION: SHH 0x10f94690 ?Contains@?$TArray@PAUTCollisionRep@physics@@@@QBE_NABQAUTCollisionRep@physics@@@Z

template bool TArray<TOverlapData>::Remove(int);
template void TArray<physics::TCollisionRep*>::Clear();
template bool TArray<physics::TCollisionRep*>::Contains(physics::TCollisionRep* const&)const ;


// STUB: SHH 0x10f94210 ?Contains@?$TArray@UTOverlapData@@@@QBE_NABUTOverlapData@@@Z
template bool TArray<TOverlapData>::Contains(TOverlapData const&)const ;
// STUB: SHH 0x10f93dc0 ?GetTypeInfo@TPhantom@physics@@UBE?AUTTypeInfoPrim@@XZ // Emits with the TPhantom vtable when its constructor or destructor is complete.
// STUB: SHH 0x10f93df0 ?IsTypeOf@TPhantom@physics@@UBE_NUTTypeInfoPrim@@@Z // Emits with the TPhantom vtable when its constructor or destructor is complete.
// STUB: SHH 0x10f93e70 ?GetParentTypeInfo@TPhantom@physics@@UBE?AUTTypeInfoPrim@@XZ // Emits with the TPhantom vtable when its constructor or destructor is complete.
// STUB: SHH 0x10f93ea0 ?GetTypeName@TPhantom@physics@@UAEPBDXZ // Emits with the TPhantom vtable when its constructor or destructor is complete.
// STUB: SHH 0x10f93ec0 ?GetPhysClass@TPhantom@physics@@UBEIXZ // Emits with the TPhantom vtable when its constructor or destructor is complete.
// STUB: SHH 0x10f93ee0 ?GetUserData@TPhantom@physics@@UBEPAXXZ // Emits with the TPhantom vtable when its constructor or destructor is complete.
// STUB: SHH 0x10f93fa0 ??1hkpCdBodyPairCollector@@UAE@XZ // Requires the Havok collector or inline array declaration and its original emitting caller.
// STUB: SHH 0x10f93fc0 ??0hkpAllCdBodyPairCollector@@QAE@XZ // Requires the Havok collector or inline array declaration and its original emitting caller.
// STUB: SHH 0x10f94120 ??1hkpAllCdBodyPairCollector@@UAE@XZ // Requires the Havok collector or inline array declaration and its original emitting caller.
// STUB: SHH 0x10f942c0 ??$Instantiate@VhkpConvexTranslateShape@@PAVhkpConvexShape@@VhkVector4@@@operator_new@@YAPAVhkpConvexTranslateShape@@AAPAVhkpConvexShape@@AAVhkVector4@@@Z // The phantom operation still needs reconstruction against the Havok shape, overlap, and reference-count interfaces.
// STUB: SHH 0x10f94380 ??3hkpConvexTranslateShape@@SAXPAX@Z // The phantom operation still needs reconstruction against the Havok shape, overlap, and reference-count interfaces.
// STUB: SHH 0x10f943d0 ??$Instantiate@VhkpTransformShape@@PAVhkpShape@@VhkTransform@@@operator_new@@YAPAVhkpTransformShape@@AAPAVhkpShape@@AAVhkTransform@@@Z // Requires the original PC Havok vector and matrix helper bodies.
// STUB: SHH 0x10f94490 ??$InstantiateHavokClass@VhkpSimpleShapePhantom@@PAVhkpShape@@VhkTransform@@W4PHYSICS_CLASS@@@factory@physics@@YAPAVhkpSimpleShapePhantom@@AAPAVhkpShape@@AAVhkTransform@@AAW4PHYSICS_CLASS@@@Z // Requires the original PC Havok vector and matrix helper bodies.
// STUB: SHH 0x10f94550 ??$InstantiateHavokClass@VhkpCachingShapePhantom@@PAVhkpShape@@VhkTransform@@W4PHYSICS_CLASS@@@factory@physics@@YAPAVhkpCachingShapePhantom@@AAPAVhkpShape@@AAVhkTransform@@AAW4PHYSICS_CLASS@@@Z // Requires the original PC Havok vector and matrix helper bodies.
// STUB: SHH 0x10f946f0 ?releaseMemory@?$hkArray@UhkpRootCdBodyPair@@@@IAEXXZ // Requires the Havok collector or inline array declaration and its original emitting caller.
