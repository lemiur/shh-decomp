#include "RenderAPI.h"
#include "Scene/RndLight.hpp"
#include "RndShadowMapAgent.h"
#include "Scene/RndScene.h"
#include "../../../Standard/StdMem_Helper.h"
#include "Geometry/rndRenderable.h"
#include "StdDynArray.hpp"
#include "../../../Standard/StdTrivialMemoryPool.h"
#include "../../../StdGlobal/EGInterface.h"
#include "Material/RndMaterial.h"
#include "Geometry/RndImm.h"
#include "RndImm.hpp"
unsigned int TRndProjectorLight::s_shaderConstantKey; // GLOBAL: SHH 0x11e0cc10
static inline TResourceManager* IResourceManager() { return IStandard->base.pIF->pRes; }
static TRndStructPool<TRndProjectorLight> s_clonedProjectorLights; // GLOBAL: SHH 0x11e0cc14
static TRndStructPool<TRndPixelLight> s_clonedPixelLights; // GLOBAL: SHH 0x11e0cc24
static TArray<TRndProjectorLight*> s_clonedProjectorsForDelete; // GLOBAL: SHH 0x11e0cc74
static TArray<TRndPixelLight*> s_clonedPixelForDelete; // GLOBAL: SHH 0x11e0cc94
static TArray<TRndLight*> s_deferredLightList; // GLOBAL: SHH 0x11e0cc54
static TArray<TRndLightAssociation> s_deferredLightAssociationAddList; // GLOBAL: SHH 0x11e0ccb4
static TArray<TRndLightAssociation> s_deferredLightAssociationRemoveList; // GLOBAL: SHH 0x11e0cc34
// path: Slayer\Engine\eGraphics\scene\RndLight.cpp
static const double radiansPerDegree = 0.0174532925199433f;
enum
{
	RND_LIGHT_AFFECTSSTATIC = 1 << 1,
	RND_LIGHT_AFFECTSCHARACTERS = 1 << 2,
	RND_LIGHT_AFFECTSPROPS = 1 << 3,
	RND_LIGHT_AFFECTS_PARTICLES = 1 << 10,
	RND_LIGHT_DEFAULT_AFFECTS = RND_LIGHT_AFFECTSSTATIC | RND_LIGHT_AFFECTSCHARACTERS |
		RND_LIGHT_AFFECTSPROPS | RND_LIGHT_AFFECTS_PARTICLES
};

// Gives the static and dynamic shadow maps back to the resource they came from. Maps nobody else uses are
// deleted if bDeleteTextures is set, otherwise they return to the texture pool.
void TRndShadowMapCache::Free(const bool bDeleteTextures) // FUNCTION: SHH 0x110e8a20
{
	if (m_pResource)
	{
		m_pResource->Free(*this, bDeleteTextures);
		m_pResource = 0;
	}
}

// Allocates the pools for cloned lights and reserves room in the deferred lists, 32 entries each. Projector
// registration is off meanwhile, so the pooled lights are not registered as real ones.
void TRndLight::Init() // FUNCTION: SHH 0x110e8a50
{
	TRndShadowMapAgent::EnableProjectorRegistry(false);

	enum { initialPoolSize = 32 };
	s_clonedProjectorLights.Init(initialPoolSize, RND_STRUCTPOOLFLAG_SKIP_DESTRUCTION);
	s_clonedPixelLights.Init(initialPoolSize, RND_STRUCTPOOLFLAG_SKIP_DESTRUCTION);

	TRndShadowMapAgent::EnableProjectorRegistry(true);

	s_clonedProjectorsForDelete.Reserve(initialPoolSize);
	s_clonedPixelForDelete.Reserve(initialPoolSize);

	s_deferredLightList.Reserve(initialPoolSize);

	s_deferredLightAssociationAddList.Reserve(initialPoolSize);
	s_deferredLightAssociationRemoveList.Reserve(initialPoolSize);



}

// Applies the queued light-to-object links, removals first. A light that has an object gets no second one.
void TRndLight::SychronizeRenderableAssociation() // FUNCTION: SHH 0x110e8b00
{
	for (unsigned int i = 0; i < static_cast<unsigned int>(s_deferredLightAssociationRemoveList.Length()); ++i)
	{
		TRndLightAssociation& association = s_deferredLightAssociationRemoveList[i];
		TRndRenderable* pRenderable = association.m_pRenderable;
		if (pRenderable)
		{
			TRndLight* pLight = association.m_pLight;
			TRndSceneList* pSceneList;
			if (pRenderable->IsStatic())
				pSceneList = pLight->m_pStaticObjectsVisible;
			else
				pSceneList = pLight->m_pDynamicObjectsVisible;
			TRndSceneLink* pLink = pSceneList->m_persistentRenderableList.RemoveLink(pRenderable);
			delete pLink;

			if (!pLight->m_pStaticObjectsVisible->m_persistentRenderableList.GetHead() &&
				!pLight->m_pDynamicObjectsVisible->m_persistentRenderableList.GetHead())
			{
				TRndSceneList* pSceneList = TRndScene::GetSceneList(TRndScene::GetDefaultWorldListID());
				if (pSceneList)
				{
					TRndSceneLink* pLink = pSceneList->m_persistentLightList.RemoveLink(pLight);
					delete pLink;
				}
			}
		}
	}

	for (unsigned int i = 0; i < static_cast<unsigned int>(s_deferredLightAssociationAddList.Length()); ++i)
	{
		TRndLightAssociation& association = s_deferredLightAssociationAddList[i];
		TRndRenderable* pRenderable = association.m_pRenderable;
		if (pRenderable)
		{
			TRndLight* pLight = association.m_pLight;
			pLight->m_flags |= RND_LIGHT_FLAG_EXCLUSIVE;
			bool addLight = pLight->_AddToRenderList(TRndScene::GetDefaultWorldListID(), true);
			if (addLight)
			{
				TRndSceneList* pSceneList;
				if (pRenderable->IsStatic())
					pSceneList = pLight->m_pStaticObjectsVisible;
				else
					pSceneList = pLight->m_pDynamicObjectsVisible;
				pSceneList->AddRenderable(pRenderable, 0);
			}
		}
	}
	s_deferredLightAssociationAddList.Clear();
	s_deferredLightAssociationRemoveList.Clear();
















}
// Deletes the queued lights and returns the queued clones to their pools, but nothing ever queues any.
void TRndLight::DeleteDeferredLights() // FUNCTION: SHH 0x110e8d10
{
	for (unsigned int i = 0; i < static_cast<unsigned int>(s_deferredLightList.Length()); ++i)
	{
		delete s_deferredLightList[i];
	}
	s_deferredLightList.Clear();
	for (unsigned int i = 0; i < static_cast<unsigned int>(s_clonedProjectorsForDelete.Length()); ++i)
	{
		s_clonedProjectorLights.Free(s_clonedProjectorsForDelete[i]);
	}
	for (unsigned int i = 0; i < static_cast<unsigned int>(s_clonedPixelForDelete.Length()); ++i)
	{
		s_clonedPixelLights.Free(s_clonedPixelForDelete[i]);
	}
	s_clonedProjectorsForDelete.Clear();
	s_clonedPixelForDelete.Clear();






}

