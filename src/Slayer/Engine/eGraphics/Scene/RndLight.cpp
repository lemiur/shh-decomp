#include "RndLight.hpp"
#include "RndShadowMapAgent.h"
#include "RndScene.h"
#include "../../../Standard/StdMem_Helper.h"
#include "../Geometry/RndRenderable.h"
#include "../../../Standard/StdDynArray.hpp"
#include "../../../Standard/StdTrivialMemoryPool.h"

// path: Slayer\Engine\eGraphics\scene\RndLight.cpp

unsigned int TRndProjectorLight::s_shaderConstantKey; // GLOBAL: SHH 0x11e0cc10

static TRndStructPool<TRndProjectorLight> s_clonedProjectorLights; // GLOBAL: SHH 0x11e0cc14
static TRndStructPool<TRndPixelLight> s_clonedPixelLights; // GLOBAL: SHH 0x11e0cc24
static TArray<TRndLightAssociation> s_deferredLightAssociationRemoveList; // GLOBAL: SHH 0x11e0cc34
static TArray<TRndLight*> s_deferredLightList; // GLOBAL: SHH 0x11e0cc54
static TArray<TRndProjectorLight*> s_clonedProjectorsForDelete; // GLOBAL: SHH 0x11e0cc74
static TArray<TRndPixelLight*> s_clonedPixelForDelete; // GLOBAL: SHH 0x11e0cc94
static TArray<TRndLightAssociation> s_deferredLightAssociationAddList; // GLOBAL: SHH 0x11e0ccb4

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





void TRndShadowMapCache::Free(const bool bDeleteTextures) // FUNCTION: SHH 0x110e8a20
{
	if (m_pResource)
	{
		m_pResource->Free(*this, bDeleteTextures);
		m_pResource = 0;
	}
}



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


void TRndLight::SychronizeRenderableAssociation() // STUB: SHH 0x110e8b00 // The two association queues still expand renderable classification and scene-list access differently.
{
	for (unsigned int i = 0; i < static_cast<unsigned int>(s_deferredLightAssociationRemoveList.Length()); ++i)
	{
		TRndLightAssociation& association = s_deferredLightAssociationRemoveList[i];
		TRndRenderable* pRenderable = association.m_pRenderable;
		if (pRenderable)
		{
			TRndLight* pLight = association.m_pLight;
			TRndSceneList* pSceneList = pRenderable->IsStatic() ? pLight->m_pStaticObjectsVisible : pLight->m_pDynamicObjectsVisible;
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
				TRndSceneList* pSceneList = pRenderable->IsStatic() ? pLight->m_pStaticObjectsVisible : pLight->m_pDynamicObjectsVisible;
				pSceneList->AddRenderable(pRenderable, 0);
			}
		}
	}
	s_deferredLightAssociationAddList.Clear();
	s_deferredLightAssociationRemoveList.Clear();
























}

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


void TRndLight::Shutdown() // STUB: SHH 0x110e8e30 // The pool shutdown and array reset calls agree, but the attempted inline expansions reserve a different frame.
{
	TRndShadowMapAgent::EnableProjectorRegistry(false);

	s_clonedProjectorLights.Shutdown();
	s_clonedPixelLights.Shutdown();

	s_clonedProjectorsForDelete.Reset();
	s_clonedPixelForDelete.Reset();

	TRndShadowMapAgent::EnableProjectorRegistry(true);
}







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


void TRndLight::LoadFromArchive(TArchive& archive) // STUB: SHH 0x110e91e0 // The base light archive field order and legacy version branches are incomplete.
{





































































































































































}



void TRndVertexLight::Constructor(TRndLightType ltype) // STUB: SHH 0x110e96a0 // The vertex-light angle setters and frustum initialization reserve a different inline frame.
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


TRndVertexLight::TRndVertexLight() // FUNCTION: SHH 0x110e9760
{
	Constructor(RND_LIGHT_PARALLEL);
}


TRndVertexLight::TRndVertexLight(TRndLightType ltype) // FUNCTION: SHH 0x110e97e0
{
	Constructor(ltype);
}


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

void TRndVertexLight::Update() // FUNCTION: SHH 0x110e9980
{
	m_bIsDirty = false;
	Matrix4Inverse(&m_viewMatrix, &m_matrix);
	m_frustumHull.m_bound.m_center = TVectorP(m_matrix.rl);
	m_frustumHull.m_bound.m_radius = GetFarClip();



}

