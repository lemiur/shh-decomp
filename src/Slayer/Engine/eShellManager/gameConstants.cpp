#include "gamemanager.h"
#include "gameconstants.h"
#include "console/consolevariables.h"
#include "../../Standard/StdDynArray.hpp"
#include <string.h>

























// STUB: SHH 0x10f62850 // The constant bindings depend on the remaining PC static and dynamic parameter layouts. (void TGameManager::AddConstants())











































































































































































































































































































































































































































































































































































































































































































































































































































































































TConstantContainer::TConstantContainer() // FUNCTION: SHH 0x10f65020
{
}

TConstantContainer::~TConstantContainer() // STUB: SHH 0x10f65120 // PC teardown still needs the original hash bucket cleanup and deletion boundaries.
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

bool TConstantContainer::AddConstant(const char* const name, bool* varRef) // STUB: SHH 0x10f65240 // The PC cvar hash lookup reserves an inline frame before binding the boolean.
{


	if (m_Constants.Find(name))
		return false;

	cvbool* constant = new cvbool(varRef);
	SetDelayed(name, constant);
	m_Constants.Insert(name, constant);
	return true;


}

bool TConstantContainer::AddConstant(const char* const name, TString* varRef) // STUB: SHH 0x10f65300 // The PC cvar hash lookup reserves an inline frame before binding the string.
{


	if (m_Constants.Find(name))
		return false;

	cvstring* constant = new cvstring(varRef);
	SetDelayed(name, constant);
	m_Constants.Insert(name, constant);
	return true;


}

bool TConstantContainer::AddConstant(const char* const name, float* varRef, const float low, const float high) // STUB: SHH 0x10f653c0 // The PC cvar hash lookup reserves an inline frame before binding the float and range.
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

bool TConstantContainer::AddConstant(const char* const name, int* varRef, const int low, const int high) // STUB: SHH 0x10f654c0 // The PC cvar hash lookup reserves an inline frame before binding the integer and range.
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

void TConstantContainer::SetDelayed(const char* const name, cvar* constant) // STUB: SHH 0x10f655b0 // The original by-reference hash lookup and removal helpers still affect the frame.
{
	TString* initializer;
	if (m_Unprocessed.Find(initializer, name))
	{
		constant->setstring(*initializer);
		m_Unprocessed.Remove(name);
	}
}

// STUB: SHH 0x10f65600 // Reporting still needs the hash-name collection and exact formatting loop. (void TConstantContainer::ReportUnprocessed())


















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

// STUB: SHH 0x10f65a50 // The constants file callback and custom command tokenization remain open. (void TGameManager::LoadConstants())


















































void TGameManager::ParseConstantParams(const TArray<TString>& dArg) // STUB: SHH 0x10f65d60 // The PC parser stages the token separator and string temporaries in different slots.
{




	for (int i = 0; i < dArg.Length(); i++)
	{
		const TString& arg = dArg.At(i);
		bool bExecutable = false;
		for (int j = 0; (*arg)[j]; j++)
		{
			if (!StrNICmp(*arg + j, ".exe", 4))
			{
				bExecutable = true;
				break;
			}
		}

		if (bExecutable)
			continue;

		char str[1024];
		StrCpy(str, *arg);
		char* pSeparator = strchr(str, ':');
		char* pEqual = strchr(str, '=');
		if (pEqual && (!pSeparator || pEqual < pSeparator))
			pSeparator = pEqual;

		if (!pSeparator)
			continue;

		char separator = *pSeparator;
		*pSeparator = 0;
		m_constants.Add(str, pSeparator + 1);
		*pSeparator = separator;
		m_constants.SetValue(str, pSeparator + 1);
	}




}
// STUB: SHH 0x10f66c90 ?Find@?$THashString@UTString@@$0CF@@@QBE?AUTString@@PBD@Z // The by-value hash lookup still needs its original inline body.