// Releases the pools of cloned lights, with projector registration off while they are torn down.
void TRndLight::Shutdown() // FUNCTION: SHH 0x110e8e30 // The pool shutdown and array reset calls agree, but the attempted inline expansions reserve a different frame.
{
	TRndShadowMapAgent::EnableProjectorRegistry(false);

	s_clonedProjectorLights.Shutdown();
	s_clonedPixelLights.Shutdown();

	s_clonedProjectorsForDelete.Reset();
	s_clonedPixelForDelete.Reset();

	TRndShadowMapAgent::EnableProjectorRegistry(true);
}




// Adds the light to the scene list for the given group and marks it, and any cube face sub-lights, as movable.
// A persistent light stays in the list from frame to frame; any other is added for one pass. Returns false if
// there is no such scene list, or if a persistent light is already in it.
bool TRndLight::_AddToRenderList(unsigned int groupBitVector, bool bPersistent) // FUNCTION: SHH 0x110e8e80
{
	TRndSceneList* pSceneList = TRndScene::GetSceneList(groupBitVector);
	m_transformability = RND_LIGHT_TRANFORMABILITY_TRANSLATABLE;
	if (m_technique == RND_LIGHT_TECHNIQUE_PROJECTOR)
	{
		TRndProjectorLight* pProjector = static_cast<TRndProjectorLight*>(this);
		for (unsigned int i = 1; i < sizeof(pProjector->m_pSubLight) / sizeof(pProjector->m_pSubLight[0]); ++i)
		{
			if (pProjector->m_pSubLight[i])
			{
				pProjector->m_pSubLight[i]->m_transformability = RND_LIGHT_TRANFORMABILITY_TRANSLATABLE;
			}
		}
	}
	if (pSceneList)
	{
		if (!bPersistent)
		{
			pSceneList->m_lightList.CreateAndAddLink(this, RND_SCENELINK_LIGHT);
		}
		else
		{
			return pSceneList->AddPersistentLight(this);
		}
		return true;
	}
	return false;
}

// Queues this light to light one specific object, and cancels any queued removal of the same pair.
void TRndLight::AddToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110e8f30
{
	ASSERTMSG((m_flags & RND_LIGHT_FLAG_LIMITED_ACCESS)==0, "Can not add a static sector light to a renderable!");
	for (unsigned int i = 0; i < static_cast<unsigned int>(s_deferredLightAssociationRemoveList.Length()); ++i)
	{
		TRndLightAssociation& association = s_deferredLightAssociationRemoveList[i];
		if (association.m_pRenderable == pRenderable && association.m_pLight == this)
		{
			association.m_pRenderable = 0;
			association.m_pLight = 0;
		}
	}
	s_deferredLightAssociationAddList.Add(TRndLightAssociation(pRenderable, this));





}

// Queues the end of this light's link to one object, and cancels any queued addition of the same pair.
void TRndLight::RemoveFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110e9050
{
	for (unsigned int i = 0; i < static_cast<unsigned int>(s_deferredLightAssociationAddList.Length()); ++i)
	{
		TRndLightAssociation& association = s_deferredLightAssociationAddList[i];
		if (association.m_pRenderable == pRenderable && association.m_pLight == this)
		{
			association.m_pRenderable = 0;
			association.m_pLight = 0;
		}
	}
	s_deferredLightAssociationRemoveList.Add(TRndLightAssociation(pRenderable, this));




}

// Starts as an enabled, static, unnamed spot light that affects all geometry, characters and particles.
TRndLight::TRndLight() // FUNCTION: SHH 0x110e90e0
{
	m_affectsSector = RND_LIGHT_AFFECTSSECTOR_AUTOMATIC;
	m_transformability = RND_LIGHT_TRANFORMABILITY_STATIC;
	m_clipTest = 0x0f;
	for (int i = 0; i < 1; ++i)
	{
		m_bEnabled[i] = true;
	}
	m_flags = RND_LIGHT_DEFAULT_AFFECTS;
	m_pSectorCache = 0;
	m_pParentSector = 0;
	m_pDynamicNonMoverCache = 0;
	m_pStaticCache = 0;
	m_pDynamicObjectsVisible = 0;
	m_pStaticObjectsVisible = 0;
	m_type = RND_LIGHT_SPOT;
	m_pName[0] = '\0';
}

// Reads the settings all light types share: name, type, what the light affects, colour and attenuation.
void TRndLight::LoadFromArchive(TArchive& archive) // FUNCTION: SHH 0x110e91e0
{
	archive.Serialize(m_pName, 32);
	m_name = TIDString(m_pName);

	unsigned int lightTypeUlong;
	archive << lightTypeUlong;
	m_type = static_cast<TRndLightType>(lightTypeUlong);

	if (archive.version > 0xb0013)
	{
		unsigned int transformabilityUlong;
		archive << transformabilityUlong;
		m_transformability = static_cast<TRndLightTransformabilityType>(transformabilityUlong);
	}
	else
	{
		bool isStatic;
		archive << isStatic;
		if (isStatic)
			m_transformability = RND_LIGHT_TRANFORMABILITY_STATIC;
		else
			m_transformability = RND_LIGHT_TRANFORMABILITY_TRANSLATABLE;
	}

	if (archive.version > 0xb002a)
	{
		unsigned int affectsSector;
		archive << affectsSector;
		m_affectsSector = static_cast<TRndLightAffectsSectorType>(affectsSector);

		unsigned int numModelIDs;
		archive << numModelIDs;
		for (unsigned int i = 0; i < numModelIDs; ++i)
		{
			unsigned int dummy;
			archive << dummy;
		}
	}

	bool affectsStatic;
	archive << affectsStatic;
	if (affectsStatic)
		m_flags |= RND_LIGHT_FLAG_AFFECTSSTATIC;
	else
		m_flags &= ~RND_LIGHT_FLAG_AFFECTSSTATIC;

	if (archive.version > 0xb0013)
	{
		bool affectsCharacters;
		bool affectsProps;
		archive << affectsCharacters;
		archive << affectsProps;
		if (affectsCharacters)
			m_flags |= RND_LIGHT_FLAG_AFFECTSCHARACTERS;
		else
			m_flags &= ~RND_LIGHT_FLAG_AFFECTSCHARACTERS;
		if (affectsProps)
			m_flags |= RND_LIGHT_FLAG_AFFECTSPROPS;
		else
			m_flags &= ~RND_LIGHT_FLAG_AFFECTSPROPS;
	}
	else
	{
		bool affectsDynamic;
		archive << affectsDynamic;
		if (affectsDynamic)
		{
			m_flags |= RND_LIGHT_FLAG_AFFECTSCHARACTERS;
			m_flags |= RND_LIGHT_FLAG_AFFECTSPROPS;
		}
		else
		{
			m_flags &= ~RND_LIGHT_FLAG_AFFECTSCHARACTERS;
			m_flags &= ~RND_LIGHT_FLAG_AFFECTSPROPS;
		}
	}

	if (archive.version > 0xb001c)
	{
		bool affectsParticles;
		archive << affectsParticles;
		if (affectsParticles)
			m_flags |= RND_LIGHT_FLAG_AFFECTS_PARTICLES;
		else
			m_flags &= ~RND_LIGHT_FLAG_AFFECTS_PARTICLES;
	}

	if (archive.version > 0xb0019)
	{
		bool isLightmapped;
		archive << isLightmapped;
		if (isLightmapped)
			m_flags |= RND_LIGHT_FLAG_LIGHTMAPPED;
		bool isLightmapShadowcaster;
		archive << isLightmapShadowcaster;
	}

	if (archive.version > 0xb001b)
	{
		bool isAffectingSubsurfaceAndRim;
		archive << isAffectingSubsurfaceAndRim;
		if (isAffectingSubsurfaceAndRim)
			m_flags |= RND_LIGHT_FLAG_AFFECTS_SUBSURFACE_AND_RIM;
	}

	TRndColor color;
	archive << color.r;
	archive << color.g;
	archive << color.b;
	color.a = 1.0f;
	for (int i = 0; i < 1; ++i)
		m_color[i] = color;

	unsigned int attenuationTypeUlong;
	archive << attenuationTypeUlong;
	m_attenuationType = static_cast<TRndLightAttenuationType>(attenuationTypeUlong);

	if (archive.version > 0xb0028)
		archive << m_attenuationPower;
	else
		m_attenuationPower = 1.0f;

	if (m_attenuationType == RND_LIGHT_ATTENUATION_LINEAR)
		m_attenuationPower = 1.0f;

	if (archive.version > 0xb0019)
	{
		float indirectStrength;
		archive << indirectStrength;
		unsigned int numJitterSamples;
		archive << numJitterSamples;
		float jitterRadius;
		archive << jitterRadius;
	}
































}


