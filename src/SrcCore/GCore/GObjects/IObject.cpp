// include: c:\slayer\PC
#include <Slayer\standard\TPropertySystem.h>
#include "StdDynArray.hpp"
#include "../IInstancePtr.hpp"
#include "IObject.h"
#include "ISectorInfo.h"
#include "IStreamGroup.h"
#include "IEnabler.h"
#include "ILightEffectsManager.h"
#include "IInstance.h"
#include "StdHash.h"
#include "InstanceManager.h"
#include "TProperty.h"
#include "StdRTTI.h"
#include "GO.h"
#include "GOTypes.h"
#include "TCinematics.h"
#include "TCinematic.h"
#include <InstanceProperties.hpp>
#include "../gameexec.h"
#include "../Manager_Object.h"
#include "ICharacter.h"
#include "DialogueEngine.h"
#include "TNavMeshOccupier.h"
#include "../../GMesh/GMMesh.h"
#include "../../GMesh/GMAttachment.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/rndModel.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../GHavokPhysics/HavokCollisionSystem.h"
#include "../../GHavokPhysics/HavokRigidBody.h"
#include "../../GHavokPhysics/HavokPhantom.h"
#include "GPhysicsInterface.h"
#include "ILetterBox.h"
#include "ILevelProperties.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/RndModel.hpp"
#include "../../../Slayer/StdGlobal/StdGlobalStream.h"
#include "ICinematicsManager.h"
#include <string.h>
#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "../../../Slayer/Engine/eGraphics/Helpers/RndFont.h"
#include "../../../Slayer/Engine/eGraphics/Scene/RndCamera.hpp"
struct TBindSectorChild
{
	TArray<IObject*> dChild;
};

// IObject::m_triggerFlags bits; the names follow the "Trigger Flags" property labels in Prop_Serialize.
enum
{
	TriggerToggles = 0x1,
	TriggerOnlyOnce = 0x2,
	IgnoreUnTriggers = 0x4,
	ApplyUnTrigger = 0x8,
	CinematicTrigger = 0x10,
	TriggerAtStartup = 0x20,
	IgnoreTriggerLoops = 0x40,
};

// The nUpdateTypes bit for parent and child links (IsInstanceRef, UpdateInstanceRef, AccumulateInstanceRef, UpdateIDLinks).
enum { UpdateHierarchy = 0x10000 };
















































































INSTANCE_IMPLEMENT(IObject, IInstance) // FUNCTION: SHH 0x10339370 // FUNCTION: SHH 0x10339380 // FUNCTION: SHH 0x10339390 // FUNCTION: SHH 0x103393a0 // FUNCTION: SHH 0x103393b0



































































































TObjectTickData::TObjectTickData() // FUNCTION: SHH 0x10339ca0
{
	m_instantaniousVelocity.Zero();
	m_averagevelocity.Zero();
	m_oldLocation.Zero();
	m_oldLocation.x = 1.0e38f;
}

IObject::~IObject() // FUNCTION: SHH 0x10339d60
{
	GetScriptDef()->Object_Remove(this);

	delete m_bindSector;

	if (TGO::GetObject(id, false))
	{
		TGO::Hier_FreeChildren(this);

		TGO::Hier_SetParent(0, this);
	}

	if (!TGO::RunningEditor())
	{
		TDialogueEngine* pDialogueEngine = TGO::Interface_DialogueEngine();
		if (pDialogueEngine)
		{
			pDialogueEngine->NoteActorDestroyed(this);
		}
	}

	if (m_pCinematics)
	{
		if (TGO::RunningEditor() || this != TGO::GetPlayer())
		{
			delete m_pCinematics;
			m_pCinematics = 0;
		}
	}

	delete m_pObjectTickData;

	delete m_pMatrixRelativeToParent;
	m_pMatrixRelativeToParent = 0;

	if (m_pNavMeshBlocker)
	{
		TTimerManager::PushTimer(__FILE__, __LINE__, "NavMeshBlocker_Unblock");

		m_pNavMeshBlocker->UnBlockNavMesh(this);
		m_pNavMeshBlocker->UnregisterBlocker();
		TTimerManager::PopTimer(__FILE__, __LINE__);
		delete m_pNavMeshBlocker;
		m_pNavMeshBlocker = 0;
	}
}


void IObject::Set_FadeOpacity(float opacity, TArray<IObject *>* pdLinkedObjects) // FUNCTION: SHH 0x1033a100
{
	if (pdLinkedObjects)
	{

		for (unsigned int i = 0, nObjects = m_dLinkedFadingObjects.Length(); i < nObjects; i++)
		{

			IObject* pObject = TGO::GetObject((int)m_dLinkedFadingObjects[i].GetPtr(), false);
			if (pObject && !pdLinkedObjects->Contains(pObject))
			{
				pdLinkedObjects->Add(pObject);


				pObject->Set_FadeOpacity(opacity, pdLinkedObjects);
			}
		}
	}

	m_fadeOpacity = opacity;
}

void IObject::Object_Add() // FUNCTION: SHH 0x1033a1c0
{
	GetScriptDef()->Object_Add(this);
}

void IObject::Object_Remove() // FUNCTION: SHH 0x1033a200
{
	if (!Mem_DataIsInGlobalHeap(m_pObjectTickData))
	{
		delete m_pObjectTickData;
		m_pObjectTickData = 0;
	}
}

void IObject::Object_QueryList(TArray<IObject*>& aObjectList, bool bIncludeChildren) // FUNCTION: SHH 0x1033a250
{
	GetScriptDef()->Object_QueryList(aObjectList, bIncludeChildren);
}

void IObject::Object_QueryList(TArray<IObject*>& aObjectList, TTypeInfoPrim runTimeTypeID, bool bIncludeChildren) // FUNCTION: SHH 0x1033a290
{
	TScriptDef* pDef = TInstanceManager::FindScriptDef(runTimeTypeID);
	if (!pDef)
	{
		return;
	}
	pDef->Object_QueryList(aObjectList, bIncludeChildren);
}
void IObject::Object_QueryList(TArray<IObject *>& aObjectList, TScriptDef* pDef, bool bIncludeChildren) // FUNCTION: SHH 0x1033a2e0
{
	ASSERT(pDef);
	pDef->Object_QueryList(aObjectList, bIncludeChildren);
}

void IObject::SetManagerFlags(unsigned int newManagerFlags) // FUNCTION: SHH 0x1033a330
{
	managerFlags = newManagerFlags;
	TGO::Object_UpdateManagerFlags(this, false);
}


TGMMesh* IObject::Mesh() // FUNCTION: SHH 0x1033a360
{
	TGMMeshSpec* spec = 0;
	TGMMesh* mesh = 0;
	Mesh_Get(spec, mesh);
	return mesh;
}























void IObject::SlayEd_Transform(TMatrix4x4& tm) // FUNCTION: SHH 0x1033abb0
{
	if (m_bTransformCinematics && m_pCinematics)
		m_pCinematics->Transform(tm);
}































bool IObject::InitRequest() // FUNCTION: SHH 0x1033ada0
{
	return Init();
}











































































void IObject::SetRenderEnabled(bool value) // FUNCTION: SHH 0x1033b040
{
	TGMMesh* pMesh = Mesh();
	if (pMesh && pMesh->m_pModel.IsPtrValid())
		pMesh->m_pModel->SetVisible(value);
}


void IObject::InitInLevel() // FUNCTION: SHH 0x1033b0f0
{
	if (m_pCinematics) m_pCinematics->InitInLevel();

	if (m_pNavMeshBlocker)
	{


		m_pNavMeshBlocker->Reset();

		m_pNavMeshBlocker->Tick(this);
	}
	for (unsigned int i = 0, nEffects = m_dLightEffects.Length(); i < nEffects; i++)
	{




		m_dLightEffects[i].m_pObject = this;

		m_dLightEffects[i].Init();
	}
}

