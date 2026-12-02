#include "StdDynArray.hpp"
#include "AIXML.h"
#include "TXMLPropertyFormatter.hpp"
#include "AIDatabase.h"
struct TXMLPropertyFormatter;
struct TAIXMLAttributeSetStanceData;

struct TAIStateBase;

// FUNCTION: SHH 0x1088c4e0 ?Clear@?$TArray@U?$TArray@PAUTAIStateBase@@@@@@QAEXXZ
// FUNCTION: SHH 0x1088c5a0 ?Add@?$TArray@U?$TArray@PAUTAIStateBase@@@@@@QAEHABU?$TArray@PAUTAIStateBase@@@@@Z
// FUNCTION: SHH 0x1088dcb0 ?At@?$TArray@U?$TArray@PAUTAIStateBase@@@@@@QAEAAU?$TArray@PAUTAIStateBase@@@@H@Z
// FUNCTION: SHH 0x1088dda0 ?Expand@?$TArray@U?$TArray@PAUTAIStateBase@@@@@@AAEXH@Z
// FUNCTION: SHH 0x1088de40 ?MoveToNewBuffer@?$TArray@U?$TArray@PAUTAIStateBase@@@@@@AAEXXZ
// FUNCTION: SHH 0x1088dec0 ??0?$TArray@PAUTAIStateBase@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10890b20 ?SetAllocLength@?$TArray@U?$TArray@PAUTAIStateBase@@@@@@QAEXH@Z
// FUNCTION: SHH 0x10890c80 ?Allocate@?$TArray@U?$TArray@PAUTAIStateBase@@@@@@CAPAU?$TArray@PAUTAIStateBase@@@@H@Z
// FUNCTION: SHH 0x108922b0 ?Erase@?$TArray@U?$TArray@PAUTAIStateBase@@@@@@QAEXPAU?$TArray@PAUTAIStateBase@@@@0@Z
// FUNCTION: SHH 0x108924a0 ??$Add@PBQAUTAIStateBase@@@?$TArray@PAUTAIStateBase@@@@QAEXPBQAUTAIStateBase@@0@Z
// FUNCTION: SHH 0x10893ee0 ?Reset@?$TArray@PAUTAIStateBase@@@@QAEXXZ

template void TArray<TArray<TAIStateBase*> >::Clear();
template int TArray<TArray<TAIStateBase*> >::Add(TArray<TAIStateBase*> const&);
template TArray<TAIStateBase*>& TArray<TArray<TAIStateBase*> >::At(int);
template void TArray<TArray<TAIStateBase*> >::Expand(int);
template void TArray<TArray<TAIStateBase*> >::MoveToNewBuffer();
template TArray<TAIStateBase*>::TArray(TArray<TAIStateBase*> const&);
template void TArray<TArray<TAIStateBase*> >::SetAllocLength(int);
template TArray<TAIStateBase*>* TArray<TArray<TAIStateBase*> >::Allocate(int);
template void TArray<TArray<TAIStateBase*> >::Erase(TArray<TAIStateBase*>*, TArray<TAIStateBase*>*);
template void TArray<TAIStateBase*>::Add<TAIStateBase* const*>(TAIStateBase* const*, TAIStateBase* const*);
template void TArray<TAIStateBase*>::Reset();
// FUNCTION: SHH 0x10890d90 ?Add@?$TArray@PAUTAIStateBase@@@@QAEXABU1@@Z
template void TArray<TAIStateBase*>::Add(TArray<TAIStateBase*> const&);
// FUNCTION: SHH 0x10893800 ??4?$TArray@PAUTAIStateBase@@@@QAEAAU0@ABU0@@Z
template TArray<TAIStateBase*>& TArray<TAIStateBase*>::operator=(TArray<TAIStateBase*> const&);

