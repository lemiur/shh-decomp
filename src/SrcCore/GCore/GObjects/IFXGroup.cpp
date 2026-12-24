// include: c:\slayer\pc\slayer\stdglobal
#include "RenderAPI.h"
#include "IFXGroup.h"
#include "InstanceManager.h"
#include "../TGCoreInterface.h"
#include "GO.h"
#include "GWatchState.h"
#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include <StdDynArray.hpp>
#include "../../../Slayer/Engine/eGraphics/particles/FXGroupTemplate.h"
#include "../../../Slayer/Engine/eGraphics/particles/FXParticleInstance.h"
#include "../../../Slayer/Engine/eGraphics/particles/FXMeshTemplate.h"
#include "../../../Slayer/Engine/eGraphics/particles/RndParticleInterface.h"
#include "StdAssert.h"
#include "TInstRenderData.h"
#include "StdTimer.h"
#include "../../../Slayer/Engine/eGraphics/Helpers/RndFont.h"
#include "../../../Slayer/Engine/eGraphics/particles/FXParticleTemplate.h"
#include "../../../Slayer/Engine/eGraphics/particles/FXStripTemplate.h"
#include "../../../Slayer/Engine/eGraphics/particles/FXStripInstance.h"
#include "../../../_unplaced/IParticleSynthTemplate.h"
#include "ICharacter.h"
#include "../../GMesh/GMAttachment.h"
#include "../../GMesh/GMMesh.h"
#include "Geometry/rndModel.h"










#include <StdGlobalParams.h>







#include "../../GMesh/GMAttachment.h"
#include "XMLHeader.h"
#include "VariableOperationNames.h"
struct TFXMeshInstance;
struct TInstRenderDataMeshEffect : public TInstRenderDataMesh
{
	RTTI_DECLARE(TInstRenderDataMeshEffect, TInstRenderDataMesh) // FUNCTION: SHH 0x107b8e30 // FUNCTION: SHH 0x107b8e60 // FUNCTION: SHH 0x107b8ee0 // FUNCTION: SHH 0x107b8f10
	TFXMeshInstance* pFXMesh;
	TInstRenderDataMeshEffect(const char* path, const char* name, TFXMeshInstance* mesh);
};
INSTANCE_IMPLEMENT(IFXGroup, IGroupEntity) // FUNCTION: SHH 0x107b4780 // FUNCTION: SHH 0x107b4790 // FUNCTION: SHH 0x107b47a0 // FUNCTION: SHH 0x107b47b0 // FUNCTION: SHH 0x107b47c0
#include "SceneBoneAnimAPI.h"













#include "../../GMesh/GMMesh.h"
































































