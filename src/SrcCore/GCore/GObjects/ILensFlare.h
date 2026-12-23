#ifndef ILENSFLARE_H
#define ILENSFLARE_H

#include "IEntity.h"
#include "GOTypes.h"
#include "../../../Slayer/Standard/StdColor.h"
#include "../../../Slayer/Standard/StdDynArray.h"
#include "../../../Slayer/Standard/StdMathMatrix.h"
#include "../../../Slayer/Standard/StdMathBound.h"
#include "StdGlobalResource.h"

struct TFXParticleBasic;
struct TRndParticleGeom;
struct TRndTexture;
struct TParticleRenderAttributes;

enum lensType
{
	ltGlow = 1,
	ltReflection = 2
};
// Look of one glow in a lens flare: size, aspect ratio, angle, texture frame, tint and alpha.
struct TLens_GlowElement
{
	float m_fSize;
	float m_fAspect;
	float m_fAngle;
	int m_nFrame;
	TRGB m_rgbTint;
	float m_fAlpha;




















	// Starts as a white, opaque glow of size 1 with no rotation.
	TLens_GlowElement() // FUNCTION: SHH 0x10735950
		: m_fSize(1.0f), m_fAspect(1.0f), m_fAngle(0.0f), m_nFrame(0), m_fAlpha(1.0f)
	{
		m_rgbTint.Set(1.0f, 1.0f, 1.0f);
	}
	virtual lensType GetType() { return ltGlow; } // FUNCTION: SHH 0x10734fe0
	virtual void Prop_Serialize(TPropertySystem* pPropertySystem); // ilensflare.cpp:28
	bool Serialize(TArchive& aArchive, TString& strError); // ilensflare.cpp:38
};
// One reflection of a lens flare: a glow plus its position along the line through the screen centre.
struct TLens_ReflectElement : public TLens_GlowElement
{
	float m_fPosition;





	TLens_ReflectElement() : m_fPosition(0.5f) {}
	// Marks this element as a reflection rather than a plain glow.
	virtual lensType GetType() { return ltReflection; } // FUNCTION: SHH 0x10734ed0
	virtual void Prop_Serialize(TPropertySystem* pPropertySystem); // ilensflare.cpp:62
	bool Serialize(TArchive& aArchive, TString& strError); // ilensflare.cpp:68
};


TArchive& operator<<(TArchive& aArchive, TLens_GlowElement& aElement);
TArchive& operator<<(TArchive& aArchive, TLens_ReflectElement& aElement);
// Settings that decide when a lens flare fades, is hidden or washes out the screen.
struct TLensFlare_RenderOpts : public TPropertyGroupInterface
{
	float m_fFadeInTimeInv;
	float m_fFadeOutTimeInv;
	float m_fWashoutAngleInv;
	float m_fDistanceFadeBeginSq;
	float m_fDistanceFadeEndSq;
	float m_fVisibilityTestTime;
	float m_fFadeInTime;
	float m_fFadeOutTime;
	float m_fDistanceFadeBegin;
	float m_fDistanceFadeEnd;
	float m_fViewFadeAngleBegin;
	float m_fViewFadeAngleEnd;
	float m_fEdgeFadeDistance;
	float m_fBoundSphere;
	TRGB m_rgbWashoutColor;
	float m_fWashoutAngle;
	float m_fMaxWashAlpha;
	unsigned int m_flgOptions;

















