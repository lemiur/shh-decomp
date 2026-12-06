#include "../../GScriptCore/ScriptCharacter.h"
#include "CharScriptImplement.h"
#include "StdDynArray.hpp"
#include "ICharacter.h"
#include "ITriggerActivate.h"
#undef GetObject
#include "GO.h"























const TVector& scripting::TScriptCharacter::Nav_HitWallNormal() // FUNCTION: SHH 0x105c8740
{
	return m_scriptData->hitWallNormal;
}









const char* scripting::TScriptCharacter::Nav_ParentType() // FUNCTION: SHH 0x105c8760
{
	IObject* pParent = m_owner->Hier_GetParent();
	if (pParent)
		return pParent->GetScriptName();
	return 0;
}

















bool scripting::TScriptCharacter::Nav_IsSlipping() // FUNCTION: SHH 0x105c87b0
{
	enum { NAV_SLIPPING = 0x80 };
	return (m_scriptData->flags & NAV_SLIPPING) != 0;
}


const TVector& scripting::TScriptCharacter::Nav_SlipDirNormal() // FUNCTION: SHH 0x105c87d0
{
	return m_scriptData->slipDirNormal;
}







bool scripting::TScriptCharacter::Nav_HitWall() // FUNCTION: SHH 0x105c87f0
{
	enum { NAV_HIT_WALL = 0x02 };
	return (m_scriptData->flags & NAV_HIT_WALL) != 0;
}


float scripting::TScriptCharacter::Nav_HitWallAngle() // FUNCTION: SHH 0x105c8810
{
	return m_scriptData->hitWallAngle * static_cast<float>(180.0 / 3.14159265358979323846);
}





bool scripting::TScriptCharacter::Nav_IsBlocked(const TVector& v, bool bFirst) // FUNCTION: SHH 0x105c8840
{
	enum { NAV_HIT_WALL = 0x02 };

	TVector hitWallNormal = -m_scriptData->hitWallNormal;













	if ((!bFirst || (m_scriptData->flags & NAV_HIT_WALL)) && ((m_scriptData->lastHitWallLocation - m_owner->Mtx_GetPosition()).LengthSquared() < (bFirst ? 2.0f : 4.0f)) && ((hitWallNormal ^ v) > (bFirst ? 0.8f : 0.7f)))
	{

		return true;
	}
	return false;
}
bool scripting::TScriptCharacter::InFallingDeath() // FUNCTION: SHH 0x105c8990
{
	return m_owner->m_bFallingDeath;
}



bool scripting::TScriptCharacter::UseTrigger() // FUNCTION: SHH 0x105c89b0
{


	for (int i = 0; i < m_owner->m_dTouching.Length(); i++)
	{
		ITriggerActivate* pTrigger = rtti_cast<ITriggerActivate>(TGO::GetObject(m_owner->m_dTouching[i].objectId, false));

		if (pTrigger && pTrigger->CanApplyTo(m_owner))
			return true;
	}


	return false;
}




void scripting::TScriptCharacter::WallSplat_DefineRule(scripting::TSequence* sequence, int tween, int skip, bool bUpperBody, bool bLowerBody, float angle, float fov, const TBitField<96>& requiredCategory, const TBitField<96>& preventCategory, float minVelocity, int m_fallMode, bool bTempRule, const char* pScript) // STUB: SHH 0x105c8a50 // The assertion paths and temporary lifetimes still differ from retail.
{
	ASSERTMSG(bUpperBody || bLowerBody, "You can't have Upper Body and Lower Body false for the WallSplat_DefineRule because that would be no splat.");
	
	if (bTempRule)
	{
		for (int i = 0; i < m_scriptData->nav.dRule_WallSplat.Length(); ++i)
		{
			if (!m_scriptData->nav.dRule_WallSplat[i].m_bTempRule)
			{
				m_scriptData->nav.dRule_WallSplat.InsertAtIndex(i, TCharScript_Navigation::TRule_WallSplat(sequence, tween, skip, bUpperBody, bLowerBody, angle, fov, requiredCategory, preventCategory, minVelocity, m_fallMode, bTempRule, pScript));
				break;
			}
		}
	}
	else
	{
		m_scriptData->nav.dRule_WallSplat.Add(TCharScript_Navigation::TRule_WallSplat(sequence, tween, skip, bUpperBody, bLowerBody, angle, fov, requiredCategory, preventCategory, minVelocity, m_fallMode, bTempRule, pScript));
	}
	
	enum { MAX_WALL_SPLATS = 30 };
	ASSERTMSG(m_scriptData->nav.dRule_WallSplat.Length()< MAX_WALL_SPLATS, TErrorString("There are %i wall splats defined for the character %s - which seems high and may be a script error. If you intended all these rules, please increase this warning level. If not, you may have intended these to be set as temporary rules, but didn't mark it that way. Discuss with Michel for questions.", MAX_WALL_SPLATS, m_owner->GetScriptName()));
}


