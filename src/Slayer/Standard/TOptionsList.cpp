// TOptionsList.cpp -- Owns options and serializes their values.
#include "TOptionsList.h"
#include "StdDynArray.hpp"
#include "StdIDString.hpp"
#include <TOption.h>
#include "MXML.h"
#include "StdMem_Track.h"
#include "StdSimple.h"


TOptionsList::TOptionsList() // FUNCTION: SHH 0x100bf010
{
	m_nUserData = 0;
}



TOptionsList::TOptionsList(const TOptionsList& list) // FUNCTION: SHH 0x100bf080
{
	m_nUserData = list.m_nUserData;

	CRASH_TRACE();
	Reserve(list.Length());
	for (int i = 0, count = list.Length(); i < count; ++i)
	{
		TOption* pOption = list[i]->Duplicate();
		Add(pOption);
	}
}


TOptionsList::~TOptionsList() // FUNCTION: SHH 0x100bf1a0
{
	CRASH_TRACE();
	CleanUp();
}


void TOptionsList::CleanUp() // FUNCTION: SHH 0x100bf240
{
	CRASH_TRACE();
	ClearAndDelete(*this);
}


void TOptionsList::Serialize(CXMLTree* pTree, bool bLoad) // STUB: SHH 0x100bf2c0 // Resolve XML pair construction, nested group branches, and cleanup.
{
	CRASH_TRACE();
	if (pTree)
	{
		typedef Std::Pair<CXMLTree*, TString> TXMLTreeNamePair;
		TArray<TXMLTreeNamePair> aXMLTreeNamePairList;

		if (!bLoad)
		{
			pTree->RemoveChildren();
		}

		aXMLTreeNamePairList.Add(TXMLTreeNamePair(pTree, TString("")));
		for (int i = 0, count = Length(); i < count; ++i)
		{
			TOption* pOption = (*this)[i];
			int nBranchLevel = pOption->BranchLevel();
			if (nBranchLevel >= 0)
			{
				CXMLTree* pOptionTree = aXMLTreeNamePairList.Back().first
					? pOption->Serialize(aXMLTreeNamePairList.Back().first, bLoad)
					: 0;
				if (nBranchLevel)
				{
					aXMLTreeNamePairList.Add(TXMLTreeNamePair(pOptionTree, pOption->m_strDescription));
				}
			}
			else
			{



				ASSERT(aXMLTreeNamePairList.Length() && (pOption->m_strDescription == TString( ".%s", *aXMLTreeNamePairList.Back().second )));
				aXMLTreeNamePairList.Pop();
			}
		}
	}
}

void TOptionsList::LoadFromString(const TString& str) // STUB: SHH 0x100bf650 // Resolve the option-string array and loop local placement.
{
	CRASH_TRACE();
	if (!str.IsEmpty())
	{
		TArray<TString> aOptionStrings;
		str.GetDelimited(aOptionStrings, '\n', false);
		for (int i = 0, count = aOptionStrings.Length(); i < count; i += 2)
		{
			TOption* pOption = FindOption(aOptionStrings[i], false, i / 2);
			if (pOption)
			{
				pOption->SetValue(aOptionStrings[i + 1]);
			}
		}
	}
}






void TOptionsList::StoreToString(TString& result, TOptionsList& defaults, bool bSaveDefaults) // STUB: SHH 0x100bf7b0 // Recover saving condition and string cleanup order.
{
	CRASH_TRACE();
	for (int i = 0, count = defaults.Length(); i < count; ++i)
	{
		TOption* pDefault = defaults[i];
		TOption* pOption = (*this)[i];
		bool bStore = bSaveDefaults || !(pOption->GetValue() == pDefault->GetValue());
		if (bStore)
		{
			result += pOption->m_strDescription;
			result += "\n";
			result += pOption->GetValue();
			result += "\n";
		}
	}
}


void TOptionsList::LoadFromHexDump(const TString& hexDump) // STUB: SHH 0x100bfa00 // Lock-free SAME; awaiting a match run
{
	CRASH_TRACE();
	TString strDecoded = hexDump.FromHexDump();
	LoadFromString(strDecoded);
}


void TOptionsList::StoreToHexDump(TString& result, TOptionsList& options, bool bSaveDefaults) // FUNCTION: SHH 0x100bfaa0
{
	CRASH_TRACE();
	StoreToString(result, options, bSaveDefaults);
	result = result.ToHexDump();
}


TOption* TOptionsList::FindOption(const TString& name, bool bCaseSensitive, int index) // STUB: SHH 0x100bfb60 // Lock-free SAME; awaiting a match run
{
	CRASH_TRACE(); CRASH_TRACE_LABEL(*name);

	TOption* pResult = 0;
	TString strName(name);

	if (!bCaseSensitive)
	{
		strName.ToLower();
	}

	if (index >= 0 && index < Length())
	{
		TOption* pOption = (*this)[index];
		TString strOption(pOption->m_strDescription);
		if (!bCaseSensitive)
		{
			strOption.ToLower();
		}
		if (strName == strOption)
		{
			pResult = pOption;
		}
	}

	for (iterator it = Begin(); it != End() && !pResult; ++it)
	{
		TOption* pOption = *it;
		TString strOption(pOption->m_strDescription);
		if (!bCaseSensitive)
		{
			strOption.ToLower();
		}
		if (strName == strOption)
		{
			pResult = pOption;
		}
	}
	return pResult;
}






