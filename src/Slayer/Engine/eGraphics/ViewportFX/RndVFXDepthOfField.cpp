#include "RndVFXDepthOfField.h"
#include "../platform_specific/dx9/RndShaderLib_DX9.h"
#include "../../../Standard/StdMemory.h"
#include "../../../Standard/StdMem_Track.h"
#include "../../../Standard/StdAssert.h"
#include "../system/RndRenderTargetGroup.h"
#include "../system/RndDisplayManager.h"
#include "../Scene/RndCamera.hpp"
#include "../system/RndCameraState.hpp"
#include "../platform_specific/dx9/RndStateStack_DX9.hpp"
#include "../platform_specific/dx9/RndProfile_DX9.hpp"
#include "../../../Standard/StdMathTrig.h"

static TRndRenderTargetGroup* s_pRenderTargetGroup;
static TRndTexture* s_pBlurQuarter;
static TRndTexture* s_pBlurSixteenth[2];
static unsigned int gs_shadersReferenceCounter;
static TRndVShader* gs_pVShaders[1];
static TRndPShader* gs_pPShaders[4];
static const char* gs_pVShaderNames[] = { "VS_Thru" };
static const char* gs_pPShaderNames[] =
{
	"PS_DOF_WriteDepth",
	"PS_DOF_Downsample0",
	"PS_DOF_Blur",
	"PS_DOF_LerpFromDOF"
};

























































void TRndVFXDepthOfField::PreAllocateTextures() // FUNCTION: SHH 0x1115ddc0
{
	ASSERTMSG(!s_pRenderTargetGroup, "We already have a texture group!");
	s_pRenderTargetGroup = TRndRenderTargetGroup::CreateAndOpen();
	if (s_pRenderTargetGroup)
	{
		unsigned short backBufferWidth = TRndDisplayManager::GetBackBufferRenderTarget()->Width();
		unsigned short backBufferHeight = TRndDisplayManager::GetBackBufferRenderTarget()->Height();
		enum { RENDER_TARGET_USAGE = 3 };
		s_pBlurQuarter = s_pRenderTargetGroup->PreAllocate("Blur Quarter", (unsigned short)(float(backBufferWidth) / 2.0f),
			(unsigned short)(float(backBufferHeight) / 2.0f), 0, ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_32BIT_INTEGER, RENDER_TARGET_USAGE, 1);
		s_pBlurSixteenth[0] = s_pRenderTargetGroup->PreAllocate("Blur Sixteenth 1", (unsigned short)(float(backBufferWidth) / 4.0f),
			(unsigned short)(float(backBufferHeight) / 4.0f), 0, ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_32BIT_INTEGER, RENDER_TARGET_USAGE, 1);
		s_pBlurSixteenth[1] = s_pRenderTargetGroup->PreAllocate("Blur Sixteenth 2", (unsigned short)(float(backBufferWidth) / 4.0f),
			(unsigned short)(float(backBufferHeight) / 4.0f), 0, ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_32BIT_INTEGER, RENDER_TARGET_USAGE, 1);
		s_pRenderTargetGroup->Close();
	}















}


void TRndVFXDepthOfField::Init() // FUNCTION: SHH 0x1115dfa0
{
	if (gs_shadersReferenceCounter == 0)
	{
		Mem_PushCategory("TRndVFXDepthOfField", MEMORYGROUP_RENDERER_SYSTEM);
		LoadShaders();
		Mem_PopCategory("TRndVFXDepthOfField");
	}
	++gs_shadersReferenceCounter;















}

void TRndVFXDepthOfField::LoadShaders() // FUNCTION: SHH 0x1115dfe0
{
	for (unsigned short i = 0; i < 1; ++i)
		gs_pVShaders[i] = TRndShaderLib::GetVShaderByName("M_Common", gs_pVShaderNames[i]);

	for (unsigned short j = 0; j < 4; ++j)
		gs_pPShaders[j] = TRndShaderLib::GetPShaderByName("BFX_DepthOfField", gs_pPShaderNames[j]);









}

void TRndVFXDepthOfField::UnloadShaders() // FUNCTION: SHH 0x1115e070
{
	for (unsigned short i = 0; i < 1; ++i)
	{
		if (gs_pVShaders[i])
		{
			TRndShaderLib::ReleaseVShader(gs_pVShaders[i]);
			gs_pVShaders[i] = 0;
		}
	}
	for (unsigned short j = 0; j < 4; ++j)
	{
		if (gs_pPShaders[j])
		{
			TRndShaderLib::ReleasePShader(gs_pPShaders[j]);
			gs_pPShaders[j] = 0;
		}
	}



}


TRndVFXDepthOfField::TRndVFXDepthOfField() // FUNCTION: SHH 0x1115e120
{
	m_type = RND_VFX_DEPTHOFFIELD;
	m_bIsEnabled = false;
	m_DOFPower = 2.0f;
	m_nearPlane = 10.0f;
	m_focusPlane = 200.0f;
	m_farPlane = 400.0f;




















}



