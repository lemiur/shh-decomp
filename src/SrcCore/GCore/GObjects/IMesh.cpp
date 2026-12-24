#include "RenderAPI.h"
#include "XMLHeader.h"
#include "StdDynArray.hpp"
#include "IMesh.h"
#include "MeshProperties.h"
#include "StdRtti.h"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "InstanceManager.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "StdGlobalResource.h"
#include "../../../Slayer/StdGlobal/StdGlobalStream.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/RndMesh.h"
#include "GO.h"
#include "../../GMesh/GMMesh.h"
#include "../../../Slayer/StdGlobal/EGlobalPhysicsClasses.h"
#include "../THavokRagdollManager.h"
#include "../../GHavokPhysics/HavokRigidBody.h"
#include "../../GHavokPhysics/HavokCollisionSystem.h"
// flags: /D RND_EXTERNAL
#include "TargetFinder.h"
#include "IProjectileManager.h"
#include "IStreamedCinematicManager.h"
#include "../../GScriptCore/ProjectileMacro.h"
#include "RndModel.hpp"
#include "Scene/RndScene.h"
#include "../../../Slayer/Tools/HavokTools/SurfaceMaterial.h"
#include "IInteractiveMesh.h"
#include "TInstRenderData.h"
#include "../../GMesh/GMAnimMesh.h"
#include "IStatic.h"
#include "IAnimatedMesh.h"
#include "IBreakable.h"
#include "GWatchState.h"
#include "../../GHavokPhysics/HavokShapes.h"
#include "../../GHavokPhysics/HavokCharacterProxyApi.h"
namespace physics { namespace helpers { float CalculateMeshMass(TGMMesh* pMesh); TVector CalculateCenterOfMass(TGMMesh* pMesh); } }
static const char* s_pTextureVariationName[4] = { "[Default]", "_var01", "_var02", NULL };
static const char* s_pTextureExt = NULL;

static const TIDString g_idsDefault = TIDStringLiteral("Default");
mesh::TPropertyList IMesh::m_meshProperties;






INSTANCE_IMPLEMENT(IMesh, IEntity) // FUNCTION: SHH 0x104185c0 // FUNCTION: SHH 0x104185d0 // FUNCTION: SHH 0x104185e0 // FUNCTION: SHH 0x104185f0 // FUNCTION: SHH 0x10418600















































































































// Starts as a visible scene mesh with 20 hit points and collision, using the default material, texture and mesh
// variation. No model is loaded yet.
IMesh::IMesh() // FUNCTION: SHH 0x10418640
	: m_IsCameraFacing(false)
	, m_IsVisible(true)
	, m_AutoGenerateBounds(false)
	, m_UseHiResShadows(false)
	, m_vRndBoundOffset(0.0f, 0.0f, 0.0f)
	, m_eExplosion((unsigned int)-1)
	, m_myClass(PHYSICS_CLASS_SCENE)
	, m_SurfaceMaterialName("Default")
{
	m_textureVariationIndex = 0;
	m_timerGroup = 6;
	mesh.m_file.SetPath("");
	managerFlags |= 0x200;
	managerFlags |= MANAGERFLAG_UNK80;
	managerFlags |= 0x40000;
	m_pMesh = 0;
	m_renderClassify = 1;
	m_health.current = 20.0f;
	m_alphaFadeWhenCharIsNear = false;
	m_bHasCollision = true;
	m_bAllowBreak = true;
	m_thisFrameAlpha = -1.0f;
	m_bApplyOnlyAmbientLighting = false;
	m_thisFrameAlpha = 1.0f;
	m_keepCollisionAfterDeath = false;
	m_physicsProps.m_options |= 1;
	m_meshPropertyMode = MESHPROP_UseDefault;
	m_meshPropertiesIndex = 0;
	unk384 = m_meshPropertiesIndex - 1;
	m_overrideMeshProperties = false;
	m_overridePhysicsProps = false;
	m_triggerAction = 0;
	m_dVariationNames.Add(TIDStringLiteral("Default"));
}














// Exposes the mesh and how it looks (visibility, ambient light, texture and part variations, fading, shadows),
// how it breaks and what it then triggers, and its collision and physics settings.
void IMesh::Prop_Serialize() // FUNCTION: SHH 0x10418960
{
	IObject::Prop_Serialize();
	TArray<TString> dTypes;

	TScriptDef* pScriptDef = GetClassScriptDef();



	const char* pDescTAction[6] = {
		"Standard",
		"Untrigger",
		"Destroy",
		"Ghost",
		"UnGhost",
		0
	};
	pScriptDef->Prop_AddBool("Is visible?", m_IsVisible, 0)->SetHelpText("Setting this to false will remove the mesh is from the render lists but the object will still receive ticks.");

	TArray<const char*> meshTemplates;
	meshTemplates.Add("[Default]");
	for (int i = 0; i < m_meshProperties.m_propList.Length(); ++i)
	{
		if (UsesPropertyType(m_meshProperties.m_propList[i]))
			meshTemplates.Add(*m_meshProperties.m_propList[i]->m_name);
	}

	if (TProperty* prop = pScriptDef->Prop_AddFltrGrpBegin_("Mesh Properties Type", (int&)m_meshPropertyMode, 0x40, __FILE__, __LINE__))
	{
		prop->nSlayEdPropType = 2;
		pScriptDef->Prop_AddFltrGrp_Label("Use Mesh Defaults");
		pScriptDef->Prop_AddFltrGrp_Label("Select Custom");
		pScriptDef->Prop_AddDrp("Mesh Template", m_meshPropertiesIndex, 0x40, meshTemplates)->nSlayEdPropType = 2;
		pScriptDef->Prop_AddFltrGrp_End();
	}
	pScriptDef->Prop_AddBool("Override Mesh Properties?", m_overrideMeshProperties, 0);
	pScriptDef->Prop_AddGrp_("Mesh Properties", m_props, 0, __FILE__, __LINE__);

	pScriptDef->Prop_AddClr("Ambient light", reinterpret_cast<TRGB&>(m_ambient.r), 0)->SetHelpText("This is the ambient color applied to the materials of this entity (only applies to meshes)");
	pScriptDef->Prop_AddBool("Ambient lighting only", m_bApplyOnlyAmbientLighting, 0)->SetHelpText("Apply only ambient lighting during rendering");
	pScriptDef->Prop_AddMesh("MeshName", mesh.m_pOverridePath ? mesh.m_pOverridePath : mesh.m_file.GetPath(), mesh, 0)->nSlayEdPropType = 2;


	pScriptDef->Prop_AddGrp_("BreakType", m_breakController, 0, __FILE__, __LINE__);
	pScriptDef->Prop_AddInstPtrList("Trigger when Destroyed", m_triggerWhenDestroyed, 0x20, 0);

	pScriptDef->Prop_AddDrp("Trigger Action", m_triggerAction, 0, pDescTAction, 5)->SetHelpText("Determines what this trigger does.");

	pScriptDef->Prop_AddBool("Allow Break", m_bAllowBreak, 0);
	pScriptDef->Prop_AddBool("Alpha fade when cam near?", m_alphaFadeWhenCharIsNear, 0)->SetHelpText("When this mesh occludes the player, fade it out (must have collision on, or be linked to by a brush persistent using 'Fade Object List')");
	pScriptDef->Prop_AddDrp("Texture name variation", m_textureVariationIndex, 0, s_pTextureVariationName, 3)->SetHelpText("The mesh when loaded will look for textures with this alternate suffix")->nSlayEdPropType = 2;


	pScriptDef->Prop_AddDataDrpIDStr("Mesh Variations", m_idsVariationName, 0, m_dVariationNames)->SetHelpText("Select the Mesh Variation")->nSlayEdPropType = 2;

















	pScriptDef->Prop_AddDrpStr("Collision Filter Name", m_MyClassName, 0, g_CollisionFilterMapName, PHYSICS_CLASS_MAX)->SetHelpText("Refer to the wiki page http://wiki/index.php/CollisionFilters for info.");
	if (TGO::RunningEditor())
	{
		TSurfaceEdgePropertyManager* pSurfaceManager = TSurfaceEdgePropertyManager::GetToolInstance();
		pScriptDef->Prop_AddDrpStr("Collision Material Name", m_SurfaceMaterialName, 0, pSurfaceManager->unk54);
	}
	else
		pScriptDef->Prop_AddStr("Collision Material Name", m_SurfaceMaterialName, 0);
	pScriptDef->Prop_AddBool("Auto Generate Collision", m_AutoGenerateBounds, 0)->SetHelpText("If TRUE then the collision created will come from the meshes bounding box.");


	pScriptDef->Prop_AddBool("Is Camera Facing", m_IsCameraFacing, 0);

	pScriptDef->Prop_AddBool("Override Physics Properties?", m_overridePhysicsProps, 0);
	pScriptDef->Prop_AddGrp_("Physics Override Properties", m_physicsProps, 0, __FILE__, __LINE__);

	pScriptDef->Prop_AddBool("Use HiRes Shadows", m_UseHiResShadows, 0)->SetHelpText("TRUE means the character has much higher res shadows. Only use this for cinematic characters!");
}







// Fills in the collision filter name from the physics class before the properties are read or written. In the
// game this always replaces the name; in the editor only when it is empty.
void IMesh::SerializeProperties(TArchive& aArchive) // FUNCTION: SHH 0x10419070
{
	if (TGO::RunningEngine())
	{
		m_MyClassName.Set(GetCollisionFilterMapName(m_myClass));
	}
	else if (m_MyClassName.IsEmpty())
	{
		m_MyClassName.Set(GetCollisionFilterMapName(m_myClass));
	}
	IObject::SerializeProperties(aArchive);
}