void IObject::PreFirstFrame() // FUNCTION: SHH 0x1033b1e0
{
	if ((m_triggerFlags & TriggerAtStartup) && IStandard->base.pIF->pStaticParams->checkpoint == -1) SendTrigger(this, false);
}


void IObject::ResetIntoNewLevel() // FUNCTION: SHH 0x1033b230
{
	m_dTouching.Clear();
}










































































































void IObject::XML_Serialize(InstanceTemplates::TXMLPropertyTemplate& t) // STUB: SHH 0x1033bbc0 // Retail reserves the frame for the inline AddProp template even though both calls remain out of line.
{
	t.AddProp("GravityScale", m_scaleGravity);
	t.AddProp("CanSleep", m_bCanSleep);
}



void IObject::Script_Setup() // FUNCTION: SHH 0x1033bc00
{
}

















































































void IObject::GatherSequences(TSequenceUsageTracker* pUsageTracker) // FUNCTION: SHH 0x1033c430
{
}

void IObject::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x1033c440
{
	IInstance::Serialize(aArchive);
	SerializeHierarchy(aArchive);
	aArchive.IsReading();
}





void IObject::SerializeProperties(TArchive& aArchive) // FUNCTION: SHH 0x1033c480
{
	Mem_PushCategory("Serialized Properties", MEMORYGROUP_PROGRAMMING);

	IInstance::SerializeProperties(aArchive);

	if (aArchive.version >= 0x42002 && aArchive.IsReading() && m_pCinematics)
	{
		m_pCinematics->Init(this);
	}







	Mem_PopCategory("Serialized Properties");
}

void IObject::SerializeHierarchy(TArchive& aArchive) // FUNCTION: SHH 0x1033c500
{
	if (aArchive.version > 0x42004)
	{
		if (aArchive.IsReading())
		{
			aArchive << (TArray<int>&)m_dChildren;
		}
		else
		{
			TArray<int> aIDList;
			for (int i = 0, n = m_dChildren.Length(); i < n; i++)
			{
				IObject* pChild = m_dChildren[i];
				if (pChild)
					aIDList.Add(pChild->GetID());
			}
			aArchive << aIDList;
		}
	}
}


























































































































void IObject::FixupInstancePtrs() // FUNCTION: SHH 0x1033cae0
{
	IInstance::FixupInstancePtrs();
}










































bool IObject::IsInstanceRef(IInstance* pInstance, unsigned int nUpdateTypes) // STUB: SHH 0x1033cd10 // Retail initializes another local before testing the hierarchy.
{
	bool bIsRef = false;
	if (nUpdateTypes & UpdateHierarchy)
	{
		if (m_pParent.GetPtr() == pInstance || Hier_IsChild(rtti_cast<IObject>(pInstance)))
		{
			bIsRef = true;
		}
	}
	return bIsRef || IInstance::IsInstanceRef(pInstance, nUpdateTypes);
}



void IObject::UpdateInstanceRef(IInstance* pInstanceOld, IInstance* pInstanceNew, unsigned int nUpdateTypes) // FUNCTION: SHH 0x1033cda0
{
	if (nUpdateTypes & UpdateHierarchy)
	{
		for (int i = m_dChildren.Length() - 1; i >= 0; i--)
		{
			if (m_dChildren[i] == pInstanceOld)
			{
				ASSERT(rtti_cast<IObject>(pInstanceOld));
				rtti_cast<IObject>(pInstanceOld)->Hier_SetParent(0);

				if (pInstanceNew)
				{
					ASSERT(rtti_cast<IObject>(pInstanceNew));
					rtti_cast<IObject>(pInstanceNew)->Hier_SetParent(this);
				}
			}
		}

		if (m_pParent == pInstanceOld)
		{
			Hier_SetParent(rtti_cast<IObject>(pInstanceNew));
		}
	}

	IInstance::UpdateInstanceRef(pInstanceOld, pInstanceNew, nUpdateTypes);
}

void IObject::AccumulateInstanceRef(TArray<IInstance *>& aInstanceArray, unsigned int nUpdateTypes) // FUNCTION: SHH 0x1033cf00
{
	if (nUpdateTypes & UpdateHierarchy)
	{
		for (int i = 0, n = m_dChildren.Length(); i < n; i++)
		{
			aInstanceArray.Add(m_dChildren[i]);
		}

		aInstanceArray.Add(m_pParent);
	}

	IInstance::AccumulateInstanceRef(aInstanceArray, nUpdateTypes);
}

float IObject::QueryRenderAlpha(bool applyNearFade) // FUNCTION: SHH 0x1033cfb0
{
	float alpha = m_ambient.a;

	if (!TGO::Cine_IsCutsceneRunning() && applyNearFade && !static_cast<ILetterBox*>(ILetterBox::GetSingleton())->IsClosed() && this == TGO::GetPlayer())
		alpha = !IStandard->base.pIF->pDynamicParams->drawCharFade ? 1.0f : Render_ComputeAlphaFadeDistance(TGO::GetCamera()->Mtx_GetWorld());

	ILevelProperties* pLevelProperties = ILevelProperties::GetGlobalInstance();

	if (pLevelProperties && !pLevelProperties->m_allowCharFade)
		alpha = 1.0f;


	if (m_pCinematics && Cine_IsPlaying())
		alpha = m_pCinematics->GetCurrentCinematic()->GetAlpha(m_pCinematics->GetTime());

	return alpha;
}
float IObject::CinematicsAlpha() // FUNCTION: SHH 0x1033d0d0
{
	if (m_pCinematics != 0 && Cine_IsPlaying())
		return m_pCinematics->GetCurrentCinematic()->GetAlpha(m_pCinematics->GetTime());
	return 1.0f;
}



















void IObject::Trigger() // FUNCTION: SHH 0x1033d140
{
}

void IObject::UnTrigger() // FUNCTION: SHH 0x1033d150
{
}




































































































































void IObject::Ghost() // FUNCTION: SHH 0x1033d6a0
{
	if (Ghosted()) return;




	if (m_physicsRep)
		GetPhysics()->EnableAllCollision(false);

	m_ghosted = true;

	SetRenderEnabled(false);

	Set_TickDisabled();

	for (unsigned int i = 0, nEffects = m_dLightEffects.Length(); i < nEffects; i++)
		m_dLightEffects[i].Ghost();

	if (m_pNavMeshBlocker)
		m_pNavMeshBlocker->UnBlockNavMesh(this);
}

void IObject::UnGhost() // FUNCTION: SHH 0x1033d770
{
	if (!Ghosted()) return;






	m_ghosted = false;
	if (m_physicsRep && !(managerFlags & MANAGERFLAG_UNK100))
	{

		GetPhysics()->EnableAllCollision(true);
	}
	if (IStandard->base.pIF->pStaticParams)
		SetRenderEnabled(TGO::RenderEnabled(this));
	else
		SetRenderEnabled(true);

	Set_TickDisabled();


	SetupNavMeshOccupier();

	for (unsigned int i = 0, nEffects = m_dLightEffects.Length(); i < nEffects; i++)
		m_dLightEffects[i].UnGhost();
}






































































































































































































































bool IObject::SendTrigger(IObject* pObject, bool unTrigger) // FUNCTION: SHH 0x1033e470
{
	if (!pObject) return false;
	return GlobalSendTrigger(pObject, unTrigger, this, (m_triggerFlags & CinematicTrigger) != 0,
		&m_strTargetCinematicSequence, m_bCinematicTriggerRelative);
}


bool IObject::EnablerEnabled() const // FUNCTION: SHH 0x1033e4c0
{
	return !m_pEnabler || m_pEnabler->EnabledState();
}





















