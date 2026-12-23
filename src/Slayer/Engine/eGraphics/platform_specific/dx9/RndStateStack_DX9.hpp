#ifndef RNDSTATESTACK_DX9_HPP
#define RNDSTATESTACK_DX9_HPP

#include "RndStateStack.hpp"
#include "../../RndColor.h"
#include "../../../../Standard/StdColor.h"
// Lets the alpha channel use its own blend function, or makes it follow the colour blend again.
inline void TRndDriver::SeparateAlphaBlendEnable_Set(unsigned int isEnabled) // FUNCTION: SHH 0x1114ed00
{
	if (InternalSet(RND_STID_SEPARATEALPHABLENDENABLE, isEnabled))
	{
		gpD3DDevice->SetRenderState(D3DRS_SEPARATEALPHABLENDENABLE, isEnabled);
	}
}
// Sets the stencil comparison, its reference value and the mask applied to both sides.
inline void TRndDriver::StencilFunc_Set(unsigned int testFunc, unsigned int ref, unsigned int refMask) // FUNCTION: SHH 0x1114ee60
{
	if (InternalSet(RND_STID_STENCILFUNC, testFunc))
	{
		gpD3DDevice->SetRenderState(D3DRS_STENCILFUNC, testFunc);
	}
	if (InternalSet(RND_STID_STENCILREF, ref))
	{
		gpD3DDevice->SetRenderState(D3DRS_STENCILREF, ref);
	}
	if (InternalSet(RND_STID_STENCILMASK, refMask))
	{
		gpD3DDevice->SetRenderState(D3DRS_STENCILMASK, refMask);
	}
}
// Sets how the stencil value changes when the stencil test fails, the depth test fails, or both pass.
inline void TRndDriver::StencilOp_Set(unsigned int stencilFail, unsigned int stencilPassZFail, unsigned int zPass) // FUNCTION: SHH 0x1114efb0
{
	if (InternalSet(RND_STID_STENCILFAIL, stencilFail))
	{
		gpD3DDevice->SetRenderState(D3DRS_STENCILFAIL, stencilFail);
	}
	if (InternalSet(RND_STID_STENCILZFAIL, stencilPassZFail))
	{
		gpD3DDevice->SetRenderState(D3DRS_STENCILZFAIL, stencilPassZFail);
	}
	if (InternalSet(RND_STID_STENCILZPASS, zPass))
	{
		gpD3DDevice->SetRenderState(D3DRS_STENCILPASS, zPass);
	}
}
// Saves the depth test and depth write settings until DepthTest_Pop restores them.
inline void TRndDriver::DepthTest_Push() // FUNCTION: SHH 0x1114f100
{
	InternalPush(RND_STID_ZTESTENABLE);
	InternalPush(RND_STID_ZWRITEENABLE);
	InternalPush(RND_STID_REQUESTED_ZTESTENABLE);
	InternalPush(RND_STID_REQUESTED_ZWRITEENABLE);
}
// Saves the colour and alpha blend functions until BlendFunc_Pop restores them.
inline void TRndDriver::BlendFunc_Push() // FUNCTION: SHH 0x1114f140
{
	InternalPush(RND_STID_SRCBLEND);
	InternalPush(RND_STID_BLENDOP);
	InternalPush(RND_STID_DESTBLEND);
	InternalPush(RND_STID_ALPHASRCBLEND);
	InternalPush(RND_STID_ALPHABLENDOP);
	InternalPush(RND_STID_ALPHADESTBLEND);
}
// Restores the depth comparison that was saved last.
inline void TRndDriver::DepthFunc_Pop() // FUNCTION: SHH 0x1114f1a0
{
	if (InternalPop(RND_STID_ZFUNC))
	{
		gpD3DDevice->SetRenderState(D3DRS_ZFUNC, Current(RND_STID_ZFUNC).iValue);
	}
}
// Restores whether the alpha channel uses its own blend function.
inline void TRndDriver::SeparateAlphaBlendEnable_Pop() // FUNCTION: SHH 0x1114f5a0
{
	if (InternalPop(RND_STID_SEPARATEALPHABLENDENABLE))
	{
		gpD3DDevice->SetRenderState(D3DRS_SEPARATEALPHABLENDENABLE, Current(RND_STID_SEPARATEALPHABLENDENABLE).iValue);
	}
}
// Restores which colour channels are written; only render target 0 has this state on PC.
inline void TRndDriver::ColorWrite_Pop() // FUNCTION: SHH 0x1114f6d0
{
	if (InternalPop(RND_STID_COLORWRITEENABLE0))
	{
		unsigned int mask = Current(RND_STID_COLORWRITEENABLE0).iValue;
		gpD3DDevice->SetRenderState(D3DRS_COLORWRITEENABLE, Current(RND_STID_COLORWRITEENABLE0).iValue);
	}

	unsigned int disabledTargets = 0;
	if (!Current(RND_STID_COLORWRITEENABLE0).iValue)
		disabledTargets |= 1;


	disabledTargets = ~disabledTargets;
	TRndPlatformDriver::m_frameBufferWriteable &= disabledTargets;
	TRndPlatformDriver::m_frameBufferWriteable |= disabledTargets & 0xF;
	InternalPop(RND_STID_REQUESTED_COLORWRITEENABLE0);
}
// Restores which side of the triangles is hidden.
inline void TRndDriver::CullMode_Pop() // FUNCTION: SHH 0x1114f7d0
{
	if (InternalPop(RND_STID_CULLMODE))
	{
		gpD3DDevice->SetRenderState(D3DRS_CULLMODE, Current(RND_STID_CULLMODE).iValue);
	}
}
// Restores the constant blend colour that was saved last.
inline void TRndDriver::BlendColor_Pop() // FUNCTION: SHH 0x1114f900
{
	if (InternalPop(RND_STID_BLENDFACTOR))
	{
		gpD3DDevice->SetRenderState(D3DRS_BLENDFACTOR, Current(RND_STID_BLENDFACTOR).iValue);
	}
}
// Restores which stencil bits may be written.
inline void TRndDriver::StencilWriteMask_Pop() // FUNCTION: SHH 0x1114fb90
{
	if (InternalPop(RND_STID_STENCILWRITEMASK))
	{
		gpD3DDevice->SetRenderState(D3DRS_STENCILWRITEMASK, Current(RND_STID_STENCILWRITEMASK).iValue);
	}
}
// Restores the constant and the slope-dependent depth bias.
inline void TRndDriver::ZBias_Pop() // FUNCTION: SHH 0x1114f840
{
	if (InternalPop(RND_STID_ZBIAS))
	{
		gpD3DDevice->SetRenderState(D3DRS_DEPTHBIAS, Current(RND_STID_ZBIAS).iValue);
	}
	if (InternalPop(RND_STID_ZSLOPE))
	{
		gpD3DDevice->SetRenderState(D3DRS_SLOPESCALEDEPTHBIAS, Current(RND_STID_ZSLOPE).iValue);
	}
}
// Restores the saved stencil comparison, reference value and mask.
inline void TRndDriver::StencilFunc_Pop() // FUNCTION: SHH 0x1114f970
{
	if (InternalPop(RND_STID_STENCILFUNC))
	{
		gpD3DDevice->SetRenderState(D3DRS_STENCILFUNC, Current(RND_STID_STENCILFUNC).iValue);
	}
	if (InternalPop(RND_STID_STENCILREF))
	{
		gpD3DDevice->SetRenderState(D3DRS_STENCILREF, Current(RND_STID_STENCILREF).iValue);
	}
	if (InternalPop(RND_STID_STENCILMASK))
	{
		gpD3DDevice->SetRenderState(D3DRS_STENCILMASK, Current(RND_STID_STENCILMASK).iValue);
	}
}
// Restores the saved stencil operations, but sends them to the function, reference and mask states instead.
inline void TRndDriver::StencilOp_Pop() // FUNCTION: SHH 0x1114fa80
{
	if (InternalPop(RND_STID_STENCILFAIL))
	{
		gpD3DDevice->SetRenderState(D3DRS_STENCILFUNC, Current(RND_STID_STENCILFAIL).iValue);
	}
	if (InternalPop(RND_STID_STENCILZFAIL))
	{
		gpD3DDevice->SetRenderState(D3DRS_STENCILREF, Current(RND_STID_STENCILZFAIL).iValue);
	}
	if (InternalPop(RND_STID_STENCILZPASS))
	{
		gpD3DDevice->SetRenderState(D3DRS_STENCILMASK, Current(RND_STID_STENCILZPASS).iValue);
	}
}
// Restores whether the stencil test is on, and marks the depth buffer as writable if it is.
inline void TRndDriver::StencilTestEnable_Pop() // FUNCTION: SHH 0x1114fc00
{
	if (InternalPop(RND_STID_STENCILENABLE))
	{
		gpD3DDevice->SetRenderState(D3DRS_STENCILENABLE, Current(RND_STID_STENCILENABLE).iValue);
	}
	if (Current(RND_STID_STENCILENABLE).iValue != 0)
		{
			TRndPlatformDriver::m_frameBufferWriteable |= 1 << 4;
	}
	InternalPop(RND_STID_REQUESTED_STENCILENABLE);
}
// Restores the depth test and depth write settings, and whether the depth buffer counts as writable.
inline void TRndDriver::DepthTest_Pop() // FUNCTION: SHH 0x1114f210
{
	if (InternalPop(RND_STID_ZTESTENABLE))
	{
		gpD3DDevice->SetRenderState(D3DRS_ZENABLE, Current(RND_STID_ZTESTENABLE).iValue);
	}
	if (InternalPop(RND_STID_ZWRITEENABLE))
	{
		unsigned int mask = Current(RND_STID_ZWRITEENABLE).iValue;
		gpD3DDevice->SetRenderState(D3DRS_ZWRITEENABLE, Current(RND_STID_ZWRITEENABLE).iValue);
	}
	if (!Current(RND_STID_ZWRITEENABLE).iValue)
		TRndPlatformDriver::m_frameBufferWriteable &= ~(1 << 4);
	else
		TRndPlatformDriver::m_frameBufferWriteable |= 1 << 4;




	InternalPop(RND_STID_REQUESTED_ZTESTENABLE);
	InternalPop(RND_STID_REQUESTED_ZWRITEENABLE);
}
// Restores the comparison and reference value of the alpha test.
inline void TRndDriver::AlphaFunc_Pop() // FUNCTION: SHH 0x1114f610
{
	if (InternalPop(RND_STID_ALPHAFUNC) | InternalPop(RND_STID_ALPHAREF))
	{
		gpD3DDevice->SetRenderState(D3DRS_ALPHAFUNC, Current(RND_STID_ALPHAFUNC).iValue);
		gpD3DDevice->SetRenderState(D3DRS_ALPHAREF, Current(RND_STID_ALPHAREF).iValue);
	}
}
// Restores the colour and alpha blend functions saved by BlendFunc_Push.
inline void TRndDriver::BlendFunc_Pop() // FUNCTION: SHH 0x1114f350
{
	if (InternalPop(RND_STID_BLENDOP))
	{
		gpD3DDevice->SetRenderState(D3DRS_BLENDOP, Current(RND_STID_BLENDOP).iValue);
	}
	if (InternalPop(RND_STID_ALPHABLENDOP))
	{
		gpD3DDevice->SetRenderState(D3DRS_BLENDOPALPHA, Current(RND_STID_ALPHABLENDOP).iValue);
	}
	if (InternalPop(RND_STID_SRCBLEND) | InternalPop(RND_STID_DESTBLEND))
	{
		const unsigned int srcBlend = Current(RND_STID_SRCBLEND).iValue;
		const unsigned int destBlend = Current(RND_STID_DESTBLEND).iValue;
		gpD3DDevice->SetRenderState(D3DRS_SRCBLEND, srcBlend);
		gpD3DDevice->SetRenderState(D3DRS_DESTBLEND, destBlend);
	}
	if (InternalPop(RND_STID_ALPHASRCBLEND) | InternalPop(RND_STID_ALPHADESTBLEND))
	{
		const unsigned int srcBlend = Current(RND_STID_ALPHASRCBLEND).iValue;
		const unsigned int destBlend = Current(RND_STID_ALPHADESTBLEND).iValue;
		gpD3DDevice->SetRenderState(D3DRS_SRCBLENDALPHA, srcBlend);
		gpD3DDevice->SetRenderState(D3DRS_DESTBLENDALPHA, destBlend);
	}
}
// Sets the constant blend colour. The 0 to 1 channels are not scaled to 255, so they end up as 0 or 1.
inline void TRndDriver::BlendColor_Set(const TRndColor& color) // FUNCTION: SHH 0x1114ed80
{
	TColor packedColor(static_cast<unsigned char>(color.a), static_cast<unsigned char>(color.r),
		static_cast<unsigned char>(color.g), static_cast<unsigned char>(color.b));

	if (InternalSet(RND_STID_BLENDFACTOR, *reinterpret_cast<unsigned int*>(&packedColor)))
	{
		gpD3DDevice->SetRenderState(D3DRS_BLENDFACTOR, packedColor.GetUlong());
	}
}
// Switches blending with the picture behind on or off.
inline void TRndDriver::BlendEnable_Set(const unsigned int isEnabled) // FUNCTION: SHH 0x11067220
{
	if (InternalSet(RND_STID_ALPHABLENDENABLE, isEnabled))
	{
		gpD3DDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, isEnabled);
	}
}
// Switches the alpha test, which drops pixels by their alpha value, on or off.
inline void TRndDriver::AlphaTestEnable_Set(const unsigned int isEnabled)
{
	if (InternalSet(RND_STID_ALPHATESTENABLE, isEnabled))
	{
		gpD3DDevice->SetRenderState(D3DRS_ALPHATESTENABLE, isEnabled);
	}
}
// Sets the comparison that decides whether a pixel passes the depth test.
inline void TRndDriver::DepthFunc_Set(const unsigned int val) // FUNCTION: SHH 0x11075bb0
{
	if (InternalSet(RND_STID_ZFUNC, val))
	{
		gpD3DDevice->SetRenderState(D3DRS_ZFUNC, val);
	}
}
// Restores the fill mode: solid, wireframe or points.
inline void TRndDriver::FillMode_Pop() // FUNCTION: SHH 0x11067510
{
	if (InternalPop(RND_STID_FILLMODE))
	{
		gpD3DDevice->SetRenderState(D3DRS_FILLMODE, Current(RND_STID_FILLMODE).iValue);
	}
}
// Restores whether blending is on.
inline void TRndDriver::BlendEnable_Pop() // FUNCTION: SHH 0x11067690
{
	if (InternalPop(RND_STID_ALPHABLENDENABLE))
	{
		gpD3DDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, Current(RND_STID_ALPHABLENDENABLE).iValue);
	}
}
// Restores whether the alpha test is on.
inline void TRndDriver::AlphaTestEnable_Pop() // FUNCTION: SHH 0x11067700
{
	if (InternalPop(RND_STID_ALPHATESTENABLE))
	{
		gpD3DDevice->SetRenderState(D3DRS_ALPHATESTENABLE, Current(RND_STID_ALPHATESTENABLE).iValue);
	}
}
// Switches depth testing (enable) and depth writing (compare); both stay off without a depth buffer.
inline void TRndDriver::DepthTest_Set(const unsigned int enable, const unsigned int compare) // FUNCTION: SHH 0x11067a40
{
	unsigned int testEnable = enable & TRndPlatformDriver::m_depthEnableMask;
	unsigned int writeEnable = testEnable ? compare : 0;
	if (InternalSet(RND_STID_ZTESTENABLE, testEnable))
	{
		gpD3DDevice->SetRenderState(D3DRS_ZENABLE, testEnable);
	}
	if (InternalSet(RND_STID_ZWRITEENABLE, writeEnable))
	{
		gpD3DDevice->SetRenderState(D3DRS_ZWRITEENABLE, writeEnable);
	}
	if (writeEnable == 0)
	{
		TRndPlatformDriver::m_frameBufferWriteable &= ~(1 << 4);
	}
	else
	{
		TRndPlatformDriver::m_frameBufferWriteable |= 1 << 4;
	}
	// The requested states keep what the caller asked for, before the platform masks.
	InternalSet(RND_STID_REQUESTED_ZTESTENABLE, enable);
	InternalSet(RND_STID_REQUESTED_ZWRITEENABLE, compare);
}
// Sets which colour channels are written, none if no target is bound. Ignores render targets 1 to 3.
inline void TRndDriver::ColorWrite_Set(unsigned int rtidx, unsigned int mask) // FUNCTION: SHH 0x11075230
{
	if (rtidx != 0)
		return;
	unsigned int enableMask = 0 - ((TRndPlatformDriver::m_colourEnableMask >> rtidx) & 1);
	unsigned int writeMask = mask & enableMask;
	if (InternalSet(RND_STID_COLORWRITEENABLE0 + rtidx, writeMask))
	{
		switch (rtidx)
		{
		case 0:
			gpD3DDevice->SetRenderState(D3DRS_COLORWRITEENABLE, writeMask);
			break;
		case 1:
			gpD3DDevice->SetRenderState(D3DRS_COLORWRITEENABLE1, writeMask);
			break;
		case 2:
			gpD3DDevice->SetRenderState(D3DRS_COLORWRITEENABLE2, writeMask);
			break;
		case 3:
			gpD3DDevice->SetRenderState(D3DRS_COLORWRITEENABLE3, writeMask);
			break;
		}
	}
	if (writeMask == 0)
	{
		TRndPlatformDriver::m_frameBufferWriteable &= ~(1 << rtidx);
	}
	else
	{
		TRndPlatformDriver::m_frameBufferWriteable |= 1 << rtidx;
	}
	InternalSet(RND_STID_REQUESTED_COLORWRITEENABLE0 + rtidx, mask);
}
// Switches the stencil test on or off; it stays off when no depth buffer is bound.
inline void TRndDriver::StencilTestEnable_Set(unsigned int isEnabled)
{
	unsigned int masked = isEnabled & TRndPlatformDriver::m_depthEnableMask;
	if (InternalSet(RND_STID_STENCILENABLE, masked))
	{
		gpD3DDevice->SetRenderState(D3DRS_STENCILENABLE, masked);
	}
	InternalSet(RND_STID_REQUESTED_STENCILENABLE, isEnabled);
	if (masked != 0)
	{
		TRndPlatformDriver::m_frameBufferWriteable |= 1 << 4;
	}
}