// Starts hidden and attached to nothing. The effect only shows once it becomes active.
IFXGroup::IFXGroup() // FUNCTION: SHH 0x107b4800
	: m_nBoneIndex(-1),
	  m_pMesh(0),
	  m_aAttachmentType(EPT_Default),
	  m_attachmentObjectId(0),
	  m_bPlaced(false),
	  m_pAttachmentSafetyMesh(0)
{
	managerFlags |= 0x80088;
	m_timerGroup = 1;
	Ghost();
	Reset();
}
// Nothing to release beyond the members.
IFXGroup::~IFXGroup() // FUNCTION: SHH 0x107b4900
{
}
// Puts the effect back to its start and clears its offset from the object it follows.
void IFXGroup::Reset() // FUNCTION: SHH 0x107b4980
{
	m_GroupInstance.Reset();
	m_tmRotation.Identity();
	m_vOffsetPos.Set(0.0f, 0.0f, 0.0f);
}
// Precaches the particle group and the templates it uses.
void IFXGroup::PreCache() // FUNCTION: SHH 0x107b49f0
{
	m_GroupInstance.PreCache();
}
// Loads the particle group and creates its effects. In the game, a group for the UI is put at a fixed position.
bool IFXGroup::Init() // FUNCTION: SHH 0x107b4a10 // The group lock, sleep flag and UI transform await byte verification.
{
	if (!IObject::Init())
		return false;

	bool bSleep = true;
	TParticleSynthInterface* pParticleSynth = TParticleSynthInterface::GetInterface();
	TResource<TFXGroupTemplate> groupTemplate = pParticleSynth->Group_Lock(*m_GroupInstance.GetGroupName());
	SetGroupTemplate(groupTemplate);

	if (m_GroupInstance.Init(TGCoreInterface::GetGCoreInterface()->GetParticleCollisionDistanceScale(), bSleep))
	{
		SetSleeper(bSleep);
		if (m_GroupInstance.GetGroupTemplate()->UseUIList() && !TGO::RunningEditor())
		{
			TMatrix4 oldMat(Mtx_GetWorld());
			oldMat.rl = TVector(0.0f, 0.0f, 10.0f);
			IObject::Mtx_SetWorld(oldMat, true);
		}
		return true;
	}
	else
	{
		return false;
	}
}
// Removes all living particles at once.
void IFXGroup::KillParticles() // FUNCTION: SHH 0x107b4b80
{
	m_GroupInstance.KillParticles();
}
// Runs the effect nCount ticks ahead, so that it looks as if it had already been playing for a while.
void IFXGroup::PreTick(float fElapsed, int nCount) // FUNCTION: SHH 0x107b4ba0
{
	m_GroupInstance.PreTick(fElapsed, nCount, Mtx_GetWorld(), m_tmLastPosition.rl - Mtx_GetWorld().rl, m_vMovementNorm, IsPositionDirty());
}
// Hides the effect and frees its instances, noting which ones to bring back.
void IFXGroup::Ghost() // FUNCTION: SHH 0x107b4c20
{
	if (!Ghosted())
	{
		IObject::Ghost();
		Instance_Release();
	}
}
// Shows the effect again and brings back the instances that were freed when it was hidden.
void IFXGroup::UnGhost() // FUNCTION: SHH 0x107b4c60
{
	if (Ghosted())
	{
		IObject::UnGhost();
		Instance_Restore();
	}
}
// Frees the effect's instances while the group sleeps.
void IFXGroup::Event_Sleep() // FUNCTION: SHH 0x107b4ca0
{
	Instance_Release();
}
// Brings back the effect's instances when the group wakes up.
void IFXGroup::Event_Wake() // FUNCTION: SHH 0x107b4cc0
{
	Instance_Restore();
}
// Frees the effect's instances, noting which ones were in use.
void IFXGroup::Instance_Release() // FUNCTION: SHH 0x107b4ce0
{
	m_GroupInstance.Instance_Release();
}
// Brings back the freed instances and starts again from the current position, without counting a jump.
void IFXGroup::Instance_Restore() // FUNCTION: SHH 0x107b4d00
{
	m_GroupInstance.Instance_Restore();
	UpdateGroupPosition();
	UpdateLastPosition();
}
// Allows the group to sleep, or keeps it awake.
void IFXGroup::SetSleeper(bool bCanSleep) // FUNCTION: SHH 0x107b4d40
{
	m_sleepData.neverSleep = !bCanSleep;
}
// Prints each particle's pool index next to it on the screen, for debugging.
void IFXGroup::RenderIndices(TFXParticleBasic* pList) // FUNCTION: SHH 0x107b4d70
{
	TFXParticleBasic* pParticle = pList;
	TString strIndex;
	TColor clrText(255, 255, 255, 255);
	while (pParticle)
	{
		TVector2 vPos;
		TGO::WorldToScreen(vPos, pParticle->wsPt, false);
		int nIndex = TGO::ParticlePool()->GetIndex(pParticle);
		strIndex.Set("%d", nIndex);
		TRndFont::DebugText(vPos.x, vPos.y, *strIndex, clrText, 0.5f);
		pParticle = pParticle->Next();
	}
}
// Sets the list of matrices that the particle system gets before drawing. The list is not copied.
void IFXGroup::SetMatrixSeries(TMatrix4* pMatrixList, int numMatrices) // FUNCTION: SHH 0x107b4f10
{
	m_GroupInstance.SetMatrixSeries(pMatrixList, numMatrices);
}
// Prepares the effect for drawing, with its bounding sphere and particle axes if those debug options are on.
void IFXGroup::RenderSetup(const TGTickParams& params) // FUNCTION: SHH 0x107b4f40
{
	bool bDrawBoundSphere = IStandard->base.pIF->pDynamicParams->conRenderOptions.particleBoundSphere;
	bool bRenderParticleAxis = IStandard->base.pIF->pDynamicParams->conRenderOptions.particleAxis;
	float fParticleAxisSize = IStandard->base.pIF->pDynamicParams->particleAxisSize;
	const TMatrix4& tmCamera = TGO::GetCamera()->Mtx_GetWorld();
	m_GroupInstance.RenderSetup(bDrawBoundSphere, tmCamera, Mtx_GetWorld(), bRenderParticleAxis, fParticleAxisSize);
}
// Passes the effect's matrix list, if it has one, to the particle system. Always returns true.
bool IFXGroup::SetupMatrixSeries() // FUNCTION: SHH 0x107b4fd0
{
	return m_GroupInstance.SetupMatrixSeries();
}
// Moves the effect, except for UI effects in the game, which always stay at their fixed position.
void IFXGroup::Mtx_SetWorld(const TMatrix4& input, bool bUpdateRigidBodies) // FUNCTION: SHH 0x107b4ff0
{
	if (m_GroupInstance.GetGroupTemplate().IsPtrValid())
	{
		if (!m_GroupInstance.GetGroupTemplate()->UseUIList() || (m_GroupInstance.GetGroupTemplate()->UseUIList() && TGO::RunningEditor()))
		{
			IObject::Mtx_SetWorld(input, bUpdateRigidBodies);
		}
	}
	else
	{
		IObject::Mtx_SetWorld(input, bUpdateRigidBodies);
	}
}
// Adds the particle group's name to the debug text.
bool IFXGroup::GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin) // FUNCTION: SHH 0x107b50b0
{
	IObject::GetDebugWatchInfo(dList, mode, worldOrigin);

	TWatchText text;
	text.color = TColor(255, 255, 255, 0);
	text.string = TString((char*)"Group Name '%s'", *m_GroupInstance.GetGroupName());
	dList.Add(text);
	return true;
}
// Fits the effect's bounding sphere around the mesh or the attachment point that it follows.
void IFXGroup::Render_UpdateAttachmentBoundSphere() // FUNCTION: SHH 0x107b5180
{
	IObject* pAttachedTo = TGO::GetObject(m_nObjectID, false);
	if (!pAttachedTo)
	{
		m_nObjectID = 0;
		return;
	}
	switch (m_aAttachmentType)
	{
	case EPT_Mesh:
	case EPT_MeshOrigin:
		{
			TGMMesh* pMesh = pAttachedTo->Mesh();
			if (pMesh && pMesh->m_pModel.IsPtrValid())
			{
				TBoundSphere boundSphere = *pMesh->m_pModel->GetBoundingSphere();
				boundSphere.m_radius *= 2.0f;
				m_GroupInstance.SetBoundSpherePosition(boundSphere.GetCenter());
				m_GroupInstance.SetBoundSphereRadius(boundSphere.m_radius);
			}
		}
		break;
	case EPT_Bone:
		break;
	case EPT_BoneToBone:
		break;
	case EPT_AttachmentPoint:
		{
			TGMAttachment* pAttach = Attachment();
			if (pAttach)
			{
				m_GroupInstance.SetBoundSpherePosition(pAttach->GetWorld().rl);
				m_GroupInstance.SetBoundSphereRadius(m_GroupInstance.GetGroupTemplate()->GetBoundingRadius());
			}
		}
		break;
	}
}
// Draws a small red sphere at the effect's position if its sphere display is on.
void IFXGroup::Render_Debug(const TDebugDrawOptions& options) // FUNCTION: SHH 0x107b5410
{
	if (m_GroupInstance.IsSphereEnabled())
	{
		TRnd3DPrim::Sphere(Mtx_GetWorld(), 5.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), 5, 5, true, false, -1);
	}
}
// Loads the particle group for the editor.
void IFXGroup::SlayEd_Init() // FUNCTION: SHH 0x107b5490 // The editor resource lookup awaits byte verification.
{
	TParticleSynthInterface* pParticleSynth = TParticleSynthInterface::GetInterface();
	if (pParticleSynth && !m_GroupInstance.GetGroupName().IsEmpty())
	{
		SetGroupTemplate(pParticleSynth->Group_Lock(*m_GroupInstance.GetGroupName()));
	}
}
// Plays the effect in the editor, and hides it once nothing in it is active. Always returns 2.
int IFXGroup::SlayEd_Tick(float fElapsed) // FUNCTION: SHH 0x107b5520
{
	IInstance::SlayEd_Tick(fElapsed);
	// The original keeps the tick result and returns a constant.
	int nTickResult = m_GroupInstance.DoTick(fElapsed, Mtx_GetWorld(), m_tmLastPosition.rl - Mtx_GetWorld().rl, m_vMovementNorm, IsPositionDirty());
	bool bActive = false;
	if (m_GroupInstance.GetGroupTemplate().IsPtrValid())
		bActive = IsActive();
	if (!bActive && !Ghosted())
		Ghost();
	return 2;
}
// Shows the effect's icon and bounding sphere in the editor, with a preview of its particles and meshes.
void IFXGroup::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x107b5630
{
	dList.Add(new TInstRenderDataSprite("Particle", 32.0f));
	if (m_GroupInstance.GetGroupTemplate().IsPtrValid())
	{
		TInstRenderDataSphere* pSphere = new TInstRenderDataSphere(TVector(0.0f, 0.0f, 0.0f), m_GroupInstance.GetGroupTemplate()->GetBoundingRadius());
		pSphere->m_nFilter = RENDER_BOUND;
		dList.Add(pSphere);
		TFileName meshName;
		TFXInstance* pInst = 0;
		for (int i = 0, iTotal = m_GroupInstance.GetInstanceCount(); i < iTotal; ++i)
		{
			pInst = m_GroupInstance.GetInstance(i);
			if (pInst)
			{
				switch (pInst->GetType())
				{
				case FXPARTICLE:
					dList.Add(new TInstRenderDataParticleSynth((TFXParticleInstance*)pInst));
					break;
				case FXMESH:
					{
						meshName.Clear();
						TFXEventMapper* pMap = m_GroupInstance.GetGroupTemplate()->GetEventMapper(i);
						if (pMap && pMap->m_aTemplateType == FXMESH && pMap->m_pTemplate.IsPtrValid())
						{
							TResource<TFXMeshTemplate> pMeshTemplate(pMap->m_pTemplate.m_pResBase);
							meshName = pMeshTemplate->m_strMeshFilename;
						}
						if (meshName.GetFile(REMOVE_EXT))
						{
							dList.Add(new TInstRenderDataMeshEffect(meshName.GetPath(), meshName.GetFile(REMOVE_EXT), (TFXMeshInstance*)pInst));
						}
					}
					break;
				}
			}
		}
	}
	IEntity::SlayEd_QueryDrawInfo(dList);
}
// Starts the effect when a designer triggers it in the editor.
void IFXGroup::SlayEd_Trigger() // FUNCTION: SHH 0x107b5ce0
{
	m_GroupInstance.SendEvent(TFXEvent(PEM_TRIGGER));
}
// Exposes the particle group file to play.
void IFXGroup::Prop_Serialize() // FUNCTION: SHH 0x107b5d10
{
	IObject::Prop_Serialize();
	GetClassScriptDef()->Prop_AddRes("Group Filename", "ParticleSynth", "ParticleSynth", ".pgp", m_GroupInstance.GetGroupNameRef(), 2)->nSlayEdPropType = 3;
}
// Follows its object, advances the effect and hides the group once nothing in it is active any more.
void IFXGroup::Tick(const TGTickParams& params) // FUNCTION: SHH 0x107b5d70
{ TScopeTimer st_IFXGroup_Tick(__FILE__, __LINE__, "IFXGroup_Tick");
	IObject::Tick(params);
	if (m_nObjectID)
		Render_UpdateAttachmentBoundSphere();
	UpdateGroupPosition();
	Tick_PreProcess();
	m_GroupInstance.Tick(params.elapsed, TGO::ConsideredOnscreen(this), Mtx_GetWorld(), Mtx_GetWorld().rl - Mtx_GetLastWorld().rl, GetMovementNorm(), IsPositionDirty());
	bool bIsActive = m_GroupInstance.IsActive(true);
	if (!bIsActive && !Ghosted())
		Ghost();
	Tick_PostProcess();
}
// Spawns a new effect from a particle group file. Returns null if there is no name or the spawn fails.
IFXGroup* IFXGroup::Alloc(const char* pszFilename, const TIDString& pID) // FUNCTION: SHH 0x107b5f80
{
	if (!StrLen(pszFilename))
		return 0;
	IFXGroup* pNewGroup = rtti_cast<IFXGroup>(TGO::Object_SpawnBegin(GetClassScriptDef()));
	pNewGroup->m_GroupInstance.SetGroupName(pszFilename);
	if (!pID.IsEmpty())
		pNewGroup->m_GroupInstance.SetGroupID(pID);
	if (!TGO::Object_SpawnEnd(pNewGroup, 0, m4Identity, true))
		pNewGroup = 0;
	return pNewGroup;
}
// Releases the group's templates in the resource system.
void IFXGroup::UnLock() // FUNCTION: SHH 0x107b60b0
{
	m_GroupInstance.UnLock();
}
// Loads a particle group and its templates ahead of use. Returns false if the group is missing.
bool IFXGroup::PreCache(const char* pszFilename, const TIDString& pszKey) // FUNCTION: SHH 0x107b60d0
{
	return TFXGroupInstance::PreCache(pszFilename, pszKey);
}
// Does nothing.
void IFXGroup::Validate() // FUNCTION: SHH 0x107b60f0
{
}
// Sends an event to the effect. Shows the group if anything is active or on a creation event, else hides it.
void IFXGroup::SendEvent(const TFXEvent& aEvent) // FUNCTION: SHH 0x107b6100
{
	bool bCreate = (aEvent.m_msg == PEM_CREATION);
	m_GroupInstance.SendEvent(aEvent);
	bool bActive = IsActive();
	if (bActive || bCreate)
	{
		if (Ghosted())
		{
			UnGhost();
		}
	}
	else
	{
		if (!Ghosted())
		{
			Ghost();
		}
	}
}
// Returns true once every part of the effect has finished, or if no group is loaded.
bool IFXGroup::IsFinished() // FUNCTION: SHH 0x107b61a0
{
	return m_GroupInstance.IsFinished();
}
// Returns true while any part of the effect is active. Also frees most parts that have become inactive.
bool IFXGroup::IsActive() // FUNCTION: SHH 0x107b61c0
{
	return m_GroupInstance.IsActive(true);
}
// Moves the effect to a point. The first placement does not count as movement.
void IFXGroup::UpdatePosition(const TVector& pos) // FUNCTION: SHH 0x107b61e0
{
	TMatrix4 mat(Mtx_GetWorld());

	mat.rl = pos;

	Mtx_SetWorld(mat, true);

	m_bPositionDirty = true;
	if (!m_bPlaced)
	{
		UpdateLastPosition();
		m_bPlaced = true;
	}
}
// Sets the effect's position and rotation. The first placement does not count as movement.
void IFXGroup::UpdatePosition(const TMatrix4& mat) // FUNCTION: SHH 0x107b6280
{
	Mtx_SetWorld(mat, true);

	m_bPositionDirty = true;
	if (!m_bPlaced)
	{
		UpdateLastPosition();
		m_bPlaced = true;
	}
}
// Places the effect at the object it follows. Only for the mesh origin type does it add the offset.
void IFXGroup::UpdateGroupPosition_Mesh(IObject* pAttachedTo, bool bIsEPTMeshOrigin) // FUNCTION: SHH 0x107b62e0
{
	TMatrix4 tmObject(true);
	if (bIsEPTMeshOrigin)
	{
		if (pAttachedTo)
		{
			TMatrix4 tmRot(m_tmRotation);
			tmRot.rl.Set(m_vOffsetPos);
			tmObject = tmRot * pAttachedTo->Mtx_GetWorld();
			m_pMesh = pAttachedTo->Mesh();
		}
	}
	else if (pAttachedTo)
	{
		m_pMesh = pAttachedTo->Mesh();
		tmObject = pAttachedTo->Mtx_GetWorld();
	}
	else
	{
		Attach_MeshToInstances(0);
		m_aAttachmentType = EPT_Default;
	}

	if (!m_bPlaced)
	{
		UpdateLastPosition();
		m_bPlaced = true;
	}

	Mtx_SetWorld(tmObject, true);
}
// Places the effect at a bone, turned with the bone or only with the whole object, and adds the offset.
void IFXGroup::UpdateGroupPosition_Bone(IObject* pAttachedTo) // FUNCTION: SHH 0x107b64c0
{
	TGMMesh* mesh = pAttachedTo->Mesh();
	if (mesh)
	{
		m_pMesh = mesh;
		TMatrix4 tmObject;
		TAnimationAPI::Skel_GetBoneTransformInWorldSpace(m_pMesh->GetSkelInst(), m_nBoneIndex, tmObject);
		if (m_bBoneOrientation)
		{
			TMatrix4 tmRot(m_tmRotation);
			tmRot.rl.Set(m_vOffsetPos);
			tmObject = tmRot * tmObject;
		}
		else
		{
			TMatrix4 tmCharacter(pAttachedTo->Mtx_GetWorld());
			tmCharacter.rl = tmObject.rl;
			TMatrix4 tmRot(m_tmRotation);
			tmRot.rl.Set(m_vOffsetPos);
			tmObject = tmRot * tmCharacter;
		}

		if (!m_bPlaced)
		{
			UpdateLastPosition();
			m_bPlaced = true;
		}

		Mtx_SetWorld(tmObject, true);
	}
}
// Places the effect at its attachment point, or at the object itself if the point is no longer valid.
void IFXGroup::UpdateGroupPosition_Attachment(IObject* pAttachedTo) // FUNCTION: SHH 0x107b6780
{
	if (pAttachedTo)
	{
		TMatrix4 tmAttachment;
		TGMAttachment* pAttach = Attachment();
		if (pAttach)
			tmAttachment = pAttach->GetWorld();
		else
			tmAttachment = pAttachedTo->Mtx_GetWorld();

		TMatrix4 tmRot(m_tmRotation);
		tmRot.rl.Set(m_vOffsetPos);
		tmAttachment = tmRot * tmAttachment;

		UpdateLastPosition();
		m_bPlaced = true;
		Mtx_SetWorld(tmAttachment, true);
	}
}
// Finishes the effect once no chunks are left to emit from.
void IFXGroup::UpdateGroupPosition_Chunks() // FUNCTION: SHH 0x107b6900
{
	if (m_dEmissionArray.IsEmpty())
	{
		SendEvent(TFXEvent(PEM_FINISH));
	}
}
// Moves the effect with the object, bone or attachment point it follows. Chunks do not move the effect.
void IFXGroup::UpdateGroupPosition() // FUNCTION: SHH 0x107b6950 // Attachment dispatch awaits verification with the cached mesh reset on a valid parent.
{
	IObject* pAttachedTo = TGO::GetObject(m_nObjectID, false);
	if (!pAttachedTo)
	{
		return;
	}

	m_pMesh = 0;
	switch (m_aAttachmentType)
	{
	case EPT_Mesh:
		UpdateGroupPosition_Mesh(pAttachedTo, false);
		break;
	case EPT_MeshOrigin:
		UpdateGroupPosition_Mesh(pAttachedTo, true);
		break;
	case EPT_Bone:
		UpdateGroupPosition_Bone(pAttachedTo);
		break;
	case EPT_AttachmentPoint:
		UpdateGroupPosition_Attachment(pAttachedTo);
		break;
	case EPT_Chunks:
		UpdateGroupPosition_Chunks();
		break;
	}
}











































