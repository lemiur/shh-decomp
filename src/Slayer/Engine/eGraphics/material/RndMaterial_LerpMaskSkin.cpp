#include "RndMaterial_LerpMaskSkin.h"
#include "../../../Standard/StdMem_Track.h"
#include "RndMaterialShaders_DX9.hpp"
#include "../Geometry/RndRenderable.h"
#include "../platform_specific/dx9/RndDriver_DX9.hpp"
#include "RndMaterial.hpp"














TRndMaterial_LerpMaskSkin::TRndMaterial_LerpMaskSkin() // FUNCTION: SHH 0x110aaed0
{
	m_type = RND_MATERIAL_LERPMASKSKIN;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	for (unsigned int i = 0; i < 2; ++i)
	{
		m_diffuseMultiplier[i].r = m_diffuseMultiplier[i].g = m_diffuseMultiplier[i].b = m_diffuseMultiplier[i].a = 1.0f;
		m_specularMultiplier[i].r = m_specularMultiplier[i].g = m_specularMultiplier[i].b = m_specularMultiplier[i].a = 1.0f;
		m_parallaxScale[i] = 1.0f;
		m_normalMapScale[i] = 1.0f;
		m_subsurfaceColor[i].r = m_subsurfaceColor[i].g = m_subsurfaceColor[i].b = 0.0f;
		m_subsurfaceColor[i].a = 1.0f;
		m_subsurfaceWidth[i] = 0.0f;
		m_rimPower[i] = 1.0f;
		m_rimMagnitude[i] = 0.0f;
		m_subsurfacePowers[i] = 1.0f;
		m_transmissionColor[i].r = m_transmissionColor[i].g = m_transmissionColor[i].b = m_transmissionColor[i].a = 1.0f;
		m_rimColor[i].r = m_rimColor[i].g = m_rimColor[i].b = m_rimColor[i].a = 1.0f;
	}
	m_shadowBiasFade[0] = 0.0f;
	m_shadowBiasFade[1] = 0.0f;
	m_textureReadMask.r = m_textureReadMask.g = m_textureReadMask.b = 0.0f;
	m_textureReadMask.a = 1.0f;
	m_bruiseColor.r = m_bruiseColor.g = m_bruiseColor.b = 0.0f;
	m_bruiseColor.a = 1.0f;
	m_textureReadMaskWasHinted = false;
}

















TRndMaterial_LerpMaskSkin::~TRndMaterial_LerpMaskSkin() // FUNCTION: SHH 0x110ab2f0
{
}

void TRndMaterial_LerpMaskSkin::LoadShaders() // FUNCTION: SHH 0x110ab310
{
	LOAD_MASK_MATERIAL_SHADERS("M_LMASKSKIN", "M_LMASKSKIN_S", "M_LMASKSKIN_ZPP");
}










void TRndMaterial_LerpMaskSkin::UnloadShaders() // FUNCTION: SHH 0x110ac140
{
	UnloadMaterialShaders();
}



