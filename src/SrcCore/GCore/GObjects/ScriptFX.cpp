#include "RenderAPI.h"
#include "XMLHeader.h"
#include "ScriptFX.h"
#include "GO.h"
#include "StdAssert.h"
#include "StdMathMatrix.h"
#include "ReactionSystem.h"
#include "GAttackCollision.h"
#include "ICharacter.h"
#include "ICharacterCapsules.h"
#include "IFXHandleManager.h"
#include "IFXGroup.h"
#include "../../GMesh/GMAnimMeshAHO.h"
#include "../../../Slayer/StdGlobal/StdGlobalParticleEvents.h"
static int errorIndex = -1;
static const char* pError[2] = { "Couldn't find effect name", 0 };



















// Builds a matrix at the contact point with the Y axis along the surface normal and a random turn around it.
// Without a normal, only the position is set.
void TScriptFX::GetReactionMatrix(TMatrix4& wmOut, const TScriptFX::TCollisionInfo& info) // FUNCTION: SHH 0x105d00c0
{
	if (info.collisionNormal.IsNonZero())
	{
		wmOut.ry = info.collisionNormal;
		while ((wmOut.rz = Cross(wmOut.ry, TGO::RandNormal())).IsZero());
		wmOut.rz.Normalize();
		wmOut.rx = Cross(wmOut.rz, wmOut.ry);
	}

	wmOut.rl = info.contactPoint;
	ASSERTMSG((wmOut.rl).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", wmOut.rl.x, wmOut.rl.y, wmOut.rl.z, __LINE__, __FILE__));
}


// Spawns the reaction's particle effect and attaches it to the defender's bone that was hit; the contact point
// is not used to place it. Returns true if there is nothing to spawn (no effect, or "NULL"). Returns false if
// the effect cannot be created, or if the defender's skeleton or the bone data is missing.
bool TScriptFX::SpawnParticleFX(const TReactionExt& data, const TAttackCollisionBoneData* pBoneData, const TScriptFX::TCollisionInfo& info) // FUNCTION: SHH 0x105d0350
{
	errorIndex = 0;

	if (data.effect.IsEmpty())
		return true;

	if (!data.pDefender || !data.pDefender->m_pMesh || !data.pDefender->m_pMesh->GetSkelInst() || !pBoneData || !pBoneData->m_pDefenderCapsule)
		return false;

	bool bRet = false;

	TMatrix4 wm(true);

	GetReactionMatrix(wm, info);


	TIDString boneName = TAnimationAPI::Skel_GetBoneName(data.pDefender->m_pMesh->GetSkelInst(), pBoneData->m_pDefenderCapsule->boneIndex);

	if (data.effect != TIDStringLiteral("NULL"))
	{
		TFXHandle* pHandle = IFXHandleManager::SpawnTransientEffect(data.effect);
		if (pHandle)
		{
			short boneIdx = (short)TAnimationAPI::Skel_GetBoneIndex(data.pDefender->m_pMesh->GetSkelInst(), boneName);
			pHandle->GetFXGroup()->Attach_Bone(data.pDefender->GetID(), boneIdx, true);
			pHandle->ProcEvent(TFXEvent(PEM_RESET));
			pHandle->ProcEvent(TFXEvent(PEM_TRIGGER));
			bRet = true;
		}
	}
	else
	{
		bRet = true;
	}







	return bRet;
}
// Gives "Couldn't find effect name" after any SpawnParticleFX call, even one that worked; false before that.
bool TScriptFX::GetErrorMessage(TString& dst) // FUNCTION: SHH 0x105d06d0
{
	if (errorIndex == -1)
		return false;

	dst = pError[errorIndex];
	return true;
}
