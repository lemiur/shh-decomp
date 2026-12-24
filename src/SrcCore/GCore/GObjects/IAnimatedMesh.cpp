// include: c:\slayer\PC
#include "RenderAPI.h"
#include <Slayer\standard\TPropertySystem.h>
#include "StdDynArray.hpp"
#include "IAnimatedMesh.h"
#include "InstanceManager.h"
#include "../../GMesh/GMAnimMesh.h"
#include "TProperty.h"
#include "StdRtti.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "GPhysicsInterface.h"
#include "../THavokRagdollManager.h"
#include "RndModel.hpp"
#include "GO.h"
#include "GWatchState.h"
#include "IMessenger.h"
#include "IPickup.h"
#include "ICharacter.h"
#include "../../../Slayer/Standard/StdTime.h"
#include "VariableOperationNames.h"
static inline TEInterface* IEngine() { return IStandard->base.pIF; }
INSTANCE_IMPLEMENT(IAnimatedMesh, IMesh) // FUNCTION: SHH 0x1034b550 // FUNCTION: SHH 0x1034b560 // FUNCTION: SHH 0x1034b570 // FUNCTION: SHH 0x1034b580 // FUNCTION: SHH 0x1034b590

TArray<TString> IAnimatedMesh::m_dSequenceList; // GLOBAL: SHH 0x11a950fc











// Starts as a keyframed mesh that animates at any distance and keeps ticking during cinematics. Also adds the
// two built-in entries to the shared list of sequence names.
IAnimatedMesh::IAnimatedMesh() // FUNCTION: SHH 0x1034b5d0
	: m_bTickSkelWhenOutOfFrustrum(true)
	, m_bTickSkelWhenOutOfDistance(true)
	, m_fAnimationLimitDistance(1e19f)
	, m_bForceCollisionToUpdate(false)
{
	mesh.m_file.SetPath("");
	managerFlags |= 0x800080;
	m_fTickDuringStreamedCinematic = true;
	m_myClass = PHYSICS_CLASS_KEYFRAMED;
	m_dSequenceList.Add("None");
	m_dSequenceList.Add("[Advance on trigger]");
}




// Nothing to release beyond the members.
IAnimatedMesh::~IAnimatedMesh() // FUNCTION: SHH 0x1034b710
{
}

// Rebuilds the list of sequence names that the editor offers, using the sequences of this mesh.
void IAnimatedMesh::RefreshSequenceList() // FUNCTION: SHH 0x1034b7a0
{
	m_dSequenceList.Clear();
	m_dSequenceList.Add("None");
	m_dSequenceList.Add("[Advance on trigger]");

	m_SequenceManager.GetSequenceNames(m_dSequenceList);
}

// Draws the mesh in the editor and refreshes the sequence names in its drop-down lists.
void IAnimatedMesh::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x1034b850
{
	IMesh::SlayEd_QueryDrawInfo(dList);
	RefreshSequenceList();
}



// Exposes the hit reactions, the sequences, and when the skeleton is updated (outside the view, beyond a
// distance). The "Needs Ragdoll Physics" option is offered too, but nothing reads it.
void IAnimatedMesh::Prop_Serialize() // FUNCTION: SHH 0x1034b880
{
	IMesh::Prop_Serialize();
	TScriptDef* pDef = GetScriptDef();
	TProperty* pProperty = NULL;

	pProperty = pDef->Prop_AddGrpList_("Hit Reactions", m_dHitReactions, 256, 0, __FILE__, __LINE__);
	pProperty->nSlayEdPropType = 2;
	pProperty->SetHelpText("List of hit reactions.");

	pProperty = pDef->Prop_AddGrp_("Sequence Manager", m_SequenceManager, 0, __FILE__, __LINE__);
	pProperty->nSlayEdPropType = 2;
	pProperty->SetHelpText("Specify sequences and the order they will play here.");

	pProperty = pDef->Prop_AddBool("Tick outside frustrum", m_bTickSkelWhenOutOfFrustrum, 0);
	pProperty->SetHelpText("Does this animated mesh tick the havok skeleton when outside the camera frustrum.");

	pProperty = pDef->Prop_AddBool("Tick outside distance", m_bTickSkelWhenOutOfDistance, 0);
	pProperty->SetHelpText("Does this animated mesh tick the havok skeleton when beyond a distance from the camera.");

	pProperty = pDef->Prop_AddFlt("Tick Distance", m_fAnimationLimitDistance, 0, 0.0f, 1e19f);
	pProperty->SetHelpText("distance from the camera beyond which this object stops ticking the havok skeleton.");

	pProperty = pDef->Prop_AddBool("Needs Ragdoll Physics", m_bForceCollisionToUpdate, 0);
	pProperty->SetHelpText("if this is set to true then the physics will update with the animation");
}



// Saves or loads the state of the sequences along with the object's own state. Returns false on an archive
// error.
bool IAnimatedMesh::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x1034ba80
{
	IObject::SerializePersistentData(aArchive);

	m_SequenceManager.SerializePersistentData(aArchive);

	return aArchive.errorMessage == 0;
}




// Precaches the mesh and the animations of all its sequences.
void IAnimatedMesh::PreCache() // FUNCTION: SHH 0x1034bac0
{
	IMesh::PreCache();

	m_SequenceManager.PreCache();
}



