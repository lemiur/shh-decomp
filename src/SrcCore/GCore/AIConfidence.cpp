#include "AIConfidence.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.hpp"

struct TXMLPropertyFormatter;
struct TEventConfidenceEffect;

// FUNCTION: SHH 0x105f5fc0 ??$XML_ElementList@UTEventConfidenceEffect@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTEventConfidenceEffect@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TEventConfidenceEffect>(TXMLPropertyFormatter&, char const*, TArray<TEventConfidenceEffect>&, int);
// FUNCTION: SHH 0x105f6210 ??$XML_ElementList@UTEventConfidenceEffect@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTEventConfidenceEffect@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TEventConfidenceEffect>(TXMLPropertyFormatter&, char const*, TArray<TEventConfidenceEffect>&, int);
// FUNCTION: SHH 0x105f6350 ??$XML_ElementList@UTEventConfidenceEffect@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTEventConfidenceEffect@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TEventConfidenceEffect>(TXMLPropertyFormatter&, char const*, TArray<TEventConfidenceEffect>&, int);
// FUNCTION: SHH 0x105f6520 ??$XML_ElementList@UTEventConfidenceEffect@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTEventConfidenceEffect@@@@H@Z
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TEventConfidenceEffect>(TXMLPropertyFormatter&, char const*, TArray<TEventConfidenceEffect>&, int);
// FUNCTION: SHH 0x105f65b0 ?SetLength@?$TArray@UTEventConfidenceEffect@@@@QAEXHABUTEventConfidenceEffect@@@Z
template void TArray<TEventConfidenceEffect>::SetLength(int, TEventConfidenceEffect const&);
// FUNCTION: SHH 0x105f66f0 ?At@?$TArray@UTEventConfidenceEffect@@@@QAEAAUTEventConfidenceEffect@@H@Z
template TEventConfidenceEffect& TArray<TEventConfidenceEffect>::At(int);
// FUNCTION: SHH 0x105f5e50 ??$XML_ElementList@UTEventConfidenceEffect@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTEventConfidenceEffect@@@@H@Z
#include "XMLDataLoader.hpp"
template void TXMLPropertyFormatter::XML_ElementList<TEventConfidenceEffect>(char const*, TArray<TEventConfidenceEffect>&, int);
