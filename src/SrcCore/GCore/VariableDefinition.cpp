#include "VariableDefinition.h"
#include "TXMLPropertyFormatter.hpp"
#include "StdAssert.h"
#include "StdMem_Helper.h"

// GLOBAL: SHH 0x118e3c20
const char* s_varTypeNames[] =
{
	"Bool", "Int", "Float", "String", "InstanceID", "InstancePtr"
};

























// Starts as an invalid, unnamed definition that counts as global.
TVariableDefinition::TVariableDefinition() // FUNCTION: SHH 0x10253070
	: m_eType(VARTYPE_INVALID), m_bGlobal(true), m_nValue(0)
{}







// Reads or writes the name, type, scope and value. An object pointer has no stored value and becomes null.
// Asserts if the type name is unknown.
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








// Returns whether the definition has both a name and a known type.
bool TVariableDefinition::IsValid() const // FUNCTION: SHH 0x102532d0
{
	if (m_name.ToUlong() == 0)
		return false;

	if (m_eType == VARTYPE_INVALID)
		return false;
	return true;

}








// Turns a type name into the matching type, ignoring case. Returns VARTYPE_INVALID for an unknown name.
EVariableType TVariableDefinition::VarTypeNameToEnum(const char* pName) // FUNCTION: SHH 0x10253330
{
	for (unsigned int i = 0; i < VARTYPE_COUNT; ++i)
	{
		if (StrICmp(s_varTypeNames[i], pName) == 0)
			return static_cast<EVariableType>(i);
	}

	return VARTYPE_INVALID;
}
// Returns the name of a variable type, or an empty string for an invalid one.
const char* TVariableDefinition::VarTypeEnumToName(EVariableType eType) // FUNCTION: SHH 0x10253380
{
	for (unsigned int i = 0; i < VARTYPE_COUNT; ++i)
	{
		if (i == eType)
			return s_varTypeNames[i];
	}

	return "";
}
// FUNCTION: SHH 0x10253600 ??$XML_Attr@M@TXMLPropertyFormatter@@QAE_NPBDAAM@Z

// FUNCTION: SHH 0x10253780 ??$XML_Attr@H@TXMLPropertyFormatter@@QAE_NPBDAAH@Z

// FUNCTION: SHH 0x10253900 ??$XML_Attr@M@TXMLPropertyTextStreamReader@@QAE_NAAUTXMLPropertyFormatter@@PBDAAM@Z

// FUNCTION: SHH 0x102539a0 ??$XML_Attr@H@TXMLPropertyTextStreamReader@@QAE_NAAUTXMLPropertyFormatter@@PBDAAH@Z

// FUNCTION: SHH 0x10253a50 ??$GetIntValue@H@@YAXAAHABUTString@@@Z // Needs the GetIntValue template declaration and definition.
// FUNCTION: SHH 0x10253ae0 ??$SerializeAttribute@M@TXMLPropNodeLink@@QAEXPBDABM@Z // Needs the XML node attribute serialization template.
// FUNCTION: SHH 0x10253c90 ??$SerializeAttribute@H@TXMLPropNodeLink@@QAEXPBDABH@Z // Needs the XML node attribute serialization template.
