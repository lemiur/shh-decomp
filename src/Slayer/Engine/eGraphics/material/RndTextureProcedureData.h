#ifndef RNDTEXTUREPROCEDUREDATA_H
#define RNDTEXTUREPROCEDUREDATA_H

#include "../../../Standard/StdList.h"
#include "RndDynamicTextureManager.h"
struct TRndDynamicTexture;
struct TRndTextureProcedureDataList;

enum TRndProceduralTextureDataType
{
	RND_PROCEDURALTEXTUREDATATYPE_TEXTURE = 0,
	RND_PROCEDURALTEXTUREDATATYPE_NUMTYPES = 1
};

struct TRndTextureProcedureData
{
	TRndTextureProcedureData() : m_Type(RND_PROCEDURALTEXTUREDATATYPE_TEXTURE), m_StreamIndex(0), m_pTexture(0) {}
	virtual ~TRndTextureProcedureData() { if (m_pTexture) TRndDynamicTextureManager::ReleaseTexture(m_pTexture); }

	TRndProceduralTextureDataType GetType() const;
	void SetType(TRndProceduralTextureDataType type);
	TRndDynamicTexture* GetTexture();
	void SetTexture(TRndDynamicTexture* pTexture) { m_pTexture = pTexture; }
	unsigned int GetStreamIndex() const;
	void SetStreamIndex(unsigned int index);

protected:
	TRndProceduralTextureDataType m_Type;
	unsigned int m_StreamIndex;
	TRndDynamicTexture* m_pTexture;
};

struct TRndTextureProcedureDataList : public TSList<TRndTextureProcedureData*>
{
	~TRndTextureProcedureDataList() { ClearList(); }
	void ClearList();
};

#endif
