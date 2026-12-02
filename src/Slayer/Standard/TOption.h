#ifndef TOPTION_H
#define TOPTION_H

#include "StdAssert.h"
#include "StdRTTI.h"
#include "StdString.h"
#include "StdColor.h"
#include "StdDynArray.hpp"
#include "StdIDString.hpp"
#include "StdMathVector.h"
#include "TMinMax.h"
class CXMLTree;
struct TOptionHandler;
struct TOptionsList;
enum { OPTION_FLAG_USETEMPDATA = 0x20 };
struct TOption : public TRTTI
{
	TOption();
	virtual ~TOption();
	RTTI_DECLARE_NO_ID(TOption, TRTTI) // FUNCTION: SHH 0x100c3ad0 // FUNCTION: SHH 0x100c3d40 // FUNCTION: SHH 0x100c3d70 // FUNCTION: SHH 0x100c3da0

protected:
	virtual TString GetDataValue() const = 0;
	virtual void SetDataValue(TString value) = 0;
	virtual TOption* NewOption() = 0;
	virtual TString GetDisplayValue() const;

public:
	virtual TString GetName() const;
	virtual TString GetValue() const;
	virtual void SetValue(TString value);
	virtual bool IsMultipleValue() const;
	virtual void SetMultipleValue(bool bMultipleValue);
	virtual void InitData();
	virtual TString GetSerializeValue();
	virtual void SetSerializeValue(TString value);
	virtual int GetImageIndex();
	virtual bool ModifyBegin(TOptionHandler* pHandler);
	virtual void ModifyEnd(TOptionHandler* pHandler);
	virtual CXMLTree* Serialize(CXMLTree* pTree, bool bLoad);
	virtual int BranchLevel();
	virtual TString GetDefault() const;
	virtual void ResetDefault();
	virtual bool IsSameAsDefault() const;
	virtual void SetToDefault();
	virtual TString GetConstraints() const;
	virtual TString GetHelpText();
	virtual TOption* SetHelpText(TString helpText);
	virtual bool IsOptionHighlighted();
	virtual bool IsOptionReadOnly();
	virtual bool IsOptionANumber();
	virtual bool IsOptionAGroup();
	virtual bool IsOptionAData();
	virtual bool IsOptionAModulator();
	virtual unsigned int GetOptionData();
	virtual void SetOptionData(unsigned int data);
	// FUNCTION: SHH 0x100c3a00
	virtual unsigned int GetInternalData() { return m_nInternalData; }
	virtual TOption* Duplicate();

protected:
	virtual void UseTempData();
	virtual bool IsTempData();

	friend struct TOptionsList;

	// Flag names describe their use in the PC option methods.
	enum
	{
		OPTION_SAVE_DEFAULT = 0x02,
		OPTION_READ_ONLY = 0x01,
		OPTION_HIGHLIGHTED = 0x10,

		OPTION_MODULATOR = 0x40
	};

	TString m_strDescription;
	int m_nFlags;
	int unkC;
	int unk10;
	TString m_strHelpText;
	TString m_strDefault;
	unsigned int m_nOptionData;
	unsigned int m_nInternalData;
	bool m_bMultipleValue;
};

struct TOption_GroupPush : public TOption
{
	RTTI_DECLARE_NO_ID(TOption_GroupPush, TOption) // FUNCTION: SHH 0x100c3a20 // FUNCTION: SHH 0x100c3a50 // FUNCTION: SHH 0x100c3b70 // FUNCTION: SHH 0x100c3ba0

protected:
	virtual TString GetDataValue() const;
	virtual void SetDataValue(TString value);
	virtual TOption* NewOption();

public:
	virtual int GetImageIndex();
	virtual int BranchLevel();
	virtual bool IsOptionAGroup();
};

struct TOption_GroupPop : public TOption
{
	RTTI_DECLARE_NO_ID(TOption_GroupPop, TOption) // FUNCTION: SHH 0x100c3c00 // FUNCTION: SHH 0x100c3c30 // FUNCTION: SHH 0x100c3cb0 // FUNCTION: SHH 0x100c3ce0

protected:
	virtual TString GetDataValue() const;
	virtual void SetDataValue(TString value);
	virtual TOption* NewOption();

public:
	virtual int GetImageIndex();
	virtual int BranchLevel();
	virtual bool IsOptionAGroup();
};