TRndPixelLight::~TRndPixelLight() // STUB: SHH 0x110e9a20 // The clone lookup and array cleanup still have a different unwind frame.
{
	if (m_pOwner && !(m_flags & RND_LIGHT_FLAG_CLONE))
	{
		s_clonedPixelForDelete.Add(static_cast<TRndPixelLight*>(m_pOwner));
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


void TRndPixelLight::Constructor(TRndLightType ltype) // STUB: SHH 0x110e9bd0 // The point-light angle setters and list allocations reserve a different inline frame.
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

TRndPixelLight::TRndPixelLight() // FUNCTION: SHH 0x110e9dd0
{
	Constructor(RND_LIGHT_OMNI);
}


TRndPixelLight::TRndPixelLight(TRndLightType ltype) // FUNCTION: SHH 0x110e9e70
{
	Constructor(ltype);
}


void TRndPixelLight::Update() // STUB: SHH 0x110e9f20 // The point-light clip-plane and frustum-bound update is incomplete.
{















































}



void TRndPixelLight::SyncFromRenderer() // FUNCTION: SHH 0x110ea110
{








}



void TRndPixelLight::SyncToRenderer(TRndCameraBase* pOriginalBase) // FUNCTION: SHH 0x110ea120
{















}


void TRndPixelLight::SynchronizeForMultiThreading() // FUNCTION: SHH 0x110ea130
{




}


TRndLight* TRndPixelLight::CloneAndSynchronize() // FUNCTION: SHH 0x110ea140
{
	return this;




















}



void TRndPixelLight::MarkForDeletion() // FUNCTION: SHH 0x110ea150
{
	delete this;




}



void TRndPixelLight::InitializeShaderConstants() // STUB: SHH 0x110ea190 // Packing the point-light shader coefficients still needs the cone and attenuation math.
{









































}




void TRndProjectorLight::ClearShaderConstantsList() // FUNCTION: SHH 0x110ea340
{
	s_shaderConstantKey = 0;
}




void TRndProjectorLight::DefaultConstructor() // STUB: SHH 0x110ea350 // The null material handle assignment uses a different operand order.
{
	m_flags |= RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_STATIC | RND_LIGHT_FLAG_SHADOWMAP_CONTAINS_DYNAMIC;
	m_frustumHull.m_planeFlags |= 2;
	m_technique = RND_LIGHT_TECHNIQUE_PROJECTOR;
	m_colorSourceType = RND_LIGHT_COLORSOURCE_TEXTURE;
	m_pTexture = TRndDisplayManager::m_pWhiteTexture;
	m_pMaterial = TResource<TRndMaterial>();
	m_pSubLight[0] = this;
	for (unsigned int i = 1; i < sizeof(m_pSubLight) / sizeof(m_pSubLight[0]); ++i)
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
TRndProjectorLight::TRndProjectorLight(bool bRequiresColorAtlas) : TRndCamera(RND_CAMUSAGE_PROJECTOR) // STUB: SHH 0x110ea520 // Projector member initialization still reserves a different stack and unwind frame.
{
	DefaultConstructor();
	if (bRequiresColorAtlas)
	{
		TRndShadowMapAgent::RegisterProjector(this, true, -1, false);
	}


}



TRndProjectorLight::TRndProjectorLight(TRndLightType lightType, TRndLightAttenuationType attnType, bool bShadowmapContainsStatic, bool bShadowmapContainsDynamic, bool bAllowPersonalizeProjector) : TRndCamera(RND_CAMUSAGE_PROJECTOR) // STUB: SHH 0x110ea690 // Projector member initialization and light-type setters still reserve a different unwind frame.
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



void TRndProjectorLight::DefaultDestructor() // STUB: SHH 0x110ea860 // The sublight, frustum geometry, and shadow-cache teardown sequence is incomplete.
{




































}



void TRndProjectorLight::LoadFromArchive(TArchive& archive, bool bSkipTextureLoading) // STUB: SHH 0x110eaab0 // The projector archive reader still needs the versioned resource and transform branches.
{








































































































































}



void TRndProjectorLight::_SetTexture(TResource<TRndTexture>& pTexture) // FUNCTION: SHH 0x110eb1a0
{
	if (m_pTexture != pTexture)
	{
		m_pTexture = pTexture;
		TRndShadowMapAgent::InvalidateProjectorTextureAtlas(this);
	}
}




void TRndProjectorLight::ResetProjectors() // FUNCTION: SHH 0x110eb1f0
{
	TRndShadowMapAgent::InvalidateProjectorTextureAtlas(0);
}



void TRndProjectorLight::SyncFromRenderer() // FUNCTION: SHH 0x110eb200
{














}



void TRndProjectorLight::SyncToRenderer(TRndCameraBase* pOriginalBase) // FUNCTION: SHH 0x110eb210
{









































}


void TRndProjectorLight::SynchronizeForMultiThreading() // FUNCTION: SHH 0x110eb220
{




}


TRndLight* TRndProjectorLight::CloneAndSynchronize() // FUNCTION: SHH 0x110eb230
{
	return this;




















}



















































































































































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



void TRndProjectorLight::MarkForDeletion() // FUNCTION: SHH 0x110ebda0
{
	TRndShadowMapAgent::UnregisterProjector(this);
	delete this;





}



bool TRndProjectorLight::GenerateVisibleFrustumGeometry(TRndConvexHull& cameraHull, TRndCamera* pEyeCamera, TRndImmStreamAPI* pVtxStream) // STUB: SHH 0x110ebdf0 // Clip-hull traversal and immediate frustum geometry emission are incomplete.
{
	return false;









































































































































}

// STUB: SHH 0x110eb240 ?SetShaderConstants@TRndProjectorLight@@AAEXPAUTRndProjectorLightShaderConstants@@I_N@Z // The PC shader-constant signature has an extra refresh flag and its coefficient update branches are unrecovered.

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











// STUB: SHH 0x110ed610 ??0TRndAtlas@@QAE@XZ // The PC body copies two vector temporaries; the shared TVector4 representation must remain an aggregate for existing units.
// STUB: SHH 0x110ed740 ?Free@?$TRndStructPool@UTRndProjectorLight@@@@QAEXPAUTRndProjectorLight@@@Z // The shared structure-pool membership assertion and release path emit different bytes.
// FUNCTION: SHH 0x110ed920 ?Init@?$TRndStructPool@UTRndProjectorLight@@@@QAEXII@Z
// STUB: SHH 0x110edaf0 ?Shutdown@?$TRndStructPool@UTRndProjectorLight@@@@QAEXXZ // The shared pool shutdown emits a different projector element destruction sequence.
// STUB: SHH 0x110edbd0 ?Free@?$TRndStructPool@UTRndPixelLight@@@@QAEXPAUTRndPixelLight@@@Z // The shared structure-pool membership assertion and release path emit different bytes.
// FUNCTION: SHH 0x110eddb0 ?Init@?$TRndStructPool@UTRndPixelLight@@@@QAEXII@Z
// FUNCTION: SHH 0x110edf80 ?Shutdown@?$TRndStructPool@UTRndPixelLight@@@@QAEXXZ
// FUNCTION: SHH 0x110ee080 ?Clear@?$TArray@PAUTRndProjectorLight@@@@QAEXXZ
// STUB: SHH 0x110ee100 ?Reset@?$TArray@PAUTRndProjectorLight@@@@QAEXXZ // The shared array reset emits a different buffer-release frame.
// STUB: SHH 0x110ee1b0 ?Add@?$TArray@PAUTRndProjectorLight@@@@QAEHABQAUTRndProjectorLight@@@Z // No reconstructed caller emits this array instance in its retail owner.
// FUNCTION: SHH 0x110ee310 ?Clear@?$TArray@PAUTRndPixelLight@@@@QAEXXZ
// STUB: SHH 0x110ee390 ?Reset@?$TArray@PAUTRndPixelLight@@@@QAEXXZ // The shared array reset emits a different buffer-release frame.
// STUB: SHH 0x110ee440 ?Add@?$TArray@PAUTRndPixelLight@@@@QAEHABQAUTRndPixelLight@@@Z // The shared array append emits different capacity-growth code.
// FUNCTION: SHH 0x110ee5a0 ?Clear@?$TArray@UTRndLightAssociation@@@@QAEXXZ
// STUB: SHH 0x110ee640 ?Add@?$TArray@UTRndLightAssociation@@@@QAEHABUTRndLightAssociation@@@Z // The shared array append emits different capacity-growth code.
// FUNCTION: SHH 0x110ee7a0 ??$pool_new@UTRndSceneList@@@@YAPAUTRndSceneList@@XZ
// FUNCTION: SHH 0x110ee840 ?At@?$TArray@PAUTRndProjectorLight@@@@QAEAAPAUTRndProjectorLight@@H@Z
// STUB: SHH 0x110ee930 ?SetAllocLength@?$TArray@PAUTRndProjectorLight@@@@QAEXH@Z // The shared array capacity change emits a different resize and allocation sequence.
// STUB: SHH 0x110eeae0 ?Expand@?$TArray@PAUTRndProjectorLight@@@@AAEXH@Z // No reconstructed caller emits this array instance in its retail owner.
// STUB: SHH 0x110eeb80 ?MoveToNewBuffer@?$TArray@PAUTRndProjectorLight@@@@AAEXXZ // No reconstructed caller emits this array instance in its retail owner.
// FUNCTION: SHH 0x110eec30 ?At@?$TArray@PAUTRndPixelLight@@@@QAEAAPAUTRndPixelLight@@H@Z
// STUB: SHH 0x110eed20 ?SetAllocLength@?$TArray@PAUTRndPixelLight@@@@QAEXH@Z // The shared array capacity change emits a different resize and allocation sequence.
// FUNCTION: SHH 0x110eeed0 ?Expand@?$TArray@PAUTRndPixelLight@@@@AAEXH@Z
// FUNCTION: SHH 0x110eef70 ?MoveToNewBuffer@?$TArray@PAUTRndPixelLight@@@@AAEXXZ
// FUNCTION: SHH 0x110ef020 ?At@?$TArray@UTRndLightAssociation@@@@QAEAAUTRndLightAssociation@@H@Z
// STUB: SHH 0x110ef110 ?SetAllocLength@?$TArray@UTRndLightAssociation@@@@QAEXH@Z // The shared array capacity change emits a different resize and allocation sequence.
// FUNCTION: SHH 0x110ef340 ?Expand@?$TArray@UTRndLightAssociation@@@@AAEXH@Z
// FUNCTION: SHH 0x110ef3e0 ?MoveToNewBuffer@?$TArray@UTRndLightAssociation@@@@AAEXXZ
// FUNCTION: SHH 0x110ef4c0 ?Erase@?$TArray@PAUTRndProjectorLight@@@@QAEXPAPAUTRndProjectorLight@@0@Z
// STUB: SHH 0x110ef5a0 ?Allocate@?$TArray@PAUTRndProjectorLight@@@@CAPAPAUTRndProjectorLight@@H@Z // The shared array allocator emits a different allocation size and helper sequence.
// FUNCTION: SHH 0x110ef5f0 ?Erase@?$TArray@PAUTRndPixelLight@@@@QAEXPAPAUTRndPixelLight@@0@Z
// STUB: SHH 0x110ef6d0 ?Allocate@?$TArray@PAUTRndPixelLight@@@@CAPAPAUTRndPixelLight@@H@Z // The shared array allocator emits a different allocation size and helper sequence.
// FUNCTION: SHH 0x110ef720 ?Erase@?$TArray@UTRndLightAssociation@@@@QAEXPAUTRndLightAssociation@@0@Z
// STUB: SHH 0x110ef820 ?Allocate@?$TArray@UTRndLightAssociation@@@@CAPAUTRndLightAssociation@@H@Z // The shared array allocator emits a different allocation size and helper sequence.
// FUNCTION: SHH 0x110ef890 ??0?$TArray@PAUTRndProjectorLight@@@@QAE@XZ
// FUNCTION: SHH 0x110ef910 ?OnHeapSwitch@?$TArray@PAUTRndProjectorLight@@@@UAEXXZ
// STUB: SHH 0x110ef950 ?OnHeapReset@?$TArray@PAUTRndProjectorLight@@@@UAEXXZ // The shared array cleanup emits a different heap-reset or buffer-release sequence.
// STUB: SHH 0x110efa50 ??1?$TArray@PAUTRndProjectorLight@@@@UAE@XZ // The shared array cleanup emits a different heap-reset or buffer-release sequence.
// FUNCTION: SHH 0x110efb40 ??0?$TArray@PAUTRndPixelLight@@@@QAE@XZ
// FUNCTION: SHH 0x110efbc0 ?OnHeapSwitch@?$TArray@PAUTRndPixelLight@@@@UAEXXZ
// STUB: SHH 0x110efc00 ?OnHeapReset@?$TArray@PAUTRndPixelLight@@@@UAEXXZ // The shared array cleanup emits a different heap-reset or buffer-release sequence.
// STUB: SHH 0x110efd00 ??1?$TArray@PAUTRndPixelLight@@@@UAE@XZ // The shared array cleanup emits a different heap-reset or buffer-release sequence.
// FUNCTION: SHH 0x110efdf0 ??0?$TArray@UTRndLightAssociation@@@@QAE@XZ
// FUNCTION: SHH 0x110efe70 ?OnHeapSwitch@?$TArray@UTRndLightAssociation@@@@UAEXXZ
// STUB: SHH 0x110efeb0 ?OnHeapReset@?$TArray@UTRndLightAssociation@@@@UAEXXZ // The shared array cleanup emits a different heap-reset or buffer-release sequence.
// STUB: SHH 0x110effd0 ??1?$TArray@UTRndLightAssociation@@@@UAE@XZ // The shared array cleanup emits a different heap-reset or buffer-release sequence.
