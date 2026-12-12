#ifndef RNDTEXTURE_HPP
#define RNDTEXTURE_HPP

#include "RndTexture.h"
#include "../system/rndDeviceManager.h"












inline void TRndTexture::CalculateCurrentFrame() // FUNCTION: SHH 0x11067450
{
	if (NumFrames() > 1 && m_bAutoplayAnimation)
	{
		const unsigned int tick = static_cast<unsigned int>(m_fps * TRndDeviceManager::GetTimeSecs());
		const unsigned int frame = tick % NumFrames();

		m_prevFrame = m_curFrame;
		m_curFrame = static_cast<short>(frame);
	}
}

#endif