void TOptionsList::MergeList(TOptionsList& list) // FUNCTION: SHH 0x100bfdb0
{
	CRASH_TRACE();
	for (int i = 0, count = list.Length(); i < count; ++i)
	{
		TOption* pSource = list[i];
		TOption* pExisting = FindOption(pSource->m_strDescription, false, i);
		if (pExisting)
		{
			bool bDifferent = !(pSource->GetValue() == pExisting->GetValue());
			if (bDifferent)
			{
				pExisting->SetMultipleValue(true);
			}
			pExisting->m_nFlags &= pSource->m_nFlags;
		}
		else
		{
			Add(pSource->Duplicate());
		}
	}
}


TOption_GroupPush* TOptionsList::Opt_AddGroupPush(TString name, int flags) // FUNCTION: SHH 0x100bff60
{
	CRASH_TRACE();
	CRASH_TRACE_LABEL(*name);

	TOption_GroupPush* pGroupOption = new TOption_GroupPush;
	pGroupOption->m_strDescription = name;
	pGroupOption->m_nFlags = flags;
	Add(pGroupOption);
	return pGroupOption;
}


TOption_GroupPop* TOptionsList::Opt_AddGroupPop(TString name, int flags) // FUNCTION: SHH 0x100c00a0
{
	CRASH_TRACE();
	CRASH_TRACE_LABEL(*name);

	TOption_GroupPop* pGroupPopOpt = new TOption_GroupPop;
	pGroupPopOpt->m_strDescription = TString(".%s", *name);
	pGroupPopOpt->m_nFlags = flags;
	Add(pGroupPopOpt);
	return pGroupPopOpt;
}