// Sets up a per-vertex light with linear attenuation, a 180 degree cone and a single far clip plane.
void TRndVertexLight::Constructor(TRndLightType ltype) // FUNCTION: SHH 0x110e96a0
{
	m_technique = RND_LIGHT_TECHNIQUE_PERVERTEX;
	m_type = ltype;
	m_usageFlags |= RND_CAMUSAGE_POINTLIGHT;
	m_attenuationType = RND_LIGHT_ATTENUATION_LINEAR;
	m_attenuationPower = 1.0f;
	m_innerAngle = 0.0f;
	m_frustumHull.InitPlanesAndVertices(1, &m_farPlane, 0, 0);
	m_frustumHull.m_planeFlags = 4;
	SetOuter(3.14159265f);
	SetInner(3.14159265f);


}

// Creates a parallel light by default.
TRndVertexLight::TRndVertexLight() // FUNCTION: SHH 0x110e9760
{
	Constructor(RND_LIGHT_PARALLEL);
}

// Creates a light of the given type.
TRndVertexLight::TRndVertexLight(TRndLightType ltype) // FUNCTION: SHH 0x110e97e0
{
	Constructor(ltype);
}

// Reads the light from a level file; the stored cone angles are in degrees and are converted to radians.
void TRndVertexLight::LoadFromArchive(TArchive& archive) // FUNCTION: SHH 0x110e9860
{
	TRndLight::LoadFromArchive(archive);

	float range;
	float outerangle;
	float innerangle;
	TVector position;
	TVector direction;
	archive << range;
	archive << innerangle;
	archive << outerangle;
	archive << position;
	archive << direction;

	SetOuter(outerangle * radiansPerDegree);
	SetInner(innerangle * radiansPerDegree);
	SetRange(range);
	SetPosition(position);
	SetDirection(direction);
	Update();
}
// Rebuilds the view matrix and the bounding sphere, whose radius is the light's range.
void TRndVertexLight::Update() // FUNCTION: SHH 0x110e9980
{
	m_bIsDirty = false;
	Matrix4Inverse(&m_viewMatrix, &m_matrix);
	m_frustumHull.m_bound.m_center = TVectorP(m_matrix.rl);
	m_frustumHull.m_bound.m_radius = GetFarClip();



}
// Frees the light's lists of lit objects. A clone would be queued for release, but none is ever made.
TRndPixelLight::~TRndPixelLight() // FUNCTION: SHH 0x110e9a20
{
	if (GetCloneRef() && !(m_flags & RND_LIGHT_FLAG_CLONE))
	{
		s_clonedPixelForDelete.Add(static_cast<TRndPixelLight*>(GetCloneRef()));
	}
	if (m_objectCache.m_pStaticObjects)
	{
		delete[] m_objectCache.m_pStaticObjects;
		m_objectCache.m_pStaticObjects = 0;
		m_objectCache.m_numStaticObjects = 0;
	}
	delete m_pDynamicObjectsVisible;
	delete m_pStaticObjectsVisible;



}

// Sets up a per-pixel light: linear attenuation, a 180 degree cone and empty lists of lit objects.
void TRndPixelLight::Constructor(TRndLightType ltype) // FUNCTION: SHH 0x110e9bd0
{
	m_technique = RND_LIGHT_TECHNIQUE_PERPIXEL;
	m_type = ltype;
	m_usageFlags |= RND_CAMUSAGE_POINTLIGHT;
	m_attenuationType = RND_LIGHT_ATTENUATION_LINEAR;
	m_attenuationPower = 1.0f;
	m_innerAngle = 0.0f;
	m_frustumHull.InitPlanesAndVertices(6, m_clipPlanes, 0, 0);
	m_frustumHull.m_planeFlags = 4;
	SetOuter(3.14159265f);
	SetInner(3.14159265f);
	m_pDynamicObjectsVisible = pool_new<TRndSceneList>();
	m_pStaticObjectsVisible = pool_new<TRndSceneList>();
	m_shaderLightKey = -1;




}

// Reads the light from a level file; the stored cone angles are in degrees and are converted to radians.
void TRndPixelLight::LoadFromArchive(TArchive& archive) // FUNCTION: SHH 0x110e9cb0
{
	TRndLight::LoadFromArchive(archive);

	float range;
	float outerangle;
	float innerangle;
	TVector position;
	TVector direction;
	archive << range;
	archive << innerangle;
	archive << outerangle;
	archive << position;
	archive << direction;

	SetOuter(outerangle * radiansPerDegree);
	SetInner(innerangle * radiansPerDegree);
	SetRange(range);
	SetPosition(position);
	SetDirection(direction);
	Update();
}
// Creates an omni light by default.
TRndPixelLight::TRndPixelLight() // FUNCTION: SHH 0x110e9dd0
{
	Constructor(RND_LIGHT_OMNI);
}

// Creates a light of the given type.
TRndPixelLight::TRndPixelLight(TRndLightType ltype) // FUNCTION: SHH 0x110e9e70
{
	Constructor(ltype);
}

// Rebuilds the view matrix, bounds and clip planes; omni lights and cones over 90 degrees use a box shape.
void TRndPixelLight::Update() // FUNCTION: SHH 0x110e9f20
{
	m_bIsDirty = false;
	Matrix4Inverse(&m_viewMatrix, &m_matrix);
	m_frustumHull.m_bound.m_center = m_matrix.rl;
	m_frustumHull.m_bound.m_radius = GetRange();
	float range = m_projection.m_far;
	float width = range;
	float nearClip;
	m_usageFlags &= ~RND_CAMERA_2D;
	if (m_type != RND_LIGHT_OMNI)
	{
		float halfOuter = GetOuter() * 0.5;
		nearClip = 0.0f;
		if (halfOuter <= double(3.1415927f * 0.25f))
		{
			width = tanf(halfOuter);
		}
		else if (halfOuter <= double(3.1415927f * 0.5f))
		{
			m_usageFlags |= RND_CAMERA_2D;
		}
		else
		{
			nearClip = -range * tanf(halfOuter - double(3.1415927f * 0.5f));
			m_usageFlags |= RND_CAMERA_2D;
		}
	}
	else
	{
		nearClip = -range;
		m_usageFlags |= RND_CAMERA_2D;
	}
	BuildClipPlanes(m_clipPlanes, width, width, nearClip, range);














}