void IObject::InstantKill(IObject* pAttacker) // FUNCTION: SHH 0x1033e530
{
	TGO::Object_Destroy(this, pAttacker, TGDamage(), false);
}
bool IObject::Sleep_AttemptToSleep() // FUNCTION: SHH 0x1033e560
{
	return true;
}
void IObject::Sleep_Allow(bool bAllow) // FUNCTION: SHH 0x1033e570
{
	if (bAllow)
		m_sleepData.neverSleep = false;
	else
	{
		m_sleepData.neverSleep = true;
		Sleep_Set(false);
	}
}

void IObject::Sleep_Set(bool bSleep) // FUNCTION: SHH 0x1033e5b0
{
	// The PC build forces objects awake regardless of the requested sleep state.
	bSleep = false;
	if (bSleep == m_sleepData.asleep)
		return;
	m_sleepData.asleep = bSleep;
	if (gGame)
		gGame->m_pManagerObject->AddToDirtySectorList(this);
}

bool IObject::Cine_IsEventTypeSupported(int nType) // FUNCTION: SHH 0x1033e600
{
	switch (nType)
	{
	case 1001:
	case 1002:
	case 1005:
	case 1008:
	case 1009:
	case 20001:
	case 20002:
		return true;
	}
	return false;
}


bool IObject::Cine_Select(const TString& desc) // FUNCTION: SHH 0x1033e660
{
	bool bSelected = false;
	if (m_pCinematics)
		bSelected = Cine_Select(m_pCinematics->Find(*desc));
	return bSelected;
}





bool IObject::Cine_Select(int nIndex) // FUNCTION: SHH 0x1033e6b0
{
	bool bSelected = false;
	if (m_pCinematics)
	{
		bSelected = m_pCinematics->IsCinematicValid(nIndex);
		if (bSelected)
			m_pCinematics->SetCurrentCinematic(nIndex);
	}
	return bSelected;
}






void IObject::Cine_ResetTime() // FUNCTION: SHH 0x1033e710
{
	if (m_pCinematics)
		m_pCinematics->SetTime(0.0f);
}




void IObject::Cine_CalculateDeltaMatrix(TMatrix4* pDeltaMatrix, float fElapsed) // FUNCTION: SHH 0x1033e740
{
	if (m_pCinematics && m_pCinematics->IsTransformationApplicable())
	{

		float fNewTime = m_pCinematics->GetTime() + m_pCinematics->GetTimeScale() * fElapsed;
		TMatrix4 tmBefore = Mtx_GetKeyframeWorld();
		TMatrix4 after = Mtx_GetKeyframeWorld(fNewTime);
		TMatrix4 beforeInverse;
		Matrix4Inverse(&beforeInverse, &tmBefore);
		*pDeltaMatrix = beforeInverse * after;
	}
	else
		pDeltaMatrix->Identity();
}
































































































































bool IObject::Cine_IsPlaying() // FUNCTION: SHH 0x1033ee60
{
	return m_pCinematics != 0 && m_nCineState != 0;
}

bool IObject::Cine_IsOnSpline() // FUNCTION: SHH 0x1033eea0
{
	return Cine_IsPlaying() && m_pCinematics && m_pCinematics->IsTransformationApplicable();
}

bool IObject::Cine_SetTimeScale(float fScale) // FUNCTION: SHH 0x1033ef00
{


	bool bResult = false;

	if (m_pCinematics)
	{
		char num[64];
		char buf[256] = "SetTimeScale ";

		strcat(buf, FToA(fScale, num, 2));

		static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->_LogObjEvent(buf, this, TCineEventInfo::CE_Adjust);
		m_pCinematics->SetTimeScale(fScale);
		bResult = true;
	}
	return bResult;
}

float IObject::Cine_GetTimeScale() // FUNCTION: SHH 0x1033f080
{
	float fTimeScale = 0.0f;
	if (m_pCinematics)
		fTimeScale = m_pCinematics->GetTimeScale();
	return fTimeScale;
}





float IObject::Cine_GetTime() // FUNCTION: SHH 0x1033f0c0
{
	return m_pCinematics ? m_pCinematics->GetTime() : 0.0f;
}

bool IObject::Cine_SetTime(float fTime) // FUNCTION: SHH 0x1033f100
{


	bool bResult = false;

	if (m_pCinematics)
	{
		char num[64];
		char buf[256] = "SetTime ";

		strcat(buf, FToA(fTime, num, 2));

		static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->_LogObjEvent(buf, this, TCineEventInfo::CE_Adjust);
		m_pCinematics->SetTime(fTime);
		bResult = true;
	}
	return bResult;
}

float IObject::Cine_GetLastEventTime() // FUNCTION: SHH 0x1033f270
{
	float fTime = 0.0f;
	if (m_pCinematics)
		fTime = m_pCinematics->GetCurrentCinematic()->GetLastEventTime();
	return fTime;
}





bool IObject::Cine_IsFinished() // FUNCTION: SHH 0x1033f2c0
{
	bool bFinished = true;
	switch (m_nCineState)
	{
	case CINESTATE_PLAY:
		if (m_pCinematics)
			bFinished &= m_pCinematics->IsDone();
		if (m_pParent.GetPtr() && m_pParent->m_pCinematics)
			bFinished &= m_pParent->m_pCinematics->IsDone();
		break;
	case CINESTATE_STOP:
		bFinished = true;
		break;
	case CINESTATE_DIRECTOR_PLAYING:
		bFinished = false;
		break;
	}
	return bFinished;
}

















































































































void IObject::Render_DebugAttachments(const TDebugDrawOptions& options) // FUNCTION: SHH 0x1033f8e0
{

	TGMMesh* pMesh = Mesh();

	if (pMesh)
	{
		int nAttachments = pMesh->m_dAttachment.Length();

		for (int i = 0; i < nAttachments; i++)
		{
			TGMAttachment* pAttachment = pMesh->m_dAttachment[i];
			if (pAttachment)
			{
				const char* pName = pAttachment->GetName().ToCharPtr();
				TMatrix4 mWorld = pAttachment->GetWorld();
				TRnd3DPrim::Matrix(pAttachment->GetWorld(), 10.0f, 1.0f);
				TRndFont::DebugText3D(TRndCamera::GetCurrent(), 1, &pName, mWorld.rl, TColor(0xffffffff));
			}
		}
	}

}









































float IObject::Render_ComputeAlphaFadeDistance(const TMatrix4& cameraMatrix) // FUNCTION: SHH 0x10340040
{

	TVector vDelta = cameraMatrix.rl - m_matrix.rl;

	if (vDelta.y > 0.0f)
		vDelta.y = MathMax(0.0f, vDelta.y - 60.0f);

	float fDist = IStandard->base.pIF->pDynamicParams->tanfov * vDelta.Length();
	fDist *= 0.01f;

	float fNear = 0.06f;
	float fFar = 0.15f;
	ILevelProperties* pLevel = ILevelProperties::GetGlobalInstance();
	if (pLevel && pLevel->m_noActionLevel)
		fFar = 0.1f;

	if (fDist < fFar)
	{
		if (fDist < fNear)
			return 0.0f;
		fDist -= fNear;
		float fAlpha = fDist / (fFar - fNear);
		return fAlpha;
	}
	return 1.0f;
}

void IObject::Event_Bump(const TEventParams_Bump& bump, TEventOutput_Bump& output) // FUNCTION: SHH 0x103401c0
{
}


void IObject::Event_InitiateDeath(TEventParams_InitiateDeath& params) // FUNCTION: SHH 0x103401d0
{
	m_isDeathInitiated = true;
	if (TGO::GetPrimaryCharacter() == this && TGO::GodMode())
		params.m_disallow = true;
}