TOption_FilterGroupPush* TOptionsList::Opt_AddFilterGroupPush(TString name, TString& data, TArray<TString>& aDropStringArray, int flags) // STUB: SHH 0x100c0210 // Lock-free SAME; awaiting a match run
{
	CRASH_TRACE(); CRASH_TRACE_LABEL(*name);


	TOption_FilterGroupPush* pFilterGroupPush = new TOption_FilterGroupPush(aDropStringArray);
	pFilterGroupPush->m_strDescription = name;
	pFilterGroupPush->m_nFlags = flags;
	pFilterGroupPush->m_pData = &data;
	pFilterGroupPush->InitData();
	pFilterGroupPush->ResetDefault();
	Add(pFilterGroupPush);
	return pFilterGroupPush;
}
TOption_IntFilterGroupPush* TOptionsList::Opt_AddIntFilterGroupPush(TString name, int& data, TArray<TString>& aDropStringArray, int flags) // FUNCTION: SHH 0x100c0370
{
	CRASH_TRACE();
	CRASH_TRACE_LABEL(*name);

	TOption_IntFilterGroupPush* pOption = new TOption_IntFilterGroupPush(aDropStringArray);
	pOption->m_strDescription = name;
	pOption->m_nFlags = flags;
	pOption->m_pData = &data;
	pOption->InitData();
	pOption->ResetDefault();
	Add(pOption);
	return pOption;
}
TOption_Bool* TOptionsList::Opt_AddBool(TString name, bool& data, int flags) // STUB: SHH 0x100c04d0 // Lock-free SAME; awaiting a match run
{
	CRASH_TRACE(); CRASH_TRACE_LABEL(*name);


	TOption_Bool* pNewOption = new TOption_Bool;
	pNewOption->m_strDescription = name;
	pNewOption->m_nFlags = flags;
	pNewOption->m_pData = &data;
	pNewOption->InitData();
	pNewOption->ResetDefault();
	Add(pNewOption);
	return pNewOption;
}
TOption_Integer* TOptionsList::Opt_AddInteger(TString name, int& data, int minValue, int maxValue, int flags) // FUNCTION: SHH 0x100c0640
{
	CRASH_TRACE();
	CRASH_TRACE_LABEL(*name);

	TOption_Integer* pIntegerOption = new TOption_Integer(minValue, maxValue);
	pIntegerOption->m_strDescription = name;
	pIntegerOption->m_nFlags = flags;
	pIntegerOption->m_pData = &data;
	pIntegerOption->InitData();
	pIntegerOption->ResetDefault();
	Add(pIntegerOption);
	return pIntegerOption;
}
TOption_Float* TOptionsList::Opt_AddFloat(TString name, float& data, float minValue, float maxValue, TString format, int flags) // FUNCTION: SHH 0x100c07a0
{
	CRASH_TRACE();
	CRASH_TRACE_LABEL(*name);

	TOption_Float* pNewFloat = new TOption_Float(format, minValue, maxValue);
	pNewFloat->m_strDescription = name;
	pNewFloat->m_nFlags = flags;
	pNewFloat->m_pData = &data;
	pNewFloat->InitData();
	pNewFloat->ResetDefault();
	Add(pNewFloat);
	return pNewFloat;
}
TOption_Double* TOptionsList::Opt_AddDouble(TString name, double& data, double minValue, double maxValue, TString format, int flags) // FUNCTION: SHH 0x100c0920
{
	CRASH_TRACE();
	CRASH_TRACE_LABEL(*name);

	TOption_Double* pDoubleOption = new TOption_Double(format, minValue, maxValue);
	pDoubleOption->m_strDescription = name;
	pDoubleOption->m_nFlags = flags;
	pDoubleOption->m_pData = &data;
	pDoubleOption->InitData();
	pDoubleOption->ResetDefault();
	Add(pDoubleOption);
	return pDoubleOption;
}
TOption_Color* TOptionsList::Opt_AddColor(TString name, TColor& data, int flags) // STUB: SHH 0x100c0ab0 // Lock-free SAME; awaiting a match run
{
	CRASH_TRACE(); CRASH_TRACE_LABEL(*name);


	TOption_Color* pColorOption = new TOption_Color;
	pColorOption->m_strDescription = name;
	pColorOption->m_nFlags = flags;
	pColorOption->m_pData = &data;
	pColorOption->InitData();
	pColorOption->ResetDefault();
	Add(pColorOption);
	return pColorOption;
}
TOption_RGB* TOptionsList::Opt_AddColor(TString name, TRGB& data, int flags) // STUB: SHH 0x100c0c20 // Lock-free SAME; awaiting a match run
{
	CRASH_TRACE(); CRASH_TRACE_LABEL(*name);


	TOption_RGB* pColorOption = new TOption_RGB;
	pColorOption->m_strDescription = name;
	pColorOption->m_nFlags = flags;
	pColorOption->m_pData = &data;
	pColorOption->InitData();
	pColorOption->ResetDefault();
	Add(pColorOption);
	return pColorOption;
}
TOption_RGBA* TOptionsList::Opt_AddRGBA(TString name, TRGBA& data, int flags) // FUNCTION: SHH 0x100c0d80
{
	CRASH_TRACE();
	CRASH_TRACE_LABEL(*name);

	TOption_RGBA* pRGBA = new TOption_RGBA;
	pRGBA->m_strDescription = name;
	pRGBA->m_nFlags = flags;
	pRGBA->m_pData = &data;
	pRGBA->InitData();
	pRGBA->ResetDefault();
	Add(pRGBA);
	return pRGBA;
}
TOption_RGBI* TOptionsList::Opt_AddRGBI(TString name, TRGBA& data, int flags) // FUNCTION: SHH 0x100c0ef0
{
	CRASH_TRACE();
	CRASH_TRACE_LABEL(*name);

	TOption_RGBI* pRGBI = new TOption_RGBI;
	pRGBI->m_strDescription = name;
	pRGBI->m_nFlags = flags;
	pRGBI->m_pData = &data;
	pRGBI->InitData();
	pRGBI->ResetDefault();
	Add(pRGBI);
	return pRGBI;
}
TOption_RGBAI* TOptionsList::Opt_AddRGBAI(TString name, TRGBAI& data, int flags) // STUB: SHH 0x100c1060 // Lock-free SAME; awaiting a match run
{
	CRASH_TRACE(); CRASH_TRACE_LABEL(*name);


	TOption_RGBAI* pNewOption = new TOption_RGBAI;
	pNewOption->m_strDescription = name;
	pNewOption->m_nFlags = flags;
	pNewOption->m_pData = &data;
	pNewOption->InitData();
	pNewOption->ResetDefault();
	Add(pNewOption);
	return pNewOption;
}
TOption_String* TOptionsList::Opt_AddString(TString name, TString& data, int flags) // FUNCTION: SHH 0x100c11d0
{
	CRASH_TRACE();
	CRASH_TRACE_LABEL(*name);

	TOption_String* pNewString = new TOption_String;
	pNewString->m_strDescription = name;
	pNewString->m_nFlags = flags;
	pNewString->m_pData = &data;
	pNewString->InitData();
	pNewString->ResetDefault();
	Add(pNewString);
	return pNewString;
}
TOption_IDString* TOptionsList::Opt_AddIDString(TString name, TIDString& data, int flags) // STUB: SHH 0x100c1350 // Lock-free SAME; awaiting a match run
{
	CRASH_TRACE(); CRASH_TRACE_LABEL(*name);


	TOption_IDString* pNewOption = new TOption_IDString;
	pNewOption->m_strDescription = name;
	pNewOption->m_nFlags = flags;
	pNewOption->m_pData = &data;
	pNewOption->InitData();
	pNewOption->ResetDefault();
	Add(pNewOption);
	return pNewOption;
}
TOption_StringArray* TOptionsList::Opt_AddStringArray(TString name, TArray<TString>& data, int flags) // FUNCTION: SHH 0x100c14d0
{
	CRASH_TRACE();
	CRASH_TRACE_LABEL(*name);

	TOption_StringArray* pOption = new TOption_StringArray;
	pOption->m_strDescription = name;
	pOption->m_nFlags = flags;
	pOption->m_pData = &data;
	pOption->InitData();
	pOption->ResetDefault();
	Add(pOption);
	return pOption;
}
TOption_IDStringArray* TOptionsList::Opt_AddIDStringArray(TString name, TArray<TIDString>& data, int flags) // STUB: SHH 0x100c1650 // Lock-free SAME; awaiting a match run
{
	CRASH_TRACE(); CRASH_TRACE_LABEL(*name);


	TOption_IDStringArray* pNewOption = new TOption_IDStringArray;
	pNewOption->m_strDescription = name;
	pNewOption->m_nFlags = flags;
	pNewOption->m_pData = &data;
	pNewOption->InitData();
	pNewOption->ResetDefault();
	Add(pNewOption);
	return pNewOption;
}
TOption_Password* TOptionsList::Opt_AddPassword(TString name, TString& data, int flags) // STUB: SHH 0x100c17d0 // Lock-free SAME; awaiting a match run
{
	CRASH_TRACE(); CRASH_TRACE_LABEL(*name);


	TOption_Password* pNewOption = new TOption_Password;
	pNewOption->m_strDescription = name;
	pNewOption->m_nFlags = flags;
	pNewOption->m_pData = &data;
	pNewOption->InitData();
	pNewOption->ResetDefault();
	Add(pNewOption);
	return pNewOption;
}
TOption_DropList* TOptionsList::Opt_AddDropList(TString name, TString& data, TArray<TString>& aDropStringArray, int flags) // FUNCTION: SHH 0x100c1950
{
	CRASH_TRACE();
	CRASH_TRACE_LABEL(*name);

	TOption_DropList* pDropListOpt = new TOption_DropList(aDropStringArray);
	pDropListOpt->m_strDescription = name;
	pDropListOpt->m_nFlags = flags;
	pDropListOpt->m_pData = &data;
	pDropListOpt->InitData();
	pDropListOpt->ResetDefault();
	Add(pDropListOpt);
	return pDropListOpt;
}
TOption_IntDropList* TOptionsList::Opt_AddIntDropList(TString name, int& data, TArray<TString>& aDropStringArray, int flags) // FUNCTION: SHH 0x100c1ab0
{
	CRASH_TRACE();
	CRASH_TRACE_LABEL(*name);

	TOption_IntDropList* pIntDropListOpt = new TOption_IntDropList(aDropStringArray);
	pIntDropListOpt->m_strDescription = name;
	pIntDropListOpt->m_nFlags = flags;
	pIntDropListOpt->m_pData = &data;
	pIntDropListOpt->InitData();
	pIntDropListOpt->ResetDefault();
	Add(pIntDropListOpt);
	return pIntDropListOpt;
}