// Does nothing.
void TRndPixelLight::SyncFromRenderer() // FUNCTION: SHH 0x110ea110
{








}


// Does nothing; pOriginalBase is ignored.
void TRndPixelLight::SyncToRenderer(TRndCameraBase* pOriginalBase) // FUNCTION: SHH 0x110ea120
{















}

// Does nothing.
void TRndPixelLight::SynchronizeForMultiThreading() // FUNCTION: SHH 0x110ea130
{




}

// Returns the light itself; no clone is made.
TRndLight* TRndPixelLight::CloneAndSynchronize() // FUNCTION: SHH 0x110ea140
{
	return this;




















}


// Deletes the light at once, despite the name.
void TRndPixelLight::MarkForDeletion() // FUNCTION: SHH 0x110ea150
{
	delete this;




}

// Precomputes the shader values for the frame: cone falloff scale and offset (no falloff for an omni light),
// range, attenuation, and whether the light affects subsurface and rim shading.
void TRndPixelLight::InitializeShaderConstants() // FUNCTION: SHH 0x110ea190
{
	if (m_type == RND_LIGHT_OMNI)
	{
		m_shaderLightInfo1Constants.x = 0.0f;
		m_shaderLightInfo1Constants.y = 1.0f;
	}
	else
	{
		float innerAngleDp = m_cosInnerAngle;
		float outerAngleDp = m_cosOuterAngle;
		float ooInnerDpMinusOuterDp = 1.0 / (innerAngleDp - outerAngleDp);
		m_shaderLightInfo1Constants.x = ooInnerDpMinusOuterDp;
		m_shaderLightInfo1Constants.y = -outerAngleDp * ooInnerDpMinusOuterDp;
	}

	m_shaderLightInfo1Constants.z = GetRange();
	if (m_attenuationType == RND_LIGHT_ATTENUATION_NONE)
		m_shaderLightInfo1Constants.w = 0.0f;
	else
		m_shaderLightInfo1Constants.w = -1.0 / GetRange();

	if (m_flags & RND_LIGHT_FLAG_AFFECTS_SUBSURFACE_AND_RIM)
		m_shaderLightInfo2Constants.x = 1.0f;
	else
		m_shaderLightInfo2Constants.x = 0.0f;

	m_shaderLightInfo2Constants.y = m_attenuationPower;
	m_shaderLightKey = GetID();














}


// Restarts the counter that numbers projector shader constant blocks. Called at the start of each shadow map
// pass.
void TRndProjectorLight::ClearShaderConstantsList() // FUNCTION: SHH 0x110ea340
{
	s_shaderConstantKey = 0;
}

// Sets up what all projector lights share: a white texture as colour source, both static and dynamic shadow
// casters, a 1024x1024 shadow viewport, no particle lighting and no sub-lights. Slot 0 of the sub-light list is
// the light itself.
void TRndProjectorLight::DefaultConstructor() // FUNCTION: SHH 0x110ea350
{
	m_flags |= RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_STATIC | RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_DYNAMIC;
	m_frustumHull.m_planeFlags |= 2;
	m_technique = RND_LIGHT_TECHNIQUE_PROJECTOR;
	m_colorSourceType = RND_LIGHT_COLORSOURCE_TEXTURE;
	m_pTexture = TRndDisplayManager::m_pWhiteTexture;
	unsigned int i;
	TResource<TRndMaterial> emptyMaterial;
	m_pMaterial = emptyMaterial;
	m_pSubLight[0] = this;
	for (i = 1; i < sizeof(m_pSubLight) / sizeof(m_pSubLight[0]); ++i)
	{
		m_pSubLight[i] = 0;
	}
	m_updateStaticTick = 1;
	m_updateDynamicTick = 1;
	m_visibilityThreshold = VISIBILITY_NOT_INVISIBLE;
	m_biasScale = 1.0f;
	m_atlas.m_shadowViewport.x = 0.0f;
	m_atlas.m_shadowViewport.y = 0.0f;
	m_atlas.m_shadowViewport.width = 1024.0f;
	m_atlas.m_shadowViewport.height = 1024.0f;
	m_pFrustumGeometry = 0;
	m_occlusionQueryId = 0;
	m_registryThread = 0;
	m_depthBias = 1.0f;
	SetDepthRange(0.0f, 1.0f);
	m_pDynamicObjectsVisible = pool_new<TRndSceneList>();
	m_pStaticObjectsVisible = pool_new<TRndSceneList>();
	m_attenuationPower = 1.0f;
	m_flags &= ~RND_LIGHT_AFFECTS_PARTICLES;
	m_pShaderConstants[0] = 0;
	m_pShaderConstants[1] = 0;





}
TRndProjectorLight::TRndProjectorLight(bool bRequiresColorAtlas) : TRndCamera(RND_CAMUSAGE_PROJECTOR) // FUNCTION: SHH 0x110ea520
{
	DefaultConstructor();
	if (bRequiresColorAtlas)
	{
		TRndShadowMapAgent::RegisterProjector(this, true, -1, false);
	}


}

// Creates a movable projector light from code, named "UserDefined", and registers it with the shadow map agent.
// Without bAllowPersonalizeProjector it starts flagged as already personalized.
TRndProjectorLight::TRndProjectorLight(TRndLightType lightType, TRndLightAttenuationType attnType, bool bShadowmapContainsStatic, bool bShadowmapContainsDynamic, bool bAllowPersonalizeProjector) : TRndCamera(RND_CAMUSAGE_PROJECTOR) // FUNCTION: SHH 0x110ea690
{
	DefaultConstructor();
	m_transformability = RND_LIGHT_TRANFORMABILITY_TRANSLATABLE;
	SetAttenuationType(attnType, 1.0f);
	SetLightType(lightType);
	SetShadowmapContainsStatic(bShadowmapContainsStatic);
	SetShadowmapContainsDynamic(bShadowmapContainsDynamic);
	if (!bAllowPersonalizeProjector)
	{
		m_flags |= RND_LIGHT_FLAG_PERSONALIZED;
	}
	StrCpy(m_pName, "UserDefined");
	TRndShadowMapAgent::RegisterProjector(this, false, -1, false);




}

// Unregisters the light and frees its texture, shadow maps, cached sector data, the five extra cube face lights
// and the lists of lit objects. A clone would be queued for release, but none is ever made.
void TRndProjectorLight::DefaultDestructor() // FUNCTION: SHH 0x110ea860
{
	TRndShadowMapAgent::UnregisterProjector(this);
	TRndPortalAgent::CleanLightCache(this);
	if (m_pTexture.IsPtrValid() && m_pTexture != TRndDisplayManager::m_pWhiteTexture)
	{
		if (TResourceManager::s_bUseResourceManager)
		{
			IStandard->base.pIF->Res()->Unlock(m_pTexture.m_pResBase, false, false);
		}
		else
		{
			m_pTexture.Free(false);
		}
		m_pTexture.m_pResBase = 0;
	}
	m_shadowMap.Free(true);
	delete m_pSectorCache;
	m_pSectorCache = 0;
	for (unsigned int i = 1; i < 6; ++i)
	{
		delete m_pSubLight[i];
	}
	delete[] m_objectCache.m_pStaticObjects;
	m_objectCache.m_pStaticObjects = 0;
	m_objectCache.m_numStaticObjects = 0;
	if (GetCloneRef() && !(m_flags & RND_LIGHT_FLAG_CLONE))
	{
		s_clonedProjectorsForDelete.Add(static_cast<TRndProjectorLight*>(GetCloneRef()));
	}
	delete m_pDynamicObjectsVisible;
	delete m_pStaticObjectsVisible;





}

