#include "ScriptFX.h"
#include "GO.h"
#include "StdAssert.h"
#include "StdMathMatrix.h"

static int s_lastError = -1;
static const char* s_errorMessages[] = { "Couldn't find effect name" };






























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





// bool TScriptFX::SpawnParticleFX(const TReactionExt& data, const TAttackCollisionBoneData* pBoneData, const TScriptFX::TCollisionInfo& info) // STUB: SHH 0x105d0350 // Needs the owning type declarations and the retail body.
// {









































// }

bool TScriptFX::GetErrorMessage(TString& dst) // FUNCTION: SHH 0x105d06d0
{
	if (s_lastError == -1)
		return false;

	dst = s_errorMessages[s_lastError];
	return true;
}