TOption_IntDropList* TOptionsList::Opt_AddIntDropList(TString name, int& data, const char* const* names, int flags) // STUB: SHH 0x100c1c10 // Recover C-string array population and overload forwarding.
{
	TArray<TString> aDropStringArray;
	for (int i = 0; names[i]; ++i)
	{
		aDropStringArray.Add(TString(names[i]));
	}
	return Opt_AddIntDropList(name, data, aDropStringArray, flags);
}


TOption_NamedValueDropList* TOptionsList::Opt_AddNamedValueDropList(TString name, unsigned int& data, const TArray<TString>& aDropStringArray, const TArray<unsigned int>& aValueArray, int flags) // STUB: SHH 0x100c1d00 // Lock-free SAME; awaiting a match run
{
	CRASH_TRACE(); CRASH_TRACE_LABEL(*name);


	TOption_NamedValueDropList* pNewOption = new TOption_NamedValueDropList(aDropStringArray, aValueArray);
	pNewOption->m_strDescription = name;
	pNewOption->m_nFlags = flags;
	pNewOption->m_pData = &data;
	pNewOption->InitData();
	pNewOption->ResetDefault();
	Add(pNewOption);
	return pNewOption;
}

TOption_NamedValueDropList* TOptionsList::Opt_AddNamedValueDropList(TString name, unsigned int& data, const char* const* names, const unsigned int* values, int flags) // STUB: SHH 0x100c1e60 // Recover string-and-value array population and overload forwarding.
{
	TArray<TString> aDropStringArray;
	TArray<unsigned int> aValueArray;
	for (int i = 0; names[i]; ++i)
	{
		aDropStringArray.Add(TString(names[i]));
		aValueArray.Add(values[i]);
	}
	return Opt_AddNamedValueDropList(name, data, aDropStringArray, aValueArray, flags);
}