// Reads a projector light from a level file. An omni projector gets five extra spot lights, one for each
// remaining cube face, each with its own texture or material. bSkipTextureLoading keeps the white texture.
void TRndProjectorLight::LoadFromArchive(TArchive& archive, bool bSkipTextureLoading) // FUNCTION: SHH 0x110eaab0
{
	TRndLight::LoadFromArchive(archive);
	float nearPlane;
	float farPlane;
	float aspect;
	float fov;
	TMatrix4 worldMatrix;
	archive << nearPlane;
	archive << farPlane;
	archive << aspect;
	archive << fov;
	worldMatrix.Serialize(archive);
	if (nearPlane < 1.0f)
		nearPlane = 1.0f;
	SetNearClip(nearPlane);
	SetFarClip(farPlane);
	SetFOV(fov);
	SetAspectRatio(aspect);
	SetMatrix(worldMatrix);
	SetLightType(m_type);

	unsigned int colorSourceTypeUlong;
	archive << colorSourceTypeUlong;
	m_colorSourceType = static_cast<TRndLightColorSourceType>(colorSourceTypeUlong);

	bool shadowmapContainsStatic = false;
	bool shadowmapContainsDynamic = false;
	if (archive.version > 0xb0019)
	{
		archive << shadowmapContainsStatic;
		archive << shadowmapContainsDynamic;
	}
	else
	{
		bool isAShadowCaster;
		archive << isAShadowCaster;
		if (isAShadowCaster)
		{
			shadowmapContainsStatic = true;
			shadowmapContainsDynamic = true;
		}
	}
	float shadowmapDepthBias;
	archive << shadowmapDepthBias;
	SetShadowmapContainsStatic(shadowmapContainsStatic);
	SetShadowmapContainsDynamic(shadowmapContainsDynamic);

	TResource<TRndMaterial> pMaterial;
	TResource<TRndTexture> pTexture;
	unsigned int numLights = 1;
	if (m_type == RND_LIGHT_OMNI)
		numLights = 6;

	if (TResourceManager::s_bUseResourceManager)
		IResourceManager()->BeginStreamGroup(-1);

	for (unsigned int i = 0; i < numLights; ++i)
	{
		char assetName[33];
		assetName[32] = '\0';
		pTexture = TRndDisplayManager::m_pWhiteTexture;
		pMaterial = TResource<TRndMaterial>::Null;

		if (m_colorSourceType == RND_LIGHT_COLORSOURCE_MATERIAL)
		{
			if (archive.version < 0xb0022)
				archive.Serialize(assetName, 16);
			else
				archive.Serialize(assetName, 32);
			pMaterial = TRndMaterial::CreateFromAsset(assetName);
		}
		else if (m_colorSourceType == RND_LIGHT_COLORSOURCE_TEXTURE)
		{
			if (archive.version < 0xb0022)
				archive.Serialize(assetName, 16);
			else
				archive.Serialize(assetName, 32);
			if (!bSkipTextureLoading)
				pTexture = TRndTexture::CreateFromAsset(assetName);
		}

		if (i == 0)
		{
			m_pTexture = pTexture;
			m_pMaterial = pMaterial;
		}
		else
		{
			TRndProjectorLight* pSubLight = new TRndProjectorLight(true);
			m_pSubLight[i] = pSubLight;
			pSubLight->SetNearClip(nearPlane);
			pSubLight->SetFarClip(farPlane);
			pSubLight->SetFOV(fov);
			pSubLight->SetAspectRatio(aspect);
			pSubLight->SetMatrix(worldMatrix);
			pSubLight->SetLightType(RND_LIGHT_SPOT);
			pSubLight->SetClearFunction(0x11, TColor(0xff, 0xff, 0xff, 0xff), 1.0f, 0);
			pSubLight->m_flags = m_flags;
			pSubLight->SetAttenuationType(m_attenuationType, m_attenuationPower);
			pSubLight->m_colorSourceType = m_colorSourceType;
			pSubLight->m_pTexture = pTexture;
			pSubLight->m_pMaterial = pMaterial;
			for (int j = 0; j < 1; ++j)
				pSubLight->m_color[j] = m_color[j];
		}
	}

	if (TResourceManager::s_bUseResourceManager)
		IResourceManager()->EndStreamGroup();

	// Original bug: ORs 0x2000000 (RND_LIGHT_FLAG_LIMIT_ACCESS) into 8-bit m_usageFlags.
	m_usageFlags |= 0x2000000;
	SetClearFunction(0x11, TColor(0xff, 0xff, 0xff, 0xff), 1.0f, 0);
	if (m_flags & 0x2000000)
	{
		m_usageFlags |= RND_CAMUSAGE_LIMITED_ACCESS;
		m_flags |= RND_LIGHT_FLAG_LIMITED_ACCESS;
	}



















}

// Changes the projected texture. If it is a new one, the atlas that holds all projector textures must be
// rebuilt.
void TRndProjectorLight::_SetTexture(TResource<TRndTexture>& pTexture) // FUNCTION: SHH 0x110eb1a0
{
	if (m_pTexture != pTexture)
	{
		m_pTexture = pTexture;
		TRndShadowMapAgent::InvalidateProjectorTextureAtlas(this);
	}
}



// Forces the atlas of projector textures to be rebuilt, for example after a texture or material was reloaded.
void TRndProjectorLight::ResetProjectors() // FUNCTION: SHH 0x110eb1f0
{
	TRndShadowMapAgent::InvalidateProjectorTextureAtlas(0);
}


// Does nothing.
void TRndProjectorLight::SyncFromRenderer() // FUNCTION: SHH 0x110eb200
{














}


// Does nothing; pOriginalBase is ignored.
void TRndProjectorLight::SyncToRenderer(TRndCameraBase* pOriginalBase) // FUNCTION: SHH 0x110eb210
{









































}

// Does nothing.
void TRndProjectorLight::SynchronizeForMultiThreading() // FUNCTION: SHH 0x110eb220
{




}

// Returns the light itself; no clone is made.
TRndLight* TRndProjectorLight::CloneAndSynchronize() // FUNCTION: SHH 0x110eb230
{
	return this;




















}













































































































































