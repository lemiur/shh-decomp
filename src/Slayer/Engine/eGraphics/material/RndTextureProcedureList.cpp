#include "RenderAPI.h"
#include "RndTextureProcedureList.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.hpp"
#include <limits.h>
#include "RndTextureProcedure_TextureHint.h"
#include "RndTextureProcedure_Damage.h"
#include "RndTextureProcedure_ProjectedDamage.h"
#include "RndTextureProcedure_DynamicWater.h"
#include "XMLDataLoader.hpp"
#include "StdTextReader.h"
#include "Standard.h"
static inline TResourceManager* IResource() { return IStandard->base.pIF->pRes; }
#include "../../../../SrcOptionalLibs/TSaxParser/TSaxParser.h"








// Returns the first procedure of the given type, or 0 if the list has none.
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

// Returns the first procedure with the given name, or 0 if the list has none.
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


// Adds a procedure and takes a reference to it. A procedure that is already in the list is not added again.
void TRndTextureProcedureList::AddProcedure(TRndTextureProcedure* pProcedure) // FUNCTION: SHH 0x1106eb60
{
	ASSERT(!m_ProcedureList.Contains( pProcedure ));

	if (m_ProcedureList.Contains(pProcedure))
		return;

	m_ProcedureList.Add(pProcedure);
	pProcedure->ReferenceCountIncrement();
}



// Takes a procedure out of the list and drops the list's reference to it. Does nothing if it is not in the
// list.
void TRndTextureProcedureList::RemoveProcedure(TRndTextureProcedure* pProcedure) // FUNCTION: SHH 0x1106ebf0
{
	ASSERT(m_ProcedureList.Contains( pProcedure ));

	if (!m_ProcedureList.Contains(pProcedure))
		return;

	m_ProcedureList.RemoveItem(pProcedure);
	pProcedure->ReferenceCountDecrement();
}



// Removes all procedures from the list and drops the references to them.
void TRndTextureProcedureList::ClearList() // FUNCTION: SHH 0x1106ec80
{
	for (int i = m_ProcedureList.Length() - 1; i >= 0; --i)
		RemoveProcedure(m_ProcedureList[i]);
}

// Creates the procedure for an XML element and reads its settings; returns 0 for an unknown element. The
// element "TRndTextureProcedure" always gives a texture hint: the two damage procedures are tested with the
// same name, so they are never created.
inline TRndTextureProcedure* TRndTextureProcedureConstructor::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x1106fe60
{
	if (StrICmp(name, "TRndTextureProcedure") == 0)
	{
		TRndTextureProcedure_TextureHint* pProc = new TRndTextureProcedure_TextureHint(); pProc->XML_Serialize(f); return pProc;
	}
	if (StrICmp(name, "TRndTextureProcedure") == 0)
	{
		TRndTextureProcedure_Damage* pProc = new TRndTextureProcedure_Damage(); pProc->XML_Serialize(f); return pProc;
	}
	if (StrICmp(name, "TRndTextureProcedure") == 0)
	{
		TRndTextureProcedure_ProjectedDamage* pProc = new TRndTextureProcedure_ProjectedDamage(); pProc->XML_Serialize(f); return pProc;
	}
	if (StrICmp(name, "TRndTextureProcedure_DynamicWater") == 0)
	{
		TRndTextureProcedure_DynamicWater* pProc = new TRndTextureProcedure_DynamicWater(); pProc->XML_Serialize(f); return pProc;
	}
	return 0;
}
void TRndTextureProcedureList::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1106ece0
{






	f.XML_ElementInstanceList(TRndTextureProcedureConstructor(), loadedProcedures, INT_MAX);
	if (f.XML_IsReading())
		for (int i = 0; i < loadedProcedures.Length(); ++i)
			AddProcedure(loadedProcedures[i]);
}


// Reads procedures from an XML file and adds them to the list. Nothing is added when the file is missing or
// cannot be parsed.
void TRndTextureProcedureList::PopulateFromXML(const char* filename) // FUNCTION: SHH 0x1106ed80
{



	TXMLTextReaderParams params;
	TResource<TTextReader> textReader;
	IResource()->GetResource(textReader, TFileName(filename), 0x15);
	IResource()->Lock(textReader, &params);

	if (textReader.IsPtrValid())
	{
		TXMLPropertyArchiveHandler xmlReader;
		TSaxParserInterface* xmlParser = xml::CreateSaxParser();

		if (xmlParser)
		{
			if (xmlParser->Parse(&xmlReader, textReader.GetPtr()))
			{
				xmlReader.XML_DeserializeText(0, *this, *textReader.GetPtr(), xmlParser);
			}
			TSaxParser::DestroyParser(xmlParser);
		}
	}

	IResource()->Unlock(textReader);

}
void TRndTextureProcedureList::SynchronizeForMultithreading() // FUNCTION: SHH 0x1106f010
{
}


