TOption_File* TOptionsList::Opt_AddFile(TString name, TString& data, TString extension, TString filter, TString path, int flags) // STUB: SHH 0x100c1f90 // Lock-free SAME; awaiting a match run
{
	CRASH_TRACE(); CRASH_TRACE_LABEL(*name);


	TOption_File* pNewOption = new TOption_File(extension, filter, path);
	pNewOption->m_strDescription = name;
	pNewOption->m_nFlags = flags;
	pNewOption->m_pData = &data;
	pNewOption->InitData();
	pNewOption->ResetDefault();
	Add(pNewOption);
	return pNewOption;
}
TOption_Folder* TOptionsList::Opt_AddFolder(TString name, TString& data, int flags) // STUB: SHH 0x100c2160 // Lock-free SAME; awaiting a match run
{
	CRASH_TRACE(); CRASH_TRACE_LABEL(*name);


	TOption_Folder* pNewOption = new TOption_Folder;
	pNewOption->m_strDescription = name;
	pNewOption->m_nFlags = flags;
	pNewOption->m_pData = &data;
	pNewOption->InitData();
	pNewOption->ResetDefault();
	Add(pNewOption);
	return pNewOption;
}
TOption_Image* TOptionsList::Opt_AddImage(TString name, TString& data, TString path, int flags) // FUNCTION: SHH 0x100c22e0
{
	CRASH_TRACE();
	CRASH_TRACE_LABEL(*name);

	TOption_Image* pImageOption = new TOption_Image(path);
	pImageOption->m_strDescription = name;
	pImageOption->m_nFlags = flags;
	pImageOption->m_pData = &data;
	pImageOption->InitData();
	pImageOption->ResetDefault();
	Add(pImageOption);
	return pImageOption;
}
TOption* TOptionsList::Opt_AddMod(TString name, TMinMax& data, float minValue, float maxValue, TString format, int nFlags) // STUB: SHH 0x100c2460 // Lock-free SAME; awaiting a match run
{
	ASSERT(!(nFlags & OPTION_FLAG_USETEMPDATA));
	CRASH_TRACE(); CRASH_TRACE_LABEL(*name);


	TOption_GroupPush* pGroup = Opt_AddGroupPush(name, nFlags | TOption::OPTION_MODULATOR);
	TMinMax* pMod = &data;
	pGroup->m_nInternalData = reinterpret_cast<unsigned int>(pMod);
	Opt_AddFloat(TString("Minimum"), data.m_fMinimum, minValue, maxValue, format, nFlags | TOption::OPTION_MODULATOR)->m_nInternalData = reinterpret_cast<unsigned int>(pMod);
	Opt_AddFloat(TString("Maximum"), data.m_fMaximum, minValue, maxValue, format, nFlags | TOption::OPTION_MODULATOR)->m_nInternalData = reinterpret_cast<unsigned int>(pMod);
	Opt_AddGroupPop(name, nFlags | TOption::OPTION_MODULATOR)->m_nInternalData = reinterpret_cast<unsigned int>(pMod);
	return pGroup;
}




TOption_FlagBit* TOptionsList::Opt_AddFlagBit(TString name, unsigned int& data, unsigned int mask, int flags) // FUNCTION: SHH 0x100c26a0
{
	CRASH_TRACE();
	CRASH_TRACE_LABEL(*name);

	TOption_FlagBit* pOption = new TOption_FlagBit(mask);
	pOption->m_strDescription = name;
	pOption->m_nFlags = flags;
	pOption->m_pData = &data;
	pOption->InitData();
	pOption->ResetDefault();
	Add(pOption);
	return pOption;
}


TOption_AspectRatio* TOptionsList::Opt_AddAspectRatioMod(TString name, TMinMax& data, int flags) // STUB: SHH 0x100c2800 // Lock-free SAME; awaiting a match run
{
	TOption_AspectRatio* pAspectRatio = new TOption_AspectRatio;
	pAspectRatio->m_strDescription = name;
	pAspectRatio->m_nFlags = flags | TOption::OPTION_MODULATOR;
	pAspectRatio->m_pData = &data;
	pAspectRatio->InitData();
	pAspectRatio->ResetDefault();
	TMinMax* pMod = &data;
	pAspectRatio->m_nInternalData = reinterpret_cast<unsigned int>(pMod);
	Add(pAspectRatio);
	return pAspectRatio;
}
TOption_SpinOffset* TOptionsList::Opt_AddSpinOffset(TString name, TVector& data, float* pMin, float* pMax, int flags) // FUNCTION: SHH 0x100c28f0
{
	TOption_SpinOffset* pOption = new TOption_SpinOffset;
	pOption->m_strDescription = name;
	pOption->m_nFlags = flags;
	pOption->m_pData = &data;
	pOption->InitData();
	pOption->ResetDefault();
	pOption->m_pMin = pMin;
	pOption->m_pMax = pMax;
	Add(pOption);
	return pOption;
}

TOption_ColorGradient* TOptionsList::Opt_AddColorGradient(TString name, TColor* pColors, int* pColorCount, bool* pEnabled, TColor* pDefaults, int flags) // FUNCTION: SHH 0x100c29e0
{
	TOption_ColorGradient* pOption = new TOption_ColorGradient;
	pOption->m_strDescription = name;
	pOption->m_nFlags = flags;
	pOption->m_pColors = pColors;
	pOption->m_pColorCount = pColorCount;
	pOption->m_pEnabled = pEnabled;
	pOption->m_pDefaults = pDefaults;
	Add(pOption);
	return pOption;
}

// FUNCTION: SHH 0x100c3970 ??_GTOptionsList@@UAEPAXI@Z

// FUNCTION: SHH 0x100c39b0 ??1TCrashDescriptionHelper@@QAE@XZ

// FUNCTION: SHH 0x100c39e0 ??1?$Pair@PAVCXMLTree@@UTString@@@Std@@QAE@XZ

