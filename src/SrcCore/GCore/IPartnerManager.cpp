#include "StdDynArray.hpp"
#include <Slayer\standard\TPropertySystem.h>
#include "IPartnerManager.h"
#include "InstanceManager.h"
#include "IInstancePtr.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TProperty.h"
#include "StdRTTI.h"
#include "ICharacter.h"
#include "AI.h"
#include "IPartnerCheckpoint.h"
#include "IAIHint.h"
#include "GO.h"
TArray<IPartnerManager*> IPartnerManager::s_dPartnerManagers; // GLOBAL: SHH 0x11a9f034
// include: c:\slayer\PC
#include "AIDebug.h"
#include "StdTimer.h"
#include "AITools.h"
#include "AIWorkingMemory.h"
#include "AIBrain.h"
#include "GObjects/TInstRenderData.h"
INSTANCE_IMPLEMENT(IPartnerManager, IEntity) // FUNCTION: SHH 0x106cafd0 // FUNCTION: SHH 0x106cafe0 // FUNCTION: SHH 0x106caff0 // FUNCTION: SHH 0x106cb000 // FUNCTION: SHH 0x106cb010








TPartnerCheckpointInfo::TPartnerCheckpointInfo() // FUNCTION: SHH 0x106cb050
	: m_pCheckpoint(0)
{
}
TPartnerCheckpointInfo::~TPartnerCheckpointInfo() // FUNCTION: SHH 0x106cb070
{
}

void TPartnerCheckpointInfo::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x106cb080
{
	pScriptDef->Prop_AddInstPtr("Partner Checkpoint", m_pCheckpoint, 0)->SetHelpText("The associated checkpoint.");
}

inline bool TPartnerCheckpointInfo::IsInCheckpoint(IObject* pObject) // FUNCTION: SHH 0x106cdb70
{
	if (!pObject)
	{
		return false;
	}

	if (m_pCheckpoint)
	{
		if (m_pCheckpoint->PointInRegion(TGO::GetChestLocation(pObject), 6.0f))
		{
			return true;
		}
	}
	else
	{
		Warning(WARNING_LevelDesign, "TPartnerCheckpointInfo has no assigned checkpoint.");
	}

	return false;
}

bool TPartnerCheckpointInfo::Init() // FUNCTION: SHH 0x106cb0b0
{
	return true;
}













IPartnerManager::IPartnerManager() // FUNCTION: SHH 0x106cb0c0
	: m_pLeader(0), m_idxLeaderCurrent(-1), m_idxLeaderPrevious(-1), m_idxFollowersCurrent(-1), m_bEnabled(false), m_fUpdateRate(0.0f), m_fNextFollowerUpdateTime(0.0f)
{
	managerFlags |= MANAGERFLAG_UNK8;
	s_dPartnerManagers.Add(this);
}

IPartnerManager::~IPartnerManager() // FUNCTION: SHH 0x106cb1d0
{

	int index;
	if (s_dPartnerManagers.FindItem(this, index))
		s_dPartnerManagers.Remove(index);

}

