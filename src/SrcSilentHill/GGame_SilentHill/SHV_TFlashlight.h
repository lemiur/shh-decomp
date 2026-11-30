#ifndef SHV_TFLASHLIGHT_H
#define SHV_TFLASHLIGHT_H

#include "StdColor.h"
#include "StdString.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"

struct TRndTexture;
struct TXMLPropertyFormatter;
struct TFlashlightProperties {
	unsigned int m_nType; /* +0x000 */
	unsigned int m_nAttenuation; /* +0x004 */
	float m_fAttenuationPower; /* +0x008 */
	bool m_bIsShadowCaster; /* +0x00C */
	TRGB m_rgbColor; /* +0x010 */
	float m_fFOV; /* +0x01C */
	float m_fNearDistance; /* +0x020 */
	float m_fFarDistance; /* +0x024 */
	float m_fProjectionDepthBias; /* +0x028 */
	bool m_bUseCustomTexture; /* +0x02C */
	TString m_strCustomTexture; /* +0x030 */
	TResource<TRndTexture> m_hndTexture; /* +0x034 */
	bool m_bRandomFlicker; /* +0x038 */
	float m_fFlickerColorRange; /* +0x03C */
	float m_fFlickerDistanceRange; /* +0x040 */
	bool m_bFlashOnce; /* +0x044 */
	float m_fAspectRatio; /* +0x048 */
	bool m_bEnabled; /* +0x04C */
	float m_fZoffset; /* +0x050 */
	TFlashlightProperties(); // shv_tflashlight.cpp:53
	void XML_Serialize(TXMLPropertyFormatter& f); // shv_tflashlight.cpp:66
}; // sizeof 0x54

#endif
