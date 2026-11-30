#include "StdDynArray.hpp"

struct TXMLSpecialFX;
struct TXMLEffectsGroup;

// FUNCTION: SHH 0x10825180 ?Reset@?$TArray@PAUTXMLSpecialFX@@@@QAEXXZ
// FUNCTION: SHH 0x10826700 ?At@?$TArray@PAUTXMLEffectsGroup@@@@QBEABQAUTXMLEffectsGroup@@H@Z

template void TArray<TXMLSpecialFX*>::Reset();
template TXMLEffectsGroup* const& TArray<TXMLEffectsGroup*>::At(int)const ;
