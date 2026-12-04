#include "VariableDefinition.h"
#include "TXMLPropertyFormatter.hpp"
#include "StdAssert.h"
#include "StdMem_Helper.h"

// GLOBAL: SHH 0x118e3c20
static const char* s_variableTypeNames[] =
{
	"Bool", "Int", "Float", "String", "InstanceID", "InstancePtr"
};


























TVariableDefinition::TVariableDefinition() // FUNCTION: SHH 0x10253070
	: m_eType(VARTYPE_INVALID), m_bGlobal(true), m_nValue(0)
{}









void TVariableDefinition::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x102530f0
{
	f.XML_Attr("Name", m_name);
	f.XML_Attr("Type", typeName);

	if (f.XML_IsReading())
		m_eType = VarTypeNameToEnum(*typeName);


	f.XML_Attr("Global", m_bGlobal);

	switch (m_eType)
	{
	case VARTYPE_Bool:
		f.XML_Attr("Value", m_bValue);
		break;


	case VARTYPE_Int:
	case VARTYPE_InstanceID:
		f.XML_Attr("Value", m_nValue);
		break;


	case VARTYPE_Float:
		f.XML_Attr("Value", m_fValue);
		break;


	case VARTYPE_String:
		f.XML_Attr("Value", m_sValue);
		break;



	case VARTYPE_InstancePtr:
		m_pObjectValue = 0;
		break;


	case VARTYPE_INVALID:
		ASSERTMSG(0, TErrorString("Invalid variable type: \"%s\" for variable \"%s\".", *typeName, m_name.ToCharPtr()));
		break;
	}
}









bool TVariableDefinition::IsValid() const // FUNCTION: SHH 0x102532d0
{
	if (m_name.ToUlong() == 0)
		return false;

	if (m_eType == VARTYPE_INVALID)
		return false;
	return true;

}









EVariableType TVariableDefinition::VarTypeNameToEnum(const char* pName) // FUNCTION: SHH 0x10253330
{
	for (unsigned int i = 0; i < VARTYPE_COUNT; ++i)
	{
		if (StrICmp(s_variableTypeNames[i], pName) == 0)
			return static_cast<EVariableType>(i);
	}

	return VARTYPE_INVALID;
}

const char* TVariableDefinition::VarTypeEnumToName(EVariableType eType) // FUNCTION: SHH 0x10253380
{
	for (unsigned int i = 0; i < VARTYPE_COUNT; ++i)
	{
		if (i == eType)
			return s_variableTypeNames[i];
	}

	return "";
}
// FUNCTION: SHH 0x10253600 ??$XML_Attr@M@TXMLPropertyFormatter@@QAE_NPBDAAM@Z
template bool TXMLPropertyFormatter::XML_Attr<float>(char const*, float&);
// STUB: SHH 0x10253780 ??$XML_Attr@H@TXMLPropertyFormatter@@QAE_NPBDAAH@Z // The emitted integer XML formatter specialization differs in its referents or instruction operands.
template bool TXMLPropertyFormatter::XML_Attr<int>(char const*, int&);
// FUNCTION: SHH 0x10253900 ??$XML_Attr@M@TXMLPropertyTextStreamReader@@QAE_NAAUTXMLPropertyFormatter@@PBDAAM@Z
template bool TXMLPropertyTextStreamReader::XML_Attr<float>(TXMLPropertyFormatter&, char const*, float&);
// STUB: SHH 0x102539a0 ??$XML_Attr@H@TXMLPropertyTextStreamReader@@QAE_NAAUTXMLPropertyFormatter@@PBDAAH@Z // The emitted integer XML reader specialization differs in its referents or instruction operands.
template bool TXMLPropertyTextStreamReader::XML_Attr<int>(TXMLPropertyFormatter&, char const*, int&);
// FUNCTION: SHH 0x10253a50 ??$GetIntValue@H@@YAXAAHABUTString@@@Z // Needs the GetIntValue template declaration and definition.
// FUNCTION: SHH 0x10253ae0 ??$SerializeAttribute@M@TXMLPropNodeLink@@QAEXPBDABM@Z // Needs the XML node attribute serialization template.
// FUNCTION: SHH 0x10253c90 ??$SerializeAttribute@H@TXMLPropNodeLink@@QAEXPBDABH@Z // Needs the XML node attribute serialization template.
