#include "XMLHeader.h"
#include "TargetProspect.h"
#include "ICharacter.h"
#include "IPickup.h"
#include "GameCharState.h"
#include "ScriptCharacter.h"
#include "../../GScriptCore/Scripting.h"
#include "../../../Slayer/Standard/StdMathTrig.h"
#include <float.h>
#ifdef GetObject
#undef GetObject
#endif

// FUNCTION: SHH 0x106ef220 ?MAbs@@YAFF@Z
// Rates a target; lower is better. Prefers near, standing enemies and those the player's stick points at.
float TSortProspectsDefault::Score(TGTargetProspect& pTarg) // FUNCTION: SHH 0x106ee360
{
	IObject* pObj = TGO::GetObject(pTarg.id, false);
	float distScore = FLT_MAX;
	float angleScore = 0.0f;
	float stateScore = 0.0f;

	if (pObj)
	{
		distScore = pTarg.xzDistSq;
		float maxDist = 300.0f;
		if (pTarg.xzDistSq > maxDist * maxDist)
		{
			distScore *= 2.0;
		}

		if (pTarg.type == GTARGETTYPE_CHARACTER)
		{
			ICharacter* pChar = static_cast<ICharacter*>(pObj);
			if (pChar->pState->pLocals->isStunned)
			{
				stateScore += 3000.0;
			}
			else if (pChar->pState->IsCurCategory(_sqcat_reaction))
			{
				stateScore += 2000.0;
			}

			if (pChar->pState->IsCurCategory(_sqcat_knockdown, _sqcat_knockedfacedown))
			{
				stateScore += 5000.0;
			}

			if (pChar->IsDeathInitiated())
			{
				stateScore += 10000.0;
			}

			if (pChar->pState->IsCurCategory(_sqcat_attack))
			{
				stateScore -= 1000.0;
			}

			if (pMe == TGO::GetPlayer())
			{
				float ctrlX = pMe->m_script->grCtrl_X(0);
				float ctrlZ = pMe->m_script->grCtrl_Z(0);
				float charX = pMe->m_script->grCtrlToChar_X(ctrlX, ctrlZ);
				float charZ = pMe->m_script->grCtrlToChar_Z(ctrlX, ctrlZ);
				TVector vCtrl(charX, 0.0f, charZ);
				if (vCtrl.LengthSquared() > 0.0f)
				{
					TMatrix4 mtx = pMe->Mtx_GetWorld();
					mtx.rl.Set(0.0f, 0.0f, 0.0f);
					TVector vDir = mtx * vCtrl;
					TVector vToTarget = pChar->Mtx_GetPosition() - pMe->Mtx_GetPosition();
					float dot = vDir.Normal() ^ vToTarget.Normal();
					if (dot > 0.0)
					{
						distScore -= dot * 4000.0 + 4000.0;
						angleScore -= dot * 4000.0 + 4000.0;
						stateScore = 0.0f;
					}
				}
			}
		}
		else
		{
			stateScore += maxDist * maxDist;
		}

		if (pTarg.type & GTARGETTYPE_PICKUP)
		{
			IPickup* pPickup = static_cast<IPickup*>(pObj);
			if (pPickup->ExceedsMaximum(pMe))
			{
				stateScore += 5000.0;
			}
			else
			{
				stateScore -= 5000.0;
			}
		}
	}

	return distScore + angleScore + stateScore;
}
// Like TSortProspectsDefault, but also prefers targets straight ahead and the current one. Lower is better.
float TSortProspectsStalk::Score(TGTargetProspect& pTarg) // FUNCTION: SHH 0x106ee920
{
	IObject* pObj = TGO::GetObject(pTarg.id, false);
	float distScore = FLT_MAX;
	float angleScore = 0.0f;
	float stateScore = 0.0f;
	float stalkScore = 0.0f;

	if (pObj)
	{
		distScore = pTarg.xzDistSq;
		float maxDist = 300.0f;
		if (pTarg.xzDistSq > maxDist * maxDist)
		{
			distScore *= 3.0;
		}

		if (pTarg.type == GTARGETTYPE_CHARACTER)
		{
			ICharacter* pChar = static_cast<ICharacter*>(pObj);
			if (pChar->pState->pLocals->isStunned)
			{
				stateScore += 3000.0;
			}
			else if (pChar->pState->IsCurCategory(_sqcat_reaction))
			{
				stateScore += 2000.0;
			}

			if (pChar->pState->IsCurCategory(_sqcat_knockdown, _sqcat_knockedfacedown))
			{
				stateScore += 5000.0;
			}

			if (pChar->IsDeathInitiated())
			{
				stateScore += 10000.0;
			}

			if (pChar->pState->IsCurCategory(_sqcat_attack))
			{
				stateScore -= 1000.0;
			}

			if (pMe == TGO::GetPlayer())
			{
				float ctrlX = pMe->m_script->grCtrl_X(0);
				float ctrlZ = pMe->m_script->grCtrl_Z(0);
				float charX = pMe->m_script->grCtrlToChar_X(ctrlX, ctrlZ);
				float charZ = pMe->m_script->grCtrlToChar_Z(ctrlX, ctrlZ);
				TVector vCtrl(charX, 0.0f, charZ);
				if (vCtrl.LengthSquared() > 0.0f)
				{
					TMatrix4 mtx = pMe->Mtx_GetWorld();
					mtx.rl.Set(0.0f, 0.0f, 0.0f);
					TVector vDir = mtx * vCtrl;
					TVector vToTarget = pChar->Mtx_GetPosition() - pMe->Mtx_GetPosition();
					float dot = vDir.Normal() ^ vToTarget.Normal();
					if (dot > 0.0)
					{
						distScore -= dot * 4000.0 + 4000.0;
						angleScore -= dot * 4000.0 + 4000.0;
						stateScore = 0.0f;
					}
				}
			}
		}

		if (pTarg.type & GTARGETTYPE_PICKUP)
		{
			IPickup* pPickup = static_cast<IPickup*>(pObj);
			if (pPickup->ExceedsMaximum(pMe))
			{
				stateScore += 5000.0;
			}
			else
			{
				stateScore -= 5000.0;
			}
		}

		angleScore = static_cast<float>(MAbs(pTarg.angle)) * 500.0;
		int stalkTarget = pMe->pState->pLocals->stalkTarget;
		if (stalkTarget == pTarg.id)
		{
			stalkScore -= 2000.0;
		}
	}

	return distScore + angleScore + stateScore + stalkScore;
}