template <class T>
struct TOption_Data : public TOption
{
	TOption_Data() { m_pData = 0; }

	virtual bool IsOptionAData() { return true; }
	virtual TOption* Duplicate()
	{
		TOption_Data<T>* pOption = static_cast<TOption_Data<T>*>(TOption::Duplicate());
		pOption->m_pData = &Data();
		pOption->InitData();
		pOption->ResetDefault();
		return pOption;
	}

protected:
	virtual void UseTempData()
	{
		m_tempData = *m_pData;
		m_pData = &m_tempData;
	}

	virtual bool IsTempData() { return m_pData == &m_tempData; }

	friend struct TOptionsList;

	T* m_pData;
	T m_tempData;

public:

















































	T& Data() { ASSERT(m_pData); return *m_pData; }
	const T& Data() const { ASSERT(m_pData); return *m_pData; }
};

struct TOption_Bool : public TOption_Data<bool>
{
	// FUNCTION: SHH 0x100c3dc0 ?GetTypeInfo@TOption_Bool@@UBE?AUTTypeInfoPrim@@XZ
	// FUNCTION: SHH 0x100c3df0 ?IsTypeOf@TOption_Bool@@UBE_NUTTypeInfoPrim@@@Z
	// FUNCTION: SHH 0x100c3e70 ?GetParentTypeInfo@TOption_Bool@@UBE?AUTTypeInfoPrim@@XZ
	// FUNCTION: SHH 0x100c3ea0 ?GetTypeName@TOption_Bool@@UAEPBDXZ
	RTTI_DECLARE_NO_ID(TOption_Bool, TOption)

protected:
	virtual TString GetDataValue() const;
	virtual void SetDataValue(TString value);
	virtual TOption* NewOption();

public:
	virtual int GetImageIndex();
	virtual TString GetConstraints() const;
	virtual bool ModifyBegin(TOptionHandler* pHandler);
	virtual void ModifyEnd(TOptionHandler* pHandler);
};

struct TOption_Color : public TOption_Data<TColor>
{
	// FUNCTION: SHH 0x100c3f00 ?GetTypeInfo@TOption_Color@@UBE?AUTTypeInfoPrim@@XZ
	// FUNCTION: SHH 0x100c3f30 ?IsTypeOf@TOption_Color@@UBE_NUTTypeInfoPrim@@@Z
	// FUNCTION: SHH 0x100c3fb0 ?GetParentTypeInfo@TOption_Color@@UBE?AUTTypeInfoPrim@@XZ
	// FUNCTION: SHH 0x100c3fe0 ?GetTypeName@TOption_Color@@UAEPBDXZ
	RTTI_DECLARE_NO_ID(TOption_Color, TOption)

protected:
	virtual TString GetDataValue() const;
	virtual void SetDataValue(TString value);
	virtual TOption* NewOption();

public:
	virtual int GetImageIndex();
	virtual void ModifyEnd(TOptionHandler* pHandler);
};

struct TOption_RGB : public TOption_Data<TRGB>
{
	// FUNCTION: SHH 0x100c4040 ?GetTypeInfo@TOption_RGB@@UBE?AUTTypeInfoPrim@@XZ
	// FUNCTION: SHH 0x100c4070 ?IsTypeOf@TOption_RGB@@UBE_NUTTypeInfoPrim@@@Z
	// FUNCTION: SHH 0x100c40f0 ?GetParentTypeInfo@TOption_RGB@@UBE?AUTTypeInfoPrim@@XZ
	// FUNCTION: SHH 0x100c4120 ?GetTypeName@TOption_RGB@@UAEPBDXZ
	RTTI_DECLARE_NO_ID(TOption_RGB, TOption)

protected:
	virtual TString GetDataValue() const;
	virtual void SetDataValue(TString value);
	virtual TOption* NewOption();

public:
	virtual int GetImageIndex();
	virtual void ModifyEnd(TOptionHandler* pHandler);
};

