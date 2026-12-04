#include "../../system/RndShadowMapResource.h"
#include "../../material/RndTexture.h"
#include "../../system/RndMemory.h"

























// GLOBAL: SHH 0x11e89fa4
static TRndTexture* s_pRotatedNoiseKernel;














void TRndShadowMapResource::Create(unsigned int numTextures, unsigned short width, unsigned short height) // STUB: SHH 0x11171f50
{
	// Pending the shadow map pool and texture budget setup.

































}


void TRndShadowMapResource::Init(unsigned int numAtlasGrids, unsigned int maxWidth, unsigned int maxHeight) // STUB: SHH 0x11172060
{
	// Pending initialization of the DX9 shadow resources.
















































































































































































































}


void TRndShadowMapResource::CreateSunAtlasBufferData(unsigned int numSegments, TVector4* pSegments, TVector4* pSegmentsClamp) // STUB: SHH 0x11172150
{
	// Pending the platform-specific atlas texture properties.






























}


void TRndShadowMapResource::UpdateStaticAtlasScaleAndOffset(unsigned int numSegments, TVector4* pSegments, TVector4* pSegmentsClamp, const TVector4& scaleAndOffset, const TVector4& zScaleOffsetCam, const TVector4& zScaleOffsetWorld) // STUB: SHH 0x11172240
{
	// Pending the atlas segment output and clamp transforms.

































}


void TRndShadowMapResource::ShutDown() // STUB: SHH 0x11172330
{
	// Pending release of the shared DX9 shadow resources.























}


TRndShadowMap* TRndShadowMapResource::Allocate(bool bIsRenderTarget) // STUB: SHH 0x11172380
{
	// Pending allocation and setup of the texture and stencil resources.
	return 0;







































}


bool TRndShadowMapResource::Allocate(TRndShadowMapCache& shadowMapData, unsigned int updateFlags, bool bIsRenderTarget) // STUB: SHH 0x111724d0
{
	// Pending shadow cache and update-flag handling.
	return false;


















































}


void TRndShadowMapResource::Destroy() // STUB: SHH 0x111725d0
{
	// Pending pool iteration and shadow resource cleanup.











}



void TRndShadowMapResource::Free(TRndShadowMapCache& shadowMapData, const bool bDeleteTexture) // STUB: SHH 0x11172650
{
	// Pending the cache release and texture lifetime rules.





























}


TRndTexture* TRndShadowMapResource::GetSunAtlasBuffer() // FUNCTION: SHH 0x11172710
{
	return 0;
}


TRndTexture* TRndShadowMapResource::GetSunAtlasBufferData() // FUNCTION: SHH 0x11172720
{
	return 0;
}


TRndTexture* TRndShadowMapResource::GetRotatedNoiseKernel() // FUNCTION: SHH 0x11172730
{
	return s_pRotatedNoiseKernel;
}




void TRndShadowMap::CopyBuffer(TRndShadowMap* pBuffer, eRndSurfaceUsage destUsage, eRndSurfaceUsage srcUsage, TRectangle* pSrcArea, TRectangle* pDestArea) // FUNCTION: SHH 0x11172740
{
	// NOTE: The original checks for a null receiver.
	if (this != pBuffer && this && pBuffer && destUsage != srcUsage && m_texture && pBuffer->m_texture)

		m_texture->CopyBuffer(pBuffer->m_texture, pSrcArea, pDestArea);



}

// STUB: SHH 0x11173020 (no PDB evidence: ??0TRndSplat@@QAE@M@Z)

// STUB: SHH 0x111729b0 // Pending TRndStructPool<TRndShadowMap>::Delete.
// STUB: SHH 0x11172bb0 // Pending TRndStructPool<TRndShadowMap>::Alloc.
// STUB: SHH 0x11172c10 // Pending TRndStructPool<TRndShadowMap>::Free.
// STUB: SHH 0x11172de0 // Pending TRndStructPool<TRndShadowMap>::Reset.
// STUB: SHH 0x11172e80
template void TRndStructPool<TRndShadowMap>::Init(unsigned int, unsigned int);
