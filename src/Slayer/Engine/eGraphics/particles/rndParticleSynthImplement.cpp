#include "RenderAPI.h"
#include "rndParticleSynthImplement.h"
#include "../../../StdGlobal/EGInterface.h"
#include "StdMemory.h"
#include "StdSimple.h"
#include "../material/RndTexture.h"
#include "StdDynArray.hpp"

namespace { enum { TEMPLATE_CACHE_DIVISOR = 1009 }; }

// GLOBAL: SHH 0x11dfc824
TRndParticleGroup* TParticleSynthSlayerInterface::s_particleGroup;
#include "RndModel.hpp"
#include "StdAssert.h"
#include "RndParticle.h"
#include "../Geometry/RndParticleGeom.h"
#include "../material/RndMaterial_Particle.h"
#include "StdTimer.h"

const TRndParticleInstanceAttributes* TParticleSynthSlayerInterface::s_pInstanceAttributes = 0;
bool TParticleSynthSlayerInterface::s_shouldApplyNoSectoringHint = false;
















// Registers itself as the engine's particle interface and starts without a matrix series or particle group.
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

// Nothing to release beyond the members.
TParticleSynthSlayerInterface::~TParticleSynthSlayerInterface() // FUNCTION: SHH 0x10fe5180
{
}

// Makes the following Render calls draw one copy of the geometry per matrix. With 0 matrices it is drawn once.
// The array is not copied, so it must stay valid.
void TParticleSynthSlayerInterface::SetMatrixSeries(TMatrix4* pMatrices, int nMatrices) // FUNCTION: SHH 0x10fe5210
{
	m_pMatrixSeries = pMatrices;
	m_nMatrixSeries = nMatrices;
}

// Loads and locks a particle or mesh effect template by name. FXNONE also loads a particle template. Any other
// type returns an empty resource.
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


// Loads and locks a particle group template by name.
TResource<TFXGroupTemplate> TParticleSynthSlayerInterface::Group_Lock(const char* pszGroupName) // FUNCTION: SHH 0x10fe52a0
{

	TResource<TFXGroupTemplate> hGroup(ReadThroughTemplateCache(pszGroupName, RESOURCETYPE_PARTICLE_GROUP, true));

	return hGroup;
}
// Always returns false in practice, because nothing is ever added to the template cache it searches.
bool TParticleSynthSlayerInterface::Group_IsLocked(const char* pszGroupName) // FUNCTION: SHH 0x10fe52e0
{
	char lookupName[256];

	StrCpy(lookupName, IStandard->base.pIF->Res()->QueryResourceTypeExtension(RESOURCETYPE_PARTICLE_GROUP));
	StrCat(lookupName, pszGroupName);

	return m_hCachedTemplates.Find(TString::GetBetterHash(lookupName)) != 0;
}

// Loads a resource by name and locks it. Despite the name there is no cache, and bUseDefault is ignored. A
// missing texture is replaced by a placeholder texture.
TResource_Base* TParticleSynthSlayerInterface::ReadThroughTemplateCache(const char* filename, unsigned int type, bool bUseDefault) // FUNCTION: SHH 0x10fe5360
{
	TResource_Base* pTemplate = 0;
	Mem_PushCategory("Particles", MEMORYGROUP_FX_UI);
	if (!pTemplate)
	{
		if (type == RESOURCETYPE_TEXTURE)
		{
			if (IStandard->base.pIF->Res()->IsPreCaching())
				pTemplate = IStandard->base.pIF->Res()->PreCache(filename, type, 0);
			// Retail creates the texture in both the precache and runtime paths.
			pTemplate = TRndTexture::CreateFromAsset(filename).m_pResBase;
		}
		else
		{
			if (IStandard->base.pIF->Res()->IsPreCaching())
				pTemplate = IStandard->base.pIF->Res()->PreCache(filename, type, 0);
			else
				pTemplate = IStandard->base.pIF->Res()->GetResource(filename, type);
			IStandard->base.pIF->Res()->Lock(pTemplate, 0);
		}
	}
	Mem_PopCategory("Particles");
	return pTemplate;
}