struct TOption_RGBA : public TOption_Data<TRGBA>
{
	// FUNCTION: SHH 0x100c4180 ?GetTypeInfo@TOption_RGBA@@UBE?AUTTypeInfoPrim@@XZ
	// FUNCTION: SHH 0x100c41b0 ?IsTypeOf@TOption_RGBA@@UBE_NUTTypeInfoPrim@@@Z
	// FUNCTION: SHH 0x100c4230 ?GetParentTypeInfo@TOption_RGBA@@UBE?AUTTypeInfoPrim@@XZ
	// FUNCTION: SHH 0x100c4260 ?GetTypeName@TOption_RGBA@@UAEPBDXZ
	RTTI_DECLARE_NO_ID(TOption_RGBA, TOption)

protected:
	virtual TString GetDataValue() const;
	virtual void SetDataValue(TString value);
	virtual TOption* NewOption();

public:
	virtual int GetImageIndex();
	virtual void ModifyEnd(TOptionHandler* pHandler);
};

struct TOption_RGBI : public TOption_Data<TRGBA>
{
	// FUNCTION: SHH 0x100c42c0 ?GetTypeInfo@TOption_RGBI@@UBE?AUTTypeInfoPrim@@XZ
	// FUNCTION: SHH 0x100c42f0 ?IsTypeOf@TOption_RGBI@@UBE_NUTTypeInfoPrim@@@Z
	// FUNCTION: SHH 0x100c4370 ?GetParentTypeInfo@TOption_RGBI@@UBE?AUTTypeInfoPrim@@XZ
	// FUNCTION: SHH 0x100c43a0 ?GetTypeName@TOption_RGBI@@UAEPBDXZ
	RTTI_DECLARE_NO_ID(TOption_RGBI, TOption)

protected:
	virtual TString GetDataValue() const;
	virtual void SetDataValue(TString value);
	virtual TOption* NewOption();

public:
	virtual int GetImageIndex();
	virtual void ModifyEnd(TOptionHandler* pHandler);
};

struct TOption_RGBAI : public TOption_Data<TRGBAI>
{
	// FUNCTION: SHH 0x100c4400 ?GetTypeInfo@TOption_RGBAI@@UBE?AUTTypeInfoPrim@@XZ
	// FUNCTION: SHH 0x100c4430 ?IsTypeOf@TOption_RGBAI@@UBE_NUTTypeInfoPrim@@@Z
	// FUNCTION: SHH 0x100c44b0 ?GetParentTypeInfo@TOption_RGBAI@@UBE?AUTTypeInfoPrim@@XZ
	// FUNCTION: SHH 0x100c44e0 ?GetTypeName@TOption_RGBAI@@UAEPBDXZ
	RTTI_DECLARE_NO_ID(TOption_RGBAI, TOption)

protected:
	virtual TString GetDataValue() const;
	virtual void SetDataValue(TString value);
	virtual TOption* NewOption();

public:
	virtual int GetImageIndex();
	virtual void ModifyEnd(TOptionHandler* pHandler);
};

struct TOption_StringArray : public TOption_Data<TArray<TString>>
{
	// FUNCTION: SHH 0x100c4840 ?GetTypeInfo@TOption_StringArray@@UBE?AUTTypeInfoPrim@@XZ
	// FUNCTION: SHH 0x100c4870 ?IsTypeOf@TOption_StringArray@@UBE_NUTTypeInfoPrim@@@Z
	// FUNCTION: SHH 0x100c48f0 ?GetParentTypeInfo@TOption_StringArray@@UBE?AUTTypeInfoPrim@@XZ
	// FUNCTION: SHH 0x100c4920 ?GetTypeName@TOption_StringArray@@UAEPBDXZ
	RTTI_DECLARE_NO_ID(TOption_StringArray, TOption)

protected:
	virtual TString GetDataValue() const;
	virtual void SetDataValue(TString value);
	virtual TOption* NewOption();

public:
	virtual TString GetSerializeValue();
	virtual void SetSerializeValue(TString value);
	virtual int GetImageIndex();
	virtual void ModifyEnd(TOptionHandler* pHandler);
};

