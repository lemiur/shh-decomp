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

struct TXMLVariableList
{
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	TArray<TVariableDefinition> m_dVariables;
};


































inline void TXMLVariableList::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x1025ab70 // The formatter call agrees with retail and the caller frame still differs.
{
	f.XML_ElementList("Variable", m_dVariables, INT_MAX);
}

#endif
