// include: c:\slayer\PC
#include "Slayer/standard/TPropertySystem.h"
#include "StdDynArray.hpp"
#include "IInstancePtr.hpp"
#include "ICharacter.h"
#include "IAIHint.h"
#include "AIConditionMgr.h"
#include "GObjects/GO.h"
#include "GObjects/IMesh.h"
#include "TProperty.h"
#include "StdRTTI.h"
#include "InstanceManager.h"
#include "AI.h"
#include "AITools.h"
#include "AIBrain.h"
#include "AIWorkingMemory.h"
#include "GObjects/ICameraControl.h"
#include "../../Slayer/Engine/eGraphics/Helpers/RndFont.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include <stdio.h>
#include "AIDebug.h"
#include "GObjects/IInteractiveMesh.h"
#include "AIMovement.h"
#undef GetObject
struct ICharacter;
struct TAIHintDependency;
struct TArchive;
struct TProperty;
struct TRTTI;

// FUNCTION: SHH 0x106b4860 ?FindItem@?$TArray@I@@QBE_NABIAAH@Z
template bool TArray<unsigned int>::FindItem(unsigned int const&, int&)const ;
#include "../../Slayer/Tools/HavokTools/GNavMesh/tnavmesh.h"
#include "AIAttributes.h"
// GLOBAL: SHH 0x118e7778
static const char* s_playModeValues[] = {
	"Once",
	"Until Notified By Script"
};













INSTANCE_IMPLEMENT(IAIHint, IEntity) // FUNCTION: SHH 0x106add00 // FUNCTION: SHH 0x106add10 // FUNCTION: SHH 0x106add20 // FUNCTION: SHH 0x106add30 // FUNCTION: SHH 0x106add40






























IAIHint::IAIHint() // FUNCTION: SHH 0x106add80
	: m_bAlignToGround(true), m_bEnabled(true), m_eHintType(HINTTYPE_INVALID), m_fOffset(12.0f), m_bAllCharacters(true), m_bOneAtATime(true), m_bObeyFacing(true), m_bRequiresArmedWeapon(false), m_bUseAutonomously(true), m_eUrgency(1), m_taskFlags(TASKFLAG_None), m_bTriggerOnce(false), m_bTriggered(false), m_fProhibitTimeAfterCompletionAll(0.0f), m_fProhibitTimeAfterCompletionMe(0.0f), m_fDisabledUntil(0.0f)
{
}
IAIHint::~IAIHint() // FUNCTION: SHH 0x106adf40
{
}











bool IAIHint::Init() // FUNCTION: SHH 0x106ae040
{
	if (!IObject::Init())
		return false;

	if (m_driveVars.ShouldTick())
		SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);

	return true;
}















void IAIHint::Tick(const TGTickParams& params) // FUNCTION: SHH 0x106ae090
{
	IObject::Tick(params);
	for (unsigned int* it = m_dCharactersUsingNode.Begin(); it != m_dCharactersUsingNode.End(); it++)
	{
		unsigned int characterID = *it;
		ICharacter* pCharacter = TAITools::FastCharacterCast(characterID);
		if (pCharacter)
			m_driveVars.UpdateVariables_Tick(pCharacter->GetAI(), params.elapsed);
	}
}















void IAIHint::InitInLevel() // FUNCTION: SHH 0x106ae130
{
	IObject::InitInLevel();

	if (m_bAlignToGround)
	{
		static const TVector aDirections[6] = {
			TVector(0.0f, -1.0f, 0.0f),
			TVector(0.0f, 1.0f, 0.0f),
			TVector(-1.0f, 0.0f, 0.0f),
			TVector(1.0f, 0.0f, 0.0f),
			TVector(0.0f, 0.0f, -1.0f),
			TVector(0.0f, 0.0f, 1.0f),
		};

		TCollision coll;
		bool bFound = false;
		for (unsigned int i = 0; i < 6; ++i)
		{
			const TVector& vDir = aDirections[i];
			TVector vFrom = Mtx_GetPosition();
			vFrom -= vDir * 6.0;
			TVector vTo = vFrom;
			vTo += vDir * 48.0;

			if (TGO::TestCollision_LineTrace(coll, vFrom, vTo, 1.0f, 2, NULL, NULL))
			{
				TMatrix4 mWorld = Mtx_GetWorld();
				mWorld.rl = coll.contactPoint - vDir * 6.0;
				Mtx_SetWorld(mWorld, true);
				bFound = true;
				break;
			}
		}

		if (!bFound)
		{
			Warning(WARNING_LevelDesign, TString("IAIHint::InitInLevel: Unable to snap hint %d to any nearby sufaces.", GetID()));
		}

		TNMFaceLocater face;
		if (TNavMesh* pNavMesh = TNavMesh::GetSingleton())
		{
			float fDist;
			TNavMesh::GetSingleton()->GetNearestFace(Mtx_GetWorld().rl, face, fDist, TVector::UNITY, false);
			if (!face.IsValid())
			{
				Warning(WARNING_LevelDesign, TString("IAIHint::InitInLevel: No NavMesh poly could be found under hint %d.  AIs will not be able to path to this hint.", GetID()));
			}
		}
		else
		{
			Warning(WARNING_LevelDesign, TString("IAIHint::InitInLevel: No NavMesh could be found.  AIs will not be able to path to this hint."));
		}
	}
}

















const TVector& IAIHint::Facing() const // FUNCTION: SHH 0x106aea80
{
	return Mtx_GetWorld().rz;
}










bool IAIHint::IsTacticallyValid(TAI* pAI, const THintUsageRequest* pRequest, THintUsageResponse* pResponse, EAITacticsStrictnessLevel eStrictness) // FUNCTION: SHH 0x106aeaa0
{
	if (!pAI)
	{
		return false;

	}

	if (pAI->GetBrain()->Get_ScriptedHint() == GetID())
	{
		return true;
	}




	if (!ValidForCharacter(pAI->m_pCharacter))
	{
		return false;
	}



	if (!VerifyLiveObjects())
	{
		return false;
	}





	TVector vTestPos = Mtx_GetPosition();

	if (!TAITools::CanMoveToHint(pAI, this, 6.0f))
	{

		return false;
	}


	if (pResponse)
	{ pResponse->m_coverFlags = 0; pResponse->m_coverSlot = 0; pResponse->m_vPosition = vTestPos; pResponse->m_fOffset = m_fOffset; }


	return true;
}









bool IAIHint::VerifyLiveObjects() // FUNCTION: SHH 0x106aebf0
{
	for (TLiveObjectData* it = m_dLiveObjects.Begin(); it != m_dLiveObjects.End(); it++)
	{
		TLiveObjectData& rData = *it;
		if (rData.m_pLiveObject)
		{
			IMesh* pMesh = rData.m_pLiveObject;
			if (!pMesh)
				return false;
			if (pMesh->m_breakController.GetTrait() == ChunkSystem::TBreakTrait::TYPE_MultiStageChunk)
			{
				ChunkSystem::TMultiStageBreakChunkTrait* pTrait = (ChunkSystem::TMultiStageBreakChunkTrait*)pMesh->m_breakController.GetData();
				if (pTrait && pTrait->GetTotalHealthPercent() < rData.m_fMinHealth)
					return false;
			}
		}
	}
	return true;
}






























bool IAIHint::GetUsageParams(TAI* pAI, const THintUsageRequest& request, THintUsageResponse& response) // FUNCTION: SHH 0x106aecb0
{
	TVector vPosition = GetHintUsePosition(pAI);
	response.m_coverFlags = 0;
	response.m_coverSlot = 0;
	response.m_vPosition = vPosition;
	response.m_fOffset = m_fOffset;
	return true;
}











void IAIHint::HandleArrival(TAI* pAI) // FUNCTION: SHH 0x106aed50
{


	if (!ValidForCharacter(pAI->m_pCharacter))
		return;





	pAI->GetWorldState()->SetWSProp(WSK_AtNode, TAITools::GetAIObjectID(pAI), WST_HObject, id);
	pAI->GetWorldState()->SetWSProp(WSK_AtNodeType, TAITools::GetAIObjectID(pAI), WST_EnumNodeType, NODETYPE_Hint);



	for (unsigned int i = 0; i < m_dTriggerOnArrival.Length(); i++)
	{
		IObject* pObject = m_dTriggerOnArrival.At(i);
		if (pObject) IObject::GlobalSendTrigger(pObject, false, this, false, 0, false);
	}




	AI_DEBUG_MSG(AIDEBUG_FLAG_ALL, pAI, "\"Hint\"", TString("Arrived at hint %d", GetID()));
}

void IAIHint::HandleUseBegin(TAI* pAI) // FUNCTION: SHH 0x106aeed0
{
}