struct TOption_IDStringArray : public TOption_Data<TArray<TIDString>>
{
	// FUNCTION: SHH 0x100c49c0 ?GetTypeInfo@TOption_IDStringArray@@UBE?AUTTypeInfoPrim@@XZ
	// FUNCTION: SHH 0x100c49f0 ?IsTypeOf@TOption_IDStringArray@@UBE_NUTTypeInfoPrim@@@Z
	// FUNCTION: SHH 0x100c4a70 ?GetParentTypeInfo@TOption_IDStringArray@@UBE?AUTTypeInfoPrim@@XZ
	// FUNCTION: SHH 0x100c4aa0 ?GetTypeName@TOption_IDStringArray@@UAEPBDXZ
	RTTI_DECLARE_NO_ID(TOption_IDStringArray, TOption)

protected:
	virtual TString GetDataValue() const;
	virtual void SetDataValue(TString value);
	virtual TOption* NewOption();

public:
	virtual TString GetSerializeValue();
	virtual void SetSerializeValue(TString value);
	virtual int GetImageIndex();
	virtual void ModifyEnd(TOptionHandler* pHandler);
};

struct TOption_String : public TOption_Data<TString>
{
	// FUNCTION: SHH 0x100c4540 ?GetTypeInfo@TOption_String@@UBE?AUTTypeInfoPrim@@XZ
	// FUNCTION: SHH 0x100c4570 ?IsTypeOf@TOption_String@@UBE_NUTTypeInfoPrim@@@Z
	// FUNCTION: SHH 0x100c45f0 ?GetParentTypeInfo@TOption_String@@UBE?AUTTypeInfoPrim@@XZ
	// FUNCTION: SHH 0x100c4620 ?GetTypeName@TOption_String@@UAEPBDXZ
	RTTI_DECLARE_NO_ID(TOption_String, TOption)

protected:
	virtual TString GetDataValue() const;
	virtual void SetDataValue(TString value);
	virtual TOption* NewOption();

public:
	virtual int GetImageIndex();
	virtual bool ModifyBegin(TOptionHandler* pHandler);
	virtual void ModifyEnd(TOptionHandler* pHandler);
};

struct TOption_IDString : public TOption_Data<TIDString>
{
	// FUNCTION: SHH 0x100c46c0 ?GetTypeInfo@TOption_IDString@@UBE?AUTTypeInfoPrim@@XZ
	// FUNCTION: SHH 0x100c46f0 ?IsTypeOf@TOption_IDString@@UBE_NUTTypeInfoPrim@@@Z
	// FUNCTION: SHH 0x100c4770 ?GetParentTypeInfo@TOption_IDString@@UBE?AUTTypeInfoPrim@@XZ
	// FUNCTION: SHH 0x100c47a0 ?GetTypeName@TOption_IDString@@UAEPBDXZ
	RTTI_DECLARE_NO_ID(TOption_IDString, TOption)

protected:
	virtual TString GetDataValue() const;
	virtual void SetDataValue(TString value);
	virtual TOption* NewOption();

public:
	virtual int GetImageIndex();
	virtual bool ModifyBegin(TOptionHandler* pHandler);
	virtual void ModifyEnd(TOptionHandler* pHandler);
};

struct TOption_Folder : public TOption_Data<TString>
{
	// FUNCTION: SHH 0x100c4cc0 ?GetTypeInfo@TOption_Folder@@UBE?AUTTypeInfoPrim@@XZ
	// FUNCTION: SHH 0x100c4cf0 ?IsTypeOf@TOption_Folder@@UBE_NUTTypeInfoPrim@@@Z
	// FUNCTION: SHH 0x100c4d70 ?GetParentTypeInfo@TOption_Folder@@UBE?AUTTypeInfoPrim@@XZ
	// FUNCTION: SHH 0x100c4da0 ?GetTypeName@TOption_Folder@@UAEPBDXZ
	RTTI_DECLARE_NO_ID(TOption_Folder, TOption)

protected:
	virtual TString GetDataValue() const;
	virtual void SetDataValue(TString value);
	virtual TOption* NewOption();

public:
	virtual int GetImageIndex();
	virtual bool ModifyBegin(TOptionHandler* pHandler);
	virtual void ModifyEnd(TOptionHandler* pHandler);
};

