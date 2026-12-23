#ifndef ILENSGLOW_H
#define ILENSGLOW_H

#include "ILensFlare.h"

struct TScriptDef;
struct TInstRenderData;
struct TGTickParams;
// A lens glow with its own texture and position, which can fade with distance and be pulled to the camera.
struct TGlow : public TLens_GlowElement
{
	TString m_strTexture;
	float m_fFadeDistance;
	float m_fPullDistance;
	TResource<TRndTexture> m_hndTexture;
	float m_fFadeDistanceSq;
	TVector m_vPosition;

	TGlow();
	void PreCache();
	bool Init();
	void InitParticle(TFXParticleBasic* pGlow);
	void UpdateGlow(TFXParticleBasic* pGlow, const TMatrix4& tmCamera);
	void SetPosition(const TVector& vPosition);
	const TVector& GetPosition();
	TResource<TRndTexture>& GetTexture();
	virtual void Prop_Serialize(TScriptDef* pScriptDef);
};



// Starts at the world origin with no texture and no distance fade or pull.
inline TGlow::TGlow() // FUNCTION: SHH 0x1073aa00
	: m_fFadeDistance(0.0f), m_fPullDistance(0.0f), m_fFadeDistanceSq(0.0f), m_vPosition(0.0f, 0.0f, 0.0f)
{
}
// Returns the world position of the glow.
inline const TVector& TGlow::GetPosition()
{
	return m_vPosition;
}
// Returns the glow texture, which is empty until Init() has loaded it.
inline TResource<TRndTexture>& TGlow::GetTexture()
{
	return m_hndTexture;
}
// Level object that draws one glow, or a row of glows along its forward axis.
struct ILensGlow : public IEntity
{



	INSTANCE_DECLARE(ILensGlow, IEntity, true) // FUNCTION: SHH 0x1073aad0 // FUNCTION: SHH 0x1073ab00 // FUNCTION: SHH 0x1073ab90 // FUNCTION: SHH 0x1073abc0 // FUNCTION: SHH 0x1073abe0
private:
	TFXParticleBasic* m_pParticleList;
	TGlow m_aGlowData;
	TRndParticleGeom* m_pGeom;
	int m_nNumberOfGlows;
	float m_fDistance;
	bool m_bEndValues;
	float m_fEndSize;
	float m_fEndAlpha;
	TMatrix4 m_tmCamera;
	bool m_bShowDistanceMarker;
	bool m_bHideIcon;

	void ReleaseParticles();

public:
	ILensGlow();
	virtual ~ILensGlow();
	virtual void PreCache();
	virtual bool Init();
	virtual bool Init_Pool(TFXParticleBasic*& pPool, int nCount);
	virtual void Prop_Serialize();
	virtual void SlayEd_Init();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	virtual void Tick(const TGTickParams& params);
	virtual void RenderSetup(const TGTickParams& params);
	virtual void Singleton_OnMapEvent(const char* pszMapName, EMapEvent mapEvent, unsigned int flags);

	TGlow& GetGlow();
	float GetDistance();
	void SetCamera(const TMatrix4&);
	int GetGlowCount();
	static TVector GetInterpolatedPosition(int nIdx, int nCount, float fDistance, const TMatrix4& tmObject);



	// Returns true when the glows change along the row towards a separate end size and end alpha.
	virtual bool HasEndValues() { return m_bEndValues; } // FUNCTION: SHH 0x1073abf0
	virtual float GetEndSize() { return m_fEndSize; } // FUNCTION: SHH 0x1073ac10
	virtual float GetEndAlpha() { return m_fEndAlpha; } // FUNCTION: SHH 0x1073ac30
};

#endif