// Loads the mesh and sets up its sequences, which may start playing at once. Also keeps the blend shapes at
// full strength instead of fading them with the level of detail. Returns false if the mesh cannot be set up.
bool IAnimatedMesh::Init() // FUNCTION: SHH 0x1034baf0
{
	Mem_PushCategory("AnimatedMesh", MEMORYGROUP_ENVIRONMENT_ART);

	if (!IMesh::Init())
	{
		Mem_PopCategory("AnimatedMesh");
		return false;
	}

	if (m_pMesh)
	{
		m_SequenceManager.Init(this, m_pMesh);

		if (m_pMesh->m_pModel.IsResourceValid())
			m_pMesh->m_pModel->VisualHint_SetDisableBlendShapeFade(true);
	}









	Mem_PopCategory("AnimatedMesh");

	return true;
}





// Squares the distance limit for animation, because Tick compares it with a squared distance.
void IAnimatedMesh::InitInLevel() // FUNCTION: SHH 0x1034bbc0
{
	IObject::InitInLevel();


	m_fAnimationLimitDistance = (float)((double)m_fAnimationLimitDistance * (double)m_fAnimationLimitDistance);
}




// Returns half the diagonal of the model's bounding box in the world. The physics shape is only used while no
// model is loaded.
float IAnimatedMesh::GetRadius() // FUNCTION: SHH 0x1034bc00
{
	TBoundBox bound;
	Phys_GetAABB(bound);

	return bound.GetRadius();
}





// Adds nothing to the base class.
void IAnimatedMesh::PostLoadMesh() // FUNCTION: SHH 0x1034bc50
{
	IMesh::PostLoadMesh();
}






// Sets up the ragdoll if the mesh has one, otherwise the normal collision bounds.
void IAnimatedMesh::InitBounds() // FUNCTION: SHH 0x1034bc70
{
	if (m_pMesh->GetRagdollMgr() && m_pMesh->GetRagdollMgr()->HasRagdoll())
	{
		physics::InitPhysics(this);
		physics::sim::SetupRagdoll(this);
	}
	else
		IMesh::InitBounds();
}




// Advances the sequences and moves the object along with its animation. The skeleton is not updated outside the
// view or beyond the distance limit, if so configured.
void IAnimatedMesh::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1034bd00
{
	m_SequenceManager.Tick(params.elapsed);

	bool bOutsideFrustrum = false;
	if (!m_bTickSkelWhenOutOfFrustrum)
		bOutsideFrustrum = !TGO::InViewFrustum(Mtx_GetPosition(), GetRadius());

	bool bOutsideDistance = false;
	if (!m_bTickSkelWhenOutOfDistance)
		bOutsideDistance = (TGO::GetCamera()->Mtx_GetPosition() - Mtx_GetPosition()).LengthSquared() > m_fAnimationLimitDistance;

	TGMAnimMesh* pAnimMesh = rtti_cast<TGMAnimMesh>(m_pMesh);
	if (pAnimMesh)
	{
		if (bOutsideDistance || bOutsideFrustrum)
			pAnimMesh->SetSkeletalUpdateSkip(true);
		else
			pAnimMesh->SetSkeletalUpdateSkip(false);
	}

	TQuat qRotation;
	TVector vTranslation;
	m_pMesh->ComputeAccumulatedMatrixDelta(qRotation, vTranslation, Mtx_GetWorld(), params.elapsed);
	vTranslation *= Render_GetScale();

	TMatrix4 m4Delta;
	qRotation.MakeMatrix(m4Delta);
	m4Delta.rl.Set(vTranslation);

	Mtx_SetWorld(m4Delta * Mtx_GetWorld(), true);


	IMesh::Tick(params);
}


// Moves the object and marks its skeleton for an update.
void IAnimatedMesh::Mtx_SetWorld(const TMatrix4& input, bool bUpdateRigidBodies) // FUNCTION: SHH 0x1034bff0
{
	TGMAnimMesh* pAnimMesh = rtti_cast<TGMAnimMesh>(m_pMesh);
	if (pAnimMesh)
		pAnimMesh->SetDirty();
	IMesh::Mtx_SetWorld(input, bUpdateRigidBodies);
}



// Starts the first sequence, or the next one if the last sequence was waiting for a trigger. Does nothing
// during an animation.
void IAnimatedMesh::Trigger() // FUNCTION: SHH 0x1034c040
{
	m_SequenceManager.StartAnimation();
}





// Stops the animation where it is.
void IAnimatedMesh::UnTrigger() // FUNCTION: SHH 0x1034c060
{
	m_SequenceManager.StopAnimation();
}





// Adds nothing to the base class.
void IAnimatedMesh::GetAsTarget(TGTargetProspect& aProspect, const IObject* pTriggerer, const TGTargeterTransform& aTransform) // FUNCTION: SHH 0x1034c080
{
	IMesh::GetAsTarget(aProspect, pTriggerer, aTransform);
}       






// Returns the facial animation of the mesh, or null if it is not a skeletal mesh.
TGameFacialAnimation* IAnimatedMesh::GetFA() // FUNCTION: SHH 0x1034c0b0
{
	if (m_pMesh)
	{
		TGMAnimMesh* pAnimMesh = rtti_cast<TGMAnimMesh>(m_pMesh);
		if (pAnimMesh)
		{
			return &pAnimMesh->m_facialAnimation;
		}
	}

	return 0;
}