bool IPartnerManager::Init() // FUNCTION: SHH 0x106cb270
{
	if (!Parent::Init())
		return false;

	if (m_dFollowers.Length() == 0)
	{
		Warning(WARNING_LevelDesign, "IPartnerManager has no assigned followers.");
		return false;
	}

	if (!m_pLeader)
	{
		m_pLeader = rtti_cast<ICharacter>(TGO::GetPlayer());
		if (!m_pLeader)
		{
			Warning(WARNING_LevelDesign, "IPartnerManager has no assigned followers and the player could not be retrieved.");
			return false;
		}
	}

	if (!m_bEnabled)
		ClearLeaderForFollowers();

	for (unsigned int iCheckpoint = 0; iCheckpoint < m_dCheckpoints.Length(); ++iCheckpoint)
	{
		if (!m_dCheckpoints[iCheckpoint].Init())
			return false;
	}

	for (unsigned int iCPOuter = 0; iCPOuter < m_dCheckpoints.Length(); ++iCPOuter)
	{
		for (unsigned int iCPInner = iCPOuter + 1; iCPInner < m_dCheckpoints.Length(); ++iCPInner)
		{
			IPartnerCheckpoint* pCheckpoint1 = m_dCheckpoints[iCPOuter].m_pCheckpoint;
			IPartnerCheckpoint* pCheckpoint2 = m_dCheckpoints[iCPInner].m_pCheckpoint;

			TVector vBox1Corner1(-pCheckpoint1->GetDepth() * 0.5f, 0.0f, -pCheckpoint1->GetWidth() * 0.5f);
			TVector vBox1Corner2(pCheckpoint1->GetDepth() * 0.5f, pCheckpoint1->GetHeight(), pCheckpoint1->GetWidth() * 0.5f);
			TVector vBox2Corner1(-pCheckpoint2->GetDepth() * 0.5f, 0.0f, -pCheckpoint2->GetWidth() * 0.5f);
			TVector vBox2Corner2(pCheckpoint2->GetDepth() * 0.5f, pCheckpoint2->GetHeight(), pCheckpoint2->GetWidth() * 0.5f);

			vBox1Corner1 = pCheckpoint1->Mtx_GetWorld() * vBox1Corner1;
			vBox1Corner2 = pCheckpoint1->Mtx_GetWorld() * vBox1Corner2;
			vBox2Corner1 = pCheckpoint2->Mtx_GetWorld() * vBox2Corner1;
			vBox2Corner2 = pCheckpoint2->Mtx_GetWorld() * vBox2Corner2;

			TBoundBox bound1(vBox1Corner1, vBox1Corner2);
			TBoundBox bound2(vBox2Corner1, vBox2Corner2);
			if (bound1.CollidesWith(bound2, 0.0f))
			{
				Warning(WARNING_LevelDesign, TString("IPartnerCheckpoints %d and %d are overlapping.", pCheckpoint1->GetID(), pCheckpoint2->GetID()));
				break;
			}
		}
	}

	return true;
}


















void IPartnerManager::Tick(const TGTickParams& params) // FUNCTION: SHH 0x106cbc40
{
	Parent::Tick(params);

	if (m_bEnabled)
		AssignLeader(m_pLeader);
	else
		AssignLeader(0);

	if (m_dCheckpoints.Length() > 0)
		TickCheckpoints();
}











void IPartnerManager::TickCheckpoints() // FUNCTION: SHH 0x106cbcb0
{
	if (!m_bEnabled)
		return;




	UpdateLeaderCheckpointIndex();

	TCheckpointIndex idxCheckpoint = m_idxFollowersCurrent;



	if (m_idxLeaderCurrent < m_idxFollowersCurrent)
	{
		idxCheckpoint = m_idxLeaderCurrent;




		for (TCheckpointIndex i = m_idxFollowersCurrent; i >= m_idxLeaderCurrent; --i)
		{
			if (m_fUpdateRate == 0 && !m_dCheckpoints[i].m_pCheckpoint->AllowRetreat())
			{
				idxCheckpoint = i;
				break;
			}
		}
	}
	else
	{
		if (m_idxLeaderCurrent > m_idxFollowersCurrent)
		{
			idxCheckpoint = m_idxLeaderCurrent;
		}
	}


	UpdateFollowerCheckpointIndex(idxCheckpoint);
}

void IPartnerManager::UpdateLeaderCheckpointIndex() // FUNCTION: SHH 0x106cbdc0
{


	for (unsigned int i = 0; i < m_dCheckpoints.Length(); ++i)
	{
		if (m_dCheckpoints[i].IsInCheckpoint(m_pLeader))
		{
			m_idxLeaderPrevious = m_idxLeaderCurrent;
			m_idxLeaderCurrent = i;
			break;
		}
	}
}