// Moves the effect to a point in the world. Same as UpdatePosition.
void IFXGroup::SetAbsPosition(const TVector& pos) // FUNCTION: SHH 0x107b6a10
{
	UpdatePosition(pos);
}
// Sets the effect's transform in the world. Same as UpdatePosition.
void IFXGroup::SetAbsPosition(const TMatrix4& pos) // FUNCTION: SHH 0x107b6a30
{
	UpdatePosition(pos);
}
// Switches the effect to another particle group. Returns false if that fails.
bool IFXGroup::SetGroupTemplate(TResource<TFXGroupTemplate>& pGroup) // FUNCTION: SHH 0x107b6a50
{
	return m_GroupInstance.SetGroupTemplate(pGroup);
}
// Frees one part of the effect. Returns false if there is no part with that index.
bool IFXGroup::RemoveInstance(int nIdx) // FUNCTION: SHH 0x107b6a70
{
	return m_GroupInstance.RemoveInstance(nIdx);
}
// Reads the offset of each part of the effect from its template again.
void IFXGroup::UpdateOffsets() // FUNCTION: SHH 0x107b6a90
{
	m_GroupInstance.UpdateOffsets();
}
// Returns one part of the effect by its index, or null for a bad index or a part that does not exist now.
TFXInstance* IFXGroup::GetInstance(int nIdx) // FUNCTION: SHH 0x107b6ab0
{
	return m_GroupInstance.GetInstance(nIdx);
}
// Sets one of the inputs through which game code can vary the effect. Each of them starts at 1.
void IFXGroup::SetProgrammableModulator(int nModIndex, float fValue) // FUNCTION: SHH 0x107b6ad0
{
	m_GroupInstance.SetProgrammableModulator(nModIndex, fValue);
}
// Sets the scale of one template of the group, and of the part made from it.
void IFXGroup::SetTemplateScale(TFXEventMapper* pEventMapper, float fValue) // FUNCTION: SHH 0x107b6b00
{
	m_GroupInstance.SetTemplateScale(pEventMapper, fValue);
}
// Scales the whole effect.
void IFXGroup::Scale(float fScale) // FUNCTION: SHH 0x107b6b30
{
	m_GroupInstance.Scale(fScale);
}
// Gives the particle parts a mesh emitter that has no mesh and sets no positions. pMeshInstance is not used.
void IFXGroup::Attach_MeshToInstances(TGMMesh* pMeshInstance) // FUNCTION: SHH 0x107b6b60
{
	for (int i = 0, iMax = m_GroupInstance.GetInstanceCount(); i < iMax; ++i)
	{
		TFXInstance* pInstance = m_GroupInstance.GetInstance(i);
		if (pInstance && pInstance->GetType() == FXPARTICLE)
		{
			static_cast<TFXParticleInstance*>(pInstance)->SetMesh();
		}
	}
}
// Meant to emit from an object's mesh, but no emitter gets it. The effect can still follow the object.
void IFXGroup::Attach_Mesh(int nObjectID, const TIDString& meshName, TGMMesh* pMesh, bool bSetAttachmentType) // FUNCTION: SHH 0x107b6be0
{
	if (m_nObjectID == GetID())
	{
		Warning(WARNING_Programming, TString("Cannot attach a mesh (%s) to the group '%s' because this group already contains emitter mesh(s)!", meshName.ToCharPtr(), *m_GroupInstance.GetGroupName()));
		return;
	}

	TGMMesh* pMeshToAttach = 0;
	TGMMeshSpec* pMeshSpec = 0;
	IObject* pAttachedTo = TGO::GetObject(nObjectID, false);
	if (pMesh)
	{
		m_nObjectID = nObjectID;
		pMeshToAttach = pMesh;
		if (bSetAttachmentType)
			m_aAttachmentType = EPT_MeshOrigin;
	}
	else if (pAttachedTo->Mesh_Get(pMeshSpec, pMeshToAttach))
	{
		m_nObjectID = nObjectID;
	}

	if (pMeshToAttach)
		Attach_MeshToInstances(pMeshToAttach);
}










