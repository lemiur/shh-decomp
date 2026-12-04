#include "RndTextureProcedureData.h"
















void TRndTextureProcedureDataList::ClearList() // FUNCTION: SHH 0x1106e8f0
{
	for (iterator iter = begin(); iter != end(); ++iter)
	{



		TRndTextureProcedureData* pData = *iter;
		delete pData;
	}


	Clear();
}

// FUNCTION: SHH 0x1106e9a0 ?Clear@?$TSList@PAUTRndTextureProcedureData@@@@QAEXXZ
template void TSList<TRndTextureProcedureData*>::Clear();