	// Starts with fades of 0.1 seconds in and 0.25 seconds out, a 2.5% screen edge fade and a 30 degree washout
	// angle. The distance fade is off, and so are all options: the fade by viewing angle, from 65 to 90
	// degrees, has no effect until its option is switched on.
	TLensFlare_RenderOpts() // FUNCTION: SHH 0x10733a00
		: m_fVisibilityTestTime(0.3333f), m_fFadeInTime(0.1f), m_fFadeOutTime(0.25f),
		  m_fViewFadeAngleBegin(65.0f), m_fViewFadeAngleEnd(90.0f), m_fEdgeFadeDistance(2.5f),
		  m_fBoundSphere(0.0f), m_fWashoutAngle(30.0f), m_fMaxWashAlpha(0.8f), m_flgOptions(0)
	{
		m_fDistanceFadeBegin = 0.0f;
		m_fDistanceFadeEnd = 0.0f;
	}
	virtual void Init(); // ilensflare.cpp:119
	virtual void Prop_Serialize(TPropertySystem* pPropertySystem); // ilensflare.cpp:133
};
// The glows of a lens flare, which share one texture.
struct TLensGlow : public TPropertyGroupInterface
{
	TString m_strGlowTxr;
	float m_fPullDistance;
	float m_fFadeDistance;
	TArray<TLens_GlowElement> m_dGlowElements;
	TLensGlow() : m_fPullDistance(0.0f), m_fFadeDistance(0.0f) {} // FUNCTION: SHH 0x10733b60
	virtual void Prop_Serialize(TPropertySystem* pPropertySystem); // ilensflare.cpp:87
};
// The reflections of a lens flare, which share one texture.
struct TLensReflect : public TPropertyGroupInterface
{
	TString m_strReflectionsTxr;
	TArray<TLens_ReflectElement> m_dReflectElements;
	virtual void Prop_Serialize(TPropertySystem* pPropertySystem); // ilensflare.cpp:104
};
// A lens flare: glows at the light and reflections across the screen, faded by what the camera sees.
struct TLensFlare : public TPropertyGroupInterface
{
	enum EState
	{
		EOn = 0,
		EOff = 1,
		EFadeIn = 2,
		EFadeOut = 3
	};
	void CalculateTextureFrameCounts(); // ilensflare.cpp:456
	void CalculateOffsets(); // ilensflare.cpp:498
	TString m_strLensFlareName;
	TLensGlow m_aGlow;
	TLensReflect m_aReflect;
	unsigned int m_flgOptions;
	TLensFlare_RenderOpts m_aRenderOptions;
	TResource<TRndTexture> m_hndGlowTxr;
	unsigned short m_usGlowTxrCount;
	unsigned short m_usGlowCount;
	TFXParticleBasic* m_pGlowList;
	TRndParticleGeom* m_pGlowGeom;
	TResource<TRndTexture> m_hndReflectionsTxr;
	unsigned short m_usReflectTxrCount;
	unsigned short m_usReflectCount;
	TFXParticleBasic* m_pReflectionList;
	TRndParticleGeom* m_pReflectionGeom;
	float m_fTimeToCheckVisibility;
	unsigned int m_uCollisionTestFlags;
	TLensFlare::EState m_aState;
	unsigned short m_aGlowRenderType;
	float m_fStateTime;
	float m_fFadeValue;
	float m_fAngle;
	float m_fFadeAngleInv;
	bool m_bIsPositionDirty;
	TMatrix4 m_tmMatrix;
	TLensFlare(); // ilensflare.cpp:174
	TLensFlare(const TLensFlare& aSrc); // ilensflare.cpp:242
	virtual ~TLensFlare(); // ilensflare.cpp:184
	TLensFlare& operator=(const TLensFlare& aSrc); // ilensflare.cpp:188
	void Cleanup(); // ilensflare.cpp:247
	void PreCache(); // ilensflare.cpp:345
	bool Init(); // ilensflare.cpp:275
	bool Init_LensFlare(); // ilensflare.cpp:357
	bool Init_PoolProperties(); // ilensflare.cpp:390
	void UpdateLens(float fTimeElapsed, const TMatrix4& tmCamera); // ilensflare.cpp:630
	void UpdatePosition(const TMatrix4& tmMatrix); // ilensflare.cpp:877
	void UpdatePosition(const TVector& vPosition); // ilensflare.cpp:887
	void CountElements(); // ilensflare.cpp:897
	void Render(const TMatrix4& tmCamera); // ilensflare.cpp:949
	void Render(const TMatrix4& tmCamera, const TRGBA& washOutColor); // ilensflare.cpp:974
	bool Apply_ScreenEdgeFade(); // ilensflare.cpp:515
	void SetFade(float fFade) { m_fFadeValue = fFade; } // ilensflare.h:229
	void GetRenderAttributes_Glow(TParticleRenderAttributes& aRenderAttribs); // ilensflare.cpp:916
	void GetRenderAttributes_Reflections(TParticleRenderAttributes& aRenderAttribs); // ilensflare.cpp:933
	const TFXParticleBasic* GetList_Glows();
	const TFXParticleBasic* GetList_Reflections();
	TArray<TLens_GlowElement>& GetGlows();
	TArray<TLens_ReflectElement>& GetReflections();
	const char* GetName();
	void SetName(const char*);
	bool GetFadeAngleData(float& fFadeBegin, float& fFadeEnd); // ilensflare.cpp:1063
	const TMatrix4& GetMatrix();
	const TVector& GetPosition() const;
	const TLensFlare_RenderOpts& GetRenderOptions() { return m_aRenderOptions; } // ilensflare.h:247
	virtual void Prop_Serialize(TPropertySystem* pPropertySystem); // ilensflare.cpp:1075
	static void* ResourceSerialize(TArchive& aArchive); // ilensflare.cpp:1086
	static void ResourceFree(void* pData); // ilensflare.cpp:1107
	static void Setup(); // ilensflare.cpp:1112
};
// Level object that places a lens flare in the world.
struct ILensFlare : public IEntity
{







































	INSTANCE_DECLARE(ILensFlare, IEntity, true) // FUNCTION: SHH 0x107340c0 // FUNCTION: SHH 0x107340f0 // FUNCTION: SHH 0x10734180 // FUNCTION: SHH 0x107341b0 // FUNCTION: SHH 0x107341d0
protected:
	TString m_strLensFlareName;
	TLensFlare m_aLensFlare;
	TLensFlare* m_pLensFlare;
	TBoundSphere m_boundSphere;
private:
	float m_fLength;
	int m_nQuantity;
	bool m_bLockToWorld;
	TRGBA m_washOutColor;
	float m_LastTimeStamp;
public:
	ILensFlare(); // ilensflare.cpp:1125
	virtual ~ILensFlare(); // ilensflare.cpp:1138
	void Cleanup(); // ilensflare.cpp:1143
	TMatrix4 GetInterpolatedMatrix(int ii); // ilensflare.cpp:1253
	int GetLensFlareCount() { return m_nQuantity; } // ilensflare.h:286
	void SetLensFlare(TLensFlare* pLensFlare); // ilensflare.cpp:1153
	TLensFlare* GetLensFlare() { return m_pLensFlare; } // ilensflare.h:290
	virtual bool Init(); // ilensflare.cpp:1271
	virtual void SlayEd_Init(); // ilensflare.cpp:1207
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // ilensflare.cpp:1217
	virtual int SlayEd_Tick(float fElapsed); // ilensflare.cpp:1232
	virtual void SlayEd_Trigger(); // ilensflare.cpp:1249
	virtual void RenderSetup(const TGTickParams& params); // ilensflare.cpp:1299
	virtual bool Render_Init(); // ilensflare.cpp:1325
	virtual void Prop_Serialize(); // ilensflare.cpp:1356
	static bool Init_Pool(TFXParticleBasic*& pPool, int nCount); // ilensflare.cpp:1164
	bool IsLockedToWorld();
	TRGBA GetWashoutColor() { return m_washOutColor; } // ilensflare.h:315
	bool m_bSerializeOut;
};

#endif
