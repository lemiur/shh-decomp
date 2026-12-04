// include: c:\slayer\PC
#include "StdDynArray.hpp"
#include "StdMathBound.h"
#include <Slayer/standard/StdBitField.h>
#include "../../../Slayer/Tools/HavokTools/GNavMesh/nm_area.h"

// FUNCTION: SHH 0x10675ce0 ?At@?$TArray@G@@QBEABGH@Z
// FUNCTION: SHH 0x10675ee0 ?At@?$TArray@UTBoundBox@@@@QBEABUTBoundBox@@H@Z
// FUNCTION: SHH 0x10675fd0 ?At@?$TArray@UTNMFaceSector@@@@QBEABUTNMFaceSector@@H@Z

template unsigned short const& TArray<unsigned short>::At(int)const ;
template TBoundBox const& TArray<TBoundBox>::At(int)const ;
template TNMFaceSector const& TArray<TNMFaceSector>::At(int)const ;

// FUNCTION: SHH 0x10675b50 ?IsSet@?$TBitField@$0EB@@@QBE_NI@Z
template bool TBitField<65>::IsSet(unsigned int) const;