void IAIHint::HandleUseComplete(TAI* pAI) // FUNCTION: SHH 0x106aeee0
{
	pAI->GetWorldState()->SetWSProp(WSK_UsingNode, TAITools::GetAIObjectID(pAI), WST_HObject, id);



	m_driveVars.UpdateVariables_Complete(pAI);



	if (m_fProhibitTimeAfterCompletionAll > 0.0f)
	{
		m_fDisabledUntil = TAITools::GetElapsedTime() + m_fProhibitTimeAfterCompletionAll;
	}



	TAIWMFact factQuery;
	factQuery.SetFactType(FACT_Task, 1.0f);
	factQuery.SetTargetObject(GetID(), 1.0f);
	pAI->GetWorkingMemory()->ClearWMFact(factQuery);



	for (unsigned int i = 0; i < m_dTriggerOnComplete.Length(); i++)
	{
		IObject* pObject = m_dTriggerOnComplete.At(i);
		if (pObject)
		{
			if (pObject->Ghosted())
			{
				pObject->UnGhost();
			}

			IObject::GlobalSendTrigger(pObject, false, this, false, 0, false);
		}
	}
}










const TVector& IAIHint::GetHintUsePosition(TAI* pAI) // FUNCTION: SHH 0x106af0d0
{
	return Mtx_GetPosition();
}









bool IAIHint::IsClaimedBy(TAI* pAI) // FUNCTION: SHH 0x106af0f0
{
	return m_dCharactersUsingNode.Contains(pAI->m_pCharacter->GetID());
}










bool IAIHint::ClaimHint(TAI* pAI) // FUNCTION: SHH 0x106af140
{
	if (!ValidForCharacter(pAI->m_pCharacter))
		return false;
	if (!IsClaimedBy(pAI))
		m_dCharactersUsingNode.Add(pAI->m_pCharacter->GetID());
	return true;
}











void IAIHint::UnclaimHint(TAI* pAI) // FUNCTION: SHH 0x106af1d0
{
	int index = 0;
	if (m_dCharactersUsingNode.FindItem(pAI->m_pCharacter->GetID(), index))
		m_dCharactersUsingNode.Erase(m_dCharactersUsingNode.Begin() + index);
}














void IAIHint::HandleDeparture(TAI* pAI) // FUNCTION: SHH 0x106af260
{
	UnclaimHint(pAI);



	if (m_fProhibitTimeAfterCompletionMe > 0.0f)
	{
		TAIWMFact factQuery;
		factQuery.SetFactType(FACT_Knowledge, 1.0f);
		factQuery.SetKnowledgeType(KNOWLEDGE_AvoidNode, 1.0f);
		factQuery.SetTargetObject(GetID(), 1.0f);
		TAIWMFact* pFact = pAI->GetWorkingMemory()->FindWMFact(factQuery);
		if (!pFact)
		{
			pFact = pAI->GetWorkingMemory()->CreateWMFact(FACT_Knowledge);
			pFact->SetKnowledgeType(KNOWLEDGE_AvoidNode, 1.0f);
			pFact->SetTargetObject(GetID(), 1.0f);
		}
		pFact->SetTime(TAITools::GetElapsedTime() + m_fProhibitTimeAfterCompletionMe, 1.0f);
	}
	pAI->GetWorldState()->SetWSProp(WSK_UsingNode, TAITools::GetAIObjectID(pAI), WST_HObject, 0);



	pAI->GetWorldState()->SetWSProp(WSK_AtNode, TAITools::GetAIObjectID(pAI), WST_HObject, 0);
	pAI->GetWorldState()->SetWSProp(WSK_AtNodeType, TAITools::GetAIObjectID(pAI), WST_EnumNodeType, NODETYPE_INVALID);

	pAI->GetBrain()->ResetHintUsageInfo();

	AI_DEBUG_MSG(AIDEBUG_FLAG_ALL, pAI, "\"Hint\"", TString("Departed hint %d", GetID()));

}










bool IAIHint::VariableConditionsMet(TAI* pAI) // FUNCTION: SHH 0x106af560
{
	if (!m_driveVars.VariableConditionsMet(pAI))
		return false;

	for (unsigned int i = 0; i < (unsigned int)m_dConditions.Length(); ++i)
	{
		TAIConditionProps& rCond = m_dConditions[i];
		if (!TAIConditionMgr::GetInstance()->EvaluateCondition(pAI, &rCond))
			return false;
	}

	return true;
}









bool IAIHint::SatisfiesVariables(TAI* pAI) // FUNCTION: SHH 0x106af5f0
{
	return m_driveVars.SatisfiesVariables(pAI);
}

bool IAIHint::DisatisfiesVariables(TAI* pAI) // FUNCTION: SHH 0x106af610
{
	return m_driveVars.DisatisfiesVariables(pAI);
}










bool IAIHint::ValidForCharacter(ICharacter* pCharacter) // FUNCTION: SHH 0x106af630
{


	if (m_fDisabledUntil > TAITools::GetElapsedTime())

		return false;








	if (pCharacter->GetAI()->GetBrain()->Get_TargetType() & TARGET_Character)

	{
		if (CancelIfEnemySpotted() || CancelIfEnemyDetected() || CancelIfEnemyHeard())
			return false;
	}


	if (IsClaimedBy(pCharacter->GetAI()))

		return true;





	for (unsigned int* it = m_dCharactersUsingNode.Begin(); it != m_dCharactersUsingNode.End(); it++)
	{
		IObject* pObject = TGO::GetObject(*it, false);
		if (!pObject || TAITools::ObjectIsDead(*it))
		{
			m_dCharactersUsingNode.Erase(it--);

		}
	}


	if (OneAtATime() && m_dCharactersUsingNode.Length() > 0)

		return false;




	if (!AllCharactersAllowed() && !m_dAllowCharacters.Contains(pCharacter))

		return false;




	if (!VariableConditionsMet(pCharacter->GetAI()))

		return false;




	if (pCharacter->AI())

	{
		TAIWMFact factAvoidQuery;
		factAvoidQuery.SetFactType(FACT_Knowledge, 1.0f);
		factAvoidQuery.SetKnowledgeType(KNOWLEDGE_AvoidNode, 1.0f);
		factAvoidQuery.SetTargetObject(GetID(), 1.0f);
		TAIWMFact* pFact = pCharacter->GetAI()->GetWorkingMemory()->FindWMFact(factAvoidQuery);
		if (pFact && pFact->IsSet(TAIWMFact::FACTMASK_Time) && (pFact->GetTime() == 0.0 || pFact->GetTime() > TAITools::GetElapsedTime()))

			return false;
	}
	return true;

}














bool IAIHint::ValidForClass(EAICharClass eClass) // FUNCTION: SHH 0x106afb20
{
	if (AllCharactersAllowed())
		return true;
	return false;
}














void IAIHint::SerializeProperties(TArchive& aArchive) // FUNCTION: SHH 0x106afb50
{
	IObject::SerializeProperties(aArchive);
}