void IObject::Event_Die(TEventParams_Die& params) // STUB: SHH 0x10340210 // Retail stores children.Length() in an unused temporary before the loop.
{


	if (m_pTriggerWhenDead)
		SendTrigger(m_pTriggerWhenDead, false);












	TArray<IInstancePtr<IObject> > children;
	children.Add(m_dChildren);


	TEventParams_LoseParent loseParentparams;
	loseParentparams.m_pObject = this;
	for (int i = 0; i < children.Length(); i++)
		children[i]->Event_LoseParent(loseParentparams);
}

bool IObject::Event_GainParent(const TEventParams_GainParent& params) // FUNCTION: SHH 0x10340310
{
	if (m_pCinematics)
		m_pCinematics->SetInitialParentPosition(params.m_pObject->Mtx_GetWorld().rl);
	return true;
}




void IObject::Event_LoseParent(const TEventParams_LoseParent& params) // FUNCTION: SHH 0x10340350
{
	if (m_pCinematics)
		m_pCinematics->SetInitialParentPosition(TVector(0.0f, 0.0f, 0.0f));
}



void IObject::Event_LoseChild(const TEventParams_LoseChild& loseChild) // FUNCTION: SHH 0x103403b0
{
}






















void IObject::Event_Delete() // FUNCTION: SHH 0x103403c0
{


	if (Cine_IsPlaying())
		Cine_Play(CINESTATE_STOP, false);











	if (TGO::GetObject(id, false))
	{
		TGO::Hier_FreeChildren(this);
		TGO::Hier_SetParent(0, this);
	}


	for (unsigned int i = 0, nEffects = m_dLightEffects.Length(); i < nEffects; i++)
		m_dLightEffects[i].Event_Delete();
}



const TMatrix4& IObject::Mtx_GetAbsolute() const // FUNCTION: SHH 0x10340470
{
	return m_matrix;
}
const TMatrix4& IObject::Mtx_GetWorld() const // FUNCTION: SHH 0x10340490
{
	return m_matrix;
}







TMatrix4 IObject::Mtx_GetKeyframeWorld() const // FUNCTION: SHH 0x103404b0
{
	TMatrix4 hier;



	if (m_pCinematics)
	{
		if (Mtx_GetKeyframeHierarchyRelative(hier))
		{
			if (m_pCinematics->IsLocalIdentity())
				return m_pCinematics->Mtx_GetInitial() * hier;
			else
			{
				TMatrix4 world = m_pCinematics->Mtx_GetInitial() * hier;
				return Mtx_GetKeyframeLocal(0) * world;
			}
		}
		else
		{
			if (m_pCinematics->IsLocalIdentity())
				return m_pCinematics->Mtx_GetInitial();
			else
				return Mtx_GetKeyframeLocal(0) * m_pCinematics->Mtx_GetInitial();
		}
	}
	else
	{
		if (Mtx_GetKeyframeHierarchyRelative(hier))
			return m_matrix * hier;
		else
			return m_matrix;
	}
}




















TMatrix4 IObject::Mtx_GetKeyframeWorld(float fTime) const // FUNCTION: SHH 0x10340730
{
	if (m_pCinematics)
	{
		if (m_pCinematics->IsLocalIdentity())
			return m_pCinematics->Mtx_GetInitial() * Mtx_GetKeyframeHierarchyRelative(fTime, 0);
		else
		{
			TMatrix4 world = Mtx_GetKeyframeLocal(fTime, 0) * m_pCinematics->Mtx_GetInitial();
			return world * Mtx_GetKeyframeHierarchyRelative(fTime, 0);
		}
	}
	return m_matrix * Mtx_GetKeyframeHierarchyRelative(fTime, 0);
}
float IObject::Cine_GetTimeFromClosestPosition(const TVector& pos) // FUNCTION: SHH 0x10340910
{
	if (m_pCinematics)
	{
		TCinematic* pCinematic = m_pCinematics->GetCurrentCinematic();
		if (pCinematic)
		{






			TVector p = pos - m_pCinematics->Mtx_GetInitial().rl;

			return pCinematic->GetTimeFromClosestPosition(p);
		}
	}
	return 0.0f;
}


float IObject::Cine_GetTimeFromClosestPosition(const TVector& pos, float SearchPasses) // FUNCTION: SHH 0x10340980
{
	if (m_pCinematics)
	{
		TCinematic* pCinematic = m_pCinematics->GetCurrentCinematic();
		if (pCinematic)
		{
			TVector p = pos - m_pCinematics->Mtx_GetInitial().rl;
			return pCinematic->GetTimeFromClosestPosition(p, SearchPasses);
		}
	}
	return 0.0f;
}

const char* IObject::Cine_GetScriptName() // FUNCTION: SHH 0x10340a00
{
	return "";
}


bool IObject::Mtx_GetKeyframeLocal(TMatrix4& output) const // FUNCTION: SHH 0x10340a10
{
	if (m_pCinematics)
	{
		output = m_pCinematics->Mtx_GetLocal(m_pCinematics->GetTime());
	}
	else
	{
		return false;
	}
	return true;
}


TMatrix4 IObject::Mtx_GetKeyframeLocal(TCinematic* pCinematic) const // FUNCTION: SHH 0x10340a70
{
	TMatrix4 matrix;

	if (pCinematic)
	{
		matrix = pCinematic->Mtx_GetLocal(pCinematic->GetTime());
	}
	else if (m_pCinematics)
	{
		matrix = m_pCinematics->Mtx_GetLocal(m_pCinematics->GetTime());
	}
	else
	{
		matrix.Identity();
	}

	return matrix;
}

TMatrix4 IObject::Mtx_GetKeyframeLocal(float fTime, TCinematic* pCinematic) const // FUNCTION: SHH 0x10340b40
{
	TMatrix4 matrix;

	if (pCinematic)
	{
		matrix = pCinematic->Mtx_GetLocal(fTime);
	}
	else if (m_pCinematics)
	{
		matrix = m_pCinematics->Mtx_GetLocal(fTime);
	}
	else
	{
		matrix.Identity();
	}

	return matrix;
}

bool IObject::Mtx_GetKeyframeHierarchyRelative(TMatrix4& output) const // FUNCTION: SHH 0x10340bf0
{
	if (m_pCinematics)
	{
		output = m_pCinematics->Mtx_GetKeyframeRelative(m_pCinematics->GetTime());
	}
	else
	{
		IObject* pParent = Hier_GetParent();
		if (pParent)
			output = pParent->Mtx_GetKeyframeHierarchyRelative(0);
		else
			return false;
	}

	return true;
}

TMatrix4 IObject::Mtx_GetKeyframeHierarchyRelative(TCinematic* pCinematic) const // FUNCTION: SHH 0x10340ca0
{
	TMatrix4 matrix;

	if (pCinematic)
	{
		matrix = pCinematic->Mtx_GetKeyframeRelative(pCinematic->GetTime());
	}
	else if (m_pCinematics)
	{
		matrix = m_pCinematics->Mtx_GetKeyframeRelative(m_pCinematics->GetTime());
	}
	else
	{
		IObject* pParent = Hier_GetParent();
		if (pParent)
			matrix = pParent->Mtx_GetKeyframeHierarchyRelative(0);
		else
			matrix.Identity();
	}

	return matrix;
}





































