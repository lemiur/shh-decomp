#include "StdIDString.hpp"
#include "StdDynArray.hpp"
#include "InstanceProperties.h"
#include "IInstance.h"
#include "InstanceManager.h"

struct TScriptDef;
namespace InstanceTemplates { struct TXMLPropertyTemplate; }

// FUNCTION: SHH 0x10336a40 ?Clear@?$TArray@UTIDString@@@@QAEXXZ
// FUNCTION: SHH 0x10337890 ?Clear@?$TArray@PAUTScriptDef@@@@QAEXXZ
// FUNCTION: SHH 0x103388e0 ?Reset@?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@QAEXXZ
// FUNCTION: SHH 0x10338c50 ??$Add@PBUTXMLPropertyTemplate@InstanceTemplates@@@?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@QAEXPBUTXMLPropertyTemplate@InstanceTemplates@@0@Z
// FUNCTION: SHH 0x10338fd0 ?CreateInstance@?$TScriptDefTemplate@UIInstance@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x10339150 ?GetTypeInfo@?$TScriptDefTemplate@UIInstance@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10339180 ?CreateDefaultInstance@?$TScriptDefTemplate@UIInstance@@@@MAEPAUIInstance@@XZ

template void TArray<TIDString>::Clear();
template void TArray<TScriptDef*>::Clear();
template void TArray<InstanceTemplates::TXMLPropertyTemplate>::Reset();
template void TArray<InstanceTemplates::TXMLPropertyTemplate>::Add<InstanceTemplates::TXMLPropertyTemplate const*>(InstanceTemplates::TXMLPropertyTemplate const*, InstanceTemplates::TXMLPropertyTemplate const*);
template IInstance* TScriptDefTemplate<IInstance>::CreateInstance();
template TTypeInfoPrim TScriptDefTemplate<IInstance>::GetTypeInfo();
template IInstance* TScriptDefTemplate<IInstance>::CreateDefaultInstance();
// FUNCTION: SHH 0x103389c0 ?Add@?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@QAEXABU1@@Z
template void TArray<InstanceTemplates::TXMLPropertyTemplate>::Add(TArray<InstanceTemplates::TXMLPropertyTemplate> const&);
// FUNCTION: SHH 0x10338380 ??4?$TArray@UTXMLPropertyTemplate@InstanceTemplates@@@@QAEAAU0@ABU0@@Z
template TArray<InstanceTemplates::TXMLPropertyTemplate>& TArray<InstanceTemplates::TXMLPropertyTemplate>::operator=(TArray<InstanceTemplates::TXMLPropertyTemplate> const&);