// Lists the playing animations with their time and length in ticks and their speed for the debug display.
bool IAnimatedMesh::GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin) // FUNCTION: SHH 0x1034c0f0
{
	IMesh::GetDebugWatchInfo(dList, mode, worldOrigin);



	if (m_SequenceManager.m_dSequences.Length())
	{
		const TMesh_Sequence& Seq = m_SequenceManager.GetCurrentSequence();
		for (int i = 0, Count = m_pMesh->GetNumAnimations(); i < Count; ++i)
		{
			TResource<HavokAnimationAPI::THavokAnimData> hAnim = m_pMesh->GetAnimation(i);
			dList.Add(TWatchText(TString("Animation: %s, [%.2f, %.2f], Speed %.2f",
				TAnimationAPI::Anim_GetName(hAnim),
				m_pMesh->GetAnimationTime(i) * TTickTime::m_tps,
				TAnimationAPI::Anim_GetLength(hAnim) * TTickTime::m_tps,
				Seq.m_Speed),
				TColor(255, 255, 255, 0)));
		}
	}
	else
	{
		dList.Add(TWatchText(TString("No anims in sequence manager"), TColor(255, 255, 255, 0)));
	}



	return true;
}




// Starts or stops the animation on a "StartAnimation" or "StopAnimation" message.
void IAnimatedMesh::ReceiveMessage(TTriggerMessage* pMessage) // FUNCTION: SHH 0x1034c340
{
	static TIDString Message_StartAnimation = TIDStringLiteral("StartAnimation");
	if (Message_StartAnimation == pMessage->m_tag)
	{
		m_SequenceManager.StartAnimation();
	}
	else
	{
		static TIDString Message_StopAnimation = TIDStringLiteral("StopAnimation");
		if (Message_StopAnimation == pMessage->m_tag)
		{
			m_SequenceManager.StopAnimation();
		}
	}
}





// Lists the two messages that ReceiveMessage understands.
void IAnimatedMesh::QueryMessages(TArray<TString>& dMessageList) // FUNCTION: SHH 0x1034c530
{
	dMessageList.Add("StartAnimation");
	dMessageList.Add("StopAnimation");
}

// Plays the sequence with this name. If several share the name, the first one in the list plays.
void IAnimatedMesh::PlaySequence(const TString& sequenceName) // FUNCTION: SHH 0x1034c5c0
{
	for (int i = 0, listLength = m_SequenceManager.m_dSequences.Length(); i < listLength; ++i)
	{
		if (sequenceName == m_SequenceManager.m_dSequences[i].m_SequenceName)
		{
			m_SequenceManager.Trans(m_SequenceManager.m_dSequences[i].m_SequenceName, 0, 0, 0.0f, false);
		}
	}
}



// Plays the first hit reaction that is set up for the attacker's name, unless the hit was fatal. If the
// attacker is an item held by a character, that character must also be in the configured sequence.
void IAnimatedMesh::Event_TakeDamage(TEventParams_TakeDamage& params) // FUNCTION: SHH 0x1034c690
{
	IMesh::Event_TakeDamage(params);


	if (params.m_healthAfter->isDead == true)
		return;

	for (int i = 0, listLength = m_dHitReactions.Length(); i < listLength; ++i)
	{
		if (m_dHitReactions[i].m_ObjectName == params.m_pAttacker->GetName())
		{
			if (m_dHitReactions[i].m_CharacterSequence.Length())
			{
				IPickup* pPickup = rtti_cast<IPickup>(params.m_pAttacker);
				if (pPickup)
				{
					ICharacter* pCharacter = rtti_cast<ICharacter>(pPickup->Owner());
					if (pCharacter)
					{
						if (!pCharacter->IsInSequence(TIDString(m_dHitReactions[i].m_CharacterSequence)))
							continue;
					}
				}
			}

			PlaySequence(m_dHitReactions[i].m_SequenceName);

			if (m_dHitReactions[i].m_bRemoveWhenPlayed == true)
			{
				m_dHitReactions.Remove(i);
			}

			break;
		}
	}
}

// Does nothing, so the mesh neither breaks nor sends its triggers when it dies.
void IAnimatedMesh::Event_Die(TEventParams_Die& params) // FUNCTION: SHH 0x1034c890
{
}

// Hides the "Glow" highlight when a cinematic starts.
void IAnimatedMesh::Event_CineStart(IStreamedCinematicManager* pStrmCinMgr) // FUNCTION: SHH 0x1034c8a0
{
	RemoveHighlight();
	IMesh::Event_CineStart(pStrmCinMgr);
}

// Adds nothing to the base class; the "Glow" highlight stays hidden.
void IAnimatedMesh::Event_CineEnd() // FUNCTION: SHH 0x1034c8d0
{
	IMesh::Event_CineEnd();
}


// Hides the "Glow" sub-mesh, if the model has one.
void IAnimatedMesh::RemoveHighlight() // FUNCTION: SHH 0x1034c8f0
{
	unsigned short meshIDX = 0xFFFF;


	if (!Mesh() || Mesh()->m_pModel == NULL || !Mesh()->m_pModel.IsResourceValid())
		return;

	Mesh()->m_pModel->GetMesh(TIDStringLiteral("Glow"), meshIDX);

	if (meshIDX != 0xFFFF)
	{
		TRndRenderable* pMesh = NULL;

		pMesh = Mesh()->m_pModel->GetMesh(meshIDX);

		if (pMesh)
		{
			pMesh->SetGhostingStateFlag();
		}
	}
}



// Starts as a sequence that plays once at normal speed, with a blend time of 3 ticks.
TMesh_Sequence::TMesh_Sequence() : m_Tween(3), m_Skip(0), m_LoopAmount(1), m_LoopCounter(0), m_AnimationIndex(-1), m_AnimationTime(0.0f), m_AnimationLength(0.0f), m_Speed(1.0f), m_pManager(NULL), m_pTriggerOnStart(NULL), m_pTriggerOnLoop(NULL), m_pTriggerOnStartOnce(NULL), m_pTriggerOnLoopOnce(NULL), m_RandomStartFrame(false) // FUNCTION: SHH 0x1034ca60
{
}