void IPartnerManager::UpdateFollowerCheckpointIndex(int idxCheckpoint) // FUNCTION: SHH 0x106cbe60
{
	if (m_idxFollowersCurrent == idxCheckpoint)
	{
		if (m_fUpdateRate == 0.0f || TAITools::GetElapsedTime() < m_fNextFollowerUpdateTime)
		{
			return;
		}
		m_fNextFollowerUpdateTime = TAITools::GetElapsedTime() + m_fUpdateRate;
	}





	TTimerManager::PushTimer(__FILE__, __LINE__, "AI_UpdateFollowerCheckpoints");
	for (unsigned int iFollower = 0; iFollower < m_dFollowers.Length(); ++iFollower)
	{
		if (!TAITools::ObjectIsDead(m_dFollowers[iFollower]->GetID()))
		{
			TAI* pAI = m_dFollowers[iFollower]->GetAI();
			IContainmentRegion* pNewRegion = 0;
			if (idxCheckpoint != -1)
			{
				pNewRegion = m_dCheckpoints[idxCheckpoint].m_pCheckpoint;
			}
			else
			{
				pAI->GetBrain()->Set_SelectAction(true);
				continue;
			}

			TPartnerCheckpointInfo& checkPoint = m_dCheckpoints[idxCheckpoint];
			IPartnerCheckpoint* pCheckPointBound = checkPoint.m_pCheckpoint;

			if (m_idxFollowersCurrent != idxCheckpoint && m_idxFollowersCurrent != -1)
			{
				if (m_dCheckpoints[m_idxFollowersCurrent].m_pCheckpoint->ForcesContainment())
				{
					pAI->GetBrain()->Set_ContainmentRegion(0);
				}
			}

			TAIWMFact factQuery;
			factQuery.SetFactType(FACT_Task, 1.0f);
			factQuery.SetTaskType(TASK_UseHint, 1.0f);
			TAIWMFact* pFactTask = pAI->GetWorkingMemory()->FindWMFact(factQuery);

			bool bInCheckpoint = checkPoint.IsInCheckpoint(pAI->m_pCharacter);
			if (bInCheckpoint && !pCheckPointBound->SelectClosestHint())
			{
				bool bOverrideTask = false;
				if (pFactTask && pFactTask->IsSet(TAIWMFact::FACTMASK_TargetObject))
				{
					IAIHint* pHint = static_cast<IAIHint*>(TGO::GetObject(pFactTask->GetTargetObject(), false));
					if (pHint != checkPoint.m_pCheckpoint && !checkPoint.m_pCheckpoint->GetHintList().Contains(pHint))
					{
						pFactTask = 0;
						bOverrideTask = true;
					}
				}

				if (!bOverrideTask)
					continue;
			}

			IAIHint* pDelegate = 0;
			if (pFactTask && pFactTask->IsSet(TAIWMFact::FACTMASK_TargetObject) && !(pFactTask->GetFactFlags() & FLAG_Scripted))
			{
				if (pFactTask->GetTargetObject() != checkPoint.m_pCheckpoint->GetID() && IsPartnerTaskObject(pFactTask->GetTargetObject()))
				{
					pDelegate = pCheckPointBound->SelectDelegateHint(pAI, &m_pLeader->Mtx_GetPosition(), 0, false);
					if (pDelegate && pDelegate->GetID() != pFactTask->GetTargetObject())
					{
						IAIHint* pTaskHint = rtti_cast<IAIHint>(TGO::GetObject(pFactTask->GetTargetObject(), false));
						if (pTaskHint)
							pTaskHint->UnclaimHint(pAI);
						pAI->GetWorkingMemory()->ClearWMFact(pFactTask);
						pFactTask = 0;
					}
				}
			}

			if (!pFactTask)
			{
				IAIHint* pUseHint = pDelegate;
				if (!pDelegate)
				{
					pUseHint = pCheckPointBound->SelectDelegateHint(pAI, &m_pLeader->Mtx_GetPosition(), 0, false);
					if (!pUseHint)
						pUseHint = pNewRegion;
				}

				if (!pUseHint->IsClaimedBy(pAI))
				{
					if (pCheckPointBound->ForcesContainment())
					{
						pAI->GetBrain()->Set_ContainmentRegion(pNewRegion);
					}

					if (pAI->GetCurrentHint(false) != pUseHint)
					{
						if (!bInCheckpoint || !TAITools::DistanceWithinThreshold(pAI, pUseHint->Mtx_GetPosition(), pAI->GetPosition(), 96.0f))
						{
							if (pUseHint->IsTacticallyValid(pAI, 0, 0, (EAITacticsStrictnessLevel)1))
							{
								if (pUseHint->ClaimHint(pAI))
								{
									pAI->ProcOrder_UseHint(pUseHint->GetHintType(), TASK_UseHint, false, FLAG_None, pUseHint->GetID());








































									AI_DEBUG_MSG(0xffffffff, pAI, "\"Partner\"", TString("Partner: Assigned to hint %d", pUseHint ? pUseHint->id : 0));
									pAI->GetBrain()->Set_SelectAction(true);
								}
							}
						}
					}
				}
			}
		}
	}
	m_idxFollowersCurrent = idxCheckpoint;
	TTimerManager::PopTimer(__FILE__, __LINE__);
}
void IPartnerManager::Prop_Serialize() // FUNCTION: SHH 0x106cc790
{
	Parent::Prop_Serialize();


	GetClassScriptDef()->Prop_AddGrpList_("Checkpoints", m_dCheckpoints, 256, 0, __FILE__, __LINE__)->SetHelpText("Assign checkpoints to create linear partner progression.");
	GetClassScriptDef()->Prop_AddInstPtr("Leader", m_pLeader, 0)->SetHelpText("Assign the leader (leave blank to designate the player).");
	GetClassScriptDef()->Prop_AddInstPtrList("Followers", m_dFollowers, 256, 0)->SetHelpText("Assign all characters that should follow the player.");
	GetClassScriptDef()->Prop_AddBool("Enable Immediately", m_bEnabled, 0)->SetHelpText("If true, the IPartnerManager doesn't need to be triggered.  It will be enabled when the game starts.");
	TProperty* pProp = GetClassScriptDef()->Prop_AddFlt("Update Rate (Seconds)", m_fUpdateRate, 0, -1e38f, 1e38f);
	pProp->nSlayEdPropType = 2;
	pProp->SetHelpText("If non-zero, the partners will be updated to go to new positions inside the leader bound at this time."); }
