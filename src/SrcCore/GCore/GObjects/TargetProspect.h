#ifndef TARGETPROSPECT_H
#define TARGETPROSPECT_H

#include "TargetFinder.h"

struct ICharacter;
struct TGTargetProspect;

struct TSortProspectsDefault
{
	TSortProspectsDefault(ICharacter* pMe) : pMe(pMe) {}
	float Score(TGTargetProspect& pTarg);
	bool operator()(TGTargetProspect& target1, TGTargetProspect& target2)
	{
		return target1.score < target2.score;
	}

	ICharacter* pMe;
};

struct TSortProspectsStalk
{
	TSortProspectsStalk(ICharacter* pMe) : pMe(pMe) {}
	float Score(TGTargetProspect& pTarg);
	bool operator()(TGTargetProspect& target1, TGTargetProspect& target2)
	{
		return target1.score < target2.score;
	}

	ICharacter* pMe;
};

#endif
