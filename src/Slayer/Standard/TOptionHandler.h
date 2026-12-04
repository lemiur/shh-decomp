#ifndef TOPTIONHANDLER_H
#define TOPTIONHANDLER_H

#include "StdString.h"
#include "StdColor.h"
#include "StdDynArray.hpp"
#include "StdIDString.hpp"
#include "StdMathVector.h"
#include "TMinMax.h"

// TOptionHandler -- the editor-side interface that a TOption calls to show and read back its value
// (ModifyBegin shows an editor, ModifyEnd reads the edited value). The PC build only calls through it, so
// the slot order comes from the vtable offsets in the TOption_*::ModifyBegin/ModifyEnd bodies.
// ShowString, GetString, ShowNumeric, GetNumeric, ShowCombo, GetComboIndex, ShowPassword and GetPassword
// are the names of the matching COptionsTreeCtrl methods in the 2006 Slayer tools (TE_Utils.map); the
// other method names are invented from the option type that calls them.
struct TOptionHandler
{
	virtual void ShowString(const TString& value) = 0;
	virtual TString GetString() = 0;
	virtual void ShowNumeric(int modifyType, float value, float minValue, float maxValue, const char* format) = 0;
	virtual float GetNumeric(int modifyType, float value, float minValue, float maxValue) = 0;
	virtual void ShowCombo(TArray<TString>& aStrings, const TString& current) = 0;
	virtual void ShowNamedValueCombo(TArray<TString>& aStrings, TArray<unsigned int>& aValues, unsigned int current) = 0;
	virtual TString GetComboString() = 0;
	virtual int GetComboIndex() = 0;
	virtual unsigned int GetComboValue() = 0;
	virtual void ShowPassword(const TString& value) = 0;
	virtual TString GetPassword() = 0;
	virtual TRGB GetRGB(const TRGB& value, int unk2) = 0;
	virtual TColor GetColor(const TColor& value, int unk2) = 0;
	virtual TRGBA GetRGBA(const TRGBA& value) = 0;
	virtual TRGBA GetRGBI(const TRGBA& value) = 0;
	virtual TRGBAI GetRGBAI(const TRGBAI& value) = 0;
	virtual void ShowIDString(const TIDString& value) = 0;
	virtual TIDString GetIDString() = 0;
	virtual TArray<TString> GetStringArray(const TArray<TString>& value) = 0;
	virtual TArray<TIDString> GetIDStringArray(const TArray<TIDString>& value) = 0;
	virtual void ShowFile(const TString& value, int flags, const TString& extension, const TString& path, const TString& filter, const TString& description, bool bImage, bool bImageChanged) = 0;
	virtual TString GetFile() = 0;
	virtual void ShowFolder(const TString& value, const TString& description) = 0;
	virtual TString GetFolder() = 0;
	virtual TMinMax GetAspectRatio(const TMinMax& value) = 0;
	virtual TVector GetSpinOffset(const TVector& value, float* pMin, float* pMax) = 0;
	virtual void ShowColorGradient(TColor* pColors, int* pColorCount, bool* pEnabled, TColor* pDefaults) = 0;
};

#endif