// Loads the mesh, sets up its collision and variation and adds it to the world's render list. Returns false
// when no mesh file is set or the file is not found. An interactive mesh with "marker" in its file name stays
// hidden.
bool IMesh::Init() // FUNCTION: SHH 0x10419120
{
	if (!IObject::Init())
		return false;
	if (!StrLen(mesh.m_file.GetFile(REMOVE_EXT)))
		return false;
	RegisterStreamingMesh();
	if (!m_MyClassName.IsEmpty())
		m_myClass = (PHYSICS_CLASS)GetCollisionFilterIndex(*m_MyClassName);
	TSurfaceEdgePropertyManager* pSurfaceMgr = TSurfaceEdgePropertyManager::GetInstance();
	m_pSurfaceMaterial = pSurfaceMgr->Find(TIDString(m_SurfaceMaterialName));

	if (!LoadMesh())
		return false;

	if (m_idsVariationName.IsEmpty())
		m_idsVariationName = g_idsDefault;

	static_cast<IMeshVariationManager*>(IMeshVariationManager::GetSingleton())->InitMeshVariation(this);

	if (!Breakable() && (managerFlags & 0x200))
		SetManagerFlags(managerFlags & ~0x200);

	if (Ghosted())
		Ghost();

	if (m_IsVisible && m_pMesh->m_pModel.IsResourceValid() && m_meshLinks.IsEmpty())
	{
		bool bRender = true;
		IInteractiveMesh* pIMesh = rtti_cast<IInteractiveMesh>(this);
		if (pIMesh && StrIStr(mesh.m_file.GetFile(REMOVE_EXT), "marker"))
		{
			SetVisible(false);
			bRender = false;
		}
		if (bRender)
			m_pMesh->m_pModel->AddToRenderList(TRndScene::GetDefaultWorldListID(), 0);
	}

	if (m_IsCameraFacing)
		SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);

	return true;
}














// Creates the collision for this mesh, unless collision is switched off or the mesh already has a ragdoll.
void IMesh::InitBounds() // FUNCTION: SHH 0x10419400
{
	if (m_bHasCollision)
	{
		if (!m_pMesh->GetRagdollMgr() || !m_pMesh->GetRagdollMgr()->GetRagdoll())
		{
			InitBounds(this, m_pMesh, m_myClass, 3, false, m_AutoGenerateBounds);
		}
	}
}
// Creates the physics from the collision file, or from the mesh's box if allowed. Returns only the box's body.
physics::TRigidBody* IMesh::InitBounds(IObject* inst, TGMMesh* mesh, PHYSICS_CLASS physicsFlags, unsigned int collisionMode, bool alwaysAllowResize, bool autoGenBounds) // FUNCTION: SHH 0x10419490
{
	if (!inst || !mesh)
		return NULL;

	physics::TRigidBody* rigidBody = NULL;
	physics::InitPhysics(inst, physics::TObjectParams());
	IMesh* meshInst = rtti_cast<IMesh>(inst);

	inst->SetManagerFlags(inst->managerFlags | 0x40);

	physics::TRigidBodyProps props(physicsFlags);
	props.m_motionType = physics::TRigidBodyProps::Dynamic;

	if (rtti_cast<IStatic>(inst))
		props.m_motionType = physics::TRigidBodyProps::Fixed;
	else if (rtti_cast<IAnimatedMesh>(inst))
		props.m_motionType = physics::TRigidBodyProps::Keyframed;
	else if (rtti_cast<IBreakable>(inst))
	{
		IBreakable* pBreakable = static_cast<IBreakable*>(inst);
		if (pBreakable->IsFixed())
			props.m_motionType = physics::TRigidBodyProps::Fixed;
	}

	if (meshInst->m_overridePhysicsProps)
	{
		props.m_data = meshInst->m_physicsProps;
		props.m_overrideData = true;
	}

	props.m_data.m_options = meshInst->m_physicsProps.m_options;

	if (mesh->m_pCollisionFileData.IsPtrValid())
	{
		inst->GetPhysics()->LoadPhysicsData(props, mesh->m_pCollisionFileData.GetPtr(), NULL);
	}
	else if (autoGenBounds && !TGO::RunningEditor())
	{
		if (mesh->m_pModel.CanBeStreamed())
		{
			Warning(WARNING_LevelDesign, TString("IMesh %d has been flagged to auto-generate collision, but is a streamed mesh.  Collision cannot be generated.", inst->GetID()).GetBufPtr());
		}
		else
		{
			TBoundBox boundBox;
			mesh->m_pModel->GetLocalBoundBox(mesh->m_baseMesh, boundBox);
			TVector halfExtents = (boundBox.m_vMax - boundBox.m_vMin) * 0.5;
			TVector centerPoint = (boundBox.m_vMax + boundBox.m_vMin) * 0.5;

			ASSERTMSG(halfExtents.x > 0.0f, TErrorString("Bound of mesh %s has a bad Width and will cause a Havok crash. Width = %.4f", mesh->m_pModel->GetName(), halfExtents.x));
			ASSERTMSG(halfExtents.y > 0.0f, TErrorString("Bound of mesh %s has a bad Height and will cause a Havok crash. Height = %.4f", mesh->m_pModel->GetName(), halfExtents.y));
			ASSERTMSG(halfExtents.z > 0.0f, TErrorString("Bound of mesh %s has a bad Depth and will cause a Havok crash. Depth = %.4f", mesh->m_pModel->GetName(), halfExtents.z));

			physics::TBoxProps autoGenBox(halfExtents);
			props.m_data = meshInst->m_physicsProps;
			props.m_overrideData = true;
			props.m_data.m_mass = physics::helpers::CalculateMeshMass(mesh);
			props.m_data.m_centerOfMass = physics::helpers::CalculateCenterOfMass(mesh);

			if (!centerPoint.Compare(TVector::ZERO, 0.01f))
			{
				rigidBody = physics::collision::CreateRigidBody(inst, props, physics::CreateShape(autoGenBox, centerPoint));
			}
			else
			{
				rigidBody = physics::collision::CreateRigidBody(inst, props, physics::CreateShape(autoGenBox));
			}
		}
	}

	return rigidBody;
}


// Returns true when the property template is of the plain mesh kind, not one for a derived class.
bool IMesh::UsesPropertyType(mesh::TPropertiesBaseContainer* container) const // FUNCTION: SHH 0x1041a0c0
{
	return StrICmp(container->GetTypeName(), "TPropertiesBaseContainer") == 0;
}
// Creates an empty property template of the plain mesh kind, or returns null for any other type name.
mesh::TPropertiesBaseContainer* IMesh::ConstructContainer(const char* name) // FUNCTION: SHH 0x1041a0f0
{
	if (StrICmp(name, "TPropertiesBaseContainer") == 0)
		return new mesh::TPropertiesBaseContainer;
	return 0;
}

// Stops the streaming callbacks and frees the mesh, its separate parts and the load error text.
IMesh::~IMesh() // FUNCTION: SHH 0x1041a180
{
	if (IStandard->base.pIF->pStreamMgr)
	{
		IStandard->base.pIF->pStreamMgr->RemoveInstanceCallbacks(this);
	}
	DeleteMeshes();
	delete m_pMesh;
	m_pMesh = 0;
	delete[] m_pInitFailMessage;
	m_pInitFailMessage = 0;
}

// Returns the loaded mesh, or null when none is loaded.
TGMMesh* IMesh::Mesh() // FUNCTION: SHH 0x1041a340
{
	return m_pMesh;
}
// Returns true when the mesh file has this name. Ignores case, the path and the extension.
bool IMesh::IsMeshNamed(const char* pName) // FUNCTION: SHH 0x1041a360 // Awaiting byte verification of the boolean return branches.
{
	if (StrICmp(mesh.m_file.GetFile(REMOVE_EXT), pName) == 0)
		return true;
	return false;
}


// Stops the streaming callbacks before the object is deleted, so that they can't reach it afterwards.
void IMesh::Event_Delete() // FUNCTION: SHH 0x1041a3a0
{
	if (IStandard->base.pIF->pStreamMgr)
	{
		IStandard->base.pIF->pStreamMgr->RemoveInstanceCallbacks(this);
	}
	IObject::Event_Delete();
}
// Stops the streaming callbacks. With the dump-data option on, also frees the mesh (later if in a cutscene).
void IMesh::Object_Remove() // FUNCTION: SHH 0x1041a3e0
{
	if (IStandard->base.pIF->pStreamMgr)
	{
		IStandard->base.pIF->pStreamMgr->RemoveInstanceCallbacks(this);
	}
	IObject::Object_Remove();
	if (IStandard->base.pIF->pStaticParams->dumpData && m_pMesh)
	{
		if (!PlayingCinematic())
		{
			delete m_pMesh;
		}
		else
		{
			IStreamedCinematicManager::AddDeletableMesh(m_pMesh);
		}
		m_pMesh = 0;
	}
}
// Resets the mesh properties to the defaults, unless they are overridden. No property template is ever loaded.
void IMesh::InitProperties() // FUNCTION: SHH 0x1041a4b0
{
	if (!m_overrideMeshProperties)
	{
		SetMeshProperties(m_meshPropertiesIndex - 1);
	}
}
// Returns the maximum hit points.
float IMesh::GetInitialHealth() // FUNCTION: SHH 0x1041a4f0
{
	return m_health.max;
}
// Moves the mesh. The extra scale step multiplies by the identity matrix and so changes nothing.
void IMesh::Mtx_SetWorld(const TMatrix4& input, bool bUpdateRigidBodies) // FUNCTION: SHH 0x1041a510
{
	TMatrix4 temp(input);
	TMatrix4 scaleMat(true);
	TVector offset = temp.rl;

	temp.rl = TVector::ZERO;
	temp = scaleMat * temp;
	temp.rl = offset;

	IObject::Mtx_SetWorld(temp, bUpdateRigidBodies);
}
// Records the suffix of the chosen texture variation. Nothing reads it, so it has no effect.
void IMesh::SetTextureSuffix() // FUNCTION: SHH 0x1041a650
{
	if (!m_textureVariationOverride.IsEmpty())
	{
		s_pTextureExt = *m_textureVariationOverride;
	}
	else if (m_textureVariationIndex)
	{
		s_pTextureExt = s_pTextureVariationName[m_textureVariationIndex];
	}
}


// Loads the model, as an animated mesh if a skeleton exists for it, and sets up its properties, collision and
// separate parts. Returns false and records an error text when the file is not found. A mesh that is already
// loaded is deleted and loaded again, unless it lies in the global heap: then it is kept as it is.
bool IMesh::LoadMesh() // FUNCTION: SHH 0x1041a6e0
{
	if (m_pMesh && Mem_DataIsInGlobalHeap(m_pMesh))
		return true;

	if (m_pMesh)
	{
		delete m_pMesh;
	}
	m_pMesh = 0;

	if (IStandard->base.pIF->pRes->QueryResourceExists(mesh.m_file.GetFile(REMOVE_EXT), RESOURCETYPE_SKELETON_MODEL))
	{
		m_pMesh = new TGMAnimMesh;
	}
	else
	{
		m_pMesh = new TGMMesh;
	}

	PostLoadMesh();
	bool bLoaded = m_pMesh->Load(mesh);
	s_pTextureExt = 0;

	if (bLoaded)
	{
		MeshIsLoaded();
		Mtx_MeshVersionCorrect();
		InitProperties();
		InitBounds();
		SetupMeshes();
		UpdateMeshes();
		m_pMesh->Update_Base(Mtx_GetWorld(), 0.0f, Render_GetScale(), m_vRndBoundOffset);
		m_breakController.Init(this);
		return true;
	}
	else
	{
		delete m_pMesh;
		m_pMesh = 0;
		TString msg("Mesh '%s' not found", mesh.m_file.GetFilePath(KEEP_EXT));
		m_pInitFailMessage = new char[msg.Length() + 1];
		StrCpy(m_pInitFailMessage, *msg);
		return false;
	}
}