void TRndMaterial_LerpMaskSkin::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x110ac340
{

	TRndMaterial::LoadFromArchive(archive, ignoreTextures);

	const unsigned char* block = static_cast<const unsigned char*>(LoadParameterBlockFromArchive(archive));
	const unsigned char* runner = block;

	for (int i = 0; i < 2; ++i)
	{
		m_diffuseMultiplier[i] = TRndColorConvert(reinterpret_cast<const float*>(runner));
		m_diffuseMultiplier[i].a = 1.0f;
		runner += sizeof(TRndColor);
		m_specularMultiplier[i] = TRndColorConvert(reinterpret_cast<const float*>(runner));
		m_specularMultiplier[i].a = 1.0f;
		runner += sizeof(TRndColor);
		m_normalMapScale[i] = *reinterpret_cast<const float*>(runner);
		runner += sizeof(float);
		m_parallaxScale[i] = *reinterpret_cast<const float*>(runner);
		runner += sizeof(float);
	}

	m_textureReadMask = TRndColorConvert(reinterpret_cast<const float*>(runner));
	runner += sizeof(TRndColor);
	m_bruiseColor = TRndColorConvert(reinterpret_cast<const float*>(runner));
	runner += sizeof(TRndColor);

	for (int i = 0; i < 2; ++i)
	{
		m_specularPower[i] = *reinterpret_cast<const float*>(runner);
		runner += sizeof(float);
		m_subsurfaceColor[i] = TRndColorConvert(reinterpret_cast<const float*>(runner));
		runner += sizeof(TRndColor);
		m_subsurfaceWidth[i] = *reinterpret_cast<const float*>(runner);
		runner += sizeof(float);
		m_rimPower[i] = *reinterpret_cast<const float*>(runner);
		runner += sizeof(float);
		m_rimMagnitude[i] = *reinterpret_cast<const float*>(runner);
		runner += sizeof(float);
		m_subsurfacePowers[i] = *reinterpret_cast<const float*>(runner);
		runner += sizeof(float);
		m_transmissionColor[i] = TRndColorConvert(reinterpret_cast<const float*>(runner));
		runner += sizeof(TRndColor);
	}

	if (m_classVersion >= 2)
	{
		m_rimColor[0] = TRndColorConvert(reinterpret_cast<const float*>(runner));
		runner += sizeof(TRndColor);
		m_rimColor[1] = TRndColorConvert(reinterpret_cast<const float*>(runner));
		runner += sizeof(TRndColor);
	}

	if (m_classVersion >= 3)
	{
		m_shadowBiasFade[0] = *reinterpret_cast<const float*>(runner);
		runner += sizeof(float);
		m_shadowBiasFade[1] = *reinterpret_cast<const float*>(runner);
		runner += sizeof(float);
	}

	// The PC build applies these defaults even after reading version 3 values.
	m_shadowBiasFade[0] = 6.0f;
	m_shadowBiasFade[1] = 6.0f;

	if (m_specularPower[0] < 0.5)
		m_specularPower[0] = 0.5f;
	if (m_specularPower[1] < 0.5)
		m_specularPower[1] = 0.5f;
	if (m_subsurfacePowers[0] < 0.5)
		m_subsurfacePowers[0] = 0.5f;
	if (m_subsurfacePowers[1] < 0.5)
		m_subsurfacePowers[1] = 0.5f;
	if (m_rimPower[0] < 0.5)
		m_rimPower[0] = 0.5f;
	if (m_rimPower[1] < 0.5)
		m_rimPower[1] = 0.5f;

	m_diffuseMultiplier[1].r -= m_diffuseMultiplier[0].r;
	m_diffuseMultiplier[1].g -= m_diffuseMultiplier[0].g;
	m_diffuseMultiplier[1].b -= m_diffuseMultiplier[0].b;
	m_specularMultiplier[1].r -= m_specularMultiplier[0].r;
	m_specularMultiplier[1].g -= m_specularMultiplier[0].g;
	m_specularMultiplier[1].b -= m_specularMultiplier[0].b;
	m_parallaxScale[1] -= m_parallaxScale[0];
	m_specularPower[1] -= m_specularPower[0];
	m_subsurfaceColor[1].r -= m_subsurfaceColor[0].r;
	m_subsurfaceColor[1].g -= m_subsurfaceColor[0].g;
	m_subsurfaceColor[1].b -= m_subsurfaceColor[0].b;
	m_subsurfaceColor[1].a -= m_subsurfaceColor[0].a;
	m_subsurfaceWidth[1] -= m_subsurfaceWidth[0];
	m_rimPower[1] -= m_rimPower[0];
	m_rimMagnitude[1] -= m_rimMagnitude[0];
	m_subsurfacePowers[1] -= m_subsurfacePowers[0];
	m_transmissionColor[1].r -= m_transmissionColor[0].r;
	m_transmissionColor[1].g -= m_transmissionColor[0].g;
	m_transmissionColor[1].b -= m_transmissionColor[0].b;
	m_transmissionColor[1].a -= m_transmissionColor[0].a;
	m_rimColor[1].r -= m_rimColor[0].r;
	m_rimColor[1].g -= m_rimColor[0].g;
	m_rimColor[1].b -= m_rimColor[0].b;
	m_rimColor[1].a -= m_rimColor[0].a;

	delete[] reinterpret_cast<const char*>(block);
}




























































































































