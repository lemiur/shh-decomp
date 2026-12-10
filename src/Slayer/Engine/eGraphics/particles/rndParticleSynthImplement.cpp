#include "rndParticleSynthImplement.h"
#include "../../../StdGlobal/EGInterface.h"
#include "StdMemory.h"
#include "StdSimple.h"
#include "../material/RndTexture.h"

#include "StdDynArray.hpp"

namespace { enum { TEMPLATE_CACHE_DIVISOR = 1009 }; }

// GLOBAL: SHH 0x11dfc824
TRndParticleGroup* TParticleSynthSlayerInterface::s_particleGroup;
#include "../Geometry/RndModel.hpp"
#include "StdAssert.h"
#include "RndParticle.h"
#include "../Geometry/RndParticleGeom.h"
#include "../material/RndMaterial_Particle.h"
#include "StdTimer.h"




















TParticleSynthSlayerInterface::TParticleSynthSlayerInterface() // FUNCTION: SHH 0x10fe5070
{
	Mem_PushCategory("Particle synth", MEMORYGROUP_PROGRAMMING);

	SetInterface(this);



	m_nMatrixSeries = 0;
	m_pMatrixSeries = 0;
	m_hCachedTemplates.SetDivisor(TEMPLATE_CACHE_DIVISOR);
	s_particleGroup = 0;
	Mem_PopCategory("Particle synth");

}


TParticleSynthSlayerInterface::~TParticleSynthSlayerInterface() // FUNCTION: SHH 0x10fe5180
{
}



void TParticleSynthSlayerInterface::SetMatrixSeries(TMatrix4* pMatrices, int nMatrices) // FUNCTION: SHH 0x10fe5210
{
	m_pMatrixSeries = pMatrices;
	m_nMatrixSeries = nMatrices;
}



TResource<TFXTemplate> TParticleSynthSlayerInterface::Template_Lock(const char* pszTemplateName, TFXType aTemplateType) // FUNCTION: SHH 0x10fe5230
{
	TResource_Base* pResource = 0;

	switch (aTemplateType)
	{
	case FXNONE:
	case FXPARTICLE:
		pResource = ReadThroughTemplateCache(pszTemplateName, RESOURCETYPE_PARTICLE_TEMPLATE, true);
		break;
	case FXMESH:
		pResource = ReadThroughTemplateCache(pszTemplateName, RESOURCETYPE_MESHFX_TEMPLATE, true);
		break;
	}

	return TResource<TFXTemplate>(pResource);
}



TResource<TFXGroupTemplate> TParticleSynthSlayerInterface::Group_Lock(const char* pszGroupName) // FUNCTION: SHH 0x10fe52a0
{

	TResource<TFXGroupTemplate> hGroup(ReadThroughTemplateCache(pszGroupName, RESOURCETYPE_PARTICLE_GROUP, true));

	return hGroup;
}

bool TParticleSynthSlayerInterface::Group_IsLocked(const char* pszGroupName) // FUNCTION: SHH 0x10fe52e0
{
	char lookupName[256];

	StrCpy(lookupName, IStandard->base.pIF->Res()->QueryResourceTypeExtension(RESOURCETYPE_PARTICLE_GROUP));
	StrCat(lookupName, pszGroupName);

	return m_hCachedTemplates.Find(TString::GetBetterHash(lookupName)) != 0;
}



TResource_Base* TParticleSynthSlayerInterface::ReadThroughTemplateCache(const char* filename, unsigned int type, bool bUseDefault) // STUB: SHH 0x10fe5360 // The TFileName slots and evaluation order of GetResource's key still differ.
{
	TResource_Base* pResource = 0;
	Mem_PushCategory("Particles", MEMORYGROUP_FX_UI);
	if (!pResource)
	{
		if (type == RESOURCETYPE_TEXTURE)
		{
			if (IStandard->base.pIF->Res()->IsPreCaching())
			{
				TFileName resourceName(filename);
				pResource = IStandard->base.pIF->Res()->PreCache(resourceName, type, 0);
			}
			// Retail creates the texture in both the precache and runtime paths.
			pResource = TRndTexture::CreateFromAsset(filename).m_pResBase;
		}
		else
		{
			if (IStandard->base.pIF->Res()->IsPreCaching())
			{
				TFileName resourceName(filename);
				pResource = IStandard->base.pIF->Res()->PreCache(resourceName, type, 0);
			}
			else
			{
				TFileName resourceName(filename);
				pResource = IStandard->base.pIF->Res()->GetResource(TIDString(resourceName.GetFile(REMOVE_EXT)), type);
			}
			IStandard->base.pIF->Res()->Lock(pResource, 0);
		}
	}
	Mem_PopCategory("Particles");
	return pResource;
}