void TRndVFXDepthOfField::Render() // STUB: SHH 0x1115e190 // the four render targets are implicit TRndFrameBuffer conversions (retail lea pattern, X360 _d one line each); MCeiling (retail and X360 _d line 300 copy its result through a temp, as in TRndClothMesh::GetCurrentIterationsAndTimestep) and the X360 constant 0.7071068f. Every instruction matches but one /Ob1 decision: retail expands SetPixelShaderConstant(PS_INV_WIDTH_HEIGHT) after SetPixelShader(gs_pPShaders[1]). The X360 `const unsigned int` parameters on the five RndStateStack_DX9.hpp setters called here (BlendEnable, AlphaTestEnable, DepthFunc, CullMode, DepthTest_Set) give the full match, but lose 0x111812d0, 0x11126520 and 0x1115cd80; 4-7 caller-IL stores at the end also expand it
{
	if (m_DOFPower <= 0.0)
		return;

	TRndProfile::BeginGPUSample("DepthOfField");
	if (!m_bRenderedThisFrame)
	{
		const TMatrix4x4& projectionMatrix = TRndCameraState::GetCurrent()->GetProjMatrix(); // R36: Updates the dirty camera before switching contexts.

		s_pRenderTargetGroup->Enable();
		TRndCameraState::PushCurrent(NULL);
		TRndCameraState::BeginContext(0, false);

		TRndCameraState::SetWorldMtx(NULL);
		TRndCameraState::SetCameraMtx(TMatrix4::IDENTITY);
		TRndCameraState::SetProjectionMtx(TMatrix4x4::IDENTITY);

		TRndDriver::AlphaTestEnable_Set(false);
		TRndDriver::BlendEnable_Set(false);
		TRndDriver::DepthFunc_Set(D3DCMP_NEVER);
		TRndDriver::CullMode_Set(D3DCULL_NONE);
		TRndDriver::DepthTest_Set(false, false);

		TRndDriver::SetSamplerState(0, RND_SMP_ADDRESSU, D3DTADDRESS_CLAMP);
		TRndDriver::SetSamplerState(0, RND_SMP_ADDRESSV, D3DTADDRESS_CLAMP);
		TRndDriver::SetSamplerState(0, RND_SMP_MAGFILTER, D3DTEXF_LINEAR);
		TRndDriver::SetSamplerState(0, RND_SMP_MINFILTER, D3DTEXF_LINEAR);
		TRndDriver::SetSamplerState(0, RND_SMP_MIPFILTER, D3DTEXF_NONE);

		TRndDriver::SetSamplerState(1, RND_SMP_ADDRESSU, D3DTADDRESS_CLAMP);
		TRndDriver::SetSamplerState(1, RND_SMP_ADDRESSV, D3DTADDRESS_CLAMP);
		TRndDriver::SetSamplerState(1, RND_SMP_MAGFILTER, D3DTEXF_POINT);
		TRndDriver::SetSamplerState(1, RND_SMP_MINFILTER, D3DTEXF_POINT);
		TRndDriver::SetSamplerState(1, RND_SMP_MIPFILTER, D3DTEXF_NONE);

		enum { PS_DEPTH_COEFFS = 0, PS_INV_WIDTH_HEIGHT = 1, PS_PLANE_DISTANCES = 2 };
		// The shader reads three plane values and two texel-size values from these registers.
		float planeDistances[4];
		if (m_focusPlane > m_nearPlane) planeDistances[0] = 1.0 / (m_focusPlane - m_nearPlane); else planeDistances[0] = 0.0f;
		planeDistances[1] = m_focusPlane;
		if (m_farPlane > m_focusPlane) planeDistances[2] = 1.0 / (m_farPlane - m_focusPlane); else planeDistances[2] = 0.0f;
		TRndDriver::SetPixelShaderConstant(PS_PLANE_DISTANCES, planeDistances, 0, 1, 1);
		TRndDriver::SetPixelShaderConstant(PS_DEPTH_COEFFS, s_currentDepthCoeffs, 0, 1, 1);
		TRndDriver::SetDepthTexture(2, TRndDisplayManager::GetDefaultDepthBuffer(), false);

		float invWidthHeight[4];
		invWidthHeight[0] = 1.0 / float(TRndDisplayManager::GetBackBufferRenderTarget()->Width());
		invWidthHeight[1] = 1.0 / float(TRndDisplayManager::GetBackBufferRenderTarget()->Height());
		TRndDriver::SetPixelShader(gs_pPShaders[1]);
		TRndDriver::SetPixelShaderConstant(PS_INV_WIDTH_HEIGHT, invWidthHeight, 0, 1, 1);
		TRndDriver::SetTexture(0, TRndDisplayManager::GetBackBufferRenderTarget());

		s_pBlurQuarter->SetDiscardFlag();
		TRndCameraState::SetRenderTarget(s_pBlurQuarter, true);

		DrawQuad(0.0f, 0.0f, 1.0f, 1.0f);

		invWidthHeight[0] = 2.0 / float(TRndDisplayManager::GetBackBufferRenderTarget()->Width());
		invWidthHeight[1] = 2.0 / float(TRndDisplayManager::GetBackBufferRenderTarget()->Height());
		TRndDriver::SetPixelShader(gs_pPShaders[0]);
		TRndDriver::SetPixelShaderConstant(PS_INV_WIDTH_HEIGHT, invWidthHeight, 0, 1, 1);
		TRndDriver::SetSamplerState(1, RND_SMP_MIPFILTER, D3DTEXF_NONE);
		TRndDriver::SetTexture(1, s_pBlurQuarter);

		s_pBlurSixteenth[0]->SetDiscardFlag();
		TRndCameraState::SetRenderTarget(s_pBlurSixteenth[0], true);

		DrawQuad(0.0f, 0.0f, 1.0f, 1.0f);


		int passesRequired = MCeiling(m_DOFPower * m_DOFPower / 0.7071068f);
		int blurCount = 0;
		int destinationBlurIndex = 1;
		TRndDriver::SetPixelShader(gs_pPShaders[2]);
		invWidthHeight[0] = 4.0 / float(TRndDisplayManager::GetBackBufferRenderTarget()->Width());
		invWidthHeight[1] = 4.0 / float(TRndDisplayManager::GetBackBufferRenderTarget()->Height());
		TRndDriver::SetPixelShaderConstant(PS_INV_WIDTH_HEIGHT, invWidthHeight, 0, 1, 1);
		while (blurCount < passesRequired)
		{
			TRndDriver::SetTexture(1, s_pBlurSixteenth[!destinationBlurIndex]);
			s_pBlurSixteenth[destinationBlurIndex]->SetDiscardFlag();
			TRndCameraState::SetRenderTarget(s_pBlurSixteenth[destinationBlurIndex], true);

			DrawQuad(0.0f, 0.0f, 1.0f, 1.0f);
			++blurCount;
			destinationBlurIndex = !destinationBlurIndex;
		}

		TRndDriver::SetSamplerState(1, RND_SMP_ADDRESSU, D3DTADDRESS_CLAMP);
		TRndDriver::SetSamplerState(1, RND_SMP_ADDRESSV, D3DTADDRESS_CLAMP);
		TRndDriver::SetSamplerState(1, RND_SMP_MAGFILTER, D3DTEXF_LINEAR);
		TRndDriver::SetSamplerState(1, RND_SMP_MINFILTER, D3DTEXF_LINEAR);
		TRndDriver::SetSamplerState(1, RND_SMP_MIPFILTER, D3DTEXF_NONE);
		TRndDriver::SetTexture(1, s_pBlurSixteenth[!destinationBlurIndex]);
		TRndDriver::SetPixelShader(gs_pPShaders[3]);
		TRndDisplayManager::GetBackBufferRenderTarget()->SetDiscardFlag();
		TRndCameraState::SetRenderTarget(TRndDisplayManager::GetBackBufferRenderTarget(), true);

		DrawQuad(0.0f, 0.0f, 1.0f, 1.0f);

		TRndCameraState::EndContext();
		TRndCameraState::PopCurrent();
		s_pRenderTargetGroup->Disable();
		m_bRenderedThisFrame = true;
	}
	TRndProfile::EndGPUSample();













































}