struct TOption_Password : public TOption_Data<TString>
{
	// FUNCTION: SHH 0x100c4b40 ?GetTypeInfo@TOption_Password@@UBE?AUTTypeInfoPrim@@XZ
	// FUNCTION: SHH 0x100c4b70 ?IsTypeOf@TOption_Password@@UBE_NUTTypeInfoPrim@@@Z
	// FUNCTION: SHH 0x100c4bf0 ?GetParentTypeInfo@TOption_Password@@UBE?AUTTypeInfoPrim@@XZ
	// FUNCTION: SHH 0x100c4c20 ?GetTypeName@TOption_Password@@UAEPBDXZ
	RTTI_DECLARE_NO_ID(TOption_Password, TOption)

protected:
	virtual TString GetDataValue() const;
	virtual void SetDataValue(TString value);
	virtual TOption* NewOption();
	virtual TString GetDisplayValue() const;

public:
	virtual TString GetSerializeValue();
	virtual void SetSerializeValue(TString value);
	virtual int GetImageIndex();
	virtual bool ModifyBegin(TOptionHandler* pHandler);
	virtual void ModifyEnd(TOptionHandler* pHandler);
};

struct TOption_Integer : public TOption_Data<int>
{
	TOption_Integer(int minValue, int maxValue);
	// FUNCTION: SHH 0x10caa210
	// FUNCTION: SHH 0x10caa240
	// FUNCTION: SHH 0x10caa2c0
	// FUNCTION: SHH 0x10caa2f0
	RTTI_DECLARE_NO_ID(TOption_Integer, TOption)

protected:
	virtual TString GetDataValue() const;
	virtual void SetDataValue(TString value);
	virtual TOption* NewOption();

public:
	virtual int GetImageIndex();
	virtual TString GetConstraints() const;
	virtual bool ModifyBegin(TOptionHandler* pHandler);
	virtual void ModifyEnd(TOptionHandler* pHandler);
	virtual bool IsOptionANumber();

protected:
	friend struct TOptionsList;

	int m_min;
	int m_max;
};

struct TOption_Float : public TOption_Data<float>
{
	TOption_Float(TString format, float minValue, float maxValue);
	// FUNCTION: SHH 0x10caa350
	// FUNCTION: SHH 0x10caa380
	// FUNCTION: SHH 0x10caa400
	// FUNCTION: SHH 0x10caa430
	RTTI_DECLARE_NO_ID(TOption_Float, TOption)

protected:
	virtual TString GetDataValue() const;
	virtual void SetDataValue(TString value);
	virtual TOption* NewOption();

public:
	virtual int GetImageIndex();
	virtual TString GetConstraints() const;
	virtual bool ModifyBegin(TOptionHandler* pHandler);
	virtual void ModifyEnd(TOptionHandler* pHandler);
	virtual bool IsOptionANumber();

protected:
	friend struct TOptionsList;

	TString m_format;
	float m_min;
	float m_max;
};

struct TOption_Double : public TOption_Data<double>
{
	TOption_Double(TString format, double minValue, double maxValue);
	// FUNCTION: SHH 0x10caa4f0
	// FUNCTION: SHH 0x10caa520
	// FUNCTION: SHH 0x10caa5a0
	// FUNCTION: SHH 0x10caa5d0
	RTTI_DECLARE_NO_ID(TOption_Double, TOption)

protected:
	virtual TString GetDataValue() const;
	virtual void SetDataValue(TString value);
	virtual TOption* NewOption();

public:
	virtual int GetImageIndex();
	virtual TString GetConstraints() const;
	virtual bool ModifyBegin(TOptionHandler* pHandler);
	virtual void ModifyEnd(TOptionHandler* pHandler);
	virtual bool IsOptionANumber();

protected:
	friend struct TOptionsList;

	TString m_format;
	double m_min;
	double m_max;
};