// Exposes the animation, name, following sequence, blend, speed and loop settings, and the objects to trigger.
void TMesh_Sequence::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1034cb90
{
	TProperty* pProp = NULL;

	pProp = pScriptDef->Prop_AddRes("Animation", "animation\\", "animation\\", ".hka", m_AnimationName, 0);
	pProp->nSlayEdPropType = 2;

	pProp = pScriptDef->Prop_AddStr("SequenceName", m_SequenceName, 0);
	pProp->SetHelpText("The name of the sequence for lookup purposes.");

	pProp = pScriptDef->Prop_AddDynDrpStr("Next Sequence Name", m_NextSequenceName, 0, IAnimatedMesh::m_dSequenceList);
	pProp->SetHelpText("The name of the next sequence to play after this one.");

	pScriptDef->Prop_AddInt("Tween", m_Tween, 0, INT_MIN, INT_MAX);
	pScriptDef->Prop_AddInt("Skip", m_Skip, 0, INT_MIN, INT_MAX);
	pScriptDef->Prop_AddFlt("Speed", m_Speed, 0, -1.0e38f, 1.0e38f);

	pProp = pScriptDef->Prop_AddInt("Loop Amount", m_LoopAmount, 0, INT_MIN, INT_MAX);
	pProp->SetHelpText("The number of times the animation will loop. 0 means infinite.");

	pProp = pScriptDef->Prop_AddBool("Random Start Frame", m_RandomStartFrame, 0);
	pProp->SetHelpText("When TRUE a random start frame is chosen between the first and last frame of the animation.");

	pProp = pScriptDef->Prop_AddInstPtr("Trigger On Start", m_pTriggerOnStart, 0);

	pProp = pScriptDef->Prop_AddInstPtr("Trigger On Loop", m_pTriggerOnLoop, 0);
	pProp->SetHelpText("This trigger is sent each time the sequence loops or ends.");

	pProp = pScriptDef->Prop_AddInstPtr("Trigger On Start Once", m_pTriggerOnStartOnce, 0);

	pProp = pScriptDef->Prop_AddInstPtr("Trigger On Loop Once", m_pTriggerOnLoopOnce, 0);
	pProp->SetHelpText("This trigger is sent when the sequence loops or ends. It is sent only once.");
}




// Saves or loads the current time within the animation.
void TMesh_Sequence::SerializePersistentData(TArchive& archive) // FUNCTION: SHH 0x1034cdc0
{
	archive << m_AnimationTime;
}




// Triggers the objects that are set up for the start of the sequence, one of them only the first time.
void TMesh_Sequence::OnStart() // FUNCTION: SHH 0x1034cdf0
{
	if (m_pTriggerOnStart)
		m_pManager->m_pOwner->SendTrigger(m_pTriggerOnStart, false);

	if (m_pTriggerOnStartOnce)
	{
		m_pManager->m_pOwner->SendTrigger(m_pTriggerOnStartOnce, false);
		m_pTriggerOnStartOnce = NULL;
	}
}



// Triggers the objects that are set up for a loop or the end of the sequence, one of them only the first time.
void TMesh_Sequence::OnLoop() // FUNCTION: SHH 0x1034ced0
{
	if (m_pTriggerOnLoop)
		m_pManager->m_pOwner->SendTrigger(m_pTriggerOnLoop, false);

	if (m_pTriggerOnLoopOnce)
	{
		m_pManager->m_pOwner->SendTrigger(m_pTriggerOnLoopOnce, false);
		m_pTriggerOnLoopOnce = NULL;
	}
}



// Precaches the animation.
void TMesh_Sequence::PreCache() // FUNCTION: SHH 0x1034cfb0
{
	IEngine()->Res()->PreCache(m_AnimationName, RESOURCETYPE_SKELETON_ANIM, 0);
}


// Loads the animation and notes its length. The "missing animation" warning is inverted: it appears when the
// animation was found.
void TMesh_Sequence::Init(TMesh_SequenceManager* pManager) // FUNCTION: SHH 0x1034d020
{
	IEngine()->Res()->GetResource(m_AnimationHandle, m_AnimationName, RESOURCETYPE_SKELETON_ANIM);
	IEngine()->Res()->Lock(m_AnimationHandle.m_pResBase, NULL);

	if (m_AnimationHandle.IsPtrValid())
		Warning(WARNING_LevelDesign, TString("Missing animation %s for Mesh Sequence %s", *m_AnimationName, *m_SequenceName));


	m_AnimationLength = TAnimationAPI::Anim_GetLength(m_AnimationHandle);
	m_pManager = pManager;
}















// Starts idle, set to begin animating as soon as it is initialized.
TMesh_SequenceManager::TMesh_SequenceManager() : m_pOwner(0), m_pMesh(0), m_CurrentSequenceIndex(0), m_IsAnimating(false), m_StartAnimating(true) // FUNCTION: SHH 0x1034d240
{
}




// Exposes the list of sequences, which one comes first, and whether it starts right after loading.
void TMesh_SequenceManager::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1034d2c0
{
	TProperty* pProp = NULL;

	pProp = pScriptDef->Prop_AddBool("Start Animating", m_StartAnimating, 0);
	pProp->SetHelpText("If TRUE, the animation starts after load.");

	pProp = pScriptDef->Prop_AddDynDrpStr("First Sequence Name", m_FirstSequenceName, 0, IAnimatedMesh::m_dSequenceList);
	pProp->SetHelpText("Used if 'Start Animating' is set to true.  The name of the first sequence to play.");

	pProp = pScriptDef->Prop_AddGrpList_("Sequences", m_dSequences, 0x100, 0, __FILE__, __LINE__);
	pProp->SetHelpText("List of sequences.");
}