void TRndVFXDepthOfField::Release() // FUNCTION: SHH 0x1115eae0
{
	if (gs_shadersReferenceCounter)
		--gs_shadersReferenceCounter;
	if (!gs_shadersReferenceCounter)
	{
		UnloadShaders();
		if (!Mem_DataIsInGlobalHeap(s_pRenderTargetGroup))
		{
			delete s_pRenderTargetGroup;
			s_pRenderTargetGroup = 0;
		}
		if (s_pBlurQuarter && !Mem_DataIsInGlobalHeap(s_pBlurQuarter))
		{
			s_pBlurQuarter->Deallocate();
			delete s_pBlurQuarter;
			s_pBlurQuarter = 0;
		}
		if (s_pBlurSixteenth[0] && !Mem_DataIsInGlobalHeap(s_pBlurSixteenth[0]))
		{
			s_pBlurSixteenth[0]->Deallocate();
			delete s_pBlurSixteenth[0];
			s_pBlurSixteenth[0] = 0;
		}
		if (s_pBlurSixteenth[1] && !Mem_DataIsInGlobalHeap(s_pBlurSixteenth[1]))
		{
			s_pBlurSixteenth[1]->Deallocate();
			delete s_pBlurSixteenth[1];
			s_pBlurSixteenth[1] = 0;
		}
	}







































}



void TRndVFXDepthOfField::SetParams(float power, float _near, float focusPoint, float _far) // FUNCTION: SHH 0x1115eca0
{
	m_DOFPower = power <= 2.0 ? power : 0.5f;
	m_nearPlane = _near;
	m_focusPlane = focusPoint;
	m_farPlane = _far;


}