void IAIHint::Prop_Serialize() // FUNCTION: SHH 0x106afb70
{
	IObject::Prop_Serialize();

	TProperty* pProperty = 0;

	GetClassScriptDef()->Prop_AddGrpList_("Dependencies", m_dDependencies, 0x100, 0, __FILE__, __LINE__)->SetHelpText("Hint requirements that must be completed while using the hint.")->nSlayEdPropType = 1;
	GetClassScriptDef()->Prop_AddGrpList_("Conditions", m_dConditions, 0x100, 0, __FILE__, __LINE__)->SetHelpText("Conditions that must be met before an AI can use this hint.")->nSlayEdPropType = 1;

	GetClassScriptDef()->Prop_AddFlt("Offset", m_fOffset, 0, 0.0f, FLT_MAX)->SetHelpText("The distance away that the AI should use the point.");
	GetClassScriptDef()->Prop_AddBool("Allow All Characters", m_bAllCharacters, 0)->SetHelpText("If TRUE, all characters will use this point and the 'Allow Characters' field is ignored.");
	GetClassScriptDef()->Prop_AddInstPtrList("Allow Characters", m_dAllowCharacters, 0x10, 0)->SetHelpText("If 'Applies To All Characters' is FALSE, this list contains characters that are allowed to use the hint.");
	GetClassScriptDef()->Prop_AddBool("One At A Time", m_bOneAtATime, 0)->SetHelpText("If TRUE, only one character may use this hint at a time.");
	GetClassScriptDef()->Prop_AddBool("Obey Facing", m_bObeyFacing, 0)->SetHelpText("If TRUE, characters will always align themselves with the interest point before activating it.")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddBool("Can Use Autonomously", m_bUseAutonomously, 0)->SetHelpText("If FALSE, characters won't use this hint unless triggered to do so by an LD.");
	GetClassScriptDef()->Prop_AddBool("Requires Armed Weapon", m_bRequiresArmedWeapon, 0)->SetHelpText("If TRUE, characters are required to arm a weapon before coming to the hint.");
	GetClassScriptDef()->Prop_AddDrp("Urgency", m_eUrgency, 0, s_urgencyValues, 5)->SetHelpText("The urgency level at which characters should approach the hint.");

	GetClassScriptDef()->Prop_AddInstPtrList("Trigger On Use Complete", m_dTriggerOnComplete, 0x100, 0)->SetHelpText("When an AI finishes using this hint, trigger these objects.")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddInstPtrList("Trigger On Arrival", m_dTriggerOnArrival, 0x100, 0)->SetHelpText("When an AI arrives at this hint, trigger these objects.")->nSlayEdPropType = 2;

	pProperty = GetClassScriptDef()->Prop_AddInstPtrList("Task Characters On Trigger", m_dTaskCharacters, 0x100, 0);
	pProperty->nSlayEdPropType = 1;
	pProperty->SetHelpText("When triggered, the assigned characters will receive a task to use this hint.");

	GetClassScriptDef()->Prop_AddBool("Send Tasks Only Once", m_bTriggerOnce, 0)->SetHelpText("If TRUE, the assigned characters will only be triggered once.");

	GetClassScriptDef()->Prop_AddFlg_Begin_("Task Flags", m_taskFlags, 0, __FILE__, __LINE__);

	GetClassScriptDef()->Prop_AddFlgBit("Allow Attack During Goto", m_taskFlags, 0, TASKFLAG_AllowAttacking)->SetHelpText("If TRUE, AIs can attack their target while approaching the hint.");
	GetClassScriptDef()->Prop_AddFlgBit("Disallow Formation During Goto", m_taskFlags, 0, TASKFLAG_DisallowFormation)->SetHelpText("If true, characters will not consider entering formation while on gotos.");
	GetClassScriptDef()->Prop_AddFlgBit("Cancel Goto If Attacked", m_taskFlags, 0, TASKFLAG_CancelIfAttacked)->SetHelpText("If true, characters will cancel the goto task if an enemy fires at them or encroaches.");
	GetClassScriptDef()->Prop_AddFlgBit("Cancel Goto If Enemy Spotted", m_taskFlags, 0, TASKFLAG_CancelIfEnemySpotted)->SetHelpText("If true, characters will cancel the goto task if they spot an enemy.");
	GetClassScriptDef()->Prop_AddFlgBit("Cancel Goto If Enemy Heard", m_taskFlags, 0, TASKFLAG_CancelIfEnemyHeard)->SetHelpText("If true, characters will cancel the goto task if they hear an enemy.");
	GetClassScriptDef()->Prop_AddFlgBit("Cancel Goto If Enemy Detected", m_taskFlags, 0, TASKFLAG_CancelIfEnemyDetected)->SetHelpText("If true, characters will cancel the goto task if they detect an enemy.");
	GetClassScriptDef()->Prop_AddFlgBit("Cancel Goto If Squad Member Dies", m_taskFlags, 0, TASKFLAG_CancelIfSquadMemberDies)->SetHelpText("If true, characters will cancel goto of any squad member is killed.");
	GetClassScriptDef()->Prop_AddFlg_End();



	GetClassScriptDef()->Prop_AddGrp_("Drive Variables", m_driveVars, 0, __FILE__, __LINE__);

	GetClassScriptDef()->Prop_AddFlt("Avoid After Usage", m_fProhibitTimeAfterCompletionMe, 0, -1.0e38f, 1.0e38f)->SetHelpText("After an AI uses this hint, he is prohibited from using it for the specified time.");
	GetClassScriptDef()->Prop_AddFlt("Disable Hint After Usage", m_fProhibitTimeAfterCompletionAll, 0, -1.0e38f, 1.0e38f)->SetHelpText("After an AI uses this hint, ALL AIs are prohibited from using it for the specified time.");



	GetClassScriptDef()->Prop_AddGrpList_("Live Objects", m_dLiveObjects, 0x10, 0, __FILE__, __LINE__)->SetHelpText("For this hint to be valid, all attached objects must be 'alive' (Applies to Multi-Stage Chunks Only).");
}

void IAIHint::TLiveObjectData::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x106b02d0 // The property registration and its cleanup need original-path comparison.
{
	TArray<TTypeInfoPrim> dTypes;
	dTypes.Add(IMesh::GetRTTI());
	pScriptDef->Prop_AddInstPtr("Object", m_pLiveObject, 0)->SetHelpText("Must be multi-stage breakable.  If object's health falls below 'Min Health', hint will be invalid.");
	pScriptDef->Prop_AddFlt("Min. Health", m_fMinHealth, 0, 0.0f, 100.0f)->SetHelpText("If object's health is below this value, the hint will be invalid.");
}







void IAIHint::Script_Setup() // FUNCTION: SHH 0x106b03a0
{
}
























void IAIHint::SlayEd_Init() // FUNCTION: SHH 0x106b03b0
{
	SlayEdRefresh();
}



void IAIHint::SlayEd_Select(bool bSelected) // FUNCTION: SHH 0x106b03d0
{
	if (bSelected)
		SlayEdRefresh();
}



void IAIHint::SlayEdRefresh() // FUNCTION: SHH 0x106b03f0
{
	if (TGO::RunningEditor())
	{
		for (unsigned int i = 0; i < m_dDependencies.Length(); i++)
		{
			m_dDependencies.At(i).UpdateProperties();
			if (m_dDependencies[i].GetTrait() == HINTDEP_Interact)
			{
				TAIHintDependency::TAIHintDependencyInfo_Interact* pInteract = (TAIHintDependency::TAIHintDependencyInfo_Interact*)m_dDependencies[i].GetData();
				if (pInteract && pInteract->m_bForceAlignToHint)
					m_bObeyFacing = true;
			}
		}
		for (unsigned int i = 0; i < m_dConditions.Length(); i++)
			m_dConditions.At(i).UpdateProps();
		if (m_dTaskCharacters.Length() > 1 && m_bOneAtATime)
			m_bOneAtATime = false;
	}
}































void IAIHint::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x106b0530
{
	if (m_bObeyFacing)
	{
		dList.Add(new TInstRenderDataDirection(5, TMatrix4(true)));
	}
	for (int i = 0; i < m_dTaskCharacters.Length(); i++)
	{
		IObject* pObj = m_dTaskCharacters[i];
		if (pObj)
			dList.Add(new TInstRenderDataLink(this, pObj, TRGB(0.0f, 1.0f, 0.0f), true, 1.0f, false));
	}
	for (int i = 0; i < m_dAllowCharacters.Length(); i++)
	{
		IObject* pObj = m_dAllowCharacters[i];
		if (pObj)
			dList.Add(new TInstRenderDataLink(this, pObj, TRGB(0.5f, 0.5f, 0.5f), true, 1.0f, false));
	}
	for (int i = 0; i < m_dTriggerOnComplete.Length(); i++)
	{
		IObject* pObj = m_dTriggerOnComplete[i];
		if (pObj)
			dList.Add(new TInstRenderDataLink(this, pObj, TRGB(0.0f, 0.8f, 0.8f), true, 1.0f, false));
	}
	for (int i = 0; i < m_dTriggerOnArrival.Length(); i++)
	{
		IObject* pObj = m_dTriggerOnArrival[i];
		if (pObj)
			dList.Add(new TInstRenderDataLink(this, pObj, TRGB(0.8f, 0.8f, 0.0f), true, 1.0f, false));
	}
	IEntity::SlayEd_QueryDrawInfo(dList);
}






const char* IAIHint::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x106b1020
{
	return "Cover";
}










void IAIHint::RenderDebug() // FUNCTION: SHH 0x106b1030
{
	ICameraControlManager* pCameraMgr = rtti_cast<ICameraControlManager>(TGO::GetCamera());
	const TMatrix4& mWorld = Mtx_GetWorld();
	if (!TGO::InViewFrustum(mWorld.rl, 0.0f))
		return;
	TRnd3DPrim::Matrix(mWorld, 6.0f, 1.0f);
	char szText[16] = { 0 };
	sprintf(szText, "%d", GetID());
	const char* pBuffer[1] = { szText };
	TRndFont::DebugText3D(pCameraMgr->GetRenderCamera(), 1, pBuffer, mWorld.rl, TRGBA(1.0f, 1.0f, 1.0f, 1.0f));
}



















