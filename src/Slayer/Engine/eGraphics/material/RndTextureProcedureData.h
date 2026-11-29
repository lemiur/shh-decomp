#ifndef RNDTEXTUREPROCEDUREDATA_H
#define RNDTEXTUREPROCEDUREDATA_H

struct TRndDynamicTexture;
struct TRndTextureProcedureDataList;

enum TRndProceduralTextureDataType
{
	RND_PROCEDURALTEXTUREDATATYPE_TEXTURE = 0,
	RND_PROCEDURALTEXTUREDATATYPE_NUMTYPES = 1
};

struct TRndTextureProcedureData
{
	TRndTextureProcedureData();
	virtual ~TRndTextureProcedureData();

	TRndProceduralTextureDataType GetType() const;
	void SetType(TRndProceduralTextureDataType type);
	TRndDynamicTexture* GetTexture();
	void SetTexture(TRndDynamicTexture* pTexture);
	unsigned int GetStreamIndex() const;
	void SetStreamIndex(unsigned int index);

protected:
	TRndProceduralTextureDataType m_Type;
	unsigned int m_StreamIndex;
	TRndDynamicTexture* m_pTexture;
};

#endif