// Copies a linked list of particles into the vertex stream and submits the geometry, once or once per matrix of
// the matrix series. Returns the particle count, or 0 if there is nothing to draw or particles are switched off
// for debugging. bWireframe has no effect, because its colour is overwritten.
int TParticleSynthSlayerInterface::Render(const TParticle* pList, TParticleRenderAttributes& attributes, IInstance* piInstance, const TMatrix4& tmWorldToCamera, const TMatrix4& tmObject, unsigned short renderList, bool bWireframe, bool linear) // FUNCTION: SHH 0x10fe55a0
{
	if (TRndDisplayManager::DebugRenderModeEnabled(RND_DEBUGMODE_NOPARTICLES)) return 0;
	if (!pList) return 0;
	if (!attributes.m_ParticleCount) return 0;
	if (!attributes.m_pParticleGeom) return 0;

	TTimerManager::PushGroup(__FILE__, __LINE__, TIMERCAT_FX);
	TTimerManager::PushTimer(__FILE__, __LINE__, "ParticleSynthRender");

	TRndParticleGeom* pGeom = attributes.m_pParticleGeom;

	if (pGeom)
	{
		TResource<TRndMaterial> pMaterial;
		TVector minPos, maxPos;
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
		}


		TRndParticleDepthCase bZTest = static_cast<TRndParticleDepthCase>(!(attributes.m_renderFlags & 4));
		TRndParticleBlendCase bBlendAdd = static_cast<TRndParticleBlendCase>(attributes.m_BlendMode == 0);
		unsigned int shaderType = RND_PARTICLE_SHADER_NORMAL;

		if (attributes.m_pHeightMap.IsPtrValid())
			shaderType |= RND_PARTICLE_SHADER_VOLUMETRIC;

		if (attributes.m_renderFlags & 0x80)
		{

			TRndDisplayManager::RequestBlurredBackBufferBands();

			shaderType |= RND_PARTICLE_SHADER_REFRACTION;

			pGeom->SetRenderPassHint_PostBackBufferBlur();
		}
		else
			pGeom->SetRenderPassHint_Particles();

		pMaterial = TRndMaterial_Particle::GetMaterial(materialType, bZTest, bBlendAdd, static_cast<TRndParticleShaderCase>(shaderType));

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




		TParticle* pParticle = const_cast<TParticle*>(pList);

		TParticle* pool = pParticle->GetPoolPointer();


		TRndImmStream& vtx2 = pGeom->GetStream(IMMSTREAM_CONTROL);



		Mem_PushCategory("ParticleIMMBuffers", MEMORYGROUP_FX_UI);


		bool status = vtx2.Lock(0, -1);


		Mem_PopCategory("ParticleIMMBuffers");

		if (status)
		{
			if (attributes.m_ParticleCount)
			{
				float size = pParticle->wsSize * 0.5;

				minPos = pParticle->wsPt - size;
				maxPos = pParticle->wsPt + size;


				TParticleStream control;

				control.Set(*pParticle);

				if (bWireframe)
					control.m_vColor = PARTICLE_STREAM_COLOR(TColor(255, 0, 255, 0));

				unsigned char alpha = static_cast<unsigned char>(pParticle->wsColor.a * attributes.m_fFadeMult);
				control.m_vColor = (alpha << 24) | (pParticle->wsColor.b << 16) | (pParticle->wsColor.g << 8) | pParticle->wsColor.r;

				vtx2.SetData(&control);
				vtx2.Next();


				int requiredElements;

				if (attributes.m_ParticleCount > vtx2.GetElementCount()) requiredElements = vtx2.GetElementCount();
				else requiredElements = attributes.m_ParticleCount;

				while (--requiredElements > 0)
				{
					pParticle = pParticle->Next();

					if (pParticle)
					{

						TParticleStream control;

						control.Set(*pParticle);

						if (bWireframe)
							control.m_vColor = PARTICLE_STREAM_COLOR(TColor(255, 0, 255, 0));

						unsigned char alpha = static_cast<unsigned char>(pParticle->wsColor.a * attributes.m_fFadeMult);
						control.m_vColor = (alpha << 24) | (pParticle->wsColor.b << 16) | (pParticle->wsColor.g << 8) | pParticle->wsColor.r;

						vtx2.SetData(&control);
						vtx2.Next();


						float psize = pParticle->wsSize * 0.5;
						TVector pos(pParticle->wsPt);
						TVector posmin = pos - psize;
						TVector posmax = pos + psize;


						if (posmin.x < minPos.x) minPos.x = posmin.x;
						else if (posmin.x > maxPos.x) maxPos.x = posmin.x;
						if (posmin.y < minPos.y) minPos.y = posmin.y;
						else if (posmin.y > maxPos.y) maxPos.y = posmin.y;
						if (posmin.z < minPos.z) minPos.z = posmin.z;
						else if (posmin.z > maxPos.z) maxPos.z = posmin.z;

						if (posmax.x < minPos.x) minPos.x = posmax.x;
						else if (posmax.x > maxPos.x) maxPos.x = posmax.x;
						if (posmax.y < minPos.y) minPos.y = posmax.y;
						else if (posmax.y > maxPos.y) maxPos.y = posmax.y;
						if (posmax.z < minPos.z) minPos.z = posmax.z;
						else if (posmax.z > maxPos.z) maxPos.z = posmax.z;
					}
					else
						break;
				}
			}

			vtx2.Unlock();
		}


		TVector centre = (maxPos + minPos) * 0.5f;
		TVector corner = maxPos - centre;
		TBoundSphere bound;
		bool bLocallySectored = (attributes.m_renderFlags & 0x20) != 0;

		bound.m_center = centre;
		bound.m_radius = corner.Length();


		if (m_nMatrixSeries)
		{

			for (int i = 0; i < m_nMatrixSeries; i++)
			{
				TRndInstancedImmGeometry* pInstancedParticle = new TRndInstancedImmGeometry;
				TMatrix4& refWorldMtx = pInstancedParticle->GetWorldTransform();


				pInstancedParticle->m_pTemplateGeometry = pGeom;


				if (attributes.m_renderFlags & 2)
					refWorldMtx = m_pMatrixSeries[i] * tmObject;
				else
					refWorldMtx = m_pMatrixSeries[i];


				bound.m_center = refWorldMtx * centre;

				if (bLocallySectored)
					pInstancedParticle->MakeSectorable();

				if (attributes.m_renderFlags & 0x80)
					pInstancedParticle->SetRenderPassHint_PostBackBufferBlur();
				else
					pInstancedParticle->SetRenderPassHint_Particles();

				pInstancedParticle->SetBoundSphere(bound);
				pInstancedParticle->AddToRenderList(renderList);
			}
		}
		else
		{
			if (bLocallySectored) pGeom->MakeSectorable();

			pGeom->SetBoundSphere(bound);

			TRndParticleGroup* fxGroup = GetParticleGroup();

			if (fxGroup)
				fxGroup->AddToGroup(pGeom, renderList);
			else
				pGeom->AddToRenderList(renderList, -1);
		}
	}

	TTimerManager::PopTimer(__FILE__, __LINE__);
	TTimerManager::PopGroup(TIMERCAT_FX);

	return attributes.m_ParticleCount;
}





