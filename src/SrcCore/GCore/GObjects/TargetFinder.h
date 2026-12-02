#ifndef TARGETFINDER_H
#define TARGETFINDER_H

struct TGTargetProspect
{
	int id;
	unsigned int type;
	short angle;
	float xzDistSq;
	float y;
	float score;
};

#endif
