#ifndef SHV_TFLASHLIGHT_H
#define SHV_TFLASHLIGHT_H

#include "StdColor.h"
#include "StdString.h"
#include "../../SrcCore/GCore/TUtilityMatrix.h"
#include "../../Slayer/Standard/StdMathInterpolator.h"
#include "StdDynArray.h"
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

struct TRndPixelLight;
struct TFlashlightOmniProperties
{
	TRGB m_color;
	float m_fov;
	float m_nearClip;
	float m_farClip;
	float m_aspectRatio;
	bool m_useAttachmentPoint;
	bool m_bOffsetFromBlocker;
	float m_maxDistance;
	float m_minDistance;
	float m_minBrightness;
	float m_maxBrightness;
	bool m_bEnabled;
	bool m_bWithinRange;
	float m_currentBrightness;
	TMatrix4 m_currentMatrix;
	TVector m_offset;
	bool m_bRenderingNow;
	bool m_bPlayerOnly;
	bool m_bAlwaysOn;
	TRndPixelLight* m_pOmniLight;
	TFlashlightOmniProperties();
	void XML_Serialize(TXMLPropertyFormatter& f);
	void SynchronizeOmniRenderState(bool bStateOn);
	void RemoveFromRenderLists();
};

struct TLightEffectInfo;
struct TRndProjectorLight;
struct TRndModel;
struct TFlashlight
{
	static bool m_bOn;
	static float s_fOverrideRange;
	TFlashlight();
	~TFlashlight();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	bool Init();
	void InitInLevel();
	void TurnOn() { m_bOn = true; SnapInterpToTarget(); }
	void TurnOff() { m_bOn = false; }
	bool IsOn();
	TFlashlightProperties* GetProperties();
	void UpdateProjectorProperties();
	TFlashlightOmniProperties* GetOmniProperties();
	void UpdateOmniProperties();
	void SetSourceTrackCharacterJoint(ICharacter* pChar, TString& jointname, TVector& jointoffset);
	void SetSourceTrackCharacterJoint(ICharacter* pChar, int nJointID, TVector& jointoffset);
	void SetSourceTrackWorldPos(TVector& wldpos);
	void SetSourceTrackWorldMtx(TMatrix4& wldmtx);
	void SetSourceTrackObject(IObject* pObj, const TVector& originoffset);
	bool GetInterpTargetMode() const;
	void SetInterpTargetMode(bool val);
	void SetNextInterpTime(float);
	float GetNextInterpTime();
	void SetTargetTrackCharacterJoint(ICharacter* pChar, int nJointID, TVector& jointoffset);
	void SetTargetTrackCharacterJoint(ICharacter* pChar, TString& jointname, TVector& jointoffset);
	void SetTargetTrackWorldPos(TVector& wldpos);
	void SetTargetTrackWorldMtx(TMatrix4& wldmtx);
	void SetTargetTrackCharRelativeWithCamPitch(ICharacter* pChar, IObject* pCam, TVector& originoffset);
	void SetTargetTrackObject(IObject* pObj, const TVector& originoffset);
	void SetDebugEnabled(bool bState) { m_bDebug_Enabled = bState; }
	void RenderAtEndOfFrame();
	void GetTarget(IObject*);
private:
	void GetTarget(TVector& vFrom, TVector& vTo);
public:
	void GetTargetHitLocation(TVector* pLoc);
	void GetTargetFwdLocation(TVector*);
	void AddSourceLightEffect(TLightEffectInfo* pLEInfo);
	void AddTargetLightEffect(TLightEffectInfo* pLEInfo);
	void ClearSourceLightEffect();
	void HandleModelDestruction(TRndModel* pModel);
	void OnMapUnload();
	TRndProjectorLight* GetProjectorLight() { return m_pLight; }
	TVector GetLightDirection();
	void ExcludeLightsFromCharacter(ICharacter* pChar);
	void RemoveLightExclusionsFromCharacter(ICharacter* pChar);
	void LockoutCinematicOverride(bool bLockout) { m_bLockoutCinematicOverride = bLockout; }
	TUtilityMatrix m_SourceMtx;
	TUtilityMatrix m_TargetMtx;
	const TMatrix4& GetCurrentTargetMat() { return m_CurTargetMtx; }
	const TMatrix4& GetCurrentSourceMat();
	const TVector& GetCurrentDirection();
	void EnableParticleFogHighlighting(bool enabled, float interpTime) { m_partFogHighlighting = enabled; m_partFogHighlightingInterpTime = interpTime; }
	void SnapInterpToTarget();
private:
	void SetLightExclusion(ICharacter* pNewChar);
	virtual void UpdateAllLightPositions();
	void SetProjectorPosition();
	void SetOmniPosition();
	void SetPerPixelSpotPosition();
	void SetLightEffectsPositions();
	void UpdateLightEffectsStates();
	void TickOmniFlicker();
	TUtilityMatrix m_IterpConversionMtx;
	TInterpolator m_IterpMtx;
	IObject* m_pNextCam;
	ICharacter* m_pNextChar;
	int m_nNextJointID;
	ENUM_MATRIX_MODE m_eNextMode;
	float m_partFogHighlightingInterpTime;
	bool m_partFogHighlighting;
	float m_partFogHighlightFactor;
	TFlashlightProperties m_aProjProps;
	TFlashlightOmniProperties m_omniProp;
	TRndProjectorLight* m_pLight;
	TRndPixelLight* m_pSpotLight;
	bool m_bInterpTarget;
	bool m_bExcluded;
	TMatrix4 m_CurSourceMtx;
	TMatrix4 m_CurTargetMtx;
	TVector m_CurDirection;
	float m_TargetingBeamRadius;
	IObject* m_pObjectInLight;
	float m_fObjectInLightTime;
	TVector m_vContactPoint;
	TVector m_vContactNormal;
	bool m_bStaticContact;
	TArray<TLightEffectInfo *> m_dSourceLightEffects;
	TArray<TLightEffectInfo *> m_dTargetLightEffects;
	bool m_bLockoutCinematicOverride;
	bool m_bLockedDownForCinematic;
	bool m_bDebug_Enabled;
	float m_interpTime;
};

#endif