// Does nothing. Despite the name, it is called before the mesh is loaded.
void IMesh::PostLoadMesh() // FUNCTION: SHH 0x1041aae0
{
}

// Fills in the target data and marks the mesh as a breakable target while it can be broken.
void IMesh::GetAsTarget(TGTargetProspect& aProspect, const IObject* pTriggerer, const TGTargeterTransform& aTransform) const // FUNCTION: SHH 0x1041aaf0
{
	IObject::GetAsTarget(aProspect, pTriggerer, aTransform);

	if (m_breakController.Breakable() && m_bAllowBreak)
	{
		aProspect.type |= GTARGETTYPE_BREAKABLE;
	}
}

// Lists the variations of this mesh for the editor and falls back to "Default" if the chosen one is unknown.
void IMesh::SlayEd_Init() // FUNCTION: SHH 0x1041ab50
{
	static_cast<IMeshVariationManager*>(IMeshVariationManager::GetSingleton())->GetVariationNamesForMesh(this, m_dVariationNames);
	if (m_dVariationNames.Length())
	{
		if (m_idsVariationName.IsEmpty() || !m_dVariationNames.Contains(m_idsVariationName))
		{
			m_idsVariationName = TIDStringLiteral("Default");
		}
	}
	else
	{
		m_idsVariationName = TIDStringLiteral("Default");
	}
}
// Preloads the model, its attachment points, its skeleton if it has one and its break data.
void IMesh::PreCache() // FUNCTION: SHH 0x1041ac90
{
	IStandard->base.pIF->pRes->PreCache(mesh.m_file.GetFile(REMOVE_EXT), RESOURCETYPE_MODEL, 0);

	TFileName attachmentXMLFile(mesh.m_file.GetFile(REMOVE_EXT), LOWERCASE);
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists(attachmentXMLFile, RESOURCETYPE_BINARY_GAT))
	{
		IStandard->base.pIF->pRes->PreCache(attachmentXMLFile, RESOURCETYPE_BINARY_GAT, 0);
	}
	else if (IStandard->base.pIF->pRes->QueryResourceExists(attachmentXMLFile, RESOURCETYPE_GAT))
	{
		IStandard->base.pIF->pRes->PreCache(attachmentXMLFile, RESOURCETYPE_GAT, 0);
	}

	if (IStandard->base.pIF->pRes->QueryResourceExists(mesh.m_file.GetFile(REMOVE_EXT), RESOURCETYPE_SKELETON_MODEL))
	{
		IStandard->base.pIF->pRes->PreCache(mesh.m_file.GetFile(REMOVE_EXT), RESOURCETYPE_SKELETON_MODEL, 0);
	}

	m_breakController.PreCache();
}
// Streaming callback: loads the mesh of the instance once its model data has been read.
void IMesh::StreamingCallbackLoad(TResource_Base* pMasterResource, void* pThisInstance, void* pData) // FUNCTION: SHH 0x1041ae80
{
	Mem_PushCategory("Stream_MeshLoad", MEMORYGROUP_PROGRAMMING);
	IMesh* pMesh = (IMesh*)pThisInstance;
	ASSERT(pMesh != NULL);
	ASSERTMSG(pMesh->m_pMesh != NULL, TErrorString("Invalid mesh pointer for \"%s\"", pMesh->m_instanceName.ToCharPtr()));
	ASSERT(pMasterResource != NULL && pMasterResource->m_type == RESOURCETYPE_MODEL);
	IStandard->base.pIF->pRes->BeginStreamGroup(pMasterResource->m_streamGroup);
	pMesh->m_pMesh->Load(pMesh->mesh);
	IStandard->base.pIF->pRes->EndStreamGroup();
	Mem_PopCategory("Stream_MeshLoad");
}



// Streaming callback: shows the streamed-in mesh. Rebuilds its parts, applies its variation and adds it to the
// render list, but keeps a ghosted mesh hidden.
void IMesh::StreamingCallbackActivate(TResource_Base* pMasterResource, void* pThisInstance, void* pData) // FUNCTION: SHH 0x1041b000
{
	Mem_PushCategory("Stream_MeshActivate", MEMORYGROUP_PROGRAMMING);
	IMesh* pMesh = (IMesh*)pThisInstance;
	ASSERT(pMesh != NULL);
	ASSERT(pMasterResource != NULL && pMasterResource->m_type == RESOURCETYPE_MODEL);
	ASSERTMSG(pMesh->m_pMesh != NULL, TErrorString("Invalid mesh pointer for \"%s\"", pMesh->m_instanceName.ToCharPtr()));
	pMesh->m_pMesh->m_pModel.m_pResBase->m_flags |= (Threading_GetCurrentThreadId() == TResourceManager::s_streamingThread) ? 4 : 2;
	if (pMesh->m_IsVisible && pMesh->m_pMesh->m_pModel.IsPtrValid())
	{
		pMesh->SetupMeshes();
		bool bRender = true;
		if (pMesh->Ghosted())
		{
			pMesh->SetVisible(false);
		}
		else
		{
			IInteractiveMesh* pIMesh = rtti_cast<IInteractiveMesh>(pMesh);
			if (pIMesh && StrIStr(pMesh->mesh.m_file.GetFile(REMOVE_EXT), "marker"))
				bRender = false;
			pMesh->SetVisible(true);
		}
		if (bRender && pMesh->m_meshLinks.IsEmpty())
			pMesh->m_pMesh->m_pModel->AddToRenderList(TRndScene::GetDefaultWorldListID(), 0);
		if (pMesh->m_idsVariationName.IsEmpty())
			pMesh->m_idsVariationName = g_idsDefault;
		static_cast<IMeshVariationManager*>(IMeshVariationManager::GetSingleton())->InitMeshVariation(pMesh);
		if (pMesh->managerFlags & ~MANAGERFLAG_UNK8)
		{
			pMesh->UpdateMeshes();
			pMesh->m_pMesh->Update_Base(pMesh->Mtx_GetWorld(), 0.0f, pMesh->Render_GetScale(), pMesh->m_vRndBoundOffset);
		}
	}
	Mem_PopCategory("Stream_MeshActivate");
}































// Streaming callback: takes the mesh out of rendering and drops its model data before the memory is reused.
void IMesh::StreamingCallbackDeactivate(TResource_Base* pMasterResource, void* pThisInstance, void* pData) // FUNCTION: SHH 0x1041b340
{
	Mem_PushCategory("Stream_MeshDeactivate", MEMORYGROUP_PROGRAMMING);
	IMesh* pMesh = (IMesh*)pThisInstance;
	ASSERT(pMesh != NULL);
	ASSERTMSG(pMesh->m_pMesh != NULL, TErrorString("Invalid mesh pointer for \"%s\"", pMesh->m_instanceName.ToCharPtr()));
	ASSERT(pMasterResource != NULL && pMasterResource->m_type == RESOURCETYPE_MODEL);
	pMesh->m_pMesh->HandleStreamingUnload();
	pMesh->DeleteMeshes();
	if (pMesh->m_meshLinks.IsEmpty())
		pMesh->m_pMesh->m_pModel->RemoveFromAllRenderLists();
	pMesh->m_pMesh->m_pModel.InvalidateMemory();
	pMesh->m_pMesh->m_pModel.GetResourceBase()->m_pStreamedData = NULL;
	Mem_PopCategory("Stream_MeshDeactivate");
}






















// Streaming callback: releases the model's streamed instance data.
void IMesh::StreamingCallbackUnload(TResource_Base* pMasterResource, void* pThisInstance, void* pData) // FUNCTION: SHH 0x1041b510
{
	Mem_PushCategory("Stream_MeshUnload", MEMORYGROUP_PROGRAMMING);
	IMesh* pMesh = (IMesh*)pThisInstance;
	ASSERT(pMesh != NULL);
	ASSERTMSG(pMesh->m_pMesh != NULL, TErrorString("Invalid mesh pointer for \"%s\"", pMesh->m_instanceName.ToCharPtr()));
	ASSERT(pMasterResource != NULL && pMasterResource->m_type == RESOURCETYPE_MODEL);
	TResource_Base* pResBase = pMesh->m_pMesh->m_pModel.GetResourceBase();
	static_cast<TRndModel*>(pResBase->m_pData)->ReleaseStreamingInstance();
	Mem_PopCategory("Stream_MeshUnload");
}




struct TGMMesh;
// Asks the streaming system to call this mesh when its model streams in or out, if the model can be streamed.
void IMesh::RegisterStreamingMesh() // FUNCTION: SHH 0x1041b660
{
	TResource<TRndModel> pTemplate;
	TFileName fileName;
	mesh.GetResourceLockName(fileName);
	IStandard->base.pIF->pRes->GetResource(pTemplate, fileName.GetFile(REMOVE_EXT), RESOURCETYPE_MODEL);



	if (pTemplate.CanBeStreamed())
	{
		IStandard->base.pIF->pStreamMgr->RegisterInstanceCallback(pTemplate.m_pResBase, this, 0, StreamingCallbackLoad, StreamingCallbackActivate, StreamingCallbackDeactivate, StreamingCallbackUnload);
	}
}




// Shows or hides the whole model or, when its parts are drawn separately, each part.
void IMesh::SetVisible(bool Enable) // FUNCTION: SHH 0x1041b7c0
{
	if (!m_meshLinks.Length())
	{
		if (m_pMesh && m_pMesh->m_pModel.IsResourceValid())
			m_pMesh->m_pModel->SetVisible(Enable);
	}
	else if (Enable)
	{
		for (int i = 0; i < m_meshLinks.Length(); ++i)
			m_meshLinks[i].m_ref->ClearGhostingStateFlag();
	}
	else
	{
		for (int i = 0; i < m_meshLinks.Length(); ++i)
			m_meshLinks[i].m_ref->SetGhostingStateFlag();
	}
}




// Ghosts the object and hides its mesh.
void IMesh::Ghost() // FUNCTION: SHH 0x1041b920
{
	IObject::Ghost();
	SetVisible(false);
}

