#include "TPropertyTemplates.h"
#include "StdSimple.h"
#include "StdAssert.h"
#include "StdMathTrig.h"
#include <stdio.h>
#include "StdMem_Track.h"
#include <exception>
static const int MAX_SERIALIZE_STRING_LENGTH = 256;




// Accepts "true", "on" and "1", in upper or lower case; any other text means false.
void TProperty_Bool::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100eac30
{
	bool bValue = (EqualsI(*strValue, "true") || EqualsI(*strValue, "on") || EqualsI(*strValue, "1")) ? true : false;
	SetValue(aPropertyDataPtr, bValue, nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}
TString TProperty_Bool::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100ead00
{
	TString str;
	switch (GetValue(pCurrent, nArrayIndex))
	{
	case false: str = "false"; break;
	case true: str = "true"; break;
	}

	return str;
}









// Turns any nonzero byte that ended up in the field into a proper true.
void TProperty_Bool::ConstrainItemData(void* aPropertyDataPtr, bool& bData) // FUNCTION: SHH 0x100eadb0
{
	bData = bData ? true : false;
}




// Sets the smallest and largest integer that the property accepts.
void TProperty_Integer::SetConstraints(int _nMin, int _nMax) // FUNCTION: SHH 0x100eadd0
{
	nMin = _nMin;
	nMax = _nMax;
}
// Also copies the integer range of the source property.
void TProperty_Integer::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100eadf0
{
	TProperty::InitProperty(pProperty);
	const TProperty_Integer* pSource = static_cast<const TProperty_Integer*>(pProperty);
	SetConstraints(pSource->nMin, pSource->nMax);
}
// Two integer properties are only equal when they also have the same range.
bool TProperty_Integer::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x100eae30
{
	const TProperty_Integer* pSource = static_cast<const TProperty_Integer*>(pProperty);
	return TProperty::Equals(pProperty, bCompareDesc) && nMin == pSource->nMin && nMax == pSource->nMax;
}
// Parses the text as an integer and forces the result into the allowed range.
void TProperty_Integer::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100eae90
{
	SetValue(aPropertyDataPtr, strValue.ToInt(), nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}
// Returns the integer as decimal text.
TString TProperty_Integer::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100eaee0
{
	return TString("%d", GetValue(pCurrent, nArrayIndex));
}
// Describes the allowed range, and the item limit if the property is a list of integers.
TString TProperty_Integer::GetConstraintsString() const // FUNCTION: SHH 0x100eaf30
{
	return TString("min: %d, max: %d %s", nMin, nMax, TProperty::GetConstraintsString().GetBufPtr());
}
// Clamps an integer that is out of range and warns the level designer.
void TProperty_Integer::ConstrainItemData(void* aPropertyDataPtr, int& nData) // FUNCTION: SHH 0x100eafd0
{
	if (nData < nMin || nData > nMax)
	{
		int oldValue = nData;
		nData = MathRange(nMin, nData, nMax);
		Warning(WARNING_LevelDesign, TString("Unable to set property %s to %d.  Constraining to %d", pszDesc, oldValue, nData));
	}
}





// Sets the smallest and largest 16-bit integer that the property accepts.
void TProperty_ShortInteger::SetConstraints(short _nMin, short _nMax) // FUNCTION: SHH 0x100eb120
{
	nMin = _nMin;
	nMax = _nMax;
}
// Also copies the 16-bit range of the source property.
void TProperty_ShortInteger::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100eb150
{
	TProperty::InitProperty(pProperty);
	const TProperty_ShortInteger* pSource = static_cast<const TProperty_ShortInteger*>(pProperty);
	SetConstraints(pSource->nMin, pSource->nMax);
}
// Two short integer properties are only equal when they also have the same range.
bool TProperty_ShortInteger::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x100eb1a0
{
	const TProperty_ShortInteger* pSource = static_cast<const TProperty_ShortInteger*>(pProperty);
	return TProperty::Equals(pProperty, bCompareDesc) && nMin == pSource->nMin && nMax == pSource->nMax;
}
// Parses the text as an integer, cuts it to 16 bits and then forces it into the allowed range.
void TProperty_ShortInteger::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100eb210
{
	SetValue(aPropertyDataPtr, static_cast<short>(strValue.ToInt()), nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}
// Returns the 16-bit integer as decimal text.
TString TProperty_ShortInteger::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100eb270
{
	return TString("%d", GetValue(pCurrent, nArrayIndex));
}
// Describes the allowed 16-bit range, and the item limit if the property is a list.
TString TProperty_ShortInteger::GetConstraintsString() const // FUNCTION: SHH 0x100eb2c0
{
	return TString("min: %d, max: %d %s", nMin, nMax, TProperty::GetConstraintsString().GetBufPtr());
}
// Clamps a 16-bit integer that is out of range and warns the level designer.
void TProperty_ShortInteger::ConstrainItemData(void* aPropertyDataPtr, short& nData) // FUNCTION: SHH 0x100eb360
{
	if (nData < nMin || nData > nMax)
	{
		short oldValue = nData;
		nData = MathRange(nMin, nData, nMax);
		Warning(WARNING_LevelDesign, TString("Unable to set property %s to %d.  Constraining to %d", pszDesc, oldValue, nData));
	}
}





// Sets the smallest and largest number that the property accepts.
void TProperty_Float::SetConstraints(float _fMin, float _fMax) // FUNCTION: SHH 0x100eb4d0
{
	fMin = _fMin;
	fMax = _fMax;
}
// Also copies the range of the source float property.
void TProperty_Float::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100eb500
{
	TProperty::InitProperty(pProperty);
	const TProperty_Float* pSource = static_cast<const TProperty_Float*>(pProperty);
	SetConstraints(pSource->fMin, pSource->fMax);
}
// Two float properties are only equal when they also have the same range.
bool TProperty_Float::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x100eb550
{
	const TProperty_Float* pSource = static_cast<const TProperty_Float*>(pProperty);
	return TProperty::Equals(pProperty, bCompareDesc) && fMin == pSource->fMin && fMax == pSource->fMax;
}
// Parses the text as a floating point number and forces the result into the allowed range.
void TProperty_Float::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100eb5d0
{
	SetValue(aPropertyDataPtr, strValue.ToFloat(), nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}
// Returns the number as text with four decimals, or in exponent form when it is very large.
TString TProperty_Float::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100eb620
{
	return GetValueString(GetValue(pCurrent, nArrayIndex));
}
// Describes the allowed range, and the item limit if the property is a list of floats.
TString TProperty_Float::GetConstraintsString() const // FUNCTION: SHH 0x100eb680
{
	TString str;
	str.Set("min: %s, max: %s %s", *GetValueString(fMin), *GetValueString(fMax), *TProperty::GetConstraintsString());
	return str;
}

// Formats a number with four decimals. From 100 million on, positive or negative, it uses exponent form
// instead.
TString TProperty_Float::GetValueString(float fValue) const // FUNCTION: SHH 0x100eb7b0
{
	TString str;

	str.Set((fValue < 0.0 ? -fValue : fValue) >= 100000000.0 ? "%0.4e" : "%0.4f", fValue);

	return str;
}
// Clamps a number that is out of range and warns the level designer.
void TProperty_Float::ConstrainItemData(void* aPropertyDataPtr, float& fData) // FUNCTION: SHH 0x100eb890
{
	if (fData < fMin || fData > fMax)
	{
		float oldValue = fData;
		fData = MathRange(fMin, fData, fMax);
		Warning(WARNING_LevelDesign, TString("Unable to set property %s to %0.4f.  Constraining to %0.4f", pszDesc, oldValue, fData));
	}
}





// Parses a color in the form "r: 1.0, g: 0.5, b: 0.0", the same form that GetString() returns.
void TProperty_Color::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100eba40
{
	TRGB rgb;
	sscanf(*strValue, "r: %f, g: %f, b: %f", &rgb.r, &rgb.g, &rgb.b);
	SetValue(aPropertyDataPtr, rgb, nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}

// Returns the color as text with three decimals per component.
TString TProperty_Color::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100ebae0
{
	TRGB rgb = GetValue(pCurrent, nArrayIndex);
	return TString("r: %0.3f, g: %0.3f, b: %0.3f", rgb.r, rgb.g, rgb.b);
}
// Clamps the color components to the range from 0 to 1, with a warning when one was outside.
void TProperty_Color::ConstrainItemData(void* aPropertyDataPtr, TRGB& rgbData) // FUNCTION: SHH 0x100ebb60
{
	if (rgbData.r > 1.0 || rgbData.r < 0.0 || rgbData.g > 1.0 || rgbData.g < 0.0 || rgbData.b > 1.0 || rgbData.b < 0.0)
	{
		TRGB rgbOld = rgbData;
		rgbData.Clamp();
		Warning(WARNING_LevelDesign, TString(
			"Unable to set property %s to RGB(%0.3f, %0.3f, %0.3f).  Constraining to RGB(%0.3f, %0.3f, %0.3f)",
			pszDesc, rgbOld.r, rgbOld.g, rgbOld.b, rgbData.r, rgbData.g, rgbData.b));
	}
}





// Only warns: a color model can't be set from text.
void TProperty_ColorModel::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100ebd30
{
	Warning(WARNING_LevelDesign, TString("Unable to set property %s because it is a ColorModel", pszDesc));
}
// Returns the number of colors in the model, since the model itself has no text form.
TString TProperty_ColorModel::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100ebe00
{
	const TColorModel& aColorModel = GetValue(pCurrent, nArrayIndex);
	return TString("%d Colors", aColorModel.Count());
}
// Accepts every color model as it is.
void TProperty_ColorModel::ConstrainItemData(void* aPropertyDataPtr, TColorModel& aColorModel) // FUNCTION: SHH 0x100ebea0
{
}



// Starts with a maximum length of 0. The constraint text then names no limit, but Constrain() empties the
// string.
TProperty_String::TProperty_String() // FUNCTION: SHH 0x100ebeb0
	: maxLength(0)
{
}
// Sets the maximum number of characters in the string.
void TProperty_String::SetConstraints(int _maxLen) // FUNCTION: SHH 0x100ebf10
{
	maxLength = _maxLen;
}
// Also copies the maximum length of the source string property.
void TProperty_String::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100ebf30
{
	TProperty::InitProperty(pProperty);
	const TProperty_String* pSource = static_cast<const TProperty_String*>(pProperty);
	SetConstraints(pSource->maxLength);
}
// Two string properties are only equal when they also have the same maximum length.
bool TProperty_String::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x100ebf70
{
	const TProperty_String* pSource = static_cast<const TProperty_String*>(pProperty);
	return TProperty::Equals(pProperty, bCompareDesc) && maxLength == pSource->maxLength;
}
// Stores the text, then cuts it to the maximum length.
void TProperty_String::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100ebfc0
{
	SetValue(aPropertyDataPtr, strValue, nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}
// Returns the string itself.
TString TProperty_String::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100ec010
{
	return GetValue(pCurrent, nArrayIndex);
}
// Describes the maximum length, if one is set, and the item limit of a list of strings.
TString TProperty_String::GetConstraintsString() const // FUNCTION: SHH 0x100ec050
{
	return maxLength ? TString("max length: %d %s", maxLength, TProperty::GetConstraintsString().GetBufPtr()) : TProperty::GetConstraintsString();
}
// Cuts a string that is too long and warns. With the default limit of 0 this empties every string.
void TProperty_String::ConstrainItemData(void* aPropertyDataPtr, TString& strData) // FUNCTION: SHH 0x100ec1a0
{
	if (strData.Length() > maxLength)
	{
		TString strTemp(strData);

		strData.SetLength(maxLength);
		Warning(WARNING_LevelDesign, TString("Unable to set property %s to \"%s\".  Constraining to \"%s\"", pszDesc, *strTemp, *strData));
	}
}




// Starts with a maximum length of 0, just like a normal string property.
TProperty_LongString::TProperty_LongString() // FUNCTION: SHH 0x100ec2c0
	: maxLength(0)
{
}
// Sets the maximum number of characters in the long string.
void TProperty_LongString::SetConstraints(int _maxLen) // FUNCTION: SHH 0x100ec320
{
	maxLength = _maxLen;
}
// Also copies the maximum length of the source long string property.
void TProperty_LongString::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100ec340
{
	TProperty::InitProperty(pProperty);
	const TProperty_LongString* pSource = static_cast<const TProperty_LongString*>(pProperty);
	SetConstraints(pSource->maxLength);
}
// Two long string properties are only equal when they also have the same maximum length.
bool TProperty_LongString::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x100ec380
{
	const TProperty_LongString* pSource = static_cast<const TProperty_LongString*>(pProperty);
	return TProperty::Equals(pProperty, bCompareDesc) && maxLength == pSource->maxLength;
}
// Stores the long text, then cuts it to the maximum length.
void TProperty_LongString::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100ec3d0
{
	SetValue(aPropertyDataPtr, strValue, nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}
// Returns the long string unchanged.
TString TProperty_LongString::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100ec420
{
	return GetValue(pCurrent, nArrayIndex);
}
// Describes the maximum length, if one is set, and the item limit of a list of long strings.
TString TProperty_LongString::GetConstraintsString() const // FUNCTION: SHH 0x100ec460
{
	return maxLength ? TString("max length: %d %s", maxLength, TProperty::GetConstraintsString().GetBufPtr()) : TProperty::GetConstraintsString();
}
// Cuts a long string to maxLength and warns. With the default limit of 0 this empties every string.
void TProperty_LongString::ConstrainItemData(void* aPropertyDataPtr, TString& strData) // FUNCTION: SHH 0x100ec5b0
{
	if (strData.Length() > maxLength)
	{
		TString strTemp(strData);

		strData.SetLength(maxLength);
		Warning(WARNING_LevelDesign, TString("Unable to set property %s to \"%s\".  Constraining to \"%s\"", pszDesc, *strTemp, *strData));
	}
}




// Starts with a maximum length of 0. The constraint text then names no limit, but Constrain() empties the ID.
TProperty_IDString::TProperty_IDString() // FUNCTION: SHH 0x100ec6d0
	: maxLength(0)
{
}
// Sets the maximum number of characters in the ID string.
void TProperty_IDString::SetConstraints(int _maxLen) // FUNCTION: SHH 0x100ec730
{
	maxLength = _maxLen;
}
// Also copies the maximum length of the source ID string property.
void TProperty_IDString::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100ec750
{
	TProperty::InitProperty(pProperty);
	const TProperty_IDString* pSource = static_cast<const TProperty_IDString*>(pProperty);
	SetConstraints(pSource->maxLength);
}
// Two ID string properties are only equal when they also have the same maximum length.
bool TProperty_IDString::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x100ec790
{
	const TProperty_IDString* pSource = static_cast<const TProperty_IDString*>(pProperty);
	return TProperty::Equals(pProperty, bCompareDesc) && maxLength == pSource->maxLength;
}
// Converts the text to an ID string and cuts it to the maximum length.
void TProperty_IDString::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100ec7e0
{
	SetValue(aPropertyDataPtr, TIDString(strValue), nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}




// Returns the text that the ID string stands for.
TString TProperty_IDString::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100ec870
{
	return GetValue(pCurrent, nArrayIndex).ToString();
}





// Describes the maximum length, if one is set, and the item limit of a list of ID strings.
TString TProperty_IDString::GetConstraintsString() const // FUNCTION: SHH 0x100ec900
{
	return maxLength ? TString("max length: %d %s", maxLength, *TProperty::GetConstraintsString()) : TProperty::GetConstraintsString();
}
// Replaces an ID string that is too long by a shorter one. With the default limit of 0 it becomes empty.
void TProperty_IDString::ConstrainItemData(void* aPropertyDataPtr, TIDString& strData) // FUNCTION: SHH 0x100eca50
{

	TString strTemp = strData.ToString();

	if (strTemp.Length() > maxLength)
	{
		TString strPrev(strTemp);

		strTemp.SetLength(maxLength);
		strData = TIDString(strTemp);

		Warning(WARNING_LevelDesign, TString("Unable to set property %s to \"%s\".  Constraining to \"%s\"", pszDesc, *strPrev, *strTemp));
	}

}




// Starts with a maximum length of 0, just like a normal ID string property.
TProperty_LongIDString::TProperty_LongIDString() // FUNCTION: SHH 0x100ecbc0
	: maxLength(0)
{
}
// Sets the maximum number of characters in the long ID string.
void TProperty_LongIDString::SetConstraints(int _maxLen) // FUNCTION: SHH 0x100ecc20
{
	maxLength = _maxLen;
}
// Also copies the maximum length of the source long ID string property.
void TProperty_LongIDString::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100ecc40
{
	TProperty::InitProperty(pProperty);
	const TProperty_LongIDString* pSource = static_cast<const TProperty_LongIDString*>(pProperty);
	SetConstraints(pSource->maxLength);
}
// Two long ID string properties are only equal when they also have the same maximum length.
bool TProperty_LongIDString::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x100ecc80
{
	const TProperty_LongIDString* pSource = static_cast<const TProperty_LongIDString*>(pProperty);
	return TProperty::Equals(pProperty, bCompareDesc) && maxLength == pSource->maxLength;
}
// Converts the long text to an ID string and cuts it to the maximum length.
void TProperty_LongIDString::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100eccd0
{
	SetValue(aPropertyDataPtr, TIDString(strValue), nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}




// Returns the text that the long ID string stands for.
TString TProperty_LongIDString::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100ecd60
{
	return GetValue(pCurrent, nArrayIndex).ToString();
}





// Describes the maximum length, if one is set, and the item limit of a list of long ID strings.
TString TProperty_LongIDString::GetConstraintsString() const // FUNCTION: SHH 0x100ecdf0
{
	return maxLength ? TString("max length: %d %s", maxLength, *TProperty::GetConstraintsString()) : TProperty::GetConstraintsString();
}
// Cuts a long ID string to maxLength and warns. With the default limit of 0 it becomes empty.
void TProperty_LongIDString::ConstrainItemData(void* aPropertyDataPtr, TIDString& strData) // FUNCTION: SHH 0x100ecf40
{

	TString strTemp = strData.ToString();

	if (strTemp.Length() > maxLength)
	{
		TString strPrev(strTemp);

		strTemp.SetLength(maxLength);
		strData = TIDString(strTemp);

		Warning(WARNING_LevelDesign, TString("Unable to set property %s to \"%s\".  Constraining to \"%s\"", pszDesc, *strPrev, *strTemp));
	}

}




// Sets the names to choose from. Only the pointers are copied, so the names have to stay alive.
void TProperty_DropList::SetConstraints(const TArray<char const *>& aDropStringArray) // FUNCTION: SHH 0x100ed0b0
{
	dChoose = aDropStringArray;
}
// Also copies the names of the source drop list.
void TProperty_DropList::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100ed0d0
{
	TProperty::InitProperty(pProperty);
	const TProperty_DropList* pSource = static_cast<const TProperty_DropList*>(pProperty);
	SetConstraints(pSource->dChoose);
}
// Two drop lists are only equal when they offer the same names in the same order.
bool TProperty_DropList::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x100ed110
{
	bool bEqual = false;
	if (TProperty::Equals(pProperty, bCompareDesc))
	{
		const TProperty_DropList* pSource = static_cast<const TProperty_DropList*>(pProperty);
		if (dChoose.Length() == pSource->dChoose.Length())
		{
			bEqual = true;
			for (int i = 0, nCount = dChoose.Length(); i < nCount; ++i)
			{
				if (StrCmp(dChoose[i], pSource->dChoose[i]))
				{
					bEqual = false;
					break;
				}
			}
		}
	}
	return bEqual;
}



// Selects the entry with the given name; case matters. An unknown name selects the first entry, but the warning
// about it then crashes: Constrain() passes a character where its format text needs a string.
void TProperty_DropList::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100ed1d0
{
	int nIndex = -1;
	for (int i = 0, nCount = dChoose.Length(); i < nCount; ++i)
	{
		if (!StrCmp(dChoose[i], *strValue))
		{
			nIndex = i;
			break;
		}
	}
	SetValue(aPropertyDataPtr, nIndex, nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}


// Returns the name of the chosen entry, or "{ Undefined }" when the index is negative.
TString TProperty_DropList::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100ed280
{
	int nIndex = GetValue(pCurrent, nArrayIndex);
	ASSERTMSG(nIndex < dChoose.Length(), TString("A class has a drop list of property '%s' value of %d, and there are only %d entries in the list!", pszDesc, nIndex, dChoose.Length()));
	return nIndex >= 0 ? dChoose.At(nIndex) : "{ Undefined }";
}
// Reads or writes a list of choices by name. Items that reading adds start out undefined, as index -1.
void TProperty_DropList::SerializeList(TArchive& aArchive, TArray<int>& aDataArray) // FUNCTION: SHH 0x100ed3e0 // Verify the growth loop and virtual item serialization.

{


	int nCount = aDataArray.Length();

	aArchive << nCount;

	if (aArchive.IsReading())
	{
		int nOriginalCount = aDataArray.Length();

		aDataArray.SetLength(nCount, 0);

		for (int i = nOriginalCount; i < nCount; ++i)
			aDataArray[i] = -1;
	}

	for (int i = 0; i < nCount; ++i)

		SerializeItem(aArchive, aDataArray[i]);

}
void TProperty_DropList::SerializeItem(TArchive& aArchive, int& nData) // FUNCTION: SHH 0x100ed4c0
{
	if (aArchive.IsReading())
	{
		char szType[MAX_SERIALIZE_STRING_LENGTH];

		int nLength;
		aArchive << nLength;

		ASSERTMSG(nLength < MAX_SERIALIZE_STRING_LENGTH, TString("Drop list property longer than 255 bytes!"));

		aArchive.Serialize(szType, nLength);
		szType[nLength] = '\0';

		for (int i = 0, nCount = dChoose.Length(); i < nCount; ++i)
		{
			if (StrCmp(dChoose[i], szType) == 0)
			{
				nData = i;
				break;
			}
		}
	}
	else
	{
		TString strType(nData >= 0 ? dChoose[nData] : "{ Undefined }");
		aArchive << strType;
	}
}
// Clamps an index that is outside the list and warns. Bug: the warning passes a character instead of a text.
void TProperty_DropList::ConstrainItemData(void* aPropertyDataPtr, int& nData) // FUNCTION: SHH 0x100ed710
{
	if (nData < 0 || nData > dChoose.Length() - 1)
	{
		int nPrev = nData;
		nData = MathRange(0, nData, dChoose.Length() - 1);
		Warning(WARNING_LevelDesign, TString("Unable to set property %s to index %d.  Constraining to index %d : \"%s\"", pszDesc, nPrev, nData, *dChoose[nData])); // Original bug: dereferences const char*.
	}
}





// Sets the strings to choose from. Only the pointers are copied, so the strings have to stay alive.
void TProperty_StringDropList::SetConstraints(const TArray<char const *>& aDropStringArray) // FUNCTION: SHH 0x100ed880
{
	dChoose = aDropStringArray;
}
// Also copies the choices of the source string drop list.
void TProperty_StringDropList::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100ed8a0
{
	TProperty::InitProperty(pProperty);
	const TProperty_StringDropList* pSource = static_cast<const TProperty_StringDropList*>(pProperty);
	SetConstraints(pSource->dChoose);
}
// Two string drop lists are only equal when they offer the same strings in the same order.
bool TProperty_StringDropList::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x100ed8e0
{
	bool bEqual = false;
	if (TProperty::Equals(pProperty, bCompareDesc))
	{
		const TProperty_StringDropList* pSource = static_cast<const TProperty_StringDropList*>(pProperty);
		if (dChoose.Length() == pSource->dChoose.Length())
		{
			bEqual = true;
			for (int i = 0, nCount = dChoose.Length(); i < nCount; ++i)
			{
				if (StrCmp(dChoose[i], pSource->dChoose[i]))
				{
					bEqual = false;
					break;
				}
			}
		}
	}
	return bEqual;
}



// Stores the string if it is one of the choices. Any other string should become the first choice, but the
// warning that comes first passes a character where its format text needs a string, and crashes.
void TProperty_StringDropList::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100ed9a0
{
	SetValue(aPropertyDataPtr, strValue, nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}
// Returns the string in the field, which is normally one of the choices.
TString TProperty_StringDropList::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100ed9f0
{
	return GetValue(pCurrent, nArrayIndex);
}
// Should turn an unknown string into the first choice, but the warning crashes. Empties it if there are none.
void TProperty_StringDropList::ConstrainItemData(void* aPropertyDataPtr, TString& strData) // FUNCTION: SHH 0x100eda30
{
	if (!dChoose.IsEmpty())
	{
		bool bFound = false;
		for (int ii = 0, iTotal = dChoose.Length(); ii < iTotal; ++ii)
		{
			if (!StrCmp(dChoose[ii], *strData))
			{
				bFound = true;
				break;
			}
		}
		if (!bFound)
		{
			Warning(WARNING_LevelDesign, TString("Unable to set %s property to \"%s\".  Constraining to default \"%s\"", pszDesc, *strData, *dChoose[0])); // Original bug: dereferences const char*.
			strData = dChoose[0];
		}
	}
	else
	{
		Warning(WARNING_LevelDesign, TString("Unable to set property %s to \"%s\".  Constraining to default \"\"", pszDesc, *strData));
		strData.Empty();
	}
}






// Copies the ID strings to choose from.
void TProperty_DropIDList::SetConstraints(const TArray<TIDString>& aDropIDStringArray) // FUNCTION: SHH 0x100edc80
{
	dChoose = aDropIDStringArray;
}
// Also copies the ID strings of the source drop list.
void TProperty_DropIDList::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100edca0
{
	TProperty::InitProperty(pProperty);
	const TProperty_DropIDList* pSource = static_cast<const TProperty_DropIDList*>(pProperty);
	SetConstraints(pSource->dChoose);
}
// Two ID drop lists are only equal when they offer the same IDs in the same order.
bool TProperty_DropIDList::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x100edce0
{
	bool bEqual = false;
	if (TProperty::Equals(pProperty, bCompareDesc))
	{
		const TProperty_DropIDList* pSource = static_cast<const TProperty_DropIDList*>(pProperty);
		if (dChoose.Length() == pSource->dChoose.Length())
		{
			bEqual = true;
			for (int i = 0, nCount = dChoose.Length(); i < nCount; ++i)
			{
				if (dChoose[i] != pSource->dChoose[i])
				{
					bEqual = false;
					break;
				}
			}
		}
	}
	return bEqual;
}




// Selects the entry with the given ID. An unknown ID selects the first entry, with a warning.
void TProperty_DropIDList::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100edda0
{
	int nIndex = dChoose.Idx(TIDString(strValue));
	SetValue(aPropertyDataPtr, nIndex, nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}





// Returns the text of the chosen ID, or "{ Undefined }" when the index is negative.
TString TProperty_DropIDList::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100ede50
{




	int nIndex = GetValue(pCurrent, nArrayIndex);
	ASSERTMSG(nIndex < dChoose.Length(), TString("A class has a drop list of property '%s' value of %d, and there are only %d entries in the list!", pszDesc, nIndex, dChoose.Length()));
	return nIndex >= 0 ? dChoose[nIndex].ToString() : TString("{ Undefined }");

}
// Reads or writes a list of choices by their ID text. Items that reading adds start out as index -1.
void TProperty_DropIDList::SerializeList(TArchive& aArchive, TArray<int>& aDataArray) // FUNCTION: SHH 0x100ee030 // Verify the growth loop and virtual item serialization.

{


	int nCount = aDataArray.Length();

	aArchive << nCount;

	if (aArchive.IsReading())
	{
		int nOriginalCount = aDataArray.Length();

		aDataArray.SetLength(nCount, 0);

		for (int i = nOriginalCount; i < nCount; ++i)
			aDataArray[i] = -1;
	}

	for (int i = 0; i < nCount; ++i)

		SerializeItem(aArchive, aDataArray[i]);

}
void TProperty_DropIDList::SerializeItem(TArchive& aArchive, int& nData) // FUNCTION: SHH 0x100ee110
{
	if (aArchive.IsReading())
	{
		char szType[MAX_SERIALIZE_STRING_LENGTH];

		int nLength;
		aArchive << nLength;

		ASSERTMSG(nLength < MAX_SERIALIZE_STRING_LENGTH, TString("DropID list property longer than 255 bytes!"));

		aArchive.Serialize(szType, nLength);
		szType[nLength] = '\0';

		TIDString strType(szType);

		for (int i = 0, nCount = dChoose.Length(); i < nCount; ++i)
		{
			if (dChoose[i] == strType)
			{
				nData = i;
				break;
			}
		}
	}
	else
	{


		TString strType(nData >= 0 ? dChoose[nData].ToString() : TString("{ Undefined }"));
		aArchive << strType;
	}
}


// Clamps an index that is outside the list of IDs to the nearest entry and warns the level designer.
void TProperty_DropIDList::ConstrainItemData(void* aPropertyDataPtr, int& nData) // FUNCTION: SHH 0x100ee4e0
{
	if (nData < 0 || nData > dChoose.Length() - 1)
	{
		int nPrev = nData;
		nData = MathRange(0, nData, dChoose.Length() - 1);
		Warning(WARNING_LevelDesign, TString("Unable to set property %s to index %d.  Constraining to index %d : \"%s\"", pszDesc, nPrev, nData, dChoose[nData].ToCharPtr()));
	}
}







// Copies the ID strings to choose from. The field itself will hold the ID, not an index.
void TProperty_StringDropIDList::SetConstraints(const TArray<TIDString>& aDropIDStringArray) // FUNCTION: SHH 0x100ee650
{
	dChoose = aDropIDStringArray;
}
// Also copies the choices of the source ID string drop list.
void TProperty_StringDropIDList::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100ee670
{
	TProperty::InitProperty(pProperty);
	const TProperty_StringDropIDList* pSource = static_cast<const TProperty_StringDropIDList*>(pProperty);
	SetConstraints(pSource->dChoose);
}
// Two properties of this type are only equal when they offer the same IDs in the same order.
bool TProperty_StringDropIDList::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x100ee6b0
{
	bool bEqual = false;
	if (TProperty::Equals(pProperty, bCompareDesc))
	{
		const TProperty_StringDropIDList* pSource = static_cast<const TProperty_StringDropIDList*>(pProperty);
		if (dChoose.Length() == pSource->dChoose.Length())
		{
			bEqual = true;
			for (int i = 0, nCount = dChoose.Length(); i < nCount; ++i)
			{
				if (dChoose[i] != pSource->dChoose[i])
				{
					bEqual = false;
					break;
				}
			}
		}
	}
	return bEqual;
}




// Stores the ID if it is one of the choices, otherwise the first choice.
void TProperty_StringDropIDList::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100ee770
{
	SetValue(aPropertyDataPtr, TIDString(strValue), nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}




// Returns the text of the ID string in the field, which is normally one of the choices.
TString TProperty_StringDropIDList::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100ee800
{
	return GetValue(pCurrent, nArrayIndex).ToString();
}




// Replaces an ID string that is not a choice by the first choice, or by an empty one when there are no choices.
// Warns in both cases.
void TProperty_StringDropIDList::ConstrainItemData(void* aPropertyDataPtr, TIDString& strData) // FUNCTION: SHH 0x100ee890
{
	if (!dChoose.IsEmpty())
	{
		bool bFound = false;
		for (int ii = 0, iTotal = dChoose.Length(); ii < iTotal; ++ii)
		{
			if (!StrCmp(dChoose[ii].ToCharPtr(), strData.ToCharPtr()))
			{
				bFound = true;
				break;
			}
		}
		if (!bFound)
		{
			Warning(WARNING_LevelDesign, TString("Unable to set %s property to \"%s\".  Constraining to default \"%s\"", pszDesc, strData.ToCharPtr(), dChoose[0].ToCharPtr()));
			strData = dChoose[0];
		}
	}
	else
	{
		Warning(WARNING_LevelDesign, TString("Unable to set property %s to \"%s\".  Constraining to default \"\"", pszDesc, strData.ToCharPtr()));
		strData = TIDString("");
	}
}








// Remembers the array to choose from. It is not copied, so it has to stay alive and may change later.
void TProperty_DynamicDropIDStrList::SetConstraints(const TArray<TIDString>& aDropStringArray) // FUNCTION: SHH 0x100eeb00
{
	m_pDropIDStrArray = &aDropStringArray;
}
// Points at the same array of choices as the source property.
void TProperty_DynamicDropIDStrList::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100eeb20
{
	TProperty::InitProperty(pProperty);
	const TProperty_DynamicDropIDStrList* pSource = static_cast<const TProperty_DynamicDropIDStrList*>(pProperty);
	SetConstraints(*pSource->m_pDropIDStrArray);
}
// Two properties of this type are only equal when they use the very same array of choices.
bool TProperty_DynamicDropIDStrList::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x100eeb60
{
	bool bEqual = false;
	if (TProperty::Equals(pProperty, bCompareDesc))
	{
		const TProperty_DynamicDropIDStrList* pSource = static_cast<const TProperty_DynamicDropIDStrList*>(pProperty);
		if (m_pDropIDStrArray == pSource->m_pDropIDStrArray)
		{
			bEqual = true;
		}
	}
	return bEqual;
}



// Stores the ID if the array of choices holds it right now, otherwise the first choice.
void TProperty_DynamicDropIDStrList::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100eebb0
{
	SetValue(aPropertyDataPtr, TIDString(strValue), nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}




// Returns the text of the ID string in the field, even if the array of choices no longer holds it.
TString TProperty_DynamicDropIDStrList::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100eec40
{
	return GetValue(pCurrent, nArrayIndex).ToString();
}




// Checks the ID string against the current contents of the array. One that is missing becomes the first choice,
// or an empty ID when there are no choices. Warns in both cases.
void TProperty_DynamicDropIDStrList::ConstrainItemData(void* aPropertyDataPtr, TIDString& strData) // FUNCTION: SHH 0x100eecd0
{
	if (m_pDropIDStrArray && !m_pDropIDStrArray->IsEmpty())
	{
		bool bFound = false;
		for (int ii = 0, iTotal = m_pDropIDStrArray->Length(); ii < iTotal; ++ii)
		{
			if (!StrCmp(m_pDropIDStrArray->At(ii).ToCharPtr(), strData.ToCharPtr()))
			{
				bFound = true;
				break;
			}
		}
		if (!bFound)
		{
			Warning(WARNING_LevelDesign, TString("Unable to set %s property to \"%s\".  Constraining to default \"%s\"", pszDesc, strData.ToCharPtr(), m_pDropIDStrArray->At(0).ToCharPtr()));
			strData = m_pDropIDStrArray->At(0);
		}
	}
	else
	{
		Warning(WARNING_LevelDesign, TString("Unable to set property %s to \"%s\".  Constraining to default \"\"", pszDesc, strData.ToCharPtr()));
		strData = TIDString("");
	}
}








// Returns the array of choices, which is another field of the same object.
const TArray<TIDString>* TProperty_DataDropIDStrList::GetDropIDStrArray(void* const aPropertyDataPtr) // FUNCTION: SHH 0x100eef50
{
	return reinterpret_cast<const TDropIDStrArray*>(static_cast<const char*>(aPropertyDataPtr) + m_nIDStrArrayOffset);
}
// Sets the byte offset of the array of choices inside the object that owns the field.
void TProperty_DataDropIDStrList::SetConstraints(int nIDStrArrayOffset) // FUNCTION: SHH 0x100eef70
{
	m_nIDStrArrayOffset = nIDStrArrayOffset;
}
// Also copies the offset of the array of choices.
void TProperty_DataDropIDStrList::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100eef90
{
	TProperty::InitProperty(pProperty);
	const TProperty_DataDropIDStrList* pSource = static_cast<const TProperty_DataDropIDStrList*>(pProperty);
	SetConstraints(pSource->m_nIDStrArrayOffset);
}
// Two properties of this type are only equal when their arrays of choices have the same offset.
bool TProperty_DataDropIDStrList::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x100eefd0
{
	bool bEqual = false;
	if (TProperty::Equals(pProperty, bCompareDesc))
	{
		const TProperty_DataDropIDStrList* pSource = static_cast<const TProperty_DataDropIDStrList*>(pProperty);
		if (m_nIDStrArrayOffset == pSource->m_nIDStrArrayOffset)
		{
			bEqual = true;
		}
	}
	return bEqual;
}



// Stores the ID if the object's own array of choices holds it, otherwise the first choice.
void TProperty_DataDropIDStrList::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100ef020
{
	SetValue(aPropertyDataPtr, TIDString(strValue), nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}




// Returns the text of the ID string in the field without checking it against the array of choices.
TString TProperty_DataDropIDStrList::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100ef0b0
{
	return GetValue(pCurrent, nArrayIndex).ToString();
}




// Checks the ID string against the array in the same object. One that is missing becomes the first choice, or
// an empty ID when there are no choices. Warns in both cases.
void TProperty_DataDropIDStrList::ConstrainItemData(void* aPropertyDataPtr, TIDString& strData) // FUNCTION: SHH 0x100ef140
{
	const TDropIDStrArray* pDropIDStrArray = GetDropIDStrArray(aPropertyDataPtr);
	if (pDropIDStrArray && !pDropIDStrArray->IsEmpty())
	{
		bool bFound = false;
		for (int ii = 0, iTotal = pDropIDStrArray->Length(); ii < iTotal; ++ii)
		{
			if (!StrCmp(pDropIDStrArray->At(ii).ToCharPtr(), strData.ToCharPtr()))
			{
				bFound = true;
				break;
			}
		}
		if (!bFound)
		{
			Warning(WARNING_LevelDesign, TString("Unable to set %s property to \"%s\".  Constraining to default \"%s\"", pszDesc, strData.ToCharPtr(), pDropIDStrArray->At(0).ToCharPtr()));
			strData = pDropIDStrArray->At(0);
		}
	}
	else
	{
		Warning(WARNING_LevelDesign, TString("Unable to set property %s to \"%s\".  Constraining to default \"\"", pszDesc, strData.ToCharPtr()));
		strData = TIDString("");
	}
}








// Remembers the array of strings to choose from. It is not copied, so it has to stay alive and may change
// later.
void TProperty_DynamicDropList::SetConstraints(const TArray<TString>& aDropStringArray) // FUNCTION: SHH 0x100ef3c0
{
	m_pDropStringArray = &aDropStringArray;
}
// Points at the same array of strings as the source property.
void TProperty_DynamicDropList::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100ef3e0
{
	TProperty::InitProperty(pProperty);
	const TProperty_DynamicDropList* pSource = static_cast<const TProperty_DynamicDropList*>(pProperty);
	SetConstraints(*pSource->m_pDropStringArray);
}
// Two dynamic drop lists are only equal when they use the very same array of strings.
bool TProperty_DynamicDropList::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x100ef420
{
	bool bEqual = false;
	if (TProperty::Equals(pProperty, bCompareDesc))
	{
		const TProperty_DynamicDropList* pSource = static_cast<const TProperty_DynamicDropList*>(pProperty);
		if (m_pDropStringArray == pSource->m_pDropStringArray)
		{
			bEqual = true;
		}
	}
	return bEqual;
}



// Stores the string if the array of choices holds it right now, otherwise the first choice.
void TProperty_DynamicDropList::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100ef470
{
	SetValue(aPropertyDataPtr, strValue, nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}
// Returns the string in the field, even if the array of choices no longer holds it.
TString TProperty_DynamicDropList::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100ef4c0
{
	return GetValue(pCurrent, nArrayIndex);
}
// Replaces a string that the array does not hold now by its first one, or empties it if there are none.
void TProperty_DynamicDropList::ConstrainItemData(void* aPropertyDataPtr, TString& strData) // FUNCTION: SHH 0x100ef500
{
	if (m_pDropStringArray && !m_pDropStringArray->IsEmpty())
	{
		bool bFound = false;
		for (int ii = 0, iTotal = m_pDropStringArray->Length(); ii < iTotal; ++ii)
		{
			if (!StrCmp(*m_pDropStringArray->At(ii), *strData))
			{
				bFound = true;
				break;
			}
		}
		if (!bFound)
		{
			Warning(WARNING_LevelDesign, TString("Unable to set %s property to \"%s\".  Constraining to default \"%s\"", pszDesc, *strData, *m_pDropStringArray->At(0)));
			strData = m_pDropStringArray->At(0);
		}
	}
	else
	{
		Warning(WARNING_LevelDesign, TString("Unable to set property %s to \"%s\".  Constraining to default \"\"", pszDesc, *strData));
		strData.Empty();
	}
}






// Returns the array of strings to choose from, which is another field of the same object.
const TArray<TString>* TProperty_DataDropList::GetDropStringArray(void* const aPropertyDataPtr) // FUNCTION: SHH 0x100ef760
{
	return reinterpret_cast<const TDropStringArray*>(static_cast<const char*>(aPropertyDataPtr) + m_nStringArrayOffset);
}
// Sets the byte offset of the array of strings inside the object that owns the field.
void TProperty_DataDropList::SetConstraints(int nStringArrayOffset) // FUNCTION: SHH 0x100ef780
{
	m_nStringArrayOffset = nStringArrayOffset;
}
// Also copies the offset of the array of strings.
void TProperty_DataDropList::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100ef7a0
{
	TProperty::InitProperty(pProperty);
	const TProperty_DataDropList* pSource = static_cast<const TProperty_DataDropList*>(pProperty);
	SetConstraints(pSource->m_nStringArrayOffset);
}
// Two data drop lists are only equal when their arrays of strings have the same offset.
bool TProperty_DataDropList::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x100ef7e0
{
	bool bEqual = false;
	if (TProperty::Equals(pProperty, bCompareDesc))
	{
		const TProperty_DataDropList* pSource = static_cast<const TProperty_DataDropList*>(pProperty);
		if (m_nStringArrayOffset == pSource->m_nStringArrayOffset)
		{
			bEqual = true;
		}
	}
	return bEqual;
}



// Stores the string if the object's own array of choices holds it, otherwise the first choice.
void TProperty_DataDropList::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100ef830
{
	SetValue(aPropertyDataPtr, strValue, nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}
// Returns the string in the field without checking it against the array of choices.
TString TProperty_DataDropList::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100ef880
{
	return GetValue(pCurrent, nArrayIndex);
}
// Replaces a string that is not in the object's own array by its first one, or empties it if there are none.
void TProperty_DataDropList::ConstrainItemData(void* aPropertyDataPtr, TString& strData) // FUNCTION: SHH 0x100ef8c0
{
	const TDropStringArray* pDropStringArray = GetDropStringArray(aPropertyDataPtr);
	if (pDropStringArray && !pDropStringArray->IsEmpty())
	{
		bool bFound = false;
		for (int ii = 0, iTotal = pDropStringArray->Length(); ii < iTotal; ++ii)
		{
			if (!StrCmp(*pDropStringArray->At(ii), *strData))
			{
				bFound = true;
				break;
			}
		}
		if (!bFound)
		{
			Warning(WARNING_LevelDesign, TString("Unable to set %s property to \"%s\".  Constraining to default \"%s\"", pszDesc, *strData, *pDropStringArray->At(0)));
			strData = pDropStringArray->At(0);
		}
	}
	else
	{
		Warning(WARNING_LevelDesign, TString("Unable to set property %s to \"%s\".  Constraining to default \"\"", pszDesc, *strData));
		strData.Empty();
	}
}







// Creates an empty group that remembers the same source file and line.
TProperty* TProperty_Group::NewProperty() const // FUNCTION: SHH 0x100efb20
{
	return new TProperty_Group(pCreatedFile, nCreatedLine);
}
// Returns the address unchanged: the offsets of the children already count from the start of the whole object.
void* TProperty_Group::GetPropertyDataPtrForItem(void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100efbf0
{
	return aPropertyDataPtr;
}
// Reads or writes the children by name; the group has no value of its own.
void TProperty_Group::Serialize(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex) // FUNCTION: SHH 0x100efc00
{
	SerializeItem(aArchive, GetPropertyDataPtrForItem(aPropertyDataPtr, nArrayIndex),
		GetPropertyDataPtrForItem(aPropertyDataPtrDefault, nArrayIndex));
}
void TProperty_Group::Constrain(void* aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100efc60
{
	ConstrainItem(GetPropertyDataPtrForItem(aPropertyDataPtr, nArrayIndex));
}




// Returns the address of the field whose value selects the visible children.
void* TProperty_FilterGroupInterface::GetPropertyDataPtrForFilterIndex(void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100efca0
{
	return static_cast<char*>(aPropertyDataPtr) + offset;
}
// Meant to select a label by its text, but compares addresses and finds none: bool becomes true, int crashes.
void TProperty_FilterGroupInterface::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100efcc0
{
	int nIndex = m_aDropStringArray.Idx(*strValue);

	SetFilterIndex(nIndex, aPropertyDataPtr, nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}
// Returns the label that belongs to the current filter value.
TString TProperty_FilterGroupInterface::GetString(void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100efd30
{
	return TString(m_aDropStringArray[GetFilterIndex(aPropertyDataPtr, nArrayIndex)]);
}
// Returns the number of children between the current label and the next one.
int TProperty_FilterGroupInterface::GetValidChildCount(void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100efd90
{
	int nFilterIndex = GetFilterIndex(aPropertyDataPtr, nArrayIndex);
	int nFirst = m_aFilterIndexArray[nFilterIndex];
	int nLast = m_aFilterIndexArray[nFilterIndex + 1];

	return nLast - nFirst;
}
// Returns true for children under the current label. Also resets a filter value beyond the last label.
bool TProperty_FilterGroupInterface::IsChildValid(int nIndex, void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100efdf0
{
	int nFilterIndex = GetFilterIndex(aPropertyDataPtr, nArrayIndex);

	if (nFilterIndex >= m_aFilterIndexArray.Length() - 2)
	{
		nFilterIndex = m_aFilterIndexArray.Length() - 2;
		SetFilterIndex(nFilterIndex, aPropertyDataPtr, nArrayIndex);
	}

	int nFirst = m_aFilterIndexArray[nFilterIndex];
	int nLast = m_aFilterIndexArray[nFilterIndex + 1];

	return nIndex >= nFirst && nIndex < nLast;
}

// Equal when filter value and children match. Always false if the value's children don't start at index 0.
bool TProperty_FilterGroupInterface::IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void* aPropertyDataPtrDefault, short nArrayIndex) // FUNCTION: SHH 0x100efeb0
{
	bool bIsEqual = false;

	TProperty_FilterGroupInterface* pFilterGroup = rtti_cast<TProperty_FilterGroupInterface>(pProperty2);
	if (pFilterGroup)
	{
		if (GetFilterIndex(aPropertyDataPtr, nArrayIndex) == pFilterGroup->GetFilterIndex(aPropertyDataPtr2, nArrayIndex))
		{
			if (TProperty_GroupInterface::IsEqualItem(aPropertyDataPtr, pProperty2, aPropertyDataPtr2, aPropertyDataPtrDefault, nArrayIndex))
				bIsEqual = true;
		}
	}

	return bIsEqual;
}
// Clamps the filter value, then constrains the children it selects. The warning about a negative one crashes.
void TProperty_FilterGroupInterface::Constrain(void* aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100eff40
{
	int nData = GetFilterIndex(aPropertyDataPtr, nArrayIndex);
	if (nData < 0 || nData > m_aDropStringArray.Length() - 1)
	{
		int nPrev = nData;
		nData = MathRange(0, nData, m_aDropStringArray.Length() - 1);
		SetFilterIndex(nData, aPropertyDataPtr, nArrayIndex);
		Warning(WARNING_LevelDesign, TString("Unable to set property %s to index %d.  Constraining to %d : \"%s\"", pszDesc, nPrev, nData, *m_aDropStringArray[nData])); // Original bug: dereferences const char*.
	}
	TProperty_Group::Constrain(aPropertyDataPtr, nArrayIndex);
}







// Creates an empty integer filter group that remembers the same source file and line.
TProperty* TProperty_FilterGroup::NewProperty() const // FUNCTION: SHH 0x100f00f0
{
	return new TProperty_FilterGroup(pCreatedFile, nCreatedLine);
}
// Returns a reference to the integer that selects the children.
int& TProperty_FilterGroup::GetFilterData(void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100f0190
{
	ASSERT(aPropertyDataPtr);
	return *static_cast<int*>(GetPropertyDataPtrForFilterIndex(aPropertyDataPtr, nArrayIndex));
}
// Returns the current filter value, or 0 when there is no object to read it from.
int TProperty_FilterGroup::GetFilterIndex(void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100f01f0
{
	bool bUninit = true;

	if (aPropertyDataPtr)
	{
		if (!maxItem || (nArrayIndex >= 0 && nArrayIndex < GetListLength(aPropertyDataPtr)))
			bUninit = false;
	}

	return bUninit ? 0 : GetFilterData(aPropertyDataPtr, nArrayIndex);
}


// Stores the filter value in the object. The method is const because only the object changes, not the property.
void TProperty_FilterGroup::SetFilterIndex(int nFilterIndex, void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100f0270
{
	GetFilterData(aPropertyDataPtr, nArrayIndex) = nFilterIndex;
}
// Reads or writes the integer filter value first, since it decides which children follow.
void TProperty_FilterGroup::SerializeItem(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault) // FUNCTION: SHH 0x100f02a0
{
	if (aPropertyDataPtr)
	{
		aArchive << GetFilterData(aPropertyDataPtr, -1);
	}
	TProperty_GroupInterface::SerializeItem(aArchive, aPropertyDataPtr, aPropertyDataPtrDefault);
}





// Creates an empty true/false filter group that remembers the same source file and line.
TProperty* TProperty_FilterGroupBool::NewProperty() const // FUNCTION: SHH 0x100f02f0
{
	return new TProperty_FilterGroupBool(pCreatedFile, nCreatedLine);
}
// Returns a reference to the bool that selects the children.
bool& TProperty_FilterGroupBool::GetFilterData(void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100f0390
{
	ASSERT(aPropertyDataPtr);
	return *static_cast<bool*>(GetPropertyDataPtrForFilterIndex(aPropertyDataPtr, nArrayIndex));
}
// Returns 1 when the bool is set, and 0 when it is clear or there is no object to read it from.
int TProperty_FilterGroupBool::GetFilterIndex(void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100f03f0
{
	bool bUninit = true;

	if (aPropertyDataPtr)
	{
		if (!maxItem || (nArrayIndex >= 0 && nArrayIndex < GetListLength(aPropertyDataPtr)))
			bUninit = false;
	}



	return bUninit ? 0 : (GetFilterData(aPropertyDataPtr, nArrayIndex) ? 1 : 0);
}
// Stores the filter value as a bool: 0 clears it and any other index sets it.
void TProperty_FilterGroupBool::SetFilterIndex(int nFilterIndex, void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100f0480
{
	GetFilterData(aPropertyDataPtr, nArrayIndex) = nFilterIndex;
}
// Reads or writes the bool first, since it decides which children follow.
void TProperty_FilterGroupBool::SerializeItem(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault) // FUNCTION: SHH 0x100f04c0
{
	if (aPropertyDataPtr)
	{
		aArchive << GetFilterData(aPropertyDataPtr, -1);
	}
	TProperty_GroupInterface::SerializeItem(aArchive, aPropertyDataPtr, aPropertyDataPtrDefault);
}





// Creates an empty group; unlike TProperty_Group it does not pass on the source file and line.
TProperty* TProperty_IGroup::NewProperty() const // FUNCTION: SHH 0x100f0510
{
	return new TProperty_IGroup;
}
// Returns the address unchanged, because the struct is stored inside the object that owns the group.
void* TProperty_IGroup::GetPropertyDataPtrForItem(void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100f0590
{
	return aPropertyDataPtr;
}
// Reads or writes the struct's properties by name.
void TProperty_IGroup::Serialize(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex) // FUNCTION: SHH 0x100f05a0
{
	SerializeItem(aArchive, GetPropertyDataPtrForItem(aPropertyDataPtr, nArrayIndex),
		GetPropertyDataPtrForItem(aPropertyDataPtrDefault, nArrayIndex));
}
void TProperty_IGroup::Constrain(void* aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100f0600
{
	ConstrainItem(GetPropertyDataPtrForItem(aPropertyDataPtr, nArrayIndex));
}




// Creates an empty group for a struct that is reached through a pointer.
TProperty* TProperty_IGroupPtr::NewProperty() const // FUNCTION: SHH 0x100f0640
{
	return new TProperty_IGroupPtr;
}
// Follows the pointer in the field: the children describe the struct that it points to.
void* TProperty_IGroupPtr::GetPropertyDataPtrForItem(void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100f06c0
{
	ASSERT(aPropertyDataPtr);
	void* pData = *static_cast<void**>(GetPropertyDataPtr(aPropertyDataPtr));
	return pData;
}
// Reads or writes the properties of the struct that the field points to.
void TProperty_IGroupPtr::Serialize(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex) // FUNCTION: SHH 0x100f0720
{
	SerializeItem(aArchive, GetPropertyDataPtrForItem(aPropertyDataPtr, nArrayIndex),
		GetPropertyDataPtrForItem(aPropertyDataPtrDefault, nArrayIndex));
}
void TProperty_IGroupPtr::Constrain(void* aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100f0780
{
	ConstrainItem(GetPropertyDataPtrForItem(aPropertyDataPtr, nArrayIndex));
}




// Sets the bits that this property switches on and off together.
void TProperty_FlagBit::SetConstraints(unsigned int _nMask) // FUNCTION: SHH 0x100f07c0
{
	nMask = _nMask;
}
// Also copies the bit mask of the source property.
void TProperty_FlagBit::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100f07e0
{
	TProperty::InitProperty(pProperty);
	const TProperty_FlagBit* pSource = static_cast<const TProperty_FlagBit*>(pProperty);
	SetConstraints(pSource->nMask);
}
// Creates a flag bit without a mask; InitProperty() supplies it.
TProperty* TProperty_FlagBit::NewProperty() const // FUNCTION: SHH 0x100f0820
{
	return new TProperty_FlagBit;
}
// Two flag bits are only equal when they also have the same mask.
bool TProperty_FlagBit::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x100f08a0
{
	const TProperty_FlagBit* pSource = static_cast<const TProperty_FlagBit*>(pProperty);
	return TProperty::Equals(pProperty, bCompareDesc) && nMask == pSource->nMask;
}
// Asserts and returns 0: a flag bit is not a list.
// FUNCTION: SHH 0x100f08f0
int TProperty_FlagBit::GetListLength(void* const aPropertyDataPtr) const {
	ASSERTMSG(false, TString("TProperty_FlagBit - not a list!"));
	return 0;
}
// Returns the masked bits of the field, not shifted, or 0 when there is no object.
// FUNCTION: SHH 0x100f09d0
unsigned int TProperty_FlagBit::GetValue(void* const aPropertyDataPtr, short nArrayIndex) const {
	ASSERTMSG(!maxItem, TString("TProperty_FlagBit - not a list!"));
	return aPropertyDataPtr ? (GetData(aPropertyDataPtr) & nMask) : 0;
}
// Sets or clears the masked bits and leaves the other bits of the field alone.
// FUNCTION: SHH 0x100f0ae0
void TProperty_FlagBit::SetValue(void* aPropertyDataPtr, bool fOn, short nArrayIndex) const {
	ASSERTMSG(!maxItem, TString("TProperty_FlagBit - not a list!"));
	GetData(aPropertyDataPtr) = fOn ? GetData(aPropertyDataPtr) | nMask : GetData(aPropertyDataPtr) & ~nMask;
}
// Switches the flag on for "true", "on" or "1", in upper or lower case, and off for any other text.
// FUNCTION: SHH 0x100f0c20
void TProperty_FlagBit::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) {
	SetValue(aPropertyDataPtr, EqualsI(strValue.GetBufPtr(), "true") || EqualsI(strValue.GetBufPtr(), "on") || EqualsI(strValue.GetBufPtr(), "1"), nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}
// Returns "On" when all bits of the mask are set, otherwise "Off".
TString TProperty_FlagBit::GetString(void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100f0cf0
{
	return TString((GetValue(aPropertyDataPtr, nArrayIndex) & nMask) == nMask ? "On" : "Off");
}
// Returns a reference to the whole integer, including the bits of other flags.
unsigned int& TProperty_FlagBit::GetData(void* const aPropertyDataPtr) const // FUNCTION: SHH 0x100f0d60
{
	ASSERT(aPropertyDataPtr);
	return *static_cast<unsigned int*>(GetPropertyDataPtr(aPropertyDataPtr));
}
// Compares only the masked bits, so differences in other flags don't matter.
bool TProperty_FlagBit::IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void* aPropertyDataPtrDefault, short nArrayIndex) // FUNCTION: SHH 0x100f0db0 // The RTTI-cast receiver and comparison result still reserve a smaller frame.
{
	return GetValue(aPropertyDataPtr, nArrayIndex) == rtti_cast<TProperty_FlagBit>(pProperty2)->GetValue(aPropertyDataPtr2, nArrayIndex);

}
void TProperty_FlagBit::Serialize(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex) // FUNCTION: SHH 0x100f0e10
{
	unsigned int nValue = GetValue(aPropertyDataPtr, nArrayIndex);
	aArchive << nValue;
	SetValue(aPropertyDataPtr, (nValue & nMask) != 0, nArrayIndex);
}

// Makes the bits of the mask agree: if one of them is set, all of them get set.
void TProperty_FlagBit::Constrain(void* aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100f0e80
{
	unsigned int nValue = GetValue(aPropertyDataPtr, nArrayIndex);
	SetValue(aPropertyDataPtr, (nValue & nMask) != 0, nArrayIndex);
}




// Adds a copy of each flag bit in the array to the set.
void TProperty_Flags::SetConstraints(const TArray<TProperty_FlagBit *>& aPropertyFlagBitArray) // FUNCTION: SHH 0x100f0ee0
{
	for (int i = 0, nCount = aPropertyFlagBitArray.Length(); i < nCount; ++i)
	{
		TProperty_FlagBit* pFlag = static_cast<TProperty_FlagBit*>(aPropertyFlagBitArray[i]->DuplicateProperty());
		dBitList.Add(pFlag);
	}
}
void TProperty_Flags::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100f0f50
{
	TProperty::InitProperty(pProperty);
	const TProperty_Flags* pSource = static_cast<const TProperty_Flags*>(pProperty);
	SetConstraints(pSource->dBitList);
	m_bDestroyChildren = pSource->m_bDestroyChildren;
}
// Only warns: the flags can't be set together from text, only one at a time.
void TProperty_Flags::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100f0fa0
{
	Warning(WARNING_LevelDesign, TString("Unable to set property %s because it is a Flags group", pszDesc));
}
// Returns the names of the flags that are set, in braces and with " + " between them.
TString TProperty_Flags::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100f1070
{
	TString strValue("{");
	unsigned int nBits = GetValue(pCurrent, nArrayIndex);


	bool bFirst = true;
	for (int i = 0; i < dBitList.Length(); ++i)
	{
		if ((nBits & dBitList[i]->nMask) == dBitList[i]->nMask)
		{
			if (bFirst)
			{
				bFirst = false;
			}
			else
			{
				strValue += " + ";
			}

			strValue += dBitList[i]->pszDesc;
		}
	}

	strValue += "}";

	return strValue;
}
void TProperty_Flags::ConstrainItemData(void* aPropertyDataPtr, unsigned int& nData) // FUNCTION: SHH 0x100f1210
{
}



// Adds copies of all choices of another controller: name, group of properties and callbacks. A choice without
// properties keeps its null group.
void TProperty_Controller::SetConstraints(const TArray<char const *>& aGroupDescArray, const TArray<TProperty_Group *>& aPropertyGroupArray, const TArray<TControllerHandler>& aControllerHandlerArray) // FUNCTION: SHH 0x100f1220
{
	for (int i = 0, nCount = aPropertyGroupArray.Length(); i < nCount; ++i)
	{
		AddChildGroup(aGroupDescArray[i], aPropertyGroupArray[i]
			? static_cast<TProperty_Group*>(aPropertyGroupArray[i]->DuplicateProperty()) : 0, aControllerHandlerArray[i]);
	}
}
void TProperty_Controller::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100f12e0
{
	TProperty::InitProperty(pProperty);
	const TProperty_Controller* pSource = static_cast<const TProperty_Controller*>(pProperty);
	SetConstraints(pSource->dDesc, pSource->dChild, pSource->dControllerHandlers);
	m_bDestroyChildren = pSource->m_bDestroyChildren;
}
// Always returns false, so that a controller is never shared with an equal one.
bool TProperty_Controller::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x100f1340
{
	return false;
}








// Returns the property groups of all choices, with a null entry for a choice without properties.
TArray<TProperty *>* TProperty_Controller::GetChildren() // FUNCTION: SHH 0x100f1350
{
	// The engine exposes the group-pointer array through its property interface.
	return reinterpret_cast<TArray<TProperty*>*>(&dChild);
}
void TProperty_Controller::AddChildGroup(const char* pszDesc, TProperty_Group* pChild, const TControllerHandler& aControllerHandler) // FUNCTION: SHH 0x100f1370
{
	dDesc.Add(pszDesc);
	dChild.Add(pChild);
	dControllerHandlers.Add(aControllerHandler);
}
// Returns the controller data inside the object. The object must exist; GetSafeControllerPtr() checks that.
TControllerInterface<int,void>& TProperty_Controller::GetController(void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100f13b0
{
	return GetData(aPropertyDataPtr, nArrayIndex);
}
// Returns the controller data, or null when there is no object or no choice has been made.
TControllerInterface<int,void>* TProperty_Controller::GetSafeControllerPtr(void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100f13e0
{
	return GetValue(aPropertyDataPtr, nArrayIndex) == -1 ? 0 : &GetController(aPropertyDataPtr, nArrayIndex);
}
// Returns the data object of the current choice, whose fields the choice's group describes. May be null.
void* TProperty_Controller::GetPropertyDataPtrForChildGroup(void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100f1440
{
	TControllerInterface<int, void>* pController = GetSafeControllerPtr(aPropertyDataPtr, nArrayIndex);
	return pController ? pController->GetData() : 0;
}

// Returns the index of the current choice, or -1 when none has been made or there is no object.
int TProperty_Controller::GetValue(void* const aPropertyDataPtr, short nArrayIndex) const // FUNCTION: SHH 0x100f1490
{
	bool bUninitialized = true;
	if (aPropertyDataPtr && (!maxItem || (nArrayIndex >= 0 && nArrayIndex < GetListLength(aPropertyDataPtr))))
	{
		bUninitialized = false;
	}
	return bUninitialized ? -1 : GetController(aPropertyDataPtr, nArrayIndex).m_nTrait;
}




// Changes the choice: deletes the old data object and creates one for the new choice. An index out of range
// gives choice 0, with a warning.
void TProperty_Controller::SetValue(void* aPropertyDataPtr, const int& nValue, short nArrayIndex) // FUNCTION: SHH 0x100f1510
{
	ASSERT(dControllerHandlers.Length());
	TControllerInterface<int, void>& aController = GetController(aPropertyDataPtr, nArrayIndex);

	if (aController.m_pData)
	{
		dControllerHandlers[aController.m_nTrait].aDestructor(aController.m_pData);
		aController.m_pData = 0;
	}

	aController.m_nTrait = nValue;

	if (aController.m_nTrait < 0 || aController.m_nTrait >= dControllerHandlers.Length())
	{
		Warning(WARNING_LevelDesign, TString("Unable to set %s property to index %d.  Constraining to default index 0", pszDesc, aController.m_nTrait));
		aController.m_nTrait = 0;
	}

	if (dControllerHandlers[aController.m_nTrait].aConstructor)
	{
		aController.m_pData = dControllerHandlers[aController.m_nTrait].aConstructor();
	}
}
// Selects the choice with the given name. An unknown name gives choice 0, with a warning.
void TProperty_Controller::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100f1700
{
	CRASH_TRACE(); CRASH_TRACE_LABEL(*strValue);

	int nValue = -1;

	for (int ii = 0, iTotal = dDesc.Length(); ii < iTotal; ++ii)
	{
		if (!StrCmp(dDesc[ii], *strValue))
		{
			nValue = ii;
			break;
		}
	}

	SetValue(aPropertyDataPtr, nValue, nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}
// Returns the name of the current choice, or "{ Undefined }" when none has been made.
TString TProperty_Controller::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100f1850
{
	int nIndex = GetValue(pCurrent, nArrayIndex);
	return TString(nIndex != -1 ? dDesc[nIndex] : "{ Undefined }");
}
// Equal when both made the same choice and the properties of the two data objects are equal.
bool TProperty_Controller::IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void* aPropertyDataPtrDefault, short nArrayIndex) // FUNCTION: SHH 0x100f18c0
{
	bool bReturn = false;
	TProperty_Controller* pPropertyController2 = rtti_cast<TProperty_Controller>(pProperty2);
	TControllerInterface<int, void>* pController = GetSafeControllerPtr(aPropertyDataPtr, nArrayIndex);
	TControllerInterface<int, void>* pController2 = pPropertyController2->GetSafeControllerPtr(aPropertyDataPtr2, nArrayIndex);
	if (pController == pController2)
	{
		bReturn = true;
	}
	else if (pController && pController2 && pController->m_nTrait == pController2->m_nTrait)
	{
		TProperty_Group* pPropertyGroup = dChild[pController->m_nTrait];
		TProperty_Group* pPropertyGroup2 = pPropertyController2->dChild[pController2->m_nTrait];
		if (!pPropertyGroup && !pPropertyGroup2)
		{
			bReturn = true;
		}
		else if (pPropertyGroup && pPropertyGroup2 && pPropertyGroup->dChild.Length() == pPropertyGroup2->dChild.Length())
		{
			void* aGroupPropertyDataPtr = GetPropertyDataPtrForChildGroup(aPropertyDataPtr, nArrayIndex);
			void* aGroupPropertyDataPtr2 = pPropertyController2->GetPropertyDataPtrForChildGroup(aPropertyDataPtr2, nArrayIndex);
			void* aGroupPropertyDataPtrDefault = GetPropertyDataPtrForChildGroup(aPropertyDataPtrDefault, nArrayIndex);
			if (pPropertyGroup->IsEqual(aGroupPropertyDataPtr, pPropertyGroup2, aGroupPropertyDataPtr2, aGroupPropertyDataPtrDefault, -1))
			{
				bReturn = true;
			}
		}
	}
	return bReturn;
}
// Reads or writes all items. Reading first resets old items to choice 0 and leaks any data object made for it.
void TProperty_Controller::SerializeList(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault) // FUNCTION: SHH 0x100f1a50
{
	int nLength = GetListLength(aPropertyDataPtr);
	aArchive << nLength;
	if (aArchive.IsReading())
	{
		for (int ii = GetListLength(aPropertyDataPtr) - 1; ii >= 0; --ii)
		{
			SetValue(aPropertyDataPtr, -1, (short)ii);
		}
		GetList(aPropertyDataPtr).Clear();
		GetList(aPropertyDataPtr).SetLength(nLength, TControllerInterface<int, void>());
	}
	for (int ii = 0; ii < nLength; ++ii)
	{
		SerializeItem(aArchive, aPropertyDataPtr, aPropertyDataPtrDefault, (short)ii);
	}
}
// Passes the update on to the chosen group of each item. An item without a choice asserts, as index -1.
void TProperty_Controller::UpdateRefLinks(void* const aPropertyDataPtr, THash<unsigned char *>& aHash, int nRefType) // FUNCTION: SHH 0x100f1bb0
{
	for (int ii = 0, nTotal = maxItem ? GetListLength(aPropertyDataPtr) : 1; ii < nTotal; ++ii)
	{
		TControllerInterface<int, void>& aController = GetController(aPropertyDataPtr, (short)ii);
		TProperty_Group* pPropertyGroup = dChild[aController.GetTrait()];
		if (pPropertyGroup && pPropertyGroup->dChild.Length())
		{
			pPropertyGroup->UpdateRefLinks(aController.GetData(), aHash, nRefType);
		}
	}
}
// Returns true when the data object of one of the items refers to nRef.
bool TProperty_Controller::IsRef(void* const aPropertyDataPtr, unsigned char* nRef, int nRefType) // FUNCTION: SHH 0x100f1c80
{
	bool bReturn = false;
	for (int ii = 0, nTotal = maxItem ? GetListLength(aPropertyDataPtr) : 1; ii < nTotal; ++ii)
	{
		TControllerInterface<int, void>& aController = GetController(aPropertyDataPtr, (short)ii);
		TProperty_Group* pPropertyGroup = dChild[aController.GetTrait()];
		if (pPropertyGroup && pPropertyGroup->dChild.Length())
		{
			if (pPropertyGroup->IsRef(aController.GetData(), nRef, nRefType))
			{
				bReturn = true;
				break;
			}
		}
	}
	return bReturn;
}
// Replaces references to nRefOld by nRefNew in the data object of each item.
void TProperty_Controller::UpdateRef(void* const aPropertyDataPtr, unsigned char* nRefOld, unsigned char* nRefNew, int nRefType) // FUNCTION: SHH 0x100f1d70
{
	for (int ii = 0, nTotal = maxItem ? GetListLength(aPropertyDataPtr) : 1; ii < nTotal; ++ii)
	{
		TControllerInterface<int, void>& aController = GetController(aPropertyDataPtr, (short)ii);
		TProperty_Group* pPropertyGroup = dChild[aController.GetTrait()];
		if (pPropertyGroup && pPropertyGroup->dChild.Length())
		{
			pPropertyGroup->UpdateRef(aController.GetData(), nRefOld, nRefNew, nRefType);
		}
	}
}
// Adds the references held by the data object of each item to the array.
void TProperty_Controller::AccumulateRef(void* const aPropertyDataPtr, TArray<unsigned char *>& aRefArray, int nRefType) // FUNCTION: SHH 0x100f1e40
{
	for (int ii = 0, nTotal = maxItem ? GetListLength(aPropertyDataPtr) : 1; ii < nTotal; ++ii)
	{
		TControllerInterface<int, void>& aController = GetController(aPropertyDataPtr, (short)ii);
		TProperty_Group* pPropertyGroup = dChild[aController.GetTrait()];
		if (pPropertyGroup && pPropertyGroup->dChild.Length())
		{
			pPropertyGroup->AccumulateRef(aController.GetData(), aRefArray, nRefType);
		}
	}
}












// Reads or writes the name of the choice and then the properties of its data object. Reading deletes the old
// object and creates a new one, but only for a choice that has properties. An unknown name gives choice 0 with
// default values; its saved properties are skipped.
void TProperty_Controller::SerializeItem(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex) // FUNCTION: SHH 0x100f1f10
{
	CRASH_TRACE(); CRASH_TRACE_LABEL(pszDesc);

	TControllerInterface<int, void>& aController = GetController(aPropertyDataPtr, nArrayIndex);

	bool bContinue = true;

	if (aArchive.IsReading())
	{
		TString strType;

		aArchive << strType;

		CRASH_TRACE(); CRASH_TRACE_LABEL(*strType);

		if (aController.m_pData)
		{
			ASSERTMSG(aController.m_nTrait != -1, TString("Property controller trait equal to -1, but data is not null.  strType = %s, m_pData = %p", *strType, aController.m_pData));
			dControllerHandlers[aController.m_nTrait].aDestructor(aController.m_pData);
			aController.m_pData = 0;
		}

		aController.m_nTrait = -1;

		for (int ii = 0, iTotal = dDesc.Length(); ii < iTotal; ++ii)
		{
			if (!StrCmp(dDesc[ii], *strType))
			{
				aController.m_nTrait = ii;
				break;
			}
		}

		if (aController.m_nTrait < 0)
		{
			if (dDesc.IsEmpty())
			{
				Warning(WARNING_LevelDesign, TString("Unable to set %s property to \"%s\".  Constraining to default \"\"", pszDesc, *strType));
			}
			else
			{
				Warning(WARNING_LevelDesign, TString("Unable to set %s property to \"%s\".  Constraining to default \"%s\"", pszDesc, *strType, dDesc[0]));
			}
			aController.m_nTrait = 0;
			bContinue = false;
		}

		int nPos = aArchive.Pos();
		nPos = aArchive.SizePush() - nPos;
		if (nPos <= 4)
		{
			bContinue = false;
		}
	}
	else
	{
		TString strTemp(aController.m_nTrait != -1 ? dDesc[aController.m_nTrait] : "{ Undefined }");
		aArchive << strTemp;
		aArchive.SizePush();
	}

	if (aController.m_nTrait != -1)
	{
		TProperty_Group* pPropertyGroup = dChild[aController.m_nTrait];
		if (pPropertyGroup && pPropertyGroup->dChild.Length())
		{
			if (aArchive.IsReading())
			{
				aController.m_pData = dControllerHandlers[aController.m_nTrait].aConstructor ? dControllerHandlers[aController.m_nTrait].aConstructor() : 0;
			}
			if (bContinue)
			{
				TControllerInterface<int, void>* pControllerDefault = GetSafeControllerPtr(aPropertyDataPtrDefault, nArrayIndex);
				void* aGroupPropertyDataPtr = GetPropertyDataPtrForChildGroup(aPropertyDataPtr, nArrayIndex);
				void* aGroupPropertyDataPtrDefault = (pControllerDefault && aController.m_nTrait == pControllerDefault->m_nTrait) ? GetPropertyDataPtrForChildGroup(aPropertyDataPtrDefault, nArrayIndex) : 0;
				pPropertyGroup->SerializeProperty(aArchive, aGroupPropertyDataPtr, aGroupPropertyDataPtrDefault, -1);
			}
		}
		else if (aArchive.IsReading())
		{
			aController.m_pData = 0;
		}
	}
	aArchive.SizePop();
}








// Does nothing; SetValue() already keeps the choice in range.
void TProperty_Controller::ConstrainItem(void* aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100f26a0
{
}



// Only warns: a vector can't be set from text.
void TProperty_Vector::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100f26b0
{
	Warning(WARNING_LevelDesign, TString("Unable to set property %s because it is a Vector", pszDesc));
}
// Returns a placeholder text; the components of the vector are not shown.
TString TProperty_Vector::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100f2780
{
	return TString("{ Many numbers! }");
}
// Accepts every vector as it is.
void TProperty_Vector::ConstrainItemData(void* aPropertyDataPtr, TVector& tvData) // FUNCTION: SHH 0x100f27b0
{
}



// Only warns: a transform can't be set from text.
void TProperty_Transform::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100f27c0
{
	Warning(WARNING_LevelDesign, TString("Unable to set property %s because it is a Transform", pszDesc));
}
// Returns a placeholder text; the numbers in the matrix are not shown.
TString TProperty_Transform::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100f2890
{
	return TString("{ Many numbers! }");
}
// Accepts every matrix as it is.
void TProperty_Transform::ConstrainItemData(void* aPropertyDataPtr, TMatrix4& tmData) // FUNCTION: SHH 0x100f28c0
{
}




// Sets the base path, start folder and file extension for choosing a resource. The strings are not copied.
void TProperty_Resource::SetConstraints(const char* _pszPath, const char* _pszInitialFolder, const char* _pszExt) // FUNCTION: SHH 0x100f28d0
{
	pszPath = _pszPath;
	pszInitialFolder = _pszInitialFolder;
	pszExt = _pszExt;
}
// Also copies the base path, start folder and extension of the source resource property.
void TProperty_Resource::InitProperty(const TProperty* pProperty) // FUNCTION: SHH 0x100f2900
{
	TProperty::InitProperty(pProperty);
	const TProperty_Resource* pSource = static_cast<const TProperty_Resource*>(pProperty);
	SetConstraints(pSource->pszPath, pSource->pszInitialFolder, pSource->pszExt);
}
// Two resource properties are only equal when they also have the same path, start folder and extension.
bool TProperty_Resource::Equals(const TProperty* pProperty, bool bCompareDesc) const // FUNCTION: SHH 0x100f2950
{
	bool bEqual = false;
	if (TProperty::Equals(pProperty, bCompareDesc))
	{
		const TProperty_Resource* pSource = static_cast<const TProperty_Resource*>(pProperty);
		if (!StrCmp(pszPath, pSource->pszPath) && !StrCmp(pszInitialFolder, pSource->pszInitialFolder)
			&& !StrCmp(pszExt, pSource->pszExt))
		{
			bEqual = true;
		}
	}
	return bEqual;
}




// Stores the resource name as it is typed; nothing checks that the resource exists.
void TProperty_Resource::SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) // FUNCTION: SHH 0x100f29e0
{
	SetValue(aPropertyDataPtr, strValue, nArrayIndex);
	Constrain(aPropertyDataPtr, nArrayIndex);
}
// Returns the name of the resource.
TString TProperty_Resource::GetString(void* const pCurrent, short nArrayIndex) const // FUNCTION: SHH 0x100f2a30
{
	return GetValue(pCurrent, nArrayIndex);
}
// Describes the base path, "{}" when it is empty, and the item limit if the property is a list.
TString TProperty_Resource::GetConstraintsString() const // FUNCTION: SHH 0x100f2a70
{
	return TString("Path: %s %s", !*pszPath ? "{}" : pszPath, *TProperty::GetConstraintsString());
}




// Accepts every name, even one of a resource that doesn't exist.
void TProperty_ResourceString::ConstrainItemData(void* aPropertyDataPtr, TString& strData) // FUNCTION: SHH 0x100f2b20
{
}
// Reads or writes a list of resource names and gives RemapResource() a chance to change each one it reads.
void TProperty_ResourceString::SerializeList(TArchive& aArchive, TArray<TString>& aDataArray) // FUNCTION: SHH 0x100f2b30
{
	aArchive << aDataArray;
	if (aArchive.IsReading())
	{
		for (int i = 0, nCount = aDataArray.Length(); i < nCount; ++i)
		{
			RemapResource(aDataArray[i]);
		}
	}
}

// Reads or writes one resource name and gives RemapResource() a chance to change it after reading.
void TProperty_ResourceString::SerializeItem(TArchive& aArchive, TString& strData) // FUNCTION: SHH 0x100f2bb0
{
	aArchive << strData;
	if (aArchive.IsReading())
	{
		RemapResource(strData);
	}
}





// Reduces a resource name that contains a path to the bare file name, without folder and extension.
void TProperty_EngineResource::RemapResource(TString& strData) // FUNCTION: SHH 0x100f2c00
{
	strData.Path_GetName();
}

// FUNCTION: SHH 0x100f5130 ??9@YA_NABUTIDString@@0@Z

// Compiler-generated in this object:
// FUNCTION: SHH 0x100f4d30 ??_E?$TPropertyTemplate@UTProperty_String@@UTString@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x100f4d70 ??_E?$TPropertyValueTemplate@UTProperty_String@@UTString@@U?$TPropertyTemplateSerialize@UTProperty_String@@UTString@@UTProperty@@U2@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100f4db0 ??_G?$TPropertyTemplateSerialize@UTProperty_String@@UTString@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x100f4df0 ??_G?$TPropertySerializeTemplate@UTProperty_String@@UTString@@U?$TPropertyTemplateBase@UTProperty_String@@UTString@@UTProperty@@U2@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100f4e30 ??_G?$TPropertyTemplate@UTProperty_LongString@@UTString@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x100f4e70 ??_E?$TPropertyValueTemplate@UTProperty_LongString@@UTString@@U?$TPropertyTemplateSerialize@UTProperty_LongString@@UTString@@UTProperty@@U2@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100f4eb0 ??_E?$TPropertyTemplateSerialize@UTProperty_LongString@@UTString@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x100f4ef0 ??_G?$TPropertySerializeTemplate@UTProperty_LongString@@UTString@@U?$TPropertyTemplateBase@UTProperty_LongString@@UTString@@UTProperty@@U2@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100f4f30 ??_G?$TPropertyTemplate@UTProperty_IDString@@UTIDString@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x100f4f70 ??_G?$TPropertyValueTemplate@UTProperty_IDString@@UTIDString@@U?$TPropertyTemplateSerialize@UTProperty_IDString@@UTIDString@@UTProperty@@U2@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100f4fb0 ??_E?$TPropertyTemplateSerialize@UTProperty_IDString@@UTIDString@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x100f4ff0 ??_G?$TPropertySerializeTemplate@UTProperty_IDString@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_IDString@@UTIDString@@UTProperty@@U2@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100f5030 ??_G?$TPropertyTemplate@UTProperty_LongIDString@@UTIDString@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x100f5070 ??_E?$TPropertyValueTemplate@UTProperty_LongIDString@@UTIDString@@U?$TPropertyTemplateSerialize@UTProperty_LongIDString@@UTIDString@@UTProperty@@U2@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100f50b0 ??_E?$TPropertyTemplateSerialize@UTProperty_LongIDString@@UTIDString@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x100f50f0 ??_G?$TPropertySerializeTemplate@UTProperty_LongIDString@@UTIDString@@U?$TPropertyTemplateBase@UTProperty_LongIDString@@UTIDString@@UTProperty@@U2@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x100f5270 ??_E?$TPropertyTemplateBase@UTProperty_String@@UTString@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x100f52b0 ??_E?$TPropertyTemplateBase@UTProperty_LongString@@UTString@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x100f52f0 ??_E?$TPropertyTemplateBase@UTProperty_IDString@@UTIDString@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x100f5330 ??_E?$TPropertyTemplateBase@UTProperty_LongIDString@@UTIDString@@UTProperty@@U2@@@UAEPAXI@Z
// FUNCTION: SHH 0x100f5370 ??4?$TArray@PBD@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x100f5450 ?Idx@?$TArray@PBD@@QBEHABQBD@Z
// FUNCTION: SHH 0x100f54b0 ?Idx@?$TArray@UTIDString@@@@QBEHABUTIDString@@@Z
// FUNCTION: SHH 0x100f5520 ?Add@?$TArray@PAUTProperty_Group@@@@QAEHABQAUTProperty_Group@@@Z
// FUNCTION: SHH 0x100f5680 ?Add@?$TArray@UTControllerHandler@@@@QAEHABUTControllerHandler@@@Z
// FUNCTION: SHH 0x100f5810 ?Clear@?$TArray@U?$TControllerInterface@HX@@@@QAEXXZ
// FUNCTION: SHH 0x100f58d0 ?SetLength@?$TArray@U?$TControllerInterface@HX@@@@QAEXHABU?$TControllerInterface@HX@@@Z
// FUNCTION: SHH 0x100f59e0 ?Reset@?$TArray@PBD@@QAEXXZ
// FUNCTION: SHH 0x100f5a90 ?Add@?$TArray@PBD@@QAEXABU1@@Z
// FUNCTION: SHH 0x100f5b20 ?At@?$TArray@H@@QBEABHH@Z
// FUNCTION: SHH 0x100f5c10 ?At@?$TArray@PAUTProperty_FlagBit@@@@QBEABQAUTProperty_FlagBit@@H@Z
// FUNCTION: SHH 0x100f5d00 ?At@?$TArray@PAUTProperty_Group@@@@QBEABQAUTProperty_Group@@H@Z
// FUNCTION: SHH 0x100f5df0 ?Expand@?$TArray@PAUTProperty_Group@@@@AAEXH@Z
// FUNCTION: SHH 0x100f5e90 ?MoveToNewBuffer@?$TArray@PAUTProperty_Group@@@@AAEXXZ
// FUNCTION: SHH 0x100f5f40 ?At@?$TArray@UTControllerHandler@@@@QAEAAUTControllerHandler@@H@Z
// FUNCTION: SHH 0x100f6030 ?At@?$TArray@UTControllerHandler@@@@QBEABUTControllerHandler@@H@Z
// FUNCTION: SHH 0x100f6120 ?Expand@?$TArray@UTControllerHandler@@@@AAEXH@Z
// FUNCTION: SHH 0x100f61c0 ?MoveToNewBuffer@?$TArray@UTControllerHandler@@@@AAEXXZ
// FUNCTION: SHH 0x100f6240 ??$Add@PBQBD@?$TArray@PBD@@QAEXPBQBD0@Z
// FUNCTION: SHH 0x100f6280 ?SetAllocLength@?$TArray@PAUTProperty_Group@@@@QAEXH@Z
// FUNCTION: SHH 0x100f6430 ?Allocate@?$TArray@PAUTProperty_Group@@@@CAPAPAUTProperty_Group@@H@Z
// FUNCTION: SHH 0x100f6480 ?SetAllocLength@?$TArray@UTControllerHandler@@@@QAEXH@Z
// FUNCTION: SHH 0x100f65e0 ?Allocate@?$TArray@UTControllerHandler@@@@CAPAUTControllerHandler@@H@Z
// FUNCTION: SHH 0x100f6630 ??$UninitializedCopy@PAUTControllerHandler@@PAU1@@opt@@YAXPAUTControllerHandler@@00@Z
// FUNCTION: SHH 0x100f66d0 ?Erase@?$TArray@PAUTProperty_Group@@@@QAEXPAPAUTProperty_Group@@0@Z
// FUNCTION: SHH 0x100f67b0 ?Erase@?$TArray@UTControllerHandler@@@@QAEXPAUTControllerHandler@@0@Z
// FUNCTION: SHH 0x100f68b0 ??$Move@PAUTControllerHandler@@PAU1@@opt@@YAXPAUTControllerHandler@@00@Z



