void IAIHint::Trigger() // FUNCTION: SHH 0x106b1140
{
	IObject::Trigger();
	if (m_bTriggerOnce && m_bTriggered)
		return;
	for (unsigned int i = 0; i < m_dTaskCharacters.Length(); i++)
	{
		ICharacter* pCharacter = TAITools::FastCharacterCast(m_dTaskCharacters[i].GetPtr());
		TriggerCharacter(pCharacter);
	}
	m_bTriggered = true;
}
















void IAIHint::TriggerCharacter(ICharacter* pCharacter) // FUNCTION: SHH 0x106b11f0
{
	if (pCharacter)
	{
		pCharacter->GetAI()->ProcOrder_ClearTasks();
		pCharacter->GetAI()->ProcOrder_UseHint(m_eHintType, TASK_UseHint, false, FLAG_Scripted, GetID());
	}
}












void IAIHint::UnTrigger() // FUNCTION: SHH 0x106b1270
{
	IObject::UnTrigger();
	for (unsigned int i = 0; i < m_dTaskCharacters.Length(); i++)
	{
		ICharacter* pCharacter = TAITools::FastCharacterCast(m_dTaskCharacters[i].GetPtr());
		UnTriggerCharacter(pCharacter);
	}
}












void IAIHint::UnTriggerCharacter(ICharacter* pCharacter) // FUNCTION: SHH 0x106b1300
{
	if (pCharacter)
	{
		TAI* pAI = pCharacter->GetAI();
		if (pAI->GetBrain()->Get_ScriptedHint() == GetID())
		{
			TAIWMFact fact;
			fact.SetFactType(FACT_Task, 1.0f);
			fact.SetTargetObject(GetID(), 1.0f);
			pAI->GetWorkingMemory()->ClearWMFact(fact);
		}
	}
}













bool IAIHint::IsPointTacticallyValid(const IAIHint* pHint, float fSafetyRadius, float fHintFOV, TAI* pAI, const TVector& vPos, EAITacticsStrictnessLevel eStrictness) // STUB: SHH 0x106b1420 // Body on the X360 _d locals and lines. Only TVector::Set differs: retail calls it for vNodeLook, ours expands it; copy-init or Set(), braces on the returns, and the X360 two-line fAngle (adds 3 instructions) do not decline it.
{
	if (eStrictness == TACTICS_None)

		return true;


	unsigned int hTarget = pAI->GetBrain()->Get_TargetObject();





	TAIWMFact* pFactNearestCharacter = pAI->GetWorkingMemory()->FindFactCharacterNearest(pAI, vPos, false, false);
	if (pFactNearestCharacter)
	{
		float fSafeDistance = pAI->m_pCharacter->GetPrimaryBoundRadius() * 2.0f;
		if ((pFactNearestCharacter->GetPos() - vPos).LengthSquared() < fSafeDistance * fSafeDistance)

			return false;

	}



	if (hTarget)
	{


		ICharacter* pTarget = TAITools::FastCharacterCast(hTarget);

		if (pTarget && TAITools::ShouldAttack(pAI, hTarget, true))
		{
			const TVector& vAIPos = pAI->GetPosition();
			const TVector& vTargetPos = pTarget->Mtx_GetPosition();
			const TVector& vHintPos = vPos;



			TVector vNodeToTarget = pTarget->Mtx_GetPosition() - vHintPos;
			vNodeToTarget.y = 0.0f;
			float fNodeDistToTargetSq = vNodeToTarget.LengthSquared();



			TVector vMeToNode = vHintPos - vAIPos;
			TVector vMeToTarget = vTargetPos - vAIPos;
			vMeToNode.y = 0.0f; vMeToTarget.y = 0.0f;
			float fMyDistToNodeSq = vMeToNode.LengthSquared();
			float fMyDistToTargetSq = vMeToTarget.LengthSquared();



			if (fNodeDistToTargetSq < fSafetyRadius * fSafetyRadius)

				return false;





			vMeToNode.Normalize();
			vMeToTarget.Normalize();
			vNodeToTarget.Normalize();

			TVector vNodeLook = pHint->Facing();
			vNodeLook.y = 0.0f;
			vNodeLook.Normalize();
			float fCosA = vNodeToTarget ^ vNodeLook;
			float fSightFOV = pAI->GetAttributes()->m_Data.m_fSightFOV;
			float fAngle = MACos(fCosA) * 57.29578f;



			if (fAngle > fSightFOV * 0.5 || fAngle > fHintFOV * 0.5)

				return false;


			if (eStrictness == TACTICS_Strict)
			{


				float fDot = vMeToNode ^ vMeToTarget;


				if (fDot > 0.5 && fMyDistToNodeSq > fMyDistToTargetSq)

					return false;

			}
		}
	}


	return true;
}








bool IAIHint::IsCombatHint() // FUNCTION: SHH 0x106b1770
{
	if (m_eHintType == HINTTYPE_CoverPoint ||
		m_eHintType == HINTTYPE_CoverRegion ||
		m_eHintType == HINTTYPE_AmbushPoint)
	{
		return true;
	}
	return false;
}








TAIHintDependency::TAIHintDependency() // FUNCTION: SHH 0x106b17b0
{
	SetTrait(HINTDEP_None);
}

TAIHintDependency::~TAIHintDependency() // FUNCTION: SHH 0x106b1830
{
	SetTrait(HINTDEP_None);
}