// Saves or loads the current sequence, the sequence to start with, and the time within each sequence.
void TMesh_SequenceManager::SerializePersistentData(TArchive& archive) // FUNCTION: SHH 0x1034d380
{
	archive << m_CurrentSequenceIndex;
	archive << m_FirstSequenceName;
	for (int i = 0, nSequences = m_dSequences.Length(); i < nSequences; ++i)
	{
		m_dSequences[i].SerializePersistentData(archive);
	}
}





// Precaches the animations of all sequences.
void TMesh_SequenceManager::PreCache() // FUNCTION: SHH 0x1034d400
{
	for (int i = 0, nSequences = m_dSequences.Length(); i < nSequences; ++i)
	{
		m_dSequences[i].PreCache();
	}
}

// Connects the sequences to the mesh and starts the first one if so configured. If a later sequence is already
// the current one, first restores the pose in which the mesh was waiting.
void TMesh_SequenceManager::Init(IAnimatedMesh* pOwner, TGMMesh* pMesh) // FUNCTION: SHH 0x1034d450
{
	ASSERT(pOwner && pMesh);

	m_pOwner = pOwner;
	m_pMesh = pMesh;

	TGMAnimMesh* pAnimMesh = rtti_cast<TGMAnimMesh>(m_pMesh);
	if (pAnimMesh)
	{
		pAnimMesh->RegisterBoneGroup(0x12, "mouth_blendshapes");
	}

	for (int i = 0, listLength = m_dSequences.Length(); i < listLength; ++i)
	{
		m_dSequences[i].Init(this);
	}

	if (m_CurrentSequenceIndex)
	{
		InitStartingPosition();
	}

	if (m_StartAnimating)
	{
		StartAnimation();
	}
}

// If the previous sequence waits for a trigger at its end, puts the mesh in that sequence's last frame.
void TMesh_SequenceManager::InitStartingPosition() // FUNCTION: SHH 0x1034d530
{
	TMesh_Sequence& LastSequence = m_dSequences[m_CurrentSequenceIndex - 1];

	if (LastSequence.m_NextSequenceName == TString("[Advance on trigger]"))
	{
		if (m_pMesh)
		{
			m_pMesh->TweenToAnimation(0, LastSequence.m_AnimationHandle, 1.0f, 0.0f, LastSequence.m_AnimationLength, LastSequence.m_AnimationLength, true, 1.0f);

			m_pOwner->SetManagerFlags(m_pOwner->managerFlags | MANAGERFLAG_UNK8);
		}
	}
}




// Advances the current sequence. At its end it loops, goes on to the next one, or waits for a trigger before
// the following list entry. A sequence whose next name is "None" is not stopped, so its loop triggers are sent
// again and again. An empty next name does stop it, unless a sequence has no name.
void TMesh_SequenceManager::Tick(float elapsed) // FUNCTION: SHH 0x1034d620
{
	if (!m_IsAnimating)
		return;

	TMesh_Sequence& CurrentSequence = m_dSequences[m_CurrentSequenceIndex];

	float NextTime = CurrentSequence.m_AnimationTime + elapsed * CurrentSequence.m_Speed;

	const float& AnimLength = CurrentSequence.m_AnimationLength;

	if (NextTime >= AnimLength)
	{
		CurrentSequence.OnLoop();


		if (CurrentSequence.m_LoopAmount != 0)
		{
			CurrentSequence.m_LoopCounter--;

			if (CurrentSequence.m_LoopCounter <= 0)
			{
				if (CurrentSequence.m_NextSequenceName != TString("None"))
				{
					if (CurrentSequence.m_NextSequenceName == TString("[Advance on trigger]"))
					{
						m_CurrentSequenceIndex++;
						m_FirstSequenceName = m_dSequences[m_CurrentSequenceIndex].m_SequenceName;
						StopAnimation();
						return;
					}
					Trans(CurrentSequence.m_NextSequenceName, 0, 0, 0.0f, false);
				}
				return;
			}
		}

		while (NextTime >= AnimLength)
			NextTime -= AnimLength;
	}

	CurrentSequence.m_AnimationTime = NextTime;

	float TweenWeight = 1.0f;
	if (CurrentSequence.m_AnimationTween > 0.0f)
	{
		CurrentSequence.m_AnimationTween -= elapsed;
		TweenWeight = MClamp(1.0f - (CurrentSequence.m_AnimationTween / ((float)CurrentSequence.m_Tween * TTickTime::m_tickTime)), 0.0f, 1.0f);
	}

	if (m_pMesh)
		m_pMesh->UpdateSlotAnimTime(0, NextTime * (float)TTickTime::m_tps, TweenWeight != 1.0f, TweenWeight, elapsed);
}