// Brings the object back, shows its mesh again and moves it to the current position.
void IMesh::UnGhost() // FUNCTION: SHH 0x1041b940
{
	IObject::UnGhost();
	SetVisible(true);

	if (m_pMesh)
	{
		m_pMesh->Update_Base(Mtx_GetWorld(), TGO::GetElapsedTimeThisFrame(), Render_GetScale(), m_vRndBoundOffset);
	}
}
// Adds mesh file, tick state, physics and material to the debug text. Returns true if the text is to be shown.
bool IMesh::GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin) // FUNCTION: SHH 0x1041b9c0
{
	bool status = IObject::GetDebugWatchInfo(dList, mode, worldOrigin);

	switch (mode)
	{
		case WATCHMODE_UNK0:
			if (!m_pMesh)
			{
				dList.Add(TWatchText("No mesh!", TColor(0xffff0000)));
			}
			else
			{
				dList.Add(TWatchText(TString("Mesh '%s'", mesh.m_file.GetFilePath(KEEP_EXT)), TColor(0xffffffff)));
				dList.Add(TWatchText(TString("[%d rnd sector]", m_sleepData.inSector), TColor(0xffffffff)));
			}
			status = true;
			break;

		case WATCHMODE_UNK13:
		{
			TWatchText aText;
			aText.color.Set(255, 255, 64, 64);



			aText.string.Set("Physics Class = ");
			aText.string += GetCollisionFilterMapName(m_myClass);
			dList.Add(aText);
			aText.string.Set("Test-against Classes = ");
			GetCollisionFilterMapCollisionNames(m_myClass, &aText.string);
			dList.Add(aText);
			status = true;
		}
		break;
	}

	{
		// R36: original builds aText then adds a separate temporary TWatchText instead of aText.
		TWatchText aText;
		aText.color.Set(255, 255, 85, 85);



		aText.string.Set("Tick: %s", (managerFlags & MANAGERFLAG_UNK8) ? "Enabled" : "Disabled");
		dList.Add(TWatchText(TString("Tick: %s", (managerFlags & MANAGERFLAG_UNK8) ? "Enabled" : "Disabled"), TColor(0xffffffff)));
	}

	if (GetPhysics())
	{
		TArray<physics::TRigidBody*>& dRigidBodyList = GetPhysics()->GetRigidBodies();

		bool PrintDefaultPhysClass = true;

		if (!dRigidBodyList.IsEmpty())
		{
			PHYSICS_CLASS ActualPhysClass = (PHYSICS_CLASS)dRigidBodyList[0]->GetActualPhysClass();
			if (ActualPhysClass != m_myClass)
			{
				dList.Add(TWatchText(TString("Physics Class = %s Actual = %s", GetCollisionFilterMapName(m_myClass), GetCollisionFilterMapName(ActualPhysClass)), TColor(0xffff0000)));
				PrintDefaultPhysClass = false;
			}

			if (dRigidBodyList[0]->IsFixed())
			{
				dList.Add(TWatchText(TString("Motion Type = Fixed"), TColor(0xffff0000)));
			}
			else if (dRigidBodyList[0]->IsFixedOrKeyframed())
			{
				dList.Add(TWatchText(TString("Motion Type = Keyframed"), TColor(0xffff0000)));
			}
			else
			{
				dList.Add(TWatchText(TString("Motion Type = Dynamic"), TColor(0xffff0000)));
			}
		}

		if (PrintDefaultPhysClass)
		{
			dList.Add(TWatchText(TString("Physics Class = %s", GetCollisionFilterMapName(m_myClass)), TColor(0xffffffff)));
		}

		dList.Add(TWatchText(TString("Material = %s", m_SurfaceMaterialName.GetBufPtr()), TColor(0xffffffff)));

		if (!dRigidBodyList.IsEmpty())
		{
			if (dRigidBodyList[0]->GetRigidBody()->isActive())
			{
				TWatchText aText;
				aText.color.Set(255, 255, 85, 85);



				aText.string.Set("Collision: Active Shape: %s", hkGetShapeTypeName(dRigidBodyList[0]->GetRigidBody()->getCollidable()->getShape()->getType()));
				dList.Add(aText);
			}
			else
			{
				TWatchText aText;
				aText.color.Set(255, 85, 255, 85);



				aText.string.Set("Collision: Inactive Shape: %s", hkGetShapeTypeName(dRigidBodyList[0]->GetRigidBody()->getCollidable()->getShape()->getType()));
				dList.Add(aText);
			}
		}
	}

	return status;
}
// Splits a rigid mesh with several parts into separately drawn parts that follow the bodies of the same name.
void IMesh::SetupMeshes() // FUNCTION: SHH 0x1041c4d0
{
	if (!m_meshLinks.IsEmpty())
		return;

	if (!m_physicsRep)
		return;

	const TArray<physics::TRigidBody*>& bodies = m_physicsRep->GetRigidBodies();
	if (bodies.IsEmpty())
		return;

	const TRndModel* pModel = m_pMesh->m_pModel.GetPtr();
	int count = pModel->GetNumMeshes();
	if (pModel->IsSkinned() || count <= 1)
		return;

	int validCount = 0;
	for (int i = 0; i < count; ++i)
	{
		const TRndMeshStatic* pMesh = pModel->GetMesh(i);
		if (!StrIStr(pMesh->GetName(), "LOD") && !StrIStr(pMesh->GetName(), "Glow"))
			++validCount;
	}
	if (validCount <= 1)
		return;

	for (int i = 0; i < count; ++i)
	{
		// Original declares and zeroes an unused pointer before checking LOD/Glow.
		physics::TRigidBody* pUnusedBody = 0;
		const TRndMeshStatic* pMesh = pModel->GetMesh(i);
		if (!StrIStr(pMesh->GetName(), "LOD") && !StrIStr(pMesh->GetName(), "Glow"))
		{
			TSubMeshLink link;
			link.m_physicsRep = 0;
			link.m_ref = new TRndMeshRef(pMesh);
			link.m_ref->AddToRenderList(TRndScene::GetDefaultWorldListID(), 0);

			for (int j = 0; j < bodies.Length(); ++j)
			{
				if (StrICmp(bodies[j]->GetName(), pMesh->GetName()) == 0)
				{
					link.m_physicsRep = bodies[j];
					break;
				}
			}
			m_meshLinks.Add(link);
		}
	}
}
// Removes the separately drawn parts.
void IMesh::DeleteMeshes() // FUNCTION: SHH 0x1041c820 // Awaiting comparison of the reverse traversal and render-mesh deletion call.
{
	for (int i = m_meshLinks.Length() - 1; i >= 0; --i)
	{
		TSubMeshLink& link = m_meshLinks[i];
		link.m_ref->MarkForDeletion();
		m_meshLinks.Remove(i);
	}
}
// Moves each separately drawn part to its rigid body or, if it has none, to the object's position.
void IMesh::UpdateMeshes() // FUNCTION: SHH 0x1041c890
{
	for (int i = 0; i < m_meshLinks.Length(); ++i)
	{
		IMesh::TSubMeshLink& link = m_meshLinks[i];

		if (link.m_physicsRep)
		{
			TMatrix4 world;
			link.m_physicsRep->CreateWorldTransform(world);
			link.m_ref->SetWorldTransform(world, TVector::ZERO);
		}
		else
		{
			link.m_ref->SetWorldTransform(Mtx_GetWorld(), TVector::ZERO);
		}
	}
}
// Copies the mesh properties from the given template. An index below 0 restores the defaults.
void IMesh::SetMeshProperties(int index) // FUNCTION: SHH 0x1041c940
{
	m_props = mesh::TPropertiesBase();

	if (index >= 0)
	{
		const mesh::TPropertiesBaseContainer* pContainer = rtti_cast<const mesh::TPropertiesBaseContainer>(m_meshProperties.m_propList[index]);

		if (pContainer)
		{
			m_props = pContainer->m_props;
		}
	}
}
// Returns the number of this mesh file's property template, but always 0, as no template is ever loaded.
int IMesh::FindMeshPropertiesIndex() // FUNCTION: SHH 0x1041ca00
{
	TString meshName(mesh.m_file.GetFilePath(KEEP_EXT));
	for (int i = m_meshProperties.m_propList.Length() - 1; i >= 0; --i)
	{
		if (UsesPropertyType(m_meshProperties.m_propList[i]) && !m_meshProperties.m_propList[i]->m_props.m_path.IsEmpty())
		{
			TString propName(m_meshProperties.m_propList[i]->m_props.m_path);
			propName.Path_GetName();
			if (StrICmp(*meshName, *propName) == 0)
			{
				return i + 1;
			}
		}
	}
	return 0;
}
// Adds nothing to the template settings of the base class.
void IMesh::XML_Serialize(InstanceTemplates::TXMLPropertyTemplate& t) // FUNCTION: SHH 0x1041cba0
{
	IObject::XML_Serialize(t);
}
// Updates the property template in the editor, applies the texture variation and draws the break settings.
void IMesh::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x1041cbc0
{
	if (m_meshPropertyMode == MESHPROP_UseDefault)
	{
		m_meshPropertiesIndex = FindMeshPropertiesIndex();
	}
	if (m_meshPropertiesIndex != unk384)
	{
		SetMeshProperties(m_meshPropertiesIndex - 1);
		unk384 = m_meshPropertiesIndex;
	}

	IEntity::SlayEd_QueryDrawInfo(dList);

	for (int i = 0, count = dList.Length(); i < count; ++i)
	{
		TInstRenderDataMesh* pMesh = rtti_cast<TInstRenderDataMesh>(dList[i]);
		if (pMesh && m_textureVariationIndex)
		{
			pMesh->pTextureSetSuffix = s_pTextureVariationName[m_textureVariationIndex];
		}
	}

	m_breakController.SlayEd_QueryDrawInfo(this, dList);
}

// Always returns true, but leaves the three flip values as they are.
bool IMesh::SlayEd_GetFlipState(bool& bFlipX, bool& bFlipY, bool& bFlipZ) // FUNCTION: SHH 0x1041ccd0
{
	return true;
}




// Does nothing: a mesh does not store a flip state.
void IMesh::SlayEd_SetFlipState(bool bFlipX, bool bFlipY, bool bFlipZ) // FUNCTION: SHH 0x1041cce0
{
}

