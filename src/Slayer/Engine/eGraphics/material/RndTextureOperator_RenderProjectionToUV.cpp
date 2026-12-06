// include: c:\slayer\pc\slayer\engine\egraphics\material
#include <RndTextureOperator_RenderProjectionToUV.h>
#include "../platform_specific/dx9/RndShaderLib_DX9.h"
#include "../../../Standard/StdDynArray.hpp"
#include "../../../Standard/StdMem_Track.h"

const int TRndTextureOperator_OverrideModelRenderToTexture::NumberOfPossibleMappingChannels = 3;
TRndVShader* TRndTextureOperator_OverrideModelRenderToTexture::m_VertexShaderSkinned[3]; // GLOBAL: SHH 0x11dfef60
TRndVShader* TRndTextureOperator_OverrideModelRenderToTexture::m_VertexShaderUnskinned[3]; // GLOBAL: SHH 0x11dfef6c
TRndPShader* TRndTextureOperator_OverrideModelRenderToTexture::m_PixelShader; // GLOBAL: SHH 0x11dfef78
#include "../system/RndCameraState.hpp"
#include "../Scene/RndLight.hpp"
#include "../platform_specific/dx9/RndDriver_DX9.h"
#include <d3d9.h>







TRndTextureOperator_OverrideModelRenderToTexture::TRndTextureOperator_OverrideModelRenderToTexture()
	: m_Texture(0), m_ProjectionMatrix(true), m_Model(0), m_RenderTarget(0), m_BlendType(RND_FINALBLEND_ALPHA), m_MappingChannel(0) // FUNCTION: SHH 0x11076690
{
	LoadShaders();

	m_Type = RND_TEXTUREOPERATOR_OVERRIDERENDERMODELTOTEXTURE;

	m_TintColor.r = m_TintColor.g = m_TintColor.b = m_TintColor.a = 1.0f;
}

TRndTextureOperator_OverrideModelRenderToTexture::~TRndTextureOperator_OverrideModelRenderToTexture() // FUNCTION: SHH 0x110767c0
{
	UnloadShaders();
}

void TRndTextureOperator_OverrideModelRenderToTexture::LoadShaders() // FUNCTION: SHH 0x11076810
{
	m_VertexShaderUnskinned[0] = TRndShaderLib::GetVShaderByName("ProjToUV", "VS_NSKUV0");
	m_VertexShaderUnskinned[1] = TRndShaderLib::GetVShaderByName("ProjToUV", "VS_NSKUV1");
	m_VertexShaderUnskinned[2] = TRndShaderLib::GetVShaderByName("ProjToUV", "VS_NSKUV2");

	m_VertexShaderSkinned[0] = TRndShaderLib::GetVShaderByName("ProjToUV", "VS_SKUV0");
	m_VertexShaderSkinned[1] = TRndShaderLib::GetVShaderByName("ProjToUV", "VS_SKUV1");
	m_VertexShaderSkinned[2] = TRndShaderLib::GetVShaderByName("ProjToUV", "VS_SKUV2");

	m_PixelShader = TRndShaderLib::GetPShaderByName("ProjToUV", "PS_");
}

void TRndTextureOperator_OverrideModelRenderToTexture::UnloadShaders() // FUNCTION: SHH 0x110768c0
{
	for (int i = 0; i < NumberOfPossibleMappingChannels; ++i)
	{
		TRndShaderLib::ReleaseVShader(m_VertexShaderSkinned[i]);
		TRndShaderLib::ReleaseVShader(m_VertexShaderUnskinned[i]);
	}
	TRndShaderLib::ReleasePShader(m_PixelShader);
}

void TRndTextureOperator_OverrideModelRenderToTexture::UploadProjectionAttenuation() // FUNCTION: SHH 0x11076920
{
	static TRndProjectorLight light(true);

	float scale = -1.0 / (static_cast<double>(m_ProjectionFarClip) - m_ProjectionNearClip);
	float bias = 1.0 + static_cast<double>(scale) * m_ProjectionNearClip;

	const TMatrix4& matrix = TMatrix4(m_ProjectionMatrix);

	// The PC build calculates the attenuation coefficients without uploading them.
	float attenuation[4] =
	{
		matrix.rx.z * static_cast<double>(scale),
		matrix.ry.z * static_cast<double>(scale),
		matrix.rz.z * static_cast<double>(scale),
		matrix.rl.z * static_cast<double>(scale) + bias
	};
}

