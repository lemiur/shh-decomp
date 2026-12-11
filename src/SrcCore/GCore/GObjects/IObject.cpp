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
#include "TKeyframe.h"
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
#include "GWatchState.h"
#include "TInstRenderData.h"
#include "StdMathHomogeneousMatrix.h"
#include <stdio.h>
#include "TargetFinder.h"
#include "StdMathTrig.h"
static inline TEInterface* IEngine() { return IStandard->base.pIF; } struct TIDLinkHash : public THash<IInstance*> {}; struct TGTargeterTransform { TVector pos; TMatrix3 invRotation; }; static inline TVector Matrix3TransformVector(const TMatrix3& m, const TVector& v) { TVector res; Matrix3Transform(&res, &m, &v); return res; }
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

// The managerFlags bit that makes an object always block the nav mesh (IInteractiveMesh.cpp names it the same way).
enum { MANAGERFLAG_UNK4000 = 0x4000 };











































































INSTANCE_IMPLEMENT(IObject, IInstance) // FUNCTION: SHH 0x10339370 // FUNCTION: SHH 0x10339380 // FUNCTION: SHH 0x10339390 // FUNCTION: SHH 0x103393a0 // FUNCTION: SHH 0x103393b0

























IObject::IObject() // FUNCTION: SHH 0x103393f0
	: m_pClassSpawnedBy(0), m_bDisallowBlocking(true), m_pNavMeshBlocker(0), m_initialized(false), m_fTickDuringStreamedCinematic(false), m_WasTickingWhenDisabled(false), m_health(0.0f), m_DEBUG_TriggerFilter(0), m_pMatrixRelativeToParent(0), m_registeredWithObjectManager(false), m_fPlayingCinematic(false)
{
	m_fadeOpacity = 1.0f;
	m_editorScale = 1.0f;
	m_sectorLocked = true;
	m_useTickVelocities = true;
	m_pInitFailMessage = 0;
	m_LogCount = 0;
	m_WarningCount = 0;
	unk15D = false;
	m_tickDisabled = false;
	m_assignedToStreamGroup = -1;
	m_dontAssignToStreamGroup = false;
	m_dontManageIfReferenced = false;
	m_canDeleteIfStatic = false;
	m_fTeleportedDuringCinematic = false;
	m_nInputID = 4;
	m_renderInSector = -1;
	m_isDeathInitiated = false;
	m_pParent = 0;
	m_bCanSleep = true;
	m_pObjectPrev = 0;
	m_pObjectNext = 0;
	m_timerGroup = 0;
	m_tieToSector = 0;
	m_pTieToSector_Secondary = 0;
	m_tieToStreamGroup = 0;
	m_ghosted = false;
	m_objectScale = 1.0f;
	managerFlags_Registered = 0;
	managerFlags = 0;
	m_beingMovedByParent = false;
	m_physicsRep = 0;
	m_renderClassify = 0;
	m_pEnabler = 0;
	m_bindSector = 0;
	managerSortOrder = 4;
	m_disabled = 0;
	m_waitingForDeletion = false;
	spawnCategory = 0;
	m_pPreviousTrigger = 0;
	m_triggerFlags = 0;
	m_strTargetCinematicSequence.Set("");
	m_bCinematicTriggerRelative = false;
	m_bTransformCinematics = false;
	m_pCinematics = 0;
	m_nCineState = CINESTATE_STOP;
	m_pTriggerWhenDead = 0;
	m_matrix.Identity();
	m_ambient.Set(1.0f, 0.0f, 0.0f, 0.0f);
	m_enableGravity = true;
	m_scaleGravity = 1.0f;
	m_velocity.Zero();
	m_pObjectTickData = 0;
}


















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

void IObject::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x1033a3a0
{

	IInstance::SlayEd_QueryDrawInfo(dList);

	if (m_pEnabler)
		dList.Add(new TInstRenderDataLink(this, m_pEnabler, TRGB(1.0f, 1.0f, 0.0f), true, 1.0f, false));

	if (m_tieToSector)
		dList.Add(new TInstRenderDataLink(this, m_tieToSector, TRGB(0.5f, 0.5f, 0.5f), true, 1.0f, false));

	if (m_tieToStreamGroup)
		dList.Add(new TInstRenderDataLink(this, m_tieToStreamGroup, TRGB(0.25f, 0.75f, 0.75f), true, 1.0f, false));

	for (int i = 0; i < m_dPassthroughTrigger.Length(); i++)
		dList.Add(new TInstRenderDataLink(this, m_dPassthroughTrigger[i], TRGB(0.5f, 0.0f, 1.0f), true, 1.0f, false));

	if (m_pTriggerWhenDead)
		dList.Add(new TInstRenderDataLink(this, m_pTriggerWhenDead, TRGB(1.0f, 0.5f, 0.5f), true, 1.0f, false));

}

void IObject::SlayEd_Transform(TMatrix4x4& tm) // FUNCTION: SHH 0x1033abb0
{
	if (m_bTransformCinematics && m_pCinematics)
		m_pCinematics->Transform(tm);
}



void IObject::SetupNavMeshOccupier() // FUNCTION: SHH 0x1033abf0
{
	if (m_pNavMeshBlocker)
		return;

	bool bIsCharacter = (managerFlags & MANAGERFLAG_UNK100) != 0;
	bool bAlwaysBlocks = (managerFlags & MANAGERFLAG_UNK4000) != 0;
	bool bNeedsBlocker = m_physicsRep || bIsCharacter || bAlwaysBlocks;


	if (!Ghosted() && ((bNeedsBlocker && !m_bDisallowBlocking) || bIsCharacter))
	{
		if (bAlwaysBlocks || bIsCharacter || TNavMeshOccupier::GetObjectMass(this) >= 20.0f)
		{
			m_pNavMeshBlocker = new TNavMeshOccupier;

			m_pNavMeshBlocker->RegisterObject(this);
		}


		TTimerManager::PushTimer(__FILE__, __LINE__, "NavMeshBlocker_Tick1");
		if (m_pNavMeshBlocker)
			m_pNavMeshBlocker->Tick(this);
		TTimerManager::PopTimer(__FILE__, __LINE__);
	}

}

bool IObject::InitRequest() // FUNCTION: SHH 0x1033ada0
{
	return Init();
}

