#include "IAttackOpportunity.h"
#include "GObjects/InstanceManager.h"
#include "IAIHintRegion.h"
#include "GObjects/AI.h"
#include "AIBrain.h"
#include "AIGoalAttackOpportunity.h"
#include "AITools.h"
#include "GObjects/GO.h"
#include "GObjects/TInstRenderData.h"
#include "StdMathBound.h"
#include "StdMathTrig.h"
#include "GObjects/ICharacter.h"
static const char* s_szUsageFlagNames[] =
{
	"Requires LOS To Attacker",
	"Requires LOS To Enemy",
	"Requires FOV To Enemy",
	"Requires FOV To Attacker",
	NULL
};

static const char* s_szUsageFlagHelp[] =
{
	"If Set, there must be line of sight from the IAttackOpportunity (or Object, if assigned) to the Attacker to be valid.",
	"If Set, there must be line of sight from the IAttackOpportunity (or Object, if assigned) to the Enemy to be valid.",
	"If Set, the Enemy must be in the hint's FOV.",
	"If Set, the Attacker must be in the hint's FOV.",
	NULL
};

static const char* s_szModeNames[] =
{
	"[Select]",
	"Attack Object",
	"Use as Hint"
};















INSTANCE_IMPLEMENT(IAttackOpportunity, IAIHint) // FUNCTION: SHH 0x106bd520 // FUNCTION: SHH 0x106bd530 // FUNCTION: SHH 0x106bd540 // FUNCTION: SHH 0x106bd550 // FUNCTION: SHH 0x106bd560



















IAttackOpportunity::IAttackOpportunity() : m_eMode(MODE_AttackObject), m_usageFlags(USAGE_NoFlags), m_fAttackerRangeToEnemy(FLT_MAX), m_fFOVToEnemy(360.0f), m_fFOVToAttacker(360.0f), m_pAttackObj(0), m_fAttackObjRangeToEnemy(240.0f), m_pAttackerInRegion(0), m_pEnemyInRegion(0), m_vVisibilityPos(0.0f, 0.0f, 0.0f) // FUNCTION: SHH 0x106bd5a0
{
	m_eUrgency = MOVEURGENCY_Run;


}

IAttackOpportunity::~IAttackOpportunity() // FUNCTION: SHH 0x106bd6b0
{

}









bool IAttackOpportunity::Init() // FUNCTION: SHH 0x106bd6d0
{
	if (!Parent::Init())
	{
		return false;
	}

	if (!m_pAttackObj && m_eMode == MODE_AttackObject)
	{
		Warning(WARNING_LevelDesign, TString("Configuration Invalid: IAttackOpportunity in in AttackObject mode with no attacked object."));
		return false;
	}

	return true;
}












void IAttackOpportunity::InitInLevel() // FUNCTION: SHH 0x106bd7e0
{
	Parent::InitInLevel();

	if (m_pAttackObj)
	{
		TBoundBox box;
		TGO::GetBoundBox(m_pAttackObj, box);
		m_vVisibilityPos = box.GetCenter();
	}
	else
	{
		m_vVisibilityPos = Mtx_GetPosition();
		m_vVisibilityPos.y += 36.0;
	}
}












