#include "RndMaterial_ReflCubeNormalMapWithBRDF.h"
#include "../../../Standard/StdMem_Track.h"
#include "RndMaterialShaders_DX9.hpp"


// STUB: SHH 0x110cd310 ?ProcessVisualHints@TRndMaterial_ReflCubeNormalMapWithBRDF@@AAEXPAUTRndRenderable@@AA_NAAI211@Z // DX9 visual-hint payloads and their state setters need typed reconstruction.















TRndMaterial_ReflCubeNormalMapWithBRDF::TRndMaterial_ReflCubeNormalMapWithBRDF() // FUNCTION: SHH 0x110cb3c0
{
	m_type = RND_MATERIAL_REFLCUBENORMALMAPWITHBRDF;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	m_diffuseMultiplier.r = m_diffuseMultiplier.g = m_diffuseMultiplier.b = m_diffuseMultiplier.a = 1.0f;
	m_specularMultiplier.r = m_specularMultiplier.g = m_specularMultiplier.b = m_specularMultiplier.a = 1.0f;
	m_normalMapScale = 1.0f;
	m_parallaxScale = 1.0f;
	m_bUseDynamicCubemaps = false;


}



TRndMaterial_ReflCubeNormalMapWithBRDF::~TRndMaterial_ReflCubeNormalMapWithBRDF() // FUNCTION: SHH 0x110cb530
{

}



void TRndMaterial_ReflCubeNormalMapWithBRDF::LoadShaders() // FUNCTION: SHH 0x110cb550
{
	LoadMaterialShaders("M_RCNMWBRDF");
}




void TRndMaterial_ReflCubeNormalMapWithBRDF::UnloadShaders() // FUNCTION: SHH 0x110cc100
{
	UnloadMaterialShaders();
}



void TRndMaterial_ReflCubeNormalMapWithBRDF::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x110cc300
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
	m_cubeMultiplier = TRndColorConvert(pData);
	pData += 4;
	m_normalMapScale = *pData++;
	m_parallaxScale = *pData++;

	if (m_classVersion > 1)
		m_bUseDynamicCubemaps = *reinterpret_cast<const bool*>(pData);

	delete[] static_cast<char*>(pParameterBlock);
}








// STUB: SHH 0x110cc510 ?Enable@TRndMaterial_ReflCubeNormalMapWithBRDF@@UAEXXZ // Needs the DX9 shader-constant and texture-state helpers.


























































void TRndMaterial_ReflCubeNormalMapWithBRDF::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110cc9d0
{
	AttachCommonToRenderable(pRenderable);
}




void TRndMaterial_ReflCubeNormalMapWithBRDF::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110cc9f0
{

}










// STUB: SHH 0x110cca00 ?Render@TRndMaterial_ReflCubeNormalMapWithBRDF@@UAEXPAUTRndRenderable@@@Z // Needs the dynamic cubemap and texture resource accessors.



























































// FUNCTION: SHH 0x110cd2d0 ??_ETRndMaterial_ReflCubeNormalMapWithBRDF@@UAEPAXI@Z

// FUNCTION: SHH 0x110cb570 static LoadMaterialShaders
// FUNCTION: SHH 0x110cc110 static UnloadMaterialShaders
