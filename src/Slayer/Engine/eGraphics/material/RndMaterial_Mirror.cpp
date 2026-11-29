#include "RndMaterial_Mirror.h"
#include "../../../Standard/StdMem_Track.h"
#include "RndMaterialShaders_DX9.hpp"


// STUB: SHH 0x110b89a0 ?ProcessVisualHints@TRndMaterial_Mirror@@AAEXPAUTRndRenderable@@AA_NAAI211@Z // DX9 visual-hint payloads and their state setters need typed reconstruction.













TRndMaterial_Mirror::TRndMaterial_Mirror() // FUNCTION: SHH 0x110b6c30
{
	m_type = RND_MATERIAL_MIRROR;
	m_subTypeID = 0;
	m_name = EnumToString(m_type);
	m_diffuseMultiplier.r = m_diffuseMultiplier.g = m_diffuseMultiplier.b = m_diffuseMultiplier.a = 1.0f;
	m_normalMapScale = 1.0f;
	m_contrastPower = 1.0f;
	m_contrastScale = 1.0f;
	m_contrastFresnel = 0.0f;
	m_blurScale = 0.0f;
	m_blurFresnel = 0.0f;


}



TRndMaterial_Mirror::~TRndMaterial_Mirror() // FUNCTION: SHH 0x110b6d90
{

}



void TRndMaterial_Mirror::LoadShaders() // FUNCTION: SHH 0x110b6db0
{
	LoadMaterialShaders("M_MIRROR");
}




void TRndMaterial_Mirror::UnloadShaders() // FUNCTION: SHH 0x110b7960
{
	UnloadMaterialShaders();
}



void TRndMaterial_Mirror::LoadFromArchive(TArchive& archive, bool ignoreTextures) // FUNCTION: SHH 0x110b7b60
{

	TRndMaterial::LoadFromArchive(archive, ignoreTextures);

	void* pParameterBlock = LoadParameterBlockFromArchive(archive);
	const float* pData = static_cast<const float*>(pParameterBlock);

	m_diffuseMultiplier = TRndColorConvert(pData);
	m_diffuseMultiplier.a = 1.0f;
	pData += 4;
	m_normalMapScale = *pData++;
	m_contrastPower = *pData++;
	m_contrastScale = *pData++;
	m_contrastFresnel = *pData++;
	m_blurScale = *pData++;
	m_blurFresnel = *pData++;

	delete[] static_cast<char*>(pParameterBlock);
}










// STUB: SHH 0x110b7ce0 ?Enable@TRndMaterial_Mirror@@UAEXXZ // Needs the DX9 shader-constant and texture-state helpers.

























































void TRndMaterial_Mirror::AttachToRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110b8110
{
	AttachCommonToRenderable(pRenderable);
}




void TRndMaterial_Mirror::DetachFromRenderable(TRndRenderable* pRenderable) // FUNCTION: SHH 0x110b8130
{

}










// STUB: SHH 0x110b8140 ?Render@TRndMaterial_Mirror@@UAEXPAUTRndRenderable@@@Z // Needs the reflection-plane texture and current render target accessors.

























































// FUNCTION: SHH 0x110b8960 ??_ETRndMaterial_Mirror@@UAEPAXI@Z

// FUNCTION: SHH 0x110b6dd0 static LoadMaterialShaders
// FUNCTION: SHH 0x110b7970 static UnloadMaterialShaders
