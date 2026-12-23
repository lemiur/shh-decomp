// TOption.cpp -- Values and display behavior for editor options.
#include <.\toption.h>
#include "TOptionHandler.h"
#include "MXML.h"
#include "TUUEncoder.h"
#include <stdio.h>
#include <stdlib.h>
#include "StdMem_Track.h"

// TOption::TOption
TOption::TOption() // FUNCTION: SHH 0x10ca1080
{
	m_strHelpText = "{ }";
	m_nFlags = 0;
	unkC = -1;
	m_bMultipleValue = false;
	unk10 = 0;
}

// TOption::~TOption
TOption::~TOption() // FUNCTION: SHH 0x10ca1130
{
}
// Returns the value as text for display. Types that must show something else override this.
TString TOption::GetDisplayValue() const // FUNCTION: SHH 0x10ca11b0
{
	return GetDataValue();
}
// Returns the value as shown to the user, not the option's name; "* Values" if merged values differ.
TString TOption::GetName() const // FUNCTION: SHH 0x10ca11f0
{
	return IsMultipleValue() ? TString("* Values") : GetDisplayValue();
}
// Returns the value as text, or "* Values" if lists with different values were merged.
TString TOption::GetValue() const // FUNCTION: SHH 0x10ca12f0
{
	return IsMultipleValue() ? TString("* Values") : GetDataValue();
}
// Sets the value from text; each type of option reads the text in its own way.
void TOption::SetValue(TString value) // FUNCTION: SHH 0x10ca13f0
{
	SetDataValue(value);
}
// Returns true if lists with different values for this option were merged.
bool TOption::IsMultipleValue() const // FUNCTION: SHH 0x10ca1460
{
	return m_bMultipleValue;
}
// Sets or clears the mark that says that lists with different values were merged.
void TOption::SetMultipleValue(bool bMultipleValue) // FUNCTION: SHH 0x10ca1480
{
	m_bMultipleValue = bMultipleValue;
}
// Makes the option work on a copy of its value instead of the original, if its flags ask for that.
void TOption::InitData() // FUNCTION: SHH 0x10ca14a0
{
	if (m_nFlags & OPTION_FLAG_USETEMPDATA)
	{
		UseTempData();
	}
}
// Does nothing here; options that are linked to a variable switch to a copy of it.
void TOption::UseTempData() // FUNCTION: SHH 0x10ca14d0
{
}
// Returns false; only options that are linked to a variable can work on a copy.
bool TOption::IsTempData() // FUNCTION: SHH 0x10ca14e0
{
	return false;
}
// Returns the value as text for saving. Types with a special file format override this.
TString TOption::GetSerializeValue() // FUNCTION: SHH 0x10ca14f0
{
	return GetDataValue();
}
// Sets the value from text that was made by GetSerializeValue().
void TOption::SetSerializeValue(TString value) // FUNCTION: SHH 0x10ca1530
{
	SetDataValue(value);
}
// Returns 0, the image number of an option without an image of its own.
int TOption::GetImageIndex() // FUNCTION: SHH 0x10ca15a0
{
	return 0;
}
// Starts editing. Returns true: this type opens no input field, so ModifyEnd() can make the change at once.
bool TOption::ModifyBegin(TOptionHandler*) // FUNCTION: SHH 0x10ca15b0
{
	return true;
}
// Does nothing here; types with a value that can be edited override this to store the edited value.
void TOption::ModifyEnd(TOptionHandler*) // FUNCTION: SHH 0x10ca15c0
{
}
// Loads or saves the value. The default is saved only for groups or if flagged. Returns the XML key or null.
CXMLTree* TOption::Serialize(CXMLTree* pTree, bool bLoad) // FUNCTION: SHH 0x10ca15d0
{
	CXMLTree* pOption = 0;
	if (bLoad)
	{
		pOption = pTree->FindKey(*m_strDescription, true);
		if (pOption)
		{
			SetSerializeValue(pOption->GetValue());
		}
	}
	else if ((m_nFlags & OPTION_SAVE_DEFAULT) || !IsSameAsDefault() || IsOptionAGroup())
	{
		pOption = pTree->Push(*m_strDescription, *GetSerializeValue());
	}
	return pOption;
}
// Returns 0: the options that follow stay on the same level as this one.
int TOption::BranchLevel() // FUNCTION: SHH 0x10ca16e0
{
	return 0;
}
// Returns the default value as text.
TString TOption::GetDefault() const // FUNCTION: SHH 0x10ca16f0
{
	return m_strDefault;
}
// Makes the current value the default.
void TOption::ResetDefault() // FUNCTION: SHH 0x10ca1730
{
	m_strDefault = GetDataValue();
}
// Returns true if the value equals the default. Both are compared as text, so lost digits don't count.
bool TOption::IsSameAsDefault() const // FUNCTION: SHH 0x10ca17a0
{
	bool bSame = GetDataValue() == GetDefault();
	return bSame;
}
// Sets the value back to the default by reading its text. Lists of several strings and named values go wrong.
void TOption::SetToDefault() // FUNCTION: SHH 0x10ca1860
{
	SetDataValue(GetDefault());
}
// Returns a text about the allowed values; "{ }" means there are no limits.
TString TOption::GetConstraints() const // FUNCTION: SHH 0x10ca18a0
{
	return TString("{ }");
}
// Returns the help text of the option; it is "{ }" until one is set.
TString TOption::GetHelpText() // FUNCTION: SHH 0x10ca18d0
{
	return m_strHelpText;
}
// Sets the help text and returns the option itself, so that calls can be chained.
TOption* TOption::SetHelpText(TString helpText) // FUNCTION: SHH 0x10ca1910
{
	m_strHelpText = helpText;
	return this;
}
// Returns true if the option is flagged to be highlighted.
bool TOption::IsOptionHighlighted() // FUNCTION: SHH 0x10ca1970
{
	return m_nFlags & OPTION_HIGHLIGHTED;
}
// Returns true if the option is flagged as read-only. SetValue() does not check this.
bool TOption::IsOptionReadOnly() // FUNCTION: SHH 0x10ca1990
{
	return (m_nFlags & OPTION_READ_ONLY) ? true : false;
}
// Returns false; the integer, float and double options return true.
bool TOption::IsOptionANumber() // FUNCTION: SHH 0x10ca19b0
{
	return false;
}
// Returns false; only options that start or end a group return true.
bool TOption::IsOptionAGroup() // FUNCTION: SHH 0x10ca19c0
{
	return false;
}
// Returns false; options that are linked to a variable return true.
bool TOption::IsOptionAData() // FUNCTION: SHH 0x10ca19d0
{
	return false;
}
// Returns true if the option is flagged as part of a modulator: a minimum and a maximum value.
bool TOption::IsOptionAModulator() // FUNCTION: SHH 0x10ca19e0
{
	return m_nFlags & OPTION_MODULATOR;
}
// Returns the number stored by SetOptionData(). It has no defined value before that.
unsigned int TOption::GetOptionData() // FUNCTION: SHH 0x10ca1a00
{
	return m_nOptionData;
}
// Stores a number for the owner of the option; the option itself does not use it.
void TOption::SetOptionData(unsigned int data) // FUNCTION: SHH 0x10ca1a20
{
	m_nOptionData = data;
}
// Returns a new option with the same settings, flagged to work on its own copy of the value.
TOption* TOption::Duplicate() // FUNCTION: SHH 0x10ca1a40
{
	TOption* pOption = NewOption();
	pOption->m_strDescription = m_strDescription;
	pOption->m_nFlags = m_nFlags | OPTION_FLAG_USETEMPDATA;
	pOption->m_strHelpText = m_strHelpText;
	pOption->m_strDefault = m_strDefault;
	pOption->m_nOptionData = m_nOptionData;
	pOption->m_bMultipleValue = m_bMultipleValue;
	return pOption;
}
// Returns the name of the group, because a group has no value.
TString TOption_GroupPush::GetDataValue() const // FUNCTION: SHH 0x10ca1ac0
{
	return m_strDescription;
}
// Does nothing, because the start of a group has no value.
void TOption_GroupPush::SetDataValue(TString) // FUNCTION: SHH 0x10ca1b00
{
}
// Returns an empty option that starts a group.
TOption* TOption_GroupPush::NewOption() // FUNCTION: SHH 0x10ca1b20
{
	return new TOption_GroupPush;
}
// Returns 1, the image number for groups.
int TOption_GroupPush::GetImageIndex() // FUNCTION: SHH 0x10ca1ba0
{
	return 1;
}
// Returns 1: the options that follow are one level deeper, inside this group.
int TOption_GroupPush::BranchLevel() // FUNCTION: SHH 0x10ca1bb0
{
	return 1;
}
// Returns true, because this option starts a group.
bool TOption_GroupPush::IsOptionAGroup() // FUNCTION: SHH 0x10ca1bc0
{
	return true;
}
// Returns the name, which is that of the group with a dot in front.
TString TOption_GroupPop::GetDataValue() const // FUNCTION: SHH 0x10ca1bd0
{
	return m_strDescription;
}
// Does nothing, because the end of a group has no value.
void TOption_GroupPop::SetDataValue(TString) // FUNCTION: SHH 0x10ca1c10
{
}
// Returns an empty option that ends a group.
TOption* TOption_GroupPop::NewOption() // FUNCTION: SHH 0x10ca1c30
{
	return new TOption_GroupPop;
}
// Returns 1, the same image number as the start of a group.
int TOption_GroupPop::GetImageIndex() // FUNCTION: SHH 0x10ca1cb0
{
	return 1;
}
// Returns -1: the options that follow are back on the level outside the group.
int TOption_GroupPop::BranchLevel() // FUNCTION: SHH 0x10ca1cc0
{
	return -1;
}
// Returns true, because this option ends a group.
bool TOption_GroupPop::IsOptionAGroup() // FUNCTION: SHH 0x10ca1cd0
{
	return true;
}
// Returns "true" or "false".
TString TOption_Bool::GetDataValue() const // FUNCTION: SHH 0x10ca1ce0
{
	return TString(Data() ? "true" : "false");
}
// Switches the value on for "true" or "1", and off for any other text.
void TOption_Bool::SetDataValue(TString value) // FUNCTION: SHH 0x10ca1d70
{
	Data() = value == "true" || value == "1";
}
// Returns an empty true/false option that is not linked to a variable yet.
TOption* TOption_Bool::NewOption() // FUNCTION: SHH 0x10ca1e30
{
	return new TOption_Bool;
}
// Returns 2, the image number for on/off options.
int TOption_Bool::GetImageIndex() // FUNCTION: SHH 0x10ca1ed0
{
	return 2;
}
// Returns a text that says the value is true or false.
TString TOption_Bool::GetConstraints() const // FUNCTION: SHH 0x10ca1ee0
{
	return TString("{true or false}");
}
// Shows a list with true and false if merged values differ. Else returns true, and ModifyEnd() flips the value.
bool TOption_Bool::ModifyBegin(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca1f10
{
	bool bModify = true;
	if (m_bMultipleValue)
	{
		TArray<TString> aStrings;
		aStrings.Add("true");
		aStrings.Add("false");
		pHandler->ShowCombo(aStrings, "* Values");
		bModify = false;
	}
	return bModify;
}
// Takes the entry chosen from the list if merged values differed; otherwise flips the value.
void TOption_Bool::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca2000
{
	if (m_bMultipleValue)
	{
		SetDataValue(pHandler->GetComboString());
	}
	else
	{
		Data() = !Data();
	}
}
// Sets the range for the number field in the editor.
TOption_Integer::TOption_Integer(int minValue, int maxValue) // FUNCTION: SHH 0x10ca20d0
{
	m_min = minValue;
	m_max = maxValue;
}
// Returns the number as text.
TString TOption_Integer::GetDataValue() const // FUNCTION: SHH 0x10ca2120
{
	return TString("%d", Data());
}
// Reads a whole number from the text. The range is not checked.
void TOption_Integer::SetDataValue(TString value) // FUNCTION: SHH 0x10ca21a0
{
	int& data = Data();
	data = value.ToInt();
}
// Returns an integer option with the same range that is not linked to a variable yet.
TOption* TOption_Integer::NewOption() // FUNCTION: SHH 0x10ca2230
{
	return new TOption_Integer(m_min, m_max);
}
// Returns 3, the image number for whole numbers.
int TOption_Integer::GetImageIndex() // FUNCTION: SHH 0x10ca22c0
{
	return 3;
}
// Returns the allowed range as text, such as "Range {0 ... 10}".
TString TOption_Integer::GetConstraints() const // FUNCTION: SHH 0x10ca22d0
{
	return TString("Range {%d ... %d}", m_min, m_max);
}
// Returns true, because the value is a whole number.
bool TOption_Integer::IsOptionANumber() // FUNCTION: SHH 0x10ca2320
{
	return true;
}
// Shows a number field without decimals and with the allowed range.
bool TOption_Integer::ModifyBegin(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca2330
{
	pHandler->ShowNumeric(unk10, Data(), m_min, m_max, "%0.0f");
	return false;
}
// Takes over the whole number from the number field.
void TOption_Integer::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca23c0
{
	Data() = pHandler->GetNumeric(unk10, Data(), m_min, m_max);
}
// Sets the printf format in which the number is shown, and the range for the number field.
TOption_Float::TOption_Float(TString format, float minValue, float maxValue) // FUNCTION: SHH 0x10ca2490
{
	m_format = format;
	m_min = minValue;
	m_max = maxValue;
}
// Returns the number as text in the option's format, so digits may be lost.
TString TOption_Float::GetDataValue() const // FUNCTION: SHH 0x10ca2540
{
	TString result;
	result.Set(*m_format, Data());
	return result;
}
// Reads a number from the text; anything else gives 0. The range is not checked.
void TOption_Float::SetDataValue(TString value) // FUNCTION: SHH 0x10ca2610
{
	Data() = static_cast<float>(atof(*value));
}
// Returns a float option with the same format and range that is not linked to a variable yet.
TOption* TOption_Float::NewOption() // FUNCTION: SHH 0x10ca26b0
{
	return new TOption_Float(m_format, m_min, m_max);
}
// Returns 4, the image number for numbers with decimals.
int TOption_Float::GetImageIndex() // FUNCTION: SHH 0x10ca2760
{
	return 4;
}
// Returns the allowed range as text, written in the option's own number format.
TString TOption_Float::GetConstraints() const // FUNCTION: SHH 0x10ca2770
{
	TString result;
	TString rangeFormat("Range (%s ... %s)", *m_format, *m_format);
	result.Set(*rangeFormat, m_min, m_max);
	return result;
}
// Returns true, because the value is a number with decimals.
bool TOption_Float::IsOptionANumber() // FUNCTION: SHH 0x10ca2850
{
	return true;
}
// Shows a number field with the option's format and range.
bool TOption_Float::ModifyBegin(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca2860
{
	pHandler->ShowNumeric(unk10, Data(), m_min, m_max, *m_format);
	return false;
}
// Takes over the number from the number field.
void TOption_Float::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca28f0
{
	Data() = pHandler->GetNumeric(unk10, Data(), m_min, m_max);
}
// Sets the printf format and the range for a number in double precision.
TOption_Double::TOption_Double(TString format, double minValue, double maxValue) // FUNCTION: SHH 0x10ca29b0
{
	m_format = format;
	m_min = minValue;
	m_max = maxValue;
}
// Returns the double precision number as text in the option's format, so digits may be lost.
TString TOption_Double::GetDataValue() const // FUNCTION: SHH 0x10ca2a60
{
	TString result;
	result.Set(*m_format, Data());
	return result;
}
// Reads a double precision number from the text, or 0 if there is none. The range is not checked.
void TOption_Double::SetDataValue(TString value) // FUNCTION: SHH 0x10ca2b30
{
	Data() = atof(*value);
}
// Returns a double option with the same format and range that is not linked to a variable yet.
TOption* TOption_Double::NewOption() // FUNCTION: SHH 0x10ca2bd0
{
	return new TOption_Double(m_format, m_min, m_max);
}
// Returns 4, the same image number as for floats.
int TOption_Double::GetImageIndex() // FUNCTION: SHH 0x10ca2c80
{
	return 4;
}
// Returns the allowed range of the double as text, in the option's own number format.
TString TOption_Double::GetConstraints() const // FUNCTION: SHH 0x10ca2c90
{
	TString result;
	TString rangeFormat("Range (%s ... %s)", *m_format, *m_format);
	result.Set(*rangeFormat, m_min, m_max);
	return result;
}
// Returns true, because the value is a double precision number.
bool TOption_Double::IsOptionANumber() // FUNCTION: SHH 0x10ca2d60
{
	return true;
}
// Shows a number field for the double. The field works with floats, so digits may be lost.
bool TOption_Double::ModifyBegin(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca2d70
{
	pHandler->ShowNumeric(unk10, Data(), m_min, m_max, *m_format);
	return false;
}
// Takes over the number from the number field, which only has float precision.
void TOption_Double::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca2e10
{
	Data() = pHandler->GetNumeric(unk10, Data(), m_min, m_max);
}
// Returns red, green and blue as text, each from 0 to 255. Alpha is left out.
TString TOption_Color::GetDataValue() const // FUNCTION: SHH 0x10ca2ee0
{
	int nRed = Data().r;
	int nGreen = Data().g;
	int nBlue = Data().b;
	return TString("r: %d, g: %d, b: %d", nRed, nGreen, nBlue);
}
// Reads red, green and blue from 0 to 255; missing ones become 0. Alpha becomes 255.
void TOption_Color::SetDataValue(TString value) // FUNCTION: SHH 0x10ca2ff0
{
	int nRed = 0;
	int nGreen = 0;
	int nBlue = 0;
	sscanf(*value, "r: %d, g: %d, b: %d", &nRed, &nGreen, &nBlue);
	Data().Set(nRed, nGreen, nBlue);
}
// Returns an empty option for a color in bytes.
TOption* TOption_Color::NewOption() // FUNCTION: SHH 0x10ca30e0
{
	return new TOption_Color;
}
// Returns 5, the image number for options with a single color.
int TOption_Color::GetImageIndex() // FUNCTION: SHH 0x10ca3180
{
	return 5;
}
// Asks the editor for a new color, starting from the current one.
void TOption_Color::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca3190
{
	Data() = pHandler->GetColor(Data(), 0);
}
// Returns red, green and blue as text with three decimals.
TString TOption_RGB::GetDataValue() const // FUNCTION: SHH 0x10ca3240
{
	return TString("r: %0.3f, g: %0.3f, b: %0.3f", Data().r, Data().g, Data().b);
}
// Reads red, green and blue from the text. Parts that are missing keep their old value.
void TOption_RGB::SetDataValue(TString value) // FUNCTION: SHH 0x10ca3360
{
	sscanf(*value, "r: %f, g: %f, b: %f", &Data().r, &Data().g, &Data().b);
}
// Returns an empty option for a floating point color without alpha.
TOption* TOption_RGB::NewOption() // FUNCTION: SHH 0x10ca3480
{
	return new TOption_RGB;
}
// Returns 5, the image number that all options with a single color share.
int TOption_RGB::GetImageIndex() // FUNCTION: SHH 0x10ca3500
{
	return 5;
}
// Asks the editor for a new floating point color and stores it.
void TOption_RGB::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca3510
{
	Data() = pHandler->GetRGB(Data(), 0);
}
// Returns red, green, blue and alpha as text with three decimals.
TString TOption_RGBA::GetDataValue() const // FUNCTION: SHH 0x10ca35c0
{
	return TString("r: %0.3f, g: %0.3f, b: %0.3f, a: %0.3f", Data().r, Data().g, Data().b, Data().a);
}
// Reads red, green, blue and alpha from the text. Parts that are missing keep their old value.
void TOption_RGBA::SetDataValue(TString value) // FUNCTION: SHH 0x10ca3720
{
	sscanf(*value, "r: %f, g: %f, b: %f, a: %f", &Data().r, &Data().g, &Data().b, &Data().a);
}
// Returns an empty option for a floating point color with alpha.
TOption* TOption_RGBA::NewOption() // FUNCTION: SHH 0x10ca3880
{
	return new TOption_RGBA;
}
// Returns 5, the same image number as for colors without alpha.
int TOption_RGBA::GetImageIndex() // FUNCTION: SHH 0x10ca3920
{
	return 5;
}
// Asks the editor for a new color and alpha and stores them.
void TOption_RGBA::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca3930
{
	Data() = pHandler->GetRGBA(Data());
}
// Returns red, green, blue and intensity as text. The intensity is kept in the alpha part.
TString TOption_RGBI::GetDataValue() const // FUNCTION: SHH 0x10ca39f0
{
	return TString("r: %0.3f, g: %0.3f, b: %0.3f, i: %0.3f", Data().r, Data().g, Data().b, Data().a);
}
// Reads red, green, blue and intensity from the text; the intensity goes into the alpha part.
void TOption_RGBI::SetDataValue(TString value) // FUNCTION: SHH 0x10ca3b50
{
	sscanf(*value, "r: %f, g: %f, b: %f, i: %f", &Data().r, &Data().g, &Data().b, &Data().a);
}
// Returns an empty option for a color with intensity.
TOption* TOption_RGBI::NewOption() // FUNCTION: SHH 0x10ca3cb0
{
	return new TOption_RGBI;
}
// Returns 5, the same image number as for colors without intensity.
int TOption_RGBI::GetImageIndex() // FUNCTION: SHH 0x10ca3d50
{
	return 5;
}
// Asks the editor for a new color and intensity and stores them.
void TOption_RGBI::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca3d60
{
	Data() = pHandler->GetRGBI(Data());
}
// Returns red, green, blue, alpha and intensity as text with three decimals.
TString TOption_RGBAI::GetDataValue() const // FUNCTION: SHH 0x10ca3e20
{
	return TString("r: %0.3f, g: %0.3f, b: %0.3f, a: %0.3f, i: %0.3f", Data().r, Data().g, Data().b, Data().a, Data().i);
}
// Reads red, green, blue, alpha and intensity. Parts that are missing keep their old value.
void TOption_RGBAI::SetDataValue(TString value) // FUNCTION: SHH 0x10ca3fd0
{
	sscanf(*value, "r: %f, g: %f, b: %f, a: %f, i: %f", &Data().r, &Data().g, &Data().b, &Data().a, &Data().i);
}
// Returns an empty option for a color with both alpha and intensity.
TOption* TOption_RGBAI::NewOption() // FUNCTION: SHH 0x10ca4170
{
	return new TOption_RGBAI;
}
// Returns 5, the same image number as for the simpler colors.
int TOption_RGBAI::GetImageIndex() // FUNCTION: SHH 0x10ca4210
{
	return 5;
}
// Asks the editor for a new color, alpha and intensity and stores them.
void TOption_RGBAI::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca4220
{
	Data() = pHandler->GetRGBAI(Data());
}
// Returns all strings in one text, separated by commas.
TString TOption_StringArray::GetDataValue() const // FUNCTION: SHH 0x10ca42e0
{
	TString result;
	for (int i = 0; i < Data().Length(); ++i)
	{
		result += Data()[i];
		if (i < Data().Length() - 1)
		{
			result += ", ";
		}
	}
	return result;
}
// Replaces the array with a single string that holds the whole text; commas do not split it.
void TOption_StringArray::SetDataValue(TString value) // FUNCTION: SHH 0x10ca4480
{
	Data().Clear();
	Data().Add(value);
}
// Returns an empty option for a list of strings.
TOption* TOption_StringArray::NewOption() // FUNCTION: SHH 0x10ca4550
{
	return new TOption_StringArray;
}
// Returns 11, the image number for string lists.
int TOption_StringArray::GetImageIndex() // FUNCTION: SHH 0x10ca4600
{
	return 11;
}
// Lets the user edit the list of strings and takes over the result.
void TOption_StringArray::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca4610
{
	Data() = pHandler->GetStringArray(Data());
}
// Returns all strings in one text for saving, each followed by the character 0xFC.
TString TOption_StringArray::GetSerializeValue() // FUNCTION: SHH 0x10ca4700
{
	TString result;
	for (TArray<TString>::iterator it = Data().Begin(); it != Data().End(); ++it)
	{
		TString element = *it;
		result += element;
		result += "\xFC";
	}
	return result;
}
// Splits a saved text at each 0xFC, except before a "|". Empty strings after the first are read back wrongly.
void TOption_StringArray::SetSerializeValue(TString value) // FUNCTION: SHH 0x10ca4870
{
	Data().Clear();
	int end = -1;
	TString element;
	do
	{
		int start = end;
		if (start < 0)
		{
			start = 0;
		}
		end = value.FindNext("\xFC", end + 1, false);
		if (end != -1)
		{
			element += value.Mid(start, end - start);
			if (end < value.Length() - 1 && value[end + 1] != '|')
			{
				Data().Add(element);
				element = "";
				++end;
			}
		}
		else if (element.Length())
		{
			Data().Add(element);
		}
	} while (end != -1);
}
// Returns the names of all IDs in one text, separated by commas.
TString TOption_IDStringArray::GetDataValue() const // FUNCTION: SHH 0x10ca4a80
{
	TString result;
	for (int i = 0; i < Data().Length(); ++i)
	{
		result += Data()[i].ToString();
		if (i < Data().Length() - 1)
		{
			result += ", ";
		}
	}
	return result;
}
// Replaces the array with a single ID made from the whole text; commas do not split it.
void TOption_IDStringArray::SetDataValue(TString value) // FUNCTION: SHH 0x10ca4c50
{
	Data().Clear();
	Data().Add(TIDString(value));
}
// Returns an empty option for a list of IDs.
TOption* TOption_IDStringArray::NewOption() // FUNCTION: SHH 0x10ca4d50
{
	return new TOption_IDStringArray;
}
// Returns 14, the image number for ID lists.
int TOption_IDStringArray::GetImageIndex() // FUNCTION: SHH 0x10ca4e00
{
	return 14;
}
// Lets the user edit the list of IDs and takes over the result.
void TOption_IDStringArray::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca4e10
{
	Data() = pHandler->GetIDStringArray(Data());
}
// Returns the names of all IDs in one text for saving, each followed by the character 0xFC.
TString TOption_IDStringArray::GetSerializeValue() // FUNCTION: SHH 0x10ca4f00
{
	TString result;
	for (TArray<TIDString>::iterator it = Data().Begin(); it != Data().End(); ++it)
	{
		TIDString element = *it;
		result += element.ToString();
		result += "\xFC";
	}
	return result;
}
// Turns each part of a saved text into an ID, split like a string list. Empty names after the first go wrong.
void TOption_IDStringArray::SetSerializeValue(TString value) // FUNCTION: SHH 0x10ca50a0
{
	Data().Clear();
	int end = -1;
	TString element;
	do
	{
		int start = end;
		if (start < 0)
		{
			start = 0;
		}
		end = value.FindNext("\xFC", end + 1, false);
		if (end != -1)
		{
			element += value.Mid(start, end - start);
			if (end < value.Length() - 1 && value[end + 1] != '|')
			{
				Data().Add(TIDString(element));
				element = "";
				++end;
			}
		}
		else if (element.Length())
		{
			Data().Add(TIDString(element));
		}
	} while (end != -1);
}
// Returns the string itself.
TString TOption_String::GetDataValue() const // FUNCTION: SHH 0x10ca5310
{
	return Data();
}
// Replaces the string with the given text.
void TOption_String::SetDataValue(TString value) // FUNCTION: SHH 0x10ca5380
{
	Data() = value;
}
// Returns an empty option for a string.
TOption* TOption_String::NewOption() // FUNCTION: SHH 0x10ca5410
{
	return new TOption_String;
}
// Returns 6, the image number for text.
int TOption_String::GetImageIndex() // FUNCTION: SHH 0x10ca54c0
{
	return 6;
}
// Shows a text field with the current string.
bool TOption_String::ModifyBegin(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca54d0
{
	pHandler->ShowString(Data());
	return false;
}
// Takes over the string from the text field.
void TOption_String::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca5530
{
	Data() = pHandler->GetString();
}
// Returns the name that belongs to the ID.
TString TOption_IDString::GetDataValue() const // FUNCTION: SHH 0x10ca55e0
{
	return Data().ToString();
}
// Sets the ID that belongs to the given name.
void TOption_IDString::SetDataValue(TString value) // FUNCTION: SHH 0x10ca5650
{
	Data() = TIDString(value);
}
// Returns an empty option for an ID.
TOption* TOption_IDString::NewOption() // FUNCTION: SHH 0x10ca5700
{
	return new TOption_IDString;
}
// Returns 6, the same image number as for plain strings.
int TOption_IDString::GetImageIndex() // FUNCTION: SHH 0x10ca57b0
{
	return 6;
}
// Shows a text field with the name of the current ID.
bool TOption_IDString::ModifyBegin(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca57c0
{
	pHandler->ShowIDString(Data());
	return false;
}
// Takes over the ID that was entered in the text field.
void TOption_IDString::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca5820
{
	Data() = pHandler->GetIDString();
}
// Copies the list of strings that the user can choose from.
TOption_DropList::TOption_DropList(TArray<TString>& aDropStringArray) // FUNCTION: SHH 0x10ca58d0
{
	m_aDropStringArray = aDropStringArray;
}
// Returns the chosen string.
TString TOption_DropList::GetDataValue() const // FUNCTION: SHH 0x10ca5970
{
	return Data();
}
// Sets the string, without checking that it is one of the choices.
void TOption_DropList::SetDataValue(TString value) // FUNCTION: SHH 0x10ca59e0
{
	Data() = value;
}
// Returns an option with the same choices that is not linked to a variable yet.
TOption* TOption_DropList::NewOption() // FUNCTION: SHH 0x10ca5a70
{
	return new TOption_DropList(m_aDropStringArray);
}
// Returns 7, the image number for drop-down lists.
int TOption_DropList::GetImageIndex() // FUNCTION: SHH 0x10ca5af0
{
	return 7;
}
// Shows a drop-down list with the current string selected.
bool TOption_DropList::ModifyBegin(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca5b00
{
	pHandler->ShowCombo(m_aDropStringArray, *Data());
	return false;
}
// Takes over the string chosen from the drop-down list.
void TOption_DropList::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca5bb0
{
	Data() = pHandler->GetComboString();
}
// Copies the list of choices. The value is the position of the chosen entry.
TOption_IntDropList::TOption_IntDropList(TArray<TString>& aDropStringArray) // FUNCTION: SHH 0x10ca5c60
{
	m_aDropStringArray = aDropStringArray;
}
// Returns the text of the chosen entry. The position must be valid.
TString TOption_IntDropList::GetDataValue() const // FUNCTION: SHH 0x10ca5ce0
{
	return m_aDropStringArray[Data()];
}
// Chooses the entry with this text, or the first entry if there is none.
void TOption_IntDropList::SetDataValue(TString value) // FUNCTION: SHH 0x10ca5d70
{
	Data() = 0;
	for (int i = 0, nCount = m_aDropStringArray.Length(); i < nCount; ++i)
	{
		if (value == m_aDropStringArray[i])
		{
			Data() = i;
			break;
		}
	}
}
// Returns an option with the same choices, which is not linked to an integer yet.
TOption* TOption_IntDropList::NewOption() // FUNCTION: SHH 0x10ca5ec0
{
	return new TOption_IntDropList(m_aDropStringArray);
}
// Returns 7, the image number that all drop-down lists share.
int TOption_IntDropList::GetImageIndex() // FUNCTION: SHH 0x10ca5f40
{
	return 7;
}
// Shows a drop-down list with the entry at the current position selected.
bool TOption_IntDropList::ModifyBegin(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca5f50
{
	pHandler->ShowCombo(m_aDropStringArray, *m_aDropStringArray[Data()]);
	return false;
}
// Takes over the position of the entry chosen from the list.
void TOption_IntDropList::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca6020
{
	Data() = pHandler->GetComboIndex();
}



























































































































































// Copies the names that the user can choose from and the number behind each of them. If the two arrays have
// different lengths, both stay empty.
TOption_NamedValueDropList::TOption_NamedValueDropList(const TArray<TString>& aDropStringArray, const TArray<unsigned int>& aValueArray) // FUNCTION: SHH 0x10ca6080
{
	ASSERT(aValueArray.Length() == aDropStringArray.Length());
	if (aValueArray.Length() == aDropStringArray.Length())
	{
		m_aDropStringArray = aDropStringArray;
		m_aValueArray = aValueArray;
	}
}
// Returns the number as text, not its name; GetDisplayValue() gives the name.
TString TOption_NamedValueDropList::GetDataValue() const // FUNCTION: SHH 0x10ca6180
{
	return TString("%d", Data());
}
// Sets the number that belongs to a name. Any other text gives 0, even the number as GetDataValue() returns it.
void TOption_NamedValueDropList::SetDataValue(TString value) // FUNCTION: SHH 0x10ca6200
{
	Data() = 0;
	for (int i = 0, nCount = m_aDropStringArray.Length(); i < nCount; ++i)
	{
		if (value == m_aDropStringArray[i])
		{
			Data() = m_aValueArray[i];
			break;
		}
	}
}
// Returns the name that belongs to the current number, or an empty string if there is none.
TString TOption_NamedValueDropList::GetDisplayValue() const // FUNCTION: SHH 0x10ca6370
{
	for (int i = 0, nCount = m_aValueArray.Length(); i < nCount; ++i)
	{
		if (Data() == m_aValueArray[i])
		{
			return m_aDropStringArray[i];
		}
	}
	return TString();
}
// Returns an option with the same names and numbers that is not linked to a variable yet.
TOption* TOption_NamedValueDropList::NewOption() // FUNCTION: SHH 0x10ca6450
{
	return new TOption_NamedValueDropList(m_aDropStringArray, m_aValueArray);
}
// Returns 7, the same image number as for lists without numbers.
int TOption_NamedValueDropList::GetImageIndex() // FUNCTION: SHH 0x10ca64e0
{
	return 7;
}
// Shows a drop-down list with the name of the current number selected.
bool TOption_NamedValueDropList::ModifyBegin(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca64f0
{
	pHandler->ShowNamedValueCombo(m_aDropStringArray, m_aValueArray, Data());
	return false;
}
// Takes over the number behind the name that was chosen.
void TOption_NamedValueDropList::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca6560
{
	Data() = pHandler->GetComboValue();
}
// Sets the file extension, the filter and the folder for the file dialog.
TOption_File::TOption_File(TString extension, TString filter, TString path) // FUNCTION: SHH 0x10ca65c0
{
	m_path = path;
	m_extension = extension;
	m_filter = filter;
}
// Returns the file name as it is stored.
TString TOption_File::GetDataValue() const // FUNCTION: SHH 0x10ca66b0
{
	return Data();
}
// Sets the file name, without checking that the file exists.
void TOption_File::SetDataValue(TString value) // FUNCTION: SHH 0x10ca6720
{
	Data() = value;
}
// Returns a file option with the same extension, filter and folder.
TOption* TOption_File::NewOption() // FUNCTION: SHH 0x10ca67b0
{
	return new TOption_File(m_extension, m_filter, m_path);
}
// Returns 8, the image number for files.
int TOption_File::GetImageIndex() // FUNCTION: SHH 0x10ca6890
{
	return 8;
}
// Shows a file dialog with the option's folder, filter and extension.
bool TOption_File::ModifyBegin(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca68a0
{
	pHandler->ShowFile(Data(), m_nFlags, m_extension, m_path, m_filter, m_strDescription, false, false);
	return false;
}
// Takes over the file chosen in the dialog.
void TOption_File::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca6930
{
	Data() = pHandler->GetFile();
}
// Returns the path of the folder.
TString TOption_Folder::GetDataValue() const // FUNCTION: SHH 0x10ca69e0
{
	return Data();
}
// Sets the path of the folder, without checking that it exists.
void TOption_Folder::SetDataValue(TString value) // FUNCTION: SHH 0x10ca6a50
{
	Data() = value;
}
// Returns an empty option for a folder.
TOption* TOption_Folder::NewOption() // FUNCTION: SHH 0x10ca6ae0
{
	return new TOption_Folder;
}
// Returns 9, the image number for folders.
int TOption_Folder::GetImageIndex() // FUNCTION: SHH 0x10ca6b90
{
	return 9;
}
// Shows a folder dialog that starts with the current folder.
bool TOption_Folder::ModifyBegin(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca6ba0
{
	pHandler->ShowFolder(Data(), m_strDescription);
	return false;
}
// Takes over the folder chosen in the dialog.
void TOption_Folder::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca6c10
{
	Data() = pHandler->GetFolder();
}
// Returns the password as plain text; GetDisplayValue() hides it.
TString TOption_Password::GetDataValue() const // FUNCTION: SHH 0x10ca6cc0
{
	return Data();
}
// Sets the password from plain text.
void TOption_Password::SetDataValue(TString value) // FUNCTION: SHH 0x10ca6d30
{
	Data() = value;
}
// Returns one star for each character of the password.
TString TOption_Password::GetDisplayValue() const // FUNCTION: SHH 0x10ca6dc0
{
	const TString& strPassword = Data();
	TString strDisplay;
	for (int i = 0, count = strPassword.Length(); i < count; ++i)
	{
		strDisplay += "*";
	}
	return strDisplay;
}
// Returns an empty option for a password.
TOption* TOption_Password::NewOption() // FUNCTION: SHH 0x10ca6ec0
{
	return new TOption_Password;
}
// Returns the password in UU encoding for saving. This hides it from a quick look but is no encryption.
TString TOption_Password::GetSerializeValue() // FUNCTION: SHH 0x10ca6f70
{
	int length = TUUEncoder::UUEncodeGetRequiredLength(GetDataValue().Length());
	char* pEncoded = new char[length + 1];
	TUUEncoder::UUEncode(reinterpret_cast<const unsigned char*>(*GetDataValue()),
		GetDataValue().Length(), pEncoded, &length);
	pEncoded[length] = '\0';
	TString strResult(static_cast<const char*>(pEncoded)); // const char* selects TString(const char*), not the printf-style TString(char*, ...)
	delete[] pEncoded;
	return strResult;
}
// Sets the password from a saved, UU-encoded text.
void TOption_Password::SetSerializeValue(TString value) // FUNCTION: SHH 0x10ca70e0
{
	// The PC decoder sizes the buffer with the encode length.
	int length = TUUEncoder::UUEncodeGetRequiredLength(value.Length());
	unsigned char* pDecoded = new unsigned char[length + 1];
	TUUEncoder::UUDecode(reinterpret_cast<unsigned char*>(const_cast<char*>(*value)),
		value.Length(), pDecoded, &length);
	pDecoded[length] = '\0';
	SetDataValue(TString(reinterpret_cast<const char*>(pDecoded)));
	delete[] pDecoded;
}
// Returns 10, the image number for passwords.
int TOption_Password::GetImageIndex() // FUNCTION: SHH 0x10ca71c0
{
	return 10;
}
// Shows a password field with the current password.
bool TOption_Password::ModifyBegin(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca71d0
{
	pHandler->ShowPassword(*Data());
	return false;
}
// Takes over the password from the password field.
void TOption_Password::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca7280
{
	Data() = pHandler->GetPassword();
}
// Makes a file option for "syt" image files in the given folder.
TOption_Image::TOption_Image(TString path) : TOption_File("syt", "SYT Image files (*.syt)|*.syt|All files (*.*)|*.*||", path) // FUNCTION: SHH 0x10ca7330
{
	m_bUseRelativePath = true;
	m_bChanged = false;
}
// Returns an image option for the same folder.
TOption* TOption_Image::NewOption() // FUNCTION: SHH 0x10ca73f0
{
	return new TOption_Image(m_path);
}
// Returns 12, the image number for image files.
int TOption_Image::GetImageIndex() // FUNCTION: SHH 0x10ca7480
{
	return 12;
}
// Sets the image by name; if a path is given, its folders and extension are removed.
void TOption_Image::SetDataValue(TString value) // FUNCTION: SHH 0x10ca7490
{
	value.Path_GetName();
	Data() = value;
}
// Shows the file dialog in its image mode.
bool TOption_Image::ModifyBegin(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca7530
{
	pHandler->ShowFile(Data(), m_nFlags, m_extension, m_path, m_filter, m_strDescription, true, m_bChanged);
	return false;
}
// Starts a group that also has a value, chosen from a list of strings.
TOption_FilterGroupPush::TOption_FilterGroupPush(TArray<TString>& aDropStringArray) : TOption_DropList(aDropStringArray) // FUNCTION: SHH 0x10ca75c0
{
}
// Returns a group option with the same choices that is not linked to a variable yet.
TOption* TOption_FilterGroupPush::NewOption() // FUNCTION: SHH 0x10ca75f0
{
	return new TOption_FilterGroupPush(m_aDropStringArray);
}
// Returns 13, the image number for groups with a choice.
int TOption_FilterGroupPush::GetImageIndex() // FUNCTION: SHH 0x10ca7670
{
	return 13;
}
// Returns 1: the options that follow belong to this group and are one level deeper.
int TOption_FilterGroupPush::BranchLevel() // FUNCTION: SHH 0x10ca7680
{
	return 1;
}
// Returns true, because this drop-down list also starts a group.
bool TOption_FilterGroupPush::IsOptionAGroup() // FUNCTION: SHH 0x10ca7690
{
	return true;
}
// Starts a group that also has a value: the position of an entry in a list.
TOption_IntFilterGroupPush::TOption_IntFilterGroupPush(TArray<TString>& aDropStringArray) : TOption_IntDropList(aDropStringArray) // FUNCTION: SHH 0x10ca76a0
{
}
// Returns a group option with the same entries that is not linked to an integer yet.
TOption* TOption_IntFilterGroupPush::NewOption() // FUNCTION: SHH 0x10ca76d0
{
	return new TOption_IntFilterGroupPush(m_aDropStringArray);
}
// Returns 13, the same image number as for groups with a string value.
int TOption_IntFilterGroupPush::GetImageIndex() // FUNCTION: SHH 0x10ca7750
{
	return 13;
}
// Returns 1: the options that follow are inside this group, one level deeper.
int TOption_IntFilterGroupPush::BranchLevel() // FUNCTION: SHH 0x10ca7760
{
	return 1;
}
// Returns true, because choosing a position here also starts a group.
bool TOption_IntFilterGroupPush::IsOptionAGroup() // FUNCTION: SHH 0x10ca7770
{
	return true;
}
// Sets which bits of the linked variable the option switches.
TOption_FlagBit::TOption_FlagBit(unsigned int mask) // FUNCTION: SHH 0x10ca7780
{
	m_mask = mask;
}
// Returns "On" if at least one of the option's bits is set, otherwise "Off".
TString TOption_FlagBit::GetDataValue() const // FUNCTION: SHH 0x10ca77c0
{
	return TString((Data() & m_mask) ? "On" : "Off");
}
// Sets the option's bits for "On" or "1". Any other text clears them, including "true".
void TOption_FlagBit::SetDataValue(TString value) // FUNCTION: SHH 0x10ca7850
{
	bool bOn = value == "On" || value == "1";
	if (bOn)
	{
		Data() |= m_mask;
	}
	else
	{
		Data() &= ~m_mask;
	}
}
// Returns an option for the same bits that is not linked to a variable yet.
TOption* TOption_FlagBit::NewOption() // FUNCTION: SHH 0x10ca7980
{
	return new TOption_FlagBit(m_mask);
}
// Returns 2, the same image number as for true/false options.
int TOption_FlagBit::GetImageIndex() // FUNCTION: SHH 0x10ca7a00
{
	return 2;
}
// Returns "{true or false}", although the value is written as "On" or "Off".
TString TOption_FlagBit::GetConstraints() const // FUNCTION: SHH 0x10ca7a10
{
	return TString("{true or false}");
}
// Shows a list with On and Off if merged values differ. Else returns true, and ModifyEnd() flips the bits.
bool TOption_FlagBit::ModifyBegin(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca7a40
{
	bool bModify = true;
	if (m_bMultipleValue)
	{
		TArray<TString> aStrings;
		aStrings.Add("On");
		aStrings.Add("Off");
		pHandler->ShowCombo(aStrings, "* Values");
		bModify = false;
	}
	return bModify;
}
// Takes the entry chosen from the list if merged values differed; otherwise flips the option's bits.
void TOption_FlagBit::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca7b30
{
	if (m_bMultipleValue)
	{
		SetDataValue(pHandler->GetComboString());
	}
	else
	{
		bool bSet = (Data() & m_mask) > 0;
		if (bSet)
		{
			Data() &= ~m_mask;
		}
		else
		{
			Data() |= m_mask;
		}
	}
}
// Nothing to set up; the linked range is set by the option list.
TOption_AspectRatio::TOption_AspectRatio() // FUNCTION: SHH 0x10ca7c80
{
}
// Returns the smallest and largest aspect ratio as text with two decimals.
TString TOption_AspectRatio::GetDataValue() const // FUNCTION: SHH 0x10ca7cf0
{
	return TString("Min: %0.2f, Max: %0.2f", Data().m_fMinimum, Data().m_fMaximum);
}
// Reads the smallest and largest aspect ratio. A part that is missing keeps its old value.
void TOption_AspectRatio::SetDataValue(TString value) // FUNCTION: SHH 0x10ca7dc0
{
	sscanf(*value, "Min: %f, Max: %f", &Data().m_fMinimum, &Data().m_fMaximum);
}
// Returns an empty option for a range of aspect ratios.
TOption* TOption_AspectRatio::NewOption() // FUNCTION: SHH 0x10ca7ea0
{
	return new TOption_AspectRatio;
}
// Returns 16, the image number for aspect ratios.
int TOption_AspectRatio::GetImageIndex() // FUNCTION: SHH 0x10ca7f20
{
	return 16;
}
// Asks the editor for a new range of aspect ratios and stores it.
void TOption_AspectRatio::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca7f30
{
	Data() = pHandler->GetAspectRatio(Data());
}
// Starts without limits for the offset.
TOption_SpinOffset::TOption_SpinOffset() // FUNCTION: SHH 0x10ca7fe0
{
	m_pMin = 0;
	m_pMax = 0;
}
// Returns the X and Y offset as text with two decimals. Z is left out.
TString TOption_SpinOffset::GetDataValue() const // FUNCTION: SHH 0x10ca8030
{
	return TString("X: %0.2f, Y: %0.2f", Data().x, Data().y);
}
// Reads the X and Y offset from the text. Z does not change.
void TOption_SpinOffset::SetDataValue(TString value) // FUNCTION: SHH 0x10ca8100
{
	sscanf(*value, "X: %f, Y: %f", &Data().x, &Data().y);
}
// Returns an empty offset option. The limits of this one are not copied.
TOption* TOption_SpinOffset::NewOption() // FUNCTION: SHH 0x10ca81e0
{
	return new TOption_SpinOffset;
}
// Returns 17, the image number for spin offsets.
int TOption_SpinOffset::GetImageIndex() // FUNCTION: SHH 0x10ca8260
{
	return 17;
}
// Asks the editor for a new offset within the limits, if there are any.
void TOption_SpinOffset::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca8270
{
	Data() = pHandler->GetSpinOffset(Data(), m_pMin, m_pMax);
}
// Starts without a gradient; the option list sets the pointers to one.
TOption_ColorGradient::TOption_ColorGradient() // FUNCTION: SHH 0x10ca8340
{
	m_pEnabled = 0;
	m_pDefaults = 0;
	m_pColorCount = 0;
	m_pColors = 0;
}
// Always returns "[Color Table]", because the colors cannot be written as text.
TString TOption_ColorGradient::GetDataValue() const // FUNCTION: SHH 0x10ca83a0
{
	return TString("[Color Table]");
}
// Does nothing, because a gradient cannot be read from text.
void TOption_ColorGradient::SetDataValue(TString value) // FUNCTION: SHH 0x10ca83d0
{
}
// Returns an empty gradient option. The pointers to the colors are not copied.
TOption* TOption_ColorGradient::NewOption() // FUNCTION: SHH 0x10ca83f0
{
	return new TOption_ColorGradient;
}
// Returns 15, the image number for color gradients.
int TOption_ColorGradient::GetImageIndex() // FUNCTION: SHH 0x10ca8470
{
	return 15;
}
// Shows the gradient editor, which gets pointers to the colors so that it can change them directly.
void TOption_ColorGradient::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca8480
{
	pHandler->ShowColorGradient(m_pColors, m_pColorCount, m_pEnabled, m_pDefaults);
}

// FUNCTION: SHH 0x10caa1d0 ??_GTOption@@UAEPAXI@Z

// FUNCTION: SHH 0x10caa310 ??_GTOption_Integer@@UAEPAXI@Z
// FUNCTION: SHH 0x10caa450 ??_ETOption_Float@@UAEPAXI@Z
// FUNCTION: SHH 0x10caa5f0 ??_GTOption_Double@@UAEPAXI@Z
// FUNCTION: SHH 0x10caa7f0 ??_GTOption_DropList@@UAEPAXI@Z
// FUNCTION: SHH 0x10caa9b0 ??_ETOption_IntDropList@@UAEPAXI@Z
// FUNCTION: SHH 0x10caab30 ??_ETOption_NamedValueDropList@@UAEPAXI@Z
// FUNCTION: SHH 0x10caacf0 ??_ETOption_File@@UAEPAXI@Z
// FUNCTION: SHH 0x10caaed0 ??_ETOption_Image@@UAEPAXI@Z
// FUNCTION: SHH 0x10cab010 ??_GTOption_FilterGroupPush@@UAEPAXI@Z
// FUNCTION: SHH 0x10cab1b0 ??_GTOption_IntFilterGroupPush@@UAEPAXI@Z
// FUNCTION: SHH 0x10cab330 ??_ETOption_FlagBit@@UAEPAXI@Z
// FUNCTION: SHH 0x10cab470 ??_GTOption_AspectRatio@@UAEPAXI@Z
// FUNCTION: SHH 0x10cab5b0 ??_ETOption_SpinOffset@@UAEPAXI@Z
// FUNCTION: SHH 0x10cab6f0 ??_GTOption_ColorGradient@@UAEPAXI@Z
// FUNCTION: SHH 0x10cab730 ?Duplicate@?$TOption_Data@H@@UAEPAUTOption@@XZ
// FUNCTION: SHH 0x10cab7d0 ?IsOptionAData@?$TOption_Data@H@@UAE_NXZ
// FUNCTION: SHH 0x10cab7e0 ?UseTempData@?$TOption_Data@H@@MAEXXZ
// FUNCTION: SHH 0x10cab810 ?IsTempData@?$TOption_Data@H@@MAE_NXZ
// FUNCTION: SHH 0x10cab840 ?Duplicate@?$TOption_Data@M@@UAEPAUTOption@@XZ
// FUNCTION: SHH 0x10cab8e0 ?IsOptionAData@?$TOption_Data@M@@UAE_NXZ
// FUNCTION: SHH 0x10cab8f0 ?UseTempData@?$TOption_Data@M@@MAEXXZ
// FUNCTION: SHH 0x10cab920 ?IsTempData@?$TOption_Data@M@@MAE_NXZ
// FUNCTION: SHH 0x10cab950 ?Duplicate@?$TOption_Data@N@@UAEPAUTOption@@XZ
// FUNCTION: SHH 0x10cab9f0 ?IsOptionAData@?$TOption_Data@N@@UAE_NXZ
// FUNCTION: SHH 0x10caba00 ?UseTempData@?$TOption_Data@N@@MAEXXZ
// FUNCTION: SHH 0x10caba30 ?IsTempData@?$TOption_Data@N@@MAE_NXZ
// FUNCTION: SHH 0x10caba60 ?Duplicate@?$TOption_Data@I@@UAEPAUTOption@@XZ
// FUNCTION: SHH 0x10cabb00 ?IsOptionAData@?$TOption_Data@I@@UAE_NXZ
// FUNCTION: SHH 0x10cabb10 ?UseTempData@?$TOption_Data@I@@MAEXXZ
// FUNCTION: SHH 0x10cabb40 ?IsTempData@?$TOption_Data@I@@MAE_NXZ
// FUNCTION: SHH 0x10cabb70 ?Duplicate@?$TOption_Data@UTMinMax@@@@UAEPAUTOption@@XZ
// FUNCTION: SHH 0x10cabc10 ?IsOptionAData@?$TOption_Data@UTMinMax@@@@UAE_NXZ
// FUNCTION: SHH 0x10cabc20 ?UseTempData@?$TOption_Data@UTMinMax@@@@MAEXXZ
// FUNCTION: SHH 0x10cabc60 ?IsTempData@?$TOption_Data@UTMinMax@@@@MAE_NXZ
// FUNCTION: SHH 0x10cabc90 ?Duplicate@?$TOption_Data@UTVector@@@@UAEPAUTOption@@XZ
// FUNCTION: SHH 0x10cabd30 ?IsOptionAData@?$TOption_Data@UTVector@@@@UAE_NXZ
// FUNCTION: SHH 0x10cabd40 ?UseTempData@?$TOption_Data@UTVector@@@@MAEXXZ
// FUNCTION: SHH 0x10cabd90 ?IsTempData@?$TOption_Data@UTVector@@@@MAE_NXZ
// FUNCTION: SHH 0x10cabdc0 ??_G?$TOption_Data@H@@UAEPAXI@Z
// FUNCTION: SHH 0x10cabe00 ??_G?$TOption_Data@M@@UAEPAXI@Z
// FUNCTION: SHH 0x10cabe40 ??_E?$TOption_Data@N@@UAEPAXI@Z
// FUNCTION: SHH 0x10cabe80 ??_E?$TOption_Data@I@@UAEPAXI@Z
// FUNCTION: SHH 0x10cabec0 ??_G?$TOption_Data@UTMinMax@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10cabf00 ??_G?$TOption_Data@UTVector@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10caa4d0 ??1?$TOption_Data@M@@UAE@XZ
// FUNCTION: SHH 0x10caa670 ??1?$TOption_Data@N@@UAE@XZ
// FUNCTION: SHH 0x10caa790 ??1?$TOption_Data@UTString@@@@UAE@XZ
// FUNCTION: SHH 0x10caa990 ??1?$TOption_Data@H@@UAE@XZ
// FUNCTION: SHH 0x10caabd0 ??1?$TOption_Data@I@@UAE@XZ
// FUNCTION: SHH 0x10caad30 ??1TOption_File@@UAE@XZ