// Drops the references to all procedures in the list; the manager deletes those that are no longer used.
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
// FUNCTION: SHH 0x1106f3a0 ??1?$TArray@PAVTRndTextureProcedure@@@@UAE@XZ
// FUNCTION: SHH 0x1106f490 ?Clear@?$TArray@PAVTRndTextureProcedure@@@@QAEXXZ
// FUNCTION: SHH 0x1106f510 ?OnHeapSwitch@?$TArray@PAVTRndTextureProcedure@@@@UAEXXZ
// FUNCTION: SHH 0x1106f550 ?OnHeapReset@?$TArray@PAVTRndTextureProcedure@@@@UAEXXZ
// FUNCTION: SHH 0x1106f610 ?Add@?$TArray@PAVTRndTextureProcedure@@@@QAEHABQAVTRndTextureProcedure@@@Z
// FUNCTION: SHH 0x1106f770 ?Contains@?$TArray@PAVTRndTextureProcedure@@@@QBE_NABQAVTRndTextureProcedure@@@Z
// FUNCTION: SHH 0x1106f7d0 ??$XML_ElementInstanceList@VTRndTextureProcedure@@UTRndTextureProcedureConstructor@@@TXMLPropertyFormatter@@QAEXABUTRndTextureProcedureConstructor@@AAU?$TArray@PAVTRndTextureProcedure@@@@H@Z
// FUNCTION: SHH 0x1106f930 ??$XML_DeserializeText@UTRndTextureProcedureList@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTRndTextureProcedureList@@AAUTTextReader@@PAUTSaxParserInterface@@@Z

// FUNCTION: SHH 0x1106fa60 ?At@?$TArray@PAVTRndTextureProcedure@@@@QAEAAPAVTRndTextureProcedure@@H@Z
// FUNCTION: SHH 0x1106fb50 ?Remove@?$TArray@PAVTRndTextureProcedure@@@@QAE_NH@Z
// FUNCTION: SHH 0x1106fbc0 ?Idx@?$TArray@PAVTRndTextureProcedure@@@@QBEHABQAVTRndTextureProcedure@@@Z
// FUNCTION: SHH 0x1106fc20 ?Expand@?$TArray@PAVTRndTextureProcedure@@@@AAEXH@Z
// FUNCTION: SHH 0x1106fcc0 ?MoveToNewBuffer@?$TArray@PAVTRndTextureProcedure@@@@AAEXXZ
// FUNCTION: SHH 0x1106fd70 ??$XML_ElementInstanceList@VTRndTextureProcedure@@UTRndTextureProcedureConstructor@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTRndTextureProcedureConstructor@@AAU?$TArray@PAVTRndTextureProcedure@@@@H@Z
// FUNCTION: SHH 0x11070100 ??$XML_ElementInstanceList@VTRndTextureProcedure@@UTRndTextureProcedureConstructor@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTRndTextureProcedureConstructor@@AAU?$TArray@PAVTRndTextureProcedure@@@@H@Z
// FUNCTION: SHH 0x11070220 ??$XML_ElementInstanceList@VTRndTextureProcedure@@UTRndTextureProcedureConstructor@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTRndTextureProcedureConstructor@@AAU?$TArray@PAVTRndTextureProcedure@@@@H@Z
// FUNCTION: SHH 0x11070420 ??$XML_ElementInstanceList@VTRndTextureProcedure@@UTRndTextureProcedureConstructor@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTRndTextureProcedureConstructor@@AAU?$TArray@PAVTRndTextureProcedure@@@@H@Z
// FUNCTION: SHH 0x11070550 ??$Deserialize@UTRndTextureProcedureList@@@TXMLPropertyFormatter@@AAEXPBDAAUTRndTextureProcedureList@@PBUTXMLPropNodeLink@@@Z // Recover the formatter's node-linked Deserialize template.

// FUNCTION: SHH 0x11070730 ?Erase@?$TArray@PAVTRndTextureProcedure@@@@QAEXPAPAVTRndTextureProcedure@@0@Z
// FUNCTION: SHH 0x11070810 ?SetAllocLength@?$TArray@PAVTRndTextureProcedure@@@@QAEXH@Z
// FUNCTION: SHH 0x110709c0 ?Allocate@?$TArray@PAVTRndTextureProcedure@@@@CAPAPAVTRndTextureProcedure@@H@Z
