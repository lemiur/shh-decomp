// include: c:\slayer\pc\slayer\engine\egraphics\material
#include "RenderAPI.h"
#include <RndTextureOperator_RenderProjectionToUV.h>
#include "../platform_specific/dx9/RndShaderLib_DX9.h"
#include "StdDynArray.hpp"
#include "../../../Standard/StdMem_Track.h"
TRndVShader* TRndTextureOperator_OverrideModelRenderToTexture::m_VertexShaderSkinned[3]; // GLOBAL: SHH 0x11dfef60
TRndVShader* TRndTextureOperator_OverrideModelRenderToTexture::m_VertexShaderUnskinned[3]; // GLOBAL: SHH 0x11dfef6c
TRndPShader* TRndTextureOperator_OverrideModelRenderToTexture::m_PixelShader = 0; // GLOBAL: SHH 0x11dfef78
#include "System/RndCameraState.hpp"
#include "Scene/RndLight.hpp"
#include "../platform_specific/dx9/RndDriver_DX9.h"
#include <d3d9.h>
#include "RndDriver_DX9.hpp"
#include "../Geometry/RndGeometry.h"
#include "../Geometry/RndMesh.h"
#include "Geometry/rndModel.h"



// Starts without a model, texture or target, with alpha blending, a white tint and the first UV set.
TRndTextureOperator_OverrideModelRenderToTexture::TRndTextureOperator_OverrideModelRenderToTexture()
	: m_Texture(0), m_ProjectionMatrix(true), m_Model(0), m_RenderTarget(0), m_BlendType(RND_FINALBLEND_ALPHA), m_MappingChannel(0) // FUNCTION: SHH 0x11076690
{
	LoadShaders();

	m_Type = RND_TEXTUREOPERATOR_OVERRIDERENDERMODELTOTEXTURE;

	m_TintColor.r = m_TintColor.g = m_TintColor.b = m_TintColor.a = 1.0f;
}
// Gives up this operator's use of the shaders.
TRndTextureOperator_OverrideModelRenderToTexture::~TRndTextureOperator_OverrideModelRenderToTexture() // FUNCTION: SHH 0x110767c0
{
	UnloadShaders();
}
// Looks up a vertex shader for each of the three UV sets, skinned and unskinned, and the pixel shader.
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
// Releases the projection shaders; every call must be paired with a call of LoadShaders().
void TRndTextureOperator_OverrideModelRenderToTexture::UnloadShaders() // FUNCTION: SHH 0x110768c0
{
	for (int i = 0; i < NumberOfPossibleMappingChannels; ++i)
	{
		TRndShaderLib::ReleaseVShader(m_VertexShaderSkinned[i]);
		TRndShaderLib::ReleaseVShader(m_VertexShaderUnskinned[i]);
	}
	TRndShaderLib::ReleasePShader(m_PixelShader);
}
// Has no effect: it computes how the projection fades with distance but never passes the result on.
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
// Projects the texture onto the whole model and draws the result into the render target.
void TRndTextureOperator_OverrideModelRenderToTexture::Execute() // FUNCTION: SHH 0x11076a80
{
	BeginBatch();
	ExecuteBatch();
	EndBatch();
}