void IObject::SynchronizeRigidBodies(const TMatrix4& mNewWorld, bool bTeleportBodies) // FUNCTION: SHH 0x10340f80
{

	if (m_physicsRep)
	{
		const TMatrix4& mCurMtx = Mtx_GetWorld();
		TMatrix4 mCurMtxInv;
		Matrix4Inverse(&mCurMtxInv, &mCurMtx);
		const TArray<physics::TRigidBody*>& rigidBodies = GetPhysics()->GetRigidBodies();

		for (int i = 0; i < rigidBodies.Length(); i++)
		{
			physics::TRigidBody* pBody = rigidBodies[i];

			TMatrix4 mBodyMtxWorld = pBody->GetWorldTransform();


			TMatrix4 mBodyMtxLocal = mBodyMtxWorld * mCurMtxInv;

			TMatrix4 mBodyMtxWorldNew = mBodyMtxLocal * mNewWorld;


			pBody->Teleport(mBodyMtxWorldNew);
		}


		const TArray<physics::TPhantom*>& phantoms = GetPhysics()->GetPhantoms();
		for (int i = 0; i < phantoms.Length(); i++)
		{
			physics::TPhantom* pPhantom = phantoms[i];

			pPhantom->Teleport(mCurMtx, false);
		}
	}
}
void IObject::SetVelocity(const TVector& incoming) // STUB: SHH 0x10341160 // Retail reserves 0x50 more bytes of frame; TVector::ValidNumbers is out of line here.
{

	if (!incoming.ValidNumbers())
	{
		Log(TString("Invalid Vector - < %f, %f, %f >", incoming.x, incoming.y, incoming.z));
		ASSERTMSG((incoming).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", incoming.x, incoming.y, incoming.z, __LINE__, __FILE__));
	}
	else
	{

		m_velocity = incoming;
	}
}
void IObject::SetAverageVelocity(const TVector& v) // STUB: SHH 0x10341330 // Retail reserves eight additional bytes in the stack frame.
{
	AllocateTickData();
	m_pObjectTickData->m_averagevelocity = v;
}

void IObject::Mtx_SetRelative(const TMatrix4& relative) // FUNCTION: SHH 0x10341370
{
	if (m_pParent && m_pMatrixRelativeToParent)
	{
		TMatrix4 parentMatrix = m_pParent->Mtx_GetWorld();
		MatrixNormalize(parentMatrix);
		TMatrix4 target = *m_pMatrixRelativeToParent * parentMatrix;
		Mtx_SetWorld(target, true);
	}
	else
	{
		TMatrix4 result = Mtx_GetWorld() * relative;

		MatrixNormalize(result);

		Mtx_SetWorld(result, true);
	}
}

void IObject::Mtx_MeshVersionCorrect() // FUNCTION: SHH 0x103414e0
{
}
void IObject::MatrixNormalize(TMatrix4& matrix) // FUNCTION: SHH 0x103414f0
{
	matrix.rx.Normalize();
	TVector vZ = matrix.rx % matrix.ry;
	matrix.rz = vZ; matrix.rz.Normalize();
	TVector vY = matrix.rz % matrix.rx;
	matrix.ry = vY;
}
void IObject::Hier_SetParent(IObject* pParent) // FUNCTION: SHH 0x10341580
{
	if (pParent)
	{
		if (!m_pMatrixRelativeToParent)
			m_pMatrixRelativeToParent = new TMatrix4;

		TMatrix4 parentInverse;
		Matrix4Inverse(&parentInverse, &pParent->Mtx_GetWorld());
		Matrix4Mul(m_pMatrixRelativeToParent, &Mtx_GetWorld(), &parentInverse);
	}

	TGO::Hier_SetParent(pParent, this);
}

void IObject::Hier_Reorder(IObject* pObject, IObject* pAfter) // STUB: SHH 0x10341640 // Retail reserves 12 more bytes of frame.
{
	m_dChildren.RemoveItem(pObject);
	m_dChildren.InsertAtIndex(m_dChildren.Idx(pAfter) + 1, pObject);
}

void IObject::Hier_ReorderLast(IObject* pObject) // STUB: SHH 0x10341770 // Retail reserves 12 more bytes of frame.
{
	m_dChildren.RemoveItem(pObject);
	m_dChildren.InsertAtIndex(m_dChildren.Length(), pObject);
}






































void IObject::ObjLog(const TString& string) // FUNCTION: SHH 0x10341a60
{
	m_LogCount++;
	Log(string);
}









void IObject::ObjWarning(TWarningCategory category, const TString& string) // FUNCTION: SHH 0x10341af0
{
	m_WarningCount++;
	Warning(category, string);
}


TGMAttachment* IObject::Attachment_Get(const TIDString& name, bool fCreateIfNotFound) // FUNCTION: SHH 0x10341ba0
{
	TGMMesh* pMesh = Mesh();
	ASSERTMSG(pMesh, TErrorString("Attachment_Get called for object of type '%s', which doesn't have a mesh (attachment name %s!", GetScriptName(), name.ToCharPtr()));
	if (!pMesh) return 0;



	for (int i = 0; i < pMesh->m_dAttachment.Length(); i++)
	{
		if (pMesh->m_dAttachment[i] && pMesh->m_dAttachment[i]->GetName() == name)
			return pMesh->m_dAttachment[i];
	}



	if (fCreateIfNotFound)
	{
		Log(TString("Object '%s' does not contain attachment '%s', creating with default values", GetScriptName(), name.ToCharPtr()));
		return Attachment_Add(name, Mtx_GetWorld());
	}
	return 0;
}

int IObject::Attachment_GetIndex(const TIDString& name) // FUNCTION: SHH 0x10341e20
{
	TGMMesh* pMesh = Mesh();
	ASSERTMSG(pMesh, TErrorString("Attachment_GetIndex called for object of type '%s', which doesn't have a mesh (attachment name %s!", GetScriptName(), name.ToCharPtr()));

	for (int i = 0; i < pMesh->m_dAttachment.Length(); i++)
	{
		if (pMesh->m_dAttachment[i] && pMesh->m_dAttachment[i]->GetName() == name)
			return i;
	}


	return -1;
}

TGMAttachment* IObject::Attachment_Add(const TIDString& strName, const TMatrix4& worldPosition) // FUNCTION: SHH 0x10341fd0
{
	TMatrix4 offset;

	if (worldPosition == Mtx_GetWorld())
		offset.Identity();
	else
	{


		TMatrix4 matrix = Mtx_GetWorld();
		TMatrix4 inverse;
		Matrix4Inverse(&inverse, &matrix);

		offset = worldPosition * inverse;
	}
	Mem_PushCategory("Attachment points", MEMORYGROUP_PROGRAMMING);
	TGMAttachment* pAttach = new TGMAttachment(strName, offset, &Mtx_GetWorld(), false);
	Mem_PopCategory("Attachment points");

	pAttach->m_bDelete = true;

	bool bFound = false;
	for (int i = 0; i < Mesh()->m_dAttachment.Length(); i++)
	{
		if (!Mesh()->m_dAttachment[i])
		{
			Mesh()->m_dAttachment[i] = pAttach;
			bFound = true;
			break;
		}
	}
	if (!bFound) Mesh()->m_dAttachment.Add(pAttach);
	return pAttach;
}


void IObject::Attachment_Release(TGMAttachment* pAttachment) // FUNCTION: SHH 0x10342240
{
	if (!pAttachment || !pAttachment->m_bDelete) return;



	TGMMesh* pMesh = Mesh();

	for (int i = 0; i < pMesh->m_dAttachment.Length(); i++)
	{
		if (pMesh->m_dAttachment[i] == pAttachment)
			pMesh->m_dAttachment[i] = 0;
	}


	delete pAttachment;
}























































































void IObject::RelinkChildren() // FUNCTION: SHH 0x103427f0
{
	for (int i = 0, n = m_dChildren.Length(); i < n; i++)
	{
		IObject* pChild = m_dChildren[i];

		if (pChild && (!pChild->m_pParent || !pChild->m_pMatrixRelativeToParent))
		{
			pChild->Hier_SetParent(this);
		}
	}
}



























bool IObject::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10342890
{
	aArchive << m_ghosted;

	if (m_pCinematics)
	{
		m_pCinematics->SerializePersistentData(aArchive);
	}

	if (aArchive.IsReading())
		RelinkChildren();

	return aArchive.errorMessage == 0;
}





bool IObject::SerializeSaveGame(TArchive& aArchive) // FUNCTION: SHH 0x10342900
{

	if (aArchive.IsReading())
	{
		bool bGhosted;
		aArchive << bGhosted;
		if (bGhosted)
			Ghost();
		else
			UnGhost();
	}
	else
	{
		bool bGhosted = Ghosted();
		aArchive << bGhosted;
	}


	if (m_pCinematics)
	{
		if (!m_pCinematics->SerializeSaveGame(aArchive))
			return false;
	}
	return true;
}

void IObject::SetPlayingCinematic(bool bPlaying) // FUNCTION: SHH 0x103429b0
{
	m_fPlayingCinematic = bPlaying;
	Set_TickDisabled();
}
void IObject::SetWaitingForDeletion() // FUNCTION: SHH 0x103429e0
{
	m_waitingForDeletion = true;
	Set_TickDisabled();
}
void IObject::SetDisabled(unsigned char state) // FUNCTION: SHH 0x10342a00
{
	m_disabled = state;
	if (state)
		m_sleepData.asleep = true;
	Set_TickDisabled();
}

void IObject::Set_TickDisabled() // FUNCTION: SHH 0x10342a40
{


	bool wasDisabled = m_tickDisabled;

	m_tickDisabled = Ghosted() || m_disabled || (m_fPlayingCinematic && !m_fTickDuringStreamedCinematic) || m_waitingForDeletion;

	if (!wasDisabled && m_tickDisabled)
	{
		if (managerFlags & MANAGERFLAG_UNK8)
		{
			SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
			m_WasTickingWhenDisabled = true;
		}
	}
	else if (wasDisabled && !m_tickDisabled)
	{
		if (m_WasTickingWhenDisabled)
			SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);
		m_WasTickingWhenDisabled = false;
	}
}