void IPartnerManager::Trigger() // FUNCTION: SHH 0x106cc8f0
{
	Parent::Trigger();
	m_bEnabled = true;
}

void IPartnerManager::UnTrigger() // FUNCTION: SHH 0x106cc910
{
	Parent::UnTrigger();
	m_bEnabled = false;

	ClearLeaderForFollowers();
	UpdateFollowerCheckpointIndex(-1);
}

void IPartnerManager::ClearLeaderForFollowers() // FUNCTION: SHH 0x106cc940
{
	for (unsigned int i = 0; i < m_dFollowers.Length(); ++i)
	{
		ICharacter* pFollower = m_dFollowers[i];
		if (pFollower)
		{
			pFollower->GetAI()->GetBrain()->Set_Leader(0);
		}
	}
}

bool IPartnerManager::IsPartnerTaskObject(unsigned int hObject) // FUNCTION: SHH 0x106cc9d0
{
	for (unsigned int i = 0; i < m_dCheckpoints.Length(); ++i)
	{
		TPartnerCheckpointInfo& info = m_dCheckpoints[i];

		if (info.m_pCheckpoint && info.m_pCheckpoint->GetID() == hObject)
		{
			return true;
		}





		if (info.m_pCheckpoint)
		{
			const TArray<IInstancePtr<IAIHint> >& dHints = info.m_pCheckpoint->GetHintList();
			for (unsigned int j = 0; j < dHints.Length(); ++j)
			{
				if (dHints[j]->GetID() == hObject)
					return true;
			}
		}
	}



	return false;
}