struct TOption_DropList : public TOption_Data<TString>
{
	TOption_DropList(TArray<TString>& aDropStringArray);
	// FUNCTION: SHH 0x10caa690
	// FUNCTION: SHH 0x10caa6c0
	// FUNCTION: SHH 0x10caa740
	// FUNCTION: SHH 0x10caa770
	RTTI_DECLARE_NO_ID(TOption_DropList, TOption)

protected:
	virtual TString GetDataValue() const;
	virtual void SetDataValue(TString value);
	virtual TOption* NewOption();

public:
	virtual int GetImageIndex();
	virtual bool ModifyBegin(TOptionHandler* pHandler);
	virtual void ModifyEnd(TOptionHandler* pHandler);

protected:
	friend struct TOptionsList;

	TArray<TString> m_aDropStringArray;
};

struct TOption_IntDropList : public TOption_Data<int>
{
	TOption_IntDropList(TArray<TString>& aDropStringArray);
	// FUNCTION: SHH 0x10caa890
	// FUNCTION: SHH 0x10caa8c0
	// FUNCTION: SHH 0x10caa940
	// FUNCTION: SHH 0x10caa970
	RTTI_DECLARE_NO_ID(TOption_IntDropList, TOption)

protected:
	virtual TString GetDataValue() const;
	virtual void SetDataValue(TString value);
	virtual TOption* NewOption();

public:
	virtual int GetImageIndex();
	virtual bool ModifyBegin(TOptionHandler* pHandler);
	virtual void ModifyEnd(TOptionHandler* pHandler);

protected:
	friend struct TOptionsList;

	TArray<TString> m_aDropStringArray;
};

struct TOption_NamedValueDropList : public TOption_Data<unsigned int>
{
	TOption_NamedValueDropList(const TArray<TString>& aDropStringArray, const TArray<unsigned int>& aValueArray);
	// FUNCTION: SHH 0x10caaa30
	// FUNCTION: SHH 0x10caaa60
	// FUNCTION: SHH 0x10caaae0
	// FUNCTION: SHH 0x10caab10
	RTTI_DECLARE_NO_ID(TOption_NamedValueDropList, TOption)

protected:
	virtual TString GetDataValue() const;
	virtual void SetDataValue(TString value);
	virtual TOption* NewOption();
	virtual TString GetDisplayValue() const;

public:
	virtual int GetImageIndex();
	virtual bool ModifyBegin(TOptionHandler* pHandler);
	virtual void ModifyEnd(TOptionHandler* pHandler);

protected:
	friend struct TOptionsList;

	TArray<TString> m_aDropStringArray;
	TArray<unsigned int> m_aValueArray;
};

struct TOption_File : public TOption_Data<TString>
{
	TOption_File(TString extension, TString filter, TString path);
	// FUNCTION: SHH 0x10caabf0
	// FUNCTION: SHH 0x10caac20
	// FUNCTION: SHH 0x10caaca0
	// FUNCTION: SHH 0x10caacd0
	RTTI_DECLARE_NO_ID(TOption_File, TOption)

protected:
	virtual TString GetDataValue() const;
	virtual void SetDataValue(TString value);
	virtual TOption* NewOption();

public:
	virtual int GetImageIndex();
	virtual bool ModifyBegin(TOptionHandler* pHandler);
	virtual void ModifyEnd(TOptionHandler* pHandler);

protected:
	friend struct TOptionsList;

	TString m_path;
	TString m_extension;
	TString m_filter;
};

struct TOption_Image : public TOption_File
{
	TOption_Image(TString path);
	// FUNCTION: SHH 0x10caadd0
	// FUNCTION: SHH 0x10caae00
	// FUNCTION: SHH 0x10caae80
	// FUNCTION: SHH 0x10caaeb0
	RTTI_DECLARE_NO_ID(TOption_Image, TOption_File)

protected:
	virtual void SetDataValue(TString value);
	virtual TOption* NewOption();

public:
	virtual int GetImageIndex();
	virtual bool ModifyBegin(TOptionHandler* pHandler);

protected:
	friend struct TOptionsList;

	bool m_bUseRelativePath;
	bool m_bChanged;
};