// Fills one block of shader constants with the light's colour, position, direction, attenuation and shadow
// atlas mapping. bIsStatic selects the version for static geometry, where a lightmapped light only subtracts
// its shadow. bRefresh keeps the sort key of a block that is already in use.
void TRndProjectorLight::SetShaderConstants(TRndProjectorLightShaderConstants* pShaderConstants, unsigned int bIsStatic, bool bRefresh) // FUNCTION: SHH 0x110eb240
{
	TRndTexture* pShadowMap;
	pShadowMap = m_shadowMap.GetRenderTarget(RND_SHADOWMAP_STATIC);
	const float rprojWidth = 1.0f / pShadowMap->Width();
	const float rprojHeight = 1.0f / pShadowMap->Height();
	unsigned int isSubtractive = (m_flags & 0x8000000);
	if ((m_flags & RND_LIGHT_FLAG_LIGHTMAPPED) && bIsStatic)
	{
		isSubtractive = 0x8000000;
	}

	if ((m_flags & RND_LIGHT_FLAG_SUNLIGHT_ATLASTECH) == 0)
	{
		const TRectangle& shadowViewportTexelSpace = m_atlas.m_shadowViewportTexelCorrected;
		if (!isSubtractive)
		{
			pShaderConstants->m_pShaderAtlasMappingConstants = &m_atlas.m_shadowMapToColorMapFactors.x;
		}
		else
		{
			pShaderConstants->m_pShaderAtlasMappingConstants = &m_atlas.m_shadowMapToWhiteColorMapFactors.x;
		}

		if (isSubtractive || m_attenuationType == RND_LIGHT_ATTENUATION_NONE)
		{
			pShaderConstants->m_shaderAttenuationConstants.x = 0.0f;
			pShaderConstants->m_shaderAttenuationConstants.y = 0.0f;
			pShaderConstants->m_shaderAttenuationConstants.z = 0.0f;
			pShaderConstants->m_shaderAttenuationConstants.w = 1.0f;
		}
		else
		{
			float depthNear;
			float depthFar;
			GetNearFarClip(depthNear, depthFar);
			float attnScale = -1.0f / (depthFar - depthNear);
			const TMatrix4& viewMtx = GetViewMatrix();

			pShaderConstants->m_shaderAttenuationConstants.x = viewMtx.rx.z * attnScale;
			pShaderConstants->m_shaderAttenuationConstants.y = viewMtx.ry.z * attnScale;
			pShaderConstants->m_shaderAttenuationConstants.z = viewMtx.rz.z * attnScale;
			pShaderConstants->m_shaderAttenuationConstants.w = (viewMtx.rl.z - depthFar) * attnScale;
		}

		pShaderConstants->m_shaderShadowAtlasConstants.x = shadowViewportTexelSpace.x * rprojWidth;
		pShaderConstants->m_shaderShadowAtlasConstants.y = shadowViewportTexelSpace.y * rprojHeight;
		pShaderConstants->m_shaderShadowAtlasConstants.z = (shadowViewportTexelSpace.x + shadowViewportTexelSpace.width) * rprojWidth;
		pShaderConstants->m_shaderShadowAtlasConstants.w = (shadowViewportTexelSpace.y + shadowViewportTexelSpace.height) * rprojHeight;
	}

	const TVector& pos = m_matrix.rl;
	const TVector& dir = m_matrix.rz;
	const TRndColor& col = m_color[0];

	pShaderConstants->m_shaderColPlusBorderScaleConstants = TVector4(col.r, col.g, col.b, 0.0f);
	pShaderConstants->m_shaderPosPlusDPMinConstants = TVector4(pos.x, pos.y, pos.z, 0.0f);
	pShaderConstants->m_shaderDirPlusIsSunlightConstants = TVector4(dir.x, dir.y, dir.z, 0.0f);

	unsigned int key = 0x800;
	if (m_flags & (0x20000 | RND_LIGHT_FLAG_FADE_TO_FAKE_SUNLIGHT))
	{
		key = 0;
		if (bIsStatic)
		{
			pShaderConstants->m_shaderDirPlusIsSunlightConstants.w = 1.0f;
		}
	}
	if (!bRefresh)
	{
		pShaderConstants->m_key = key;
	}

	if (m_type == RND_LIGHT_SPOT)
	{
		pShaderConstants->m_shaderLightInfo1Constants.x = 1.0f;
	}
	else
	{
		pShaderConstants->m_shaderLightInfo1Constants.x = 0.0f;
	}

	if (isSubtractive)
	{
		pShaderConstants->m_shaderLightInfo1Constants.y = 0.0f;
		pShaderConstants->m_shaderLightInfo1Constants.z = 1.0f;
		pShaderConstants->m_shaderPosPlusDPMinConstants.w = 1.0f;
		pShaderConstants->m_shaderColPlusBorderScaleConstants.x = 1.0f;
		pShaderConstants->m_shaderColPlusBorderScaleConstants.y = 1.0f;
		pShaderConstants->m_shaderColPlusBorderScaleConstants.z = 1.0f;
	}
	else
	{
		pShaderConstants->m_shaderLightInfo1Constants.y = 1.0f;
		pShaderConstants->m_shaderLightInfo1Constants.z = 0.0f;
	}

	if (m_flags & RND_LIGHT_FLAG_ACTIVELYSHADOWCASTING)
	{
		pShaderConstants->m_shaderLightInfo1Constants.w = 0.0f;
	}
	else
	{
		pShaderConstants->m_shaderLightInfo1Constants.w = 1.0f;
	}

	if (m_flags & RND_LIGHT_FLAG_AFFECTS_SUBSURFACE_AND_RIM)
	{
		pShaderConstants->m_shaderLightInfo2Constants.x = 1.0f;
	}
	else
	{
		pShaderConstants->m_shaderLightInfo2Constants.x = 0.0f;
	}

	pShaderConstants->m_shaderLightInfo2Constants.y = m_attenuationPower;
	pShaderConstants->m_shaderLightInfo2Constants.z = rprojWidth;
	pShaderConstants->m_shaderLightInfo2Constants.w = rprojHeight;

	pShaderConstants->m_shaderFilterConstants = TVector4(1.0f / pShadowMap->Width(), 1.0f / pShadowMap->Height(), pShadowMap->Width(), pShadowMap->Height());

	pShaderConstants->m_shaderLightShadowAttenuationFactors.x = Is2D() ? m_shaderTextureProjMatrix.rz.z : -m_shaderTextureProjMatrix.rz.z;
	pShaderConstants->m_shaderLightShadowAttenuationFactors.y = Is2D() ? -m_shaderTextureProjMatrix.rl.z : m_shaderTextureProjMatrix.rl.z;
	pShaderConstants->m_shaderLightShadowAttenuationFactors.z = !Is2D();
	pShaderConstants->m_shaderLightShadowAttenuationFactors.w = !!Is2D();

	pShaderConstants->m_pLight = this;
}

// Allocates and fills this frame's constant blocks: slot 0 for dynamic objects, slot 1 for static geometry.
void TRndProjectorLight::InitializeShaderConstants() // FUNCTION: SHH 0x110ebbb0
{
	for (unsigned int i = 0; i < sizeof(m_pShaderConstants) / sizeof(m_pShaderConstants[0]); ++i)
	{
		TRndProjectorLightShaderConstants* pShaderConstants =
			static_cast<TRndProjectorLightShaderConstants*>(TRndStackPool::Alloc(sizeof(TRndProjectorLightShaderConstants), RND_MEM_ALIGN_16));
		if (pShaderConstants)
		{
			SetShaderConstants(pShaderConstants, i, false);
			pShaderConstants->m_key |= s_shaderConstantKey++;
			pShaderConstants->m_pNext = 0;
		}
		m_pShaderConstants[i] = pShaderConstants;
	}


}