bool IObject::Init() // FUNCTION: SHH 0x1033adc0
{

	m_matrix.Normalize();

	if (managerFlags & 0x40)
		physics::InitPhysics(this);








	if (m_tieToSector && m_tieToSector->unk15D)
		unk15D = true;

	if (IStandard->base.pIF->pStaticParams)
		IEngine()->pRes->TrackObject(GetScriptName(), id, m_instanceName, TRACK_ON_INIT);






	if (m_pEnabler)

		m_pEnabler->RegisterListener(this);


	m_health.Init();

	if (m_pCinematics)
		Cine_ResetTime();

	if (m_ghosted)
	{

		m_ghosted = false;
		Ghost();
	}
	if (managerFlags & 0x8)
	{

		AllocateTickData();

		m_pObjectTickData->m_oldLocation = m_matrix.rl;
	}


	if (!Ghosted() && IStandard->base.pIF->pStaticParams)
		SetRenderEnabled(TGO::RenderEnabled(this));

	if (!m_bCanSleep)
		m_sleepData.neverSleep = true;


	Set_TickDisabled();

	if (m_pParent)
	{
		IObject* pParent = m_pParent;
		m_pParent = 0;
		Hier_SetParent(pParent);
		if (TGO::RunningEngine())
			TGO::SetRelativeObjectTickOrder(pParent, this);
	}


	SetupNavMeshOccupier();

	return true;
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










bool IObject::GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin) // FUNCTION: SHH 0x1033b250
{





	if (m_LogCount)
		dList.Add(TWatchText(TString("Log Count = %d ", m_LogCount), TColor(255, 255, 0, 0)));
	if (m_WarningCount)
		dList.Add(TWatchText(TString("Warning Count = %d ", m_WarningCount), TColor(255, 255, 0, 0)));


	TWatchText aText;
	worldOrigin = Mtx_GetWorld().rl;
	switch (mode)
	{
	case WATCHMODE_UNK0:
		{
			IObject* pParentObject = m_pParent;
			if (pParentObject)

				dList.Add(TWatchText(TString("%s '%s', id: %d (hex %X) %s", GetScriptName(), m_instanceName.ToCharPtr(), id, id, pParentObject->GetScriptName()), TColor(255, 255, 255, 255)));
			else
				dList.Add(TWatchText(TString("%s '%s', id: %d (hex %X)", GetScriptName(), m_instanceName.ToCharPtr(), id, id), TColor(255, 255, 255, 255)));

			IObject* pParent = m_pParent;
			if (pParent)
				dList.Add(TWatchText(TString("%s id: %d (hex %X)", pParent->GetScriptName(), pParent->id, pParent->id), TColor(255, 255, 255, 255)));


			if (m_tieToStreamGroup)
				dList.Add(TWatchText(TString("Tie to stream group: %s", m_tieToStreamGroup->m_instanceName.ToCharPtr()), TColor(255, 255, 255, 255)));

			return true;
		}

	case WATCHMODE_UNK7:
		dList.Add(TWatchText(TString("health: %5.3f", m_health.current), TColor(255, 255, 255, 255)));
		return true;

	case WATCHMODE_UNK9:
		if (m_pCinematics)
		{


			TColor aColor(255, 200, 200, 200);
			if (Cine_IsPlaying())
				aColor.Set(255, 0, 255, 0);
			dList.Add(TWatchText(TString("Cinematic '%s' : %.2f", m_pCinematics->GetCurrentCinematic()->GetName(), m_pCinematics->GetTime()), aColor));
			dList.Add(TWatchText(TString("TimeScale = %.2f : %s", Cine_GetTimeScale(), m_pCinematics->IsLooping() ? "Looping" : "Not-Looping"), aColor));

			return true;
		}
		return false;

	case WATCHMODE_UNK6:
		return false;

	case WATCHMODE_UNK13:
		{
			// NOTE: retail keeps only these initialisations; whatever used them is not in the PC (or X360) build.
			bool bFound = false;
			int nIndex = 0;






















			aText.color.Set(255, 127, 127, 255);


			return bFound;
		}
	default:
		return false;
	}
}

void IObject::XML_Serialize(InstanceTemplates::TXMLPropertyTemplate& t) // FUNCTION: SHH 0x1033bbc0
{
	t.AddProp("GravityScale", m_scaleGravity);
	t.AddProp("CanSleep", m_bCanSleep);
}



void IObject::Script_Setup() // FUNCTION: SHH 0x1033bc00
{
}











