#ifndef RNDMATERIAL_PARTICLE_H
#define RNDMATERIAL_PARTICLE_H

#include "Material/RndMaterial.h"
#include "../platform_specific/dx9/RndDriver_DX9.h"

enum TRndParticleShaderCase
{
	RND_PARTICLE_SHADER_NORMAL = 0,
	RND_PARTICLE_SHADER_REFRACTION = 1,
	RND_PARTICLE_SHADER_VOLUMETRIC = 2,
	RND_PARTICLE_SHADER_NORMAL_VOLUMETRIC = 2,
	RND_PARTICLE_SHADER_REFRACTION_VOLUMETRIC = 3,
	RND_PARTICLE_SHADER_NUM_CASES = 4,
};

enum TRndParticleDepthCase
{
	RND_PARTICLE_DEPTH_DISABLED = 0,
	RND_PARTICLE_DEPTH_ENABLED = 1,
	RND_PARTICLE_DEPTH_NUM_CASES = 2,
};

enum TRndParticleBlendCase
{
	RND_PARTICLE_BLEND_AVERAGE = 0,
	RND_PARTICLE_BLEND_ADD = 1,
	RND_PARTICLE_BLEND_NUM_CASES = 2,
};

struct TRndMaterial_Particle : public TRndMaterial
{
private:
	void ProcessVisualHints(TRndRenderable* pRenderable, bool& bUseSunlight, unsigned int& numProjectors, unsigned int& numPerPixels, bool& bUseLightmaps, bool& bLightAsStatic);
public:
	TRndParticleShaderCase m_shaderMode;
	TRndMaterial_Particle();
	virtual ~TRndMaterial_Particle();
	virtual void LoadFromArchive(TArchive& archive, bool ignoreTextures);
	virtual void Enable();
	static TResource<TRndMaterial>& GetMaterial(TRndMaterialType type, TRndParticleDepthCase depth, TRndParticleBlendCase blend, TRndParticleShaderCase shader);
	static void Init();
	static void ShutDown();
	static void LoadShaders();
	static void UnloadShaders();
	virtual void AttachToRenderable(TRndRenderable* pRenderable);
	virtual void DetachFromRenderable(TRndRenderable* pRenderable);
	virtual void Render(TRndRenderable* pRenderable);
	void SetShaders(unsigned int bIsLit);
};

struct TRndParticleMaterial
{
	TResource<TRndMaterial> m_pMaterial;

	TRndParticleMaterial();
	void Destroy();
};

struct TRndParticleShader
{
	TRndVShader* m_pVShader[2];
	TRndPShader* m_pPShader[12];
	TRndVShader* m_pVShaderTable[4][3];
	TRndPShader* m_pPShaderTable[4][3];

	TRndParticleShader();
	void Create(const char* name);
	void Destroy();
};

struct TRndParticleMaterialGroup
{
	TRndParticleMaterial m_materialCase[RND_PARTICLE_DEPTH_NUM_CASES][RND_PARTICLE_BLEND_NUM_CASES][RND_PARTICLE_SHADER_NUM_CASES];

	void Destroy();
	void Create(TRndMaterialType type);
};

void TRndMaterial_Particle_SetConstant();

inline void TRndMaterial::SetTextureDepth(unsigned int textureID, TRndTexture* pTexture) // RndMaterial.hpp:335
{
	TRndDriver::SetDepthTexture(textureID, pTexture, false);
}

#endif