// Recomputes all of the light's constant blocks after a change in mid-frame, such as turning its shadows off.
// Sort keys stay, but the sun strength in every block goes back to 0.
void TRndProjectorLight::RefreshShaderConstants() // FUNCTION: SHH 0x110ebc50
{
	for (unsigned int i = 0; i < sizeof(m_pShaderConstants) / sizeof(m_pShaderConstants[0]); ++i)
	{
		TRndProjectorLightShaderConstants* pShaderConstants = m_pShaderConstants[i];
		while (pShaderConstants)
		{
			SetShaderConstants(pShaderConstants, i, true);
			pShaderConstants = pShaderConstants->m_pNext;
		}
	}



}

// Returns the shader constants for static geometry, or those for dynamic objects at the given sun strength. A
// new sun strength gets its own copy, which is kept in a list for later calls.
TRndProjectorLightShaderConstants* TRndProjectorLight::GetShaderConstants(bool bIsStatic, float sunStrength) // FUNCTION: SHH 0x110ebcb0
{
	if (bIsStatic)
	{
		return m_pShaderConstants[1];
	}

	TRndProjectorLightShaderConstants* pShaderConstants = m_pShaderConstants[0];
	TRndProjectorLightShaderConstants** ppShaderConstants = &m_pShaderConstants[0];
	while (pShaderConstants)
	{
		if (pShaderConstants->m_shaderColPlusBorderScaleConstants.w == sunStrength)
		{
			return pShaderConstants;
		}
		ppShaderConstants = &pShaderConstants->m_pNext;
		pShaderConstants = pShaderConstants->m_pNext;
	}
	pShaderConstants = static_cast<TRndProjectorLightShaderConstants*>(TRndStackPool::Alloc(sizeof(TRndProjectorLightShaderConstants), RND_MEM_ALIGN_16));
	*pShaderConstants = *m_pShaderConstants[0];
	pShaderConstants->m_key |= s_shaderConstantKey++;
	pShaderConstants->m_pNext = 0;
	*ppShaderConstants = pShaderConstants;
	pShaderConstants->m_shaderColPlusBorderScaleConstants.w = sunStrength;
	return pShaderConstants;







}


// Unregisters the light from the shadow map agent and deletes it at once, despite the name.
void TRndProjectorLight::MarkForDeletion() // FUNCTION: SHH 0x110ebda0
{
	TRndShadowMapAgent::UnregisterProjector(this);
	delete this;





}

// Returns true if the light's frustum and the eye camera's view overlap. With a stream given, it also writes
// the visible parts of the frustum faces to it as white triangles.
bool TRndProjectorLight::GenerateVisibleFrustumGeometry(TRndConvexHull& cameraHull, TRndCamera* pEyeCamera, TRndImmStreamAPI* pVtxStream) // FUNCTION: SHH 0x110ebdf0
{
	bool bLightIsVisible = false;

	unsigned char vtxIndices[24];
	vtxIndices[0] = 3; vtxIndices[1] = 2; vtxIndices[2] = 1; vtxIndices[3] = 0;
	vtxIndices[4] = 0; vtxIndices[5] = 1; vtxIndices[6] = 5; vtxIndices[7] = 4;
	vtxIndices[8] = 4; vtxIndices[9] = 5; vtxIndices[10] = 6; vtxIndices[11] = 7;
	vtxIndices[12] = 7; vtxIndices[13] = 6; vtxIndices[14] = 2; vtxIndices[15] = 3;
	vtxIndices[16] = 2; vtxIndices[17] = 6; vtxIndices[18] = 5; vtxIndices[19] = 1;
	vtxIndices[20] = 3; vtxIndices[21] = 0; vtxIndices[22] = 4; vtxIndices[23] = 7;

	TVector* pInPoints = static_cast<TVector*>(TRndStackPool::Push(4 * sizeof(TVector), RND_MEM_ALIGN_16));
	TVector* pOutPoints = static_cast<TVector*>(TRndStackPool::Push(12 * sizeof(TVector), RND_MEM_ALIGN_16));

	TVector* pEyeBox = pEyeCamera->GetFrustumBox();
	for (unsigned int vtx = 0; vtx < 4; ++vtx)
	{
		pInPoints[vtx] = pEyeBox[vtxIndices[vtx]];
	}

	int numOutPoints = GetFrustumHull(false).TestCoplanarPolygonAndClip(pInPoints, 4, pOutPoints, 0, -1);
	if (numOutPoints)
	{
		bLightIsVisible = true;
		if (!pVtxStream)
		{
			return true;
		}
	}
	if (pVtxStream)
	{
		TRGBA color(1.0f, 1.0f, 1.0f, 1.0f);
		for (int i = 1; i < numOutPoints - 1; ++i)
		{
			pVtxStream->SetPosition(pOutPoints[0]);
			pVtxStream->SetColor(color);
			pVtxStream->Next();

			pVtxStream->SetPosition(pOutPoints[i]);
			pVtxStream->SetColor(color);
			pVtxStream->Next();

			pVtxStream->SetPosition(pOutPoints[i + 1]);
			pVtxStream->SetColor(color);
			pVtxStream->Next();
		}
	}

	for (unsigned int face = 0; face < 6; ++face)
	{
		TVector* pLightBox = GetFrustumBox();
		unsigned int startIndex = face * 4;
		for (unsigned int vtx = 0; vtx < 4; ++vtx)
		{
			pInPoints[vtx] = pLightBox[vtxIndices[startIndex + vtx]];
		}

		int numOutPoints = cameraHull.TestCoplanarPolygonAndClip(pInPoints, 4, pOutPoints, 0, -1);
		if (numOutPoints)
		{
			bLightIsVisible = true;
		}
		if (pVtxStream)
		{
			TRGBA color(1.0f, 1.0f, 1.0f, 1.0f);
			for (int i = 1; i < numOutPoints - 1; ++i)
			{
				pVtxStream->SetPosition(pOutPoints[0]);
				pVtxStream->SetColor(color);
				pVtxStream->Next();

				pVtxStream->SetPosition(pOutPoints[i]);
				pVtxStream->SetColor(color);
				pVtxStream->Next();

				pVtxStream->SetPosition(pOutPoints[i + 1]);
				pVtxStream->SetColor(color);
				pVtxStream->Next();
			}
		}
	}

	TRndStackPool::Pop();
	TRndStackPool::Pop();
	return bLightIsVisible;
}

// FUNCTION: SHH 0x110ee060 ??3TRndElement@?$TRndStructPool@UTRndProjectorLight@@@@SAXPAXPAU01@@Z

// FUNCTION: SHH 0x110ee070 ??3TRndElement@?$TRndStructPool@UTRndPixelLight@@@@SAXPAXPAU01@@Z


// Compiler-generated in this object:
// FUNCTION: SHH 0x110ed2a0 ??_GTRndVertexLight@@UAEPAXI@Z
// FUNCTION: SHH 0x110ed520 ??_GTRndPixelLight@@UAEPAXI@Z
// FUNCTION: SHH 0x110ed560 ??_ETRndLightObjectCacheElement@@QAEPAXI@Z
// FUNCTION: SHH 0x110ed5f0 ??1TRndLightObjectCacheElement@@QAE@XZ
// FUNCTION: SHH 0x110ef870 ??_ETRndPixelLight@@WLA@AEPAXI@Z
// FUNCTION: SHH 0x110ef880 ??_ETRndVertexLight@@WLA@AEPAXI@Z
// FUNCTION: SHH 0x110efa10 ??_G?$TArray@PAUTRndProjectorLight@@@@UAEPAXI@Z
// FUNCTION: SHH 0x110efcc0 ??_G?$TArray@PAUTRndPixelLight@@@@UAEPAXI@Z
// FUNCTION: SHH 0x110eff90 ??_E?$TArray@UTRndLightAssociation@@@@UAEPAXI@Z











