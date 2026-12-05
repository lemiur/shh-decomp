#include "gamemanager.h"
#include "gameconstants.h"
#include "console/consolevariables.h"
#include "../../Standard/StdDynArray.hpp"
#include <string.h>
#include "../../Standard/StdFile.h"
#include "../../Standard/StdTextReader.h"























// STUB: SHH 0x10f62850 // The constant bindings depend on the remaining PC static and dynamic parameter layouts. (void TGameManager::AddConstants())











































































































































































































































































































































































































































































































































































































































































































































































































































































































TConstantContainer::TConstantContainer() // FUNCTION: SHH 0x10f65020
{
}

TConstantContainer::~TConstantContainer() // FUNCTION: SHH 0x10f65120
{
	m_Constants.ClearAndDelete();
}

void TConstantContainer::Add(const char* const name, const char* const value) // STUB: SHH 0x10f65190 // Delayed insertion and the existing value lookup take different inline paths in the PC object.
{
	cvar* constant = m_Constants.Find(name);
	if (constant)
		constant->setstring(value);
	else
		m_Unprocessed.Insert(name, value);

}

bool TConstantContainer::AddConstant(const char* const name, bool* varRef) // FUNCTION: SHH 0x10f65240
{


	if (m_Constants.Find(name))
		return false;

	cvbool* constant = new cvbool(varRef);
	SetDelayed(name, constant);
	m_Constants.Insert(name, constant);
	return true;


}

bool TConstantContainer::AddConstant(const char* const name, TString* varRef) // FUNCTION: SHH 0x10f65300
{


	if (m_Constants.Find(name))
		return false;

	cvstring* constant = new cvstring(varRef);
	SetDelayed(name, constant);
	m_Constants.Insert(name, constant);
	return true;


}

bool TConstantContainer::AddConstant(const char* const name, float* varRef, const float low, const float high) // FUNCTION: SHH 0x10f653c0
{


	if (m_Constants.Find(name))
		return false;

	cvfloat* constant = new cvfloat(varRef);
	constant->m_rMin = low;
	constant->m_rMax = high;
	SetDelayed(name, constant);
	m_Constants.Insert(name, constant);
	return true;



}

bool TConstantContainer::AddConstant(const char* const name, int* varRef, const int low, const int high) // FUNCTION: SHH 0x10f654c0
{


	if (m_Constants.Find(name))
		return false;

	cvint* constant = new cvint(varRef);
	constant->m_iMin = low;
	constant->m_iMax = high;
	SetDelayed(name, constant);
	m_Constants.Insert(name, constant);
	return true;



}

void TConstantContainer::SetDelayed(const char* const name, cvar* constant) // FUNCTION: SHH 0x10f655b0
{
	TString* initializer;
	if (m_Unprocessed.Find(initializer, name))
	{
		constant->setstring(*initializer);
		m_Unprocessed.Remove(name);
	}
}







































































void TConstantContainer::ReportUnprocessed() // FUNCTION: SHH 0x10f65600
{
	TArray<const char*> names;
	m_Unprocessed.AccumulateNames(names);
	if (!names.IsEmpty())
	{
		TArray<TString> values;
		m_Unprocessed.AccumulateData(values);
		ASSERTMSG(names.Length()==values.Length(), "This really should not happen!  -KB-");
		Log(TString("You have %d initialization constants that couldn't be parsed:", names.Length()));
		for (int i = 0; i < names.Length(); ++i)
		{
			Log(TString("\t%s:%s", names[i], *values[i]));
		}
		m_Unprocessed.Clear();
	}
}

bool TConstantContainer::Exists(const char* const name) // FUNCTION: SHH 0x10f65950
{
	return m_Unprocessed.Find(name) != static_cast<const char*>(0);
}

void TConstantContainer::SetValue(const char* const name, const char* const value) // STUB: SHH 0x10f659d0 // The retail callback lookup and dispatch use a different inline staging path.
{
	cvar* constant = m_Constants.Find(name);
	if (constant)
		constant->setstring(value);

}

void TGameManager::LoadConstants() // FUNCTION: SHH 0x10f65a50
{
	const TStdFileHandle* fileHandle = StdFile::Open(ReadAccess, "default_pc.cfg", false);
	if (StdFile::GetError(fileHandle))
		return;
	unsigned int size = StdFile::Length(fileHandle);
	char* pBuffer = new char[size + 1];
	StdFile::Serialize(fileHandle, size, pBuffer);
	StdFile::Close(fileHandle);
	pBuffer[size] = 0;
	TTextReaderParams params(" :=", "", " \t", "#");
	params.bReturnSeparators = true;
	TTextReader reader(pBuffer, size, params);
	delete pBuffer;
	for (unsigned int i = 0; i < reader.nLines; ++i)
	{
		if (!reader.dLine[i].indexStringCount)
			continue;
		if (!StrNCmp(reader.GetString(reader.dLine[i].indexFirstString), "[", 1))
		{
			TString str("%s", reader.GetLineString(i, 0));
			for (unsigned int j = 1; j < reader.dLine[i].indexStringCount; ++j)
			{
				str.Append(TString(" %s", reader.GetLineString(i, j)));
			}
			m_dCustomConstantCommand.Add(str);
			continue;
		}
		if (reader.dLine[i].indexStringCount >= 3)
		{
			const char* name = reader.GetString(reader.dLine[i].indexFirstString);
			const char* value = reader.GetString(reader.dLine[i].indexFirstString + 2);
			m_constants.Add(name, value);
		}
	}
}















void TGameManager::ParseConstantParams(const TArray<TString>& dArg) // FUNCTION: SHH 0x10f65d60
{
	char* pSep;
	char* pEqual;
	char separator;

	for (int i = 0; i < dArg.Length(); i++)
	{
		const TString& arg = dArg.At(i);
		bool bIsExecutable = false;
		for (int j = 0; (*arg)[j]; j++)
		{
			if (!StrNICmp(*arg + j, ".exe", 4))
			{
				bIsExecutable = true;
				break;
			}
		}

		if (bIsExecutable)
			continue;

		char str[1024];
		StrCpy(str, *arg);
		pSep = strchr(str, ':');
		pEqual = strchr(str, '=');
		if (pEqual && (!pSep || (int)pEqual < (int)pSep))
			pSep = pEqual;

		if (!pSep)
			continue;

		separator = *pSep;
		*pSep = 0;
		m_constants.Add(str, pSep + 1);
		*pSep = separator;
		m_constants.SetValue(str, pSep + 1);
	}




}
// STUB: SHH 0x10f66c90 ?Find@?$THashString@UTString@@$0CF@@@QBE?AUTString@@PBD@Z // The by-value hash lookup still needs its original inline body.
