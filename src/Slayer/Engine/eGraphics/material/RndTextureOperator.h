#ifndef RNDTEXTUREOPERATOR_H
#define RNDTEXTUREOPERATOR_H

#include "RndTextureProcedureData.h"

enum TRndTextureOperatorType
{
	RND_TEXTUREOPERATOR_BASE,
	RND_TEXTUREOPERATOR_BLENDBLIT,
	RND_TEXTUREOPERATOR_RENDERIMMTOTEXTURE,
	RND_TEXTUREOPERATOR_OVERRIDERENDERMODELTOTEXTURE,
	RND_TEXTUREOPERATOR_NUMTYPES
};

struct TRndTextureOperator
{
	TRndTextureOperator() : m_Type(RND_TEXTUREOPERATOR_BASE), m_Complexity(0) {}
	virtual ~TRndTextureOperator() { m_OutputDataList.ClearList(); }
	virtual void Execute() = 0;
	virtual TRndTextureOperator* CreateInstance() const = 0;

protected:
	TRndTextureOperatorType m_Type;
	unsigned int m_Complexity;
	TRndTextureProcedureDataList m_OutputDataList;
public:
	static const char* GetStringFromType(TRndTextureOperatorType type);
	static TRndTextureOperatorType GetTypeFromString(const char* strType);
	static TRndTextureOperator* CreateOperator(TRndTextureOperatorType type);
};

#endif