// Not implemented for particle pages: draws nothing and returns 0.
int TParticleSynthSlayerInterface::Render(const TParticlePage* pList, TParticleRenderAttributes& attributes, IInstance* piInstance, const TMatrix4& tmWorldToCamera, const TMatrix4& tmObject, unsigned short renderList, bool bWireframe) // FUNCTION: SHH 0x10fe6bd0
{
	return 0;
}





// Submits geometry whose particle vertices are already filled in, once or once per matrix of the matrix series.
// The centre and radius give its bounding sphere. Returns the particle count, or 0 if there is nothing to draw
// or particles are switched off for debugging.
int TParticleSynthSlayerInterface::Render(TVector& center, float radius, TParticleRenderAttributes& attributes, IInstance* piInstance, const TMatrix4& tmWorldToCamera, const TMatrix4& tmObject, unsigned short renderList) // FUNCTION: SHH 0x10fe6be0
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

// Loads a particle texture by name. bUseDefault has no effect.
TResource<TRndTexture> TParticleSynthSlayerInterface::Texture_Precache(const char* pszTextureName, bool bUseDefault) // FUNCTION: SHH 0x10fe7630
{
	return TResource<TRndTexture>(ReadThroughTemplateCache(pszTextureName, RESOURCETYPE_TEXTURE, bUseDefault));
}