void TRndTextureOperator_OverrideModelRenderToTexture::Execute() // FUNCTION: SHH 0x11076a80
{
	BeginBatch();
	ExecuteBatch();
	EndBatch();
}


void TRndTextureOperator_OverrideModelRenderToTexture::Execute(const TArray<int>& meshIndices, const TArray<int>& materialIndices) // FUNCTION: SHH 0x11076ab0
{
	BeginBatch();
	ExecuteBatch(meshIndices, materialIndices);
	EndBatch();
}

void TRndTextureOperator_OverrideModelRenderToTexture::BeginBatch() // STUB: SHH 0x11076ae0 // The render-target and mask helpers leave a different caller frame.
{
	ASSERTMSG(m_RenderTarget != NULL, "Invalid call to BeginBatch without having setup a renderTarget");
	if (m_RenderTarget == NULL)
		return;


	static TRndCamera localCamera(RND_CAMERA_2D | 0x8);


	localCamera.SetRenderTarget(m_RenderTarget->GetTexture());
	TRectangle viewport(0.0f, 0.0f, m_RenderTarget->GetTexture()->Width(), m_RenderTarget->GetTexture()->Height());
	localCamera.SetViewport(viewport);
	TRndCameraState::PushCurrent(&localCamera);
	TRndCameraState::BeginContext(0, false);



	m_BatchModeColorMask = D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN | D3DCOLORWRITEENABLE_BLUE | D3DCOLORWRITEENABLE_ALPHA;



	if (m_RenderTarget->IsInternalTextureShared())
	{
		const TRndDynamicTextureMaskChannel maskChannel = m_RenderTarget->GetMaskChannel();
		TRndDynamicTexture::GetDriverMask(maskChannel, m_BatchModeColorMask);
	}
	TRndDriver::SetPixelShader(m_PixelShader);
}

void TRndTextureOperator_OverrideModelRenderToTexture::ExecuteBatch() // FUNCTION: SHH 0x11076cc0
{
	static TArray<int> empty;
	ExecuteBatch(empty, empty);
}

void TRndTextureOperator_OverrideModelRenderToTexture::ExecuteBatch(const TArray<int>& meshIndices, const TArray<int>& materialIndices) // STUB: SHH 0x11076d40 // The material and geometry projection pass needs reconstruction.
{














































































































}

void TRndTextureOperator_OverrideModelRenderToTexture::EndBatch() // FUNCTION: SHH 0x11077480
{
	TRndCameraState::EndContext();
	TRndCameraState::PopCurrent();

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x110778e0 ??_ETRndTextureOperator_OverrideModelRenderToTexture@@UAEPAXI@Z
// FUNCTION: SHH 0x11077ae0 ??_ETRndLight@@UAEPAXI@Z
// FUNCTION: SHH 0x11077ba0 ??_GTRndProjectorLight@@UAEPAXI@Z
// FUNCTION: SHH 0x11077be0 ??_ETRndProjectorLight@@WLA@AEPAXI@Z
// FUNCTION: SHH 0x11077920 ??1TRndProjectorLight@@UAE@XZ // The batch render path must emit this light method.
// FUNCTION: SHH 0x11077a70 ??1TRndLight@@UAE@XZ
// FUNCTION: SHH 0x11077aa0 ?GetLightID@TRndLight@@UAEIXZ
// FUNCTION: SHH 0x11077ab0 ?CloneAndSynchronize@TRndLight@@UAEPAU1@XZ
// FUNCTION: SHH 0x11077ad0 ?MarkForDeletion@TRndLight@@UAEXXZ
// FUNCTION: SHH 0x11077b30 ?GetLightID@TRndProjectorLight@@UAEIXZ
// FUNCTION: SHH 0x11077b80 ?GetTechnique@TRndProjectorLight@@UAE?AW4TRndLightTechnique@@XZ