// FUNCTION: SHH 0x100c5c20 ??0?$TArray@PAUTOption@@@@QAE@XZ
// FUNCTION: SHH 0x100c5ca0 ??1?$TArray@PAUTOption@@@@UAE@XZ
// FUNCTION: SHH 0x100c5d90 ?At@?$TArray@PAUTOption@@@@QAEAAPAUTOption@@H@Z
// FUNCTION: SHH 0x100c5e80 ?Add@?$TArray@PAUTOption@@@@QAEHABQAUTOption@@@Z
// FUNCTION: SHH 0x100c5fe0 ??0?$TArray@UTIDString@@@@QAE@XZ
// FUNCTION: SHH 0x100c6060 ??1?$TArray@UTIDString@@@@UAE@XZ
// FUNCTION: SHH 0x100c6240 ?OnHeapSwitch@?$TArray@UTIDString@@@@UAEXXZ
// FUNCTION: SHH 0x100c6280 ?OnHeapReset@?$TArray@UTIDString@@@@UAEXXZ
// FUNCTION: SHH 0x100c6910 ??_G?$TArray@PAUTOption@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100c6950 ??_E?$TArray@UTIDString@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100c69d0 ?Clear@?$TArray@PAUTOption@@@@QAEXXZ
// FUNCTION: SHH 0x100c6a50 ?At@?$TArray@PAUTOption@@@@QBEABQAUTOption@@H@Z
// FUNCTION: SHH 0x100c6b40 ?SetAllocLength@?$TArray@PAUTOption@@@@QAEXH@Z
// FUNCTION: SHH 0x100c6cf0 ?Expand@?$TArray@PAUTOption@@@@AAEXH@Z
// FUNCTION: SHH 0x100c6d90 ?MoveToNewBuffer@?$TArray@PAUTOption@@@@AAEXXZ
// FUNCTION: SHH 0x100c6e40 ?Reset@?$TArray@UTIDString@@@@QAEXXZ
// FUNCTION: SHH 0x100c7300 ?Erase@?$TArray@PAUTOption@@@@QAEXPAPAUTOption@@0@Z
// FUNCTION: SHH 0x100c73e0 ?Allocate@?$TArray@PAUTOption@@@@CAPAPAUTOption@@H@Z
// FUNCTION: SHH 0x100c7430 ??$Add@PBUTIDString@@@?$TArray@UTIDString@@@@QAEXPBUTIDString@@0@Z

template TArray<TOption*>::TArray();
template TArray<TOption*>::~TArray();
template TOption*& TArray<TOption*>::At(int);
template int TArray<TOption*>::Add(TOption* const&);
template TArray<TIDString>::TArray();
template TArray<TIDString>::~TArray();
template void TArray<TIDString>::OnHeapSwitch();
template void TArray<TIDString>::OnHeapReset();
template void TArray<TOption*>::Clear();
template TOption* const& TArray<TOption*>::At(int)const ;
template void TArray<TOption*>::SetAllocLength(int);
template void TArray<TOption*>::Expand(int);
template void TArray<TOption*>::MoveToNewBuffer();
template void TArray<TIDString>::Reset();
template void TArray<TOption*>::Erase(TOption**, TOption**);
template TOption** TArray<TOption*>::Allocate(int);
template void TArray<TIDString>::Add<TIDString const*>(TIDString const*, TIDString const*);
// FUNCTION: SHH 0x100c6f00 ?Add@?$TArray@UTIDString@@@@QAEXABU1@@Z
template void TArray<TIDString>::Add(TArray<TIDString> const&);
// FUNCTION: SHH 0x100c6160 ??4?$TArray@UTIDString@@@@QAEAAU0@ABU0@@Z
template TArray<TIDString>& TArray<TIDString>::operator=(TArray<TIDString> const&);