// Loads the mesh's physics in the editor if there is no mesh yet. Always returns true.
bool IMesh::SlayEd_InitPhysics() // FUNCTION: SHH 0x1041ccf0
{
	if (!m_pMesh)
	{
		m_pMesh = new TGMMesh;
		m_pMesh->SlayEd_Load(mesh);
	}
	return true;
}
// Removes the physics and the mesh in the editor. Returns false when there was no physics to remove.
bool IMesh::SlayEd_DeInitPhysics() // FUNCTION: SHH 0x1041cda0
{
	if (m_physicsRep)
	{
		GetPhysics()->EnableAllCollision(false);
		delete m_physicsRep;
		m_physicsRep = 0;

		if (m_pMesh)
		{
			delete m_pMesh;
			m_pMesh = 0;
		}
		return true;
	}
	return false;
}

#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "StdTimer.h"
#include "StdFile.h"
#include "XMLDataLoader.hpp"









// Draws the debug view of the mesh and, depending on the options, its axes and the size of its bounding box.
// The x, y and z axes are red, green and blue.
void IMesh::Render_Debug(const TDebugDrawOptions& options) // FUNCTION: SHH 0x1041ce80
{
	if (!m_pMesh)
		return;
	else
		m_pMesh->Render_Debug();

	IObject::Render_Debug(options);

	if (options.drawFacing)
	{
		TRnd3DPrim::CoordinateSystem(Mtx_GetWorld(), TVector(5.0f, 5.0f, 5.0f), TVector(0.0f, 0.0f, 0.0f), 1.0f, false, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), TRGBA(1.0f, 0.0f, 1.0f, 0.0f), TRGBA(1.0f, 0.0f, 0.0f, 1.0f), -1);
	}

	if (options.drawBoxes)
	{
		TBoundBox bbLocal;

		m_pMesh->GetLocalBounds(m_pMesh->m_baseMesh, bbLocal);
		TRnd3DPrim::CoordinateSystem(Mtx_GetWorld(), bbLocal.m_vMax, TVectorP(-bbLocal.m_vMin.x, -bbLocal.m_vMin.y, -bbLocal.m_vMin.z), 1.0f, false, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), TRGBA(1.0f, 0.0f, 1.0f, 0.0f), TRGBA(1.0f, 0.0f, 0.0f, 1.0f), -1);
	}






	if (IStandard->base.pIF->pDynamicParams->drawMeshOrigin)
	{
		TTimerManager::PushGroup(__FILE__, __LINE__, TIMERCAT_DEBUG);
		TTimerManager::SetTimer("Debug");
		TMatrix4 m;
		m = Mtx_GetWorld();
		TRnd3DPrim::Line(m, m.rl, m.rl + m.rx * 10.0f, 1.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false, -1);
		TRnd3DPrim::Line(m, m.rl, m.rl + m.ry * 10.0f, 1.0f, TRGBA(1.0f, 0.0f, 1.0f, 0.0f), false, -1);
		TRnd3DPrim::Line(m, m.rl, m.rl + m.rz * 10.0f, 1.0f, TRGBA(1.0f, 0.0f, 0.0f, 1.0f), false, -1);
		TTimerManager::PopGroup(TIMERCAT_DEBUG);
	}
}

// Returns a translucent light blue.
TRGBA IMesh::Render_QueryDebugColor() const // FUNCTION: SHH 0x1041d550
{
	return TRGBA(0.3f, 0.25f, 0.75f, 1.0f);
}
// Returns light grey, the colour of the mesh in wireframe mode.
TRGB IMesh::QueryWireColor() const // FUNCTION: SHH 0x1041d5a0
{
	return TRGB(0.8f, 0.8f, 0.8f);
}
// Updates the fade and moves the model to the object. A camera-facing mesh is turned around its up axis.
void IMesh::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1041d5e0
{
	IObject::Tick(params);

	if (m_pMesh && m_pMesh->m_pModel.IsResourceValid())
	{
		if (PlayingCinematic())
			m_thisFrameAlpha = CinematicsAlpha();
		else
			m_thisFrameAlpha += (Get_FadeOpacity() - m_thisFrameAlpha) * GetAlphaFadeConvergenceFactor();

		if (IStandard->base.pIF->pDynamicParams->conRenderOptions.wire)
		{
			m_pMesh->m_pModel->VisualHint_Tint(1.0f, TRGB(0.0f, 0.0f, 0.0f), QueryWireColor(), false);
		}
		else if (!MathIsEqual(m_thisFrameAlpha, 1.0f, 0.01f))
		{
			m_pMesh->m_pModel->VisualHint_Tint(m_thisFrameAlpha, TRGB(1.0f, 1.0f, 1.0f), TRGB(0.0f, 0.0f, 0.0f), false);
		}
	}

	UpdateMeshes();

	if (m_IsCameraFacing)
	{
		const TMatrix4& camMtx = TGO::GetCamera()->Mtx_GetWorld();
		const TMatrix4& myMtx = Mtx_GetWorld();
		TMatrix4 WorldMatrix;
		WorldMatrix.rl = myMtx.rl;
		WorldMatrix.ry = myMtx.ry;
		WorldMatrix.rz = camMtx.rl - myMtx.rl;
		WorldMatrix.rx = myMtx.ry % WorldMatrix.rz;
		WorldMatrix.rx.Normalize();
		WorldMatrix.rz = WorldMatrix.rx % myMtx.ry;

		if (m_pMesh)
			m_pMesh->Update_Base(WorldMatrix, params.elapsed, Render_GetScale(), m_vRndBoundOffset);
	}
	else
	{
		const TMatrix4& renderPos = GetRenderPosition();
		if (m_pMesh)
			m_pMesh->Update_Base(renderPos, params.elapsed, Render_GetScale(), m_vRndBoundOffset);
	}

	if (m_pMesh)
		m_pMesh->Render_Debug();
}







// Ignores damage below the break threshold, and all damage to a mesh that can't break. For a stronger hit it
// gives back the threshold amount, and the mesh survives if that leaves it above 0 hit points.
void IMesh::Event_TakeDamage(TEventParams_TakeDamage& params) // FUNCTION: SHH 0x1041db50
{
	if (m_bAllowBreak && m_breakController.Breakable() && params.m_pDamage->damage >= m_breakController.GetDamageThreshold())
	{
		params.m_healthAfter->current += m_breakController.GetDamageThreshold();

		if (params.m_healthAfter->current > 0.0f)
		{
			params.m_healthAfter->isDead = false;
			params.m_bDestroyObject = false;
		}
	}
	else
	{
		*params.m_healthAfter = *params.m_healthBefore;
		params.m_bDestroyObject = false;
	}
}

// Gives the mesh a shadow map of its own, and so sharper shadows, for the length of a cutscene, if it is set to
// use high resolution shadows.
void IMesh::Event_CineStart(IStreamedCinematicManager* pCine) // FUNCTION: SHH 0x1041dc50
{
	IObject::Event_CineStart(pCine);
	if (m_UseHiResShadows && m_pMesh && m_pMesh->m_pModel.IsPtrValid())
	{
		m_pMesh->m_pModel->EnableHiResSunLighting();
	}
}









// Puts the mesh back on the shared shadow maps after a cutscene, if it is set to use high resolution shadows.
void IMesh::Event_CineEnd() // FUNCTION: SHH 0x1041dcf0
{
	IObject::Event_CineEnd();
	if (m_UseHiResShadows && m_pMesh && m_pMesh->m_pModel.IsPtrValid())
	{
		m_pMesh->m_pModel->DisableHiResSunLighting();
	}
}








// Starts ticking the mesh, but only if it has cinematics or its parent has the "Transform Cinematics" option
// set.
void IMesh::Event_ActivatedByPhysics() // FUNCTION: SHH 0x1041dd90
{
	if (m_pCinematics || (Hier_GetParent() && Hier_GetParent()->m_bTransformCinematics))
	{
		SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);
	}
}
// Stops ticking the mesh, but only if it or its parent has cinematics, whether they are playing or not.
void IMesh::Event_DeactivatedByPhysics() // FUNCTION: SHH 0x1041de00
{
	if (m_pCinematics || (Hier_GetParent() && Hier_GetParent()->m_pCinematics))
	{
		SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
	}
}
// Passes damage to one of the mesh's chunks on to the break settings, which ignore it once it is broken.
void IMesh::Event_ChunkDamage(ChunkSystem::TChunk* chunk, TEventParams_TakeDamage& params) // FUNCTION: SHH 0x1041de70
{
	if (params.m_pDamage)
		m_breakController.TakeDamage(*params.m_pDamage);
}

// Breaks the mesh, acts on the linked objects, and turns its collision off unless it is set to keep it.
void IMesh::Event_Die(TEventParams_Die& params) // FUNCTION: SHH 0x1041dea0
{
	if (m_bAllowBreak && params.m_pDamage)
	{
		m_breakController.Break(*params.m_pDamage);
	}

	const unsigned int num = m_triggerWhenDestroyed.Length();
	for (unsigned int i = 0; i < num; ++i)
	{
		switch (m_triggerAction)
		{
		case 0:
			m_triggerWhenDestroyed[i]->Trigger();
			break;
		case 1:
			m_triggerWhenDestroyed[i]->UnTrigger();
			break;
		case 2:
			TGO::Object_Destroy(m_triggerWhenDestroyed[i], 0, TGDamage(), false);
			break;
		case 3:
			m_triggerWhenDestroyed[i]->Ghost();
			break;
		case 4:
			m_triggerWhenDestroyed[i]->UnGhost();
			break;
		}
	}

	if (!m_keepCollisionAfterDeath)
	{
		GetPhysics()->EnableAllCollision(false);
	}

	HandleExplosion();
	IObject::Event_Die(params);
}








// Spawns the explosion chosen for the mesh, but has no effect, as no code ever chooses one.
void IMesh::HandleExplosion() // FUNCTION: SHH 0x1041e140
{
	if (m_eExplosion != -1)
	{
		SpawnExplosion(m_eExplosion);
	}
}
// Returns true for alpha events and for the events that every object supports.
bool IMesh::Cine_IsEventTypeSupported(int nType) // FUNCTION: SHH 0x1041e180
{
	return IObject::Cine_IsEventTypeSupported(nType) || nType == 0x3ef;
}
// Spawns the given explosion at this mesh.
void IMesh::SpawnExplosion(unsigned int eExplosion) // FUNCTION: SHH 0x1041e1c0
{
	if (TProjectileManager::GetInstance())
	{
		TProjectileManager::GetInstance()->Spawn(eExplosion, this, TProjectileInfo(0.0f, 0.0f, 0.0f, 0), this, TProjectileInfo(0.0f, 0.0f, 0.0f, 0), 1, 0, 0);
	}
}