void IPartnerManager::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x106ccb00
{
	IObject* pFrom = this;
	for (unsigned int iCheckpoint = 0; iCheckpoint < m_dCheckpoints.Length(); ++iCheckpoint)
	{
		if (m_dCheckpoints[iCheckpoint].m_pCheckpoint)
		{
			TPartnerCheckpointInfo& checkPoint = m_dCheckpoints[iCheckpoint];
			dList.Add(new TInstRenderDataLink(pFrom, static_cast<IPartnerCheckpoint*>(m_dCheckpoints[iCheckpoint].m_pCheckpoint), TRGB(1.0f, 1.0f, 0.0f), true, 1.0f, false));
			pFrom = checkPoint.m_pCheckpoint;

			TArray<IInstancePtr<IAIHint> >& dHintList = m_dCheckpoints[iCheckpoint].m_pCheckpoint->GetHintList();
			for (unsigned int iHint = 0; iHint < dHintList.Length(); ++iHint)
			{
				dList.Add(new TInstRenderDataLink(pFrom, dHintList[iHint], TRGB(0.0f, 1.0f, 1.0f), true, 1.0f, false));
			}

			if (m_fUpdateRate > 0.0f)
				checkPoint.m_pCheckpoint->m_bAllowRetreat = false;
		}
	}

	Parent::SlayEd_QueryDrawInfo(dList);
}


void IPartnerManager::AssignLeader(ICharacter* pLeader) // FUNCTION: SHH 0x106ccf40
{


	unsigned int hLeader = pLeader ? pLeader->GetID() : 0;
	for (unsigned int i = 0; i < m_dFollowers.Length(); ++i)
	{
		ICharacter* pFollower = m_dFollowers[i];
		if (pFollower && hLeader)
		{
			pFollower->GetAI()->GetBrain()->Set_Leader(hLeader);
		}
	}





	if (pLeader && pLeader->GetAI() && m_dFollowers.Length() > 0)
	{
		pLeader->GetAI()->GetBrain()->Set_PrimaryPartner(m_dFollowers[0]->GetID());
	}
	else if (pLeader)
	{
		pLeader->GetAI()->GetBrain()->Set_PrimaryPartner(0);
	}
}

const char* IPartnerManager::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x106cd0a0
{
	return "PartnerManager";
}











struct TArchive;
struct TProperty;
struct TRTTI;

struct IPartnerManager;
struct IAIHint;
struct TPartnerCheckpointInfo;

// FUNCTION: SHH 0x106cdf40 ?Add@?$TArray@PAUIPartnerManager@@@@QAEHABQAUIPartnerManager@@@Z
// FUNCTION: SHH 0x106ce0a0 ?Remove@?$TArray@PAUIPartnerManager@@@@QAE_NH@Z
// FUNCTION: SHH 0x106ce110 ?FindItem@?$TArray@PAUIPartnerManager@@@@QBE_NABQAUIPartnerManager@@AAH@Z
// FUNCTION: SHH 0x106ce3d0 ?Erase@?$TArray@PAUIPartnerManager@@@@QAEXPAPAUIPartnerManager@@0@Z
// FUNCTION: SHH 0x106ce4b0 ?Expand@?$TArray@PAUIPartnerManager@@@@AAEXH@Z
// FUNCTION: SHH 0x106ce550 ?MoveToNewBuffer@?$TArray@PAUIPartnerManager@@@@AAEXXZ
// FUNCTION: SHH 0x106cf860 ?SetAllocLength@?$TArray@PAUIPartnerManager@@@@QAEXH@Z
// FUNCTION: SHH 0x106cfa10 ?Allocate@?$TArray@PAUIPartnerManager@@@@CAPAPAUIPartnerManager@@H@Z
// FUNCTION: SHH 0x106d03a0 ??0?$TArray@PAUIPartnerManager@@@@QAE@XZ
// FUNCTION: SHH 0x106d0420 ?OnHeapSwitch@?$TArray@PAUIPartnerManager@@@@UAEXXZ
// FUNCTION: SHH 0x106d0460 ?OnHeapReset@?$TArray@PAUIPartnerManager@@@@UAEXXZ
// FUNCTION: SHH 0x106d0520 ??_E?$TArray@PAUIPartnerManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106d0560 ??1?$TArray@PAUIPartnerManager@@@@UAE@XZ

