#include "ScriptFX.h"
#include "GO.h"
#include "StdAssert.h"
#include "StdMathMatrix.h"
#include "ReactionSystem.h"
static int s_lastError = -1;
static const char* s_errorMessages[] = { "Couldn't find effect name" };
#include "GAttackCollision.h"
#include "ICharacter.h"
#include "ICharacterCapsules.h"
#include "IFXHandleManager.h"
#include "IFXGroup.h"
#include "../../GMesh/GMAnimMeshAHO.h"
#include "../../../Slayer/StdGlobal/StdGlobalParticleEvents.h"























void TScriptFX::GetReactionMatrix(TMatrix4& wmOut, const TScriptFX::TCollisionInfo& info) // STUB: SHH 0x105d00c0 // The zero-test branches and vector return temporaries differ from retail.
{
	if (!info.collisionNormal.IsZero())
	{
		wmOut.ry = info.collisionNormal;
		do { const TVector& randomNormal = TGO::RandNormal(); const TVector cross = wmOut.ry % randomNormal; wmOut.rz = cross; } while (wmOut.rz.IsZero());
		wmOut.rz.Normalize();
		const TVector right = wmOut.rz % wmOut.ry; wmOut.rx = right;
	}

	wmOut.rl = info.contactPoint;
	ASSERTMSG((wmOut.rl).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", wmOut.rl.x, wmOut.rl.y, wmOut.rl.z, __LINE__, __FILE__));
}





bool TScriptFX::SpawnParticleFX(const TReactionExt& data, const TAttackCollisionBoneData* pBoneData, const TScriptFX::TCollisionInfo& info) // FUNCTION: SHH 0x105d0350
{
	s_lastError = 0;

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

bool TScriptFX::GetErrorMessage(TString& dst) // FUNCTION: SHH 0x105d06d0
{
	if (s_lastError == -1)
		return false;

	dst = s_errorMessages[s_lastError];
	return true;
}
