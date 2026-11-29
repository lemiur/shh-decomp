#include "RndTextureProcedureList.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.hpp"
#include <limits.h>



















TRndTextureProcedure* TRndTextureProcedureList::FindProcedure(TRndTextureProcedure::ProcedureType type) // FUNCTION: SHH 0x1106ea10
{
	for (int i = 0; i < m_ProcedureList.Length(); ++i)
	{
		TRndTextureProcedure* pProcedure = m_ProcedureList[i];
		if (pProcedure->GetType() == type)
			return pProcedure;
	}
	return 0;
}


TRndTextureProcedure* TRndTextureProcedureList::FindProcedure(const TIDString& idsName) // FUNCTION: SHH 0x1106ea70
{
	for (int i = 0; i < m_ProcedureList.Length(); ++i)
	{
		TRndTextureProcedure* pProcedure = m_ProcedureList[i];
		if (pProcedure->GetName() == idsName)
			return pProcedure;
	}
	return 0;
}



void TRndTextureProcedureList::AddProcedure(TRndTextureProcedure* pProcedure) // FUNCTION: SHH 0x1106eb60
{
	ASSERT(!m_ProcedureList.Contains( pProcedure ));

	if (m_ProcedureList.Contains(pProcedure))
		return;

	m_ProcedureList.Add(pProcedure);
	pProcedure->ReferenceCountIncrement();
}





void TRndTextureProcedureList::RemoveProcedure(TRndTextureProcedure* pProcedure) // STUB: SHH 0x1106ebf0 // Recover the inline removal-by-value helper and its call to the out-of-line Remove.
{
	ASSERT(m_ProcedureList.Contains( pProcedure ));

	if (!m_ProcedureList.Contains(pProcedure))
		return;

	m_ProcedureList.RemoveItem(pProcedure);
	pProcedure->ReferenceCountDecrement();
}




void TRndTextureProcedureList::ClearList() // FUNCTION: SHH 0x1106ec80
{
	for (int i = m_ProcedureList.Length() - 1; i >= 0; --i)
		RemoveProcedure(m_ProcedureList[i]);
}













// STUB: SHH 0x1106fe60 // Recover XML procedure construction and instance-property handling.










void TRndTextureProcedureList::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x1106ece0 // Recover the typed property dispatch for the procedure list.
{







	f.XML_ElementInstanceList(TRndTextureProcedureConstructor(), loadedProcedures, INT_MAX);
	if (f.XML_IsReading())
		for (int i = 0; i < loadedProcedures.Length(); ++i)
			AddProcedure(loadedProcedures[i]);
}




// STUB: SHH 0x1106ed80 // Recover the formatter and SAX reader setup for the source file.




























void TRndTextureProcedureList::SynchronizeForMultithreading() // FUNCTION: SHH 0x1106f010
{
}



















