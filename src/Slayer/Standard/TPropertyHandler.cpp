// TPropertyHandler.cpp -- transfer property data through an archive.
// flags: /O2 /Ob2
#include "TPropertyHandler.h"
#include "TProperty.h"
#include "StdFile.h"
#include "StdDynArray.hpp"
#include "StdSimple.h"
#include "StdAssert.h"
#include <exception>
enum { PROPERTY_READ_ONLY = 1, PROPERTY_WRITE_DEFAULT = 4, PROPERTY_NO_SERIALIZE = 0x100, PROPERTY_DATA_TYPE = 1 };
// Packs the properties, defaults included, into a buffer the caller must delete. Null for types other than 1.
unsigned char* TPropertyHandler::GetData(int nDataType, unsigned int& nSize) // FUNCTION: SHH 0x10cabf40
{
	CRASH_TRACE();

	unsigned char* pReturn = 0;

	if (nDataType == PROPERTY_DATA_TYPE)
	{
		CRASH_TRACE();

		const TStdFileHandle* fileHandle = StdFile::MemoryFileOpen(WriteAccess, 0, 0);

		if (StdFile::GetError(fileHandle) == 0)
		{
			CRASH_TRACE();

			TArchiveWriteFile aArchive(fileHandle, false);


			aArchive.m_bArchiveDefaults = true;
			SerializeProperties(aArchive);
			StdFile::MemoryFileGetData(fileHandle, pReturn, nSize);
			StdFile::MemoryFileClose(fileHandle);
		}
	}

	return pReturn;
}
bool TPropertyHandler::SetData(int nDataType, unsigned char* pData, unsigned int nSize, bool bArchiveDefaults) // FUNCTION: SHH 0x10cac140
{
	CRASH_TRACE();

	bool bResult = false;

	if (nDataType == PROPERTY_DATA_TYPE && pData)
	{
		CRASH_TRACE();

		const TStdFileHandle* fileHandle = StdFile::MemoryFileOpen(ReadAccess, pData, nSize);
		if (StdFile::GetError(fileHandle) == 0)
		{

			CRASH_TRACE();
			TArchiveReadFile aArchive(fileHandle, false);

			aArchive.m_bArchiveDefaults = bArchiveDefaults;
			SerializeProperties(aArchive);

			bResult = true;
			StdFile::MemoryFileClose(fileHandle);
		}
	}

	return bResult;
}

// Reads or writes the properties. Classes that save more than that override this.
void TPropertyHandler::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x10cac340
{
	CRASH_TRACE();

	SerializeProperties(aArchive);
}

// Reads or writes the properties as name and value pairs. Writing skips values that match the object's template
// and, unless the archive or the property asks for them, defaults. Reading skips unknown and read-only ones.
void TPropertyHandler::SerializeProperties(TArchive& aArchive) // FUNCTION: SHH 0x10cac400
{
	CRASH_TRACE();

	if (aArchive.IsReading())
	{
		CRASH_TRACE();
		enum { STRBUF_LENGTH = 256 };
		char szStrDesc[STRBUF_LENGTH];
		int len;
		int nTotal;

		// The original queries the position before reading the property count.
		int pos = aArchive.Pos();
		aArchive << nTotal;

		for (int ii = 0; ii < nTotal; ++ii)
		{

			aArchive << len;
			ASSERT(len < STRBUF_LENGTH);

			aArchive.Serialize(szStrDesc, len);
			szStrDesc[len] = '\0';

			CRASH_TRACE(); CRASH_TRACE_LABEL(szStrDesc);

			TProperty* pProperty = Prop_FindProperty(szStrDesc);

			aArchive.SizePush();

			if (pProperty && !(pProperty->flags & PROPERTY_READ_ONLY))
			{
				CRASH_TRACE();







				pProperty->SerializeProperty(aArchive, Prop_GetPropertyDataPtr(), Prop_GetPropertyDataPtrDefault(), -1);
			}

			aArchive.SizePop();
		}
	}
	else
	{
		CRASH_TRACE();

		TArray<TProperty*> aSerializePropertyArray;
		TArray<TProperty*>& aPropertyArray = Prop_GetPropertyArray();

		aSerializePropertyArray.Reserve(aPropertyArray.Length());

		for (int ii = 0, nTotal = aPropertyArray.Length(); ii < nTotal; ++ii)
		{
			TProperty* pProperty = aPropertyArray[ii];

			CRASH_TRACE(); CRASH_TRACE_LABEL(pProperty->pszDesc);

			if (!(pProperty->flags & PROPERTY_NO_SERIALIZE)
				&& (aArchive.m_bArchiveDefaults || (pProperty->flags & PROPERTY_WRITE_DEFAULT) || !pProperty->IsSameAsDefault(Prop_GetPropertyDataPtr(), Prop_GetPropertyDataPtrDefault(), -1))
				&& !IsDefaultTemplateProperty(pProperty))
			{
				aSerializePropertyArray.Add(pProperty);
			}
		}

		CRASH_TRACE();

		int nLength = aSerializePropertyArray.Length();

		aArchive << nLength;

		for (int ii = 0, nTotal = aSerializePropertyArray.Length(); ii < nTotal; ++ii)
		{
			TProperty* pProperty = aSerializePropertyArray[ii];

			CRASH_TRACE(); CRASH_TRACE_LABEL(pProperty->pszDesc);

			TString strDesc(pProperty->pszDesc);

			aArchive << strDesc;

			aArchive.SizePush();
			pProperty->SerializeProperty(aArchive, Prop_GetPropertyDataPtr(), Prop_GetPropertyDataPtrDefault(), -1);
			aArchive.SizePop();
		}
	}
}
// FUNCTION: SHH 0x10cac3e0 ?Reserve@?$TArray@PAUTProperty@@@@QAEXH@Z
