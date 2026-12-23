#include "RenderAPI.h"
#include "IMovingProp.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "StdArchive.h"
#include "StdAssert.h"
#include "StdMem_Track.h"
#include "StdMathTrig.h"
#include "GO.h"
#include "ICharacter.h"
#include "ISectorInfo.h"
#include "TCinematics.h"
#include "TCinematic.h"
#include "TNavMeshOccupier.h"
#include "../../GMesh/GMMesh.h"
#include "../../GHavokPhysics/HavokCollisionSystem.h"
#include "../../GHavokPhysics/HavokRigidBody.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "Geometry/rndModel.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/RndMesh.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/RndGeometry.h"
#include <math.h>
#include "RndModel.hpp"
#include "VariableOperationNames.h"











const char* s_dActionDesc[] = { "Reset Time", "Reset Direction", "Start", "Stop", "Toggle Moving", "Toggle Direction", "Toggle Looping", "Move Positive Only", "Move Negative Only", 0 }; // GLOBAL: SHH 0x118e4430







































INSTANCE_IMPLEMENT(IMovingProp, IMesh) // FUNCTION: SHH 0x10429a30 // FUNCTION: SHH 0x10429a40 // FUNCTION: SHH 0x10429a50 // FUNCTION: SHH 0x10429a60 // FUNCTION: SHH 0x10429a70





// Starts as a keyframed prop with collision and without gravity. By default a trigger plays its motion forwards
// from the start, and an untrigger stops it.
IMovingProp::IMovingProp() // FUNCTION: SHH 0x10429ab0
	: m_bInitiallyLooping(false), m_bLoopsBackAndForth(false), m_bSplineOverridesToggleDirection(true), m_nTriggerAction(7), m_nUnTriggerAction(8), m_bLooping(false)
{
	managerFlags |= 0x40000;
	managerFlags |= 0x40;
	m_timerGroup = 8;
	m_enableGravity = false;
	m_bHasCollision = true;
	m_bInitiallyMoving = false;
	m_neverSleep = false;
	m_overridePhysicsProps = true;
	m_physicsProps.m_options |= physics::TRigidBodyData::CalculateMass;
	m_physicsProps.m_angularDamping = 0.3f;
	m_physicsRep = 0;
	m_myClass = PHYSICS_CLASS_KEYFRAMED;
	if (m_pNavMeshBlocker)
	{
		m_pNavMeshBlocker->UpdateOnce();
		m_pNavMeshBlocker->UpdateOn();
	}












}
// Nothing to release beyond the members.
IMovingProp::~IMovingProp() // FUNCTION: SHH 0x10429c50
{

}
// Saves or restores the prop's world transform, so that it stays where it was moved to.
bool IMovingProp::SerializePersistentData(TArchive& aArchive) // FUNCTION: SHH 0x10429cd0
{
	IObject::SerializePersistentData(aArchive);

	if (aArchive.IsReading())
	{
		TMatrix4 matrix;
		matrix.Serialize(aArchive);
		if (matrix.rx.IsZero())
			matrix.Identity();
		Mtx_SetWorld(matrix, true);
	}
	else
	{
		TMatrix4 matrix(Mtx_GetWorld());
		matrix.Serialize(aArchive);
	}

	return aArchive.errorMessage == 0;
}
// Sets up the sounds, makes all bodies keyframed and starts the motion if the prop moves from the beginning.
bool IMovingProp::Init() // FUNCTION: SHH 0x10429dd0
{
	bool bSuccess = false;
	Mem_PushCategory("MovingProp", TMemoryGroup(0));
	if (!IMesh::Init())
	{
		Mem_PopCategory("MovingProp");
		return false;
	}
	mMovingSoundStart.Init();
	mMovingSoundStart.LinkToObject(GetID());
	mMovingSoundLoop.Init();
	mMovingSoundLoop.LinkToObject(GetID());
	mMovingSoundEnd.Init();
	mMovingSoundEnd.LinkToObject(GetID());
	if (m_physicsRep)
	{
		const TArray<physics::TRigidBody*>& rigidBodies = m_physicsRep->GetRigidBodies();
		unsigned int numBodies = rigidBodies.Length();
		for (unsigned int i = 0; i < numBodies; ++i)
		{
			bool bWasStatic = rigidBodies[i]->GetProps().m_motionType == physics::TRigidBodyProps::Fixed;
			rigidBodies[i]->SetMotionType(physics::TRigidBodyProps::Keyframed);
			if (bWasStatic)
				m_physicsRep->NotifyUpdate();
		}
	}
	m_bLooping = m_bInitiallyLooping;
	if (m_bInitiallyMoving)
	{
		SetManagerFlags(managerFlags | 8);
		if (Cine_Select(0))
		{
			m_pCinematics->EnableLooping(m_bLooping && !m_bLoopsBackAndForth);
			Cine_Play(CINESTATE(1), false);
		}
		else
			Warning(WARNING_LevelDesign, TString("IMovingProp '%s' set to play initially, but has no cinematics.", m_instanceName.ToCharPtr()));
	}
	bSuccess = true;
	TMatrix4 matrix(Mtx_GetWorld());
	TVector vec;
	matrix.Get_Matrix3()->ExtractScale(&vec);
	m_storeScale = powf(vec.x * vec.y * vec.z, 1.0f / 3.0f);
	if (MAbs(m_storeScale - 1.0f) < 0.001f)
		m_storeScale = 1.0f;
	Mem_PopCategory("MovingProp");
	return bSuccess;




















}
// Creates the normal mesh collision; nothing is added for moving props.
void IMovingProp::InitBounds() // FUNCTION: SHH 0x1042a290
{
	IMesh::InitBounds();
}