// Switches to a sequence by name, or stops if there is none. Blend, skip, loops and speed come from the
// sequence itself; the other arguments are ignored. A random start frame is scaled wrongly and ends up at the
// beginning of the animation.
void TMesh_SequenceManager::Trans(const TString& sequenceName, int tween, int skip, float tweenAnimSpeed, bool allowTransToSelf) // FUNCTION: SHH 0x1034d980
{
	int sequenceIndex = GetIndexOfSequence(sequenceName);

	if (sequenceIndex == -1)
	{
		StopAnimation();
		return;
	}

	m_CurrentSequenceIndex = sequenceIndex;

	TMesh_Sequence& Sequence = m_dSequences[sequenceIndex];

	m_IsAnimating = true;

	m_pOwner->SetManagerFlags(m_pOwner->managerFlags | MANAGERFLAG_UNK8);

	Sequence.m_LoopCounter = Sequence.m_LoopAmount;
	Sequence.m_AnimationTime = 0.0f;
	Sequence.m_AnimationTween = (float)Sequence.m_Tween * TTickTime::m_tickTime;

	float StartFrame = (float)Sequence.m_Skip;
	if (Sequence.m_RandomStartFrame)
		StartFrame = TGO::Rand(1.0f) * Sequence.m_AnimationLength * TTickTime::m_tickTime;

	Sequence.OnStart();

	int Slot = 0;

	bool IsLooping = (Sequence.m_LoopAmount == 0 || Sequence.m_LoopAmount > 1);

	if (m_pMesh)
		m_pMesh->TweenToAnimation(Slot, Sequence.m_AnimationHandle, (float)Sequence.m_Tween, StartFrame, 0.0f, Sequence.m_AnimationLength, IsLooping, Sequence.m_Speed);
}





// Plays the first sequence, unless an animation is already running or there are no sequences.
void TMesh_SequenceManager::StartAnimation() // FUNCTION: SHH 0x1034db00
{
	if (m_IsAnimating)
		return;
	if (m_dSequences.IsEmpty())
		return;
	Trans(m_FirstSequenceName, 0, 0, 0.0f, false);
}






// Stops the animation and the ticking of the object that owns it.
void TMesh_SequenceManager::StopAnimation() // FUNCTION: SHH 0x1034db50
{
	m_IsAnimating = false;
	m_pOwner->SetManagerFlags(m_pOwner->managerFlags & ~8);
}

// Appends the names of all sequences to the list.
void TMesh_SequenceManager::GetSequenceNames(TArray<TString>& dSequenceNameList) // FUNCTION: SHH 0x1034db80
{
	for (int i = 0, nSequences = m_dSequences.Length(); i < nSequences; ++i)
	{
		dSequenceNameList.Add(m_dSequences[i].m_SequenceName);
	}
}




// Returns the index of the sequence with this name, or -1.
int TMesh_SequenceManager::GetIndexOfSequence(const TString& sequenceName) // FUNCTION: SHH 0x1034dbd0
{
	for (int i = 0, nSequences = m_dSequences.Length(); i < nSequences; ++i)
	{
		if (sequenceName == m_dSequences[i].m_SequenceName)
			return i;
	}
	return -1;
}









// Starts as a reaction that can play any number of times.
TMesh_HitReaction::TMesh_HitReaction() // FUNCTION: SHH 0x1034dc70
{
	m_bRemoveWhenPlayed = false;
}
// Exposes the attacker's name, the sequence to play, its condition, and whether it is used up when played.
void TMesh_HitReaction::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1034dce0
{
	TProperty* pProp = NULL;

	pProp = pScriptDef->Prop_AddStr("Object Name", m_ObjectName, 0);
	pProp->SetHelpText("The name of the object hitting the mesh.");

	pProp = pScriptDef->Prop_AddDynDrpStr("Sequence Name", m_SequenceName, 0, IAnimatedMesh::m_dSequenceList);
	pProp->SetHelpText("The name of the sequence to play when this reaction occurs.");

	pProp = pScriptDef->Prop_AddStr("Character Sequence Name", m_CharacterSequence, 0);
	pProp->SetHelpText("The name of the sequence the character needs to be in.");

	pProp = pScriptDef->Prop_AddBool("Remove When Played", m_bRemoveWhenPlayed, 0);
	pProp->SetHelpText("Should this reaction be removed from the list when played once.");
}

// FUNCTION: SHH 0x1034e7d0 ?GetTypeInfo@IAnimatedMesh@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1034e800 ?GetParentTypeInfo@IAnimatedMesh@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1034e830 ?GetTypeName@IAnimatedMesh@@UAEPBDXZ
// FUNCTION: SHH 0x1034e850 ?IsEditorType@IAnimatedMesh@@UBE_NXZ
// FUNCTION: SHH 0x1034e860 ??_EIAnimatedMesh@@UAEPAXI@Z
// FUNCTION: SHH 0x1034e8a0 ??1TMesh_SequenceManager@@QAE@XZ