// FUNCTION: SHH 0x110ed610 ??0TRndAtlas@@QAE@XZ
// FUNCTION: SHH 0x110ed740 ?Free@?$TRndStructPool@UTRndProjectorLight@@@@QAEXPAUTRndProjectorLight@@@Z
// FUNCTION: SHH 0x110ed920 ?Init@?$TRndStructPool@UTRndProjectorLight@@@@QAEXII@Z
// FUNCTION: SHH 0x110edaf0 ?Shutdown@?$TRndStructPool@UTRndProjectorLight@@@@QAEXXZ
// FUNCTION: SHH 0x110edbd0 ?Free@?$TRndStructPool@UTRndPixelLight@@@@QAEXPAUTRndPixelLight@@@Z
// FUNCTION: SHH 0x110eddb0 ?Init@?$TRndStructPool@UTRndPixelLight@@@@QAEXII@Z
// FUNCTION: SHH 0x110edf80 ?Shutdown@?$TRndStructPool@UTRndPixelLight@@@@QAEXXZ
// FUNCTION: SHH 0x110ee080 ?Clear@?$TArray@PAUTRndProjectorLight@@@@QAEXXZ
// FUNCTION: SHH 0x110ee100 ?Reset@?$TArray@PAUTRndProjectorLight@@@@QAEXXZ
// FUNCTION: SHH 0x110ee1b0 ?Add@?$TArray@PAUTRndProjectorLight@@@@QAEHABQAUTRndProjectorLight@@@Z
// FUNCTION: SHH 0x110ee310 ?Clear@?$TArray@PAUTRndPixelLight@@@@QAEXXZ
// FUNCTION: SHH 0x110ee390 ?Reset@?$TArray@PAUTRndPixelLight@@@@QAEXXZ
// FUNCTION: SHH 0x110ee440 ?Add@?$TArray@PAUTRndPixelLight@@@@QAEHABQAUTRndPixelLight@@@Z
// FUNCTION: SHH 0x110ee5a0 ?Clear@?$TArray@UTRndLightAssociation@@@@QAEXXZ
// FUNCTION: SHH 0x110ee640 ?Add@?$TArray@UTRndLightAssociation@@@@QAEHABUTRndLightAssociation@@@Z
// FUNCTION: SHH 0x110ee7a0 ??$pool_new@UTRndSceneList@@@@YAPAUTRndSceneList@@XZ
// FUNCTION: SHH 0x110ee840 ?At@?$TArray@PAUTRndProjectorLight@@@@QAEAAPAUTRndProjectorLight@@H@Z
// FUNCTION: SHH 0x110ee930 ?SetAllocLength@?$TArray@PAUTRndProjectorLight@@@@QAEXH@Z
// FUNCTION: SHH 0x110eeae0 ?Expand@?$TArray@PAUTRndProjectorLight@@@@AAEXH@Z
// FUNCTION: SHH 0x110eeb80 ?MoveToNewBuffer@?$TArray@PAUTRndProjectorLight@@@@AAEXXZ
// FUNCTION: SHH 0x110eec30 ?At@?$TArray@PAUTRndPixelLight@@@@QAEAAPAUTRndPixelLight@@H@Z
// FUNCTION: SHH 0x110eed20 ?SetAllocLength@?$TArray@PAUTRndPixelLight@@@@QAEXH@Z
// FUNCTION: SHH 0x110eeed0 ?Expand@?$TArray@PAUTRndPixelLight@@@@AAEXH@Z
// FUNCTION: SHH 0x110eef70 ?MoveToNewBuffer@?$TArray@PAUTRndPixelLight@@@@AAEXXZ
// FUNCTION: SHH 0x110ef020 ?At@?$TArray@UTRndLightAssociation@@@@QAEAAUTRndLightAssociation@@H@Z
// FUNCTION: SHH 0x110ef110 ?SetAllocLength@?$TArray@UTRndLightAssociation@@@@QAEXH@Z
// FUNCTION: SHH 0x110ef340 ?Expand@?$TArray@UTRndLightAssociation@@@@AAEXH@Z
// FUNCTION: SHH 0x110ef3e0 ?MoveToNewBuffer@?$TArray@UTRndLightAssociation@@@@AAEXXZ
// FUNCTION: SHH 0x110ef4c0 ?Erase@?$TArray@PAUTRndProjectorLight@@@@QAEXPAPAUTRndProjectorLight@@0@Z
// FUNCTION: SHH 0x110ef5a0 ?Allocate@?$TArray@PAUTRndProjectorLight@@@@CAPAPAUTRndProjectorLight@@H@Z
// FUNCTION: SHH 0x110ef5f0 ?Erase@?$TArray@PAUTRndPixelLight@@@@QAEXPAPAUTRndPixelLight@@0@Z
// FUNCTION: SHH 0x110ef6d0 ?Allocate@?$TArray@PAUTRndPixelLight@@@@CAPAPAUTRndPixelLight@@H@Z
// FUNCTION: SHH 0x110ef720 ?Erase@?$TArray@UTRndLightAssociation@@@@QAEXPAUTRndLightAssociation@@0@Z
// FUNCTION: SHH 0x110ef820 ?Allocate@?$TArray@UTRndLightAssociation@@@@CAPAUTRndLightAssociation@@H@Z
// FUNCTION: SHH 0x110ef890 ??0?$TArray@PAUTRndProjectorLight@@@@QAE@XZ
// FUNCTION: SHH 0x110ef910 ?OnHeapSwitch@?$TArray@PAUTRndProjectorLight@@@@UAEXXZ
// FUNCTION: SHH 0x110ef950 ?OnHeapReset@?$TArray@PAUTRndProjectorLight@@@@UAEXXZ
// FUNCTION: SHH 0x110efa50 ??1?$TArray@PAUTRndProjectorLight@@@@UAE@XZ
// FUNCTION: SHH 0x110efb40 ??0?$TArray@PAUTRndPixelLight@@@@QAE@XZ
// FUNCTION: SHH 0x110efbc0 ?OnHeapSwitch@?$TArray@PAUTRndPixelLight@@@@UAEXXZ
// FUNCTION: SHH 0x110efc00 ?OnHeapReset@?$TArray@PAUTRndPixelLight@@@@UAEXXZ
// FUNCTION: SHH 0x110efd00 ??1?$TArray@PAUTRndPixelLight@@@@UAE@XZ
// FUNCTION: SHH 0x110efdf0 ??0?$TArray@UTRndLightAssociation@@@@QAE@XZ
// FUNCTION: SHH 0x110efe70 ?OnHeapSwitch@?$TArray@UTRndLightAssociation@@@@UAEXXZ
// FUNCTION: SHH 0x110efeb0 ?OnHeapReset@?$TArray@UTRndLightAssociation@@@@UAEXXZ
// FUNCTION: SHH 0x110effd0 ??1?$TArray@UTRndLightAssociation@@@@UAE@XZ
