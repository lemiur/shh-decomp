#ifndef RNDDRIVER_HPP
#define RNDDRIVER_HPP

#ifndef RNDDRIVER_DX9_HPP
#include "../platform_specific/dx9/RndDriver_DX9.hpp"
#endif







inline TRndTexture* TRndDriver::GetRenderTarget(unsigned int rtIdx)
{
	return TRndPlatformDriver::m_frameBuffer.m_buffer[rtIdx].m_pTexture;
}










inline void TRndDriver::SetPixelShaderVPOSToUVScaleConstant(const unsigned int registerID,
	unsigned int bufferHeight, unsigned int windowWidth, unsigned int windowHeight) // FUNCTION: SHH 0x11076500
{
	float screenScale[4] = { 1.0f };
	screenScale[0] = 1.0 / (windowWidth - 1.0);
	screenScale[1] = 1.0 / (windowHeight - 1.0);
	SetPixelShaderConstant(registerID, screenScale, 0, 1, 1);
}

#endif
