// flags: /Oi
#include "../platform_specific/dx9/RndStateStack_DX9.hpp"
#include "rndDeviceManager.h"
#include "../RndColor.h"
#include <math.h>








inline void TRndDriver::FillMode_Set(unsigned int mode)
{
	if (InternalSet(RND_STID_FILLMODE, mode))
	{
		gpD3DDevice->SetRenderState(D3DRS_FILLMODE, mode);
	}
}

inline void TRndDriver::StencilWriteMask_Set(unsigned int writeMask)
{
	if (InternalSet(RND_STID_STENCILWRITEMASK, writeMask))
	{
		gpD3DDevice->SetRenderState(D3DRS_STENCILWRITEMASK, writeMask);
	}
}
TRndStateValue TRndDriver::m_states[RND_STATE_NUMTYPES];



bool TRndDriver::Init() // FUNCTION: SHH 0x1114e3f0
{
	InitPlatform();
	for (unsigned int i = 0; i < RND_STATE_NUMTYPES; ++i)
	{
		m_states[i].Reset();
	}
	RenderStates_SetToDefault();
	m_bRenderingScene = false;
	m_currentRenderMode = RND_MODE_NORMAL;
	return true;








}


void TRndDriver::Reset() // FUNCTION: SHH 0x1114e470
{
	ResetPlatform();
	for (unsigned int i = 0; i < RND_STATE_NUMTYPES; ++i)
	{
		m_states[i].Reset();
	}
	RenderStates_SetToDefault();



}


void TRndDriver::ShutDown() // FUNCTION: SHH 0x1114e4e0
{
}


inline void TRndDriver::DisableClipPlane(unsigned int index)
{
	TRndPlatformDriver::m_clipPlaneFlags &= ~(1u << index);
	gpD3DDevice->SetRenderState(D3DRS_CLIPPLANEENABLE, TRndPlatformDriver::m_clipPlaneFlags);
}

void TRndDriver::RenderStates_SetToDefault() // STUB: SHH 0x1114e4f0 // Default render-state setup expands a different mix of Direct3D setters.
{
	DepthFunc_Set(D3DCMP_LESSEQUAL);
	DepthTest_Set(true, true);
	BlendFunc_Set(D3DBLEND_ONE, D3DBLENDOP_ADD, D3DBLEND_ZERO, D3DBLEND_ONE, D3DBLENDOP_ADD, D3DBLEND_ZERO);
	BlendColor_Set(TRndColorConvert(0.0f, 0.0f, 0.0f, 1.0f));
	AlphaFunc_Set(D3DCMP_ALWAYS, 0.0f);
	ColorWrite_Set(0, D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN | D3DCOLORWRITEENABLE_BLUE | D3DCOLORWRITEENABLE_ALPHA);
	ColorWrite_Set(1, 0);
	ColorWrite_Set(2, 0);
	ColorWrite_Set(3, 0);
	FillMode_Set(D3DFILL_SOLID);
	CullMode_Set(D3DCULL_NONE);
	ZBias_Set(0.0f, 0.0f);
	StencilFunc_Set(D3DCMP_ALWAYS, 0, 0xFF);
	StencilOp_Set(D3DSTENCILOP_KEEP, D3DSTENCILOP_KEEP, D3DSTENCILOP_REPLACE);
	StencilWriteMask_Set(0xFF);
	SeparateAlphaBlendEnable_Set(false);
	BlendEnable_Set(false);
	AlphaTestEnable_Set(false);
	StencilTestEnable_Set(false);
	DisableClipPlane(0);
	DisableClipPlane(1);
	DisableClipPlane(2);
	DisableClipPlane(3);
	DisableClipPlane(4);
	DisableClipPlane(5);








}


void TRndDriver::RenderStates_PushAll() // FUNCTION: SHH 0x1114e7e0
{
	InternalPush(RND_STID_ZFUNC);
	DepthTest_Push();
	BlendFunc_Push();
	InternalPush(RND_STID_BLENDFACTOR);
	InternalPush(RND_STID_ALPHAFUNC);
	InternalPush(RND_STID_ALPHAREF);
	InternalPush(RND_STID_COLORWRITEENABLE0);
	InternalPush(RND_STID_REQUESTED_COLORWRITEENABLE0);
	InternalPush(RND_STID_FILLMODE);
	InternalPush(RND_STID_CULLMODE);
	InternalPush(RND_STID_ZBIAS);
	InternalPush(RND_STID_ZSLOPE);
	InternalPush(RND_STID_STENCILFUNC);
	InternalPush(RND_STID_STENCILREF);
	InternalPush(RND_STID_STENCILMASK);
	InternalPush(RND_STID_STENCILFAIL);
	InternalPush(RND_STID_STENCILZFAIL);
	InternalPush(RND_STID_STENCILZPASS);
	InternalPush(RND_STID_STENCILWRITEMASK);
	InternalPush(RND_STID_ALPHABLENDENABLE);
	InternalPush(RND_STID_ALPHATESTENABLE);
	InternalPush(RND_STID_STENCILENABLE);
	InternalPush(RND_STID_REQUESTED_STENCILENABLE);
	InternalPush(RND_STID_SEPARATEALPHABLENDENABLE);
}


void TRndDriver::RenderStates_PopAll() // STUB: SHH 0x1114e8d0 // Pop calls are in retail order but the inlined helpers reserve a different stack frame.
{
	DepthFunc_Pop();
	DepthTest_Pop();
	BlendFunc_Pop();
	BlendColor_Pop();
	AlphaFunc_Pop();
	ColorWrite_Pop();
	FillMode_Pop();
	CullMode_Pop();
	ZBias_Pop();
	StencilFunc_Pop();
	StencilOp_Pop();
	StencilWriteMask_Pop();
	BlendEnable_Pop();
	AlphaTestEnable_Pop();
	StencilTestEnable_Pop();
	SeparateAlphaBlendEnable_Pop();


}


TRndGammaRamp::TRndGammaRamp(float gamma) // STUB: SHH 0x1114e930 // The gamma ramp values are recovered, with VC8 allocating the loop temporaries in a different order.
{
	const float step = 1.0f / 128.0f;
	for (int i = 0; i < 128; ++i)
	{
		float x = static_cast<float>(i) * step;
		float y = powf(x, 1.0f / gamma);
		unsigned short base = static_cast<unsigned short>(y * 65535.0f);
		m_red[i].m_base = base;
		m_green[i].m_base = base;
		m_blue[i].m_base = base;
		float next = powf((i + 1) * step, 1.0f / gamma);
		unsigned short delta = static_cast<unsigned short>((next - y) * 65535.0f);
		m_red[i].m_delta = delta;
		m_green[i].m_delta = delta;
		m_blue[i].m_delta = delta;
	}
	m_generatedFromGamma = gamma;






}