void IObject::Event_CineStart(IStreamedCinematicManager* pStrmCinMgr) // FUNCTION: SHH 0x10342b40
{
	m_WasTickingBeforeCinematic = (managerFlags & 8) == 8;
	SetManagerFlags(managerFlags | 8);
}





void IObject::Event_CineEnd() // FUNCTION: SHH 0x10342b80
{
	if (!m_WasTickingBeforeCinematic)
	{
		SetManagerFlags(managerFlags & ~8);
	}
}





































bool IObject::Phys_GetAABB(TBoundBox& bound) // FUNCTION: SHH 0x10342bb0
{

	TGMMesh* pMesh = Mesh();
	if (pMesh && pMesh->m_pModel.IsResourceValid())
	{
		pMesh->m_pModel->GetBoundBox(bound);


		TVector corners[8];
		bound.GenerateCornerVectors(corners);
		bound.Reset();



		for (int i = 0; i < 8; i++)
		{


			bound.AddPoint(m_matrix * corners[i]);
		}

		return true;
	}
	if (m_physicsRep && physics::helpers::GetObjectAABB(bound, this))
		return true;


	return false;
}


















const TMatrix4& IObject::GetSoundPosition(const TMatrix4& m4Camera, GSound* pGSound) // FUNCTION: SHH 0x10343060
{
	return Mtx_GetWorld();
}

bool IObject::AddLightExclusion(TRndLight* pLight) // FUNCTION: SHH 0x10343080
{
	TGMMesh* pMesh = Mesh();

	if (pMesh && pMesh->m_pModel.IsPtrValid())
	{
		if (pLight && !IsLightExcluded(pLight))
		{
			pMesh->m_pModel->m_dExclusionLights.Add(pLight);
			return true;
		}
	}
	return false;
}

bool IObject::RemoveLightExclusion(TRndLight* pLight) // FUNCTION: SHH 0x10343120
{
	TGMMesh* pMesh = Mesh();

	if (pMesh && pMesh->m_pModel.IsPtrValid())
	{
		for (TRndLight** it = pMesh->m_pModel->m_dExclusionLights.Begin(); it != pMesh->m_pModel->m_dExclusionLights.End(); ++it)
		{
			if (*it == pLight)
			{
				pMesh->m_pModel->m_dExclusionLights.Erase(it);
				return true;
			}
		}
	}
	return false;
}

bool IObject::RemoveAllExclusions() // FUNCTION: SHH 0x10343210
{
	TGMMesh* pMesh = Mesh();

	if (pMesh && pMesh->m_pModel.IsPtrValid())
	{
		pMesh->m_pModel->m_dExclusionLights.Clear();
		return true;
	}
	return false;
}

bool IObject::ReplicateObjectExclusions(IObject* pObj) // FUNCTION: SHH 0x10343290
{
	if (!pObj) return false;
	TGMMesh* pMesh = pObj->Mesh();

	if (pMesh && pMesh->m_pModel.IsPtrValid())
	{
		for (int i = 0; i < pMesh->m_pModel->m_dExclusionLights.Length(); i++)
		{
			AddLightExclusion(pMesh->m_pModel->m_dExclusionLights[i]);
		}
		return true;
	}
	return false;
}


bool IObject::IsLightExcluded(TRndLight* pLight) // FUNCTION: SHH 0x10343380
{
	TGMMesh* pMesh = Mesh();

	if (pMesh && pMesh->m_pModel.IsPtrValid())
	{
		for (int i = 0; i < pMesh->m_pModel->m_dExclusionLights.Length(); i++)
		{
			if (pMesh->m_pModel->m_dExclusionLights.At(i) == pLight) return true;
		}
	}
	return false;
}

int IObject::GetStreamGroupIndexForObject(IObject* pObject) // STUB: SHH 0x10343440 // Retail materialises the m_tieToStreamGroup test as a bool (neg/sbb/neg); the helper that does it is unknown.
{
	int nIndex = -1;

	if (pObject && pObject->m_tieToStreamGroup)
	{
		if (pObject->m_dontAssignToStreamGroup)
		{



			if (IStandard->base.pIF->pStreamMgr)

				IStandard->base.pIF->pStreamMgr->StreamingLog(TString("Resource \"%s\" forced to the global non-streaming group by LD.", pObject->m_instanceName.ToCharPtr()));
		}
		else
		{



			nIndex = IStandard->base.pIF->pStreamMgr->GetStreamGroupIndexFromGroupName(pObject->m_tieToStreamGroup->m_instanceName);
		}
	}
























	return nIndex;
}





















// FUNCTION: SHH 0x10345d90 ?GetTypeInfo@IObject@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10345dc0 ?GetParentTypeInfo@IObject@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10345df0 ?GetTypeName@IObject@@UAEPBDXZ
// FUNCTION: SHH 0x10345e10 ?IsEditorType@IObject@@UBE_NXZ
// FUNCTION: SHH 0x10345e20 ??_EIObject@@UAEPAXI@Z
struct TArchive;
struct TProperty;
struct TRTTI;

struct TGMAttachment;
struct TKeyframe;
struct TCinematic;
struct TRndLight;
struct IInstance;
namespace physics { struct TPhantom; }
struct TLightEffectInfo;