// With inverted culling (a mirrored view), clockwise and counter-clockwise swap.
inline void TRndDriver::CullMode_Set(const unsigned int mode) // FUNCTION: SHH 0x11067fa0
{
	unsigned int cullMode = mode;
	if (TRndPlatformDriver::m_invertCulling)
	{
		if (cullMode == D3DCULL_CCW)
			cullMode = D3DCULL_CW;
		else if (cullMode == D3DCULL_CW)
			cullMode = D3DCULL_CCW;
	}
	if (InternalSet(RND_STID_CULLMODE, cullMode))
	{
		gpD3DDevice->SetRenderState(D3DRS_CULLMODE, cullMode);
	}
}
// Selects whether triangles are drawn solid, as wireframe or as points.
inline void TRndDriver::FillMode_Set(unsigned int mode) // FUNCTION: SHH 0x110671a0
{
	if (InternalSet(RND_STID_FILLMODE, mode))
	{
		gpD3DDevice->SetRenderState(D3DRS_FILLMODE, mode);
	}
}
// Sets how new pixels blend with the picture, separately for colour and alpha.
inline void TRndDriver::BlendFunc_Set(unsigned int srcColEquation, unsigned int colOp, unsigned int destColEquation, unsigned int srcAlphaEquation, unsigned int alphaOp, unsigned int destAlphaEquation) // FUNCTION: SHH 0x11067bf0
{
	if (InternalSet(RND_STID_BLENDOP, colOp))
	{
		gpD3DDevice->SetRenderState(D3DRS_BLENDOP, colOp);
	}
	if (InternalSet(RND_STID_ALPHABLENDOP, alphaOp))
	{
		gpD3DDevice->SetRenderState(D3DRS_BLENDOPALPHA, alphaOp);
	}
	if (InternalSet(RND_STID_SRCBLEND, srcColEquation) | InternalSet(RND_STID_DESTBLEND, destColEquation))
	{
		gpD3DDevice->SetRenderState(D3DRS_SRCBLEND, srcColEquation);
		gpD3DDevice->SetRenderState(D3DRS_DESTBLEND, destColEquation);
	}
	if (InternalSet(RND_STID_ALPHASRCBLEND, srcAlphaEquation) | InternalSet(RND_STID_ALPHADESTBLEND, destAlphaEquation))
	{
		gpD3DDevice->SetRenderState(D3DRS_SRCBLENDALPHA, srcAlphaEquation);
		gpD3DDevice->SetRenderState(D3DRS_DESTBLENDALPHA, destAlphaEquation);
	}
}