// FUNCTION: SHH 0x100c6350 ??$ClearAndDelete@UTOptionsList@@@@YAXAAUTOptionsList@@@Z
template void ClearAndDelete<TOptionsList>(TOptionsList&);
// FUNCTION: SHH 0x100c6410 ??1?$TArray@U?$Pair@PAVCXMLTree@@UTString@@@Std@@@@UAE@XZ
template TArray<Std::Pair<CXMLTree*, TString> >::~TArray();
// FUNCTION: SHH 0x100c6510 ?OnHeapSwitch@?$TArray@U?$Pair@PAVCXMLTree@@UTString@@@Std@@@@UAEXXZ
template void TArray<Std::Pair<CXMLTree*, TString> >::OnHeapSwitch();
// FUNCTION: SHH 0x100c6550 ?OnHeapReset@?$TArray@U?$Pair@PAVCXMLTree@@UTString@@@Std@@@@UAEXXZ
template void TArray<Std::Pair<CXMLTree*, TString> >::OnHeapReset();
// FUNCTION: SHH 0x100c6620 ?Add@?$TArray@U?$Pair@PAVCXMLTree@@UTString@@@Std@@@@QAEHABU?$Pair@PAVCXMLTree@@UTString@@@Std@@@Z
template int TArray<Std::Pair<CXMLTree*, TString> >::Add(Std::Pair<CXMLTree*, TString> const&);
// FUNCTION: SHH 0x100c6820 ?Pop@?$TArray@U?$Pair@PAVCXMLTree@@UTString@@@Std@@@@QAE?AU?$Pair@PAVCXMLTree@@UTString@@@Std@@XZ
template Std::Pair<CXMLTree*, TString> TArray<Std::Pair<CXMLTree*, TString> >::Pop();
// FUNCTION: SHH 0x100c6f90 ?At@?$TArray@U?$Pair@PAVCXMLTree@@UTString@@@Std@@@@QAEAAU?$Pair@PAVCXMLTree@@UTString@@@Std@@H@Z
template Std::Pair<CXMLTree*, TString>& TArray<Std::Pair<CXMLTree*, TString> >::At(int);
// FUNCTION: SHH 0x100c7080 ?Erase@?$TArray@U?$Pair@PAVCXMLTree@@UTString@@@Std@@@@QAEXPAU?$Pair@PAVCXMLTree@@UTString@@@Std@@0@Z
template void TArray<Std::Pair<CXMLTree*, TString> >::Erase(Std::Pair<CXMLTree*, TString>*, Std::Pair<CXMLTree*, TString>*);
// FUNCTION: SHH 0x100c7170 ?Expand@?$TArray@U?$Pair@PAVCXMLTree@@UTString@@@Std@@@@AAEXH@Z
template void TArray<Std::Pair<CXMLTree*, TString> >::Expand(int);
// FUNCTION: SHH 0x100c7210 ?MoveToNewBuffer@?$TArray@U?$Pair@PAVCXMLTree@@UTString@@@Std@@@@AAEXXZ
template void TArray<Std::Pair<CXMLTree*, TString> >::MoveToNewBuffer();
// FUNCTION: SHH 0x100c7290 ??$Destroy@PAU?$Pair@PAVCXMLTree@@UTString@@@Std@@@opt@@YAXPAU?$Pair@PAVCXMLTree@@UTString@@@Std@@0@Z
template void opt::Destroy<Std::Pair<CXMLTree*, TString>*>(Std::Pair<CXMLTree*, TString>*, Std::Pair<CXMLTree*, TString>*);
// FUNCTION: SHH 0x100c7470 ?SetAllocLength@?$TArray@U?$Pair@PAVCXMLTree@@UTString@@@Std@@@@QAEXH@Z
template void TArray<Std::Pair<CXMLTree*, TString> >::SetAllocLength(int);
// FUNCTION: SHH 0x100c75e0 ?Allocate@?$TArray@U?$Pair@PAVCXMLTree@@UTString@@@Std@@@@CAPAU?$Pair@PAVCXMLTree@@UTString@@@Std@@H@Z
template Std::Pair<CXMLTree*, TString>* TArray<Std::Pair<CXMLTree*, TString> >::Allocate(int);
// FUNCTION: SHH 0x100c6990 ??_G?$TArray@U?$Pair@PAVCXMLTree@@UTString@@@Std@@@@UAEPAXI@Z