struct TOption_FilterGroupPush : public TOption_DropList
{
	TOption_FilterGroupPush(TArray<TString>& aDropStringArray);
	// FUNCTION: SHH 0x10caaf10
	// FUNCTION: SHH 0x10caaf40
	// FUNCTION: SHH 0x10caafc0
	// FUNCTION: SHH 0x10caaff0
	RTTI_DECLARE_NO_ID(TOption_FilterGroupPush, TOption_DropList)

protected:
	virtual TOption* NewOption();

public:
	virtual int GetImageIndex();
	virtual int BranchLevel();
	virtual bool IsOptionAGroup();
};

struct TOption_IntFilterGroupPush : public TOption_IntDropList
{
	TOption_IntFilterGroupPush(TArray<TString>& aDropStringArray);
	// FUNCTION: SHH 0x10cab0b0
	// FUNCTION: SHH 0x10cab0e0
	// FUNCTION: SHH 0x10cab160
	// FUNCTION: SHH 0x10cab190
	RTTI_DECLARE_NO_ID(TOption_IntFilterGroupPush, TOption_IntDropList)

protected:
	virtual TOption* NewOption();

public:
	virtual int GetImageIndex();
	virtual int BranchLevel();
	virtual bool IsOptionAGroup();
};

struct TOption_FlagBit : public TOption_Data<unsigned int>
{
	TOption_FlagBit(unsigned int mask);
	// FUNCTION: SHH 0x10cab230
	// FUNCTION: SHH 0x10cab260
	// FUNCTION: SHH 0x10cab2e0
	// FUNCTION: SHH 0x10cab310
	RTTI_DECLARE_NO_ID(TOption_FlagBit, TOption)

protected:
	virtual TString GetDataValue() const;
	virtual void SetDataValue(TString value);
	virtual TOption* NewOption();

public:
	virtual int GetImageIndex();
	virtual TString GetConstraints() const;
	virtual bool ModifyBegin(TOptionHandler* pHandler);
	virtual void ModifyEnd(TOptionHandler* pHandler);

protected:
	friend struct TOptionsList;

	unsigned int m_mask;
};

struct TOption_AspectRatio : public TOption_Data<TMinMax>
{
	TOption_AspectRatio();
	// FUNCTION: SHH 0x10cab370
	// FUNCTION: SHH 0x10cab3a0
	// FUNCTION: SHH 0x10cab420
	// FUNCTION: SHH 0x10cab450
	RTTI_DECLARE_NO_ID(TOption_AspectRatio, TOption)

protected:
	virtual TString GetDataValue() const;
	virtual void SetDataValue(TString value);
	virtual TOption* NewOption();

public:
	virtual int GetImageIndex();
	virtual void ModifyEnd(TOptionHandler* pHandler);
};

struct TOption_SpinOffset : public TOption_Data<TVector>
{
	TOption_SpinOffset();
	// FUNCTION: SHH 0x10cab4b0
	// FUNCTION: SHH 0x10cab4e0
	// FUNCTION: SHH 0x10cab560
	// FUNCTION: SHH 0x10cab590
	RTTI_DECLARE_NO_ID(TOption_SpinOffset, TOption)

protected:
	virtual TString GetDataValue() const;
	virtual void SetDataValue(TString value);
	virtual TOption* NewOption();

public:
	virtual int GetImageIndex();
	virtual void ModifyEnd(TOptionHandler* pHandler);

protected:
	friend struct TOptionsList;

	float* m_pMin;
	float* m_pMax;
};

struct TOption_ColorGradient : public TOption_Data<bool>
{
	TOption_ColorGradient();
	// FUNCTION: SHH 0x10cab5f0
	// FUNCTION: SHH 0x10cab620
	// FUNCTION: SHH 0x10cab6a0
	// FUNCTION: SHH 0x10cab6d0
	RTTI_DECLARE_NO_ID(TOption_ColorGradient, TOption)

protected:
	virtual TString GetDataValue() const;
	virtual void SetDataValue(TString value);
	virtual TOption* NewOption();

public:
	virtual int GetImageIndex();
	virtual void ModifyEnd(TOptionHandler* pHandler);

protected:
	friend struct TOptionsList;

	bool* m_pEnabled;
	TColor* m_pDefaults;
	TColor* m_pColors;
	int* m_pColorCount;
};

#endif
