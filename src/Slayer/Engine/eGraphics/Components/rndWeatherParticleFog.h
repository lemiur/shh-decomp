#ifndef RNDWEATHERPARTICLEFOG_H
#define RNDWEATHERPARTICLEFOG_H

#include "rndWeatherParticles.h"
#include "../../../Standard/StdColor.h"
#include "../../../StdGlobal/StdGlobalResource.h"

struct TRndTexture;
struct TRndImmStream;
struct TRndImmGeometry;
struct TRndColor;
struct TRndCamera;
struct TRndPixelLight;
struct TBoundBox;
enum TRndLightAttenuationType;

struct TRndWeatherParticleFog : public TRndWeatherParticleSys
{
public:
	struct TConeParams {
		TConeParams()
			: m_coneDensityScale(1.0f), m_coneDensityPower(1.0f),
			  m_coneDensityClamp(100.0f), m_coneAttenRange(100.0f), m_coneAttenPower(1.0f)
		{
		}
		float m_coneDensityScale;
		float m_coneDensityPower;
		float m_coneDensityClamp;
		float m_coneAttenRange;
		float m_coneAttenPower;
	};
	struct TParams {
		TParams();
		TRGB m_color;
		float m_minSize;
		float m_maxSize;
		float m_fadeInTime;
		TVector m_halfDistribSizeNear;
		TVector m_halfDistribSizeFar;
		float m_farFadeoutBegin;
		float m_farFadeoutDepth;
		float m_nearFadeoutBegin;
		float m_nearFadeoutDepth;
		float m_maxAlpha;
		float m_minRotSpeed;
		float m_maxRotSpeed;
		TVector m_minVel;
		TVector m_maxVel;
		float m_divisorBase;
		float m_divisorMult;
		float m_divisorMax;
		float m_averageNumParts;
		float m_systemMaxAlpha;
		int m_numParticles;
		float m_coneRadius;
		float m_coneHeight;
		TRndWeatherParticleFog::TConeParams m_frontCone;
		TRndWeatherParticleFog::TConeParams m_sideCone;
		TRndWeatherParticleFog::TConeParams m_interpCone;
		float m_windDir;
		float m_maxSpeed;
		float m_minSpeed;
		float m_worldYFadeoutBegin;
		float m_worldYFadeoutHeight;
		void InterpolateConeParams(float front0to1);
	};
private:
	static bool m_enable;
	static TMatrix4 sm_cameraMatrix;
	float m_intensity;
	enum {
		MAX_FOG_PARTICLES = 700,
	};
	struct TFogParticle {
		TFogParticle() // FUNCTION: SHH 0x111826e0
		{
			m_alpha = 0.0f;
			m_visible = false;
			m_size = 1.0f;
			m_pos.Set(1.0e38f, 1.0e38f, 1.0e38f);
			m_vel.Set(0.0f, 0.0f, 0.0f);
			m_rotSpeed = 0.001f;
			m_distFromCamera = 0.0f;
			m_rotation = 0.0f;
		}
		void GetBoundBox(TBoundBox&) const;
		float m_alpha;
		bool m_visible;
		float m_size;
		TVector m_pos;
		TVector m_vel;
		float m_rotSpeed;
		float m_distFromCamera;
		float m_rotation;
		TColor m_color;
	};
	struct TLinkAllocator;
	struct TLink {
		TLink();
		TRndWeatherParticleFog::TFogParticle* m_pPart;
		TRndWeatherParticleFog::TLink* m_pNext;
		void Add(TRndWeatherParticleFog::TFogParticle*, TRndWeatherParticleFog::TLinkAllocator*);
	};
	struct TLinkAllocator {
		TLinkAllocator();
		TRndWeatherParticleFog::TLink* New();
	private:
		int m_next;
		enum {
			NUM_LINKS = 256,
		};
		TRndWeatherParticleFog::TLink m_pool[256];
	};
	struct TSubEffect {
		TSubEffect();
		~TSubEffect();
		TRndWeatherParticleFog::TFogParticle m_particles[700];
		TResource<TRndTexture> m_pTexture;
		TRndWeatherParticleFog::TParams m_params;
		int m_numFogParticles;
		void RenderSubEffect(TRndImmStream& vtx);
		void TickSubEffect(float elapsedTime, bool hardReset);
		void Reset();
		void ResetParticles();
		void ApplyParams(const TRndWeatherParticleFog::TParams& p);
	private:
		void PushParticle(TRndImmStream& vtx, const TVector& pos, const TVector& normal, const TColor& color, float rotRadians, float particleSize);
	};
	static TRndWeatherParticleFog::TSubEffect m_theEffect;
	static TRndImmGeometry* m_pImmGeom;
	static TRndImmGeometry* m_pConeGeom;
	static TVector sm_flashlight_pos;
	static TVector sm_flashlight_dir;
	static float sm_flashlight_range;
	static float sm_flashlight_inner;
	static float sm_flashlight_outer;
	static TRndColor sm_flashlight_color;
	static TRndLightAttenuationType sm_flashlight_attenType;
	static float sm_flashlight_attenPower;
	static TMatrix4 sm_flashlight_matrix;
	static bool sm_flashlight_on;
	static bool sm_flashlight_delayThisFrame;
	static float sm_flashlight_intensity0to1;
	static int sm_coneCross;
	static int sm_coneRadial;
	static int sm_cameraCut;
	static TVector sm_cameraCutPos;
	static TRndTexture* m_pOffscreenBuffer;
	static TRndTexture* m_pPenetrationBuffer;
	static void CreateOffscreenBuffer();
	static void GenerateConeIntoVertexStream(float radius, float height, const TRGBA& color, int numSections);
	void DestroyOffscreenBuffer();
public:
	TRndWeatherParticleFog();
	~TRndWeatherParticleFog();
	static void LoadShaders();
	static void UnloadShaders();
	static void OnCameraCut(const TVector& cameraCutPos);
	void Refresh(const float elapsedTime);
	bool Tick(const TMatrix4& cameraMatrix, float elapsedTime, const bool bPausedRender);
	bool Render();
	void Reset(unsigned char a);
	void Release();
	virtual void OnMapUnload();
	static void DoAllRendering(TRndCamera* pCamera);
	static void PullLightParamsFromFlashlight(TRndPixelLight* pFlashLight, bool isOn, float intensity0to1);
	void Enable(bool enable);
	static void SetTexture(TResource<TRndTexture>& newTexture);
	void ApplyParams(const TRndWeatherParticleFog::TParams& params);
public:
	static void RenderParticleFogToOffscreenBuffer(TRndCamera* pCamera);
	static void ApplyToBackBuffer();
	static void PreAllocateTexturesAndShaders();
};

inline void TRndWeatherParticleFog::Enable(bool enable)
{
	bool oldEnable = m_enable;
	m_enable = enable;
	m_intensity = 0.0f;
	if (enable && !oldEnable)
	{
		Reset(0);
	}
}

inline void TRndWeatherParticleFog::SetTexture(TResource<TRndTexture>& newTexture)
{
	m_theEffect.m_pTexture = newTexture;
}

inline void TRndWeatherParticleFog::ApplyParams(const TParams& params)
{
	m_theEffect.ApplyParams(params);
}

#endif
