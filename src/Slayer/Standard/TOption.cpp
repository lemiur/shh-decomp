// TOption.cpp -- Values and display behavior for editor options.
#include <.\TOption.h>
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

TString TOption::GetDisplayValue() const // FUNCTION: SHH 0x10ca11b0
{
	return GetDataValue();
}

TString TOption::GetName() const // FUNCTION: SHH 0x10ca11f0
{
	return IsMultipleValue() ? TString("* Values") : GetDisplayValue();
}

TString TOption::GetValue() const // FUNCTION: SHH 0x10ca12f0
{
	return IsMultipleValue() ? TString("* Values") : GetDataValue();
}

void TOption::SetValue(TString value) // FUNCTION: SHH 0x10ca13f0
{
	SetDataValue(value);
}

bool TOption::IsMultipleValue() const // FUNCTION: SHH 0x10ca1460
{
	return m_bMultipleValue;
}

void TOption::SetMultipleValue(bool bMultipleValue) // FUNCTION: SHH 0x10ca1480
{
	m_bMultipleValue = bMultipleValue;
}

void TOption::InitData() // FUNCTION: SHH 0x10ca14a0
{
	if (m_nFlags & OPTION_FLAG_USETEMPDATA)
	{
		UseTempData();
	}
}

void TOption::UseTempData() // FUNCTION: SHH 0x10ca14d0
{
}

bool TOption::IsTempData() // FUNCTION: SHH 0x10ca14e0
{
	return false;
}

TString TOption::GetSerializeValue() // FUNCTION: SHH 0x10ca14f0
{
	return GetDataValue();
}

void TOption::SetSerializeValue(TString value) // FUNCTION: SHH 0x10ca1530
{
	SetDataValue(value);
}

int TOption::GetImageIndex() // FUNCTION: SHH 0x10ca15a0
{
	return 0;
}

bool TOption::ModifyBegin(TOptionHandler*) // FUNCTION: SHH 0x10ca15b0
{
	return true;
}

void TOption::ModifyEnd(TOptionHandler*) // FUNCTION: SHH 0x10ca15c0
{
}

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

int TOption::BranchLevel() // FUNCTION: SHH 0x10ca16e0
{
	return 0;
}

TString TOption::GetDefault() const // FUNCTION: SHH 0x10ca16f0
{
	return m_strDefault;
}

void TOption::ResetDefault() // FUNCTION: SHH 0x10ca1730
{
	m_strDefault = GetDataValue();
}

bool TOption::IsSameAsDefault() const // STUB: SHH 0x10ca17a0 // Recover comparison temporary lifetimes and cleanup.
{
	bool bSame = GetDataValue() == GetDefault();
	return bSame;
}

void TOption::SetToDefault() // FUNCTION: SHH 0x10ca1860
{
	SetDataValue(GetDefault());
}

TString TOption::GetConstraints() const // FUNCTION: SHH 0x10ca18a0
{
	return TString("{ }");
}

TString TOption::GetHelpText() // FUNCTION: SHH 0x10ca18d0
{
	return m_strHelpText;
}

TOption* TOption::SetHelpText(TString helpText) // FUNCTION: SHH 0x10ca1910
{
	m_strHelpText = helpText;
	return this;
}

bool TOption::IsOptionHighlighted() // FUNCTION: SHH 0x10ca1970
{
	return m_nFlags & OPTION_HIGHLIGHTED;
}

bool TOption::IsOptionReadOnly() // FUNCTION: SHH 0x10ca1990
{
	return (m_nFlags & OPTION_READ_ONLY) ? true : false;
}

bool TOption::IsOptionANumber() // FUNCTION: SHH 0x10ca19b0
{
	return false;
}

bool TOption::IsOptionAGroup() // FUNCTION: SHH 0x10ca19c0
{
	return false;
}

bool TOption::IsOptionAData() // FUNCTION: SHH 0x10ca19d0
{
	return false;
}

bool TOption::IsOptionAModulator() // FUNCTION: SHH 0x10ca19e0
{
	return m_nFlags & OPTION_MODULATOR;
}