// STUB: SHH 0x10fe55a0 // The particle material, instance geometry and stream submission path is unrecovered.




















































































































































































































































int TParticleSynthSlayerInterface::Render(const TParticlePage* pList, TParticleRenderAttributes& attributes, IInstance* piInstance, const TMatrix4& tmWorldToCamera, const TMatrix4& tmObject, unsigned short renderList, bool bWireframe) // FUNCTION: SHH 0x10fe6bd0
{
	return 0;
}








int TParticleSynthSlayerInterface::Render(TVector& center, float radius, TParticleRenderAttributes& attributes, IInstance* piInstance, const TMatrix4& tmWorldToCamera, const TMatrix4& tmObject, unsigned short renderList) // STUB: SHH 0x10fe6be0 // Work in progress: instanced sphere particles.
{
	if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_NOPARTICLES) || attributes.m_ParticleCount <= 0 || attributes.m_pParticleGeom <= 0)
		return 0;





	TTimerManager::PushGroup(__FILE__, __LINE__, TIMERCAT_FX);
	TTimerManager::PushTimer(__FILE__, __LINE__, "ParticleSynthRender");

	TRndParticleGeom* pGeom = attributes.m_pParticleGeom;
	int nParticles = 0;
	if (pGeom)
	{
		TResource<TRndMaterial> pMaterial;
		if (s_shouldApplyNoSectoringHint)
		{
			pGeom->DisableFrustumCulling();
			pGeom->DisableSectorable();
			pGeom->m_smFlags = 0xffffffff;
		}

		TRndMaterialType materialType;
		switch (attributes.m_AlignMode)
		{
		default:
			materialType = RND_MATERIAL_PARTICLE_BILLBOARD;
			break;
		case 1:
			materialType = RND_MATERIAL_PARTICLE_VELOCITY;
			break;
		case 2:
			materialType = RND_MATERIAL_PARTICLE_NORMAL;
			break;
		}
		TRndParticleDepthCase depthCase = static_cast<TRndParticleDepthCase>(!(attributes.m_renderFlags & 4));
		TRndParticleBlendCase blendCase = static_cast<TRndParticleBlendCase>(attributes.m_BlendMode == 0);
		unsigned int shaderCase = RND_PARTICLE_SHADER_NORMAL;
		if (attributes.m_pHeightMap.IsPtrValid())
			shaderCase |= RND_PARTICLE_SHADER_VOLUMETRIC;
		if (attributes.m_renderFlags & 0x80)
		{
			TRndDisplayManager::RequestBlurredBackBufferBands();
			shaderCase |= RND_PARTICLE_SHADER_REFRACTION;
			pGeom->SetRenderPassHint_PostBackBufferBlur();
		}
		else
		{
			pGeom->SetRenderPassHint_Particles();
		}
		pMaterial = TRndMaterial_Particle::GetMaterial(materialType, depthCase, blendCase, static_cast<TRndParticleShaderCase>(shaderCase));
		pGeom->SetMaterial(pMaterial);

		pGeom->SetTexture(attributes.m_TextureHandle);
		pGeom->SetNormalMap(attributes.m_pNormalMap);
		pGeom->SetDensityMap(attributes.m_pHeightMap);
		pGeom->SetSpinOffset(attributes.m_SpinCenter);
		pGeom->SetFrameCount(attributes.m_nTexFrameCount);
		pGeom->SetFrameCountAcross(attributes.m_nTexFrameCountAcross);
		pGeom->SetFrameCountDown(attributes.m_nTexFrameCountDown);
		pGeom->SetFadeMult(attributes.m_fFadeMult);
		pGeom->SetDiffuseMultiplier(TRndColorConvert(attributes.m_diffuseTint));
		pGeom->SetSpecularMultiplier(TRndColorConvert(attributes.m_specularTint));
		pGeom->SetSpecularPower(attributes.m_specularPower);
		pGeom->m_bLocalLightIsSunlight = (attributes.m_renderFlags & 0x40) != 0;
		pGeom->SetRefractionScale(attributes.m_refractionScale);
		if (s_pInstanceAttributes)
		{
			pGeom->m_instanceAttributes = *s_pInstanceAttributes;
			pGeom->m_sortBias = s_pInstanceAttributes->m_sortBias;
			pGeom->m_sortingGroup = s_pInstanceAttributes->m_sortingGroup;
		}

		TBoundSphere bound;
		bool bSectorable = (attributes.m_renderFlags & 0x20) != 0;
		bound.m_center = center;
		bound.m_radius = radius;
		nParticles += attributes.m_ParticleCount;

		if (m_nMatrixSeries)
		{
			for (int i = 0; i < m_nMatrixSeries; i++)
			{
				TRndInstancedImmGeometry* pInstance = new TRndInstancedImmGeometry;
				TMatrix4& mtx = pInstance->GetWorldTransform();
				pInstance->m_pTemplateGeometry = pGeom;
				if (attributes.m_renderFlags & 2)
					mtx = m_pMatrixSeries[i] * tmObject;
				else
					mtx = m_pMatrixSeries[i];
				bound.m_center = mtx * center;
				if (bSectorable)
					pInstance->MakeSectorable();
				if (attributes.m_renderFlags & 0x80)
					pInstance->SetRenderPassHint_PostBackBufferBlur();
				else
					pInstance->SetRenderPassHint_Particles();
				pInstance->SetBoundSphere(bound);
				pInstance->AddToRenderList(renderList);
			}
		}
		else
		{
			if (bSectorable)
				pGeom->MakeSectorable();
			pGeom->SetBoundSphere(bound);
			TRndParticleGroup* pGroup = GetParticleGroup();
			if (pGroup)
				pGroup->AddToGroup(pGeom, renderList);
			else
				pGeom->AddToRenderList(renderList, -1);
		}
	}

































	TTimerManager::PopTimer(__FILE__, __LINE__);
	TTimerManager::PopGroup(TIMERCAT_FX);
	return nParticles;
}