// FUNCTION: SHH 0x1034e910 ??0?$TArray@UTMesh_Sequence@@@@QAE@XZ
// FUNCTION: SHH 0x1034e990 ??1?$TArray@UTMesh_Sequence@@@@UAE@XZ
// FUNCTION: SHH 0x1034eab0 ?OnHeapSwitch@?$TArray@UTMesh_Sequence@@@@UAEXXZ
// FUNCTION: SHH 0x1034eaf0 ?OnHeapReset@?$TArray@UTMesh_Sequence@@@@UAEXXZ
// FUNCTION: SHH 0x1034ebe0 ??0?$TArray@UTMesh_HitReaction@@@@QAE@XZ
// FUNCTION: SHH 0x1034ec60 ??1?$TArray@UTMesh_HitReaction@@@@UAE@XZ
// FUNCTION: SHH 0x1034ed80 ?OnHeapSwitch@?$TArray@UTMesh_HitReaction@@@@UAEXXZ
// FUNCTION: SHH 0x1034edc0 ?OnHeapReset@?$TArray@UTMesh_HitReaction@@@@UAEXXZ
// FUNCTION: SHH 0x1034eeb0 ?Remove@?$TArray@UTMesh_HitReaction@@@@QAE_NH@Z
// FUNCTION: SHH 0x1034ef90 ??_E?$TArray@UTMesh_Sequence@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1034efd0 ??_E?$TArray@UTMesh_HitReaction@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1034f010 ?At@?$TArray@UTMesh_Sequence@@@@QAEAAUTMesh_Sequence@@H@Z
// FUNCTION: SHH 0x1034f100 ?At@?$TArray@UTMesh_Sequence@@@@QBEABUTMesh_Sequence@@H@Z
// FUNCTION: SHH 0x1034f1f0 ?At@?$TArray@UTMesh_HitReaction@@@@QAEAAUTMesh_HitReaction@@H@Z
// FUNCTION: SHH 0x1034f2e0 ?Erase@?$TArray@UTMesh_HitReaction@@@@QAEXPAUTMesh_HitReaction@@0@Z
// FUNCTION: SHH 0x103517e0 ?Remove@?$TArray@UTMesh_Sequence@@@@QAE_NH@Z
// FUNCTION: SHH 0x10351850 ?SetLength@?$TArray@UTMesh_HitReaction@@@@QAEXHABUTMesh_HitReaction@@@Z
// FUNCTION: SHH 0x10351990 ?Add@?$TArray@UTMesh_HitReaction@@@@QAEHABUTMesh_HitReaction@@@Z
// FUNCTION: SHH 0x10351fd0 ?Erase@?$TArray@UTMesh_Sequence@@@@QAEXPAUTMesh_Sequence@@0@Z
// FUNCTION: SHH 0x103520f0 ?Expand@?$TArray@UTMesh_Sequence@@@@AAEXH@Z
// FUNCTION: SHH 0x10352210 ?Expand@?$TArray@UTMesh_HitReaction@@@@AAEXH@Z
// FUNCTION: SHH 0x103522b0 ?MoveToNewBuffer@?$TArray@UTMesh_HitReaction@@@@AAEXXZ
// FUNCTION: SHH 0x10352330 ?SetAllocLength@?$TArray@UTMesh_Sequence@@@@QAEXH@Z
// FUNCTION: SHH 0x10352490 ?Allocate@?$TArray@UTMesh_Sequence@@@@CAPAUTMesh_Sequence@@H@Z
// FUNCTION: SHH 0x103525a0 ?SetAllocLength@?$TArray@UTMesh_HitReaction@@@@QAEXH@Z
// FUNCTION: SHH 0x10352700 ?Allocate@?$TArray@UTMesh_HitReaction@@@@CAPAUTMesh_HitReaction@@H@Z
// FUNCTION: SHH 0x103529b0 ?CreateInstance@?$TScriptDefTemplate@UIAnimatedMesh@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10352b30 ?GetTypeInfo@?$TScriptDefTemplate@UIAnimatedMesh@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10352b60 ?CreateDefaultInstance@?$TScriptDefTemplate@UIAnimatedMesh@@@@MAEPAUIInstance@@XZ





























// FUNCTION: SHH 0x1034fae0 ??1?$TProperty_GroupList@UTMesh_HitReaction@@@@UAE@XZ

// FUNCTION: SHH 0x1034fb70 ??1?$TProperty_GroupList@UTMesh_Sequence@@@@UAE@XZ

// FUNCTION: SHH 0x1034fc00 ?GetTypeInfo@?$TProperty_GroupList@UTMesh_HitReaction@@@@UBE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x1034fc30 ?IsTypeOf@?$TProperty_GroupList@UTMesh_HitReaction@@@@UBE_NUTTypeInfoPrim@@@Z

// FUNCTION: SHH 0x1034fcb0 ?GetParentTypeInfo@?$TProperty_GroupList@UTMesh_HitReaction@@@@UBE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x1034fce0 ?GetTypeName@?$TProperty_GroupList@UTMesh_HitReaction@@@@UAEPBDXZ

// FUNCTION: SHH 0x1034fd00 ?NewProperty@?$TProperty_GroupList@UTMesh_HitReaction@@@@UBEPAUTProperty@@XZ

// FUNCTION: SHH 0x1034fde0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTMesh_HitReaction@@@@UBEPAXQAXF@Z

// FUNCTION: SHH 0x1034fe10 ?GetValue@?$TProperty_GroupList@UTMesh_HitReaction@@@@UBEPAUTMesh_HitReaction@@QAXF@Z

// FUNCTION: SHH 0x1034feb0 ?SetValue@?$TProperty_GroupList@UTMesh_HitReaction@@@@UAEXPAXABQAUTMesh_HitReaction@@F@Z

// FUNCTION: SHH 0x1034ffc0 ?SerializeList@?$TProperty_GroupList@UTMesh_HitReaction@@@@MAEXAAUTArchive@@PAX1@Z

// FUNCTION: SHH 0x10350110 ?SerializeItem@?$TProperty_GroupList@UTMesh_HitReaction@@@@MAEXAAUTArchive@@PAX1F@Z

// FUNCTION: SHH 0x10350170 ?ConstrainItem@?$TProperty_GroupList@UTMesh_HitReaction@@@@MAEXPAXF@Z

// FUNCTION: SHH 0x103501b0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ

// FUNCTION: SHH 0x10350260 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z

// FUNCTION: SHH 0x10350340 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z

// FUNCTION: SHH 0x10350380 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z

// FUNCTION: SHH 0x103503c0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z

// FUNCTION: SHH 0x10350420 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z

// FUNCTION: SHH 0x103504a0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z

// FUNCTION: SHH 0x10350550 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTMesh_HitReaction@@@@QAX@Z

// FUNCTION: SHH 0x103505b0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTMesh_HitReaction@@QAXF@Z

// FUNCTION: SHH 0x10350670 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z