// Projects the texture onto the listed meshes and materials; an empty mesh list draws the whole model.
void TRndTextureOperator_OverrideModelRenderToTexture::Execute(const TArray<int>& meshIndices, const TArray<int>& materialIndices) // FUNCTION: SHH 0x11076ab0
{
	BeginBatch();
	ExecuteBatch(meshIndices, materialIndices);
	EndBatch();
}
// Starts drawing into the render target, which may be a single color channel of a shared texture.
void TRndTextureOperator_OverrideModelRenderToTexture::BeginBatch() // FUNCTION: SHH 0x11076ae0
{
	ASSERTMSG(m_RenderTarget != NULL, "Invalid call to BeginBatch without having setup a renderTarget");
	if (m_RenderTarget == NULL)
		return;


	static TRndCamera localCamera(RND_CAMERA_2D | 0x8);


	localCamera.SetRenderTarget(m_RenderTarget->GetTexture());

	localCamera.SetViewport(0, 0, m_RenderTarget->GetTexture()->Width(), m_RenderTarget->GetTexture()->Height());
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
// Draws all meshes of the model with the projected texture. Call it between BeginBatch() and EndBatch().
void TRndTextureOperator_OverrideModelRenderToTexture::ExecuteBatch() // FUNCTION: SHH 0x11076cc0
{
	static TArray<int> empty;
	ExecuteBatch(empty, empty);
}
// Draws the listed meshes in their UV layout with the projected texture; an empty mesh list draws them all.
void TRndTextureOperator_OverrideModelRenderToTexture::ExecuteBatch(const TArray<int>& meshIndices, const TArray<int>& materialIndices) // FUNCTION: SHH 0x11076d40
{
	ASSERTMSG(m_Model != NULL, "Invalid call to ExecuteBatch without having setup a model");
	ASSERTMSG(m_Texture != NULL, "Invalid call to ExecuteBatch without having setup a texture");
	if (!m_Model || !m_Texture)
		return;

	if (m_MappingChannel < 0)
		m_MappingChannel = 0;
	if (m_MappingChannel >= NumberOfPossibleMappingChannels)
		m_MappingChannel = NumberOfPossibleMappingChannels - 1;

	if (m_Model->IsSkinned())
		TRndDriver::SetVertexShader(m_VertexShaderSkinned[m_MappingChannel]);
	else
		TRndDriver::SetVertexShader(m_VertexShaderUnskinned[m_MappingChannel]);

	TRndDriver::SetTexture(0, m_Texture);
	TRndDriver::SetSamplerState(0, RND_SMP_ADDRESSU, D3DTADDRESS_BORDER);
	TRndDriver::SetSamplerState(0, RND_SMP_ADDRESSV, D3DTADDRESS_BORDER);
	TRndDriver::SetSamplerState(0, RND_SMP_BORDERCOLOR, 0);
	TRndDriver::DepthTest_Set(false, false);

	enum
	{
		VS_WORLD_VIEW_PROJ = 0,
		VS_WORLD = 4,
		VS_SKINNING = 14,
		VS_FOG = 93,
		VS_TARGET_SIZE = 218,
		PS_PROJECTION_MATRIX = 104,
		PS_PROJECTION_DIRECTION = 108,
		PS_TINT_COLOR = 109
	};
	float targetSize[2] = { m_Texture->Width(), m_Texture->Height() };
	TRndDriver::SetVertexShaderConstant(VS_TARGET_SIZE, targetSize, 0, 1, 1);
	TRndDriver::SetPixelShaderConstant(PS_PROJECTION_MATRIX, &m_ProjectionMatrix.rx.x, 0, 1, 4);

	TVector projectionDirection(m_ProjectionMatrix.rz.x, m_ProjectionMatrix.rz.y, m_ProjectionMatrix.rz.z);
	projectionDirection = projectionDirection.Normal();
	TRndDriver::SetPixelShaderConstant(PS_PROJECTION_DIRECTION, &projectionDirection.x, 0, 1, 1);
	TRndDriver::SetPixelShaderConstant(PS_TINT_COLOR, &m_TintColor.r, 0, 1, 1);

	TRndMaterial::SetBlendMode(m_BlendType);
	if (meshIndices.Length() == 0)
	{
		for (int i = 0; i < m_Model->GetNumMeshes(); ++i)
		{
			TRndMesh* mesh = m_Model->GetMesh(i);
			for (int j = 0; j < mesh->GetNumGeometries(); ++j)
			{
				TRndGeometry* geo = mesh->GetGeometry(j);
				geo->PrepareRender();
				TRndMaterial::CommonRender(geo, VS_WORLD_VIEW_PROJ, VS_WORLD, VS_SKINNING, VS_FOG);
				TRndDriver::ColorWrite_Set(0, m_BatchModeColorMask);
				geo->Render();
			}
		}
	}
	else
	{
















		for (int id = 0; id < meshIndices.Length(); ++id)
		{
			int i = meshIndices.At(id);
			ASSERT(i < m_Model->GetNumMeshes());

			TRndMesh* mesh = m_Model->GetMesh(i);
			if (materialIndices.Length() == 0)
			{
				for (int j = 0; j < mesh->GetNumGeometries(); ++j)
				{
					TRndGeometry* geo = mesh->GetGeometry(j);
					geo->PrepareRender();
					TRndMaterial::CommonRender(geo, VS_WORLD_VIEW_PROJ, VS_WORLD, VS_SKINNING, VS_FOG);
					TRndDriver::ColorWrite_Set(0, m_BatchModeColorMask);
					geo->Render();
				}
			}
			for (int mid = 0; mid < materialIndices.Length(); ++mid)
			{
				int j = materialIndices.At(mid);
				TRndGeometry* geo = mesh->GetGeometry(j);
				geo->PrepareRender();
				TRndMaterial::CommonRender(geo, VS_WORLD_VIEW_PROJ, VS_WORLD, VS_SKINNING, VS_FOG);
				TRndDriver::ColorWrite_Set(0, m_BatchModeColorMask);
				geo->Render();
			}
		}
	}







}
// Ends the drawing and restores the camera that was current before BeginBatch().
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