// Returns true when the mesh has a break type and breaking is allowed.
bool IMesh::Breakable() // FUNCTION: SHH 0x1041e2f0
{
	return m_breakController.Breakable() && m_bAllowBreak;
}
// Hits a breakable mesh with its own trigger damage. Any other mesh triggers like a normal object.
void IMesh::Trigger() // FUNCTION: SHH 0x1041e340
{
	if (m_breakController.Breakable())
	{
		TGDamage damage = m_breakController.CreateBreakDamage(this, 0);
		TGO::Object_Damage(this, damage);
	}
	else
	{
		IObject::Trigger();
	}
}

// Returns true if the mesh blocks the walk from v1 to v2. Only nearly level ground close to it is tested.
bool IMesh::ModifiesPath(const unsigned char& flags, const TVector& v1, const TVector& v2) // FUNCTION: SHH 0x1041e3a0
{
	TCollision coll;
	if (flags & 2)
		return false;

	const TVector& pos = Mtx_GetPosition();
	if (v1.x > pos.x + 100.0f && v2.x > pos.x + 100.0f)
		return false;
	if (v1.x < pos.x - 100.0f && v2.x < pos.x - 100.0f)
		return false;
	if (v1.y > pos.y + 100.0f && v2.y > pos.y + 100.0f)
		return false;
	if (v1.y < pos.y - 100.0f && v2.y < pos.y - 100.0f)
		return false;
	if (v1.z > pos.z + 100.0f && v2.z > pos.z + 100.0f)
		return false;
	if (v1.z < pos.z - 100.0f && v2.z < pos.z - 100.0f)
		return false;





	ASSERTMSG((v1).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (v1).x, (v1).y, (v1).z, __LINE__, __FILE__));
	ASSERTMSG((v2).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (v2).x, (v2).y, (v2).z, __LINE__, __FILE__));

	TCollision ground1, ground2;
	if (!TGO::TestCollision_LineTrace(ground1, v1 + TVector(0.0f, 6.0f, 0.0f), v1 - TVector(0.0f, 120.0f, 0.0f), 0.0f, 0x6001c, 0, 0))
		return false;
	if (!TGO::TestCollision_LineTrace(ground2, v2 + TVector(0.0f, 6.0f, 0.0f), v2 - TVector(0.0f, 120.0f, 0.0f), 0.0f, 0x6001c, 0, 0))
		return false;

	if (MAbs(ground1.contactPoint.y - ground2.contactPoint.y) > 12.0f)
		return false;

	ground1.contactPoint.y += 12.0f;
	ground2.contactPoint.y += 12.0f;




	ASSERTMSG((ground1.contactPoint).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (ground1.contactPoint).x, (ground1.contactPoint).y, (ground1.contactPoint).z, __LINE__, __FILE__));
	ASSERTMSG((ground2.contactPoint).ValidNumbers(), TErrorString("Invalid Vector: %.2f, %.2f, %.2f - Line %i - %s", (ground2.contactPoint).x, (ground2.contactPoint).y, (ground2.contactPoint).z, __LINE__, __FILE__));

	if (TGO::TestCollision_LineTrace(this, coll, ground1.contactPoint, ground2.contactPoint, 8.0f, -1, false))
		return true;
	coll.Reset();
	if (TGO::TestCollision_LineTrace(this, coll, ground2.contactPoint, ground1.contactPoint, 8.0f, -1, false))
		return true;
	return false;
}

namespace physics
{
namespace helpers
{
float CalculateMeshMass(TGMMesh* pMesh) // FUNCTION: SHH 0x1041ed80
{
	TBoundSphere sphere;
	pMesh->m_pModel->GetLocalBoundSphere(pMesh->m_baseMesh, sphere);
	return (sphere.m_radius * 2.0f / 12.0 * 10.0) * 0.45f;
}
// Returns the centre of the mesh's bounding sphere as a stand-in for its centre of mass.
TVector CalculateCenterOfMass(TGMMesh* pMesh) // FUNCTION: SHH 0x1041ee50
{
	// Original fetches the bounding box into a local and never uses it.
	TBoundBox tempBox;
	pMesh->m_pModel->GetLocalBoundBox(pMesh->m_baseMesh, tempBox);
	TBoundSphere sphere;
	pMesh->m_pModel->GetLocalBoundSphere(pMesh->m_baseMesh, sphere);
	return sphere.GetCenter();
}
}
}


INSTANCE_IMPLEMENT(IMeshVariationManager, IObject) // FUNCTION: SHH 0x1041efb0 // FUNCTION: SHH 0x1041efc0 // FUNCTION: SHH 0x1041efd0 // FUNCTION: SHH 0x1041efe0 // FUNCTION: SHH 0x1041eff0










template void TXMLPropertyTextStreamReader::XML_ElementList<IMeshVariationManager::TXML::TMesh>(TXMLPropertyFormatter&, char const*, TArray<IMeshVariationManager::TXML::TMesh>&, int);
// Starts as a singleton whose variation files are not loaded yet.
IMeshVariationManager::IMeshVariationManager() // FUNCTION: SHH 0x1041f030
{
	m_bInited = false;
	managerFlags |= MANAGERFLAG_SINGLETON;
	managerFlags |= MANAGERFLAG_UNK800;
}

template void TXMLPropertyBinaryStreamReader::XML_ElementList<IMeshVariationManager::TXML::TMesh>(TXMLPropertyFormatter&, char const*, TArray<IMeshVariationManager::TXML::TMesh>&, int);

template void TXMLPropertyTextStreamWriter::XML_ElementList<IMeshVariationManager::TXML::TMesh>(TXMLPropertyFormatter&, char const*, TArray<IMeshVariationManager::TXML::TMesh>&, int);
// Nothing to release beyond the members.
IMeshVariationManager::~IMeshVariationManager() // FUNCTION: SHH 0x1041f0c0
{
}
// Loads the variation files, unless they were already loaded on demand.
bool IMeshVariationManager::Init() // FUNCTION: SHH 0x1041f120
{
	if (!m_bInited && !InitXML())
	{
		return false;
	}
	return IObject::Init();
}
// Preloads the compiled variation file. If it is missing or may be rebuilt, preloads the XML files as well.
void IMeshVariationManager::PreCache() // FUNCTION: SHH 0x1041f160
{
	TFileName finalFile("gameinfo\\FinalMeshVariation.xmb", LOWERCASE);
	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists(finalFile, RESOURCETYPE_BINARY_XML))
	{
		IStandard->base.pIF->pRes->PreCache(finalFile, RESOURCETYPE_BINARY_XML, 0);
		if (!IStandard->base.pIF->pStaticParams->genBinaryXML && !IStandard->base.pIF->pStaticParams->forceGenBinaryXML)
		{
			return;
		}
	}

	IStandard->base.pIF->pRes->PreCache("MeshVariations.xml", RESOURCETYPE_XML, 0);

	TArray<TFileName> dSearch;
	TFileName PathFilename("gameinfo\\MeshVariations\\*.*", LOWERCASE);
	if (IStandard->base.pIF->pRes->_Legacy_QueryResourceLocations(PathFilename, RESOURCETYPE_XML, dSearch))
	{
		for (int i = 0; i < dSearch.Length(); ++i)
		{
			IStandard->base.pIF->pRes->PreCache(dSearch[i], RESOURCETYPE_XML, 0);
		}
	}
}































