#include "RndVFXDepthOfField.h"
#include "../platform_specific/dx9/RndShaderLib_DX9.h"
#include "../../../Standard/StdMemory.h"
#include "../../../Standard/StdMem_Track.h"
#include "../../../Standard/StdAssert.h"
#include "../system/RndRenderTargetGroup.h"
#include "../system/RndDisplayManager.h"

static TRndRenderTargetGroup* s_pRenderTargetGroup;
static TRndTexture* s_pBlurQuarter;
static TRndTexture* s_pBlurSixteenth1;
static TRndTexture* s_pBlurSixteenth2;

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
		s_pBlurSixteenth1 = s_pRenderTargetGroup->PreAllocate("Blur Sixteenth 1", (unsigned short)(float(backBufferWidth) / 4.0f),
			(unsigned short)(float(backBufferHeight) / 4.0f), 0, ST_TEXTUREDIMENSION_2D, RND_PIXELFORMAT_32BIT_INTEGER, RENDER_TARGET_USAGE, 1);
		s_pBlurSixteenth2 = s_pRenderTargetGroup->PreAllocate("Blur Sixteenth 2", (unsigned short)(float(backBufferWidth) / 4.0f),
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



void TRndVFXDepthOfField::Render() // STUB: SHH 0x1115e190 // The PC camera state and multipass depth-of-field composition remain incomplete.
{
	// The PC camera state and multi-pass depth-of-field composition need recovery.





















































































































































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
		if (s_pBlurSixteenth1 && !Mem_DataIsInGlobalHeap(s_pBlurSixteenth1))
		{
			s_pBlurSixteenth1->Deallocate();
			delete s_pBlurSixteenth1;
			s_pBlurSixteenth1 = 0;
		}
		if (s_pBlurSixteenth2 && !Mem_DataIsInGlobalHeap(s_pBlurSixteenth2))
		{
			s_pBlurSixteenth2->Deallocate();
			delete s_pBlurSixteenth2;
			s_pBlurSixteenth2 = 0;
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