// FUNCTION: SHH 0x10346f50 ?InsertAtIndex@?$TArray@U?$IInstancePtr@UIObject@@@@@@QAEXHABU?$IInstancePtr@UIObject@@@@@Z
// FUNCTION: SHH 0x10347050 ??1?$IInstancePtr@UISectorInfo@@@@QAE@XZ
// FUNCTION: SHH 0x10347060 ??1?$IInstancePtr@UIStreamGroup@@@@QAE@XZ
// FUNCTION: SHH 0x10347070 ??1?$IInstancePtr@UIEnabler@@@@QAE@XZ
// FUNCTION: SHH 0x10347080 ??0?$TArray@UTOverlapData@@@@QAE@XZ
// FUNCTION: SHH 0x10347100 ??1?$TArray@UTOverlapData@@@@UAE@XZ
// FUNCTION: SHH 0x10347210 ?Clear@?$TArray@UTOverlapData@@@@QAEXXZ
// FUNCTION: SHH 0x103472b0 ?OnHeapSwitch@?$TArray@UTOverlapData@@@@UAEXXZ
// FUNCTION: SHH 0x103472f0 ?OnHeapReset@?$TArray@UTOverlapData@@@@UAEXXZ
// FUNCTION: SHH 0x103473d0 ??0?$TArray@UTLightEffectInfo@@@@QAE@XZ
// FUNCTION: SHH 0x10347450 ??1?$TArray@UTLightEffectInfo@@@@UAE@XZ
// FUNCTION: SHH 0x10347570 ?OnHeapSwitch@?$TArray@UTLightEffectInfo@@@@UAEXXZ
// FUNCTION: SHH 0x103475b0 ?OnHeapReset@?$TArray@UTLightEffectInfo@@@@UAEXXZ
// FUNCTION: SHH 0x103476a0 ?Add@?$TArray@PAUTGMAttachment@@@@QAEHABQAUTGMAttachment@@@Z
// FUNCTION: SHH 0x10347800 ??1?$TArray@PAUTKeyframe@@@@UAE@XZ
// FUNCTION: SHH 0x103478f0 ?OnHeapSwitch@?$TArray@PAUTKeyframe@@@@UAEXXZ
// FUNCTION: SHH 0x10347930 ?OnHeapReset@?$TArray@PAUTKeyframe@@@@UAEXXZ
// FUNCTION: SHH 0x10347a80 ??0?$TArray@PAUTCinematic@@@@QAE@XZ
// FUNCTION: SHH 0x10347b00 ??1?$TArray@PAUTCinematic@@@@UAE@XZ
// FUNCTION: SHH 0x10347bf0 ?OnHeapSwitch@?$TArray@PAUTCinematic@@@@UAEXXZ
// FUNCTION: SHH 0x10347c30 ?OnHeapReset@?$TArray@PAUTCinematic@@@@UAEXXZ
// FUNCTION: SHH 0x10347cf0 ?Clear@?$TArray@PAUTRndLight@@@@QAEXXZ
// FUNCTION: SHH 0x10348660 ??_G?$TArray@UTOverlapData@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103486a0 ??_E?$TArray@UTLightEffectInfo@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103486e0 ??_E?$TArray@PAUTKeyframe@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10348720 ??_G?$TArray@PAUTCinematic@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103491e0 ??0iterator@?$THash@PAUIInstance@@@@QAE@PBU1@@Z
// FUNCTION: SHH 0x10349230 ??Eiterator@?$THash@PAUIInstance@@@@QAE?AU01@H@Z
// FUNCTION: SHH 0x103492a0 ??Eiterator@?$THash@PAUIInstance@@@@QAEAAU01@XZ
// FUNCTION: SHH 0x10349600 ?At@?$TArray@UTLightEffectInfo@@@@QAEAAUTLightEffectInfo@@H@Z
// FUNCTION: SHH 0x103496f0 ?At@?$TArray@PAUTGMAttachment@@@@QAEAAPAUTGMAttachment@@H@Z
// FUNCTION: SHH 0x103497e0 ?Expand@?$TArray@PAUTGMAttachment@@@@AAEXH@Z
// FUNCTION: SHH 0x10349880 ?MoveToNewBuffer@?$TArray@PAUTGMAttachment@@@@AAEXXZ
// FUNCTION: SHH 0x10349930 ?At@?$TArray@PAUTKeyframe@@@@QAEAAPAUTKeyframe@@H@Z
// FUNCTION: SHH 0x10349ae0 ?At@?$TArray@PAUTPhantom@physics@@@@QBEABQAUTPhantom@physics@@H@Z
// FUNCTION: SHH 0x1034adf0 ?Remove@?$TArray@UTLightEffectInfo@@@@QAE_NH@Z
// FUNCTION: SHH 0x1034ae60 ?SetAllocLength@?$TArray@PAUTGMAttachment@@@@QAEXH@Z
// FUNCTION: SHH 0x1034b010 ?Allocate@?$TArray@PAUTGMAttachment@@@@CAPAPAUTGMAttachment@@H@Z
// FUNCTION: SHH 0x1034b0d0 ?Erase@?$TArray@PAUTGMAttachment@@@@QAEXPAPAUTGMAttachment@@0@Z
// FUNCTION: SHH 0x1034b1b0 ?CreateInstance@?$TScriptDefTemplate@UIObject@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x1034b330 ?GetTypeInfo@?$TScriptDefTemplate@UIObject@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1034b360 ?CreateDefaultInstance@?$TScriptDefTemplate@UIObject@@@@MAEPAUIInstance@@XZ

template void TArray<IInstancePtr<IObject> >::InsertAtIndex(int, IInstancePtr<IObject> const&);
template IInstancePtr<ISectorInfo>::~IInstancePtr();
template IInstancePtr<IStreamGroup>::~IInstancePtr();
template IInstancePtr<IEnabler>::~IInstancePtr();
template TArray<TOverlapData>::TArray();
template TArray<TOverlapData>::~TArray();
template void TArray<TOverlapData>::Clear();
template void TArray<TOverlapData>::OnHeapSwitch();
template void TArray<TOverlapData>::OnHeapReset();
template TArray<TLightEffectInfo>::TArray();
template TArray<TLightEffectInfo>::~TArray();
template void TArray<TLightEffectInfo>::OnHeapSwitch();
template void TArray<TLightEffectInfo>::OnHeapReset();
template int TArray<TGMAttachment*>::Add(TGMAttachment* const&);
template TArray<TKeyframe*>::~TArray();
template void TArray<TKeyframe*>::OnHeapSwitch();
template void TArray<TKeyframe*>::OnHeapReset();
template TArray<TCinematic*>::TArray();
template TArray<TCinematic*>::~TArray();
template void TArray<TCinematic*>::OnHeapSwitch();
template void TArray<TCinematic*>::OnHeapReset();
template void TArray<TRndLight*>::Clear();
template THash<IInstance*>::iterator::iterator(THash<IInstance*> const*);
template THash<IInstance*>::iterator THash<IInstance*>::iterator::operator++(int);
template THash<IInstance*>::iterator& THash<IInstance*>::iterator::operator++();
template TLightEffectInfo& TArray<TLightEffectInfo>::At(int);
template TGMAttachment*& TArray<TGMAttachment*>::At(int);
template void TArray<TGMAttachment*>::Expand(int);
template void TArray<TGMAttachment*>::MoveToNewBuffer();
template TKeyframe*& TArray<TKeyframe*>::At(int);
template physics::TPhantom* const& TArray<physics::TPhantom*>::At(int)const ;
template bool TArray<TLightEffectInfo>::Remove(int);
template void TArray<TGMAttachment*>::SetAllocLength(int);
template TGMAttachment** TArray<TGMAttachment*>::Allocate(int);
template void TArray<TGMAttachment*>::Erase(TGMAttachment**, TGMAttachment**);
template IInstance* TScriptDefTemplate<IObject>::CreateInstance();
template TTypeInfoPrim TScriptDefTemplate<IObject>::GetTypeInfo();
template IInstance* TScriptDefTemplate<IObject>::CreateDefaultInstance();

