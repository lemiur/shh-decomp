#include "RndMaterial_Specular.h"
#include "../../../Standard/StdMem_Track.h"
#include "RndMaterialShaders_DX9.hpp"

#include "../Geometry/RndRenderable.h"
// STUB: SHH 0x110d61d0 ?ProcessVisualHints@TRndMaterial_Specular@@AAEXPAUTRndRenderable@@AA_NAAI211@Z // DX9 visual-hint payloads and their state setters need typed reconstruction.













TRndMaterial_Specular::TRndMaterial_Specular() // FUNCTION: SHH 0x110d45e0
{
	m_type = RND_MATERIAL_SPECULAR;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	m_diffuseMultiplier.r = m_diffuseMultiplier.g = m_diffuseMultiplier.b = m_diffuseMultiplier.a = 1.0f;
	m_specularMultiplier.r = m_specularMultiplier.g = m_specularMultiplier.b = m_specularMultiplier.a = 1.0f;
	m_parallaxScale = 1.0f;


}



TRndMaterial_Specular::~TRndMaterial_Specular() // FUNCTION: SHH 0x110d4730
{

}



void TRndMaterial_Specular::LoadShaders() // FUNCTION: SHH 0x110d4750
{
	LoadMaterialShaders("M_S");
}




void TRndMaterial_Specular::UnloadShaders() // FUNCTION: SHH 0x110d5300
{
	UnloadMaterialShaders();
}



void TRndMaterial_Specular::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x110d5500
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
	m_parallaxScale = *pData++;
	m_specularPower = *pData;

	delete[] static_cast<char*>(pParameterBlock);
}





// STUB: SHH 0x110d5680 ?Enable@TRndMaterial_Specular@@UAEXXZ // Needs the DX9 shader-constant and texture-state helpers.



















































void TRndMaterial_Specular::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110d59f0
{
	AttachCommonToRenderable(pRenderable);
}




void TRndMaterial_Specular::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110d5a10
{

}










void TRndMaterial_Specular::Render(TRndRenderable* pRenderable) // STUB: SHH 0x110d5a20 // Unrecovered locals in the PC render frame.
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

















// FUNCTION: SHH 0x110d6190 ??_GTRndMaterial_Specular@@UAEPAXI@Z

// FUNCTION: SHH 0x110d4770 static LoadMaterialShaders
// FUNCTION: SHH 0x110d5310 static UnloadMaterialShaders
// FUNCTION: SHH 0x110d5b30 static SetMaterialShaders
