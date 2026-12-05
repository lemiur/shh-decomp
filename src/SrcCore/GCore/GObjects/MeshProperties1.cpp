// include: c:\slayer\PC
#include "StdDynArray.hpp"
#include "Slayer/standard/TXMLPropertyFormatter.h"
#include "MeshProperties.h"
#include "StdTextReader.h"
#include "StdMathQuat.h"
#include "StdAssert.h"
#include "StdSimple.h"
#include "InstanceManager.h"
#include "TXMLPropertyFormatter.hpp"
#include "TXMLPropertyTextStream.hpp"
#include "TXMLPropertyBinaryStream.hpp"
#include "StdMem_Track.h"
#include <limits.h>
struct TEInterface;

static unsigned int stringCount;
// GLOBAL: SHH 0x11a93adc
TEInterface* _hackInterface;
static char pReadingFile[256];




























































































































bool TGPropertyReader::L_ToFloat(float& out, const char* pString) // FUNCTION: SHH 0x103078d0
{
	ASSERTMSG(pString, TErrorString("L_ToFloat() pString is NULL!"));

	out = TString(pString).ToFloat();

	return true;
}

bool TGPropertyReader::L_Read(TTextReader& reader, unsigned int& stringIndex, const char* pCompare) // FUNCTION: SHH 0x103079b0
{
	ASSERTMSG(pCompare, TErrorString("L_Read pCompare() NULL!"));

	if (stringIndex == stringCount) Abort(TErrorString("Unexpected end-of-file (%s)!", pReadingFile));
	if (StrICmp(reader.GetString(stringIndex), pCompare) == 0)
	{
		stringIndex++;
		return true;
	}
	Abort(TErrorString("Couldn't find string '%s', instead found '%s'", pCompare, reader.GetString(stringIndex)));
	return false;
}

bool TGPropertyReader::L_Get(TTextReader& reader, unsigned int& stringIndex, const char* pCompare) // FUNCTION: SHH 0x10307b40
{
	ASSERTMSG(pCompare, TErrorString("L_Get pCompare() NULL!"));

	if (stringIndex == stringCount) Abort(TErrorString("Unexpected end-of-file (%s)!", pReadingFile));
	if (StrICmp(reader.GetString(stringIndex), pCompare) == 0)
	{
		stringIndex++;
		return true;
	}
	return false;
}

float TGPropertyReader::L_ReadFloat(TTextReader& reader, unsigned int& stringIndex) // FUNCTION: SHH 0x10307c70
{
	if (stringIndex == stringCount) Abort(TErrorString("Unexpected end-of-file (%s)!", pReadingFile));
	float f;
	if (L_ToFloat(f, reader.GetString(stringIndex)))
	{
		stringIndex++;
		return f;
	}
	Abort(TErrorString("Was expecting a float, but instead found a string '%s'", reader.GetString(stringIndex)));
	return 0.0f;
}

TQuat TGPropertyReader::L_ReadQuat(TTextReader& reader, unsigned int& stringIndex) // FUNCTION: SHH 0x10307d90
{
	TQuat q;

	L_Read(reader, stringIndex, "(");
	L_Read(reader, stringIndex, "quat");
	q.x = L_ReadFloat(reader, stringIndex);
	q.y = L_ReadFloat(reader, stringIndex);
	q.z = L_ReadFloat(reader, stringIndex);
	q.w = L_ReadFloat(reader, stringIndex);
	L_Read(reader, stringIndex, ")");

	MQuatMAXToSlayer(q);

	return q;
}

TQuat TGPropertyReader::L_ReadSlayerQuat(TTextReader& reader, unsigned int& stringIndex) // FUNCTION: SHH 0x10307ec0
{
	TQuat q;

	L_Read(reader, stringIndex, "(");
	L_Read(reader, stringIndex, "quat");
	q.x = L_ReadFloat(reader, stringIndex);
	q.y = L_ReadFloat(reader, stringIndex);
	q.z = L_ReadFloat(reader, stringIndex);
	q.w = L_ReadFloat(reader, stringIndex);
	L_Read(reader, stringIndex, ")");

	return q;
}

TString TGPropertyReader::L_ReadString(TTextReader& reader, unsigned int& stringIndex) // FUNCTION: SHH 0x10307fe0
{
	if (stringIndex == stringCount) Abort(TErrorString("Unexpected end-of-file (%s)!", pReadingFile));

	L_Read(reader, stringIndex, "'");
	TString str("%s", reader.GetString(stringIndex++));
	L_Read(reader, stringIndex, "'");
	return str;
}

bool TGPropertyReader::L_ReadBool(TTextReader& reader, unsigned int& stringIndex) // FUNCTION: SHH 0x10308100
{
	if (stringIndex == stringCount) Abort(TErrorString("Unexpected end-of-file (%s)!", pReadingFile));

	if (StrICmp(reader.GetString(stringIndex), "TRUE") == 0)
	{
		stringIndex++;
		return true;
	}
	else if (StrICmp(reader.GetString(stringIndex), "FALSE") == 0)
	{
		stringIndex++;
		return false;
	}
	Abort(TString("Was expecting TRUE or FALSE, but instead found '%s'", reader.GetString(stringIndex)));
	return false;
}

























inline mesh::TPropertiesBaseContainer* mesh::TPropertyController::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x10308d60
{
	if (StrICmp(name, TPropertiesBaseContainer::XML_GetName()) == 0) { TPropertiesBaseContainer* pContainer = new TPropertiesBaseContainer; pContainer->XML_Serialize(f); return pContainer; }
	return NULL;
}


mesh::TPropertiesBase::TPropertiesBase() // FUNCTION: SHH 0x10308290
{
}

