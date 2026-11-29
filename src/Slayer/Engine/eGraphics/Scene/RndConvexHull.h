#ifndef RNDCONVEXHULL_H
#define RNDCONVEXHULL_H

struct TRndPlaneCache
{
	unsigned int m_visibilityCache[16];
	TRndPlaneCache();
	unsigned char GetPlane(unsigned int camID);
	void SetPlane(unsigned int camID, unsigned char plane);
};

#endif