void IObject::Prop_Serialize() // STUB: SHH 0x1033bc10 // Only the frame differs (0xA0 short): the shared template TPropertySystem::Prop_AddDataPtr<T> has no body here, so its declined-inline locals are missing.
{
	IInstance::Prop_Serialize();



	TProperty* pProp = 0;

	GetClassScriptDef()->Prop_AddInstPtrList<IObject>("Linked Fading Objects", m_dLinkedFadingObjects, 20, 0)->SetHelpText("A list of objects to also fade if this object fades due to camera occusion.");

	GetClassScriptDef()->Prop_AddBool("Can Sleep?", m_bCanSleep, 0)->SetHelpText("Can object ever sleep?");
	GetClassScriptDef()->Prop_AddBool("Force global (no streaming)?", m_dontAssignToStreamGroup, 0)->SetHelpText("Prevent this object from streaming dynamically (i.e. force it to be a global asset)");
	GetClassScriptDef()->Prop_AddInt("__assignedToStreamGroup", m_assignedToStreamGroup, 2, INT_MIN, INT_MAX);












	pProp = GetClassScriptDef()->Prop_AddInt("Trigger List", m_DEBUG_TriggerFilter, 0, INT_MIN, INT_MAX);
	pProp->SetHelpText("This property will determine which list a trigger from this object gets reported in.");
	GetClassScriptDef()->Prop_AddTfmInst("Transform", m_matrix, 2);
	GetClassScriptDef()->Prop_AddDataPtr("Cinematics", m_pCinematics, 2);
	GetClassScriptDef()->Prop_AddFlt("Editor scale", m_editorScale, 0, 0.01f, 1000.0f)->nSlayEdPropType = 2;
	if (managerFlags & 0x40000)
		GetClassScriptDef()->Prop_AddFlt("Uniform scale", m_objectScale, 0, 0.01f, 1000.0f)->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddStr("Unit", strUnit, 8);
	GetClassScriptDef()->Prop_AddInstPtr("Tie to sector of...", m_tieToSector, 0);
	GetClassScriptDef()->Prop_AddInstPtr("Tie to stream group", m_tieToStreamGroup, 0);
	GetClassScriptDef()->Prop_AddBool("Ghosted?", m_ghosted, 0);

	GetClassScriptDef()->Prop_AddFlg_Begin_("Trigger Flags", m_triggerFlags, 0, __FILE__, __LINE__)->SetHelpText("Affects the behavior of how this object responds to trigger events")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddFlgBit("Trigger Toggles", m_triggerFlags, 0, TriggerToggles)->SetHelpText("This object will toggle the trigger status of whoever it is supposed to trigger, meaining it may UnTrigger");
	GetClassScriptDef()->Prop_AddFlgBit("Be triggered only once", m_triggerFlags, 0, TriggerOnlyOnce)->SetHelpText("This object may only be triggered once, and not UnTriggered");
	GetClassScriptDef()->Prop_AddFlgBit("Ignore UnTriggeres", m_triggerFlags, 0, IgnoreUnTriggers)->SetHelpText("Whenever this object is UnTriggered, it is ignored");
	GetClassScriptDef()->Prop_AddFlgBit("Apply UnTrigger", m_triggerFlags, 0, ApplyUnTrigger)->SetHelpText("Whenever this object triggers another, it will call UnTrigger instead of Trigger");
	GetClassScriptDef()->Prop_AddFlgBit("Triggers Cinematics", m_triggerFlags, 0, CinematicTrigger)->SetHelpText("This object attempts to start a cinematic sequence in another object.");
	GetClassScriptDef()->Prop_AddFlgBit("Trigger at startup", m_triggerFlags, 0, TriggerAtStartup)->SetHelpText("This object will be triggered immediately after the map is loaded");
	GetClassScriptDef()->Prop_AddFlgBit("Ignore trigger loops", m_triggerFlags, 0, IgnoreTriggerLoops)->SetHelpText("When not set, this object will check for trigger loops (like where A triggers B triggers A, etc)");
	GetClassScriptDef()->Prop_AddFlg_End();

	GetClassScriptDef()->Prop_AddInstPtrList<IObject>("Pass-through triggers", m_dPassthroughTrigger, 8, 0)->SetHelpText("This target object will be triggered immediately after I am triggered")->nSlayEdPropType = 2;
	GetClassScriptDef()->Prop_AddStr("Target Cinematic Sequence", m_strTargetCinematicSequence, 0)->SetHelpText("If this object sends cinematics triggers, this is the name of the sequence to start.");
	GetClassScriptDef()->Prop_AddBool("Target Cinematic Relative", m_bCinematicTriggerRelative, 0)->SetHelpText("If true, the target object will start the given cinematic at its current matrix, not its original matrix.");
	GetClassScriptDef()->Prop_AddBool("Transform Cinematics", m_bTransformCinematics, 0)->SetHelpText("If true, all the cinematic sequences will move / rotate with this object when the object is moved / rotated in Design mode.");
	GetClassScriptDef()->Prop_AddFlt("Gravity Scale", m_scaleGravity, 0, -1e38f, 1e38f)->SetHelpText("The gravity applied to this object will have this factor applied to it.");

	GetClassScriptDef()->Prop_AddInstPtr("Enabler Class", m_pEnabler, 0);
	GetClassScriptDef()->Prop_AddIGrp_("Health", m_health, 0, __FILE__, __LINE__);
	GetClassScriptDef()->Prop_AddInstPtr("Trigger When Dead", m_pTriggerWhenDead, 0);


	GetClassScriptDef()->Prop_AddStr("Generic Speaker Tag", m_SpeakerTag, 0)->SetHelpText("The three letter identifier for this object's generic dialogue name");
	GetClassScriptDef()->Prop_AddStr("Specific Speaker Tag", m_DialogueTag, 0)->SetHelpText("The three letter identifier for this object's specific dialogue name");


	GetClassScriptDef()->Prop_AddBool("Don't Block Navmesh", m_bDisallowBlocking, 0)->SetHelpText("If TRUE, this object will not block navmesh polys.");


	GetClassScriptDef()->Prop_AddGrpList_("Light Effects", m_dLightEffects, 16, 0, __FILE__, __LINE__);

	GetClassScriptDef()->Prop_AddInstPtr("Parent", m_pParent, 0)->SetHelpText("Parent of this Object.");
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

void IObject::SerializeClass(TArchive& aArchive) // FUNCTION: SHH 0x1033c610
{
	IInstance::SerializeClass(aArchive);
	if (aArchive.version < 0x42002)
	{
		if (aArchive.version < 0x40000)
		{
			int nID = 0;
			if (aArchive.version >= 0x3000f)
			{
				aArchive << nID;
			}
			else if (aArchive.version >= 0x20053)
			{
				bool dummy;
				aArchive << dummy;
				if (dummy)
					aArchive << nID;
			}
		}

		if (aArchive.version > 0x20026 && aArchive.version <= 0x20051)
		{
			int nParentID = -1;
			TArray<int> aChildIDList;
			aArchive << nParentID;
			aArchive << aChildIDList;
		}

		if (aArchive.version >= 0x40012)
		{
			aArchive << m_pCinematics;
			if (aArchive.IsReading() && m_pCinematics)
				m_pCinematics->Init(this);
		}
		else if (aArchive.version > 0x20028)
		{
			TKeyframeList aKeyframeList;
			int nTotal = aKeyframeList.Length();
			aArchive << nTotal;
			if (aArchive.IsReading())
			{
				for (int i = 0; i < nTotal; i++)
				{
					TString strName;
					aArchive << strName;
					int j = 0;
					int nCount = aKeyframeList.Length();
					if (nCount == 1)
					{
						j = 0;
					}
					else
					{
						for (; j < nCount; j++)
						{
							if (aKeyframeList[j]->m_strName == strName)
								break;
						}
					}
					aArchive.SizePush();
					if (j != nCount)
					{
						aKeyframeList[j]->Serialize(aArchive);
						aKeyframeList[j]->m_initialMatrix = m_matrix;
					}
					aArchive.SizePop();
				}
				if (nTotal)
				{
					m_pCinematics = new TCinematics;
					m_pCinematics->Init(this);
					for (int i = 0; i < nTotal; i++)
						m_pCinematics->NewCinematic(aKeyframeList[i]);
				}
			}
			else
			{
				for (int i = 0; i < nTotal; i++)
				{
					TKeyframe* pKeyframe = aKeyframeList[i];
					aArchive << pKeyframe->m_strName;
					aArchive.SizePush();
					pKeyframe->Serialize(aArchive);
					aArchive.SizePop();
				}
			}
		}
	}
}































void IObject::FixupInstancePtrs() // FUNCTION: SHH 0x1033cae0
{
	IInstance::FixupInstancePtrs();
}





void IObject::UpdateIDLinks(TIDLinkHash& aIDLinkHash, unsigned int nUpdateTypes) // FUNCTION: SHH 0x1033cb00
{
	IInstance::UpdateIDLinks(aIDLinkHash, nUpdateTypes);

	if (nUpdateTypes & UpdateHierarchy)
	{
		if (m_dChildren.Length())
		{
			TArray<IInstancePtr<IObject> > aChildList(m_dChildren);
			m_dChildren.Clear();

			for (int i = 0, nCount = aChildList.Length(); i < nCount; ++i)
			{
				IObject* pChild = rtti_cast<IObject>(aIDLinkHash.Find((unsigned int)(IObject*)aChildList[i]));
				if (pChild)
					pChild->Hier_SetParent(this);
			}
		}

		if (IObject* pParent = rtti_cast<IObject>(aIDLinkHash.Find((unsigned int)(IObject*)m_pParent)))
		{
			if (!pParent->Hier_IsChild(this) && !pParent->Hier_IsChild((IObject*)GetID()))
			{
				m_pParent = (IObject*)NULL;
				Hier_SetParent(pParent);
			}
		}
	}
}








bool IObject::IsInstanceRef(IInstance* pInstance, unsigned int nUpdateTypes) // FUNCTION: SHH 0x1033cd10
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


CINESTATE IObject::Cine_Play(CINESTATE nNewState, bool bRelative) // FUNCTION: SHH 0x1033d160
{



	CINESTATE nOldState = m_nCineState;




	Event_ActivatedByPhysics();


	m_nCineState = nNewState;


	if (m_pCinematics && !Disabled() && nOldState != nNewState)
	{






		if (nNewState == CINESTATE_STOP)
		{
			m_pCinematics->m_bPositionLocked = false;
			m_pCinematics->m_bOrientationLocked = false;
			for (unsigned int i = 0; i < m_dChildren.Length(); i++)
			{

				IObject* pChild = m_dChildren[i];


				if (pChild && pChild->m_pCinematics && pChild->m_pCinematics != m_pCinematics)
					pChild->Event_DeactivatedByPhysics();
			}

			IObject* pParent = m_pParent;

			if (pParent && m_pCinematics && pParent->m_pCinematics != m_pCinematics)
				Hier_SetParent(pParent);

			Event_CineEnd();

			static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->RemoveObject(this);
			if (!TGO::RunningEditor() && TGO::GetPlayer() == this)
				m_pCinematics = 0;
		}
		else
		{
			if (!bRelative)
			{



				if (nNewState == CINESTATE_RESUME)

					m_nCineState = CINESTATE_PLAY;
				else
					Cine_ResetTime();

				if (m_pCinematics->IsTransformationApplicable())
				{

					TGO::MoveTo(this, 0.0f, Mtx_GetKeyframeWorld(), false);
				}
			}




			for (unsigned int i = 0; i < m_dChildren.Length(); i++)
			{






				IObject* pChild = m_dChildren[i];

				if (pChild && (!pChild->m_pCinematics || pChild->m_pCinematics == m_pCinematics))
					pChild->Cine_Play(nNewState, bRelative);

				else if (pChild)
				{


					Event_ActivatedByPhysics();
				}
			}



			if (nOldState == CINESTATE_STOP)
			{
				Event_CineStart(0);

				static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->AddObject(this);
			}
		}
	}


	return nOldState;
}
void IObject::CinematicsTrigger(const TString& strSequence, bool bRelative, CINESTATE eCineState) // FUNCTION: SHH 0x1033d540
{
	if (m_pCinematics)
	{
		int nIndex = m_pCinematics->Find(*strSequence);
		if (nIndex < 0)

			Warning(WARNING_LevelDesign, TString("Object '%s' has no cinematic named '%s'.", m_instanceName.ToCharPtr(), *strSequence));
		else
		{


			if (Ghosted())
				UnGhost();

			Cine_Select(nIndex);
			Cine_Play(eCineState, bRelative);
		}
	}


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
bool IObject::GlobalSendTrigger(IObject* pObject, bool unTrigger, IObject* pFrom, bool _bCinematicsTrigger, const TString* pCinematicName, bool bRelative) // FUNCTION: SHH 0x1033d860
{
	bool bReturn = true;
	int ErrorCode = 0;

	TTriggerInfo aDummyData;
	bool bResultUntrigger = false;
	bool bResultCinematics = false;
	if (pFrom)
		aDummyData.m_TriggerFilter = pFrom->m_DEBUG_TriggerFilter;
	unsigned int nTriggerEventID = TGO::AddNewTriggerEvent(aDummyData);

	if (pObject->m_sleepData.Asleep())
		TGO::WakeObject(pObject);

	bool bCinematicsTrigger = _bCinematicsTrigger;
	if (bCinematicsTrigger)
	{
		if (!pObject->m_pCinematics || (pObject->m_pCinematics->GetCinematicList().Length() != 1 && (!pCinematicName || pObject->m_pCinematics->Find(**pCinematicName) < 0)))
		{
			pObject->ObjLog(TString("IObject::GlobalSendTrigger : Object '%s' has no cinematic with specified name : converting to a regular trigger.", pObject->m_instanceName.ToCharPtr()));
			bCinematicsTrigger = false;
		}
		else if (pObject->Cine_GetState() == CINESTATE_DIRECTOR_PLAYING)
		{
			pObject->ObjLog(TString("%s : CinematicsTrigger called on object that is under director control: converting to a regular trigger.", pObject->m_instanceName.ToCharPtr()));
			bCinematicsTrigger = false;
		}
	}

	if (!pObject->EnablerEnabled())
	{
		bReturn = false;
		ErrorCode = 1;
	}

	if (bReturn && (pObject->Disabled() || pObject->m_waitingForDeletion))
	{
		if (pObject->Disabled() == 1)
		{
			TGO::UIMessage(TString("You are triggering an object of type '%s' (id=0x%08X), which failed to properly init", pObject->GetScriptName(), pObject->id), true, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);
		}
		ErrorCode = 4;
		bReturn = false;
	}

	if (bReturn && !bCinematicsTrigger && !unTrigger)
	{
		if ((pObject->m_triggerFlags & (0x80000000 | TriggerOnlyOnce)) == (0x80000000 | TriggerOnlyOnce))
		{
			bReturn = false;
			ErrorCode = 2;
		}
	}

	int nTriggerStackDepth = 0;
	if (bReturn && pFrom && !(pFrom->m_triggerFlags & IgnoreTriggerLoops))
	{
		for (IObject* pScan = pFrom->m_pPreviousTrigger; pScan && pScan != pFrom; pScan = pScan->m_pPreviousTrigger)
		{
			if (pScan == pObject)
			{
				bReturn = false;
				ErrorCode = 3;
			}
			nTriggerStackDepth++;
			if (nTriggerStackDepth > 64)
			{
				TString message("You have an infinite trigger loop:\n");
				nTriggerStackDepth = 0;
				for (IObject* pScan = pFrom; pScan && pScan != pFrom; pScan = pScan->m_pPreviousTrigger)
				{
					message.Append(TString("  %s (id %d)\n", pScan->GetScriptName(), pScan->id));
					nTriggerStackDepth++;
					if (nTriggerStackDepth == 8)
						break;
				}
				Abort(message);
			}
		}
	}

	bool passThrough = false;
	bool passThroughUntrigger = false;
	if (bReturn)
	{
		if (pFrom != pObject && pFrom)
			pObject->m_pPreviousTrigger = pFrom;

		bool doIToggle = pFrom && (pFrom->m_triggerFlags & TriggerToggles);
		bool alwaysUnTrigger = pFrom && (pFrom->m_triggerFlags & ApplyUnTrigger);

		if (bCinematicsTrigger && !unTrigger)
		{
			if (IStandard->base.pIF->pStaticParams)
			{
				if (TGO::PlayCinematics())
				{
					pObject->CinematicsTrigger(*pCinematicName, bRelative, CINESTATE_PLAY);
					bResultCinematics = true;
					passThrough = true;
				}
				else
				{
					if (pCinematicName)
					{
						TGO::UIMessage(TString("IObject '%s' : Cinematic '%s' not being played.", pObject->m_instanceName.ToCharPtr(), **pCinematicName), false, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);
					}
					ErrorCode = 5;
					bReturn = false;
				}
			}
			else
			{
				ErrorCode = 6;
				bReturn = false;
			}
		}
		else if (!unTrigger)
		{
			if ((doIToggle && (pObject->m_triggerFlags & 0x80000000)) || alwaysUnTrigger)
			{
				pObject->UnTrigger();
				bResultUntrigger = true;
				pObject->m_triggerFlags &= ~0x80000000;
				passThrough = true;
				passThroughUntrigger = true;
			}
			else
			{
				pObject->Trigger();
				pObject->m_triggerFlags |= 0x80000000;
				passThrough = true;
				pObject->UnGhost();
			}
			TGO::WakeObject(pObject);
		}
		else
		{
			if (pObject->m_triggerFlags & IgnoreUnTriggers)
			{
				pObject->m_pPreviousTrigger = (IObject*)NULL;
				bReturn = false;
				ErrorCode = 7;
			}
			else
			{
				pObject->UnTrigger();
				bResultUntrigger = true;
				pObject->m_triggerFlags |= 0x80000000;
				passThrough = true;
				passThroughUntrigger = true;
				TGO::WakeObject(pObject);
			}
		}
	}

	if (bReturn && passThrough)
	{
		for (int ii = 0; ii < pObject->m_dPassthroughTrigger.Length(); ++ii)
		{
			IObject* pPassThrough = pObject->m_dPassthroughTrigger[ii];
			if (pPassThrough && pPassThrough != pObject)
				pObject->SendTrigger(pPassThrough, passThroughUntrigger);
		}
	}

	pObject->m_pPreviousTrigger = (IObject*)NULL;

	if (IStandard->base.pIF->pStaticParams)
	{
		char szStrDest[256];
		char szStrFrom[256];
		sprintf(szStrDest, "%s", pObject->m_instanceName.ToCharPtr());
		unsigned int nStrDest = StrLen(szStrDest);
		if (nStrDest == 0)
			sprintf(szStrDest, "%s", pObject->GetScriptName());
		sprintf(szStrDest, "%s [%d]", szStrDest, pObject->GetID());

		StrCpy(szStrFrom, "[Unk. Source]");
		if (pFrom)
		{
			sprintf(szStrFrom, "%s", pFrom->m_instanceName.ToCharPtr());
			if (StrLen(szStrFrom) == 0)
				sprintf(szStrFrom, "%s", pFrom->GetScriptName());
			sprintf(szStrFrom, "%s [%d]", szStrFrom, pFrom->GetID());
		}

		if (!bReturn)
		{
			static const char* s_szErrors[] = {
				"None",
				"Object is not enabled",
				"Object is set to trigger once and has already been triggered",
				"Loop detected",
				"Object is waiting for deletion",
				"Cinematic trigger but there is no cinematic playing",
				"Engine not initialized yet",
				"Object is set to ignore untriggers"
			};
			sprintf(szStrDest, "%s Error: %s", szStrFrom, s_szErrors[ErrorCode]);
		}

		TTriggerInfo aTriggerInfo((const char*)szStrDest, (const char*)szStrFrom, bReturn, nTriggerStackDepth, bResultUntrigger, bResultCinematics, pCinematicName, bRelative, pFrom ? pFrom->m_DEBUG_TriggerFilter : 0);
		aTriggerInfo.nEventID = nTriggerEventID;
		TGO::AddNewTriggerEvent(aTriggerInfo);
	}

	return bReturn;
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
void IObject::Cine_Tick(float fElapsed) // FUNCTION: SHH 0x1033e860
{
	if (m_pCinematics)
	{










		float fNewTime = m_pCinematics->GetTime() + m_pCinematics->GetTimeScale() * fElapsed;

		if (m_pCinematics->IsTransformationApplicable())
		{
			bool bEnableGravity = m_enableGravity;

			CINE_UPDATEMODE eTranslationMode = m_pCinematics->GetCurrentCinematic()->GetTranslationUpdateMode();
			CINE_UPDATEMODE eOrientationMode = m_pCinematics->GetCurrentCinematic()->GetOrientationUpdateMode();

			if (eTranslationMode != CINE_UPDATEMODE_FREE || eOrientationMode != CINE_UPDATEMODE_FREE)
			{
				TMatrix4 tmRelative;
				TMatrix4 tmNew;
				if (eTranslationMode == CINE_UPDATEMODE_RELATIVE || eOrientationMode == CINE_UPDATEMODE_RELATIVE)
				{

					TMatrix4 tmBefore = Mtx_GetKeyframeWorld();
					TMatrix4 after = Mtx_GetKeyframeWorld(fNewTime);

					TMatrix4 beforeInverse;

					Matrix4Inverse(&beforeInverse, &tmBefore);

					TMatrix4 delta = beforeInverse * after;



					tmRelative = Mtx_GetWorld() * delta;
				}

				switch (eOrientationMode)
				{
				case CINE_UPDATEMODE_FREE:
					tmNew = Mtx_GetWorld();
					break;
				case CINE_UPDATEMODE_RELATIVE:
					tmNew = tmRelative;
					break;

				case CINE_UPDATEMODE_LOCKED:
					tmNew = Mtx_GetKeyframeWorld(fNewTime);
					break;
				}
				switch (eTranslationMode)
				{
				case CINE_UPDATEMODE_FREE:
					tmNew.rl = m_matrix.rl;
					break;

				case CINE_UPDATEMODE_RELATIVE:
					tmNew.rl = tmRelative.rl;
					break;

				case CINE_UPDATEMODE_LOCKED:
					tmNew.rl = Mtx_GetKeyframeWorld(fNewTime).rl;

					m_enableGravity = false;








					m_velocity.Zero();
					break;
				}
				TVector vOldPos(m_matrix.rl);



				m_pCinematics->m_bPositionLocked = false;
				m_pCinematics->m_bOrientationLocked = false;


				Mtx_SetWorld(tmNew, true);
				TVector vNewPos(m_matrix.rl);
				switch (eTranslationMode)
				{
				case CINE_UPDATEMODE_FREE:
					m_pCinematics->m_cinematicSpeed = 0.0f;
					break;
				default:

					m_pCinematics->m_cinematicSpeed = ((vNewPos - vOldPos) / (m_pCinematics->GetTimeScale() * fElapsed)).Length();


					break;
				}
			}
			else
				m_pCinematics->m_cinematicSpeed = 0.0f;

			m_enableGravity = bEnableGravity;
			m_pCinematics->m_bPositionLocked = eTranslationMode == CINE_UPDATEMODE_LOCKED;
			m_pCinematics->m_bOrientationLocked = eOrientationMode == CINE_UPDATEMODE_LOCKED;
		}




		m_pCinematics->Elapse(fElapsed);

		if (m_nCineState != CINESTATE_DIRECTOR_PLAYING && Cine_IsFinished())

			Cine_Play(CINESTATE_STOP, false);
	}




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









void IObject::Tick(const TGTickParams& params) // STUB: SHH 0x1033f3a0 // Retail calls TVector::Normal out of line; VC8 expands it here, and a reduced Tick (no SetAverageVelocity line) declines it, so the decision depends on code we have not identified.
{
	if (m_useTickVelocities)
	{


		if (GetOldLocation().x >= 1e38f)

			SetOldLocation(m_matrix.rl);

		else if (params.elapsed > 0.0f)
		{

			TVector newVelocity = (m_matrix.rl - GetOldLocation()) / params.elapsed;









			float fSpeed = newVelocity.Length();
			if (fSpeed < 300.0f || fSpeed - GetInstantanousVelocity().Length() < 300.0f)

				SetInstantanousVelocity(newVelocity);
			else


				SetInstantanousVelocity(newVelocity.Normal() * 300.0f);

			SetAverageVelocity(GetAverageVelocity() * 0.95f + GetInstantanousVelocity() * 0.05f);
			SetOldLocation(m_matrix.rl);
		}
	}















	if (m_nCineState == CINESTATE_PLAY && !static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->IsPaused(this))



		Cine_Tick(params.elapsed);



	if (m_pCinematics && m_nCineState != CINESTATE_DIRECTOR_PLAYING && static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->IsPaused(this))

		m_pCinematics->PausedTick();



	if (m_pNavMeshBlocker && GetAverageVelocity().LengthSquared() > 1e-6f)
	{



		if ((managerFlags & MANAGERFLAG_UNK100) > 0)
		{
			TTimerManager::PushTimer(__FILE__, __LINE__, "NavMeshBlocker_Tick_Chars");
			m_pNavMeshBlocker->Tick(this);
			TTimerManager::PopTimer(__FILE__, __LINE__);
		}
		else
		{
			TTimerManager::PushTimer(__FILE__, __LINE__, "NavMeshBlocker_Tick_Other");
			m_pNavMeshBlocker->Tick(this);
			TTimerManager::PopTimer(__FILE__, __LINE__);
		}
	}







	if (Cine_IsPlaying())
	{
		TArray<IInstancePtr<IObject> >& aChildren = m_dChildren;
		for (unsigned int i = 0; i < aChildren.Length(); i++)
		{
			IObject* pChild = aChildren[i];
			if (pChild && !(pChild->managerFlags & MANAGERFLAG_UNK8))

				pChild->Tick(params);
		}
	}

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

}void IObject::Render_Debug(const TDebugDrawOptions& options) // STUB: SHH 0x1033fa30
{
	if (options.drawBoundingSpheres && Mesh() && Mesh()->m_pModel.IsPtrValid())
	{
		TResource<TRndModel> pModel = Mesh()->m_pModel;
		for (int i = 0; i < pModel->GetNumMeshes(); i++)
		{
			TBoundSphere sphere;
			Mesh()->m_pModel->GetMesh(i)->GetBoundSphere(sphere);
			TRnd3DPrim::Line(m4Identity, sphere.GetCenter(), m_matrix.rl, 2.0f, TRGBA(1.0f, 1.0f, 1.0f, 1.0f), false, -1);
			TMatrix4 identity(true);
			identity.rl = sphere.GetCenter();
			TRnd3DPrim::Sphere(identity, sphere.GetRadius(), Render_QueryDebugColor(), 6, 6, true, false, -1);
		}
	}
	if (options.drawCinematics && Cine_IsOnSpline())
	{
		TRGBA color(0.0f, 0.0f, 1.0f, 0.5f);
		TMatrix4 tmWorld = Mtx_GetWorld();
		TRnd3DPrim::Sphere(tmWorld, 8.0f, color, 12, 12, false, false, -1);
		TRnd3DPrim::Line(tmWorld, tmWorld.rl, tmWorld.rl + tmWorld.rz.Normal() * 200.0f, 3.0f, color, false, -1);
		color = TRGBA(0.0f, 1.0f, 0.0f, 0.5f);
		tmWorld = Mtx_GetKeyframeWorld();
		TRnd3DPrim::Sphere(tmWorld, 8.0f, color, 12, 12, false, false, -1);
		TRnd3DPrim::Line(tmWorld, tmWorld.rl, tmWorld.rl + tmWorld.rz.Normal() * 200.0f, 3.0f, color, false, -1);
	}
	if (options.drawAttachments)
	{
		Render_DebugAttachments(options);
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
}TMatrix4 IObject::Mtx_GetKeyframeHierarchyRelative(float fTime, TCinematic* pCinematic) const // STUB: SHH 0x10340dc0 // frame equal; retail calls TMatrix4x4::Set for the product's return copy (inline budget), ours expands it.
{
	TMatrix4 matrix;

	if (pCinematic)
	{
		matrix = pCinematic->Mtx_GetKeyframeRelative(fTime);
	}
	else if (m_pCinematics)
	{
		matrix = m_pCinematics->Mtx_GetKeyframeRelative(fTime);
	}
	else
	{
		IObject* pParent = Hier_GetParent();
		if (pParent)
		{
			matrix = pParent->Mtx_GetKeyframeHierarchyRelative(pParent->Cine_GetTime(), NULL);
		}
		else
		{
			TMatrix4x4 tm(Mtx_GetWorld());
			TMatrix4x4 inv;
			TMatrix4x4Methods::BuildInverse(tm, inv);
			matrix = inv * TMatrix4x4(Mtx_GetWorld());







		}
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
void IObject::SetVelocity(const TVector& incoming) // FUNCTION: SHH 0x10341160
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
void IObject::SetAverageVelocity(const TVector& v) // FUNCTION: SHH 0x10341330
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

void IObject::Hier_Reorder(IObject* pObject, IObject* pAfter) // FUNCTION: SHH 0x10341640
{
	m_dChildren.RemoveItem(pObject);
	m_dChildren.InsertAtIndex(m_dChildren.Idx(pAfter) + 1, pObject);
}

void IObject::Hier_ReorderLast(IObject* pObject) // FUNCTION: SHH 0x10341770
{
	m_dChildren.RemoveItem(pObject);
	m_dChildren.InsertAtIndex(m_dChildren.Length(), pObject);
}

void IObject::GetAsTarget(TGTargetProspect& aProspect, const IObject* pTriggerer, const TGTargeterTransform& aTransform) const // FUNCTION: SHH 0x10341860
{
	TTimerManager::PushTimer(__FILE__, __LINE__, "GetAsTarget");
	aProspect.id = id;
	aProspect.type = GTARGETTYPE_NONE;
	TVector vDelta = Mtx_GetWorld().rl - aTransform.pos;
	TVector vRel = Matrix3TransformVector(aTransform.invRotation, vDelta);

	aProspect.xzDistSq = TVector2(vRel.x, vRel.z).LengthSquared();
	float angle = MATan(vRel.z, vRel.x);
	if (angle > 3.14159265f)
		angle -= 6.2831853f;
	else if (angle < -3.14159265f)
		angle += 6.2831853f;
	aProspect.angle = (short)(angle * 57.2957795f);
	aProspect.y = vRel.y;









	TTimerManager::PopTimer(__FILE__, __LINE__);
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

void IObject::Mtx_SetWorld(const TMatrix4& _input, bool bUpdateRigidBodies) // FUNCTION: SHH 0x10342350
{















	ASSERTMSG(_input.ValidNumbers(), TErrorString("Mtx_SetWorld on object of type %s, id 0x%08x [<%.2f %.2f %.2f> <%.2f %.2f %.2f> <%.2f %.2f %.2f> <%.2f %.2f %.2f>]", GetScriptName(), id, _input.rx.x, _input.rx.y, _input.rx.z, _input.ry.x, _input.ry.y, _input.ry.z, _input.rz.x, _input.rz.y, _input.rz.z, _input.rl.x, _input.rl.y, _input.rl.z));





	TMatrix4 input(_input);
	if (bUpdateRigidBodies)
		SynchronizeRigidBodies(input, true);

	if (m_pCinematics && !m_beingMovedByParent)
	{

		if (m_pCinematics->m_bPositionLocked && m_pCinematics->m_bOrientationLocked)


			return;
		if (m_pCinematics->m_bPositionLocked)

			input.rl = m_matrix.rl;

		if (m_pCinematics->m_bOrientationLocked)
		{
			input.rx = m_matrix.rx;
			input.ry = m_matrix.ry;
			input.rz = m_matrix.rz;
		}
	}

	bool bPositionChanged = m_matrix.rl != input.rl;





	if (!TGO::RunningEditor() && bPositionChanged)
	{
		if (unk15D)
		{
			// NOTE: the original leaves this branch empty (retail jumps over it; the X360 line table goes from this test to the else). `if (!unk15D && gGame)` drops a jmp.
		}


		else if (gGame)
			gGame->m_pManagerObject->AddToDirtySectorList(this);
	}



	m_matrix = input;

	if (m_dChildren.Length())
	{
		for (int i = 0, n = m_dChildren.Length(); i < n; i++)
		{
			IObject* pChild = m_dChildren[i];

			if (pChild && !pChild->Cine_IsPlaying())
			{
				pChild->Mtx_SetRelative(m4Identity);
				TGMMesh* pMesh = pChild->Mesh();
				if (pMesh && !(pChild->managerFlags & MANAGERFLAG_UNK8))
					pMesh->Update_Base(pChild->Mtx_GetWorld(), 0.0f, 1.0f, TVector::ZERO);
			}
		}
	}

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

bool IObject::Phys_GetOBB(TBoundBox& bound) // STUB: SHH 0x10342db0 // The second product goes through an explicit TVector temporary (X360 _d line 3000 is 4 instructions longer than 2999); retail declines the copy constructor's nested TVector::Set there (/Ob1 budget), ours expands it.
{
	TGMMesh* pMesh = Mesh();
	if (pMesh && pMesh->m_pModel != NULL)
	{
		pMesh->m_pModel->GetLocalBoundBox(0, bound);
		bound.m_vMin = m_matrix * bound.m_vMin;
		bound.m_vMax = TVector(m_matrix * bound.m_vMax);
		return true;
	}
	return physics::helpers::GetObjectAABB(bound, this);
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

int IObject::GetStreamGroupIndexForObject(IObject* pObject) // FUNCTION: SHH 0x10343440
{
	int nIndex = -1;

	if (pObject && (pObject->m_tieToStreamGroup != 0))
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

// FUNCTION: SHH 0x10347d70 ??$AddProp@M@TXMLPropertyTemplate@InstanceTemplates@@QAEXPBDAAM@Z
// FUNCTION: SHH 0x103480c0 ??$AddProp@_N@TXMLPropertyTemplate@InstanceTemplates@@QAEXPBDAA_N@Z
// FUNCTION: SHH 0x10348760 ?XML_Serialize@?$TXMLPropertyChildValue@M@InstanceTemplates@@UAEXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH 0x103487a0 ?SetData@?$TXMLPropertyImpl@M@InstanceTemplates@@UBEXQAX@Z
// FUNCTION: SHH 0x103487e0 ?SetDefault@?$TXMLPropertyImpl@M@InstanceTemplates@@UBEXQAX0@Z
// FUNCTION: SHH 0x10348830 ?IsEqual@?$TXMLPropertyImpl@M@InstanceTemplates@@UBE_NQAX@Z
// FUNCTION: SHH 0x10348890 ?XML_Serialize@?$TXMLPropertyChildValue@_N@InstanceTemplates@@UAEXAAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH 0x103488d0 ?SetData@?$TXMLPropertyImpl@_N@InstanceTemplates@@UBEXQAX@Z
// FUNCTION: SHH 0x10348910 ?SetDefault@?$TXMLPropertyImpl@_N@InstanceTemplates@@UBEXQAX0@Z
// FUNCTION: SHH 0x10348960 ?IsEqual@?$TXMLPropertyImpl@_N@InstanceTemplates@@UBE_NQAX@Z

// FUNCTION: SHH 0x1034abd0 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTLightEffectInfo@@@@UTLightEffectInfo@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x1034b500 ??_G?$TScriptDefTemplate@UIObject@@@@UAEPAXI@Z

// FUNCTION: SHH 0x103479f0 ?Find@?$THash@PAUIInstance@@@@QAEPAUIInstance@@I@Z
template IInstance* THash<IInstance*>::Find(unsigned int);
// FUNCTION: SHH 0x10349370 ?Insert@?$TArray@U?$IInstancePtr@UIObject@@@@@@QAEPAU?$IInstancePtr@UIObject@@@@PAU2@ABU2@@Z
template IInstancePtr<IObject>* TArray<IInstancePtr<IObject> >::Insert(IInstancePtr<IObject>*, IInstancePtr<IObject> const&);
// FUNCTION: SHH 0x10349a20 ?FindItem@?$THash@PAUIInstance@@@@QBE?AUiterator@1@I@Z
template THash<IInstance*>::iterator THash<IInstance*>::FindItem(unsigned int)const ;

// FUNCTION: SHH 0x10348240 ??$Prop_AddDataPtr@UTCinematics@@@TPropertySystem@@QAEPAUTProperty@@PBDAAPAUTCinematics@@G@Z
// FUNCTION: SHH 0x103483e0 ?GetTypeInfo@TProperty_DataInterface@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10348410 ?IsTypeOf@TProperty_DataInterface@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10348490 ?GetParentTypeInfo@TProperty_DataInterface@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x103484c0 ?GetTypeName@TProperty_DataInterface@@UAEPBDXZ
// FUNCTION: SHH 0x103489b0 ?GetTypeInfo@?$TProperty_DataPtr@UTCinematics@@@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x103489e0 ?IsTypeOf@?$TProperty_DataPtr@UTCinematics@@@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10348a60 ?GetParentTypeInfo@?$TProperty_DataPtr@UTCinematics@@@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10348a90 ?GetTypeName@?$TProperty_DataPtr@UTCinematics@@@@UAEPBDXZ
// FUNCTION: SHH 0x10348ab0 ??1?$TProperty_DataPtr@UTCinematics@@@@UAE@XZ
// FUNCTION: SHH 0x10348ae0 ?NewProperty@?$TProperty_DataPtr@UTCinematics@@@@UBEPAUTProperty@@XZ
// FUNCTION: SHH 0x10348b90 ?GetPropType@?$TProperty_DataPtr@UTCinematics@@@@UBEIXZ
// FUNCTION: SHH 0x10348bb0 ?GetPropTypeName@?$TProperty_DataPtr@UTCinematics@@@@UBEPBDXZ
// FUNCTION: SHH 0x10348bd0 ?SetString@?$TProperty_DataPtr@UTCinematics@@@@UAEXABUTString@@QAXF@Z
// FUNCTION: SHH 0x10348cd0 ?GetString@?$TProperty_DataPtr@UTCinematics@@@@UBE?AUTString@@QAXF@Z
// FUNCTION: SHH 0x10348d10 ?GetListLength@?$TProperty_DataPtr@UTCinematics@@@@UBEHQAX@Z
// FUNCTION: SHH 0x10348e20 ?GetValue@?$TProperty_DataPtr@UTCinematics@@@@MBEAAPAUTCinematics@@QAXF@Z
// FUNCTION: SHH 0x10348f40 ?Serialize@?$TProperty_DataPtr@UTCinematics@@@@MAEXAAUTArchive@@PAX1F@Z
// FUNCTION: SHH 0x10348fa0 ?Constrain@?$TProperty_DataPtr@UTCinematics@@@@MAEXPAXF@Z
// FUNCTION: SHH 0x10348fb0 ?UpdateRefLinks@?$TProperty_DataPtr@UTCinematics@@@@MAEXQAXAAU?$THash@PAE@@H@Z
// FUNCTION: SHH 0x10349010 ?IsRef@?$TProperty_DataPtr@UTCinematics@@@@MAE_NQAXPAEH@Z
// FUNCTION: SHH 0x10349090 ?UpdateRef@?$TProperty_DataPtr@UTCinematics@@@@MAEXQAXPAE1H@Z
// FUNCTION: SHH 0x103490f0 ?AccumulateRef@?$TProperty_DataPtr@UTCinematics@@@@MAEXQAXAAU?$TArray@PAE@@H@Z
// FUNCTION: SHH 0x10349150 ??_G?$TProperty_DataPtr@UTCinematics@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103491a0 ??_GTProperty_DataInterface@@UAEPAXI@Z
// FUNCTION: SHH 0x1034ac10 ??$MoveBackwards@PAU?$IInstancePtr@UIObject@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIObject@@@@00@Z
// FUNCTION: SHH 0x10346190 ??0TTriggerInfo@@QAE@XZ
// FUNCTION: SHH 0x10346270 ??0TTriggerInfo@@QAE@ABUTString@@0_NH11PBU1@1H@Z
// FUNCTION: SHH 0x10346390 ??4TBoundSphere@@QAEAAU0@ABU0@@Z
