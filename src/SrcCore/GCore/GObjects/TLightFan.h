#ifndef TLIGHTFAN_H
#define TLIGHTFAN_H

#include "ILensFlare.h"
#include "../../../Slayer/Engine/eGraphics/Scene/RndLight.h"

struct TRndProjectorLight;

struct TLightFanProjector
{
	TString m_strSpotLightTexture;
	TRGB m_rgbColor;
	float m_fFOV;
	float m_fNearClip;
	float m_fFarClip;
	float m_intensity;
	bool m_bCastShadows;
	TRndLightAttenuationType m_attenuationType;
	TRndProjectorLight* m_pProjectorLight;
	TResource<TRndTexture> m_hndTexture;
	TLightFanProjector(); // tlightfan.cpp:17
	~TLightFanProjector(); // tlightfan.cpp:21
	void PreCache(); // tlightfan.cpp:50
	void Init(); // tlightfan.cpp:26
	void Clear(); // tlightfan.cpp:58
	TRndProjectorLight* GetProjector();
	float GetDistance();
	void Prop_Serialize(TScriptDef* pDef); // tlightfan.cpp:81
};

struct TLightFan
{
	TResource<TRndTexture> m_hndTexture;
	int m_nVerts;
	TString m_strTexture;
	TRGB m_rgbColor;
	float m_fAlpha;
	float m_fStartWidth;
	float m_fEndWidth;
	float m_fLength;
	int m_nWidthSegments;
	int m_nLengthSegments;
	bool m_bEnableProjector;
	TLightFanProjector m_aProjector;
	bool m_bDisableLightFan;
	void Clear(); // tlightfan.cpp:113
	TLightFan(); // tlightfan.cpp:101
	~TLightFan(); // tlightfan.cpp:108
	void Prop_Serialize(TScriptDef* pDef); // tlightfan.cpp:118
	void Init(); // tlightfan.cpp:133
	void Render(const TMatrix4& tmWorld); // tlightfan.cpp:160
	void Tick(float fTimeElapsed); // tlightfan.cpp:254
	void PreCache(); // tlightfan.cpp:150
};

struct TLightFanFlare
{
	TLightFan m_aFan;
	TLensFlare m_aLensflare;
	bool m_bEnableFan;
	bool m_bEnableFlare;
	bool m_bTurnedOn;
	TLightFanFlare(); // tlightfan.cpp:263
	~TLightFanFlare(); // tlightfan.cpp:267
	void Prop_Serialize(TScriptDef* pDef); // tlightfan.cpp:271
	void Init(); // tlightfan.cpp:279
	void Render(const TGTickParams& params, const TMatrix4& tmWorld); // tlightfan.cpp:291
	void Tick(float fTimeElapsed); // tlightfan.cpp:310
	void PreCache(); // tlightfan.cpp:285
	void SetEnabled(bool);
	TLensFlare* GetLensFlare(); // tlightfan.h:105
	TLightFan* GetLightFan(); // tlightfan.h:106
};

inline TLensFlare* TLightFanFlare::GetLensFlare()
{
	return m_bEnableFlare ? &m_aLensflare : 0;
}

inline TLightFan* TLightFanFlare::GetLightFan()
{
	return m_bEnableFan ? &m_aFan : 0;
}

#endif
