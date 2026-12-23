#include "RenderAPI.h"
#include "RndTextureProcedureData.h"














// Deletes all entries of the list; each entry gives its dynamic texture back to the texture manager.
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