unsigned int TOption::GetOptionData() // FUNCTION: SHH 0x10ca1a00
{
	return m_nOptionData;
}

void TOption::SetOptionData(unsigned int data) // FUNCTION: SHH 0x10ca1a20
{
	m_nOptionData = data;
}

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

TString TOption_GroupPush::GetDataValue() const // FUNCTION: SHH 0x10ca1ac0
{
	return m_strDescription;
}

void TOption_GroupPush::SetDataValue(TString) // FUNCTION: SHH 0x10ca1b00
{
}

TOption* TOption_GroupPush::NewOption() // FUNCTION: SHH 0x10ca1b20
{
	return new TOption_GroupPush;
}

int TOption_GroupPush::GetImageIndex() // FUNCTION: SHH 0x10ca1ba0
{
	return 1;
}

int TOption_GroupPush::BranchLevel() // FUNCTION: SHH 0x10ca1bb0
{
	return 1;
}

bool TOption_GroupPush::IsOptionAGroup() // FUNCTION: SHH 0x10ca1bc0
{
	return true;
}

TString TOption_GroupPop::GetDataValue() const // FUNCTION: SHH 0x10ca1bd0
{
	return m_strDescription;
}

void TOption_GroupPop::SetDataValue(TString) // FUNCTION: SHH 0x10ca1c10
{
}

TOption* TOption_GroupPop::NewOption() // FUNCTION: SHH 0x10ca1c30
{
	return new TOption_GroupPop;
}

int TOption_GroupPop::GetImageIndex() // FUNCTION: SHH 0x10ca1cb0
{
	return 1;
}

int TOption_GroupPop::BranchLevel() // FUNCTION: SHH 0x10ca1cc0
{
	return -1;
}

bool TOption_GroupPop::IsOptionAGroup() // FUNCTION: SHH 0x10ca1cd0
{
	return true;
}

TString TOption_Bool::GetDataValue() const // FUNCTION: SHH 0x10ca1ce0
{
	return TString(Data() ? "true" : "false");
}

void TOption_Bool::SetDataValue(TString value) // FUNCTION: SHH 0x10ca1d70
{
	Data() = value == "true" || value == "1";
}

TOption* TOption_Bool::NewOption() // FUNCTION: SHH 0x10ca1e30
{
	return new TOption_Bool;
}

int TOption_Bool::GetImageIndex() // FUNCTION: SHH 0x10ca1ed0
{
	return 2;
}

TString TOption_Bool::GetConstraints() const // FUNCTION: SHH 0x10ca1ee0
{
	return TString("{true or false}");
}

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

TOption_Integer::TOption_Integer(int minValue, int maxValue) // FUNCTION: SHH 0x10ca20d0
{
	m_min = minValue;
	m_max = maxValue;
}

TString TOption_Integer::GetDataValue() const // FUNCTION: SHH 0x10ca2120
{
	return TString("%d", Data());
}

void TOption_Integer::SetDataValue(TString value) // FUNCTION: SHH 0x10ca21a0
{
	int& data = Data();
	data = value.ToInt();
}

TOption* TOption_Integer::NewOption() // FUNCTION: SHH 0x10ca2230
{
	return new TOption_Integer(m_min, m_max);
}

int TOption_Integer::GetImageIndex() // FUNCTION: SHH 0x10ca22c0
{
	return 3;
}

TString TOption_Integer::GetConstraints() const // FUNCTION: SHH 0x10ca22d0
{
	return TString("Range {%d ... %d}", m_min, m_max);
}

bool TOption_Integer::IsOptionANumber() // FUNCTION: SHH 0x10ca2320
{
	return true;
}