void mesh::TPropertiesBase::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x103082b0
{	f.XML_Attr("Path", m_path);
}


void mesh::TPropertiesBase::Prop_Serialize(TScriptDef* scriptDef) // FUNCTION: SHH 0x103082e0
{
}

void mesh::TPropertiesBaseContainer::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x103082f0
{
	f.XML_Attr("Name", m_name);
	f.XML_Attr("Inherits", m_inherits);
	m_props.XML_Serialize(f);
}

void mesh::TPropertiesBaseContainer::Prop_Serialize(TScriptDef* scriptDef) // FUNCTION: SHH 0x10308340
{
	scriptDef->Prop_AddStr("Name", m_name, 1);
	scriptDef->Prop_AddStr("Inherits", m_inherits, 1);
	m_props.Prop_Serialize(scriptDef);
}

void mesh::TPropertyList::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x103083a0
{
	f.XML_ElementInstanceList(TPropertyController(), m_propList, INT_MAX);
}

void mesh::TPropertyList::PostSerialize() // FUNCTION: SHH 0x103083e0
{
	for (int i = 0; i < m_propList.Length(); i++)
	{
		TString& inherits = m_propList[i]->m_inherits;
		if (!inherits.IsEmpty())
		{

			for (int j = i - 1; j >= 0; j--)
			{
				if (StrICmp(inherits.GetBufPtr(), m_propList[j]->m_name.GetBufPtr()) == 0)
				{
					m_propList[i]->m_parent = m_propList[j];
					break;
				}
			}
		}
	}

	for (int i = 0; i < m_propList.Length(); i++)
	{
		m_propList[i]->Inherit();
	}
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10309040 ??_ETPropertiesBaseContainer@mesh@@UAEPAXI@Z
// FUNCTION: SHH 0x10309080 ??1TPropertiesBase@mesh@@QAE@XZ
// FUNCTION: SHH 0x103090a0 ??1TPropertiesBaseContainer@mesh@@UAE@XZ
// FUNCTION: SHH 0x10308550 static ValidateName

// FUNCTION: SHH 0x10308a20 ??$XML_ElementInstanceList@UTPropertiesBaseContainer@mesh@@UTPropertyController@2@@TXMLPropertyFormatter@@QAEXABUTPropertyController@mesh@@AAU?$TArray@PAUTPropertiesBaseContainer@mesh@@@@H@Z
// FUNCTION: SHH 0x10308c70 ??$XML_ElementInstanceList@UTPropertiesBaseContainer@mesh@@UTPropertyController@2@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTPropertyController@mesh@@AAU?$TArray@PAUTPropertiesBaseContainer@mesh@@@@H@Z
// FUNCTION: SHH 0x10309130 ??$XML_ElementInstanceList@UTPropertiesBaseContainer@mesh@@UTPropertyController@2@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTPropertyController@mesh@@AAU?$TArray@PAUTPropertiesBaseContainer@mesh@@@@H@Z
// FUNCTION: SHH 0x10309250 ??$XML_ElementInstanceList@UTPropertiesBaseContainer@mesh@@UTPropertyController@2@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTPropertyController@mesh@@AAU?$TArray@PAUTPropertiesBaseContainer@mesh@@@@H@Z
// FUNCTION: SHH 0x10309450 ??$XML_ElementInstanceList@UTPropertiesBaseContainer@mesh@@UTPropertyController@2@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTPropertyController@mesh@@AAU?$TArray@PAUTPropertiesBaseContainer@mesh@@@@H@Z

// FUNCTION: SHH 0x10308b80 ?At@?$TArray@PAUTPropertiesBaseContainer@mesh@@@@QAEAAPAUTPropertiesBaseContainer@mesh@@H@Z
// FUNCTION: SHH 0x10309580 ?Add@?$TArray@PAUTPropertiesBaseContainer@mesh@@@@QAEHABQAUTPropertiesBaseContainer@mesh@@@Z
// FUNCTION: SHH 0x103096e0 ?Expand@?$TArray@PAUTPropertiesBaseContainer@mesh@@@@AAEXH@Z
// FUNCTION: SHH 0x10309780 ?MoveToNewBuffer@?$TArray@PAUTPropertiesBaseContainer@mesh@@@@AAEXXZ
// FUNCTION: SHH 0x10309830 ?SetAllocLength@?$TArray@PAUTPropertiesBaseContainer@mesh@@@@QAEXH@Z
// FUNCTION: SHH 0x103099e0 ?Allocate@?$TArray@PAUTPropertiesBaseContainer@mesh@@@@CAPAPAUTPropertiesBaseContainer@mesh@@H@Z
// FUNCTION: SHH 0x10309a30 ?Erase@?$TArray@PAUTPropertiesBaseContainer@mesh@@@@QAEXPAPAUTPropertiesBaseContainer@mesh@@0@Z

template mesh::TPropertiesBaseContainer*& TArray<mesh::TPropertiesBaseContainer*>::At(int);
template int TArray<mesh::TPropertiesBaseContainer*>::Add(mesh::TPropertiesBaseContainer* const&);
template void TArray<mesh::TPropertiesBaseContainer*>::Expand(int);
template void TArray<mesh::TPropertiesBaseContainer*>::MoveToNewBuffer();
template void TArray<mesh::TPropertiesBaseContainer*>::SetAllocLength(int);
template mesh::TPropertiesBaseContainer** TArray<mesh::TPropertiesBaseContainer*>::Allocate(int);
template void TArray<mesh::TPropertiesBaseContainer*>::Erase(mesh::TPropertiesBaseContainer**, mesh::TPropertiesBaseContainer**);