template int TArray<IPartnerManager*>::Add(IPartnerManager* const&);
template bool TArray<IPartnerManager*>::Remove(int);
template bool TArray<IPartnerManager*>::FindItem(IPartnerManager* const&, int&)const ;
template void TArray<IPartnerManager*>::Erase(IPartnerManager**, IPartnerManager**);
template void TArray<IPartnerManager*>::Expand(int);
template void TArray<IPartnerManager*>::MoveToNewBuffer();
template void TArray<IPartnerManager*>::SetAllocLength(int);
template IPartnerManager** TArray<IPartnerManager*>::Allocate(int);
template TArray<IPartnerManager*>::TArray();
template void TArray<IPartnerManager*>::OnHeapSwitch();
template void TArray<IPartnerManager*>::OnHeapReset();
template TArray<IPartnerManager*>::~TArray();
// FUNCTION: SHH 0x106ce600 ?At@?$TArray@U?$IInstancePtr@UIAIHint@@@@@@QBEABU?$IInstancePtr@UIAIHint@@@@H@Z
template IInstancePtr<IAIHint> const& TArray<IInstancePtr<IAIHint> >::At(int)const ;
// FUNCTION: SHH 0x106cdcb0 ??0?$TArray@UTPartnerCheckpointInfo@@@@QAE@XZ
template TArray<TPartnerCheckpointInfo>::TArray();
// FUNCTION: SHH 0x106cdd30 ??1?$TArray@UTPartnerCheckpointInfo@@@@UAE@XZ
template TArray<TPartnerCheckpointInfo>::~TArray();
// FUNCTION: SHH 0x106cde30 ?OnHeapSwitch@?$TArray@UTPartnerCheckpointInfo@@@@UAEXXZ
template void TArray<TPartnerCheckpointInfo>::OnHeapSwitch();
// FUNCTION: SHH 0x106cde70 ?OnHeapReset@?$TArray@UTPartnerCheckpointInfo@@@@UAEXXZ
template void TArray<TPartnerCheckpointInfo>::OnHeapReset();
// FUNCTION: SHH 0x106ce280 ?At@?$TArray@UTPartnerCheckpointInfo@@@@QAEAAUTPartnerCheckpointInfo@@H@Z
template TPartnerCheckpointInfo& TArray<TPartnerCheckpointInfo>::At(int);
// FUNCTION: SHH 0x106ce370 ??$Destroy@PAUTPartnerCheckpointInfo@@@opt@@YAXPAUTPartnerCheckpointInfo@@0@Z
template void opt::Destroy<TPartnerCheckpointInfo*>(TPartnerCheckpointInfo*, TPartnerCheckpointInfo*);
// FUNCTION: SHH 0x106cf7f0 ?Remove@?$TArray@UTPartnerCheckpointInfo@@@@QAE_NH@Z
template bool TArray<TPartnerCheckpointInfo>::Remove(int);
// FUNCTION: SHH 0x106cfad0 ?Erase@?$TArray@UTPartnerCheckpointInfo@@@@QAEXPAUTPartnerCheckpointInfo@@0@Z
template void TArray<TPartnerCheckpointInfo>::Erase(TPartnerCheckpointInfo*, TPartnerCheckpointInfo*);
// FUNCTION: SHH 0x106cfbb0 ?Expand@?$TArray@UTPartnerCheckpointInfo@@@@AAEXH@Z
template void TArray<TPartnerCheckpointInfo>::Expand(int);
// FUNCTION: SHH 0x106cff00 ?Allocate@?$TArray@UTPartnerCheckpointInfo@@@@CAPAUTPartnerCheckpointInfo@@H@Z
template TPartnerCheckpointInfo* TArray<TPartnerCheckpointInfo>::Allocate(int);
// FUNCTION: SHH 0x106ce240 ??_E?$TArray@UTPartnerCheckpointInfo@@@@UAEPAXI@Z

