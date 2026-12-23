// flags: /O2 /Ob2



#include <exception>
#include "TModulatorTable.h"
#include "StdArchive.h"
#include "StdAssert.h"
#include "StdMem_Track.h"
// Starts with the name "Unnamed". The table has no defined values until it is generated or loaded.
TModulatorTable::TModulatorTable() // FUNCTION: SHH 0x100f78e0
{

	StrCpy(m_pszName, "Unnamed");
}
// Nothing to release; the table and the name are part of the object.
TModulatorTable::~TModulatorTable() // FUNCTION: SHH 0x100f7950
{
}

// Returns the table value at a time from 0 to 1, blended between the two nearest entries.
float TModulatorTable::GetValue(float aTime) // FUNCTION: SHH 0x100f7960
{

	float fIndex = aTime * (sizeof(m_LookupTable) - 2);
	int nIndex = (int)fIndex;

	ASSERTMSG((nIndex >= 0) && (nIndex <= 62), TString("TModulatorTable::GetValue(%f) = %d; Out of range (0 - 62) (table: %s)", aTime, nIndex, m_pszName));


	float fPortion = fIndex - nIndex;


	return (float)(m_LookupTable[nIndex] * (1.0f / 255.0f)) * (1.0f - fPortion)
	     + (float)(m_LookupTable[nIndex + 1] * (1.0f / 255.0f)) * fPortion;


}
// Replaces each time in the list with its table value. Times outside 0 to 1 are not caught.
void TModulatorTable::GetValueList(int count, float* list) // FUNCTION: SHH 0x100f7b10
{

	for (int i = 0; i < count; ++i)
	{

		float fIndex = list[i] * (sizeof(m_LookupTable) - 2);
		int nIndex = (int)fIndex;
		float fPortion = fIndex - nIndex;
		list[i] = (float)(m_LookupTable[nIndex] * (1.0f / 255.0f)) * (1.0f - fPortion)
		        + (float)(m_LookupTable[nIndex + 1] * (1.0f / 255.0f)) * fPortion;
	}


}
bool TModulatorTable::SetName(const char* pszName) // FUNCTION: SHH 0x100f7c00
{
	ASSERT(pszName);

	int nLen = StrLen(pszName);
	if (nLen < (int)sizeof(m_pszName))
	{
		StrNCpy(m_pszName, pszName, nLen);
		m_pszName[nLen] = 0;
	}
	else
	{
		StrNCpy(m_pszName, pszName, sizeof(m_pszName) - 1);
		m_pszName[sizeof(m_pszName)] = 0; // RULE-EXCEPTION: R36, retail terminates one byte beyond the name
	}
	m_pszName[sizeof(m_pszName) - 1] = 0;

	return true;
}
// Sets the name, which is cut to 15 characters.
bool TModulatorTable::SetName(TString name) // FUNCTION: SHH 0x100f7eb0
{
	return SetName(*name);
}
// Returns the name of the modulator.
const char* TModulatorTable::GetName() // FUNCTION: SHH 0x100f7ca0
{
	return m_pszName;
}

// Returns true if isname is the name of this modulator; upper and lower case matter.
bool TModulatorTable::IsName(const char* isname) // FUNCTION: SHH 0x100f7cb0
{
	if (StrCmp(m_pszName, isname) == 0)
		return true;
	return false;
}
void TModulatorTable::CopyArchive(TModulatorTableArchive* pSrc) // FUNCTION: SHH 0x100f7cd0
{
	ASSERT(pSrc);

	StrCpy(m_pszName, pSrc->m_pszName);

	for (int i = 0; i < (int)sizeof(m_LookupTable); ++i)
	{

		m_LookupTable[i] = pSrc->m_LookupTable[i];
	}

}
// Reads or writes the 64 table entries, with their number in front. The name is not included.
bool TModulatorTable::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x100f7d50
{



	int nSize = sizeof(m_LookupTable);

	aArchive << nSize;

	if (aArchive.IsReading() && nSize > (int)sizeof(m_LookupTable))
		nSize = sizeof(m_LookupTable);


	for (int i = 0; i < nSize; ++i)

		aArchive << m_LookupTable[i];


	return true;
}


// Copies the name and the table of a modulator, so that they can be stored.
void TModulatorTableArchive::Copy(TModulatorTable* pSrc) // FUNCTION: SHH 0x100f7dd0
{
	ASSERT(pSrc);
	StrCpy(m_pszName, pSrc->GetName());

	for (int i = 0; i < (int)sizeof(m_LookupTable); ++i)

		m_LookupTable[i] = pSrc->GetTableEntry(i);

}
// Reads or writes the name and the 64 table entries. A name must be shorter than 16 characters.
bool TModulatorTableArchive::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x100f7f20
{


	TString name;

	if (aArchive.IsReading())
	{
		aArchive << name;
		StrCpy(m_pszName, *name);
	}
	else
	{
		name.Set("%s", m_pszName);
		aArchive << name;
	}

	for (int i = 0; i < (int)sizeof(m_LookupTable); ++i)

		aArchive << m_LookupTable[i];


	return true;
}
// Reads or writes the name and table of a modulator.
TArchive& operator<<(TArchive& archive, TModulatorTableArchive& aModulatorTableArchive) // FUNCTION: SHH 0x100f7e60
{
	aModulatorTableArchive.Serialize(archive);
	return archive;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x100f7e80 ??_ETModulatorTable@@UAEPAXI@Z