// Unlocks a texture in the resource manager, or frees it directly if there is no resource manager.
void TParticleSynthSlayerInterface::Texture_Uncache(TResource<TRndTexture>& hTexture) // FUNCTION: SHH 0x10fe7660
{
	if (IStandard->base.pIF->Res())
		IStandard->base.pIF->Res()->Unlock(hTexture.m_pResBase, false, false);
	else
		hTexture.Free(false);
}




// Returns the number of animation frames in a texture, or 0 if it is not loaded.
int TParticleSynthSlayerInterface::Texture_FrameCount(TResource<TRndTexture>& hndTexture) // FUNCTION: SHH 0x10fe76b0 // The texture accessor call reserves a different stack frame.
{
	if (hndTexture.IsPtrValid())
	{
		return hndTexture->NumFrames();
	}
	else
		return 0;
}


// Returns the width and height of a texture, or 0 for both if it is not loaded.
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





// Loads and locks a model file and returns a new model instance made from it. Returns an empty resource if the
// file cannot be loaded. The caller releases the instance with FreeMeshModelInst.
TResource<TRndModel> TParticleSynthSlayerInterface::AllocMeshModelInst(const TString& strFilename) // FUNCTION: SHH 0x10fe77a0
{
	TResource<TRndModel> pModel;
	bool lowresMesh = false;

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

	// Nothing reads the flag; both builds still store false here.
	lowresMesh = false;




	return pModel;
}






// Frees a model instance and unlocks the model it was made from.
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






// Returns the number of meshes in a model.
int TParticleSynthSlayerInterface::QueryMeshCount(TResource<TRndModel>& pRndModel) const // FUNCTION: SHH 0x10fe7a20 // The resource assertion and inline model accessor frame still differ.
{


	ASSERTMSG(pRndModel.IsPtrValid(), TString("Invalid pRndModel."));

	return pRndModel->GetNumMeshes();
}




// Returns the name of a mesh in a model. The index is not checked here.
const char* TParticleSynthSlayerInterface::QueryMeshName(TResource<TRndModel>& pRndModel, int idx) const // FUNCTION: SHH 0x10fe7b30
{


	ASSERTMSG(pRndModel.IsPtrValid(), TString("Invalid pRndModel."));

	return pRndModel->GetMesh(static_cast<unsigned short>(idx))->GetName();
}




// Returns the number of blend shapes in a model, or 0 if it has none.
int TParticleSynthSlayerInterface::QueryBlendShapeCount(TResource<TRndModel>& pRndModel) const // FUNCTION: SHH 0x10fe7c50
{


	ASSERTMSG(pRndModel.IsPtrValid(), TString("Invalid pRndModel."));

	const TRndBlendShapeData* pBlendShapeData = pRndModel->GetBlendShapeData();
	if (pBlendShapeData)
		return pBlendShapeData->m_numBlendShapes;
	return 0;
}





// Returns the name of a blend shape, or null if the model has no blend shapes.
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



































// FUNCTION: SHH 0x10fe9e50 ?SetData@TRndImmStreamAPI@@QAEXPAX@Z
// FUNCTION: SHH 0x10fe9ed0 ?Set@TParticleStream@@QAEXABUTParticle@@@Z
// FUNCTION: SHH 0x10fea090 ?SetBits@TRndSMData@@AAEXI@Z
