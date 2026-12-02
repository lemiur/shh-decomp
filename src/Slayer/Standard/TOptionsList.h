#ifndef TOPTIONSLIST_H
#define TOPTIONSLIST_H

#include "StdDynArray.h"
#include "StdString.h"

struct TOption;
class CXMLTree;
struct TOption_GroupPush;
struct TOption_GroupPop;
struct TOption_FilterGroupPush;
struct TOption_IntFilterGroupPush;
struct TOption_Bool;
struct TOption_Integer;
struct TOption_Float;
struct TOption_Double;
struct TColor;
struct TOption_Color;
struct TRGB;
struct TOption_RGB;
struct TRGBA;
struct TOption_RGBA;
struct TOption_RGBI;
struct TRGBAI;
struct TOption_RGBAI;
struct TOption_String;
struct TIDString;
struct TOption_IDString;
struct TOption_Password;
struct TOption_DropList;
struct TOption_IntDropList;
struct TOption_NamedValueDropList;
struct TOption_StringArray;
struct TOption_IDStringArray;
struct TOption_File;
struct TOption_Folder;
struct TOption_Image;
struct TMinMax;
struct TOption_FlagBit;
struct TOption_AspectRatio;
struct TVector;
struct TOption_SpinOffset;
struct TOption_ColorGradient;
struct TOptionsList : public TArray<TOption*>
{
	TOptionsList();
	TOptionsList(const TOptionsList&);
	virtual ~TOptionsList();
	virtual void CleanUp();
	virtual void Serialize(CXMLTree*, bool);
	virtual void LoadFromString(const TString&);
	virtual void StoreToString(TString&, TOptionsList&, bool);
	virtual void LoadFromHexDump(const TString&);
	virtual void StoreToHexDump(TString&, TOptionsList&, bool);
	virtual void MergeList(TOptionsList&);
	virtual TOption* FindOption(const TString&, bool, int);
	virtual TOption_GroupPush* Opt_AddGroupPush(TString, int);
	virtual TOption_GroupPop* Opt_AddGroupPop(TString, int);
	virtual TOption_FilterGroupPush* Opt_AddFilterGroupPush(TString, TString&, TArray<TString>&, int);
	virtual TOption_IntFilterGroupPush* Opt_AddIntFilterGroupPush(TString, int&, TArray<TString>&, int);
	virtual TOption_Bool* Opt_AddBool(TString, bool&, int);
	virtual TOption_Integer* Opt_AddInteger(TString, int&, int, int, int);
	virtual TOption_Float* Opt_AddFloat(TString, float&, float, float, TString, int);
	virtual TOption_Double* Opt_AddDouble(TString, double&, double, double, TString, int);
	virtual TOption_Color* Opt_AddColor(TString, TColor&, int);
	virtual TOption_RGB* Opt_AddColor(TString, TRGB&, int);
	virtual TOption_RGBA* Opt_AddRGBA(TString, TRGBA&, int);
	virtual TOption_RGBI* Opt_AddRGBI(TString, TRGBA&, int);
	virtual TOption_RGBAI* Opt_AddRGBAI(TString, TRGBAI&, int);
	virtual TOption_String* Opt_AddString(TString, TString&, int);
	virtual TOption_IDString* Opt_AddIDString(TString, TIDString&, int);
	virtual TOption_Password* Opt_AddPassword(TString, TString&, int);
	virtual TOption_DropList* Opt_AddDropList(TString, TString&, TArray<TString>&, int);
	virtual TOption_IntDropList* Opt_AddIntDropList(TString, int&, TArray<TString>&, int);
	virtual TOption_IntDropList* Opt_AddIntDropList(TString, int&, const char* const*, int);
	virtual TOption_NamedValueDropList* Opt_AddNamedValueDropList(TString, unsigned int&, const TArray<TString>&, const TArray<unsigned int>&, int);
	virtual TOption_NamedValueDropList* Opt_AddNamedValueDropList(TString, unsigned int&, const char* const*, const unsigned int*, int);
	virtual TOption_StringArray* Opt_AddStringArray(TString, TArray<TString>&, int);
	virtual TOption_IDStringArray* Opt_AddIDStringArray(TString, TArray<TIDString>&, int);
	virtual TOption_File* Opt_AddFile(TString, TString&, TString, TString, TString, int);
	virtual TOption_Folder* Opt_AddFolder(TString, TString&, int);
	virtual TOption_Image* Opt_AddImage(TString, TString&, TString, int);
	virtual TOption* Opt_AddMod(TString, TMinMax&, float, float, TString, int);
	virtual TOption_FlagBit* Opt_AddFlagBit(TString, unsigned int&, unsigned int, int);
	virtual TOption_AspectRatio* Opt_AddAspectRatioMod(TString, TMinMax&, int);
	virtual TOption_SpinOffset* Opt_AddSpinOffset(TString, TVector&, float*, float*, int);
	virtual TOption_ColorGradient* Opt_AddColorGradient(TString, TColor*, int*, bool*, TColor*, int);
	TString m_strUserData;
	unsigned int m_nUserData;
};

namespace Std
{
template <class TFirst, class TSecond>
struct Pair
{
	Pair(const TFirst& firstValue, const TSecond& secondValue) : first(firstValue), second(secondValue) {}

	TFirst first;
	TSecond second;
};
}

#endif