TResource<TRndTexture> TParticleSynthSlayerInterface::Texture_Precache(const char* pszTextureName, bool bUseDefault) // FUNCTION: SHH 0x10fe7630
{
	return TResource<TRndTexture>(ReadThroughTemplateCache(pszTextureName, RESOURCETYPE_TEXTURE, bUseDefault));
}



void TParticleSynthSlayerInterface::Texture_Uncache(TResource<TRndTexture>& hTexture) // FUNCTION: SHH 0x10fe7660
{
	if (IStandard->base.pIF->Res())
		IStandard->base.pIF->Res()->Unlock(hTexture.m_pResBase, false, false);
	else
		hTexture.Free(false);
}





int TParticleSynthSlayerInterface::Texture_FrameCount(TResource<TRndTexture>& hndTexture) // FUNCTION: SHH 0x10fe76b0 // The texture accessor call reserves a different stack frame.
{
	if (hndTexture.IsPtrValid())
	{
		return hndTexture->NumFrames();
	}
	else
		return 0;
}



void TParticleSynthSlayerInterface::Texture_GetSize(TResource<TRndTexture>& hndTexture, int& nWidth, int& nHeight) // FUNCTION: SHH 0x10fe7710 // The width and height accessor calls reserve different stack slots.
{
	if (hndTexture.IsPtrValid())
	{
		nWidth = hndTexture->Width();
		nHeight = hndTexture->Height();
	}
	else
	{
		nWidth = 0;
		nHeight = 0;
	}
}







TResource<TRndModel> TParticleSynthSlayerInterface::AllocMeshModelInst(const TString& strFilename) // STUB: SHH 0x10fe77a0 // Model resource construction, ownership and return temporaries still differ.
{
	TResource<TRndModel> pModel;

	TFileName resName(strFilename, LOWERCASE);





	unsigned int flags = 0;
	TResource<TRndModel> pTemplate;
	IStandard->base.pIF->Res()->PreCache(pTemplate, resName, RESOURCETYPE_MODEL, flags);
	IStandard->base.pIF->Res()->Lock(pTemplate);

	if (pTemplate.IsPtrValid())
	{
		pModel.Allocate(RESOURCETYPE_MODEL);
		pModel->CreateFromTemplate(pTemplate, 0);
	}
	return pModel;
}