// FUNCTION: SHH 0x1088c760 ??0?$TArray@UTAIXMLAttributeSetStanceData@@@@QAE@XZ
template TArray<TAIXMLAttributeSetStanceData>::TArray();
// FUNCTION: SHH 0x1088df90 ?At@?$TArray@UTAIXMLAttributeSetStanceData@@@@QAEAAUTAIXMLAttributeSetStanceData@@H@Z
template TAIXMLAttributeSetStanceData& TArray<TAIXMLAttributeSetStanceData>::At(int);
// FUNCTION: SHH 0x10890e20 ?SetLength@?$TArray@UTAIXMLAttributeSetStanceData@@@@QAEXHABUTAIXMLAttributeSetStanceData@@@Z
template void TArray<TAIXMLAttributeSetStanceData>::SetLength(int, TAIXMLAttributeSetStanceData const&);
// FUNCTION: SHH 0x108924e0 ??0?$TArray@UTAIXMLAttributeSetStanceData@@@@QAE@ABU0@@Z
template TArray<TAIXMLAttributeSetStanceData>::TArray(TArray<TAIXMLAttributeSetStanceData> const&);
// FUNCTION: SHH 0x108925b0 ?Add@?$TArray@UTAIXMLAttributeSetStanceData@@@@QAEHABUTAIXMLAttributeSetStanceData@@@Z
template int TArray<TAIXMLAttributeSetStanceData>::Add(TAIXMLAttributeSetStanceData const&);
// FUNCTION: SHH 0x108927f0 ?Erase@?$TArray@UTAIXMLAttributeSetStanceData@@@@QAEXPAUTAIXMLAttributeSetStanceData@@0@Z
template void TArray<TAIXMLAttributeSetStanceData>::Erase(TAIXMLAttributeSetStanceData*, TAIXMLAttributeSetStanceData*);
// FUNCTION: SHH 0x108928f0 ?SetAllocLength@?$TArray@UTAIXMLAttributeSetStanceData@@@@QAEXH@Z
template void TArray<TAIXMLAttributeSetStanceData>::SetAllocLength(int);
// FUNCTION: SHH 0x10892a60 ?Expand@?$TArray@UTAIXMLAttributeSetStanceData@@@@AAEXH@Z
template void TArray<TAIXMLAttributeSetStanceData>::Expand(int);
// FUNCTION: SHH 0x108938e0 ??4?$TArray@UTAIXMLAttributeSetStanceData@@@@QAEAAU0@ABU0@@Z
template TArray<TAIXMLAttributeSetStanceData>& TArray<TAIXMLAttributeSetStanceData>::operator=(TArray<TAIXMLAttributeSetStanceData> const&);
// FUNCTION: SHH 0x108939c0 ?Add@?$TArray@UTAIXMLAttributeSetStanceData@@@@QAEXABU1@@Z
template void TArray<TAIXMLAttributeSetStanceData>::Add(TArray<TAIXMLAttributeSetStanceData> const&);
// FUNCTION: SHH 0x10893a50 ?Allocate@?$TArray@UTAIXMLAttributeSetStanceData@@@@CAPAUTAIXMLAttributeSetStanceData@@H@Z
template TAIXMLAttributeSetStanceData* TArray<TAIXMLAttributeSetStanceData>::Allocate(int);
// FUNCTION: SHH 0x10893aa0 ?MoveToNewBuffer@?$TArray@UTAIXMLAttributeSetStanceData@@@@AAEXXZ
template void TArray<TAIXMLAttributeSetStanceData>::MoveToNewBuffer();
// FUNCTION: SHH 0x10893f90 ?Reset@?$TArray@UTAIXMLAttributeSetStanceData@@@@QAEXXZ
template void TArray<TAIXMLAttributeSetStanceData>::Reset();
// FUNCTION: SHH 0x10894050 ??$Add@PBUTAIXMLAttributeSetStanceData@@@?$TArray@UTAIXMLAttributeSetStanceData@@@@QAEXPBUTAIXMLAttributeSetStanceData@@0@Z
template void TArray<TAIXMLAttributeSetStanceData>::Add<TAIXMLAttributeSetStanceData const*>(TAIXMLAttributeSetStanceData const*, TAIXMLAttributeSetStanceData const*);

