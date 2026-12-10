#ifndef RNDTEXTUREPROCEDURE_DAMAGE_H
#define RNDTEXTUREPROCEDURE_DAMAGE_H

#include "RndTextureProcedure.h"
#include "RndTextureOperator_BlendBlit.h"
#include "RndTextureOperator_RenderImmToTexture.h"

struct TRndTextureProcedure_Damage : public TRndTextureProcedure
{
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x11078fc0
	static const char* XML_GetName() { return "TRndTextureProcedure"; }
	virtual void XML_Serialize(TXMLPropertyFormatter& f);

	TString readString1;
	TString readString2;
	unsigned int readUint;
	TArray<TString> textureNames;

	struct SplatState
	{
		SplatState() : SplatTextureIndex(0), BlendAmount(0.0f), DoGeometricSplat(false), PtrCamera(0), PtrImmGeometry(0) {}
		TRectangle Source;
		TRectangle Destination;
		unsigned int SplatTextureIndex;
		float BlendAmount;
		bool DoGeometricSplat;
		TRndCamera* PtrCamera;
		TRndImmGeometry* PtrImmGeometry;
		float DiffuseMask[4];
	};

	TRndTextureProcedure_Damage();
	virtual ~TRndTextureProcedure_Damage();
	void AddSplat(const SplatState& splat);
	void ClearSplats();
	virtual void SynchronizeForMultithreadingInternal();
	virtual void ExecuteUpdate();
	virtual void ExecuteVisible(TRndRenderable*) {} // FUNCTION: SHH 0x11078fe0
private:
	virtual TRndTextureProcedure* CreateInstance() const;
	enum BlitMethod
	{
		ALPHA_DAMAGE_METHOD = 0,
		DIFFUSE_DAMAGE_METHOD = 1,
		DAMAGE_PROCEDURE_NUM_BLIT_TYPES = 2
	};
	BlitMethod GetBlitTypeFromString(const char* pString) const;
	unsigned int GetSplatTextureIndex(unsigned int index) const;
	BlitMethod m_BlitMethod;
	TRndDynamicTexture* m_pOriginalDestinationTexture;
	TRndDynamicTextureMaskChannel m_OriginalDestinationTextureChannel;
	TRndDynamicTexture* m_pResultRenderTarget;
	unsigned int m_NumOfSplatsRendered;
	TSList<SplatState> m_SplatData;
	unsigned int m_NumOfSplatTextures;
	TRndDynamicTexture** m_ppSplatTexturePalette;
	TRndTextureOperator_BlendBlit m_BlendBlitOperator;
	TRndTextureOperator_RenderImmToTexture m_RenderImmToTextureOperator;
	TRndTextureProcedureData* m_pProcedureOutputData;
	virtual unsigned int GetOutputTextureSlotCount() { return 0; } // FUNCTION: SHH 0x11078ff0
	virtual TRndDynamicTexture* GetOutputTextureInternal(int) { return 0; } // FUNCTION: SHH 0x11079000
};

#endif