// FUNCTION: SHH 0x103506f0 ?GetTypeInfo@?$TProperty_GroupList@UTMesh_Sequence@@@@UBE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x10350720 ?IsTypeOf@?$TProperty_GroupList@UTMesh_Sequence@@@@UBE_NUTTypeInfoPrim@@@Z

// FUNCTION: SHH 0x103507a0 ?GetParentTypeInfo@?$TProperty_GroupList@UTMesh_Sequence@@@@UBE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x103507d0 ?GetTypeName@?$TProperty_GroupList@UTMesh_Sequence@@@@UAEPBDXZ

// FUNCTION: SHH 0x103507f0 ?NewProperty@?$TProperty_GroupList@UTMesh_Sequence@@@@UBEPAUTProperty@@XZ

// FUNCTION: SHH 0x103508d0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTMesh_Sequence@@@@UBEPAXQAXF@Z

// FUNCTION: SHH 0x10350900 ?GetValue@?$TProperty_GroupList@UTMesh_Sequence@@@@UBEPAUTMesh_Sequence@@QAXF@Z

// FUNCTION: SHH 0x103509a0 ?SetValue@?$TProperty_GroupList@UTMesh_Sequence@@@@UAEXPAXABQAUTMesh_Sequence@@F@Z

// FUNCTION: SHH 0x10350ab0 ?SerializeList@?$TProperty_GroupList@UTMesh_Sequence@@@@MAEXAAUTArchive@@PAX1@Z

// FUNCTION: SHH 0x10350c00 ?SerializeItem@?$TProperty_GroupList@UTMesh_Sequence@@@@MAEXAAUTArchive@@PAX1F@Z

// FUNCTION: SHH 0x10350c60 ?ConstrainItem@?$TProperty_GroupList@UTMesh_Sequence@@@@MAEXPAXF@Z

// FUNCTION: SHH 0x10350ca0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ

// FUNCTION: SHH 0x10350d50 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z

// FUNCTION: SHH 0x10350e30 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z

// FUNCTION: SHH 0x10350e70 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z

// FUNCTION: SHH 0x10350eb0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z

// FUNCTION: SHH 0x10350f10 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z

// FUNCTION: SHH 0x10350f90 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z

// FUNCTION: SHH 0x10351040 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTMesh_Sequence@@@@QAX@Z

// FUNCTION: SHH 0x103510a0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTMesh_Sequence@@QAXF@Z

// FUNCTION: SHH 0x10351160 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z

// FUNCTION: SHH 0x10351b80 ??$rtti_cast@U?$TProperty_GroupList@UTMesh_HitReaction@@@@@@YAPAU?$TProperty_GroupList@UTMesh_HitReaction@@@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10351bf0 ??$rtti_cast@U?$TProperty_GroupList@UTMesh_Sequence@@@@@@YAPAU?$TProperty_GroupList@UTMesh_Sequence@@@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10351220 ??_E?$TProperty_GroupList@UTMesh_Sequence@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10351450 ?SetLength@?$TArray@UTMesh_Sequence@@@@QAEXHABUTMesh_Sequence@@@Z

// FUNCTION: SHH 0x10351590 ?Add@?$TArray@UTMesh_Sequence@@@@QAEHABUTMesh_Sequence@@@Z

// FUNCTION: SHH 0x10352190 ?MoveToNewBuffer@?$TArray@UTMesh_Sequence@@@@AAEXXZ


// FUNCTION: SHH 0x1034f3f0 ??$Prop_AddGrpList__@UTMesh_HitReaction@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTMesh_HitReaction@@@@FG0H@Z

// FUNCTION: SHH 0x1034f730 ??$Prop_AddGrpList__@UTMesh_Sequence@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTMesh_Sequence@@@@FG0H@Z

// FUNCTION: SHH 0x103511e0 ??_G?$TProperty_GroupList@UTMesh_HitReaction@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1034ef20 ??$rtti_cast@UTGMAnimMesh@@@@YAPAUTGMAnimMesh@@PAUTRTTI@@@Z


// FUNCTION: SHH 0x1034fa80 ??4TMesh_HitReaction@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1034fb00 ??1TMesh_HitReaction@@QAE@XZ
// FUNCTION: SHH 0x1034fb90 ??1TMesh_Sequence@@QAE@XZ
// FUNCTION: SHH 0x10351260 ??4TMesh_Sequence@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10351c60 ??0TMesh_Sequence@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10351e10 ??_GTMesh_Sequence@@QAEPAXI@Z
// FUNCTION: SHH 0x10351ea0 ??0TMesh_HitReaction@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10351f40 ??_GTMesh_HitReaction@@QAEPAXI@Z
// FUNCTION: SHH 0x103524e0 ??$UninitializedCopy@PAUTMesh_Sequence@@PAU1@@opt@@YAXPAUTMesh_Sequence@@00@Z
// FUNCTION: SHH 0x10352750 ??$UninitializedCopy@PAUTMesh_HitReaction@@PAU1@@opt@@YAXPAUTMesh_HitReaction@@00@Z
// FUNCTION: SHH 0x10352810 ??$Move@PAUTMesh_Sequence@@PAU1@@opt@@YAXPAUTMesh_Sequence@@00@Z
// FUNCTION: SHH 0x103528e0 ??$Move@PAUTMesh_HitReaction@@PAU1@@opt@@YAXPAUTMesh_HitReaction@@00@Z
// FUNCTION: SHH 0x103513d0 ??_E?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_HitReaction@@@@UTMesh_HitReaction@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x10351410 ??_E?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMesh_Sequence@@@@UTMesh_Sequence@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x10352d00 ??_E?$TScriptDefTemplate@UIAnimatedMesh@@@@UAEPAXI@Z
