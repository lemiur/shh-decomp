#include "AIMovementControllerBase.h"
#include "AIDatabase.h"
#include "StdAssert.h"
#include "TXMLPropertyFormatter.hpp"
#include "StdDynArray.hpp"
#include "AITools.h"























TAIMovementControllerBase::TAIMovementControllerBase() : m_eControllerBehavior(CONTROLLERBEHAVIOR_Post), m_pAI(0), m_pMovement(0), m_eController(MOVEMENTCONTROLLER_INVALID) // FUNCTION: SHH 0x1069e770
{
	TAIDatabaseMgr::GetInstance()->RegisterNotifyOnRefresh(this);
}

TAIMovementControllerBase::~TAIMovementControllerBase() // FUNCTION: SHH 0x1069e810
{
	TAIDatabaseMgr::GetInstance()->UnRegisterNotifyOnRefresh(this);
}









bool TAIMovementControllerBase::Initialize(TAI* pAI, const TMovementControllerEntry& xmlData, TAIMovement* pMovement) // FUNCTION: SHH 0x1069e880
{
	ASSERT(pAI);
	ASSERT(pMovement);
	m_pAI = pAI;
	m_pMovement = pMovement;
	m_xmlData = xmlData;
	return true;


}









void TMovementControllerEntryList::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1069e910
{
	// Resolve the serializer frame around the XML_ElementList instantiation.
	f.XML_ElementList("Controller", m_dEntries, INT_MAX);
}
void TMovementControllerEntry::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x1069e950 // The formatter calls and branches agree, but the serialization frame reserves four additional bytes.
{
	TXMLCustomFieldContainer::XML_Serialize(f);





	f.XML_Attr("Name", controllerName);
	f.XML_Attr("Behavior", controllerBehavior);
	f.XML_Attr("BypassWeight", m_nBypassWeight);

	if (f.XML_IsReading())
	{
		m_eController = TAITools::MovementControllerNameToEnum(*controllerName);

		if (!StrICmp(*controllerBehavior, "bypass"))
		{
			m_eBehavior = CONTROLLERBEHAVIOR_Bypass;
		}
		else if (!StrICmp(*controllerBehavior, "post"))
		{
			m_eBehavior = CONTROLLERBEHAVIOR_Post;
		}
	}
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1069ed50 ??_GTAIMovementControllerBase@@UAEPAXI@Z
// FUNCTION: SHH 0x1069ed90 ??$XML_ElementList@UTMovementControllerEntry@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTMovementControllerEntry@@@@H@Z
// FUNCTION: SHH 0x1069ef00 ??$XML_ElementList@UTMovementControllerEntry@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTMovementControllerEntry@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TMovementControllerEntry>(TXMLPropertyFormatter&, char const*, TArray<TMovementControllerEntry>&, int);
// FUNCTION: SHH 0x1069f0d0 ??$XML_ElementList@UTMovementControllerEntry@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTMovementControllerEntry@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TMovementControllerEntry>(TXMLPropertyFormatter&, char const*, TArray<TMovementControllerEntry>&, int);
// FUNCTION: SHH 0x1069f230 ??$XML_ElementList@UTMovementControllerEntry@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTMovementControllerEntry@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TMovementControllerEntry>(TXMLPropertyFormatter&, char const*, TArray<TMovementControllerEntry>&, int);
// FUNCTION: SHH 0x1069f400 ??$XML_ElementList@UTMovementControllerEntry@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTMovementControllerEntry@@@@H@Z
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TMovementControllerEntry>(TXMLPropertyFormatter&, char const*, TArray<TMovementControllerEntry>&, int);
// FUNCTION: SHH 0x1069f490 ?SetLength@?$TArray@UTMovementControllerEntry@@@@QAEXHABUTMovementControllerEntry@@@Z
template void TArray<TMovementControllerEntry>::SetLength(int, TMovementControllerEntry const&);
// FUNCTION: SHH 0x1069f5d0 ?At@?$TArray@UTMovementControllerEntry@@@@QAEAAUTMovementControllerEntry@@H@Z
template TMovementControllerEntry& TArray<TMovementControllerEntry>::At(int);
// FUNCTION: SHH 0x1069ea40 static ValidateName
