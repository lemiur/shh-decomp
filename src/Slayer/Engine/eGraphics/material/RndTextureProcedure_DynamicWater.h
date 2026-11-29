#ifndef RNDTEXTUREPROCEDURE_DYNAMICWATER_H
#define RNDTEXTUREPROCEDURE_DYNAMICWATER_H

#include "RndTextureProcedure.h"
#include "RndDynamicTexture.h"
#include "RndTextureOperator_RenderProjectionToUV.h"

struct TRndTextureProcedure_DynamicWater : public TRndTextureProcedure
{
	static const int VertexTextureOutput = 1;
	static const int PixelTextureOutput = 0;

	TRndTextureProcedure_DynamicWater();
	virtual ~TRndTextureProcedure_DynamicWater();
	static void LoadShaders();
	static void UnloadShaders();
	void SetControlTextures(TResource<TRndTexture> initializingTexture, TResource<TRndTexture> dampeningTexture);
	void SetSimulationTimeStep(float time);
	void SetSimulationSubframeCount(int subframes);
	void SetWaterFriction(float friction);
	void SetGravityDampening(float gravity);
	void SetReflectionDampening(float reflection);
	void SetWaveSpeed(float waveSpeed);
	void ResetSim();
	TRndTexture* GetCurrentHeightmap();
	TRndTexture* GetCurrentSimulationTexture();
	TRndTexture* GetPreviousSimulationTexture();

	struct Splat
	{
		Splat() : x(0.0f), y(0.0f), magnitude(1.0f), radius(10.0f),
			position(0.0f, 0.0f, 0.0f), direction(0.0f, -1.0f, 0.0f), width(10.0f), meshID(-1) {}
		float x;
		float y;
		float magnitude;
		float radius;
		TVector position;
		TVector direction;
		float width;
		TResource<TRndModel> model;
		TResource<TRndTexture> m_pSplatTexture;
		int meshID;
	};

	void PeturbWater(Splat& newSplat);
	bool SplatsAreAvailable();
	int GetNumSplats();

private:
	void Init();
	void Release();
	void UpdateSimTextures();
	void UpdateHeightmap();
	void PeturbWaterPrivate(Splat& splat);

	bool m_bInitialized;
	float m_TimeStep;
	float m_WaveSpeed;
	float m_WaterFriction;
	float m_VertexDisplacementScale;
	float m_GravityDampening;
	float m_ReflectionDampening;
	float m_SimulationBounds;
	int m_SubframeCount;
	TRndDynamicTextureFormat m_waterSimTextureFormat;
	TRndDynamicTextureFormat m_waterHeightfieldTextureFormat;
	TResource<TRndTexture> m_pInitializingTexture;
	TResource<TRndTexture> m_pDampeningTexture;
	TRndDynamicTexture* m_pPreviousSimTexture;
	TRndDynamicTexture* m_pCurrentSimTexture;
	TRndDynamicTexture* m_pCurrentHeightmap;
	unsigned int m_NumSplats;
	enum { RND_TEXTUREPROCEDURE_DYNAMICWATER_MAXSPLATS = 64 };
	Splat m_Splats[RND_TEXTUREPROCEDURE_DYNAMICWATER_MAXSPLATS];
	TRndTextureOperator_OverrideModelRenderToTexture m_projectionOperator;

public:
	virtual const char* XML_GetInstName() const { return XML_GetName(); }
	static const char* XML_GetName() { return "TRndTextureProcedure_DynamicWater"; }
	virtual void XML_Serialize(TXMLPropertyFormatter& formatter);

protected:
	virtual void SynchronizeForMultithreadingInternal();
	virtual TRndTextureProcedure* CreateInstance() const;
	virtual unsigned int GetOutputTextureSlotCount() { return 2; }
	virtual TRndDynamicTexture* GetOutputTextureInternal(int slotIndex);

public:
	virtual void ExecuteUpdate();
	virtual void ExecuteVisible(TRndRenderable*) {}
};

#endif
