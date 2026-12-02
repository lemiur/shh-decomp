#ifndef STDANIMATIONTYPES_H
#define STDANIMATIONTYPES_H

#include "StdString.h"

struct TCApplyBoneAnim
{
	short anim;
	short dstTick;
	float tweenTicks;
	float tweenOutTicks;
	float tweenWeight;
	float speed;
	bool loop;
	TString m_animName;

	TCApplyBoneAnim()
	{
		anim = 0;
		dstTick = 0;
		tweenTicks = 0.0f;
		tweenOutTicks = 0.0f;
		speed = 1.0f;
		loop = false;
	}
};

#endif
