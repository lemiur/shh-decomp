#ifndef RNDTEXTURE_HPP
#define RNDTEXTURE_HPP

#include "RndTexture.h"
#include "../system/rndDeviceManager.h"










// Chooses the frame of an animated texture from the current time and its frame rate, so that it loops forever.
// Does nothing for a texture with one frame or when autoplay is off.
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
