#ifndef FXSTRIPTEMPLATE_H
#define FXSTRIPTEMPLATE_H

#include "FXTemplate.h"
#include "FXModAttribute.h"
#include "FXStripSupport.h"
#include "TColorModel.h"
#include "StdSimple.h"
#include "../../../StdGlobal/StdGlobalResource.h"

struct TFXStripInstance;
struct TRndTexture;

struct TFXStripTemplate : public TFXTemplate
{
	RTTI_DECLARE_NO_ID(TFXStripTemplate, TFXTemplate)
	TFXStripTemplate();
	virtual bool PreCache();
	virtual void Serialize(TArchive& aArchive);
	virtual const char* GetStripID() const { return 0; }
	virtual TFXStripInstance* CreateInstance(TResource<TFXStripTemplate>&) const { return 0; }
	virtual TFXType GetType() const { return FXSTRIP; }
	virtual const char* GetName() const { return "StripFX"; }
	virtual void SetName(const char*) {}
	virtual bool IsNamed(const char* name) const { return StrICmp(name, GetName()) == 0; }
	virtual TString toString() const { return TString(static_cast<const char*>(0)); }
	virtual int GetBindingCount() const { return 0; }
	virtual const char* GetBindingName(int) const { return 0; }
	bool GetBindingIndex(int& index, const char* bindName) const;
	virtual bool SetDefaultBinding(int, const TVector&) { return false; }
	virtual bool GetDefaultBinding(int, TVector&) const { return false; }
	void Copy(const TFXStripTemplate& aSource);
	TFXStripTemplate& operator=(const TFXStripTemplate& aSource);
	virtual void ClearTextures();
	static void Setup();
	static void ResourceFree(void* pData);

	bool m_useSimpleTextureNamingConventions;
	TColorModel m_stripColor;
	TFXModTexUVAttribute m_uvScrollSpeed;
	TFXModAttribute m_stripAlpha;
	TFXModAttribute m_fadeInTime;
	TFXModAttribute m_fadeOutTime;
	TFXModAttribute m_fadeInRatio;
	TFXModAttribute m_fadeOutRatio;
	TFXModAttribute m_texLength;
	TFXModAttribute m_texFrameTime;
	TFXModAttribute m_endPointAlpha;
	TFXModAttribute m_baseAlpha;
	TFXModAttribute m_tipAlpha;
	TFXStripWaveDeformer m_deformer;
	float m_lifetime;
	float m_segLifetime;
	int m_textureFrames;
	bool m_persistent;
	bool m_addMode;
	bool m_UseHeatHaze;
	bool m_lifetimeFade;
	TString m_texturePath;
	TArray<TResource<TRndTexture> > m_textures;
};

#endif