// FUNCTION: SHH 0x106cea00 ??1?$TProperty_GroupList@UTPartnerCheckpointInfo@@@@UAE@XZ
template TProperty_GroupList<TPartnerCheckpointInfo>::~TProperty_GroupList();
// FUNCTION: SHH 0x106cea20 ?GetTypeInfo@?$TProperty_GroupList@UTPartnerCheckpointInfo@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TPartnerCheckpointInfo>::GetTypeInfo()const ;
// FUNCTION: SHH 0x106cea50 ?IsTypeOf@?$TProperty_GroupList@UTPartnerCheckpointInfo@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TPartnerCheckpointInfo>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x106cead0 ?GetParentTypeInfo@?$TProperty_GroupList@UTPartnerCheckpointInfo@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TPartnerCheckpointInfo>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x106ceb00 ?GetTypeName@?$TProperty_GroupList@UTPartnerCheckpointInfo@@@@UAEPBDXZ
template char const* TProperty_GroupList<TPartnerCheckpointInfo>::GetTypeName();
// FUNCTION: SHH 0x106ceb20 ?NewProperty@?$TProperty_GroupList@UTPartnerCheckpointInfo@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TPartnerCheckpointInfo>::NewProperty()const ;
// FUNCTION: SHH 0x106cec00 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTPartnerCheckpointInfo@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TPartnerCheckpointInfo>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x106cec30 ?GetValue@?$TProperty_GroupList@UTPartnerCheckpointInfo@@@@UBEPAUTPartnerCheckpointInfo@@QAXF@Z
template TPartnerCheckpointInfo* TProperty_GroupList<TPartnerCheckpointInfo>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x106cecd0 ?SetValue@?$TProperty_GroupList@UTPartnerCheckpointInfo@@@@UAEXPAXABQAUTPartnerCheckpointInfo@@F@Z
template void TProperty_GroupList<TPartnerCheckpointInfo>::SetValue(void*, TPartnerCheckpointInfo* const&, short);
// FUNCTION: SHH 0x106cedc0 ?SerializeList@?$TProperty_GroupList@UTPartnerCheckpointInfo@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TPartnerCheckpointInfo>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x106ceef0 ?SerializeItem@?$TProperty_GroupList@UTPartnerCheckpointInfo@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TPartnerCheckpointInfo>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x106cef50 ?ConstrainItem@?$TProperty_GroupList@UTPartnerCheckpointInfo@@@@MAEXPAXF@Z
template void TProperty_GroupList<TPartnerCheckpointInfo>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x106cef90 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTPartnerCheckpointInfo@@@@UTPartnerCheckpointInfo@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TPartnerCheckpointInfo>, TPartnerCheckpointInfo, TProperty_GroupInterface, TPartnerCheckpointInfo*>::NewProperty()const ;
// FUNCTION: SHH 0x106cf040 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTPartnerCheckpointInfo@@@@UTPartnerCheckpointInfo@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TPartnerCheckpointInfo>, TPartnerCheckpointInfo, TProperty_GroupInterface, TPartnerCheckpointInfo*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x106cf100 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTPartnerCheckpointInfo@@@@UTPartnerCheckpointInfo@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TPartnerCheckpointInfo>, TPartnerCheckpointInfo, TProperty_GroupInterface, TPartnerCheckpointInfo*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x106cf140 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTPartnerCheckpointInfo@@@@UTPartnerCheckpointInfo@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TPartnerCheckpointInfo>, TPartnerCheckpointInfo, TProperty_GroupInterface, TPartnerCheckpointInfo*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x106cf180 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTPartnerCheckpointInfo@@@@UTPartnerCheckpointInfo@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TPartnerCheckpointInfo>, TPartnerCheckpointInfo, TProperty_GroupInterface, TPartnerCheckpointInfo*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x106cf1e0 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTPartnerCheckpointInfo@@@@UTPartnerCheckpointInfo@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TPartnerCheckpointInfo>, TPartnerCheckpointInfo, TProperty_GroupInterface, TPartnerCheckpointInfo*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x106cf260 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTPartnerCheckpointInfo@@@@UTPartnerCheckpointInfo@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TPartnerCheckpointInfo>, TPartnerCheckpointInfo, TProperty_GroupInterface, TPartnerCheckpointInfo*>::Constrain(void*, short);
// FUNCTION: SHH 0x106cf310 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTPartnerCheckpointInfo@@@@UTPartnerCheckpointInfo@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTPartnerCheckpointInfo@@@@QAX@Z
template TArray<TPartnerCheckpointInfo>& TPropertyTemplateBase<TProperty_GroupList<TPartnerCheckpointInfo>, TPartnerCheckpointInfo, TProperty_GroupInterface, TPartnerCheckpointInfo*>::GetList(void* const)const ;
// FUNCTION: SHH 0x106cf370 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTPartnerCheckpointInfo@@@@UTPartnerCheckpointInfo@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTPartnerCheckpointInfo@@QAXF@Z
template TPartnerCheckpointInfo& TPropertyTemplateBase<TProperty_GroupList<TPartnerCheckpointInfo>, TPartnerCheckpointInfo, TProperty_GroupInterface, TPartnerCheckpointInfo*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x106cf430 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTPartnerCheckpointInfo@@@@UTPartnerCheckpointInfo@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TPartnerCheckpointInfo>, TPartnerCheckpointInfo, TProperty_GroupInterface, TPartnerCheckpointInfo*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x106cfa60 ??$rtti_cast@U?$TProperty_GroupList@UTPartnerCheckpointInfo@@@@@@YAPAU?$TProperty_GroupList@UTPartnerCheckpointInfo@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TPartnerCheckpointInfo>* rtti_cast<TProperty_GroupList<TPartnerCheckpointInfo> >(TRTTI*);
// FUNCTION: SHH 0x106cf4b0 ??_E?$TProperty_GroupList@UTPartnerCheckpointInfo@@@@UAEPAXI@Z

