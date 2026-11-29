#include "rndParticleSynthImplement.h"
#include "../../../StdGlobal/EGInterface.h"
#include "StdMemory.h"
#include "StdSimple.h"
#include "../material/RndTexture.h"

#include "StdDynArray.hpp"

namespace { enum { TEMPLATE_CACHE_DIVISOR = 1009 }; }

// GLOBAL: SHH 0x11dfc824
TRndParticleGroup* TParticleSynthSlayerInterface::s_particleGroup;
#include "../Geometry/RndModel.h"
#include "StdAssert.h"
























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



TResource<TFXGroupTemplate> TParticleSynthSlayerInterface::Group_Lock(const char* pszGroupName) // STUB: SHH 0x10fe52a0 // Resource-handle return temporaries occupy different stack slots.
{

	TResource_Base* pResource = ReadThroughTemplateCache(pszGroupName, RESOURCETYPE_PARTICLE_GROUP, true);
	TResource<TFXGroupTemplate> pGroup(pResource);
	return pGroup;
}

bool TParticleSynthSlayerInterface::Group_IsLocked(const char* pszGroupName) // STUB: SHH 0x10fe52e0 // The cache lookup instruction sequence agrees apart from the receiver frame allocation.
{
	char lookupName[256];

	StrCpy(lookupName, IStandard->base.pIF->Res()->QueryResourceTypeExtension(RESOURCETYPE_PARTICLE_GROUP));
	StrCat(lookupName, pszGroupName);

	return m_hCachedTemplates.Find(TString::GetBetterHash(lookupName)) != 0;
}



// STUB: SHH 0x10fe5360 // The PC resource manager's global precache flag still needs its owning layout.


































// STUB: SHH 0x10fe55a0 // The particle material, instance geometry and stream submission path is unrecovered.




















































































































































































































































int TParticleSynthSlayerInterface::Render(const TParticlePage* pList, TParticleRenderAttributes& attributes, IInstance* piInstance, const TMatrix4& tmWorldToCamera, const TMatrix4& tmObject, unsigned short renderList, bool bWireframe) // FUNCTION: SHH 0x10fe6bd0
{
	return 0;
}








// STUB: SHH 0x10fe6be0 // The immediate sphere material and vertex submission path is unrecovered.

























































































































































TResource<TRndTexture> TParticleSynthSlayerInterface::Texture_Precache(const char* pszTextureName, bool bUseDefault) // FUNCTION: SHH 0x10fe7630
{
	return TResource<TRndTexture>(ReadThroughTemplateCache(pszTextureName, RESOURCETYPE_TEXTURE, bUseDefault));
}



void TParticleSynthSlayerInterface::Texture_Uncache(TResource<TRndTexture>& hTexture) // STUB: SHH 0x10fe7660 // The unlock path has a different inlined resource-manager frame.
{
	if (IStandard->base.pIF->Res())
		IStandard->base.pIF->Res()->Unlock(hTexture.m_pResBase, false, false);
	else
		hTexture.Free(false);
}





int TParticleSynthSlayerInterface::Texture_FrameCount(TResource<TRndTexture>& hndTexture) // STUB: SHH 0x10fe76b0 // The texture accessor call reserves a different stack frame.
{
	if (hndTexture.IsPtrValid())
	{
		return hndTexture->NumFrames();
	}
	else
		return 0;
}



void TParticleSynthSlayerInterface::Texture_GetSize(TResource<TRndTexture>& hndTexture, int& nWidth, int& nHeight) // STUB: SHH 0x10fe7710 // The width and height accessor calls reserve different stack slots.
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
	pTemplate.m_pResBase = IStandard->base.pIF->Res()->PreCache(TIDString(resName.GetFile(REMOVE_EXT)), RESOURCETYPE_MODEL, flags);
	IStandard->base.pIF->Res()->Lock(pTemplate.m_pResBase, 0);

	if (pTemplate.IsPtrValid())
	{
		pModel.Allocate(RESOURCETYPE_MODEL);
		pModel->CreateFromTemplate(pTemplate, 0);
	}
	return pModel;
}













void TParticleSynthSlayerInterface::FreeMeshModelInst(TResource<TRndModel>& pRndModel) // STUB: SHH 0x10fe78e0 // The model resource assertion and template release stack layout still differ.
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







int TParticleSynthSlayerInterface::QueryMeshCount(TResource<TRndModel>& pRndModel) const // STUB: SHH 0x10fe7a20 // The resource assertion and inline model accessor frame still differ.
{


	ASSERTMSG(pRndModel.IsPtrValid(), TString("Invalid pRndModel."));

	return pRndModel->GetNumMeshes();
}