TRndTextureProcedureList::~TRndTextureProcedureList() // FUNCTION: SHH 0x1106f020
{


	for (int i = 0; i < m_ProcedureList.Length(); ++i)
		m_ProcedureList[i]->ReferenceCountDecrement();
	m_ProcedureList.Clear();
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1106fa20 ??_E?$TArray@PAVTRndTextureProcedure@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1106f270 ?GetName@TRndTextureProcedure@@QBE?AUTIDString@@XZ
// FUNCTION: SHH 0x1106f2c0 ?ReferenceCountDecrement@TRndTextureProcedure@@QAEXXZ
// STUB: SHH 0x1106f3a0 ??1?$TArray@PAVTRndTextureProcedure@@@@UAE@XZ // The allocator-backed destructor has a different inline frame layout.
// FUNCTION: SHH 0x1106f490 ?Clear@?$TArray@PAVTRndTextureProcedure@@@@QAEXXZ
// FUNCTION: SHH 0x1106f510 ?OnHeapSwitch@?$TArray@PAVTRndTextureProcedure@@@@UAEXXZ
// STUB: SHH 0x1106f550 ?OnHeapReset@?$TArray@PAVTRndTextureProcedure@@@@UAEXXZ // Heap reset has a different inline frame layout.
// STUB: SHH 0x1106f610 ?Add@?$TArray@PAVTRndTextureProcedure@@@@QAEHABQAVTRndTextureProcedure@@@Z // Array growth and placement construction differ from retail.
// FUNCTION: SHH 0x1106f770 ?Contains@?$TArray@PAVTRndTextureProcedure@@@@QBE_NABQAVTRndTextureProcedure@@@Z
// STUB: SHH 0x1106f7d0 ??$XML_ElementInstanceList@VTRndTextureProcedure@@UTRndTextureProcedureConstructor@@@TXMLPropertyFormatter@@QAEXABUTRndTextureProcedureConstructor@@AAU?$TArray@PAVTRndTextureProcedure@@@@H@Z // The typed formatter dispatch and archive mode branches differ.
// STUB: SHH 0x1106f930 ??$XML_DeserializeText@UTRndTextureProcedureList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTRndTextureProcedureList@@AAUTTextReader@@PAUTSaxParserInterface@@@Z // Recover the archive handler's text-deserialization template.
// FUNCTION: SHH 0x1106fa60 ?At@?$TArray@PAVTRndTextureProcedure@@@@QAEAAPAVTRndTextureProcedure@@H@Z
// STUB: SHH 0x1106fb50 ?Remove@?$TArray@PAVTRndTextureProcedure@@@@QAE_NH@Z // Recover the array's bounds-checked single-element removal.
// FUNCTION: SHH 0x1106fbc0 ?Idx@?$TArray@PAVTRndTextureProcedure@@@@QBEHABQAVTRndTextureProcedure@@@Z
// FUNCTION: SHH 0x1106fc20 ?Expand@?$TArray@PAVTRndTextureProcedure@@@@AAEXH@Z
// FUNCTION: SHH 0x1106fcc0 ?MoveToNewBuffer@?$TArray@PAVTRndTextureProcedure@@@@AAEXXZ
// STUB: SHH 0x1106fd70 ??$XML_ElementInstanceList@VTRndTextureProcedure@@UTRndTextureProcedureConstructor@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTRndTextureProcedureConstructor@@AAU?$TArray@PAVTRndTextureProcedure@@@@H@Z // Recover the XML text reader's instance-list template.
// STUB: SHH 0x11070100 ??$XML_ElementInstanceList@VTRndTextureProcedure@@UTRndTextureProcedureConstructor@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTRndTextureProcedureConstructor@@AAU?$TArray@PAVTRndTextureProcedure@@@@H@Z // Recover the XML binary reader's instance-list template.
// STUB: SHH 0x11070220 ??$XML_ElementInstanceList@VTRndTextureProcedure@@UTRndTextureProcedureConstructor@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTRndTextureProcedureConstructor@@AAU?$TArray@PAVTRndTextureProcedure@@@@H@Z // Recover the XML text writer's instance-list template.
// STUB: SHH 0x11070420 ??$XML_ElementInstanceList@VTRndTextureProcedure@@UTRndTextureProcedureConstructor@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTRndTextureProcedureConstructor@@AAU?$TArray@PAVTRndTextureProcedure@@@@H@Z // Recover the XML binary writer's instance-list template.
// STUB: SHH 0x11070550 ??$Deserialize@UTRndTextureProcedureList@@@TXMLPropertyFormatter@@AAEXPBDAAUTRndTextureProcedureList@@PBUTXMLPropNodeLink@@@Z // Recover the formatter's node-linked Deserialize template.
// FUNCTION: SHH 0x11070730 ?Erase@?$TArray@PAVTRndTextureProcedure@@@@QAEXPAPAVTRndTextureProcedure@@0@Z
// STUB: SHH 0x11070810 ?SetAllocLength@?$TArray@PAVTRndTextureProcedure@@@@QAEXH@Z // The allocator-backed resize has different construction and cleanup.
// STUB: SHH 0x110709c0 ?Allocate@?$TArray@PAVTRndTextureProcedure@@@@CAPAPAVTRndTextureProcedure@@H@Z // Recover the allocator wrapper used for pointer storage.