#include "XMLDataLoader.hpp"
// Loads the compiled variation file, or the XML files if it is missing or to be rebuilt. Always returns true.
bool IMeshVariationManager::InitXML() // FUNCTION: SHH 0x1041f340
{
	m_bInited = true;
	bool bCreate = false;
	TFileName PathFilename("gameinfo\\MeshVariations\\*.*", LOWERCASE);
	TFileName fileName("gameinfo\\MeshVariations.xml", LOWERCASE);
	TFileName finalFile("gameinfo\\FinalMeshVariation.xmb", LOWERCASE);

	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML)
	{
		bCreate = IStandard->base.pIF->pStaticParams->forceGenBinaryXML;
		if (!bCreate && IStandard->base.pIF->pStaticParams->genBinaryXML)
		{
			unsigned int xmbTime = 0;
			const TStdFileHandle* hBin = StdFile::Open(ReadAccess, finalFile.GetFullFilePath(), false);
			if (hBin)
			{
				xmbTime = StdFile::TimeAndDate(hBin);
				StdFile::Close(hBin);
			}

			unsigned int xmlTime = 0;
			const TStdFileHandle* pHandle = StdFile::Open(ReadAccess, fileName.GetFullFilePath(), false);
			if (pHandle)
			{
				xmlTime = StdFile::TimeAndDate(pHandle);
				if (xmlTime > xmbTime)
					bCreate = true;
				StdFile::Close(pHandle);
			}

			if (!bCreate)
			{
				TArray<TFileName> dSearch;
				if (IStandard->base.pIF->pRes->_Legacy_QueryResourceLocations(PathFilename, 0x15, dSearch))
				{
					for (int i = 0; !bCreate && i < dSearch.Length(); ++i)
					{
						const TStdFileHandle* fhSub = StdFile::Open(ReadAccess, dSearch[i].GetFullFilePath(), false);
						if (fhSub)
						{
							xmlTime = StdFile::TimeAndDate(fhSub);
							if (xmlTime > xmbTime)
								bCreate = true;
							StdFile::Close(fhSub);
						}
					}
				}
			}
		}

		if (!bCreate && IStandard->base.pIF->pRes->QueryResourceExists(finalFile, 0x29))
		{
			if (!TXMLDataLoader::XML_Deserialize("MeshList", m_XML, finalFile, true))
				Warning(WARNING_Scripting, TString("CharacterVariationManager: Parse failed for %s file", finalFile));
			return true;
		}
	}

	if (!TXMLDataLoader::XML_Deserialize("MeshList", m_XML, fileName, false))
		Warning(WARNING_Scripting, TString("MeshVariationManager: Parse failed for  %s file", fileName));

	TArray<TFileName> dSearch;
	if (IStandard->base.pIF->pRes->_Legacy_QueryResourceLocations(PathFilename, 0x15, dSearch))
	{
		for (int i = 0; i < dSearch.Length(); ++i)
		{
			if (!TXMLDataLoader::XML_Deserialize("MeshList", m_XML, dSearch[i], false))
				Warning(WARNING_Scripting, TString("MeshVariationManager: Parse failed for %s file", dSearch[i]));
		}
	}

	if (bCreate)
		TXMLDataLoader::XML_SerializeBinary(m_XML, finalFile);

	return true;
}
// Does nothing.
void IMeshVariationManager::SlayEd_SetVariation(IMesh* pIMesh, TInstRenderDataMesh* pMesh, TIDString variationName) // FUNCTION: SHH 0x1041fa50
{
}
// Shows and hides the model's parts as the chosen variation says. Random parts are in fact always hidden.
void IMeshVariationManager::InitMeshVariation(IMesh* pIMesh) // FUNCTION: SHH 0x1041fa70
{
	if (!m_bInited && !InitXML())
		return;

	TIDString name = TIDStringLiteral(pIMesh->mesh.m_file.GetFile(REMOVE_EXT));

	for (unsigned int i = 0, max = m_XML.m_dMesh.Length(); i < max; ++i)
	{
		TXML::TMesh& meshEntry = m_XML.m_dMesh[i];
		if (name == meshEntry.m_idsMeshName)
		{
			for (unsigned int j = 0, vcount = meshEntry.m_dVariation.Length(); j < vcount; ++j)
			{
				TXML::TMesh::TVariation& varEntry = meshEntry.m_dVariation[j];
				if (pIMesh->m_idsVariationName == varEntry.m_idsVariationName)
				{
					for (unsigned int k = 0, offCount = varEntry.m_dPartOff.Length(); k < offCount; ++k)
					{
						unsigned short index;
						if (pIMesh->m_pMesh->m_pModel->GetMesh(varEntry.m_dPartOff[k], index))
						{
							TRndMeshStatic* pPart = 0;
							pPart = pIMesh->m_pMesh->m_pModel->GetMesh(index);
							if (pPart)
								pPart->SetGhostingStateFlag();
						}
					}
					for (unsigned int k = 0, onCount = varEntry.m_dPartOn.Length(); k < onCount; ++k)
					{
						unsigned short index;
						if (pIMesh->m_pMesh->m_pModel->GetMesh(varEntry.m_dPartOn[k], index))
						{
							TRndMeshStatic* pPart = 0;
							pPart = pIMesh->m_pMesh->m_pModel->GetMesh(index);
							if (pPart)
								pPart->ClearGhostingStateFlag();
						}
					}
					for (unsigned int k = 0, randCount = varEntry.m_dRandomPart.Length(); k < randCount; ++k)
					{
						unsigned short index;
						if (pIMesh->m_pMesh->m_pModel->GetMesh(varEntry.m_dRandomPart[k], index))
						{
							TRndMeshStatic* pPart = 0;
							pPart = pIMesh->m_pMesh->m_pModel->GetMesh(index);
							if (pPart)
							{
								if (TGO::RandInt(1))
									pPart->ClearGhostingStateFlag();
								else
									pPart->SetGhostingStateFlag();
							}
						}
					}
					return;
				}
			}
		}
	}
}
// Lists the variation names for this mesh, or only "Default" when the files don't mention the mesh.
void IMeshVariationManager::GetVariationNamesForMesh(IMesh* pIMesh, TArray<TIDString>& dVariationNames) // FUNCTION: SHH 0x1041ff50
{
	if (!m_bInited && !InitXML())
		return;
	if (!pIMesh)
		return;

	TIDString name = TIDStringLiteral(pIMesh->mesh.m_file.GetFile(REMOVE_EXT));
	dVariationNames.Clear();

	for (unsigned int i = 0, max = m_XML.m_dMesh.Length(); i < max; ++i)
	{
		TXML::TMesh& meshEntry = m_XML.m_dMesh[i];
		if (meshEntry.m_idsMeshName == name)
		{
			for (unsigned int j = 0, vcount = meshEntry.m_dVariation.Length(); j < vcount; ++j)
			{
				dVariationNames.Add(meshEntry.m_dVariation[j].m_idsVariationName);
			}
			return;
		}
	}

	dVariationNames.Add(g_idsDefault);
}
// Moves the mesh and its rigid bodies straight to the new transform.
void IMesh::Teleport(const TMatrix4& mWorld) // FUNCTION: SHH 0x10420110
{
	Mtx_SetWorld(mWorld, true);
}



























































// FUNCTION: SHH 0x10420140 static ValidateName