// FUNCTION: SHH 0x1088c7e0 ??0?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@QAE@XZ
template TArray<TAIDB_ConstantsRecord::TDBInterestPointType>::TArray();
// FUNCTION: SHH 0x1088c860 ??0?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@QAE@XZ
template TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>::TArray();
// FUNCTION: SHH 0x1088e760 ?At@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@QAEAAUTDBInterestPointType@TAIDB_ConstantsRecord@@H@Z
template TAIDB_ConstantsRecord::TDBInterestPointType& TArray<TAIDB_ConstantsRecord::TDBInterestPointType>::At(int);
// FUNCTION: SHH 0x1088e850 ?At@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@QAEAAUTDBAggressionLevel@TAIDB_ConstantsRecord@@H@Z
template TAIDB_ConstantsRecord::TDBAggressionLevel& TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>::At(int);
// FUNCTION: SHH 0x1088e940 ??$XML_ElementList@UTDBInterestPointType@TAIDB_ConstantsRecord@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIDB_ConstantsRecord::TDBInterestPointType>(TXMLPropertyFormatter&, char const*, TArray<TAIDB_ConstantsRecord::TDBInterestPointType>&, int);
// FUNCTION: SHH 0x1088eae0 ??$XML_ElementList@UTDBInterestPointType@TAIDB_ConstantsRecord@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIDB_ConstantsRecord::TDBInterestPointType>(TXMLPropertyFormatter&, char const*, TArray<TAIDB_ConstantsRecord::TDBInterestPointType>&, int);
// FUNCTION: SHH 0x1088ec10 ??$XML_ElementList@UTDBInterestPointType@TAIDB_ConstantsRecord@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIDB_ConstantsRecord::TDBInterestPointType>(TXMLPropertyFormatter&, char const*, TArray<TAIDB_ConstantsRecord::TDBInterestPointType>&, int);
// FUNCTION: SHH 0x1088ede0 ??$XML_ElementList@UTDBInterestPointType@TAIDB_ConstantsRecord@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@H@Z
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TAIDB_ConstantsRecord::TDBInterestPointType>(TXMLPropertyFormatter&, char const*, TArray<TAIDB_ConstantsRecord::TDBInterestPointType>&, int);
// FUNCTION: SHH 0x1088ee70 ??$XML_ElementList@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TAIDB_ConstantsRecord::TDBAggressionLevel>(TXMLPropertyFormatter&, char const*, TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>&, int);
// FUNCTION: SHH 0x1088f010 ??$XML_ElementList@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TAIDB_ConstantsRecord::TDBAggressionLevel>(TXMLPropertyFormatter&, char const*, TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>&, int);
// FUNCTION: SHH 0x1088f140 ??$XML_ElementList@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TAIDB_ConstantsRecord::TDBAggressionLevel>(TXMLPropertyFormatter&, char const*, TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>&, int);
// FUNCTION: SHH 0x1088f310 ??$XML_ElementList@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@H@Z
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TAIDB_ConstantsRecord::TDBAggressionLevel>(TXMLPropertyFormatter&, char const*, TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>&, int);
// FUNCTION: SHH 0x10890f90 ?SetLength@?$TArray@UTDBInterestPointType@TAIDB_ConstantsRecord@@@@QAEXHABUTDBInterestPointType@TAIDB_ConstantsRecord@@@Z
template void TArray<TAIDB_ConstantsRecord::TDBInterestPointType>::SetLength(int, TAIDB_ConstantsRecord::TDBInterestPointType const&);
// FUNCTION: SHH 0x108910c0 ?SetLength@?$TArray@UTDBAggressionLevel@TAIDB_ConstantsRecord@@@@QAEXHABUTDBAggressionLevel@TAIDB_ConstantsRecord@@@Z
template void TArray<TAIDB_ConstantsRecord::TDBAggressionLevel>::SetLength(int, TAIDB_ConstantsRecord::TDBAggressionLevel const&);
