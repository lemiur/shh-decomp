#ifndef TARGETHOMING_H
#define TARGETHOMING_H

struct THoming
{
	int idTarget;
	int boneIndex;
	float m_homeTime;
	short nDegsOffset;
	short nDegsPerSec;
	short distance;
	short nMoveSpeed;
	float xOffset;
	float zOffset;
	short priority;

	THoming()
	{
		idTarget = 0;
		boneIndex = -1;
		m_homeTime = 0.0f;
		nDegsOffset = 0;
		nDegsPerSec = 0;
		distance = -1;
		nMoveSpeed = 0;
		xOffset = 0.0f;
		zOffset = 0.0f;
		priority = 0;
	}
};

#endif