bool IAttackOpportunity::IsTacticallyValid(TAI* pAI, const THintUsageRequest* pRequest, THintUsageResponse* pResponse, EAITacticsStrictnessLevel eStrictness) // STUB: SHH 0x106bd8c0 // Retail expands Normal() for the attacker direction only. The cone and region checks still differ in temporary layout. The free Normal(x) at the target-direction line gives retail frame 0x100 (1304 vs 1305 bytes) but expands that site where retail calls it and expands the attacker one
{
	unsigned int hTarget = 0;
	unsigned int flags = m_usageFlags;
	EAITargetType eType;

	TAIGoalBase* pGoal = pAI->GetBrain()->Get_CurrentGoal();
	if (pGoal && pGoal->GetGoalType() == GOALTYPE_AttackOpportunity)
	{
		eType = TARGET_Character;
		hTarget = static_cast<TAIGoalAttackOpportunity*>(pGoal)->GetPrimaryTarget();
	}
	else
	{
		eType = pAI->GetBrain()->Get_TargetType();
		hTarget = pAI->GetBrain()->Get_TargetObject();
	}

	if (!hTarget || !(eType & TARGET_Character))
		return false;

	ICharacter* pTargetCharacter = TAITools::FastCharacterCast(hTarget);
	if (!pTargetCharacter)
		return false;

	if (pAI->GetBrain()->Get_DestinationHint() != this)
	{
		IObject* pTarget = TGO::GetObject(hTarget, false);
		TVector vTargetChestPos = TGO::GetChestLocation(pTarget);
		TVector vAttackerChestPos = TGO::GetChestLocation(pAI->m_pCharacter);

		if (pAI->GetBrain()->Get_DistanceToEnemy() > m_fAttackerRangeToEnemy)
			return false;

		if (m_pAttackObj && pTarget)
		{
			TVector vObjToTarget = pTargetCharacter->Mtx_GetPosition() - m_pAttackObj->Mtx_GetPosition();
			if (vObjToTarget.LengthSquared() > m_fAttackObjRangeToEnemy * m_fAttackObjRangeToEnemy)
				return false;
		}

		if (flags & USAGE_UseFOVToEnemy)
		{
			float fDot = cosf((float)USAGE_UseFOVToEnemy); // BUG: Retail passes the enum flag instead of m_fFOVToEnemy.
			TVector vToTarget = (pTarget->Mtx_GetPosition() - Mtx_GetPosition()).Normal();
			const TVector& vFacing = Facing();
			if ((vToTarget ^ vFacing) < fDot)
				return false;
		}

		if (flags & USAGE_UseFOVToAttacker)
		{
			float fDot = cosf(m_fFOVToAttacker);
			TVector vToAttacker = (pAI->GetPosition() - Mtx_GetPosition()).Normal();
			const TVector& vFacing = Facing();
			if ((vToAttacker ^ vFacing) < fDot)
				return false;
		}

		if (m_pAttackerInRegion && !m_pAttackerInRegion->PointInRegion(vAttackerChestPos, 6.0f))
			return false;

		if (m_pEnemyInRegion && !m_pEnemyInRegion->PointInRegion(vTargetChestPos, 6.0f))
			return false;

		if ((flags & USAGE_RequiresLOSToEnemy) && !TAITools::TargetVisibleFrom(pAI, &m_vVisibilityPos, &vTargetChestPos, NULL, 0))
			return false;

		if (flags & USAGE_RequiresLOSToAttacker)
		{
			unsigned int hAttacker = TAITools::GetAIObjectID(pAI);
			if (!TAITools::TargetVisibleFrom(pAI, &m_vVisibilityPos, &vAttackerChestPos, NULL, hAttacker))
				return false;
		}
	}
	return true;
}
























