void scripting::TScriptCharacter::WallSplat_RemoveRule(scripting::TSequence* seq) // FUNCTION: SHH 0x105c8d50
{
	TArray<TCharScript_Navigation::TRule_WallSplat>& rules = m_scriptData->nav.dRule_WallSplat;
	TCharScript_Navigation::TRule_WallSplat* it = rules.Begin();
	TCharScript_Navigation::TRule_WallSplat* end = rules.End();
	for (; it != end; ++it)
	{
		TCharScript_Navigation::TRule_WallSplat& rule = *it;
		if (rule.m_pSequence == seq)
		{
			rules.Erase(it, it + 1);
			end = rules.End();
		}
	}
}









bool scripting::TScriptCharacter::Phys_IsActive() // FUNCTION: SHH 0x105c8de0
{
	return m_owner->m_pPhysicsControl != 0;
}

// FUNCTION: SHH 0x105c9170 ??1TRule_WallSplat@TCharScript_Navigation@@QAE@XZ
// FUNCTION: SHH 0x105c9190 ?Add@?$TArray@UTRule_WallSplat@TCharScript_Navigation@@@@QAEHABUTRule_WallSplat@TCharScript_Navigation@@@Z
// FUNCTION: SHH 0x105c93b0 ?InsertAtIndex@?$TArray@UTRule_WallSplat@TCharScript_Navigation@@@@QAEXHABUTRule_WallSplat@TCharScript_Navigation@@@Z
// FUNCTION: SHH 0x105c94b0 ??$rtti_cast@UITriggerActivate@@@@YAPAUITriggerActivate@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x105c9520 ??0TRule_WallSplat@TCharScript_Navigation@@QAE@ABU01@@Z
// FUNCTION: SHH 0x105c9670 ?Insert@?$TArray@UTRule_WallSplat@TCharScript_Navigation@@@@QAEPAUTRule_WallSplat@TCharScript_Navigation@@PAU23@ABU23@@Z
// FUNCTION: SHH 0x105c99c0 ?Expand@?$TArray@UTRule_WallSplat@TCharScript_Navigation@@@@AAEXH@Z
// FUNCTION: SHH 0x105c9a60 ?MoveToNewBuffer@?$TArray@UTRule_WallSplat@TCharScript_Navigation@@@@AAEXXZ
// FUNCTION: SHH 0x105c9ae0 ?SetAllocLength@?$TArray@UTRule_WallSplat@TCharScript_Navigation@@@@QAEXH@Z
// FUNCTION: SHH 0x105c9c50 ?Allocate@?$TArray@UTRule_WallSplat@TCharScript_Navigation@@@@CAPAUTRule_WallSplat@TCharScript_Navigation@@H@Z
// FUNCTION: SHH 0x105c9ca0 ??$UninitializedCopy@PAUTRule_WallSplat@TCharScript_Navigation@@PAU12@@opt@@YAXPAUTRule_WallSplat@TCharScript_Navigation@@00@Z
// FUNCTION: SHH 0x105c9d60 ??$MoveBackwardsOpt@PAUTRule_WallSplat@TCharScript_Navigation@@PAU12@@detail@opt@@YAXPAUTRule_WallSplat@TCharScript_Navigation@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x105c9e30 ??$MoveOpt@PAUTRule_WallSplat@TCharScript_Navigation@@PAU12@@detail@opt@@YAXPAUTRule_WallSplat@TCharScript_Navigation@@00U?$IsPODTag@$0A@@01@@Z
