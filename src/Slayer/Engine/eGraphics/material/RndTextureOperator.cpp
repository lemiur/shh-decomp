#include "RenderAPI.h"
#include "RndTextureOperator_BlendBlit.h"
#include "../../../Standard/StdAssert.h"
#include "../../../Standard/StdMem_Track.h"













static const char* g_OperatorTypeStrings[] = // GLOBAL: SHH 0x11900bac
{
	"Base",
	"BlendBlit"
};




const char* TRndTextureOperator::GetStringFromType(TRndTextureOperatorType type) // FUNCTION: SHH 0x1106d590
{
	ASSERT(type < RND_TEXTUREOPERATOR_NUMTYPES);
	return g_OperatorTypeStrings[type];
}



TRndTextureOperatorType TRndTextureOperator::GetTypeFromString(const char* strType) // FUNCTION: SHH 0x1106d5d0
{
	TString temp(strType);
	// The original searches the full enum range even though the name table has two entries.
	for (unsigned int i = 0; i < RND_TEXTUREOPERATOR_NUMTYPES; ++i)
	{
		if (temp == g_OperatorTypeStrings[i])
			return static_cast<TRndTextureOperatorType>(i);
	}


	ASSERTMSG(FALSE, "Invalid operator type!");
	return RND_TEXTUREOPERATOR_NUMTYPES;
}



TRndTextureOperator* TRndTextureOperator::CreateOperator(TRndTextureOperatorType type) // FUNCTION: SHH 0x1106d6e0
{
	TRndTextureOperator* pOperator = 0;

	switch (type)
	{
	case RND_TEXTUREOPERATOR_BLENDBLIT:
		pOperator = new TRndTextureOperator_BlendBlit;
		break;

	default:
		ASSERTMSG(FALSE, "Unknown operator type!");
		pOperator = 0;
		break;
	}
	// The original writes the type even when the assertion leaves a null operator.
	pOperator->m_Type = type;
	return pOperator;
}