const char* TParticleSynthSlayerInterface::QueryMeshName(TResource<TRndModel>& pRndModel, int idx) const // STUB: SHH 0x10fe7b30 // The model resource assertion and nested mesh accessor frame still differ.
{


	ASSERTMSG(pRndModel.IsPtrValid(), TString("Invalid pRndModel."));

	return pRndModel->GetMesh(static_cast<unsigned short>(idx))->GetName();
}





int TParticleSynthSlayerInterface::QueryBlendShapeCount(TResource<TRndModel>& pRndModel) const // STUB: SHH 0x10fe7c50 // Blend-shape pointer lookup and the accessor temporary still differ.
{


	ASSERTMSG(pRndModel.IsPtrValid(), TString("Invalid pRndModel."));

	const TRndBlendShapeData* pBlendShapeData = pRndModel->m_pBlendShapeData;
	if (pBlendShapeData)
		return pBlendShapeData->m_numBlendShapes;
	return 0;
}






const char* TParticleSynthSlayerInterface::QueryBlendShapeName(TResource<TRndModel>& pRndModel, int idx) const // STUB: SHH 0x10fe7d70 // The blend-shape accessor and diagnostic frame still differ.
{


	ASSERTMSG(pRndModel.IsPtrValid(), TString("Invalid pRndModel."));

	const TRndBlendShapeData* pBlendShapeData = pRndModel->m_pBlendShapeData;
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
// STUB: SHH 0x10fe99e0 // The relevant class lifetime path has yet to emit this deleting destructor. ??_ETRndVisualHintQueue@@UAEPAXI@Z
// STUB: SHH 0x10fe9ae0 // The relevant class lifetime path has yet to emit this deleting destructor. ??_GTRndRenderable@@UAEPAXI@Z
// STUB: SHH 0x10fe9d50 // The relevant class lifetime path has yet to emit this deleting destructor. ??_ETRndStaticRenderable@@UAEPAXI@Z
// STUB: SHH 0x10fe9d90 // The definition or original call that emits this symbol is unrecovered. ??1TRndStaticRenderable@@UAE@XZ
// STUB: SHH 0x10fe9db0 // The relevant class lifetime path has yet to emit this deleting destructor. ??_ETRndDynamicRenderable@@UAEPAXI@Z
// STUB: SHH 0x10fe9df0 // The definition or original call that emits this symbol is unrecovered. ??1TRndDynamicRenderable@@UAE@XZ
// STUB: SHH 0x10fe9e20 // The relevant class lifetime path has yet to emit this deleting destructor. ??_ETRndInstancedImmGeometry@@UAEPAXI@Z

// STUB: SHH 0x10fe8c50 // The original instanced immediate geometry construction path is missing. ??0TRndInstancedImmGeometry@@QAE@XZ
// STUB: SHH 0x10fe8d50 // The shared TRndRenderable implementation has no emitting call or vtable reference in this object. ?MapUnloadCleanup@TRndRenderable@@UAEXXZ
// STUB: SHH 0x10fe8da0 // The shared TRndRenderable implementation has no emitting call or vtable reference in this object. ?AddVisualHintToMaterial@TRndRenderable@@UAEXABU?$TResource@UTRndMaterial@@@@PAUTRndVisualHint@@@Z
// STUB: SHH 0x10fe8df0 // The shared TRndRenderable implementation has no emitting call or vtable reference in this object. ?RemoveVisualHintFromMaterial@TRndRenderable@@UAEXABU?$TResource@UTRndMaterial@@@@W4eRndVisualHintType@@@Z
// STUB: SHH 0x10fe8e40 // The shared TRndVisualHintQueue implementation has no emitting call or vtable reference in this object. ?Clean@TRndVisualHintQueue@@QAEXXZ
// STUB: SHH 0x10fe8f10 // The shared TRndRenderable implementation has no emitting call or vtable reference in this object. ?GetBlendShapeMapper@TRndRenderable@@UBEPBUTRndBlendShapeMapper@@XZ
// STUB: SHH 0x10fe8f20 // The shared TRndRenderable implementation has no emitting call or vtable reference in this object. ?SetReflectionPlane@TRndRenderable@@UAEXPAUTRndReflectionPlane@@@Z
// STUB: SHH 0x10fe8f40 // The shared TRndRenderable implementation has no emitting call or vtable reference in this object. ?AddAndRemoveStateFlag@TRndRenderable@@UAEXIII@Z
// STUB: SHH 0x10fe8fa0 // The shared TRndRenderable implementation has no emitting call or vtable reference in this object. ?AddStateFlag@TRndRenderable@@UAEXII@Z
// STUB: SHH 0x10fe8fe0 // The shared TRndRenderable implementation has no emitting call or vtable reference in this object. ?RemoveStateFlag@TRndRenderable@@UAEXII@Z
// STUB: SHH 0x10fe9020 // The shared TRndRenderable implementation has no emitting call or vtable reference in this object. ?SetVisibilityForNormalCameras@TRndRenderable@@UAEX_N@Z
// STUB: SHH 0x10fe9030 // The shared TRndRenderable implementation has no emitting call or vtable reference in this object. ?SetVisibilityForReflectionCameras@TRndRenderable@@UAEX_N@Z
// STUB: SHH 0x10fe9040 // The shared TRndRenderable implementation has no emitting call or vtable reference in this object. ?Record@TRndRenderable@@UAEXXZ
// STUB: SHH 0x10fe9050 // The shared TRndRenderable implementation has no emitting call or vtable reference in this object. ?ClearTemporaryFlags@TRndRenderable@@UAEXXZ
// STUB: SHH 0x10fe90b0 // The shared TRndRenderable implementation has no emitting call or vtable reference in this object. ?SetAsCharacter@TRndRenderable@@UAEXXZ
// STUB: SHH 0x10fe90e0 // The shared TRndRenderable implementation has no emitting call or vtable reference in this object. ?IsCurrentlyVisibleToCamera@TRndRenderable@@UBE_NXZ
// STUB: SHH 0x10fe90f0 // The shared TRndRenderable implementation has no emitting call or vtable reference in this object. ?MarkForDeletion@TRndRenderable@@UAEXXZ
// STUB: SHH 0x10fe9100 // The shared TRndStaticRenderable implementation has no emitting call or vtable reference in this object. ?CalculateLODAndBlendScale@TRndStaticRenderable@@UAEXABUTMatrix4@@M@Z
// STUB: SHH 0x10fe9110 // The shared TRndStaticRenderable implementation has no emitting call or vtable reference in this object. ?ClearSceneManagementFlags@TRndStaticRenderable@@UAEXXZ
// STUB: SHH 0x10fe9160 // The shared TRndStaticRenderable implementation has no emitting call or vtable reference in this object. ?GetLightReceiverExclusionFlags@TRndStaticRenderable@@UAEPBUTRndSMData@@XZ
// STUB: SHH 0x10fe9170 // The shared TRndStaticRenderable implementation has no emitting call or vtable reference in this object. ?GetShadowCasterExclusionFlags@TRndStaticRenderable@@UAEPBUTRndSMData@@XZ
// STUB: SHH 0x10fe9180 // The definition or original call that emits this symbol is unrecovered. ??0TRndDynamicRenderable@@QAE@XZ
// STUB: SHH 0x10fe9380 // The shared TRndRenderable implementation has no emitting call or vtable reference in this object. ?Render@TRndRenderable@@UAEXXZ
// STUB: SHH 0x10fe9390 // The shared TRndRenderable implementation has no emitting call or vtable reference in this object. ?PrepareRender@TRndRenderable@@UAEXXZ
// STUB: SHH 0x10fe93a0 // The shared TRndRenderable implementation has no emitting call or vtable reference in this object. ?SynchronizeForMultiThreading@TRndRenderable@@UAEXXZ
// STUB: SHH 0x10fe93b0 // The definition or original call that emits this symbol is unrecovered. ??0TRndStaticRenderable@@QAE@XZ
// STUB: SHH 0x10fe9610 // The definition or original call that emits this symbol is unrecovered. ??0TRndRenderable@@QAE@XZ
// STUB: SHH 0x10fe9880 // The definition or original call that emits this symbol is unrecovered. ??0TRndVisualHintManager@@QAE@XZ
// STUB: SHH 0x10fe9920 // The definition or original call that emits this symbol is unrecovered. ??0TRndVisualHintQueue@@QAE@XZ
// STUB: SHH 0x10fe9990 // The definition or original call that emits this symbol is unrecovered. ??1TRndVisualHintQueue@@UAE@XZ
// STUB: SHH 0x10fe9a50 // The definition or original call that emits this symbol is unrecovered. ??1TRndVisualHintManager@@QAE@XZ
// STUB: SHH 0x10fe9b20 // The definition or original call that emits this symbol is unrecovered. ??1TRndRenderable@@UAE@XZ
// STUB: SHH 0x10fe9c50 // The shared TRndRenderable implementation has no emitting call or vtable reference in this object. ?VisualHintSanityCheck@TRndRenderable@@QAEXXZ
// STUB: SHH 0x10fe9e10 // The instanced immediate geometry lifetime path does not emit this symbol. ??3TRndInstancedImmGeometry@@SAXPAX@Z
// STUB: SHH 0x10fe9e50 // The immediate stream data assertion and copy helper still need their owning implementation. ?SetData@TRndImmStreamAPI@@QAEXPAX@Z
// STUB: SHH 0x10fe9ed0 // The particle stream packing helper and its emitting render call are unrecovered. ?Set@TParticleStream@@QAEXABUTParticle@@@Z
// STUB: SHH 0x10fea090 // The scene-mask setter needs an emitting constructor in this object. ?SetBits@TRndSMData@@AAEXI@Z