// FUNCTION: SHH 0x100c3bc0 ??_GTOption_GroupPush@@UAEPAXI@Z
// FUNCTION: SHH 0x100c3d00 ??_ETOption_GroupPop@@UAEPAXI@Z
// FUNCTION: SHH 0x100c3ec0 ??_ETOption_Bool@@UAEPAXI@Z
// FUNCTION: SHH 0x100c4000 ??_GTOption_Color@@UAEPAXI@Z
// FUNCTION: SHH 0x100c4140 ??_GTOption_RGB@@UAEPAXI@Z
// FUNCTION: SHH 0x100c4280 ??_GTOption_RGBA@@UAEPAXI@Z
// FUNCTION: SHH 0x100c43c0 ??_GTOption_RGBI@@UAEPAXI@Z
// FUNCTION: SHH 0x100c4500 ??_GTOption_RGBAI@@UAEPAXI@Z
// FUNCTION: SHH 0x100c4640 ??_ETOption_String@@UAEPAXI@Z
// FUNCTION: SHH 0x100c47c0 ??_ETOption_IDString@@UAEPAXI@Z
// FUNCTION: SHH 0x100c4940 ??_GTOption_StringArray@@UAEPAXI@Z
// FUNCTION: SHH 0x100c4ac0 ??_GTOption_IDStringArray@@UAEPAXI@Z
// FUNCTION: SHH 0x100c4c40 ??_ETOption_Password@@UAEPAXI@Z
// FUNCTION: SHH 0x100c4dc0 ??_GTOption_Folder@@UAEPAXI@Z
// FUNCTION: SHH 0x100c4e40 ?Duplicate@?$TOption_Data@_N@@UAEPAUTOption@@XZ
// FUNCTION: SHH 0x100c4ee0 ?IsOptionAData@?$TOption_Data@_N@@UAE_NXZ
// FUNCTION: SHH 0x100c4ef0 ?UseTempData@?$TOption_Data@_N@@MAEXXZ
// FUNCTION: SHH 0x100c4f20 ?IsTempData@?$TOption_Data@_N@@MAE_NXZ
// FUNCTION: SHH 0x100c4f50 ?Duplicate@?$TOption_Data@UTColor@@@@UAEPAUTOption@@XZ
// FUNCTION: SHH 0x100c4ff0 ?IsOptionAData@?$TOption_Data@UTColor@@@@UAE_NXZ
// FUNCTION: SHH 0x100c5000 ?UseTempData@?$TOption_Data@UTColor@@@@MAEXXZ
// FUNCTION: SHH 0x100c5030 ?IsTempData@?$TOption_Data@UTColor@@@@MAE_NXZ
// FUNCTION: SHH 0x100c50e0 ?Duplicate@?$TOption_Data@UTRGB@@@@UAEPAUTOption@@XZ
// FUNCTION: SHH 0x100c5180 ?IsOptionAData@?$TOption_Data@UTRGB@@@@UAE_NXZ
// FUNCTION: SHH 0x100c5190 ?UseTempData@?$TOption_Data@UTRGB@@@@MAEXXZ
// FUNCTION: SHH 0x100c51d0 ?IsTempData@?$TOption_Data@UTRGB@@@@MAE_NXZ
// FUNCTION: SHH 0x100c5200 ?Duplicate@?$TOption_Data@UTRGBA@@@@UAEPAUTOption@@XZ
// FUNCTION: SHH 0x100c52a0 ?IsOptionAData@?$TOption_Data@UTRGBA@@@@UAE_NXZ
// FUNCTION: SHH 0x100c52b0 ?UseTempData@?$TOption_Data@UTRGBA@@@@MAEXXZ
// FUNCTION: SHH 0x100c5300 ?IsTempData@?$TOption_Data@UTRGBA@@@@MAE_NXZ
// FUNCTION: SHH 0x100c5330 ?Duplicate@?$TOption_Data@UTRGBAI@@@@UAEPAUTOption@@XZ
// FUNCTION: SHH 0x100c53d0 ?IsOptionAData@?$TOption_Data@UTRGBAI@@@@UAE_NXZ
// FUNCTION: SHH 0x100c53e0 ?UseTempData@?$TOption_Data@UTRGBAI@@@@MAEXXZ
// FUNCTION: SHH 0x100c5430 ?IsTempData@?$TOption_Data@UTRGBAI@@@@MAE_NXZ
// FUNCTION: SHH 0x100c5460 ?Duplicate@?$TOption_Data@UTString@@@@UAEPAUTOption@@XZ
// FUNCTION: SHH 0x100c5500 ?IsOptionAData@?$TOption_Data@UTString@@@@UAE_NXZ
// FUNCTION: SHH 0x100c5510 ?UseTempData@?$TOption_Data@UTString@@@@MAEXXZ
// FUNCTION: SHH 0x100c5550 ?IsTempData@?$TOption_Data@UTString@@@@MAE_NXZ
// FUNCTION: SHH 0x100c5580 ?Duplicate@?$TOption_Data@UTIDString@@@@UAEPAUTOption@@XZ
// FUNCTION: SHH 0x100c5620 ?IsOptionAData@?$TOption_Data@UTIDString@@@@UAE_NXZ
// FUNCTION: SHH 0x100c5630 ?UseTempData@?$TOption_Data@UTIDString@@@@MAEXXZ
// FUNCTION: SHH 0x100c5670 ?IsTempData@?$TOption_Data@UTIDString@@@@MAE_NXZ
// FUNCTION: SHH 0x100c56a0 ?Duplicate@?$TOption_Data@U?$TArray@UTString@@@@@@UAEPAUTOption@@XZ
// FUNCTION: SHH 0x100c5740 ?IsOptionAData@?$TOption_Data@U?$TArray@UTString@@@@@@UAE_NXZ
// FUNCTION: SHH 0x100c5750 ?UseTempData@?$TOption_Data@U?$TArray@UTString@@@@@@MAEXXZ
// FUNCTION: SHH 0x100c5790 ?IsTempData@?$TOption_Data@U?$TArray@UTString@@@@@@MAE_NXZ
// FUNCTION: SHH 0x100c57c0 ?Duplicate@?$TOption_Data@U?$TArray@UTIDString@@@@@@UAEPAUTOption@@XZ
// FUNCTION: SHH 0x100c5860 ?IsOptionAData@?$TOption_Data@U?$TArray@UTIDString@@@@@@UAE_NXZ
// FUNCTION: SHH 0x100c5870 ?UseTempData@?$TOption_Data@U?$TArray@UTIDString@@@@@@MAEXXZ
// FUNCTION: SHH 0x100c58b0 ?IsTempData@?$TOption_Data@U?$TArray@UTIDString@@@@@@MAE_NXZ
// FUNCTION: SHH 0x100c58e0 ??_G?$TOption_Data@_N@@UAEPAXI@Z
// FUNCTION: SHH 0x100c5920 ??_G?$TOption_Data@UTColor@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100c5960 ??_E?$TOption_Data@UTRGB@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100c59a0 ??_G?$TOption_Data@UTRGBA@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100c59e0 ??_E?$TOption_Data@UTRGBAI@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100c5a20 ??_G?$TOption_Data@UTString@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100c5aa0 ??_E?$TOption_Data@UTIDString@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100c5b20 ??_G?$TOption_Data@U?$TArray@UTString@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100c5ba0 ??_G?$TOption_Data@U?$TArray@UTIDString@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100c5060 ??0?$TOption_Data@UTRGB@@@@QAE@XZ
template TOption_Data<TRGB>::TOption_Data();

// The array operations instantiate these element operations.
// FUNCTION: SHH 0x100c7630 ??$UninitializedCopy@PAU?$Pair@PAVCXMLTree@@UTString@@@Std@@PAU12@@opt@@YAXPAU?$Pair@PAVCXMLTree@@UTString@@@Std@@00@Z
// FUNCTION: SHH 0x100c7710 ??$MoveOpt@PAU?$Pair@PAVCXMLTree@@UTString@@@Std@@PAU12@@detail@opt@@YAXPAU?$Pair@PAVCXMLTree@@UTString@@@Std@@00U?$IsPODTag@$0A@@01@@Z
