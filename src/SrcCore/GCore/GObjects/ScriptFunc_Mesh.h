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

	IMSChoice();
};
}

#endif
