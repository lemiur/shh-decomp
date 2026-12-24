#ifndef VARIABLEDEFINITION_H
#define VARIABLEDEFINITION_H

#include "StdString.h"
#include "StdDynArray.h"
#include "TXMLPropertyFormatter.h"
#include <limits.h>
#include "StdIDString.hpp"

struct IObject;

enum EVariableType
{
	VARTYPE_INVALID = -1,
	VARTYPE_Bool,
	VARTYPE_Int,
	VARTYPE_Float,
	VARTYPE_String,
	VARTYPE_InstanceID,
	VARTYPE_InstancePtr,
	VARTYPE_COUNT
};
// A named game variable with its type and value. It is either global or kept separately for each character.
struct TVariableDefinition
{
	TString typeName;
	TIDString m_name;
	EVariableType m_eType;
	bool m_bGlobal;
	union
	{
		bool m_bValue;
		int m_nValue;
		float m_fValue;
		int m_nInstanceIDValue;
		IObject* m_pObjectValue;
	};
	TString m_sValue;

	TVariableDefinition();
	void XML_Serialize(TXMLPropertyFormatter& f);
	bool IsValid() const;
	static EVariableType VarTypeNameToEnum(const char* pName);
	static const char* VarTypeEnumToName(EVariableType eType);
};
// The list of variables as it stands in the XML file.
struct TXMLVariableList
{
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	TArray<TVariableDefinition> m_dVariables;
};
extern const char* s_varTypeNames[];
































// Reads or writes one "Variable" element for each variable.
inline void TXMLVariableList::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x1025ab70
{
	f.XML_ElementList("Variable", m_dVariables, INT_MAX);
}

#endif