void TAIHintDependency::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x106b18b0
{
	pScriptDef->Prop_Controller_Begin_("Dependency", *GetController(), 0, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_AddNull("None");

	SerializeControllers(pScriptDef);

	pScriptDef->Prop_Controller_End();


	pScriptDef->Prop_AddGrpList_("Conditions", m_dConditions, 0x100, 0, __FILE__, __LINE__)->SetHelpText("Conditions that must succeed for this dependency to run.");
}

void TAIHintDependency::SerializeControllers(TScriptDef* pScriptDef) // FUNCTION: SHH 0x106b1960
{





	TAIHintDependencyInfo_PlaySequence tPlaySeq;
	pScriptDef->Prop_Controller_Add_("Play Sequence", tPlaySeq, __FILE__, __LINE__);
	TAIHintDependencyInfo_Pause tPause;
	pScriptDef->Prop_Controller_Add_("Pause", tPause, __FILE__, __LINE__);
	TAIHintDependencyInfo_Interact tInteract;
	pScriptDef->Prop_Controller_Add_("Interact", tInteract, __FILE__, __LINE__);


}

void TAIHintDependency::SetTrait(EAIHintDependencyType eTrait) // FUNCTION: SHH 0x106b1aa0
{
	switch (m_nTrait) {
	case HINTDEP_None: m_pData = 0; break;
	case HINTDEP_PlaySequence: TAIHintDependencyInfo_PlaySequence::Destructor(m_pData); m_pData = 0; break;
	case HINTDEP_Pause: TAIHintDependencyInfo_Pause::Destructor(m_pData); m_pData = 0; break;
	case HINTDEP_Interact: TAIHintDependencyInfo_Interact::Destructor(m_pData); m_pData = 0; break;
	default: m_pData = 0; break; }
	m_nTrait = eTrait;
	switch (m_nTrait) {
	case HINTDEP_None: m_pData = 0; break;
	case HINTDEP_PlaySequence: m_pData = TAIHintDependencyInfo_PlaySequence::Constructor(); break;
	case HINTDEP_Pause: m_pData = TAIHintDependencyInfo_Pause::Constructor(); break;
	case HINTDEP_Interact: m_pData = TAIHintDependencyInfo_Interact::Constructor(); break;
	default: m_pData = 0; break;
	}
}
void TAIHintDependency::UpdateProperties() // FUNCTION: SHH 0x106b1bf0
{
	if (GetData())
	{
		GetData()->UpdateProperties();
	}
}



void TAIHintDependency::TAIHintDependencyInfo_PlaySequence::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x106b1c30 // The play-mode table's data relocation needs verification.
{
	m_seqController.Prop_SerializeSequenceController(pScriptDef, "Animation", "controller");
	pScriptDef->Prop_AddDrp("Play Mode", m_ePlayMode, 0, s_playModeValues, 2);
}

void TAIHintDependency::TAIHintDependencyInfo_Pause::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x106b1c80
{
	pScriptDef->Prop_AddFlt("Pause Time Min", m_fPauseTimeMin, 0, 0.0f, 1.0e38f)
		->SetHelpText("Actual pause time will be random, but between these min and max values.");
	pScriptDef->Prop_AddFlt("Pause Time Max", m_fPauseTimeMax, 0, 0.0f, 1.0e38f);
}
void TAIHintDependency::TAIHintDependencyInfo_Interact::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x106b1cf0
{
	pScriptDef->Prop_AddInstPtr("Interactive Mesh", m_pInteractiveMesh, 0);

	if (m_dStates.Length() == 0)

		m_dStates.Add(TIDString("None"));


	pScriptDef->Prop_AddDataDrpIDStr("Success State", m_successState, 0, m_dStates);
	pScriptDef->Prop_AddDataDrpIDStr("Failure State", m_failureState, 0, m_dStates);
	pScriptDef->Prop_AddFlt("Shift Along Z After IMS", m_fShiftOnZAfterIMSUse, 0, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddBool("Cancel Hint Task On Failure", m_bCancelTaskOnFailure, 0)->SetHelpText("If true, AI will cancel associated hint task if IMS usage fails.");
	pScriptDef->Prop_AddBool("Force Align to Hint", m_bForceAlignToHint, 0)->SetHelpText("If set, AI will align to hint prior to engaging IMS");
}

void TAIHintDependency::TAIHintDependencyInfo_PlaySequence::UpdateProperties() // FUNCTION: SHH 0x106b1e50
{
	m_seqController.Serialize();
}


void TAIHintDependency::TAIHintDependencyInfo_Interact::UpdateProperties() // FUNCTION: SHH 0x106b1e70
{
	if (TGO::RunningEditor())
	{
		if (m_pPreviousMesh != m_pInteractiveMesh || m_dStates.Length() <= 1)
		{
			UpdateStates();
			m_pPreviousMesh = m_pInteractiveMesh;
		}
	}
}







void TAIHintDependency::TAIHintDependencyInfo_Interact::UpdateStates() // FUNCTION: SHH 0x106b1ef0
{
	static TIDString s_none = TIDStringLiteral("(None)");
	m_dStates.Clear();
	m_dStates.Add(s_none);
	IInteractiveMesh* pMesh = rtti_cast<IInteractiveMesh>(m_pInteractiveMesh);
	if (pMesh)
	{
		TArray<TIDString>& dStates = pMesh->m_dStateNames;
		for (unsigned int i = 0; i < dStates.Length(); i++)
			m_dStates.Add(dStates.At(i));
	}




}









void TDriveVariables::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x106b1ff0
{
	pScriptDef->Prop_AddFlt("Alpha Delta", m_fAlphaDelta, 0, -1.0e38f, 1.0e38f)->SetHelpText("Alpha will change by this amount once hint usage is complete.");
	pScriptDef->Prop_AddFlt("Beta Delta", m_fBetaDelta, 0, -1.0e38f, 1.0e38f)->SetHelpText("Beta will change by this amount once hint usage is complete.");
	pScriptDef->Prop_AddFlt("Gamma Delta", m_fGammaDelta, 0, -1.0e38f, 1.0e38f)->SetHelpText("Gamma will change by this amount once hint usage is complete.");

	pScriptDef->Prop_AddFlt("Min. Alpha", m_fAlphaMinimum, 0, -1.0e38f, 1.0e38f)->SetHelpText("The minimum Alpha value required to use this hint.");
	pScriptDef->Prop_AddFlt("Min. Beta", m_fBetaMinimum, 0, -1.0e38f, 1.0e38f)->SetHelpText("The minimum Beta value required to use this hint.");
	pScriptDef->Prop_AddFlt("Min. Gamma", m_fGammaMinimum, 0, -1.0e38f, 1.0e38f)->SetHelpText("The minimum Gamma value required to use this hint.");

	pScriptDef->Prop_AddFlt("Max. Alpha", m_fAlphaMaximum, 0, -1.0e38f, 1.0e38f)->SetHelpText("The maximum Alpha value allowed to use this hint.");
	pScriptDef->Prop_AddFlt("Max. Beta", m_fBetaMaximum, 0, -1.0e38f, 1.0e38f)->SetHelpText("The maximum Beta value allowed to use this hint.");
	pScriptDef->Prop_AddFlt("Max. Gamma", m_fGammaMaximum, 0, -1.0e38f, 1.0e38f)->SetHelpText("The maximum Gamma value allowed to use this hint.");

	pScriptDef->Prop_AddFlt("Set Alpha", m_fAlphaInstant, 0, -1.0e38f, 1.0e38f)->SetHelpText("If > 0, Alpha will bet set to this value once hint usage is complete.");
	pScriptDef->Prop_AddFlt("Set Beta", m_fBetaInstant, 0, -1.0e38f, 1.0e38f)->SetHelpText("If > 0, Beta will be set to this value once hint usage is complete.");
	pScriptDef->Prop_AddFlt("Set Gamma", m_fGammaInstant, 0, -1.0e38f, 1.0e38f)->SetHelpText("If > 0, Gamma will be set to this value once hint usage is complete.");

	pScriptDef->Prop_AddFlt("Alpha Change Rate", m_fAlphaChangeRate, 0, -1.0e38f, 1.0e38f)->SetHelpText("If > 0, Alpha will change by this amount every second during hint usage.");
	pScriptDef->Prop_AddFlt("Beta Change Rate", m_fBetaChangeRate, 0, -1.0e38f, 1.0e38f)->SetHelpText("If > 0, Beta will change by this amount every second during hint usage.");
	pScriptDef->Prop_AddFlt("Gamma Change Rate", m_fGammaChangeRate, 0, -1.0e38f, 1.0e38f)->SetHelpText("If > 0, Gamma will change by this amount every second during hint usage.");

}

bool TDriveVariables::VariableConditionsMet(TAI* pAI) // FUNCTION: SHH 0x106b2370
{
	float fAlpha = pAI->GetBrain()->Get_AlphaDrive();
	float fBeta = pAI->GetBrain()->Get_BetaDrive();
	float fGamma = pAI->GetBrain()->Get_GammaDrive();
	if (fAlpha > m_fAlphaMaximum || fAlpha < m_fAlphaMinimum)
		return false;
	if (fBeta > m_fBetaMaximum || fBeta < m_fBetaMinimum)
		return false;
	if (fGamma > m_fGammaMaximum || fGamma < m_fGammaMinimum)
		return false;
	return true;
}














void TDriveVariables::UpdateVariables_Complete(TAI* pAI) // FUNCTION: SHH 0x106b2450
{






	float fCurAlpha = pAI->GetBrain()->Get_AlphaDrive();

	float fCurBeta = pAI->GetBrain()->Get_BetaDrive();

	float fCurGamma = pAI->GetBrain()->Get_GammaDrive();

	if (m_fAlphaInstant > 0.0f) fCurAlpha = m_fAlphaInstant;

	if (m_fBetaInstant > 0.0f) fCurBeta = m_fBetaInstant;

	if (m_fGammaInstant > 0.0f) fCurGamma = m_fGammaInstant;




	if (MAbs(m_fAlphaDelta) > 0.0f) fCurAlpha += m_fAlphaDelta;

	if (MAbs(m_fBetaDelta) > 0.0f) fCurBeta += m_fBetaDelta;

	if (MAbs(m_fGammaDelta) > 0.0f) fCurGamma += m_fGammaDelta;









	fCurAlpha = MClamp(fCurAlpha, 0.0f, FLT_MAX);
	fCurBeta = MClamp(fCurBeta, 0.0f, FLT_MAX);
	fCurGamma = MClamp(fCurGamma, 0.0f, FLT_MAX);

	pAI->GetBrain()->Set_AlphaDrive(fCurAlpha);
	pAI->GetBrain()->Set_BetaDrive(fCurBeta);
	pAI->GetBrain()->Set_GammaDrive(fCurGamma);
}


void TDriveVariables::UpdateVariables_Tick(TAI* pAI, float fElapsed) // FUNCTION: SHH 0x106b27b0
{
	float fAlpha = pAI->GetBrain()->Get_AlphaDrive();
	float fBeta = pAI->GetBrain()->Get_BetaDrive();
	float fGamma = pAI->GetBrain()->Get_GammaDrive();
	if (m_fAlphaChangeRate != 0.0f)
		fAlpha += m_fAlphaChangeRate * fElapsed;
	if (m_fBetaChangeRate != 0.0f)
		fBeta += m_fBetaChangeRate * fElapsed;
	if (m_fGammaChangeRate != 0.0f)
		fGamma += m_fGammaChangeRate * fElapsed;
	pAI->GetBrain()->Set_AlphaDrive(fAlpha);
	pAI->GetBrain()->Set_BetaDrive(fBeta);
	pAI->GetBrain()->Set_GammaDrive(fGamma);
}











bool TDriveVariables::SatisfiesVariables(TAI* pAI) // FUNCTION: SHH 0x106b2900
{
	if (pAI->GetBrain()->Get_AlphaDrive() > 0.0f && (m_fAlphaDelta < 0.0f || m_fAlphaInstant < pAI->GetBrain()->Get_AlphaDrive() || m_fAlphaChangeRate < 0.0f))
		return true;
	if (pAI->GetBrain()->Get_BetaDrive() > 0.0f && (m_fBetaDelta < 0.0f || m_fBetaInstant < pAI->GetBrain()->Get_BetaDrive() || m_fBetaChangeRate < 0.0f))
		return true;
	if (pAI->GetBrain()->Get_GammaDrive() > 0.0f && (m_fGammaDelta < 0.0f || m_fGammaInstant < pAI->GetBrain()->Get_GammaDrive() || m_fGammaChangeRate < 0.0f))
		return true;
	return false;
}
















bool TDriveVariables::DisatisfiesVariables(TAI* pAI) // FUNCTION: SHH 0x106b2ab0
{
	if (m_fAlphaDelta > 0.0f || m_fAlphaInstant > pAI->GetBrain()->Get_AlphaDrive() || m_fAlphaChangeRate > 0.0f)
		return true;
	if (m_fBetaDelta > 0.0f || m_fBetaInstant > pAI->GetBrain()->Get_BetaDrive() || m_fBetaChangeRate > 0.0f)
		return true;
	if (m_fGammaDelta > 0.0f || m_fGammaInstant > pAI->GetBrain()->Get_GammaDrive() || m_fGammaChangeRate > 0.0f)
		return true;
	return false;
}












bool TDriveVariables::ShouldTick() // FUNCTION: SHH 0x106b2bc0
{
	if (m_fAlphaChangeRate > 0.0f || m_fBetaChangeRate > 0.0f || m_fGammaChangeRate > 0.0f)
		return true;
	return false;
}

// Header-owned and compiler-generated functions in IAIHint.obj:
// FUNCTION: SHH 0x106b3fd0 ??0TDriveVariables@@QAE@XZ
// FUNCTION: SHH 0x106b4110 ?GetTypeInfo@IAIHint@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x106b4140 ?IsTypeOf@IAIHint@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x106b41d0 ?GetParentTypeInfo@IAIHint@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x106b4200 ?GetTypeName@IAIHint@@UAEPBDXZ
// FUNCTION: SHH 0x106b4220 ?IsEditorType@IAIHint@@UBE_NXZ
// FUNCTION: SHH 0x106b4270 ??_EIAIHint@@UAEPAXI@Z
// FUNCTION: SHH 0x106b42b0 ??_ETAIHintDependency@@UAEPAXI@Z
// FUNCTION: SHH 0x106b42f0 ?Prop_Serialize@TAIHintDependencyInfo@@UAEXPAUTScriptDef@@@Z
// FUNCTION: SHH 0x106b4300 ?UpdateProperties@TAIHintDependencyInfo@@UAEXXZ
// FUNCTION: SHH 0x106b4310 ??0TAIHintDependencyInfo_Interact@TAIHintDependency@@QAE@XZ
// FUNCTION: SHH 0x106b4400 ??1TAIHintDependencyInfo_PlaySequence@TAIHintDependency@@QAE@XZ
// FUNCTION: SHH 0x106b4490 ??1TAIHintDependencyInfo_Interact@TAIHintDependency@@QAE@XZ
// FUNCTION: SHH 0x106b4510 ??1?$TControllerInterface@W4EAIHintDependencyType@@UTAIHintDependencyInfo@@@@QAE@XZ
// FUNCTION: SHH 0x106b4520 ?Constructor@?$TControllerItemInterface@UTAIHintDependencyInfo_PlaySequence@TAIHintDependency@@@@SAPAUTAIHintDependencyInfo_PlaySequence@TAIHintDependency@@XZ
// FUNCTION: SHH 0x106b45e0 ?Destructor@?$TControllerItemInterface@UTAIHintDependencyInfo_PlaySequence@TAIHintDependency@@@@SAXPAX@Z
// FUNCTION: SHH 0x106b4640 ?Constructor@?$TControllerItemInterface@UTAIHintDependencyInfo_Pause@TAIHintDependency@@@@SAPAUTAIHintDependencyInfo_Pause@TAIHintDependency@@XZ
// FUNCTION: SHH 0x106b46d0 ?Destructor@?$TControllerItemInterface@UTAIHintDependencyInfo_Pause@TAIHintDependency@@@@SAXPAX@Z // The explicit controller destructor instance needs original-path comparison.
template void TControllerItemInterface<TAIHintDependency::TAIHintDependencyInfo_Pause>::Destructor(void*);
// FUNCTION: SHH 0x106b46f0 ?Constructor@?$TControllerItemInterface@UTAIHintDependencyInfo_Interact@TAIHintDependency@@@@SAPAUTAIHintDependencyInfo_Interact@TAIHintDependency@@XZ
// FUNCTION: SHH 0x106b4780 ?Destructor@?$TControllerItemInterface@UTAIHintDependencyInfo_Interact@TAIHintDependency@@@@SAXPAX@Z // The explicit controller destructor instance needs original-path comparison.
template void TControllerItemInterface<TAIHintDependency::TAIHintDependencyInfo_Interact>::Destructor(void*);
// FUNCTION: SHH 0x106b47c0 ??_GTAIHintDependencyInfo_Interact@TAIHintDependency@@QAEPAXI@Z
// FUNCTION: SHH 0x106b89b0 ??_E?$TScriptDefTemplate@UIAIHint@@@@UAEPAXI@Z

// FUNCTION: SHH 0x106b48d0 ?Contains@?$TArray@U?$IInstancePtr@UICharacter@@@@@@QBE_NABU?$IInstancePtr@UICharacter@@@@@Z
template bool TArray<IInstancePtr<ICharacter> >::Contains(IInstancePtr<ICharacter> const&)const ;
// FUNCTION: SHH 0x106b4960 ??0?$TArray@UTAIHintDependency@@@@QAE@XZ
template TArray<TAIHintDependency>::TArray();
// FUNCTION: SHH 0x106b49e0 ??1?$TArray@UTAIHintDependency@@@@UAE@XZ
template TArray<TAIHintDependency>::~TArray();
// FUNCTION: SHH 0x106b4b10 ?OnHeapSwitch@?$TArray@UTAIHintDependency@@@@UAEXXZ
template void TArray<TAIHintDependency>::OnHeapSwitch();
// FUNCTION: SHH 0x106b4b50 ?OnHeapReset@?$TArray@UTAIHintDependency@@@@UAEXXZ
template void TArray<TAIHintDependency>::OnHeapReset();
// FUNCTION: SHH 0x106b4c50 ??0?$TArray@UTLiveObjectData@IAIHint@@@@QAE@XZ
template TArray<IAIHint::TLiveObjectData>::TArray();
// FUNCTION: SHH 0x106b4cd0 ??1?$TArray@UTLiveObjectData@IAIHint@@@@UAE@XZ
template TArray<IAIHint::TLiveObjectData>::~TArray();
// FUNCTION: SHH 0x106b4e00 ?OnHeapSwitch@?$TArray@UTLiveObjectData@IAIHint@@@@UAEXXZ
template void TArray<IAIHint::TLiveObjectData>::OnHeapSwitch();
// FUNCTION: SHH 0x106b4e40 ?OnHeapReset@?$TArray@UTLiveObjectData@IAIHint@@@@UAEXXZ
template void TArray<IAIHint::TLiveObjectData>::OnHeapReset();
// FUNCTION: SHH 0x106b5020 ?At@?$TArray@UTAIHintDependency@@@@QAEAAUTAIHintDependency@@H@Z
template TAIHintDependency& TArray<TAIHintDependency>::At(int);
// FUNCTION: SHH 0x106b5770 ??1?$TProperty_GroupList@UTAIHintDependency@@@@UAE@XZ
template TProperty_GroupList<TAIHintDependency>::~TProperty_GroupList();
// FUNCTION: SHH 0x106b5790 ??1?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UAE@XZ
template TProperty_GroupList<IAIHint::TLiveObjectData>::~TProperty_GroupList();
// FUNCTION: SHH 0x106b57c0 ?GetTypeInfo@?$TProperty_GroupList@UTAIHintDependency@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TAIHintDependency>::GetTypeInfo()const ;
// FUNCTION: SHH 0x106b57f0 ?IsTypeOf@?$TProperty_GroupList@UTAIHintDependency@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TAIHintDependency>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x106b5870 ?GetParentTypeInfo@?$TProperty_GroupList@UTAIHintDependency@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TAIHintDependency>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x106b58a0 ?GetTypeName@?$TProperty_GroupList@UTAIHintDependency@@@@UAEPBDXZ
template char const* TProperty_GroupList<TAIHintDependency>::GetTypeName();
// FUNCTION: SHH 0x106b58c0 ?NewProperty@?$TProperty_GroupList@UTAIHintDependency@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TAIHintDependency>::NewProperty()const ;
// FUNCTION: SHH 0x106b59a0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTAIHintDependency@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TAIHintDependency>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x106b59d0 ?GetValue@?$TProperty_GroupList@UTAIHintDependency@@@@UBEPAUTAIHintDependency@@QAXF@Z
template TAIHintDependency* TProperty_GroupList<TAIHintDependency>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x106b5a70 ?SetValue@?$TProperty_GroupList@UTAIHintDependency@@@@UAEXPAXABQAUTAIHintDependency@@F@Z
template void TProperty_GroupList<TAIHintDependency>::SetValue(void*, TAIHintDependency* const&, short);
// FUNCTION: SHH 0x106b5b90 ?SerializeList@?$TProperty_GroupList@UTAIHintDependency@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TAIHintDependency>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x106b5cc0 ?SerializeItem@?$TProperty_GroupList@UTAIHintDependency@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TAIHintDependency>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x106b5d20 ?ConstrainItem@?$TProperty_GroupList@UTAIHintDependency@@@@MAEXPAXF@Z
template void TProperty_GroupList<TAIHintDependency>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x106b5d60 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIHintDependency@@@@UTAIHintDependency@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TAIHintDependency>, TAIHintDependency, TProperty_GroupInterface, TAIHintDependency*>::NewProperty()const ;
// FUNCTION: SHH 0x106b5e10 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIHintDependency@@@@UTAIHintDependency@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TAIHintDependency>, TAIHintDependency, TProperty_GroupInterface, TAIHintDependency*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x106b5ed0 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIHintDependency@@@@UTAIHintDependency@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TAIHintDependency>, TAIHintDependency, TProperty_GroupInterface, TAIHintDependency*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x106b5f10 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIHintDependency@@@@UTAIHintDependency@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TAIHintDependency>, TAIHintDependency, TProperty_GroupInterface, TAIHintDependency*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x106b5f50 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIHintDependency@@@@UTAIHintDependency@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TAIHintDependency>, TAIHintDependency, TProperty_GroupInterface, TAIHintDependency*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x106b5fb0 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIHintDependency@@@@UTAIHintDependency@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TAIHintDependency>, TAIHintDependency, TProperty_GroupInterface, TAIHintDependency*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x106b6030 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIHintDependency@@@@UTAIHintDependency@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TAIHintDependency>, TAIHintDependency, TProperty_GroupInterface, TAIHintDependency*>::Constrain(void*, short);
// FUNCTION: SHH 0x106b60e0 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIHintDependency@@@@UTAIHintDependency@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTAIHintDependency@@@@QAX@Z
template TArray<TAIHintDependency>& TPropertyTemplateBase<TProperty_GroupList<TAIHintDependency>, TAIHintDependency, TProperty_GroupInterface, TAIHintDependency*>::GetList(void* const)const ;
// FUNCTION: SHH 0x106b6140 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIHintDependency@@@@UTAIHintDependency@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTAIHintDependency@@QAXF@Z
template TAIHintDependency& TPropertyTemplateBase<TProperty_GroupList<TAIHintDependency>, TAIHintDependency, TProperty_GroupInterface, TAIHintDependency*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x106b6200 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIHintDependency@@@@UTAIHintDependency@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TAIHintDependency>, TAIHintDependency, TProperty_GroupInterface, TAIHintDependency*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x106b6280 ?GetTypeInfo@?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<IAIHint::TLiveObjectData>::GetTypeInfo()const ;
// FUNCTION: SHH 0x106b62b0 ?IsTypeOf@?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<IAIHint::TLiveObjectData>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x106b6330 ?GetParentTypeInfo@?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<IAIHint::TLiveObjectData>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x106b6360 ?GetTypeName@?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UAEPBDXZ
template char const* TProperty_GroupList<IAIHint::TLiveObjectData>::GetTypeName();
// FUNCTION: SHH 0x106b6380 ?NewProperty@?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<IAIHint::TLiveObjectData>::NewProperty()const ;
// FUNCTION: SHH 0x106b6460 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<IAIHint::TLiveObjectData>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x106b6490 ?GetValue@?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UBEPAUTLiveObjectData@IAIHint@@QAXF@Z
template IAIHint::TLiveObjectData* TProperty_GroupList<IAIHint::TLiveObjectData>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x106b6530 ?SetValue@?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UAEXPAXABQAUTLiveObjectData@IAIHint@@F@Z
template void TProperty_GroupList<IAIHint::TLiveObjectData>::SetValue(void*, IAIHint::TLiveObjectData* const&, short);
// FUNCTION: SHH 0x106b6630 ?SerializeList@?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<IAIHint::TLiveObjectData>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x106b6760 ?SerializeItem@?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<IAIHint::TLiveObjectData>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x106b67c0 ?ConstrainItem@?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@MAEXPAXF@Z
template void TProperty_GroupList<IAIHint::TLiveObjectData>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x106b6800 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UTLiveObjectData@IAIHint@@UTProperty_GroupInterface@@PAU23@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<IAIHint::TLiveObjectData>, IAIHint::TLiveObjectData, TProperty_GroupInterface, IAIHint::TLiveObjectData*>::NewProperty()const ;
// FUNCTION: SHH 0x106b68b0 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UTLiveObjectData@IAIHint@@UTProperty_GroupInterface@@PAU23@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<IAIHint::TLiveObjectData>, IAIHint::TLiveObjectData, TProperty_GroupInterface, IAIHint::TLiveObjectData*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x106b6970 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UTLiveObjectData@IAIHint@@UTProperty_GroupInterface@@PAU23@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<IAIHint::TLiveObjectData>, IAIHint::TLiveObjectData, TProperty_GroupInterface, IAIHint::TLiveObjectData*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x106b69b0 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UTLiveObjectData@IAIHint@@UTProperty_GroupInterface@@PAU23@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<IAIHint::TLiveObjectData>, IAIHint::TLiveObjectData, TProperty_GroupInterface, IAIHint::TLiveObjectData*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x106b69f0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UTLiveObjectData@IAIHint@@UTProperty_GroupInterface@@PAU23@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<IAIHint::TLiveObjectData>, IAIHint::TLiveObjectData, TProperty_GroupInterface, IAIHint::TLiveObjectData*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x106b6a50 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UTLiveObjectData@IAIHint@@UTProperty_GroupInterface@@PAU23@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<IAIHint::TLiveObjectData>, IAIHint::TLiveObjectData, TProperty_GroupInterface, IAIHint::TLiveObjectData*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x106b6ad0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UTLiveObjectData@IAIHint@@UTProperty_GroupInterface@@PAU23@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<IAIHint::TLiveObjectData>, IAIHint::TLiveObjectData, TProperty_GroupInterface, IAIHint::TLiveObjectData*>::Constrain(void*, short);
// FUNCTION: SHH 0x106b6b80 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UTLiveObjectData@IAIHint@@UTProperty_GroupInterface@@PAU23@@@MBEAAU?$TArray@UTLiveObjectData@IAIHint@@@@QAX@Z
template TArray<IAIHint::TLiveObjectData>& TPropertyTemplateBase<TProperty_GroupList<IAIHint::TLiveObjectData>, IAIHint::TLiveObjectData, TProperty_GroupInterface, IAIHint::TLiveObjectData*>::GetList(void* const)const ;
// FUNCTION: SHH 0x106b6be0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UTLiveObjectData@IAIHint@@UTProperty_GroupInterface@@PAU23@@@MBEAAUTLiveObjectData@IAIHint@@QAXF@Z
template IAIHint::TLiveObjectData& TPropertyTemplateBase<TProperty_GroupList<IAIHint::TLiveObjectData>, IAIHint::TLiveObjectData, TProperty_GroupInterface, IAIHint::TLiveObjectData*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x106b6ca0 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UTLiveObjectData@IAIHint@@UTProperty_GroupInterface@@PAU23@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<IAIHint::TLiveObjectData>, IAIHint::TLiveObjectData, TProperty_GroupInterface, IAIHint::TLiveObjectData*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x106b6e20 ?SetLength@?$TArray@UTAIHintDependency@@@@QAEXHABUTAIHintDependency@@@Z
template void TArray<TAIHintDependency>::SetLength(int, TAIHintDependency const&);
// FUNCTION: SHH 0x106b6fc0 ?Add@?$TArray@UTAIHintDependency@@@@QAEHABUTAIHintDependency@@@Z
template int TArray<TAIHintDependency>::Add(TAIHintDependency const&);
// FUNCTION: SHH 0x106b7270 ?Remove@?$TArray@UTAIHintDependency@@@@QAE_NH@Z
template bool TArray<TAIHintDependency>::Remove(int);
// FUNCTION: SHH 0x106b72e0 ?SetLength@?$TArray@UTLiveObjectData@IAIHint@@@@QAEXHABUTLiveObjectData@IAIHint@@@Z
template void TArray<IAIHint::TLiveObjectData>::SetLength(int, IAIHint::TLiveObjectData const&);
// FUNCTION: SHH 0x106b7400 ?Add@?$TArray@UTLiveObjectData@IAIHint@@@@QAEHABUTLiveObjectData@IAIHint@@@Z
template int TArray<IAIHint::TLiveObjectData>::Add(IAIHint::TLiveObjectData const&);
// FUNCTION: SHH 0x106b75d0 ?Remove@?$TArray@UTLiveObjectData@IAIHint@@@@QAE_NH@Z
template bool TArray<IAIHint::TLiveObjectData>::Remove(int);
// FUNCTION: SHH 0x106b7940 ??$rtti_cast@U?$TProperty_GroupList@UTAIHintDependency@@@@@@YAPAU?$TProperty_GroupList@UTAIHintDependency@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TAIHintDependency>* rtti_cast<TProperty_GroupList<TAIHintDependency> >(TRTTI*);
// FUNCTION: SHH 0x106b79b0 ??$rtti_cast@U?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@@@YAPAU?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@PAUTRTTI@@@Z
template TProperty_GroupList<IAIHint::TLiveObjectData>* rtti_cast<TProperty_GroupList<IAIHint::TLiveObjectData> >(TRTTI*);
// FUNCTION: SHH 0x106b7a20 ?Erase@?$TArray@UTAIHintDependency@@@@QAEXPAUTAIHintDependency@@0@Z
template void TArray<TAIHintDependency>::Erase(TAIHintDependency*, TAIHintDependency*);
// FUNCTION: SHH 0x106b7b80 ?Expand@?$TArray@UTAIHintDependency@@@@AAEXH@Z
template void TArray<TAIHintDependency>::Expand(int);
// FUNCTION: SHH 0x106b7c20 ?MoveToNewBuffer@?$TArray@UTAIHintDependency@@@@AAEXXZ
template void TArray<TAIHintDependency>::MoveToNewBuffer();
// FUNCTION: SHH 0x106b7ce0 ?At@?$TArray@UTLiveObjectData@IAIHint@@@@QAEAAUTLiveObjectData@IAIHint@@H@Z
template IAIHint::TLiveObjectData& TArray<IAIHint::TLiveObjectData>::At(int);
// FUNCTION: SHH 0x106b7dd0 ?Erase@?$TArray@UTLiveObjectData@IAIHint@@@@QAEXPAUTLiveObjectData@IAIHint@@0@Z
template void TArray<IAIHint::TLiveObjectData>::Erase(IAIHint::TLiveObjectData*, IAIHint::TLiveObjectData*);
// FUNCTION: SHH 0x106b7f00 ?Expand@?$TArray@UTLiveObjectData@IAIHint@@@@AAEXH@Z
template void TArray<IAIHint::TLiveObjectData>::Expand(int);
// FUNCTION: SHH 0x106b7fa0 ?MoveToNewBuffer@?$TArray@UTLiveObjectData@IAIHint@@@@AAEXXZ
template void TArray<IAIHint::TLiveObjectData>::MoveToNewBuffer();
// FUNCTION: SHH 0x106b8020 ?SetAllocLength@?$TArray@UTAIHintDependency@@@@QAEXH@Z
template void TArray<TAIHintDependency>::SetAllocLength(int);
// FUNCTION: SHH 0x106b81c0 ?Allocate@?$TArray@UTAIHintDependency@@@@CAPAUTAIHintDependency@@H@Z
template TAIHintDependency* TArray<TAIHintDependency>::Allocate(int);
// FUNCTION: SHH 0x106b8210 ?SetAllocLength@?$TArray@UTLiveObjectData@IAIHint@@@@QAEXH@Z
template void TArray<IAIHint::TLiveObjectData>::SetAllocLength(int);
// FUNCTION: SHH 0x106b8370 ?Allocate@?$TArray@UTLiveObjectData@IAIHint@@@@CAPAUTLiveObjectData@IAIHint@@H@Z
template IAIHint::TLiveObjectData* TArray<IAIHint::TLiveObjectData>::Allocate(int);
// FUNCTION: SHH 0x106b8660 ?CreateInstance@?$TScriptDefTemplate@UIAIHint@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IAIHint>::CreateInstance();
// FUNCTION: SHH 0x106b87e0 ?GetTypeInfo@?$TScriptDefTemplate@UIAIHint@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<IAIHint>::GetTypeInfo();
// FUNCTION: SHH 0x106b8810 ?CreateDefaultInstance@?$TScriptDefTemplate@UIAIHint@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<IAIHint>::CreateDefaultInstance();
// FUNCTION: SHH 0x106b4f40 ??_G?$TArray@UTAIHintDependency@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106b4f80 ??_G?$TArray@UTLiveObjectData@IAIHint@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106b6d20 ??_E?$TProperty_GroupList@UTAIHintDependency@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106b6d60 ??_E?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UAEPAXI@Z
// Header-owned RTTI and compiler-generated functions in IAIHint.obj:
// FUNCTION: SHH 0x106b57b0 ??1TLiveObjectData@IAIHint@@QAE@XZ

// FUNCTION: SHH 0x106b6da0 ??_E?$TPropertyTemplateBase@U?$TProperty_GroupList@UTAIHintDependency@@@@UTAIHintDependency@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x106b6de0 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLiveObjectData@IAIHint@@@@UTLiveObjectData@IAIHint@@UTProperty_GroupInterface@@PAU23@@@UAEPAXI@Z
// FUNCTION: SHH 0x106b83c0 ??$UninitializedCopy@PAUTLiveObjectData@IAIHint@@PAU12@@opt@@YAXPAUTLiveObjectData@IAIHint@@00@Z
// FUNCTION: SHH 0x106b8460 ??$Move@PAUTAIHintDependency@@PAU1@@opt@@YAXPAUTAIHintDependency@@00@Z
// FUNCTION: SHH 0x106b84e0 ??$Move@PAUTLiveObjectData@IAIHint@@PAU12@@opt@@YAXPAUTLiveObjectData@IAIHint@@00@Z
// FUNCTION: SHH 0x106b8590 ??$placement_new@UTAIHintDependency@@U1@@@YAPAUTAIHintDependency@@PAXABU0@@Z

// FUNCTION: SHH 0x106b4fc0 ?PropConstructor@?$TControllerItemInterface@UTAIHintDependencyInfo_PlaySequence@TAIHintDependency@@@@SAPAXXZ
template void* TControllerItemInterface<TAIHintDependency::TAIHintDependencyInfo_PlaySequence>::PropConstructor();
// FUNCTION: SHH 0x106b4fe0 ?PropConstructor@?$TControllerItemInterface@UTAIHintDependencyInfo_Pause@TAIHintDependency@@@@SAPAXXZ
template void* TControllerItemInterface<TAIHintDependency::TAIHintDependencyInfo_Pause>::PropConstructor();
// FUNCTION: SHH 0x106b5000 ?PropConstructor@?$TControllerItemInterface@UTAIHintDependencyInfo_Interact@TAIHintDependency@@@@SAPAXXZ
template void* TControllerItemInterface<TAIHintDependency::TAIHintDependencyInfo_Interact>::PropConstructor();
// FUNCTION: SHH 0x106b5110 ??$Prop_AddGrpList__@UTAIHintDependency@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTAIHintDependency@@@@FG0H@Z
// FUNCTION: SHH 0x106b5460 ??$Prop_AddGrpList__@UTLiveObjectData@IAIHint@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTLiveObjectData@IAIHint@@@@FG0H@Z
// FUNCTION: SHH 0x106b7640 ??$Prop_Controller_Add__@UTAIHintDependencyInfo_PlaySequence@TAIHintDependency@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTAIHintDependencyInfo_PlaySequence@TAIHintDependency@@P6APAXXZP6AXPAX@Z0H@Z
// FUNCTION: SHH 0x106b7740 ??$Prop_Controller_Add__@UTAIHintDependencyInfo_Pause@TAIHintDependency@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTAIHintDependencyInfo_Pause@TAIHintDependency@@P6APAXXZP6AXPAX@Z0H@Z
// FUNCTION: SHH 0x106b7840 ??$Prop_Controller_Add__@UTAIHintDependencyInfo_Interact@TAIHintDependency@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAUTAIHintDependencyInfo_Interact@TAIHintDependency@@P6APAXXZP6AXPAX@Z0H@Z