void TParticleSynthSlayerInterface::FreeMeshModelInst(TResource<TRndModel>& pRndModel) // FUNCTION: SHH 0x10fe78e0
{


	ASSERTMSG(pRndModel.IsPtrValid(), TString("Invalid pRndModel."));

	TResource_Base* pTemplate = pRndModel->m_pTemplate.m_pResBase;

	pRndModel.Free(false);

	IStandard->base.pIF->Res()->Unlock(pTemplate, false, false);
}
bool TParticleSynthSlayerInterface::GetMeshVector(TResource<TRndModel>& pRndModel, const TMatrix4& tmObject, TVector& vPosition, TVector& vNormal) // FUNCTION: SHH 0x10fe7a10
{
	return false;












}







int TParticleSynthSlayerInterface::QueryMeshCount(TResource<TRndModel>& pRndModel) const // FUNCTION: SHH 0x10fe7a20 // The resource assertion and inline model accessor frame still differ.
{


	ASSERTMSG(pRndModel.IsPtrValid(), TString("Invalid pRndModel."));

	return pRndModel->GetNumMeshes();
}





const char* TParticleSynthSlayerInterface::QueryMeshName(TResource<TRndModel>& pRndModel, int idx) const // FUNCTION: SHH 0x10fe7b30
{


	ASSERTMSG(pRndModel.IsPtrValid(), TString("Invalid pRndModel."));

	return pRndModel->GetMesh(static_cast<unsigned short>(idx))->GetName();
}





int TParticleSynthSlayerInterface::QueryBlendShapeCount(TResource<TRndModel>& pRndModel) const // FUNCTION: SHH 0x10fe7c50
{


	ASSERTMSG(pRndModel.IsPtrValid(), TString("Invalid pRndModel."));

	const TRndBlendShapeData* pBlendShapeData = pRndModel->GetBlendShapeData();
	if (pBlendShapeData)
		return pBlendShapeData->m_numBlendShapes;
	return 0;
}






const char* TParticleSynthSlayerInterface::QueryBlendShapeName(TResource<TRndModel>& pRndModel, int idx) const // FUNCTION: SHH 0x10fe7d70
{


	ASSERTMSG(pRndModel.IsPtrValid(), TString("Invalid pRndModel."));

	const TRndBlendShapeData* pBlendShapeData = pRndModel->GetBlendShapeData();
	if (pBlendShapeData)
	{
		ASSERTMSG(idx < pBlendShapeData->m_numBlendShapes, TString("Blend shape name query out of bounds."));
		return pBlendShapeData->m_pBlendShapeNames[idx];
	}
	return 0;
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10fe8b50 ??_ETParticleSynthInterface@@UAEPAXI@Z
// FUNCTION: SHH 0x10fe8c10 ??_GTParticleSynthSlayerInterface@@UAEPAXI@Z
// FUNCTION: SHH 0x10fe99e0 ??_GTRndVisualHintQueue@@UAEPAXI@Z
// FUNCTION: SHH 0x10fe9ae0 ??_GTRndRenderable@@UAEPAXI@Z
// FUNCTION: SHH 0x10fe9d50 ??_GTRndStaticRenderable@@UAEPAXI@Z
// FUNCTION: SHH 0x10fe9d90 ??1TRndStaticRenderable@@UAE@XZ
// FUNCTION: SHH 0x10fe9db0 ??_GTRndDynamicRenderable@@UAEPAXI@Z
// FUNCTION: SHH 0x10fe9df0 ??1TRndDynamicRenderable@@UAE@XZ
// FUNCTION: SHH 0x10fe9e20 ??_GTRndInstancedImmGeometry@@UAEPAXI@Z



































// STUB: SHH 0x10fe9e50 // The immediate stream data assertion and copy helper still need their owning implementation. ?SetData@TRndImmStreamAPI@@QAEXPAX@Z
// STUB: SHH 0x10fe9ed0 // The packing setter needs the canonical stream type, currently declared in the rain renderer. ?Set@TParticleStream@@QAEXABUTParticle@@@Z
// STUB: SHH 0x10fea090 // Retail calls it from Render's scene-mask reset, which ours expands. ?SetBits@TRndSMData@@AAEXI@Z
