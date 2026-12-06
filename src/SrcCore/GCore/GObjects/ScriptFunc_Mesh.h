#ifndef SCRIPTFUNC_MESH_H
#define SCRIPTFUNC_MESH_H

#include "../../GScriptCore/ScriptCharacter.h"

struct IInteractiveMesh;

namespace scripting
{
struct IMSChoice
{
	IInteractiveMesh* pIMS;
	bool bAutoStarting;
	bool bAlign;
	float HorizontalDist;
	float Angle;
	TScriptCharacter::ReplicatedControls Controls;
	int otherBoundIndex;
	bool bHasReq;
	bool bHasFailSequence;

	IMSChoice()
		: pIMS(0)
		, bAutoStarting(false)
		, bAlign(false)
		, HorizontalDist(0.0f)
		, Angle(0.0f)
		, otherBoundIndex(-1)
		, bHasReq(true)
		, bHasFailSequence(false)
	{}
};
}

#endif