bool TOption_Integer::ModifyBegin(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca2330
{
	pHandler->ShowNumeric(unk10, Data(), m_min, m_max, "%0.0f");
	return false;
}

void TOption_Integer::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca23c0
{
	Data() = pHandler->GetNumeric(unk10, Data(), m_min, m_max);
}

TOption_Float::TOption_Float(TString format, float minValue, float maxValue) // FUNCTION: SHH 0x10ca2490
{
	m_format = format;
	m_min = minValue;
	m_max = maxValue;
}

TString TOption_Float::GetDataValue() const // FUNCTION: SHH 0x10ca2540
{
	TString result;
	result.Set(*m_format, Data());
	return result;
}

void TOption_Float::SetDataValue(TString value) // FUNCTION: SHH 0x10ca2610
{
	Data() = static_cast<float>(atof(*value));
}

TOption* TOption_Float::NewOption() // FUNCTION: SHH 0x10ca26b0
{
	return new TOption_Float(m_format, m_min, m_max);
}

int TOption_Float::GetImageIndex() // FUNCTION: SHH 0x10ca2760
{
	return 4;
}

TString TOption_Float::GetConstraints() const // FUNCTION: SHH 0x10ca2770
{
	TString result;
	TString rangeFormat("Range (%s ... %s)", *m_format, *m_format);
	result.Set(*rangeFormat, m_min, m_max);
	return result;
}

bool TOption_Float::IsOptionANumber() // FUNCTION: SHH 0x10ca2850
{
	return true;
}

bool TOption_Float::ModifyBegin(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca2860
{
	pHandler->ShowNumeric(unk10, Data(), m_min, m_max, *m_format);
	return false;
}

void TOption_Float::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca28f0
{
	Data() = pHandler->GetNumeric(unk10, Data(), m_min, m_max);
}

TOption_Double::TOption_Double(TString format, double minValue, double maxValue) // FUNCTION: SHH 0x10ca29b0
{
	m_format = format;
	m_min = minValue;
	m_max = maxValue;
}

TString TOption_Double::GetDataValue() const // FUNCTION: SHH 0x10ca2a60
{
	TString result;
	result.Set(*m_format, Data());
	return result;
}

void TOption_Double::SetDataValue(TString value) // FUNCTION: SHH 0x10ca2b30
{
	Data() = atof(*value);
}

TOption* TOption_Double::NewOption() // FUNCTION: SHH 0x10ca2bd0
{
	return new TOption_Double(m_format, m_min, m_max);
}

int TOption_Double::GetImageIndex() // FUNCTION: SHH 0x10ca2c80
{
	return 4;
}

TString TOption_Double::GetConstraints() const // FUNCTION: SHH 0x10ca2c90
{
	TString result;
	TString rangeFormat("Range (%s ... %s)", *m_format, *m_format);
	result.Set(*rangeFormat, m_min, m_max);
	return result;
}

bool TOption_Double::IsOptionANumber() // FUNCTION: SHH 0x10ca2d60
{
	return true;
}

bool TOption_Double::ModifyBegin(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca2d70
{
	pHandler->ShowNumeric(unk10, Data(), m_min, m_max, *m_format);
	return false;
}

void TOption_Double::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca2e10
{
	Data() = pHandler->GetNumeric(unk10, Data(), m_min, m_max);
}

TString TOption_Color::GetDataValue() const // STUB: SHH 0x10ca2ee0 // Recover the variadic color component evaluation.
{
	return TString("r: %d, g: %d, b: %d", Data().r, Data().g, Data().b);
}

void TOption_Color::SetDataValue(TString value) // STUB: SHH 0x10ca2ff0 // Resolve channel local placement and the inlined color store.
{
	int r = 0;
	int g = 0;
	int b = 0;
	sscanf(*value, "r: %d, g: %d, b: %d", &r, &g, &b);
	Data().Set(r, g, b);
}

TOption* TOption_Color::NewOption() // FUNCTION: SHH 0x10ca30e0
{
	return new TOption_Color;
}

int TOption_Color::GetImageIndex() // FUNCTION: SHH 0x10ca3180
{
	return 5;
}

void TOption_Color::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca3190
{
	Data() = pHandler->GetColor(Data(), 0);
}

TString TOption_RGB::GetDataValue() const // FUNCTION: SHH 0x10ca3240
{
	return TString("r: %0.3f, g: %0.3f, b: %0.3f", Data().r, Data().g, Data().b);
}

void TOption_RGB::SetDataValue(TString value) // FUNCTION: SHH 0x10ca3360
{
	sscanf(*value, "r: %f, g: %f, b: %f", &Data().r, &Data().g, &Data().b);
}

TOption* TOption_RGB::NewOption() // FUNCTION: SHH 0x10ca3480
{
	return new TOption_RGB;
}

int TOption_RGB::GetImageIndex() // FUNCTION: SHH 0x10ca3500
{
	return 5;
}

void TOption_RGB::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca3510
{
	Data() = pHandler->GetRGB(Data(), 0);
}

TString TOption_RGBA::GetDataValue() const // FUNCTION: SHH 0x10ca35c0
{
	return TString("r: %0.3f, g: %0.3f, b: %0.3f, a: %0.3f", Data().r, Data().g, Data().b, Data().a);
}

void TOption_RGBA::SetDataValue(TString value) // FUNCTION: SHH 0x10ca3720
{
	sscanf(*value, "r: %f, g: %f, b: %f, a: %f", &Data().r, &Data().g, &Data().b, &Data().a);
}

TOption* TOption_RGBA::NewOption() // FUNCTION: SHH 0x10ca3880
{
	return new TOption_RGBA;
}

int TOption_RGBA::GetImageIndex() // FUNCTION: SHH 0x10ca3920
{
	return 5;
}

void TOption_RGBA::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca3930
{
	Data() = pHandler->GetRGBA(Data());
}

TString TOption_RGBI::GetDataValue() const // FUNCTION: SHH 0x10ca39f0
{
	return TString("r: %0.3f, g: %0.3f, b: %0.3f, i: %0.3f", Data().r, Data().g, Data().b, Data().a);
}

void TOption_RGBI::SetDataValue(TString value) // FUNCTION: SHH 0x10ca3b50
{
	sscanf(*value, "r: %f, g: %f, b: %f, i: %f", &Data().r, &Data().g, &Data().b, &Data().a);
}

TOption* TOption_RGBI::NewOption() // FUNCTION: SHH 0x10ca3cb0
{
	return new TOption_RGBI;
}

int TOption_RGBI::GetImageIndex() // FUNCTION: SHH 0x10ca3d50
{
	return 5;
}

void TOption_RGBI::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca3d60
{
	Data() = pHandler->GetRGBI(Data());
}

TString TOption_RGBAI::GetDataValue() const // FUNCTION: SHH 0x10ca3e20
{
	return TString("r: %0.3f, g: %0.3f, b: %0.3f, a: %0.3f, i: %0.3f", Data().r, Data().g, Data().b, Data().a, Data().i);
}

void TOption_RGBAI::SetDataValue(TString value) // FUNCTION: SHH 0x10ca3fd0
{
	sscanf(*value, "r: %f, g: %f, b: %f, a: %f, i: %f", &Data().r, &Data().g, &Data().b, &Data().a, &Data().i);
}

TOption* TOption_RGBAI::NewOption() // FUNCTION: SHH 0x10ca4170
{
	return new TOption_RGBAI;
}

int TOption_RGBAI::GetImageIndex() // FUNCTION: SHH 0x10ca4210
{
	return 5;
}

void TOption_RGBAI::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca4220
{
	Data() = pHandler->GetRGBAI(Data());
}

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

void TOption_StringArray::SetDataValue(TString value) // FUNCTION: SHH 0x10ca4480
{
	Data().Clear();
	Data().Add(value);
}

TOption* TOption_StringArray::NewOption() // FUNCTION: SHH 0x10ca4550
{
	return new TOption_StringArray;
}

int TOption_StringArray::GetImageIndex() // FUNCTION: SHH 0x10ca4600
{
	return 11;
}

void TOption_StringArray::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca4610
{
	Data() = pHandler->GetStringArray(Data());
}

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

void TOption_IDStringArray::SetDataValue(TString value) // FUNCTION: SHH 0x10ca4c50
{
	Data().Clear();
	Data().Add(TIDString(value));
}

TOption* TOption_IDStringArray::NewOption() // FUNCTION: SHH 0x10ca4d50
{
	return new TOption_IDStringArray;
}

int TOption_IDStringArray::GetImageIndex() // FUNCTION: SHH 0x10ca4e00
{
	return 14;
}

void TOption_IDStringArray::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca4e10
{
	Data() = pHandler->GetIDStringArray(Data());
}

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

TString TOption_String::GetDataValue() const // FUNCTION: SHH 0x10ca5310
{
	return Data();
}

void TOption_String::SetDataValue(TString value) // FUNCTION: SHH 0x10ca5380
{
	Data() = value;
}

TOption* TOption_String::NewOption() // FUNCTION: SHH 0x10ca5410
{
	return new TOption_String;
}

int TOption_String::GetImageIndex() // FUNCTION: SHH 0x10ca54c0
{
	return 6;
}

bool TOption_String::ModifyBegin(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca54d0
{
	pHandler->ShowString(Data());
	return false;
}

void TOption_String::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca5530
{
	Data() = pHandler->GetString();
}

TString TOption_IDString::GetDataValue() const // FUNCTION: SHH 0x10ca55e0
{
	return Data().ToString();
}

void TOption_IDString::SetDataValue(TString value) // FUNCTION: SHH 0x10ca5650
{
	Data() = TIDString(value);
}

TOption* TOption_IDString::NewOption() // FUNCTION: SHH 0x10ca5700
{
	return new TOption_IDString;
}

int TOption_IDString::GetImageIndex() // FUNCTION: SHH 0x10ca57b0
{
	return 6;
}

bool TOption_IDString::ModifyBegin(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca57c0
{
	pHandler->ShowIDString(Data());
	return false;
}

void TOption_IDString::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca5820
{
	Data() = pHandler->GetIDString();
}

TOption_DropList::TOption_DropList(TArray<TString>& aDropStringArray) // FUNCTION: SHH 0x10ca58d0
{
	m_aDropStringArray = aDropStringArray;
}

TString TOption_DropList::GetDataValue() const // FUNCTION: SHH 0x10ca5970
{
	return Data();
}

void TOption_DropList::SetDataValue(TString value) // FUNCTION: SHH 0x10ca59e0
{
	Data() = value;
}

TOption* TOption_DropList::NewOption() // FUNCTION: SHH 0x10ca5a70
{
	return new TOption_DropList(m_aDropStringArray);
}

int TOption_DropList::GetImageIndex() // FUNCTION: SHH 0x10ca5af0
{
	return 7;
}

bool TOption_DropList::ModifyBegin(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca5b00
{
	pHandler->ShowCombo(m_aDropStringArray, *Data());
	return false;
}

void TOption_DropList::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca5bb0
{
	Data() = pHandler->GetComboString();
}

TOption_IntDropList::TOption_IntDropList(TArray<TString>& aDropStringArray) // FUNCTION: SHH 0x10ca5c60
{
	m_aDropStringArray = aDropStringArray;
}

TString TOption_IntDropList::GetDataValue() const // FUNCTION: SHH 0x10ca5ce0
{
	return m_aDropStringArray[Data()];
}

void TOption_IntDropList::SetDataValue(TString value) // STUB: SHH 0x10ca5d70 // Resolve lookup loop local placement.
{
	Data() = 0;
	for (int i = 0, nLength = m_aDropStringArray.Length(); i < nLength; ++i)
	{
		if (value == m_aDropStringArray[i])
		{
			Data() = i;
			break;
		}
	}
}

TOption* TOption_IntDropList::NewOption() // FUNCTION: SHH 0x10ca5ec0
{
	return new TOption_IntDropList(m_aDropStringArray);
}

int TOption_IntDropList::GetImageIndex() // FUNCTION: SHH 0x10ca5f40
{
	return 7;
}

bool TOption_IntDropList::ModifyBegin(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca5f50
{
	pHandler->ShowCombo(m_aDropStringArray, *m_aDropStringArray[Data()]);
	return false;
}

void TOption_IntDropList::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca6020
{
	Data() = pHandler->GetComboIndex();
}
































































































































































TOption_NamedValueDropList::TOption_NamedValueDropList(const TArray<TString>& aDropStringArray, const TArray<unsigned int>& aValueArray) // FUNCTION: SHH 0x10ca6080
{
	ASSERT(aValueArray.Length() == aDropStringArray.Length());
	if (aValueArray.Length() == aDropStringArray.Length())
	{
		m_aDropStringArray = aDropStringArray;
		m_aValueArray = aValueArray;
	}
}

TString TOption_NamedValueDropList::GetDataValue() const // FUNCTION: SHH 0x10ca6180
{
	return TString("%d", Data());
}

void TOption_NamedValueDropList::SetDataValue(TString value) // STUB: SHH 0x10ca6200 // Resolve lookup loop local placement.
{
	Data() = 0;
	for (int i = 0, nLength = m_aDropStringArray.Length(); i < nLength; ++i)
	{
		if (value == m_aDropStringArray[i])
		{
			Data() = m_aValueArray[i];
			break;
		}
	}
}

TString TOption_NamedValueDropList::GetDisplayValue() const // STUB: SHH 0x10ca6370 // Resolve display lookup loop local placement and return construction.
{
	for (int i = 0; i < m_aValueArray.Length(); ++i)
	{
		if (Data() == m_aValueArray[i])
		{
			return m_aDropStringArray[i];
		}
	}
	return TString();
}

TOption* TOption_NamedValueDropList::NewOption() // FUNCTION: SHH 0x10ca6450
{
	return new TOption_NamedValueDropList(m_aDropStringArray, m_aValueArray);
}

int TOption_NamedValueDropList::GetImageIndex() // FUNCTION: SHH 0x10ca64e0
{
	return 7;
}

bool TOption_NamedValueDropList::ModifyBegin(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca64f0
{
	pHandler->ShowNamedValueCombo(m_aDropStringArray, m_aValueArray, Data());
	return false;
}

void TOption_NamedValueDropList::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca6560
{
	Data() = pHandler->GetComboValue();
}

TOption_File::TOption_File(TString extension, TString filter, TString path) // FUNCTION: SHH 0x10ca65c0
{
	m_path = path;
	m_extension = extension;
	m_filter = filter;
}

TString TOption_File::GetDataValue() const // FUNCTION: SHH 0x10ca66b0
{
	return Data();
}

void TOption_File::SetDataValue(TString value) // FUNCTION: SHH 0x10ca6720
{
	Data() = value;
}

TOption* TOption_File::NewOption() // FUNCTION: SHH 0x10ca67b0
{
	return new TOption_File(m_extension, m_filter, m_path);
}

int TOption_File::GetImageIndex() // FUNCTION: SHH 0x10ca6890
{
	return 8;
}

bool TOption_File::ModifyBegin(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca68a0
{
	pHandler->ShowFile(Data(), m_nFlags, m_extension, m_path, m_filter, m_strDescription, false, false);
	return false;
}

void TOption_File::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca6930
{
	Data() = pHandler->GetFile();
}

TString TOption_Folder::GetDataValue() const // FUNCTION: SHH 0x10ca69e0
{
	return Data();
}

void TOption_Folder::SetDataValue(TString value) // FUNCTION: SHH 0x10ca6a50
{
	Data() = value;
}

TOption* TOption_Folder::NewOption() // FUNCTION: SHH 0x10ca6ae0
{
	return new TOption_Folder;
}

int TOption_Folder::GetImageIndex() // FUNCTION: SHH 0x10ca6b90
{
	return 9;
}

bool TOption_Folder::ModifyBegin(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca6ba0
{
	pHandler->ShowFolder(Data(), m_strDescription);
	return false;
}

void TOption_Folder::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca6c10
{
	Data() = pHandler->GetFolder();
}

TString TOption_Password::GetDataValue() const // FUNCTION: SHH 0x10ca6cc0
{
	return Data();
}

void TOption_Password::SetDataValue(TString value) // FUNCTION: SHH 0x10ca6d30
{
	Data() = value;
}

TString TOption_Password::GetDisplayValue() const // STUB: SHH 0x10ca6dc0 // Resolve masked string cleanup local placement.
{
	const TString& password = Data();
	TString strDisplay;
	for (int i = 0, count = password.Length(); i < count; ++i)
	{
		strDisplay += "*";
	}
	return strDisplay;
}

TOption* TOption_Password::NewOption() // FUNCTION: SHH 0x10ca6ec0
{
	return new TOption_Password;
}

TString TOption_Password::GetSerializeValue() // STUB: SHH 0x10ca6f70 // Recover encoding buffer and argument temporary lifetimes.
{
	int length = TUUEncoder::UUEncodeGetRequiredLength(GetDataValue().Length());
	char* pBuffer = new char[length + 1];
	TUUEncoder::UUEncode(reinterpret_cast<const unsigned char*>(*GetDataValue()),
		GetDataValue().Length(), pBuffer, &length);
	pBuffer[length] = '\0';
	TString result(pBuffer);
	delete[] pBuffer;
	return result;
}

void TOption_Password::SetSerializeValue(TString value) // STUB: SHH 0x10ca70e0 // Resolve decoding buffer and length local placement.
{
	// The PC decoder sizes the buffer with the encode length.
	int length = TUUEncoder::UUEncodeGetRequiredLength(value.Length());
	unsigned char* pBuffer = new unsigned char[length + 1];
	TUUEncoder::UUDecode(reinterpret_cast<unsigned char*>(const_cast<char*>(*value)),
		value.Length(), pBuffer, &length);
	pBuffer[length] = '\0';
	SetDataValue(TString(reinterpret_cast<const char*>(pBuffer)));
	delete[] pBuffer;
}

int TOption_Password::GetImageIndex() // FUNCTION: SHH 0x10ca71c0
{
	return 10;
}

bool TOption_Password::ModifyBegin(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca71d0
{
	pHandler->ShowPassword(*Data());
	return false;
}

void TOption_Password::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca7280
{
	Data() = pHandler->GetPassword();
}

TOption_Image::TOption_Image(TString path) : TOption_File("syt", "SYT Image files (*.syt)|*.syt|All files (*.*)|*.*||", path) // FUNCTION: SHH 0x10ca7330
{
	m_bUseRelativePath = true;
	m_bChanged = false;
}

TOption* TOption_Image::NewOption() // FUNCTION: SHH 0x10ca73f0
{
	return new TOption_Image(m_path);
}

int TOption_Image::GetImageIndex() // FUNCTION: SHH 0x10ca7480
{
	return 12;
}

void TOption_Image::SetDataValue(TString value) // FUNCTION: SHH 0x10ca7490
{
	value.Path_GetName();
	Data() = value;
}

bool TOption_Image::ModifyBegin(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca7530
{
	pHandler->ShowFile(Data(), m_nFlags, m_extension, m_path, m_filter, m_strDescription, true, m_bChanged);
	return false;
}

TOption_FilterGroupPush::TOption_FilterGroupPush(TArray<TString>& aDropStringArray) : TOption_DropList(aDropStringArray) // FUNCTION: SHH 0x10ca75c0
{
}

TOption* TOption_FilterGroupPush::NewOption() // FUNCTION: SHH 0x10ca75f0
{
	return new TOption_FilterGroupPush(m_aDropStringArray);
}

int TOption_FilterGroupPush::GetImageIndex() // FUNCTION: SHH 0x10ca7670
{
	return 13;
}

int TOption_FilterGroupPush::BranchLevel() // FUNCTION: SHH 0x10ca7680
{
	return 1;
}

bool TOption_FilterGroupPush::IsOptionAGroup() // FUNCTION: SHH 0x10ca7690
{
	return true;
}

TOption_IntFilterGroupPush::TOption_IntFilterGroupPush(TArray<TString>& aDropStringArray) : TOption_IntDropList(aDropStringArray) // FUNCTION: SHH 0x10ca76a0
{
}

TOption* TOption_IntFilterGroupPush::NewOption() // FUNCTION: SHH 0x10ca76d0
{
	return new TOption_IntFilterGroupPush(m_aDropStringArray);
}

int TOption_IntFilterGroupPush::GetImageIndex() // FUNCTION: SHH 0x10ca7750
{
	return 13;
}

int TOption_IntFilterGroupPush::BranchLevel() // FUNCTION: SHH 0x10ca7760
{
	return 1;
}

bool TOption_IntFilterGroupPush::IsOptionAGroup() // FUNCTION: SHH 0x10ca7770
{
	return true;
}

TOption_FlagBit::TOption_FlagBit(unsigned int mask) // FUNCTION: SHH 0x10ca7780
{
	m_mask = mask;
}

TString TOption_FlagBit::GetDataValue() const // FUNCTION: SHH 0x10ca77c0
{
	return TString((Data() & m_mask) ? "On" : "Off");
}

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

TOption* TOption_FlagBit::NewOption() // FUNCTION: SHH 0x10ca7980
{
	return new TOption_FlagBit(m_mask);
}

int TOption_FlagBit::GetImageIndex() // FUNCTION: SHH 0x10ca7a00
{
	return 2;
}

TString TOption_FlagBit::GetConstraints() const // FUNCTION: SHH 0x10ca7a10
{
	return TString("{true or false}");
}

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

TOption_AspectRatio::TOption_AspectRatio() // FUNCTION: SHH 0x10ca7c80
{
}

TString TOption_AspectRatio::GetDataValue() const // FUNCTION: SHH 0x10ca7cf0
{
	return TString("Min: %0.2f, Max: %0.2f", Data().m_fMinimum, Data().m_fMaximum);
}

void TOption_AspectRatio::SetDataValue(TString value) // FUNCTION: SHH 0x10ca7dc0
{
	sscanf(*value, "Min: %f, Max: %f", &Data().m_fMinimum, &Data().m_fMaximum);
}

TOption* TOption_AspectRatio::NewOption() // FUNCTION: SHH 0x10ca7ea0
{
	return new TOption_AspectRatio;
}

int TOption_AspectRatio::GetImageIndex() // FUNCTION: SHH 0x10ca7f20
{
	return 16;
}

void TOption_AspectRatio::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca7f30
{
	Data() = pHandler->GetAspectRatio(Data());
}

TOption_SpinOffset::TOption_SpinOffset() // FUNCTION: SHH 0x10ca7fe0
{
	m_pMin = 0;
	m_pMax = 0;
}

TString TOption_SpinOffset::GetDataValue() const // FUNCTION: SHH 0x10ca8030
{
	return TString("X: %0.2f, Y: %0.2f", Data().x, Data().y);
}

void TOption_SpinOffset::SetDataValue(TString value) // FUNCTION: SHH 0x10ca8100
{
	sscanf(*value, "X: %f, Y: %f", &Data().x, &Data().y);
}

TOption* TOption_SpinOffset::NewOption() // FUNCTION: SHH 0x10ca81e0
{
	return new TOption_SpinOffset;
}

int TOption_SpinOffset::GetImageIndex() // FUNCTION: SHH 0x10ca8260
{
	return 17;
}

void TOption_SpinOffset::ModifyEnd(TOptionHandler* pHandler) // FUNCTION: SHH 0x10ca8270
{
	Data() = pHandler->GetSpinOffset(Data(), m_pMin, m_pMax);
}

TOption_ColorGradient::TOption_ColorGradient() // FUNCTION: SHH 0x10ca8340
{
	m_pEnabled = 0;
	m_pDefaults = 0;
	m_pColorCount = 0;
	m_pColors = 0;
}

TString TOption_ColorGradient::GetDataValue() const // FUNCTION: SHH 0x10ca83a0
{
	return TString("[Color Table]");
}

void TOption_ColorGradient::SetDataValue(TString value) // FUNCTION: SHH 0x10ca83d0
{
}

TOption* TOption_ColorGradient::NewOption() // FUNCTION: SHH 0x10ca83f0
{
	return new TOption_ColorGradient;
}

int TOption_ColorGradient::GetImageIndex() // FUNCTION: SHH 0x10ca8470
{
	return 15;
}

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



