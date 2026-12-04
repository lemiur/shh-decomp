#include "RndTextureProcedure_Damage.h"
#include "RndDynamicTextureManager.h"
#include "../../../Standard/StdDynArray.hpp"
#include "../../../Standard/StdMem_Track.h"




























TRndTextureProcedure_Damage::TRndTextureProcedure_Damage()
	: TRndTextureProcedure(TYPE_DAMAGE, 1, TIDString("UnNamed")), readUint(0), m_BlitMethod(ALPHA_DAMAGE_METHOD), m_pOriginalDestinationTexture(0), m_pResultRenderTarget(0), m_NumOfSplatsRendered(0), m_NumOfSplatTextures(0), m_ppSplatTexturePalette(0) // FUNCTION: SHH 0x11077bf0
{

	m_pProcedureOutputData = new TRndTextureProcedureData;

}



TRndTextureProcedure_Damage::~TRndTextureProcedure_Damage() // FUNCTION: SHH 0x11077da0
{
	if (m_ppSplatTexturePalette)
		delete[] m_ppSplatTexturePalette;

	if (m_pOriginalDestinationTexture)
		TRndDynamicTextureManager::ReleaseTexture(m_pOriginalDestinationTexture);

	if (m_pResultRenderTarget)
		TRndDynamicTextureManager::ReleaseTexture(m_pResultRenderTarget);
}



TRndTextureProcedure* TRndTextureProcedure_Damage::CreateInstance() const // STUB: SHH 0x11077ea0 // The palette and output texture copy paths need reconstruction.
{































	return 0;
}



TRndTextureProcedure_Damage::BlitMethod TRndTextureProcedure_Damage::GetBlitTypeFromString(const char* pString) const // STUB: SHH 0x110780a0 // The blit-name table and diagnostic need reconstruction.
{















	return DAMAGE_PROCEDURE_NUM_BLIT_TYPES;
}


void TRndTextureProcedure_Damage::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x110781b0 // The palette and destination texture XML fields need reconstruction.
{






















































}




void TRndTextureProcedure_Damage::SynchronizeForMultithreadingInternal() // FUNCTION: SHH 0x11078460
{



}


unsigned int TRndTextureProcedure_Damage::GetSplatTextureIndex(unsigned int index) const // FUNCTION: SHH 0x11078470
{
	if (m_BlitMethod == ALPHA_DAMAGE_METHOD)

		return index / RND_PROCTEXTUREMASKCHANNEL_NUMTYPES;

	else

		return index;

}



void TRndTextureProcedure_Damage::AddSplat(const TRndTextureProcedure_Damage::SplatState& splat) // STUB: SHH 0x110784a0 // The splat list insertion leaves a different caller frame.
{
	ASSERTMSG(GetSplatTextureIndex( splat.SplatTextureIndex )< m_NumOfSplatTextures, "Invalid splat texture index!");

	m_SplatData.PushBack(splat);
}



void TRndTextureProcedure_Damage::ClearSplats() // FUNCTION: SHH 0x11078560
{

	m_SplatData.Clear();


	m_NumOfSplatsRendered = 0;
}




void TRndTextureProcedure_Damage::ExecuteUpdate() // STUB: SHH 0x11078590 // The splat rendering and texture ownership paths need reconstruction.
{
































































































































}


// Compiler-generated in this object:
// FUNCTION: SHH 0x11078f60 ??_GTRndTextureProcedureData@@UAEPAXI@Z
// FUNCTION: SHH 0x11079020 ??_GTRndTextureProcedure_Damage@@UAEPAXI@Z
// STUB: SHH 0x11079060 ??0SplatState@TRndTextureProcedure_Damage@@QAE@ABU01@@Z

// FUNCTION: SHH 0x11079180 ??1?$TSList@USplatState@TRndTextureProcedure_Damage@@@@QAE@XZ
// FUNCTION: SHH 0x110791a0 ?Clear@?$TSList@USplatState@TRndTextureProcedure_Damage@@@@QAEXXZ
// STUB: SHH 0x11079210 ?PushBack@?$TSList@USplatState@TRndTextureProcedure_Damage@@@@QAEXABUSplatState@TRndTextureProcedure_Damage@@@Z // The SplatState copy and its list instantiations need byte verification.

template TSList<TRndTextureProcedure_Damage::SplatState>::~TSList();
template void TSList<TRndTextureProcedure_Damage::SplatState>::Clear();
template void TSList<TRndTextureProcedure_Damage::SplatState>::PushBack(const TRndTextureProcedure_Damage::SplatState&);
