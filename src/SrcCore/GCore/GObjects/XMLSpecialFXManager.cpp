#include "XMLSpecialFXManager.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"










INSTANCE_IMPLEMENT(TXMLSpecialFXManager, IObject) // FUNCTION: SHH 0x10818060 // FUNCTION: SHH 0x10818070 // FUNCTION: SHH 0x10818080 // FUNCTION: SHH 0x10818090 // FUNCTION: SHH 0x108180a0

struct TXMLSpecialFX;
struct TXMLEffectsGroup;

// FUNCTION: SHH 0x10825180 ?Reset@?$TArray@PAUTXMLSpecialFX@@@@QAEXXZ
// FUNCTION: SHH 0x10826700 ?At@?$TArray@PAUTXMLEffectsGroup@@@@QBEABQAUTXMLEffectsGroup@@H@Z

template void TArray<TXMLSpecialFX*>::Reset();
template TXMLEffectsGroup* const& TArray<TXMLEffectsGroup*>::At(int)const ;

// FUNCTION: SHH 0x108267f0 ?CreateInstance@?$TScriptDefTemplate@UTXMLSpecialFXManager@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<TXMLSpecialFXManager>::CreateInstance();
// FUNCTION: SHH 0x10826970 ?GetTypeInfo@?$TScriptDefTemplate@UTXMLSpecialFXManager@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<TXMLSpecialFXManager>::GetTypeInfo();
// FUNCTION: SHH 0x108269a0 ?CreateDefaultInstance@?$TScriptDefTemplate@UTXMLSpecialFXManager@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<TXMLSpecialFXManager>::CreateDefaultInstance();
