#include "QuadTreeQueryFilter.h"
#include "TContainerQuadTree.h"
#include <exception>



















// Keeps a copy of the sphere, for a search that finds the nodes which it touches.
SphereIntersectingBoundingSphere_Handler::SphereIntersectingBoundingSphere_Handler(const TBoundSphere& inpSphere) // FUNCTION: SHH 0x1009e490
{

	m_testSphere.m_center = inpSphere.m_center;
	m_testSphere.m_radius = inpSphere.m_radius;
}



// Nothing to release beyond the members.
SphereIntersectingBoundingSphere_Handler::~SphereIntersectingBoundingSphere_Handler() // FUNCTION: SHH 0x1009e530
{
}





// Accepts a node if its bounding sphere overlaps the search sphere, and has its children tested as well.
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



// Keeps a copy of the circle, for a search that ignores height.
CircleIntersectingBoundingSphere_Handler::CircleIntersectingBoundingSphere_Handler(const TBoundSphere& inpCircle) // FUNCTION: SHH 0x1009e690
{
	m_testCircle = inpCircle;
}



// Nothing to release beyond the members.
CircleIntersectingBoundingSphere_Handler::~CircleIntersectingBoundingSphere_Handler() // FUNCTION: SHH 0x1009e740
{
}






// Accepts a node if its bounding circle overlaps the search circle on the ground plane (x and z), and has its
// children tested as well.
QuadTreeQueryFilter::FilterResult CircleIntersectingBoundingSphere_Handler::FilterNode(const TContainerQuadTree* inpNode) const // FUNCTION: SHH 0x1009e760
{
	if (!inpNode) return REJECT_NODE;
	const TBoundSphere* pCircle = inpNode->GetBoundingCircle();


	float xDiff = pCircle->m_center.x - m_testCircle.m_center.x;
	float zDiff = pCircle->m_center.z - m_testCircle.m_center.z;



	float distanceSquared = xDiff * xDiff + zDiff * zDiff;


	float radius = pCircle->m_radius + m_testCircle.m_radius;
	radius *= radius;
	return distanceSquared < radius ? ACCEPT_NODE_TEST_CHILDREN : REJECT_NODE;


}




// Keeps the point, for a search that finds the nodes which contain it.
PointInsideBoundingSphere_Handler::PointInsideBoundingSphere_Handler(const TVector& point) // FUNCTION: SHH 0x1009e850
	: m_point(point)
{
}



// Nothing to release beyond the members.
PointInsideBoundingSphere_Handler::~PointInsideBoundingSphere_Handler() // FUNCTION: SHH 0x1009e8a0
{
}




// Accepts a node if the point lies inside its bounding sphere, and has its children tested as well.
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