// FUNCTION: SHH 0x104221b0 ?GetTypeInfo@IMesh@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104221e0 ?GetParentTypeInfo@IMesh@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10422210 ?GetTypeName@IMesh@@UAEPBDXZ
// FUNCTION: SHH 0x10422230 ?IsEditorType@IMesh@@UBE_NXZ
// FUNCTION: SHH 0x10422240 ??_GIMesh@@UAEPAXI@Z
// FUNCTION: SHH 0x10429390 ??_G?$TScriptDefTemplate@UIMesh@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10422ee0 ?Add@?$TArray@PAUTGMMesh@@@@QAEHABQAUTGMMesh@@@Z
// FUNCTION: SHH 0x10424990 ?Expand@?$TArray@PAUTGMMesh@@@@AAEXH@Z
// FUNCTION: SHH 0x10424a30 ?MoveToNewBuffer@?$TArray@PAUTGMMesh@@@@AAEXXZ
// FUNCTION: SHH 0x10425a30 ?SetAllocLength@?$TArray@PAUTGMMesh@@@@QAEXH@Z
// FUNCTION: SHH 0x10425be0 ?Allocate@?$TArray@PAUTGMMesh@@@@CAPAPAUTGMMesh@@H@Z
// FUNCTION: SHH 0x10428290 ?Erase@?$TArray@PAUTGMMesh@@@@QAEXPAPAUTGMMesh@@0@Z
// FUNCTION: SHH 0x10429040 ?CreateInstance@?$TScriptDefTemplate@UIMesh@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x104291c0 ?GetTypeInfo@?$TScriptDefTemplate@UIMesh@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104291f0 ?CreateDefaultInstance@?$TScriptDefTemplate@UIMesh@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x104293e0 ??0?$TArray@PAUTPropertiesBaseContainer@mesh@@@@QAE@XZ
// FUNCTION: SHH 0x10429460 ?OnHeapSwitch@?$TArray@PAUTPropertiesBaseContainer@mesh@@@@UAEXXZ
// FUNCTION: SHH 0x104294a0 ?OnHeapReset@?$TArray@PAUTPropertiesBaseContainer@mesh@@@@UAEXXZ
// FUNCTION: SHH 0x104295a0 ??1?$TArray@PAUTPropertiesBaseContainer@mesh@@@@UAE@XZ
// FUNCTION: SHH 0x10429560 ??_G?$TArray@PAUTPropertiesBaseContainer@mesh@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10422a60 ??0?$TArray@UTSubMeshLink@IMesh@@@@QAE@XZ
// FUNCTION: SHH 0x10422ae0 ??1?$TArray@UTSubMeshLink@IMesh@@@@UAE@XZ
// FUNCTION: SHH 0x10422bf0 ?OnHeapSwitch@?$TArray@UTSubMeshLink@IMesh@@@@UAEXXZ
// FUNCTION: SHH 0x10422c30 ?OnHeapReset@?$TArray@UTSubMeshLink@IMesh@@@@UAEXXZ
// FUNCTION: SHH 0x10422d10 ?Add@?$TArray@UTSubMeshLink@IMesh@@@@QAEHABUTSubMeshLink@IMesh@@@Z
// FUNCTION: SHH 0x10422e70 ?Remove@?$TArray@UTSubMeshLink@IMesh@@@@QAE_NH@Z
// FUNCTION: SHH 0x10424620 ?At@?$TArray@UTSubMeshLink@IMesh@@@@QAEAAUTSubMeshLink@IMesh@@H@Z
// FUNCTION: SHH 0x10424710 ?Erase@?$TArray@UTSubMeshLink@IMesh@@@@QAEXPAUTSubMeshLink@IMesh@@0@Z
// FUNCTION: SHH 0x10424810 ?Expand@?$TArray@UTSubMeshLink@IMesh@@@@AAEXH@Z
// FUNCTION: SHH 0x104248b0 ?MoveToNewBuffer@?$TArray@UTSubMeshLink@IMesh@@@@AAEXXZ
// FUNCTION: SHH 0x104257b0 ?SetAllocLength@?$TArray@UTSubMeshLink@IMesh@@@@QAEXH@Z
// FUNCTION: SHH 0x104259e0 ?Allocate@?$TArray@UTSubMeshLink@IMesh@@@@CAPAUTSubMeshLink@IMesh@@H@Z
// FUNCTION: SHH 0x104240a0 ??_E?$TArray@UTSubMeshLink@IMesh@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10422570 ?Reset@TCollision@@QAEXXZ
// FUNCTION: SHH 0x10422680 ?GetTypeInfo@IMeshVariationManager@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x104226b0 ?IsTypeOf@IMeshVariationManager@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10422730 ?GetParentTypeInfo@IMeshVariationManager@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10422760 ?GetTypeName@IMeshVariationManager@@UAEPBDXZ
// FUNCTION: SHH 0x10422780 ?IsEditorType@IMeshVariationManager@@UBE_NXZ
// FUNCTION: SHH 0x10422790 ??_EIMeshVariationManager@@UAEPAXI@Z
// FUNCTION: SHH 0x104227d0 ??0?$TArray@UTMesh@TXML@IMeshVariationManager@@@@QAE@XZ
// FUNCTION: SHH 0x10422850 ??1?$TArray@UTMesh@TXML@IMeshVariationManager@@@@UAE@XZ
// FUNCTION: SHH 0x10422950 ?OnHeapSwitch@?$TArray@UTMesh@TXML@IMeshVariationManager@@@@UAEXXZ
// FUNCTION: SHH 0x10422990 ?OnHeapReset@?$TArray@UTMesh@TXML@IMeshVariationManager@@@@UAEXXZ
// FUNCTION: SHH 0x10423040 ??$rtti_cast@$$CBUTPropertiesBaseContainer@mesh@@@@YAPBUTPropertiesBaseContainer@mesh@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x104240e0 ?At@?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@QAEAAUTVariation@TMesh@TXML@IMeshVariationManager@@H@Z
// FUNCTION: SHH 0x104241d0 ?At@?$TArray@UTMesh@TXML@IMeshVariationManager@@@@QAEAAUTMesh@TXML@IMeshVariationManager@@H@Z
// FUNCTION: SHH 0x104242c0 ??$Destroy@PAUTMesh@TXML@IMeshVariationManager@@@opt@@YAXPAUTMesh@TXML@IMeshVariationManager@@0@Z
// FUNCTION: SHH 0x10424370 ??1?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@UAE@XZ
// FUNCTION: SHH 0x10424470 ?OnHeapSwitch@?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@UAEXXZ
// FUNCTION: SHH 0x104244b0 ?OnHeapReset@?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@UAEXXZ
// FUNCTION: SHH 0x104245c0 ??$Destroy@PAUTVariation@TMesh@TXML@IMeshVariationManager@@@opt@@YAXPAUTVariation@TMesh@TXML@IMeshVariationManager@@0@Z
// FUNCTION: SHH 0x104256d0 ??4?$TArray@UTMesh@TXML@IMeshVariationManager@@@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10426290 ??$XML_ElementList@UTMesh@TXML@IMeshVariationManager@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTMesh@TXML@IMeshVariationManager@@@@H@Z
// FUNCTION: SHH 0x10426690 ?XML_Serialize@TVariation@TMesh@TXML@IMeshVariationManager@@QAEXAAUTXMLPropertyFormatter@@@Z // The declined XML attribute and child-list calls reserve eight more stack bytes than retail.
// FUNCTION: SHH 0x10426720 ??$XML_ElementList@UTVariation@TMesh@TXML@IMeshVariationManager@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@H@Z
// FUNCTION: SHH 0x104268f0 ??$XML_ElementList@UTVariation@TMesh@TXML@IMeshVariationManager@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@H@Z
// FUNCTION: SHH 0x10426a50 ??$XML_ElementList@UTVariation@TMesh@TXML@IMeshVariationManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@H@Z
// FUNCTION: SHH 0x10426c40 ??$XML_ElementList@UTMesh@TXML@IMeshVariationManager@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTMesh@TXML@IMeshVariationManager@@@@H@Z
// FUNCTION: SHH 0x10426dd0 ??$XML_ElementList@UTMesh@TXML@IMeshVariationManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTMesh@TXML@IMeshVariationManager@@@@H@Z
// FUNCTION: SHH 0x10426ff0 ??$XML_ElementList@UTMesh@TXML@IMeshVariationManager@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTMesh@TXML@IMeshVariationManager@@@@H@Z
// FUNCTION: SHH 0x104270c0 ??0TVariation@TMesh@TXML@IMeshVariationManager@@QAE@XZ
// FUNCTION: SHH 0x10427150 ??1TMesh@TXML@IMeshVariationManager@@QAE@XZ
// FUNCTION: SHH 0x104271b0 ??0?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@QAE@XZ
// FUNCTION: SHH 0x10427230 ?SetLength@?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@QAEXHABUTVariation@TMesh@TXML@IMeshVariationManager@@@Z
// FUNCTION: SHH 0x10427370 ?SetLength@?$TArray@UTMesh@TXML@IMeshVariationManager@@@@QAEXHABUTMesh@TXML@IMeshVariationManager@@@Z
// FUNCTION: SHH 0x104274f0 ??0TVariation@TMesh@TXML@IMeshVariationManager@@QAE@ABU0123@@Z
// FUNCTION: SHH 0x104275b0 ??0?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10427680 ?Add@?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@QAEHABUTVariation@TMesh@TXML@IMeshVariationManager@@@Z
// FUNCTION: SHH 0x104278d0 ?Erase@?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@QAEXPAUTVariation@TMesh@TXML@IMeshVariationManager@@0@Z
// FUNCTION: SHH 0x104279c0 ?SetAllocLength@?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@QAEXH@Z
// FUNCTION: SHH 0x10427b30 ?Expand@?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@AAEXH@Z
// FUNCTION: SHH 0x10427bd0 ?Reset@?$TArray@UTMesh@TXML@IMeshVariationManager@@@@QAEXXZ
// FUNCTION: SHH 0x10427c90 ?Add@?$TArray@UTMesh@TXML@IMeshVariationManager@@@@QAEXABU1@@Z
// FUNCTION: SHH 0x10427d20 ?Add@?$TArray@UTMesh@TXML@IMeshVariationManager@@@@QAEHABUTMesh@TXML@IMeshVariationManager@@@Z
// FUNCTION: SHH 0x10427f80 ?Erase@?$TArray@UTMesh@TXML@IMeshVariationManager@@@@QAEXPAUTMesh@TXML@IMeshVariationManager@@0@Z
// FUNCTION: SHH 0x10428080 ?SetAllocLength@?$TArray@UTMesh@TXML@IMeshVariationManager@@@@QAEXH@Z
// FUNCTION: SHH 0x104281f0 ?Expand@?$TArray@UTMesh@TXML@IMeshVariationManager@@@@AAEXH@Z
// FUNCTION: SHH 0x104285e0 ??4TVariation@TMesh@TXML@IMeshVariationManager@@QAEAAU0123@ABU0123@@Z
// FUNCTION: SHH 0x10428650 ??4?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10428760 ?Add@?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@QAEXABU1@@Z
// FUNCTION: SHH 0x104287f0 ?Allocate@?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@CAPAUTVariation@TMesh@TXML@IMeshVariationManager@@H@Z
// FUNCTION: SHH 0x10428840 ?MoveToNewBuffer@?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@AAEXXZ
// FUNCTION: SHH 0x104288c0 ??$UninitializedCopy@PAUTVariation@TMesh@TXML@IMeshVariationManager@@PAU1234@@opt@@YAXPAUTVariation@TMesh@TXML@IMeshVariationManager@@00@Z
// FUNCTION: SHH 0x10428980 ?Allocate@?$TArray@UTMesh@TXML@IMeshVariationManager@@@@CAPAUTMesh@TXML@IMeshVariationManager@@H@Z
// FUNCTION: SHH 0x104289d0 ?MoveToNewBuffer@?$TArray@UTMesh@TXML@IMeshVariationManager@@@@AAEXXZ
// FUNCTION: SHH 0x10428a50 ??$Add@PBUTMesh@TXML@IMeshVariationManager@@@?$TArray@UTMesh@TXML@IMeshVariationManager@@@@QAEXPBUTMesh@TXML@IMeshVariationManager@@0@Z
// FUNCTION: SHH 0x10428a90 ??$UninitializedCopy@PAUTMesh@TXML@IMeshVariationManager@@PAU123@@opt@@YAXPAUTMesh@TXML@IMeshVariationManager@@00@Z
// FUNCTION: SHH 0x10428d60 ?Reset@?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@QAEXXZ
// FUNCTION: SHH 0x10428e20 ??$Add@PBUTVariation@TMesh@TXML@IMeshVariationManager@@@?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@QAEXPBUTVariation@TMesh@TXML@IMeshVariationManager@@0@Z
// FUNCTION: SHH 0x10428e60 ??$MoveOpt@PAUTVariation@TMesh@TXML@IMeshVariationManager@@PAU1234@@detail@opt@@YAXPAUTVariation@TMesh@TXML@IMeshVariationManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10428f20 ??$MoveOpt@PAUTMesh@TXML@IMeshVariationManager@@PAU123@@detail@opt@@YAXPAUTMesh@TXML@IMeshVariationManager@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10429690 ?CreateInstance@?$TScriptDefTemplate@UIMeshVariationManager@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10429810 ?GetTypeInfo@?$TScriptDefTemplate@UIMeshVariationManager@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10429840 ?CreateDefaultInstance@?$TScriptDefTemplate@UIMeshVariationManager@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10424060 ??_G?$TArray@UTMesh@TXML@IMeshVariationManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10424580 ??_E?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10425640 ??1TVariation@TMesh@TXML@IMeshVariationManager@@QAE@XZ
// FUNCTION: SHH 0x10428460 ??$Serialize@UTXML@IMeshVariationManager@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTXML@IMeshVariationManager@@AAUTArchive@@@Z // The generated serializer has different frame slots for the XML dispatch.
// FUNCTION: SHH 0x10423e70 ??$XML_SerializeBinary@UTXML@IMeshVariationManager@@@TXMLDataLoader@@SA_NAAUTXML@IMeshVariationManager@@ABUTFileName@@@Z
// FUNCTION: SHH 0x10424ae0 ??$Res_DeserializeBinary@UTXML@IMeshVariationManager@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
// FUNCTION: SHH 0x10425000 ??$Res_DeserializeText@UTXML@IMeshVariationManager@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
// FUNCTION: SHH 0x10425530 ??$XML_SerializeBinary@UTXML@IMeshVariationManager@@@TXMLPropertyArchiveHandler@@QAE_NAAUTXML@IMeshVariationManager@@AAUTArchive@@@Z
// FUNCTION: SHH 0x10425c30 ??$XML_DeserializeBinary@UTXML@IMeshVariationManager@@@TXMLPropertyArchiveHandler@@QAE_NAAUTXML@IMeshVariationManager@@AAUTArchive@@@Z
// FUNCTION: SHH 0x10425e90 ??$XML_DeserializeText@UTXML@IMeshVariationManager@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTXML@IMeshVariationManager@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
// FUNCTION: SHH 0x10425fc0 ??$Serialize@UTXML@IMeshVariationManager@@@TXMLPropertyFormatter@@AAEXPBDAAUTXML@IMeshVariationManager@@AAUTArchive@@@Z
// FUNCTION: SHH 0x10426120 ??$XML_ElementList@UTMesh@TXML@IMeshVariationManager@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTMesh@TXML@IMeshVariationManager@@@@H@Z
// FUNCTION: SHH 0x10426490 ??$XML_ElementList@UTVariation@TMesh@TXML@IMeshVariationManager@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTVariation@TMesh@TXML@IMeshVariationManager@@@@H@Z
// FUNCTION: SHH 0x10428370 ??$XML_DeserializeText@UTXML@IMeshVariationManager@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTXML@IMeshVariationManager@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
// FUNCTION: SHH 0x10428b80 ??$Deserialize@UTXML@IMeshVariationManager@@@TXMLPropertyFormatter@@AAEXPBDAAUTXML@IMeshVariationManager@@PBUTXMLPropNodeLink@@@Z
// FUNCTION: SHH 0x104230b0 ??$XML_Deserialize@UTXML@IMeshVariationManager@@@TXMLDataLoader@@SA_NPBDAAUTXML@IMeshVariationManager@@ABUTFileName@@_N@Z
// FUNCTION: SHH 0x10424c80 ??$XML_DeserializeDelegate@UTXML@IMeshVariationManager@@@TXMLDataLoader@@SA_NPBDAAUTXML@IMeshVariationManager@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
// FUNCTION: SHH 0x104251c0 ??$XML_SerializeBinaryOnlyIfNeeded@UTXML@IMeshVariationManager@@@TXMLDataLoader@@SAXAAUTXML@IMeshVariationManager@@ABUTFileName@@I@Z
// FUNCTION: SHH 0x104299e0 ??_G?$TScriptDefTemplate@UIMeshVariationManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10422190 ??1TRigidBodyData@physics@@QAE@XZ
// FUNCTION: SHH 0x10422280 ??4TRigidBodyData@physics@@QAEAAU01@ABU01@@Z
// FUNCTION: SHH 0x10422550 ??1TProjectileInfo@@QAE@XZ