void TRndMaterial_LerpMaskSkin::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110adad0
{
	AttachCommonToRenderable(pRenderable);
}




void TRndMaterial_LerpMaskSkin::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110adaf0
{
}




































































void TRndMaterial_LerpMaskSkin::Render(TRndRenderable* pRenderable) // STUB: SHH 0x110adb00 // The inline shadow-pass helper must be recovered to reproduce the caller frame.
{
	const TRndRenderableType renderableType = pRenderable->GetRenderableType();
	const TRndMode mode = TRndDriver::GetRenderMode();

	bool bUseSunlight = false;
	unsigned int numProjectors = 0;
	unsigned int numPerPixels = 0;
	bool bUseLightmaps = false;
	bool bLightAsStatic = false;

	if (mode == RND_MODE_NORMAL)
	{
		ProcessVisualHints(pRenderable, bUseSunlight, numProjectors, numPerPixels, bUseLightmaps, bLightAsStatic);
		PrepareForLightmapping(pRenderable, renderableType, bUseLightmaps);
	}
	else if (mode == RND_MODE_ZPREPASS_ALPHA || mode == RND_MODE_SHADOWMAP_ALPHA || mode == RND_MODE_SHADOWMAP_ALPHA_DYNAMIC)
	{
		ProcessVisualHintsShadowPass(pRenderable);
	}

	bool bDisableLighting = false;
	if (ApplyDebugHints(pRenderable, bDisableLighting))
	{
		ApplyDebugLighting(bDisableLighting, MATERIAL_PS_AMBIENT_TINT_AND_LERP, MATERIAL_PS_AMBIENT_ADD,
			bUseSunlight, numProjectors, numPerPixels);

		const TRndMaterialGeomHint geomMode = ObjectMode(pRenderable);
		SetMaterialShaders(mode, geomMode, bUseSunlight, numProjectors, numPerPixels, bUseLightmaps, bLightAsStatic);

		CommonRender(pRenderable, MATERIAL_VS_WORLD_VIEW_PROJ, MATERIAL_VS_WORLD,
			MATERIAL_VS_SKINNING, MATERIAL_VS_FOG);
		pRenderable->Render();
	}

	ResetDebugHints(pRenderable);
	m_textureReadMaskWasHinted = false;
}

// STUB: SHH 0x110ad0a0 ?Enable@TRndMaterial_LerpMaskSkin@@UAEXXZ // EnableCommon and the inline state setters need their retail public declarations.
// FUNCTION: SHH 0x110ae8d0 ??_ETRndMaterial_LerpMaskSkin@@UAEPAXI@Z
// STUB: SHH 0x110ae910 ?ProcessVisualHints@TRndMaterial_LerpMaskSkin@@AAEXPAUTRndRenderable@@AA_NAAI211@Z // The shared DX9 dispatch needs typed light, tint, and texture hint payloads and state setters.
// STUB: SHH 0x110b0030 ?ProcessVisualHintsShadowPass@TRndMaterial_LerpMaskSkin@@AAEXPAUTRndRenderable@@@Z // The mask needs the retail SetTexture2D declaration and inline resource getter.
// FUNCTION: SHH 0x110ab5b0 static LoadMaterialShaders
// FUNCTION: SHH 0x110ac150 static UnloadMaterialShaders
// FUNCTION: SHH 0x110adc60 static SetMaterialShaders