// FUNCTION: SHH 0x10349f90 ??1?$TProperty_GroupList@UTLightEffectInfo@@@@UAE@XZ
template TProperty_GroupList<TLightEffectInfo>::~TProperty_GroupList();
// FUNCTION: SHH 0x10349fb0 ?GetTypeInfo@?$TProperty_GroupList@UTLightEffectInfo@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TLightEffectInfo>::GetTypeInfo()const ;
// FUNCTION: SHH 0x10349fe0 ?IsTypeOf@?$TProperty_GroupList@UTLightEffectInfo@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TLightEffectInfo>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x1034a060 ?GetParentTypeInfo@?$TProperty_GroupList@UTLightEffectInfo@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TLightEffectInfo>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x1034a090 ?GetTypeName@?$TProperty_GroupList@UTLightEffectInfo@@@@UAEPBDXZ
template char const* TProperty_GroupList<TLightEffectInfo>::GetTypeName();
// FUNCTION: SHH 0x1034a0b0 ?NewProperty@?$TProperty_GroupList@UTLightEffectInfo@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TLightEffectInfo>::NewProperty()const ;
// FUNCTION: SHH 0x1034a190 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTLightEffectInfo@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TLightEffectInfo>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x1034a1c0 ?GetValue@?$TProperty_GroupList@UTLightEffectInfo@@@@UBEPAUTLightEffectInfo@@QAXF@Z
template TLightEffectInfo* TProperty_GroupList<TLightEffectInfo>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x1034a260 ?SetValue@?$TProperty_GroupList@UTLightEffectInfo@@@@UAEXPAXABQAUTLightEffectInfo@@F@Z
template void TProperty_GroupList<TLightEffectInfo>::SetValue(void*, TLightEffectInfo* const&, short);
// FUNCTION: SHH 0x1034a3c0 ?SerializeList@?$TProperty_GroupList@UTLightEffectInfo@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TLightEffectInfo>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x1034a570 ?SerializeItem@?$TProperty_GroupList@UTLightEffectInfo@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TLightEffectInfo>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x1034a5d0 ?ConstrainItem@?$TProperty_GroupList@UTLightEffectInfo@@@@MAEXPAXF@Z
template void TProperty_GroupList<TLightEffectInfo>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x1034a610 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInfo@@@@UTLightEffectInfo@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TLightEffectInfo>, TLightEffectInfo, TProperty_GroupInterface, TLightEffectInfo*>::NewProperty()const ;
// FUNCTION: SHH 0x1034a6c0 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInfo@@@@UTLightEffectInfo@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TLightEffectInfo>, TLightEffectInfo, TProperty_GroupInterface, TLightEffectInfo*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x1034a7e0 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInfo@@@@UTLightEffectInfo@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TLightEffectInfo>, TLightEffectInfo, TProperty_GroupInterface, TLightEffectInfo*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x1034a820 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInfo@@@@UTLightEffectInfo@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TLightEffectInfo>, TLightEffectInfo, TProperty_GroupInterface, TLightEffectInfo*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x1034a860 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInfo@@@@UTLightEffectInfo@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TLightEffectInfo>, TLightEffectInfo, TProperty_GroupInterface, TLightEffectInfo*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x1034a8c0 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInfo@@@@UTLightEffectInfo@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TLightEffectInfo>, TLightEffectInfo, TProperty_GroupInterface, TLightEffectInfo*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x1034a940 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInfo@@@@UTLightEffectInfo@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TLightEffectInfo>, TLightEffectInfo, TProperty_GroupInterface, TLightEffectInfo*>::Constrain(void*, short);
// FUNCTION: SHH 0x1034a9f0 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInfo@@@@UTLightEffectInfo@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTLightEffectInfo@@@@QAX@Z
template TArray<TLightEffectInfo>& TPropertyTemplateBase<TProperty_GroupList<TLightEffectInfo>, TLightEffectInfo, TProperty_GroupInterface, TLightEffectInfo*>::GetList(void* const)const ;
// FUNCTION: SHH 0x1034aa50 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInfo@@@@UTLightEffectInfo@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTLightEffectInfo@@QAXF@Z
template TLightEffectInfo& TPropertyTemplateBase<TProperty_GroupList<TLightEffectInfo>, TLightEffectInfo, TProperty_GroupInterface, TLightEffectInfo*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x1034ab10 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInfo@@@@UTLightEffectInfo@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TLightEffectInfo>, TLightEffectInfo, TProperty_GroupInterface, TLightEffectInfo*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x1034b060 ??$rtti_cast@U?$TProperty_GroupList@UTLightEffectInfo@@@@@@YAPAU?$TProperty_GroupList@UTLightEffectInfo@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TLightEffectInfo>* rtti_cast<TProperty_GroupList<TLightEffectInfo> >(TRTTI*);
// FUNCTION: SHH 0x1034ab90 ??_E?$TProperty_GroupList@UTLightEffectInfo@@@@UAEPAXI@Z

// FUNCTION: SHH 0x1034acb0 ?SetLength@?$TArray@UTLightEffectInfo@@@@QAEXHABUTLightEffectInfo@@@Z
template void TArray<TLightEffectInfo>::SetLength(int, TLightEffectInfo const&);

// FUNCTION: SHH 0x103484e0 ??$Prop_AddInstPtr@UIStreamGroup@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UIStreamGroup@@@@G@Z
template TProperty* TScriptDef::Prop_AddInstPtr<IStreamGroup>(const char*, IInstancePtr<IStreamGroup>&, unsigned short);
// FUNCTION: SHH 0x103485a0 ??$Prop_AddInstPtr@UIEnabler@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UIEnabler@@@@G@Z
template TProperty* TScriptDef::Prop_AddInstPtr<IEnabler>(const char*, IInstancePtr<IEnabler>&, unsigned short);
// FUNCTION: SHH 0x10349bd0 ??$Prop_AddGrpList__@UTLightEffectInfo@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTLightEffectInfo@@@@FG0H@Z
template TProperty* TPropertySystem::Prop_AddGrpList__<TLightEffectInfo, TScriptDef>(const char*, TArray<TLightEffectInfo>&, short, unsigned short, const char*, int);

// STUB: SHH 0x10347d70 ??$AddProp@M@TXMLPropertyTemplate@InstanceTemplates@@QAEXPBDAAM@Z // The missing inline XML_ChildValueExists dispatcher changes the reserved frame.
// STUB: SHH 0x103480c0 ??$AddProp@_N@TXMLPropertyTemplate@InstanceTemplates@@QAEXPBDAA_N@Z // The missing inline XML_ChildValueExists dispatcher changes the reserved frame.
// STUB: SHH 0x10348760 ?XML_Serialize@?$TXMLPropertyChildValue@M@InstanceTemplates@@UAEXAAUTXMLPropertyFormatter@@@Z // The shared formatter is missing the inline XML_ChildValue dispatch body.
// FUNCTION: SHH 0x103487a0 ?SetData@?$TXMLPropertyImpl@M@InstanceTemplates@@UBEXQAX@Z
// FUNCTION: SHH 0x103487e0 ?SetDefault@?$TXMLPropertyImpl@M@InstanceTemplates@@UBEXQAX0@Z
// FUNCTION: SHH 0x10348830 ?IsEqual@?$TXMLPropertyImpl@M@InstanceTemplates@@UBE_NQAX@Z
// STUB: SHH 0x10348890 ?XML_Serialize@?$TXMLPropertyChildValue@_N@InstanceTemplates@@UAEXAAUTXMLPropertyFormatter@@@Z // The shared formatter is missing the inline XML_ChildValue dispatch body.
// FUNCTION: SHH 0x103488d0 ?SetData@?$TXMLPropertyImpl@_N@InstanceTemplates@@UBEXQAX@Z
// FUNCTION: SHH 0x10348910 ?SetDefault@?$TXMLPropertyImpl@_N@InstanceTemplates@@UBEXQAX0@Z
// FUNCTION: SHH 0x10348960 ?IsEqual@?$TXMLPropertyImpl@_N@InstanceTemplates@@UBE_NQAX@Z

// FUNCTION: SHH 0x1034abd0 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInfo@@@@UTLightEffectInfo@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x1034b500 ??_G?$TScriptDefTemplate@UIObject@@@@UAEPAXI@Z