// Reverses back-and-forth motion at its ends. Detaches riders unless they stand on it and its class is dynamic.
void IMovingProp::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1042a2b0
{
	IMesh::Tick(params);
	if (!m_pCinematics)
		return;
	if (m_pCinematics->IsLooping() && m_bLoopsBackAndForth)
	{
		m_pCinematics->EnableLooping(false);
		m_bLooping = true;
	}
	if (m_bLooping && m_bLoopsBackAndForth)
	{
		float curTime = Cine_GetTime();
		float deltaTime = Cine_GetTimeScale() * params.elapsed;
		if (deltaTime > 0.0f)
		{
			float endTime = m_pCinematics->GetCurrentCinematic()->GetLastEventTime();
			if (curTime + deltaTime > endTime)
			{
				Cine_SetTime(endTime + (endTime - curTime));
				Cine_SetTimeScale(Cine_GetTimeScale() * -1.0f);
			}
		}
		else
		{
			if (curTime + deltaTime < 0.0f)
			{
				Cine_SetTime(-curTime);
				Cine_SetTimeScale(Cine_GetTimeScale() * -1.0f);
			}
		}
	}
	if (!Cine_IsPlaying())
		SetVelocity(TVector(0.0f, 0.0f, 0.0f));
	TArray<IInstancePtr<IObject> >& dChildren = Hier_GetChildren();
	for (int i = dChildren.Length() - 1; i >= 0; --i)
	{
		ICharacter* c = rtti_cast<ICharacter>(dChildren.At(i).GetPtr());
		if (c)
		{
















			ASSERT(c->Hier_GetParent() == this);
			TCollision collisionOut;
			TVector moverRayCastStart = c->Mtx_GetPosition() + TVector(0.0f, 48.0f, 0.0f);
			TVector moverRayCastEnd = moverRayCastStart + TVector(0.0f, -66.0f, 0.0f);
			bool bUnparent = true;
			IObject* pHitObj;
			if (TGO::TestCollision_LineTrace(collisionOut, moverRayCastStart, moverRayCastEnd, 0.0f, 0x10, &pHitObj, 0) && pHitObj == this)
				bUnparent = false;
			if (bUnparent)
				c->Hier_SetParent(0);
		}
	}







}
// Exposes the start options, looping, the three movement sounds and what a trigger or untrigger does.
void IMovingProp::Prop_Serialize() // FUNCTION: SHH 0x1042a730
{
	IMesh::Prop_Serialize();

	GetClassScriptDef()->Prop_AddBool("Initially moving?", m_bInitiallyMoving, 0);
	GetClassScriptDef()->Prop_AddBool("Never sleep?", m_neverSleep, 0)->SetHelpText("If TRUE, this object will always update.  Be careful of performance!");

	GetClassScriptDef()->Prop_AddGrp_("Sound at beginning", mMovingSoundStart, 0, __FILE__, __LINE__);
	GetClassScriptDef()->Prop_AddGrp_("Sound during", mMovingSoundLoop, 0, __FILE__, __LINE__);
	GetClassScriptDef()->Prop_AddGrp_("Sound at end", mMovingSoundEnd, 0, __FILE__, __LINE__);

	GetClassScriptDef()->Prop_AddInstPtr("Secondary owning render sector", m_pTieToSector_Secondary, 0)->SetHelpText("For an object that straddles a sector boundary, this can be used to point to the 'secondary' sector to fix the render bug.  Use with caution, as these objects can't be static managed.");

	GetClassScriptDef()->Prop_AddBool("Initially Looping?", m_bInitiallyLooping, 0)->SetHelpText("Determines whether or not this is initially looping.");
	GetClassScriptDef()->Prop_AddBool("Loops Back-and-Forth", m_bLoopsBackAndForth, 0);
	GetClassScriptDef()->Prop_AddBool("Spline Overrides Toggle Direction", m_bSplineOverridesToggleDirection, 0)->SetHelpText("If TRUE, then if the object is at the start of its spline then it will move forward regardless of whatever direction 'Toggle Direction' is trying to set, and vice-versa.");


	GetClassScriptDef()->Prop_AddFlg_Begin_("Action On Trigger", m_nTriggerAction, 0, __FILE__, __LINE__);
	for (unsigned int mask = 1, idx = 0; mask < 0x200; mask <<= 1, ++idx)
		GetClassScriptDef()->Prop_AddFlgBit(s_dActionDesc[idx], m_nTriggerAction, 0, mask);
	GetClassScriptDef()->Prop_AddFlg_End();



	GetClassScriptDef()->Prop_AddFlg_Begin_("Action On UnTrigger", m_nUnTriggerAction, 0, __FILE__, __LINE__);
	for (unsigned int mask = 1, idx = 0; mask < 0x200; mask <<= 1, ++idx)
		GetClassScriptDef()->Prop_AddFlgBit(s_dActionDesc[idx], m_nUnTriggerAction, 0, mask);
	GetClassScriptDef()->Prop_AddFlg_End();






}
// Carries out the actions chosen for a trigger, such as start, stop or change direction.
void IMovingProp::Trigger() // FUNCTION: SHH 0x1042aa90
{
	DoAction(m_nTriggerAction);
}
void IMovingProp::UnTrigger() // FUNCTION: SHH 0x1042aab0
{
	DoAction(m_nUnTriggerAction);
}
// Plays the start sound and the looping sound when the prop begins to move.
void IMovingProp::Event_CineStart(IStreamedCinematicManager* cine) // FUNCTION: SHH 0x1042aad0
{
	IMesh::Event_CineStart(cine);
	if (mMovingSoundStart.IsValid())
		mMovingSoundStart.Play();
	if (mMovingSoundLoop.IsValid())
		mMovingSoundLoop.Play();
}
// Plays the end sound when the motion ends. The looping sound is not stopped here.
void IMovingProp::Event_CineEnd() // FUNCTION: SHH 0x1042ab30
{
	IMesh::Event_CineEnd();
	if (mMovingSoundEnd.IsValid())
		mMovingSoundEnd.Play();
}
// Lets a character standing on the prop ride along, but the test for that only finds props of the scene class.
void IMovingProp::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x1042ab70
{
	ICharacter* c = rtti_cast<ICharacter>(params.m_pTouched);
	if (c)
	{
		if (c->Hier_GetParent())
			return;
		TCollision collisionOut;
		TVector moverRayCastStart = c->Mtx_GetPosition() + TVector(0.0f, 48.0f, 0.0f);
		TVector moverRayCastEnd = moverRayCastStart + TVector(0.0f, -66.0f, 0.0f);
		IObject* pHitObj;
		if (TGO::TestCollision_LineTrace(collisionOut, moverRayCastStart, moverRayCastEnd, 0.0f, 4, &pHitObj, 0) && pHitObj == this)
			c->Hier_SetParent(this);
	}
	IObject::Event_Bump(params, output);






}
// Moves the prop like any other mesh.
void IMovingProp::Mtx_SetWorld(const TMatrix4& input, bool bUpdateRigidBodies) // FUNCTION: SHH 0x1042acc0
{
	IMesh::Mtx_SetWorld(input, bUpdateRigidBodies);
}
// Fills bound with the size and centre of the mesh's local bounding box.
void IMovingProp::GenerateBound(TMeshBoundInfo::TBox& bound, TGMMesh* mesh) // FUNCTION: SHH 0x1042ace0
{
	TBoundBox boundBox;
	mesh->m_pModel->GetLocalBoundBox(mesh->m_baseMesh, boundBox);
	bound.m_dims = boundBox.m_vMax - boundBox.m_vMin;
	bound.m_offset.Set((boundBox.m_vMax.x + boundBox.m_vMin.x) * 0.5, (boundBox.m_vMax.y + boundBox.m_vMin.y) * 0.5, (boundBox.m_vMax.z + boundBox.m_vMin.z) * 0.5);
	bound.m_transform.Identity();
}
// Carries out a set of action flags on the prop's motion: reset, start, stop, reverse, loop or one-way.
void IMovingProp::DoAction(unsigned int nAction) // FUNCTION: SHH 0x1042aee0
{
	if (!m_pCinematics)
		return;
	bool bPlay = Cine_IsPlaying();
	if (nAction & 1)
		Cine_SetTime(0.0f);
	if (nAction & 2)
		Cine_SetTimeScale(MAbs(Cine_GetTimeScale()));
	if (nAction & 4)
		bPlay = true;
	if (nAction & 8)
		bPlay = false;
	if (nAction & 0x10)
		bPlay = !bPlay;
	if (nAction & 0x40)
	{
		m_bLooping = !m_bLooping;
		if (!m_bLoopsBackAndForth)
			m_pCinematics->EnableLooping(m_bLooping);
		else
			m_pCinematics->EnableLooping(false);
	}
	if (nAction & 0x20)
	{
		bool bHandled = false;
		if (bPlay && !m_bLooping && m_bSplineOverridesToggleDirection)
		{
			if (Cine_GetTime() <= 0.0f)
			{
				Cine_SetTimeScale(MAbs(Cine_GetTimeScale()));
				bHandled = true;
			}
			else if (Cine_GetTime() >= m_pCinematics->GetCurrentCinematic()->GetLastEventTime())
			{
				Cine_SetTimeScale(-MAbs(Cine_GetTimeScale()));
				bHandled = true;
			}
		}
		if (!bHandled)
			Cine_SetTimeScale(Cine_GetTimeScale() * -1.0f);
	}
	if (nAction & 0x80)
	{
		m_bLooping = false;
		Cine_SetTimeScale(MAbs(Cine_GetTimeScale()));
	}
	if (nAction & 0x100)
	{
		m_bLooping = false;
		Cine_SetTimeScale(-MAbs(Cine_GetTimeScale()));
	}
	if (Cine_IsPlaying() != bPlay)
		Cine_Play(CINESTATE(bPlay != 0), true);

















}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1042ba20 ??_EIMovingProp@@UAEPAXI@Z
// FUNCTION: SHH 0x1042be70 ??_G?$TScriptDefTemplate@UIMovingProp@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1042bb20 ?CreateInstance@?$TScriptDefTemplate@UIMovingProp@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x1042bca0 ?GetTypeInfo@?$TScriptDefTemplate@UIMovingProp@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x1042bcd0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIMovingProp@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x1042b9a0 ?SlayEd_CanBeStreamed@IMovingProp@@UAE_NXZ
// FUNCTION: SHH 0x1042ba60 ??$Prop_AddInstPtr@UISectorInfo@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UISectorInfo@@@@G@Z
