#ifndef SCRIPTFX_H
#define SCRIPTFX_H

#include "StdMathVector.h"

struct TReactionExt;
struct TAttackCollisionBoneData;
struct TString;
struct TMatrix4;

struct TScriptFX
{
	struct TCollisionInfo
	{
		bool dataValid;
		TVector contactPoint;
		TVector collisionNormal;
	};

	static bool SpawnParticleFX(const TReactionExt& data, const TAttackCollisionBoneData* pBoneData, const TCollisionInfo& info);
	static bool GetErrorMessage(TString& dst);
	static void GetReactionMatrix(TMatrix4& wmOut, const TCollisionInfo& info);
};

#endif