// FUNCTION: SHH 0x106cf530 ?SetLength@?$TArray@UTPartnerCheckpointInfo@@@@QAEXHABUTPartnerCheckpointInfo@@@Z
template void TArray<TPartnerCheckpointInfo>::SetLength(int, TPartnerCheckpointInfo const&);
// FUNCTION: SHH 0x106cf640 ?Add@?$TArray@UTPartnerCheckpointInfo@@@@QAEHABUTPartnerCheckpointInfo@@@Z
template int TArray<TPartnerCheckpointInfo>::Add(TPartnerCheckpointInfo const&);
// FUNCTION: SHH 0x106cfc50 ?MoveToNewBuffer@?$TArray@UTPartnerCheckpointInfo@@@@AAEXXZ
template void TArray<TPartnerCheckpointInfo>::MoveToNewBuffer();
// FUNCTION: SHH 0x106cfd30 ?SetAllocLength@?$TArray@UTPartnerCheckpointInfo@@@@QAEXH@Z
template void TArray<TPartnerCheckpointInfo>::SetAllocLength(int);

// FUNCTION: SHH 0x106d0000 ?CreateInstance@?$TScriptDefTemplate@UIPartnerManager@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x106d0180 ?GetTypeInfo@?$TScriptDefTemplate@UIPartnerManager@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x106d01b0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIPartnerManager@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x106d0350 ??_E?$TScriptDefTemplate@UIPartnerManager@@@@UAEPAXI@Z

// FUNCTION: SHH 0x106cda10 ??_EIPartnerManager@@UAEPAXI@Z
// FUNCTION: SHH 0x106cf4f0 ??_E?$TPropertyTemplateBase@U?$TProperty_GroupList@UTPartnerCheckpointInfo@@@@UTPartnerCheckpointInfo@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x106cff50 ??$Move@PAUTPartnerCheckpointInfo@@PAU1@@opt@@YAXPAUTPartnerCheckpointInfo@@00@Z
// FUNCTION: SHH 0x106ce180 ??$Prop_AddInstPtr@UIPartnerCheckpoint@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UIPartnerCheckpoint@@@@G@Z
template TProperty* TScriptDef::Prop_AddInstPtr<IPartnerCheckpoint>(const char*, IInstancePtr<IPartnerCheckpoint>&, unsigned short);
// FUNCTION: SHH 0x106ce6f0 ??$Prop_AddGrpList__@UTPartnerCheckpointInfo@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTPartnerCheckpointInfo@@@@FG0H@Z
template TProperty* TPropertySystem::Prop_AddGrpList__<TPartnerCheckpointInfo, TScriptDef>(const char*, TArray<TPartnerCheckpointInfo>&, short, unsigned short, const char*, int);
