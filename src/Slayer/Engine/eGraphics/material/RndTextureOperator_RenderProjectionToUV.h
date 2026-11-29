#ifndef RNDTEXTUREOPERATOR_RENDERPROJECTIONTOUV_H
#define RNDTEXTUREOPERATOR_RENDERPROJECTIONTOUV_H

#include "RndTextureOperator.h"
#include "RndMaterial.h"
#include "../RndColor.h"
#include "../../../Standard/StdMathHomogeneousMatrix.h"
template<class T> struct TArray;
struct TRndDynamicTexture;
struct TRndVShader;
struct TRndPShader;
struct TRndModel;
struct TRndTexture;

struct TRndTextureOperator_OverrideModelRenderToTexture : public TRndTextureOperator
{
	TRndTextureOperator_OverrideModelRenderToTexture();
	virtual ~TRndTextureOperator_OverrideModelRenderToTexture();
	static void LoadShaders();
	static void UnloadShaders();
	virtual void Execute();
	void Execute(const TArray<int>& meshIndices, const TArray<int>& materialIndices);
	virtual TRndTextureOperator* CreateInstance() const;
	void BeginBatch();
	void ExecuteBatch();
	void ExecuteBatch(const TArray<int>& meshIndices, const TArray<int>& materialIndices);
	void EndBatch();
	TRndTexture* m_Texture;
	TMatrix4x4 m_ProjectionMatrix;
	float m_ProjectionNearClip;
	float m_ProjectionFarClip;
	TRndModel* m_Model;
	TRndDynamicTexture* m_RenderTarget;
	TRndFinalBlendType m_BlendType;
	int m_MappingChannel;
	TRndColor m_TintColor;
private:
	static const int NumberOfPossibleMappingChannels;
	static TRndVShader* m_VertexShaderUnskinned[3];
	static TRndVShader* m_VertexShaderSkinned[3];
	static TRndPShader* m_PixelShader;
	void UploadProjectionAttenuation();
	unsigned int m_BatchModeColorMask;
};


#endif
