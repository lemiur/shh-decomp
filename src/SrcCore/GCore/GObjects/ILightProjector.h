#ifndef ILIGHTPROJECTOR_H
#define ILIGHTPROJECTOR_H

#include "IEntity.h"
#include "StdColor.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"

struct TRndTexture;
struct TRndPixelLight;
struct TGMAttachment;
struct TInstRenderData;

struct TLightProjector
{
	unsigned int m_nType;
	unsigned int m_nAttenuation;
	bool m_bIsShadowCaster;
	TRGB m_rgbColor;
	float m_fFOV;
	float m_fNearDistance;
	float m_fFarDistance;
	float m_fProjectionDepthBias;
	bool m_bUseCustomTexture;
	TString m_strCustomTexture;
	TResource<TRndTexture> m_hndTexture;
	TVector m_offset;
	TVector m_targetOffset;
	IInstancePtr<IObject> m_pAttachedTo;
	TString m_attachmentPointName;
	TGMAttachment* m_pAttachmentPoint;
	bool m_bRandomFlicker;
	float m_fFlickerColorRange;
	float m_fFlickerDistanceRange;
	bool m_bFlashOnce;
	float m_fAspectRatio;

	TLightProjector();
};

struct ILightProjector : public IEntity
{
	INSTANCE_DECLARE(ILightProjector, IEntity, true) // FUNCTION: SHH 0x104af650 // FUNCTION: SHH 0x104af680 // FUNCTION: SHH 0x104af710 // FUNCTION: SHH 0x104af740 // FUNCTION: SHH 0x104af760
private:
	TLightProjector m_aProjProps;
	TRndPixelLight* m_pLight;
	bool m_bDisabled;

public:
	ILightProjector();
	virtual ~ILightProjector();
	virtual void PreCache();
	virtual bool Init();
	virtual void Prop_Serialize();
	virtual void RenderSetup(const TGTickParams& params);
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	virtual void SlayEd_Init();
	void UpdateLightFromProps();
	TLightProjector* GetProperties();
	void SetProperties(TLightProjector* pProps);
	void Texture_Precache();
	bool IsEnabled();
};

#endif
