#include "RndMaterial_DualNormalMap.h"
#include "../../../Standard/StdMem_Track.h"
#include "RndMaterialShaders_DX9.hpp"
#include "../Geometry/RndRenderable.h"
#include "../platform_specific/dx9/RndDriver_DX9.hpp"
#include "RndMaterial.hpp"
















TRndMaterial_DualNormalMap::TRndMaterial_DualNormalMap() // FUNCTION: SHH 0x11085ed0
{
	m_type = RND_MATERIAL_DUALNORMALMAP;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	m_diffuseMultiplier.r = m_diffuseMultiplier.g = m_diffuseMultiplier.b = m_diffuseMultiplier.a = 1.0f;
	m_specularMultiplier.r = m_specularMultiplier.g = m_specularMultiplier.b = m_specularMultiplier.a = 1.0f;
	m_normalMap1Scale = 1.0f;
	m_normalMap2Scale = 1.0f;
	m_parallaxScale = 1.0f;
}





TRndMaterial_DualNormalMap::~TRndMaterial_DualNormalMap() // FUNCTION: SHH 0x11086040
{
}




void TRndMaterial_DualNormalMap::LoadShaders() // FUNCTION: SHH 0x11086060
{
	LoadMaterialShaders("M_DNM");
}




void TRndMaterial_DualNormalMap::UnloadShaders() // FUNCTION: SHH 0x11086c10
{
	UnloadMaterialShaders();
}



void TRndMaterial_DualNormalMap::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x11086e10
{

	TRndMaterial::LoadFromArchive(archive, ignoreTextures);

	void* pParameterBlock = LoadParameterBlockFromArchive(archive);
	const float* pData = static_cast<const float*>(pParameterBlock);

	m_diffuseMultiplier = TRndColorConvert(pData);
	m_diffuseMultiplier.a = 1.0f;
	pData += 4;
	m_specularMultiplier = TRndColorConvert(pData);
	m_specularMultiplier.a = 1.0f;
	pData += 4;
	m_normalMap1Scale = *pData++;
	m_normalMap2Scale = *pData++;
	m_parallaxScale = *pData++;
	m_specularPower = *pData;

	delete[] static_cast<char*>(pParameterBlock);
}

































































void TRndMaterial_DualNormalMap::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110873e0
{
	AttachCommonToRenderable(pRenderable);
}




void TRndMaterial_DualNormalMap::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x11087400
{
}











void TRndMaterial_DualNormalMap::Render(TRndRenderable* pRenderable) // FUNCTION: SHH 0x11087410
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
}

// STUB: SHH 0x11086fd0 ?Enable@TRndMaterial_DualNormalMap@@UAEXXZ // EnableCommon and the inline state setters need their retail public declarations.
// FUNCTION: SHH 0x11087bc0 ??_GTRndMaterial_DualNormalMap@@UAEPAXI@Z
// STUB: SHH 0x11087c00 ?ProcessVisualHints@TRndMaterial_DualNormalMap@@AAEXPAUTRndRenderable@@AA_NAAI211@Z // The shared DX9 dispatch needs typed light, tint, and texture hint payloads and state setters.
// FUNCTION: SHH 0x11086080 static LoadMaterialShaders
// FUNCTION: SHH 0x11086c20 static UnloadMaterialShaders
// FUNCTION: SHH 0x11087520 static SetMaterialShaders
