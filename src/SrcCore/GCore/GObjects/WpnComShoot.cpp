#include "StdDynArray.hpp"
#include "WpnComShoot.h"
#include "TXMLPropertyFormatter.hpp"

struct TFXHandle;
struct TShootRangeInformation;
struct TXMLPropertyFormatter;

// FUNCTION: SHH 0x10469520 ??0?$TArray@PAUTFXHandle@@@@QAE@XZ
// FUNCTION: SHH 0x104695a0 ?Reset@?$TArray@PAUTFXHandle@@@@QAEXXZ
// FUNCTION: SHH 0x104699b0 ?At@?$TArray@PAUTFXHandle@@@@QAEAAPAUTFXHandle@@H@Z

template TArray<TFXHandle*>::TArray();
template void TArray<TFXHandle*>::Reset();
template TFXHandle*& TArray<TFXHandle*>::At(int);
// FUNCTION: SHH 0x104694a0 ??0?$TArray@UTShootRangeInformation@@@@QAE@XZ
template TArray<TShootRangeInformation>::TArray();
// FUNCTION: SHH 0x104698c0 ?At@?$TArray@UTShootRangeInformation@@@@QAEAAUTShootRangeInformation@@H@Z
template TShootRangeInformation& TArray<TShootRangeInformation>::At(int);
// FUNCTION: SHH 0x10469e80 ?SetLength@?$TArray@UTShootRangeInformation@@@@QAEXHABUTShootRangeInformation@@@Z
template void TArray<TShootRangeInformation>::SetLength(int, TShootRangeInformation const&);
// FUNCTION: SHH 0x10469aa0 ??$XML_ElementList@UTShootRangeInformation@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTShootRangeInformation@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TShootRangeInformation>(TXMLPropertyFormatter&, char const*, TArray<TShootRangeInformation>&, int);
// FUNCTION: SHH 0x10469be0 ??$XML_ElementList@UTShootRangeInformation@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTShootRangeInformation@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TShootRangeInformation>(TXMLPropertyFormatter&, char const*, TArray<TShootRangeInformation>&, int);
// FUNCTION: SHH 0x10469cb0 ??$XML_ElementList@UTShootRangeInformation@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTShootRangeInformation@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TShootRangeInformation>(TXMLPropertyFormatter&, char const*, TArray<TShootRangeInformation>&, int);
