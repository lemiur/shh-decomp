#include "QuadTreeQueryFilter.h"
#include "TContainerQuadTree.h"





















SphereIntersectingBoundingSphere_Handler::SphereIntersectingBoundingSphere_Handler(const TBoundSphere& inpSphere) // FUNCTION: SHH 0x1009e490
{

	m_testSphere.m_center = inpSphere.m_center;
	m_testSphere.m_radius = inpSphere.m_radius;
}




SphereIntersectingBoundingSphere_Handler::~SphereIntersectingBoundingSphere_Handler() // FUNCTION: SHH 0x1009e530
{
}






QuadTreeQueryFilter::FilterResult SphereIntersectingBoundingSphere_Handler::FilterNode(const TContainerQuadTree* inpNode) const // FUNCTION: SHH 0x1009e550
{
	if (!inpNode) return REJECT_NODE;
	const TBoundSphere* pSphere = inpNode->GetBoundingSphere();




	TVector delta(pSphere->m_center - m_testSphere.m_center);
	float distanceSquared = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;


	float radius = pSphere->m_radius + m_testSphere.m_radius;
	radius *= radius;
	return distanceSquared < radius ? ACCEPT_NODE_TEST_CHILDREN : REJECT_NODE;
}




CircleIntersectingBoundingSphere_Handler::CircleIntersectingBoundingSphere_Handler(const TBoundSphere& inpCircle) // FUNCTION: SHH 0x1009e690
{
	m_testCircle = inpCircle;
}




CircleIntersectingBoundingSphere_Handler::~CircleIntersectingBoundingSphere_Handler() // FUNCTION: SHH 0x1009e740
{
}








QuadTreeQueryFilter::FilterResult CircleIntersectingBoundingSphere_Handler::FilterNode(const TContainerQuadTree* inpNode) const // STUB: SHH 0x1009e760 // The circle pointer and X delta occupy different stack slots.
{
	if (!inpNode) return REJECT_NODE;
	const TBoundSphere* pNodeCircle = inpNode->GetBoundingCircle();


	float fX = pNodeCircle->m_center.x - m_testCircle.m_center.x;
	float fDeltaZ = pNodeCircle->m_center.z - m_testCircle.m_center.z;



	float squaredDistance = fX * fX + fDeltaZ * fDeltaZ;


	float combinedRadius = pNodeCircle->m_radius + m_testCircle.m_radius;
	combinedRadius *= combinedRadius;
	return squaredDistance < combinedRadius ? ACCEPT_NODE_TEST_CHILDREN : REJECT_NODE;


}





PointInsideBoundingSphere_Handler::PointInsideBoundingSphere_Handler(const TVector& point) // FUNCTION: SHH 0x1009e850
	: m_point(point)
{
}




PointInsideBoundingSphere_Handler::~PointInsideBoundingSphere_Handler() // FUNCTION: SHH 0x1009e8a0
{
}





QuadTreeQueryFilter::FilterResult PointInsideBoundingSphere_Handler::FilterNode(const TContainerQuadTree* inpNode) const // FUNCTION: SHH 0x1009e8c0
{
	if (!inpNode) return REJECT_NODE;
	const TBoundSphere* pSphere = inpNode->GetBoundingSphere();



	TVector delta(pSphere->m_center - TVectorP(m_point));
	float distanceSquared = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;


	return distanceSquared < pSphere->m_radius * pSphere->m_radius ? ACCEPT_NODE_TEST_CHILDREN : REJECT_NODE;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1009eb70 ??_GQuadTreeQueryFilter@@UAEPAXI@Z
// FUNCTION: SHH 0x1009ebb0 ??_ESphereIntersectingBoundingSphere_Handler@@UAEPAXI@Z
// FUNCTION: SHH 0x1009ebf0 ??_ECircleIntersectingBoundingSphere_Handler@@UAEPAXI@Z
// FUNCTION: SHH 0x1009ec30 ??_EPointInsideBoundingSphere_Handler@@UAEPAXI@Z