void IAttackOpportunity::Prop_Serialize() // FUNCTION: SHH 0x106bdde0
{
	Parent::Prop_Serialize();

	GetClassScriptDef()->Prop_AddFlt("FOV To Enemy", m_fFOVToEnemy, 0, -1.0e38f, 1.0e38f)->SetHelpText("If associated flag is set (see \"Flags\"), this is the IAttackOpportunity's required Field-Of-View to Enemy.");
	GetClassScriptDef()->Prop_AddFlt("FOV To Attacker", m_fFOVToAttacker, 0, -1.0e38f, 1.0e38f)->SetHelpText("If associated flag is set (see \"Flags\"), this is the IAttackOpportunity's required Field-Of-View to Attacker.");
	GetClassScriptDef()->Prop_AddFlt("Attacker To Enemy Range", m_fAttackerRangeToEnemy, 0, -1.0e38f, 1.0e38f)->SetHelpText("The required range from the Attacker to the Enemy.");

	GetClassScriptDef()->Prop_AddInstPtr("Attacker Region", m_pAttackerInRegion, 0)->SetHelpText("If specified, the Attacker must be in this region for the IAttackOpportunity to be valid.")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddInstPtr("Target Region", m_pEnemyInRegion, 0)->SetHelpText("If specified, the Enemy must be in this region for the IAttackOpportunity to be valid.")->nSlayEdPropType = 2;

	if (TProperty* pProperty = GetClassScriptDef()->Prop_AddFltrGrpBegin_("Mode", m_eMode, 0, __FILE__, __LINE__))
	{
		pProperty->SetHelpText("The current mode of the IAttackOpportunity.");
		GetClassScriptDef()->Prop_AddFltrGrp_Label(s_szModeNames[MODE_None]);
		GetClassScriptDef()->Prop_AddFltrGrp_Label(s_szModeNames[MODE_AttackObject]);
		GetClassScriptDef()->Prop_AddInstPtr("Object", m_pAttackObj, 0)->SetHelpText("The Object the AI should attack when all criteria is met.  i.e. Explosive barrel.")->nSlayEdPropType = 2;
		GetClassScriptDef()->Prop_AddFlt("Object To Enemy Range", m_fAttackObjRangeToEnemy, 0, -1.0e38f, 1.0e38f)->SetHelpText("The required range from the Attacker to assigned Object (if there is one).");
		GetClassScriptDef()->Prop_AddFltrGrp_Label(s_szModeNames[MODE_UseHint]);
		GetClassScriptDef()->Prop_AddFltrGrp_End();
	}



	GetClassScriptDef()->Prop_AddFlg_Begin_("Flags", m_usageFlags, 0, __FILE__, __LINE__)->nSlayEdPropType = 2;

	for (unsigned short iFlag = 0; s_szUsageFlagNames[iFlag]; iFlag++)
	{
		GetClassScriptDef()->Prop_AddFlgBit(s_szUsageFlagNames[iFlag], m_usageFlags, 0, 1 << iFlag)->SetHelpText(s_szUsageFlagHelp[iFlag]);
	}

	GetClassScriptDef()->Prop_AddFlg_End();

}

void IAttackOpportunity::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x106be1b0
{
	Parent::SlayEd_QueryDrawInfo(dList);

	if (m_pAttackObj)
	{
		dList.Add(new TInstRenderDataLink(this, m_pAttackObj, TRGB(0.0f, 0.0f, 1.0f), true, 1.0f, false));
	}

	if (m_pAttackerInRegion)
	{
		dList.Add(new TInstRenderDataLink(this, m_pAttackerInRegion, TRGB(0.5f, 0.5f, 0.0f), true, 1.0f, false));
	}

	if (m_pEnemyInRegion)
	{
		dList.Add(new TInstRenderDataLink(this, m_pEnemyInRegion, TRGB(0.5f, 0.0f, 0.5f), true, 1.0f, false));
	}
}

const char* IAttackOpportunity::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x106be600
{
	return "ai_attackopportunity";
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x106beb80 ??_GIAttackOpportunity@@UAEPAXI@Z
// FUNCTION: SHH 0x106befd0 ??_E?$TScriptDefTemplate@UIAttackOpportunity@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106bec80 ?CreateInstance@?$TScriptDefTemplate@UIAttackOpportunity@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x106bee00 ?GetTypeInfo@?$TScriptDefTemplate@UIAttackOpportunity@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x106bee30 ?CreateDefaultInstance@?$TScriptDefTemplate@UIAttackOpportunity@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x106bebc0 ??$Prop_AddInstPtr@UIAIHintRegion@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UIAIHintRegion@@@@G@Z
template TProperty* TScriptDef::Prop_AddInstPtr<IAIHintRegion>(const char*, IInstancePtr<IAIHintRegion>&, unsigned short);