// The reference arrives as 0..1 and Direct3D wants 0..255.
inline void TRndDriver::AlphaFunc_Set(unsigned int compareMode, float ref) // FUNCTION: SHH 0x11067e90
{
	unsigned int hwRef = (unsigned int)(ref * 255.0);
	if (InternalSet(RND_STID_ALPHAFUNC, compareMode) | InternalSet(RND_STID_ALPHAREF, hwRef))
	{
		gpD3DDevice->SetRenderState(D3DRS_ALPHAFUNC, compareMode);
		gpD3DDevice->SetRenderState(D3DRS_ALPHAREF, hwRef);
	}
}

// Direct3D takes both biases as float bits in a DWORD render state.
inline void TRndDriver::ZBias_Set(float offset, float slope) // FUNCTION: SHH 0x11068050
{
	float offsetScale = 0.00001f;
	float adjustedSlope = slope;
	float depthBias = offset * offsetScale;
	unsigned int hwBias = *reinterpret_cast<unsigned int*>(&depthBias);
	if (InternalSet(RND_STID_ZBIAS, hwBias))
	{
		gpD3DDevice->SetRenderState(D3DRS_DEPTHBIAS, hwBias);
	}
	unsigned int hwSlope = *reinterpret_cast<unsigned int*>(&adjustedSlope);
	if (InternalSet(RND_STID_ZSLOPE, hwSlope))
	{
		gpD3DDevice->SetRenderState(D3DRS_SLOPESCALEDEPTHBIAS, hwSlope);
	}
}











































































































































// Switches point sprites on or off. When on, each point is drawn as a textured square.
inline void TRndDriver::PointSpriteEnable_Set(const unsigned int isEnabled) // FUNCTION: SHH 0x110c7760
{
	if (InternalSet(RND_STID_POINTSPRITEENABLE, isEnabled))
		gpD3DDevice->SetRenderState(D3DRS_POINTSPRITEENABLE, isEnabled);
}

#endif