// Makes the effect follow a bone of an object. With bBoneOrientation it also turns with the bone, otherwise it
// turns with the object. The bone index must be valid.
void IFXGroup::Attach_Bone(int nObjectID, short nBoneIndex, bool bBoneOrientation) // FUNCTION: SHH 0x107b6d70 // The bone-index assertion and attachment assignments await byte verification.
{
	ASSERTMSG(nBoneIndex!=-1, TString("IFXGroup::AttachBone: bad bone index %d", nBoneIndex));
	m_nObjectID = nObjectID;
	m_aAttachmentType = EPT_Bone;
	m_nBoneIndex = nBoneIndex;
	m_bBoneOrientation = bBoneOrientation;
}

static IObject* g_pLastAttached;
// Returns the attachment point the effect follows, or null if its object is gone or has a different mesh.
TGMAttachment* IFXGroup::Attachment() const // FUNCTION: SHH 0x107b6e80
{
	if (!m_attachmentObjectId)
		return 0;

	IObject* pObject = TGO::GetObject(m_attachmentObjectId, false);
	if (!pObject)
	{
		m_attachmentObjectId = 0;
		return 0;
	}

	if (pObject->Mesh() != m_pAttachmentSafetyMesh)
	{
		m_attachmentObjectId = 0;
		return 0;
	}

	g_pLastAttached = pObject;
	return m_pInternalAttachmentPtr;
}
// Makes the effect follow a named attachment point of an object. If there is none, the attachment type is kept.
void IFXGroup::Attach_Attachment(int nObjectID, const TIDString& strAttachmentName) // FUNCTION: SHH 0x107b6f10
{
	m_nObjectID = nObjectID;
	IObject* pObject = rtti_cast<IObject>(TGO::GetObject(nObjectID, false));
	if (pObject)
	{

		ASSERTMSG(!strAttachmentName.IsEmpty(), TString("Attempted to set attachment point when no attachment string was sent! - DAM"));
		m_pInternalAttachmentPtr = pObject->Attachment_Get(strAttachmentName, true);
		if (m_pInternalAttachmentPtr)
		{
			m_attachmentObjectId = pObject->id;
			m_pAttachmentSafetyMesh = pObject->Mesh();
			m_aAttachmentType = EPT_AttachmentPoint;
		}
	}
}
// Meant to emit from an object's chunks, but their matrices stay null. Returns false if attached to itself.
bool IFXGroup::Attach_Chunks(int nObjectID, const TArray<int>& dChunkArray) // FUNCTION: SHH 0x107b70a0
{
	if (m_nObjectID == GetID())
	{
		Warning(WARNING_Programming, TString("Cannot attach chunk meshes to the group '%s'!", *m_GroupInstance.GetGroupName()));
		return false;
	}
	else
	{
		IObject* pObj = TGO::GetObject(nObjectID, false);
		if (pObj)
			Mtx_SetWorld(pObj->Mtx_GetWorld(), true);
	}

	m_dChunkArray.Clear();
	m_dChunkArray = dChunkArray;
	m_dEmissionArray.SetLength(dChunkArray.Length(), 0);

	for (int i = 0, iTotal = m_GroupInstance.GetInstanceCount(); i < iTotal; ++i)
	{
		TFXInstance* pInstance = m_GroupInstance.GetInstance(i);
		if (pInstance && pInstance->GetType() == FXPARTICLE)
		{
			static_cast<TFXParticleInstance*>(pInstance)->Attach_Chunks(&m_dEmissionArray);
			m_aAttachmentType = EPT_Chunks;
		}
	}

	return true;
}
// Meant to bind a strip effect to an object, but only looks up the binding. Always returns false.
bool IFXGroup::Attach_StripBindings(int nObjectID, const char* pszStripName, const char* pszBindingName, const TGObjectBind& aBinding) // FUNCTION: SHH 0x107b7290
{
	bool bReturn = false;
	if (m_GroupInstance.GetGroupTemplate().IsPtrValid())
	{
		for (int i = 0, iTotal = m_GroupInstance.GetGroupTemplate()->GetEventMapperCount(); i < iTotal; ++i)
		{
			TFXEventMapper* pMap = m_GroupInstance.GetGroupTemplate()->GetEventMapper(i);
			if (pMap->m_pTemplate.IsPtrValid() && pMap->m_pTemplate->GetType() == 3)
			{
				TResource<TFXStripTemplate> pStripTemplate(pMap->m_pTemplate.m_pResBase);
				if (pMap->IsEventLayerNamed(pszStripName))
				{
					int nBindingIndex;
					if (pStripTemplate->GetBindingIndex(nBindingIndex, pszBindingName))
					{
						if (i < m_GroupInstance.GetInstanceCount() && m_GroupInstance.GetInstance(i) && m_GroupInstance.GetInstance(i)->GetType() == 3)
						{
							TFXStripInstance* pStripInstance = (TFXStripInstance*)m_GroupInstance.GetInstance(i);
							(void)pStripInstance;
							break;
						}
					}
				}
			}
		}
	}
	return bReturn;
}
// Sets the offset and rotation that the effect keeps from the object, bone or point it follows.
void IFXGroup::SetOffset(const TVector& vOffPos, const TVector& vOffRot) // FUNCTION: SHH 0x107b7450
{
	TMatrix4 tmRotation;
	tmRotation.Identity();
	m_tmRotation.Identity();
	TQuat spinx(TAxisAngle(m_tmRotation.rx, vOffRot.x));
	TQuat spiny(TAxisAngle(m_tmRotation.ry, vOffRot.y));
	TQuat spinz(TAxisAngle(m_tmRotation.rz, vOffRot.z));
	spinx = spinx * spiny * spinz;
	spinx.MakeMatrix(tmRotation);
	m_tmRotation *= tmRotation;
	m_vOffsetPos = vOffPos;
}
// FUNCTION: SHH 0x107b9230 ??0?$TArray@PAUTMatrix4@@@@QAE@XZ
void IFXGroup::SetOffset(const TMatrix4& tmOffset) // FUNCTION: SHH 0x107b76f0
{
	m_tmRotation = tmOffset;
	m_vOffsetPos = tmOffset.rl;
	m_tmRotation.rl.Set(0.0f, 0.0f, 0.0f);
}
// FUNCTION: SHH 0x107b92b0 ??1?$TArray@PAUTMatrix4@@@@UAE@XZ
const TString IFXGroup::toString() // FUNCTION: SHH 0x107b7780
{
	TString strDebug;
	if (m_GroupInstance.GetGroupTemplate().IsPtrValid())
	{
		strDebug.Set("\nIFXGroup Name: %s\nMappers: %d; Instances: %d\n", m_GroupInstance.GetGroupTemplate()->GetName(), m_GroupInstance.GetGroupTemplate()->GetEventMapperCount(), m_GroupInstance.GetInstanceCount());
		for (int i = 0, iTotal = MathMin(m_GroupInstance.GetInstanceCount(), m_GroupInstance.GetGroupTemplate()->GetEventMapperCount()); i < iTotal; ++i)
		{
			TFXEventMapper* pMap = m_GroupInstance.GetGroupTemplate()->GetEventMapper(i);
			if (pMap)
			{
				TResource<TFXTemplate> pTestTemplate = TParticleSynthInterface::GetInterface()->Template_Lock(*pMap->GetTemplateName(), pMap->m_aTemplateType);
				pMap->m_pTemplate->SetName(*pMap->GetTemplateName());
				strDebug += TString("  [%d] Mapper = %s (%s); Instance = %x\n", i, *pMap->GetTemplateName(), pTestTemplate.IsPtrValid() ? "Success" : "FAILED", m_GroupInstance.GetInstance(i));
			}
		}
		IObject* pAttachedTo = TGO::GetObject(m_nObjectID, false);
		strDebug += TString("Parent Object: %s [0x%x]\nAttachment: ", pAttachedTo ? pAttachedTo->GetName() : "[No Parent]", pAttachedTo);
		switch (m_aAttachmentType)
		{
		case EPT_Default:
			strDebug += TString("[None]\n");
			break;
		case EPT_Mesh:
			strDebug += TString("Mesh\n");
			break;
		case EPT_MeshOrigin:
			strDebug += TString("MeshOrigin\n");
			break;
		case EPT_Bone:
			strDebug += TString("Bone ");
			if (ICharacter* pCharacter = rtti_cast<ICharacter>(pAttachedTo))
			{
				strDebug += TString("{%s}", *pCharacter->m_className);
			}
			break;
		case EPT_BoneToBone:
			strDebug += TString("Bone to Bone ");
			break;
		case EPT_AttachmentPoint:
			strDebug += TString("Attachment Point ");
			if (pAttachedTo && Attachment())
			{
				strDebug += TString("(%s)", Attachment()->GetName()); // R36: original passes TIDString by value to %s
			}
			break;
		case EPT_Chunks:
			strDebug += TString("Chunks");
			break;
		}
	}
	else
	{
		strDebug = "[No Group Template!]";
	}
	strDebug += TString("\n");
	return strDebug;
}
// FUNCTION: SHH 0x107b93a0 ?OnHeapSwitch@?$TArray@PAUTMatrix4@@@@UAEXXZ
void IFXGroup::OnResourceReloaded() // FUNCTION: SHH 0x107b7e60
{
	KillParticles();
	bool bSleep = false;
	m_GroupInstance.Clear();
	m_GroupInstance.Init(TGCoreInterface::GetGCoreInterface()->GetParticleCollisionDistanceScale(), bSleep);
}
// FUNCTION: SHH 0x107b93e0 ?OnHeapReset@?$TArray@PAUTMatrix4@@@@UAEXXZ
// Compiler-generated and template instances in this object:
// FUNCTION: SHH 0x107b8d20 ??_EIFXGroup@@UAEPAXI@Z
// FUNCTION: SHH 0x107b94a0 ?SetLength@?$TArray@PAUTMatrix4@@@@QAEXHABQAUTMatrix4@@@Z
inline TInstRenderDataMeshEffect::TInstRenderDataMeshEffect(const char* path, const char* name, TFXMeshInstance* mesh) // FUNCTION: SHH 0x107b8d60
	: TInstRenderDataMesh(path, name, false, 0), pFXMesh(mesh)
{
	bCanBeBuffered = false;
}
// FUNCTION: SHH 0x107b95a0 ??_G?$TArray@PAUTMatrix4@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107b8f30 ??_GTInstRenderDataMeshEffect@@UAEPAXI@Z
// FUNCTION: SHH 0x107b8f70 ??C?$TResource@UTFXTemplate@@@@QAEPAUTFXTemplate@@XZ
// FUNCTION: SHH 0x107b90d0 ??C?$TResource@UTFXMeshTemplate@@@@QAEPAUTFXMeshTemplate@@XZ
// FUNCTION: SHH 0x107b9960 ?CreateInstance@?$TScriptDefTemplate@UIFXGroup@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x107b9ae0 ?GetTypeInfo@?$TScriptDefTemplate@UIFXGroup@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x107b9b10 ?CreateDefaultInstance@?$TScriptDefTemplate@UIFXGroup@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x107b9cb0 ??_E?$TScriptDefTemplate@UIFXGroup@@@@UAEPAXI@Z
// FUNCTION: SHH 0x107b95e0 ?Erase@?$TArray@PAUTMatrix4@@@@QAEXPAPAUTMatrix4@@0@Z
// FUNCTION: SHH 0x107b96c0 ?Expand@?$TArray@PAUTMatrix4@@@@AAEXH@Z
// FUNCTION: SHH 0x107b9760 ?SetAllocLength@?$TArray@PAUTMatrix4@@@@QAEXH@Z
// FUNCTION: SHH 0x107b9910 ?Allocate@?$TArray@PAUTMatrix4@@@@CAPAPAUTMatrix4@@H@Z