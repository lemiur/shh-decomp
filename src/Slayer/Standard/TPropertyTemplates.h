#ifndef TPROPERTYTEMPLATES_H
#define TPROPERTYTEMPLATES_H

#include "TProperty.h"
#include "StdArchive.h"
#include "StdDynArray.hpp"
#include "StdIDString.hpp"
#include "StdMathMatrix.h"
#include "StdString.h"
#include "StdMathTrig.h"
#include "TColorModel.h"
#include "StdMathInclude.h"
template <class TClass, class TData, class TBase>
struct TPropertySerializeTemplate : public TBase
{
	typedef TBase TParentTemplateBase;
	typedef TPropertySerializeTemplate<TClass, TData, TBase> TParentTemplate;
	typedef TArray<TData> TDataArray;

protected:
	virtual void SerializeList(TArchive& aArchive, TDataArray& aDataArray)
	{
		aArchive << aDataArray;
	}

	virtual void SerializeList(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault)
	{
		SerializeList(aArchive, this->GetList(aPropertyDataPtr));
	}

	virtual void SerializeItem(TArchive& aArchive, TData& aData)
	{
		aArchive << aData;
	}

	virtual void SerializeItem(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex)
	{
		SerializeItem(aArchive, this->GetData(aPropertyDataPtr, nArrayIndex));
	}

	virtual void ConstrainItemData(void*, TData&) = 0;
	virtual void ConstrainItem(void* aPropertyDataPtr, short nArrayIndex)
	{
		ConstrainItemData(aPropertyDataPtr, this->GetData(aPropertyDataPtr, nArrayIndex));
	}
};

template <class TClass, class TData, class TBase, class TValue>
struct TPropertyTemplateSerialize : public TPropertySerializeTemplate<TClass, TData, TPropertyTemplateBase<TClass, TData, TBase, TValue> >
{
	typedef TPropertySerializeTemplate<TClass, TData, TPropertyTemplateBase<TClass, TData, TBase, TValue> > TParentTemplate;
};

template <class TClass, class TData, class TBase>
struct TPropertyValueTemplate : public TBase
{
	typedef TBase TParentTemplateBase;
	typedef TPropertyValueTemplate<TClass, TData, TBase> TParentTemplate;
	virtual TData GetValue(void* const aPropertyDataPtr, short nArrayIndex) const
	{
		bool bUninit = true;

		if (aPropertyDataPtr)
		{
			if (!this->maxItem || (nArrayIndex >= 0 && nArrayIndex < this->GetListLength(aPropertyDataPtr)))
			{
				bUninit = false;
			}
		}

		return bUninit ? GetUninitValue() : this->GetData(aPropertyDataPtr, nArrayIndex);
	}

	virtual void SetValue(void* aPropertyDataPtr, const TData& aValue, short nArrayIndex)
	{
		this->GetData(aPropertyDataPtr, nArrayIndex) = aValue;
	}
	virtual TData GetUninitValue() const = 0;
};

template <class TClass, class TData, class TBase, class TValue>
struct TPropertyTemplateValue : public TPropertyValueTemplate<TClass, TData, TPropertyTemplateBase<TClass, TData, TBase, TValue> >
{
	typedef TPropertyValueTemplate<TClass, TData, TPropertyTemplateBase<TClass, TData, TBase, TValue> > TParentTemplate;
};

template <class TClass, class TData, class TBase, class TValue>
struct TPropertyTemplate : public TPropertyValueTemplate<TClass, TData, TPropertyTemplateSerialize<TClass, TData, TBase, TValue> >
{
	typedef TPropertyValueTemplate<TClass, TData, TPropertyTemplateSerialize<TClass, TData, TBase, TValue> > TParentTemplate;
};

struct TProperty_Bool : public TPropertyTemplate<TProperty_Bool, bool, TProperty, bool>
{
	static TTypeInfoPrim GetRTTI();
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef TPropertyValueTemplate<TProperty_Bool, bool, TPropertyTemplateSerialize<TProperty_Bool, bool, TProperty, bool> > Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const TProperty_Bool* CheckRTTI();
	TProperty_Bool();
	virtual ~TProperty_Bool();
	virtual unsigned int GetPropType() const;
	virtual const char* GetPropTypeName() const;
	virtual void SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex);
	virtual TString GetString(void* const pCurrent, short nArrayIndex) const;
	virtual bool GetUninitValue() const;
protected:
	virtual void ConstrainItemData(void* aPropertyDataPtr, bool& bData);
};

struct TProperty_Integer : public TPropertyTemplate<TProperty_Integer, int, TProperty, int>
{
	static TTypeInfoPrim GetRTTI();
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef TPropertyValueTemplate<TProperty_Integer, int, TPropertyTemplateSerialize<TProperty_Integer, int, TProperty, int> > Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const TProperty_Integer* CheckRTTI();
	int nMin;
	int nMax;
	TProperty_Integer();
	virtual ~TProperty_Integer();
	virtual void SetConstraints(int _nMin, int _nMax);
	virtual void InitProperty(const TProperty* pProperty);
	virtual unsigned int GetPropType() const;
	virtual const char* GetPropTypeName() const;
	virtual void SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex);
	virtual TString GetString(void* const pCurrent, short nArrayIndex) const;
	virtual TString GetConstraintsString() const;
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const;
	virtual int GetUninitValue() const;
protected:
	virtual void ConstrainItemData(void* aPropertyDataPtr, int& nData);
};

struct TProperty_ShortInteger : public TPropertyTemplate<TProperty_ShortInteger, short, TProperty, short>
{
	static TTypeInfoPrim GetRTTI();
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef TPropertyValueTemplate<TProperty_ShortInteger, short, TPropertyTemplateSerialize<TProperty_ShortInteger, short, TProperty, short> > Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const TProperty_ShortInteger* CheckRTTI();
	short nMin;
	short nMax;
	TProperty_ShortInteger();
	virtual ~TProperty_ShortInteger();
	virtual void SetConstraints(short _nMin, short _nMax);
	virtual void InitProperty(const TProperty* pProperty);
	virtual unsigned int GetPropType() const;
	virtual const char* GetPropTypeName() const;
	virtual void SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex);
	virtual TString GetString(void* const pCurrent, short nArrayIndex) const;
	virtual TString GetConstraintsString() const;
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const;
	virtual short GetUninitValue() const;
protected:
	virtual void ConstrainItemData(void* aPropertyDataPtr, short& nData);
};

struct TProperty_Float : public TPropertyTemplate<TProperty_Float, float, TProperty, float>
{
	static TTypeInfoPrim GetRTTI();
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef TPropertyValueTemplate<TProperty_Float, float, TPropertyTemplateSerialize<TProperty_Float, float, TProperty, float> > Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const TProperty_Float* CheckRTTI();
	float fMin;
	float fMax;
	TProperty_Float();
	virtual ~TProperty_Float();
	virtual void SetConstraints(float _fMin, float _fMax);
	virtual void InitProperty(const TProperty* pProperty);
	virtual unsigned int GetPropType() const;
	virtual const char* GetPropTypeName() const;
	virtual void SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex);
	virtual TString GetString(void* const pCurrent, short nArrayIndex) const;
	virtual TString GetConstraintsString() const;
	virtual TString GetValueString(float fValue) const;
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const;
	virtual float GetUninitValue() const;
protected:
	virtual void ConstrainItemData(void* aPropertyDataPtr, float& fData);
};

struct TProperty_Color : public TPropertyTemplate<TProperty_Color, TRGB, TProperty, TRGB>
{
	static TTypeInfoPrim GetRTTI();
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef TPropertyValueTemplate<TProperty_Color, TRGB, TPropertyTemplateSerialize<TProperty_Color, TRGB, TProperty, TRGB> > Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const TProperty_Color* CheckRTTI();
	TProperty_Color();
	virtual ~TProperty_Color();
	virtual unsigned int GetPropType() const;
	virtual const char* GetPropTypeName() const;
	virtual void SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex);
	virtual TString GetString(void* const pCurrent, short nArrayIndex) const;
	virtual TRGB GetUninitValue() const;
protected:
	virtual void ConstrainItemData(void* aPropertyDataPtr, TRGB& rgbData);
};

struct TProperty_ColorModel : public TPropertyTemplate<TProperty_ColorModel, TColorModel, TProperty, TColorModel>
{
	static TTypeInfoPrim GetRTTI();
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef TPropertyValueTemplate<TProperty_ColorModel, TColorModel, TPropertyTemplateSerialize<TProperty_ColorModel, TColorModel, TProperty, TColorModel> > Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const TProperty_ColorModel* CheckRTTI();
	TProperty_ColorModel();
	virtual ~TProperty_ColorModel();
	virtual unsigned int GetPropType() const;
	virtual const char* GetPropTypeName() const;
	virtual void SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex);
	virtual TString GetString(void* const pCurrent, short nArrayIndex) const;
	virtual TColorModel GetUninitValue() const;
protected:
	virtual void ConstrainItemData(void* aPropertyDataPtr, TColorModel& aColorModel);
};

struct TProperty_String : public TPropertyTemplate<TProperty_String, TString, TProperty, TString>
{
	static TTypeInfoPrim GetRTTI();
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef TPropertyValueTemplate<TProperty_String, TString, TPropertyTemplateSerialize<TProperty_String, TString, TProperty, TString> > Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const TProperty_String* CheckRTTI();
	int maxLength;
	TProperty_String();
	virtual ~TProperty_String();
	virtual void SetConstraints(int _maxLen);
	virtual void InitProperty(const TProperty* pProperty);
	virtual unsigned int GetPropType() const;
	virtual const char* GetPropTypeName() const;
	virtual void SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex);
	virtual TString GetString(void* const pCurrent, short nArrayIndex) const;
	virtual TString GetConstraintsString() const;
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const;
	virtual TString GetUninitValue() const;
protected:
	virtual void ConstrainItemData(void* aPropertyDataPtr, TString& strData);
};

struct TProperty_LongString : public TPropertyTemplate<TProperty_LongString, TString, TProperty, TString>
{
	static TTypeInfoPrim GetRTTI();
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef TPropertyValueTemplate<TProperty_LongString, TString, TPropertyTemplateSerialize<TProperty_LongString, TString, TProperty, TString> > Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const TProperty_LongString* CheckRTTI();
	int maxLength;
	TProperty_LongString();
	virtual ~TProperty_LongString();
	virtual void SetConstraints(int _maxLen);
	virtual void InitProperty(const TProperty* pProperty);
	virtual unsigned int GetPropType() const;
	virtual const char* GetPropTypeName() const;
	virtual void SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex);
	virtual TString GetString(void* const pCurrent, short nArrayIndex) const;
	virtual TString GetConstraintsString() const;
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const;
	virtual TString GetUninitValue() const;
protected:
	virtual void ConstrainItemData(void* aPropertyDataPtr, TString& strData);
};

struct TProperty_IDString : public TPropertyTemplate<TProperty_IDString, TIDString, TProperty, TIDString>
{
	static TTypeInfoPrim GetRTTI();
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef TPropertyValueTemplate<TProperty_IDString, TIDString, TPropertyTemplateSerialize<TProperty_IDString, TIDString, TProperty, TIDString> > Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const TProperty_IDString* CheckRTTI();
	int maxLength;
	TProperty_IDString();
	virtual ~TProperty_IDString();
	virtual void SetConstraints(int _maxLen);
	virtual void InitProperty(const TProperty* pProperty);
	virtual unsigned int GetPropType() const;
	virtual const char* GetPropTypeName() const;
	virtual void SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex);
	virtual TString GetString(void* const pCurrent, short nArrayIndex) const;
	virtual TString GetConstraintsString() const;
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const;
	virtual TIDString GetUninitValue() const;
protected:
	virtual void ConstrainItemData(void* aPropertyDataPtr, TIDString& strData);
};

struct TProperty_LongIDString : public TPropertyTemplate<TProperty_LongIDString, TIDString, TProperty, TIDString>
{
	static TTypeInfoPrim GetRTTI();
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef TPropertyValueTemplate<TProperty_LongIDString, TIDString, TPropertyTemplateSerialize<TProperty_LongIDString, TIDString, TProperty, TIDString> > Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const TProperty_LongIDString* CheckRTTI();
	int maxLength;
	TProperty_LongIDString();
	virtual ~TProperty_LongIDString();
	virtual void SetConstraints(int _maxLen);
	virtual void InitProperty(const TProperty* pProperty);
	virtual unsigned int GetPropType() const;
	virtual const char* GetPropTypeName() const;
	virtual void SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex);
	virtual TString GetString(void* const pCurrent, short nArrayIndex) const;
	virtual TString GetConstraintsString() const;
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const;
	virtual TIDString GetUninitValue() const;
protected:
	virtual void ConstrainItemData(void* aPropertyDataPtr, TIDString& strData);
};

struct TProperty_DropList : public TPropertyTemplate<TProperty_DropList, int, TProperty, int>
{
	static TTypeInfoPrim GetRTTI();
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef TPropertyValueTemplate<TProperty_DropList, int, TPropertyTemplateSerialize<TProperty_DropList, int, TProperty, int> > Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const TProperty_DropList* CheckRTTI();
	typedef TArray<char const *> TDropStringArray;
	TArray<char const *> dChoose;
	TProperty_DropList();
	virtual ~TProperty_DropList();
	virtual void SetConstraints(const TArray<char const *>& aDropStringArray);
	virtual void InitProperty(const TProperty* pProperty);
	virtual unsigned int GetPropType() const;
	virtual const char* GetPropTypeName() const;
	virtual void SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex);
	virtual TString GetString(void* const pCurrent, short nArrayIndex) const;
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const;
	virtual int GetUninitValue() const;
protected:
	virtual void SerializeList(TArchive& aArchive, TArray<int>& aDataArray);
	virtual void SerializeItem(TArchive& aArchive, int& nData);
	virtual void ConstrainItemData(void* aPropertyDataPtr, int& nData);
};

struct TProperty_StringDropList : public TPropertyTemplate<TProperty_StringDropList, TString, TProperty, TString>
{
	static TTypeInfoPrim GetRTTI();
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef TPropertyValueTemplate<TProperty_StringDropList, TString, TPropertyTemplateSerialize<TProperty_StringDropList, TString, TProperty, TString> > Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const TProperty_StringDropList* CheckRTTI();
	typedef TArray<char const *> TDropStringArray;
	TArray<char const *> dChoose;
	TProperty_StringDropList();
	virtual ~TProperty_StringDropList();
	virtual void SetConstraints(const TArray<char const *>& aDropStringArray);
	virtual void InitProperty(const TProperty* pProperty);
	virtual unsigned int GetPropType() const;
	virtual const char* GetPropTypeName() const;
	virtual void SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex);
	virtual TString GetString(void* const pCurrent, short nArrayIndex) const;
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const;
	virtual TString GetUninitValue() const;
protected:
	virtual void ConstrainItemData(void* aPropertyDataPtr, TString& strData);
};

struct TProperty_DropIDList : public TPropertyTemplate<TProperty_DropIDList, int, TProperty, int>
{
	static TTypeInfoPrim GetRTTI();
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef TPropertyValueTemplate<TProperty_DropIDList, int, TPropertyTemplateSerialize<TProperty_DropIDList, int, TProperty, int> > Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const TProperty_DropIDList* CheckRTTI();
	typedef TArray<TIDString> TDropIDStringArray;
	TArray<TIDString> dChoose;
	TProperty_DropIDList();
	virtual ~TProperty_DropIDList();
	virtual void SetConstraints(const TArray<TIDString>& aDropIDStringArray);
	virtual void InitProperty(const TProperty* pProperty);
	virtual unsigned int GetPropType() const;
	virtual const char* GetPropTypeName() const;
	virtual void SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex);
	virtual TString GetString(void* const pCurrent, short nArrayIndex) const;
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const;
	virtual int GetUninitValue() const;
protected:
	virtual void SerializeList(TArchive& aArchive, TArray<int>& aDataArray);
	virtual void SerializeItem(TArchive& aArchive, int& nData);
	virtual void ConstrainItemData(void* aPropertyDataPtr, int& nData);
};

struct TProperty_StringDropIDList : public TPropertyTemplate<TProperty_StringDropIDList, TIDString, TProperty, TIDString>
{
	static TTypeInfoPrim GetRTTI();
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef TPropertyValueTemplate<TProperty_StringDropIDList, TIDString, TPropertyTemplateSerialize<TProperty_StringDropIDList, TIDString, TProperty, TIDString> > Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const TProperty_StringDropIDList* CheckRTTI();
	typedef TArray<TIDString> TDropIDStringArray;
	TArray<TIDString> dChoose;
	TProperty_StringDropIDList();
	virtual ~TProperty_StringDropIDList();
	virtual void SetConstraints(const TArray<TIDString>& aDropIDStringArray);
	virtual void InitProperty(const TProperty* pProperty);
	virtual unsigned int GetPropType() const;
	virtual const char* GetPropTypeName() const;
	virtual void SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex);
	virtual TString GetString(void* const pCurrent, short nArrayIndex) const;
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const;
	virtual TIDString GetUninitValue() const;
protected:
	virtual void ConstrainItemData(void* aPropertyDataPtr, TIDString& strData);
};

struct TProperty_DynamicDropIDStrList : public TPropertyTemplate<TProperty_DynamicDropIDStrList, TIDString, TProperty, TIDString>
{
	static TTypeInfoPrim GetRTTI();
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef TPropertyValueTemplate<TProperty_DynamicDropIDStrList, TIDString, TPropertyTemplateSerialize<TProperty_DynamicDropIDStrList, TIDString, TProperty, TIDString> > Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const TProperty_DynamicDropIDStrList* CheckRTTI();
	typedef const TArray<TIDString> TDropIDStrArray;
	const TArray<TIDString>* m_pDropIDStrArray;
	TProperty_DynamicDropIDStrList();
	virtual ~TProperty_DynamicDropIDStrList();
	virtual void SetConstraints(const TArray<TIDString>& aDropStringArray);
	virtual void InitProperty(const TProperty* pProperty);
	virtual unsigned int GetPropType() const;
	virtual const char* GetPropTypeName() const;
	virtual void SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex);
	virtual TString GetString(void* const pCurrent, short nArrayIndex) const;
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const;
	virtual TIDString GetUninitValue() const;
protected:
	virtual void ConstrainItemData(void* aPropertyDataPtr, TIDString& strData);
};

struct TProperty_DataDropIDStrList : public TPropertyTemplate<TProperty_DataDropIDStrList, TIDString, TProperty, TIDString>
{
	static TTypeInfoPrim GetRTTI();
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef TPropertyValueTemplate<TProperty_DataDropIDStrList, TIDString, TPropertyTemplateSerialize<TProperty_DataDropIDStrList, TIDString, TProperty, TIDString> > Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const TProperty_DataDropIDStrList* CheckRTTI();
	typedef const TArray<TIDString> TDropIDStrArray;
	int m_nIDStrArrayOffset;
	TProperty_DataDropIDStrList();
	virtual ~TProperty_DataDropIDStrList();
	virtual const TArray<TIDString>* GetDropIDStrArray(void* const aPropertyDataPtr);
	virtual void SetConstraints(int nIDStrArrayOffset);
	virtual void InitProperty(const TProperty* pProperty);
	virtual unsigned int GetPropType() const;
	virtual const char* GetPropTypeName() const;
	virtual void SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex);
	virtual TString GetString(void* const pCurrent, short nArrayIndex) const;
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const;
	virtual TIDString GetUninitValue() const;
protected:
	virtual void ConstrainItemData(void* aPropertyDataPtr, TIDString& strData);
};

struct TProperty_DynamicDropList : public TPropertyTemplate<TProperty_DynamicDropList, TString, TProperty, TString>
{
	static TTypeInfoPrim GetRTTI();
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef TPropertyValueTemplate<TProperty_DynamicDropList, TString, TPropertyTemplateSerialize<TProperty_DynamicDropList, TString, TProperty, TString> > Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const TProperty_DynamicDropList* CheckRTTI();
	typedef const TArray<TString> TDropStringArray;
	const TArray<TString>* m_pDropStringArray;
	TProperty_DynamicDropList();
	virtual ~TProperty_DynamicDropList();
	virtual void SetConstraints(const TArray<TString>& aDropStringArray);
	virtual void InitProperty(const TProperty* pProperty);
	virtual unsigned int GetPropType() const;
	virtual const char* GetPropTypeName() const;
	virtual void SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex);
	virtual TString GetString(void* const pCurrent, short nArrayIndex) const;
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const;
	virtual TString GetUninitValue() const;
protected:
	virtual void ConstrainItemData(void* aPropertyDataPtr, TString& strData);
};

struct TProperty_DataDropList : public TPropertyTemplate<TProperty_DataDropList, TString, TProperty, TString>
{
	static TTypeInfoPrim GetRTTI();
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef TPropertyValueTemplate<TProperty_DataDropList, TString, TPropertyTemplateSerialize<TProperty_DataDropList, TString, TProperty, TString> > Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const TProperty_DataDropList* CheckRTTI();
	typedef const TArray<TString> TDropStringArray;
	int m_nStringArrayOffset;
	TProperty_DataDropList();
	virtual ~TProperty_DataDropList();
	virtual const TArray<TString>* GetDropStringArray(void* const aPropertyDataPtr);
	virtual void SetConstraints(int nStringArrayOffset);
	virtual void InitProperty(const TProperty* pProperty);
	virtual unsigned int GetPropType() const;
	virtual const char* GetPropTypeName() const;
	virtual void SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex);
	virtual TString GetString(void* const pCurrent, short nArrayIndex) const;
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const;
	virtual TString GetUninitValue() const;
protected:
	virtual void ConstrainItemData(void* aPropertyDataPtr, TString& strData);
};

struct TProperty_Group : public TProperty_GroupInterface
{
	static TTypeInfoPrim GetRTTI();
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef TProperty_GroupInterface Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const TProperty_Group* CheckRTTI();
	TProperty_Group();
	TProperty_Group(const char* _file, int _line) : TProperty_GroupInterface(_file, _line) {}
	virtual ~TProperty_Group();
	virtual TProperty* NewProperty() const;
	virtual void* GetPropertyDataPtrForItem(void* const aPropertyDataPtr, short nArrayIndex) const;
protected:
	virtual void Serialize(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex);
	virtual void Constrain(void* aPropertyDataPtr, short nArrayIndex);
};

struct TProperty_FilterGroupInterface : public TProperty_Group
{
	static TTypeInfoPrim GetRTTI();
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef TProperty_Group Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const TProperty_FilterGroupInterface* CheckRTTI();
	typedef TArray<int> TFilterIndexArray;
	typedef TArray<char const *> TDropStringArray;
	TArray<int> m_aFilterIndexArray;
	TArray<char const *> m_aDropStringArray;
	TProperty_FilterGroupInterface();
	TProperty_FilterGroupInterface(const char* _file, int _line);
	virtual ~TProperty_FilterGroupInterface();
	virtual unsigned int GetMaxLabelCount() const;
	virtual unsigned int GetPropType() const;
	virtual const char* GetPropTypeName() const;
	virtual void* GetPropertyDataPtrForFilterIndex(void* const aPropertyDataPtr, short nArrayIndex) const;
	virtual void SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex);
	virtual TString GetString(void* const aPropertyDataPtr, short nArrayIndex) const;
	virtual int GetValidChildCount(void* const aPropertyDataPtr, short nArrayIndex) const;
	virtual bool IsChildValid(int nIndex, void* const aPropertyDataPtr, short nArrayIndex) const;
	virtual int GetFilterIndex(void* const, short) const = 0;
	virtual void SetFilterIndex(int, void* const, short) const = 0;
protected:
	virtual bool IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void* aPropertyDataPtrDefault, short nArrayIndex);
	virtual void Constrain(void* aPropertyDataPtr, short nArrayIndex);
};

struct TProperty_FilterGroup : public TProperty_FilterGroupInterface
{
	static TTypeInfoPrim GetRTTI();
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef TProperty_FilterGroupInterface Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const TProperty_FilterGroup* CheckRTTI();
	TProperty_FilterGroup();
	TProperty_FilterGroup(const char* _file, int _line) : TProperty_FilterGroupInterface(_file, _line) {}
	virtual ~TProperty_FilterGroup();
	virtual TProperty* NewProperty() const;
	virtual int GetFilterIndex(void* const aPropertyDataPtr, short nArrayIndex) const;
	virtual void SetFilterIndex(int nFilterIndex, void* const aPropertyDataPtr, short nArrayIndex) const;
protected:
	virtual int& GetFilterData(void* const aPropertyDataPtr, short nArrayIndex) const;
	virtual void SerializeItem(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault);
};

struct TProperty_FilterGroupBool : public TProperty_FilterGroupInterface
{
	static TTypeInfoPrim GetRTTI();
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef TProperty_FilterGroupInterface Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const TProperty_FilterGroupBool* CheckRTTI();
	TProperty_FilterGroupBool();
	TProperty_FilterGroupBool(const char* _file, int _line) : TProperty_FilterGroupInterface(_file, _line) {}
	virtual ~TProperty_FilterGroupBool();
	virtual TProperty* NewProperty() const;
	virtual unsigned int GetMaxLabelCount() const;
	virtual int GetFilterIndex(void* const aPropertyDataPtr, short nArrayIndex) const;
	virtual void SetFilterIndex(int nFilterIndex, void* const aPropertyDataPtr, short nArrayIndex) const;
protected:
	virtual bool& GetFilterData(void* const aPropertyDataPtr, short nArrayIndex) const;
	virtual void SerializeItem(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault);
};

struct TProperty_IGroup : public TProperty_GroupInterface
{
	static TTypeInfoPrim GetRTTI();
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef TProperty_GroupInterface Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const TProperty_IGroup* CheckRTTI();
	TProperty_IGroup() {}
	TProperty_IGroup(const char* _file, int _line);
	virtual ~TProperty_IGroup();
	virtual TProperty* NewProperty() const;
	virtual void* GetPropertyDataPtrForItem(void* const aPropertyDataPtr, short nArrayIndex) const;
protected:
	virtual void Serialize(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex);
	virtual void Constrain(void* aPropertyDataPtr, short nArrayIndex);
};

struct TProperty_IGroupPtr : public TProperty_GroupInterface
{
	static TTypeInfoPrim GetRTTI();
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef TProperty_GroupInterface Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const TProperty_IGroupPtr* CheckRTTI();
	TProperty_IGroupPtr() {}
	TProperty_IGroupPtr(const char* _file, int _line);
	virtual ~TProperty_IGroupPtr();
	virtual TProperty* NewProperty() const;
	virtual void* GetPropertyDataPtrForItem(void* const aPropertyDataPtr, short nArrayIndex) const;
protected:
	virtual void Serialize(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex);
	virtual void Constrain(void* aPropertyDataPtr, short nArrayIndex);
};

struct TProperty_FlagBit : public TProperty
{
	static TTypeInfoPrim GetRTTI();
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef TProperty Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const TProperty_FlagBit* CheckRTTI();
	unsigned int nMask;
	TProperty_FlagBit() {}
	virtual ~TProperty_FlagBit();
	virtual void SetConstraints(unsigned int _nMask);
	virtual void InitProperty(const TProperty* pProperty);
	virtual TProperty* NewProperty() const;
	virtual int GetListLength(void* const aPropertyDataPtr) const;
	virtual unsigned int GetPropType() const;
	virtual const char* GetPropTypeName() const;
	virtual void SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex);
	virtual TString GetString(void* const aPropertyDataPtr, short nArrayIndex) const;
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const;
	virtual unsigned int GetValue(void* const aPropertyDataPtr, short nArrayIndex) const;
	virtual void SetValue(void* aPropertyDataPtr, bool fOn, short nArrayIndex) const;
protected:
	virtual unsigned int& GetData(void* const aPropertyDataPtr) const;
	virtual bool IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void* aPropertyDataPtrDefault, short nArrayIndex);
	virtual void Serialize(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex);
	virtual void Constrain(void* aPropertyDataPtr, short nArrayIndex);
};

struct TProperty_Flags : public TPropertyTemplate<TProperty_Flags, unsigned int, TProperty, unsigned int>
{
	static TTypeInfoPrim GetRTTI();
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef TPropertyValueTemplate<TProperty_Flags, unsigned int, TPropertyTemplateSerialize<TProperty_Flags, unsigned int, TProperty, unsigned int> > Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const TProperty_Flags* CheckRTTI();
	typedef TArray<TProperty_FlagBit *> TPropertyFlagBitArray;
	const char* pCreatedFile;
	int nCreatedLine;
	TArray<TProperty_FlagBit *> dBitList;
	bool m_bDestroyChildren;
	TProperty_Flags();
	TProperty_Flags(const char* _file, int _line);
	virtual ~TProperty_Flags();
	virtual void SetConstraints(const TArray<TProperty_FlagBit *>& aPropertyFlagBitArray);
	virtual void InitProperty(const TProperty* pProperty);
	virtual unsigned int GetPropType() const;
	virtual const char* GetPropTypeName() const;
	virtual TArray<TProperty_FlagBit *>* GetBits();
	virtual void SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex);
	virtual TString GetString(void* const pCurrent, short nArrayIndex) const;
	virtual unsigned int GetUninitValue() const;
protected:
	virtual void ConstrainItemData(void* aPropertyDataPtr, unsigned int& nData);
};

struct TProperty_Controller : public TPropertyTemplateBase<TProperty_Controller, TControllerInterface<int, void>, TProperty, int>
{
	static TTypeInfoPrim GetRTTI();
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef TPropertyTemplateBase<TProperty_Controller, TControllerInterface<int, void>, TProperty, int> Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const TProperty_Controller* CheckRTTI();
	typedef TArray<TControllerInterface<int, void> > TDataArray;
	typedef TArray<char const *> TGroupDescArray;
	typedef TArray<TProperty_Group *> TPropertyGroupArray;
	typedef TArray<TControllerHandler> TControllerHandlerArray;
	const char* pCreatedFile;
	int nCreatedLine;
	TArray<char const *> dDesc;
	TArray<TProperty_Group *> dChild;
	TArray<TControllerHandler> dControllerHandlers;
	bool m_bDestroyChildren;
	TProperty_Controller();
	TProperty_Controller(const char* _file, int _line);
	virtual ~TProperty_Controller();
	virtual void SetConstraints(const TArray<char const *>& aGroupDescArray, const TArray<TProperty_Group *>& aPropertyGroupArray, const TArray<TControllerHandler>& aControllerHandlerArray);
	virtual void InitProperty(const TProperty* pProperty);
	virtual unsigned int GetPropType() const;
	virtual const char* GetPropTypeName() const;
	virtual void SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex);
	virtual TString GetString(void* const pCurrent, short nArrayIndex) const;
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const;
	virtual TArray<TProperty *>* GetChildren();
	virtual void AddChildGroup(const char* pszDesc, TProperty_Group* pChild, const TControllerHandler& aControllerHandler);
	virtual TControllerInterface<int, void>& GetController(void* const aPropertyDataPtr, short nArrayIndex) const;
	virtual TControllerInterface<int, void>* GetSafeControllerPtr(void* const aPropertyDataPtr, short nArrayIndex) const;
	virtual void* GetPropertyDataPtrForChildGroup(void* const aPropertyDataPtr, short nArrayIndex) const;
	virtual int GetValue(void* const aPropertyDataPtr, short nArrayIndex) const;
	virtual void SetValue(void* aPropertyDataPtr, const int& nValue, short nArrayIndex);
	virtual void UpdateRefLinks(void* const, THash<unsigned char *>&, int);
	virtual bool IsRef(void* const, unsigned char*, int);
	virtual void UpdateRef(void* const, unsigned char*, unsigned char*, int);
	virtual void AccumulateRef(void* const, TArray<unsigned char *>&, int);
protected:
	virtual bool IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void* aPropertyDataPtrDefault, short nArrayIndex);
	virtual void SerializeList(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault);
	virtual void SerializeItem(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex);
	virtual void ConstrainItem(void* aPropertyDataPtr, short nArrayIndex);
};

struct TProperty_Vector : public TPropertyTemplate<TProperty_Vector, TVector, TProperty, TVector>
{
	static TTypeInfoPrim GetRTTI();
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef TPropertyValueTemplate<TProperty_Vector, TVector, TPropertyTemplateSerialize<TProperty_Vector, TVector, TProperty, TVector> > Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const TProperty_Vector* CheckRTTI();
	TProperty_Vector();
	virtual ~TProperty_Vector();
	virtual unsigned int GetPropType() const;
	virtual const char* GetPropTypeName() const;
	virtual void SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex);
	virtual TString GetString(void* const pCurrent, short nArrayIndex) const;
	virtual TVector GetUninitValue() const;
protected:
	virtual void ConstrainItemData(void* aPropertyDataPtr, TVector& tvData);
};

struct TProperty_Transform : public TPropertyTemplate<TProperty_Transform, TMatrix4, TProperty, TMatrix4>
{
	static TTypeInfoPrim GetRTTI();
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef TPropertyValueTemplate<TProperty_Transform, TMatrix4, TPropertyTemplateSerialize<TProperty_Transform, TMatrix4, TProperty, TMatrix4> > Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const TProperty_Transform* CheckRTTI();
	TProperty_Transform();
	virtual ~TProperty_Transform();
	virtual unsigned int GetPropType() const;
	virtual const char* GetPropTypeName() const;
	virtual void SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex);
	virtual TString GetString(void* const pCurrent, short nArrayIndex) const;
	virtual TMatrix4 GetUninitValue() const;
protected:
	virtual void ConstrainItemData(void* aPropertyDataPtr, TMatrix4& tmData);
};

struct TProperty_Resource : public TProperty
{
	static TTypeInfoPrim GetRTTI();
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef TProperty Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const TProperty_Resource* CheckRTTI();
	const char* pszPath;
	const char* pszInitialFolder;
	const char* pszExt;
	TProperty_Resource();
	virtual ~TProperty_Resource();
	virtual void SetConstraints(const char* _pszPath, const char* _pszInitialFolder, const char* _pszExt);
	virtual void InitProperty(const TProperty* pProperty);
	virtual const char* GetPropTypeName() const;
	virtual unsigned int GetPropType() const;
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const;
	virtual void SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex);
	virtual TString GetString(void* const pCurrent, short nArrayIndex) const;
	virtual TString GetConstraintsString() const;
	virtual TString GetValue(void* const, short) const = 0;
	virtual void SetValue(void*, const TString&, short) = 0;
};

struct TProperty_ResourceString : public TPropertyTemplate<TProperty_ResourceString, TString, TProperty_Resource, TString>
{
	static TTypeInfoPrim GetRTTI();
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef TPropertyValueTemplate<TProperty_ResourceString, TString, TPropertyTemplateSerialize<TProperty_ResourceString, TString, TProperty_Resource, TString> > Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const TProperty_ResourceString* CheckRTTI();
	virtual unsigned int GetPropType() const;
	virtual TString GetUninitValue() const;
protected:
	virtual void ConstrainItemData(void* aPropertyDataPtr, TString& strData);
	virtual void SerializeList(TArchive& aArchive, TArray<TString>& aDataArray);
	virtual void SerializeItem(TArchive& aArchive, TString& strData);
	virtual void RemapResource(TString& strData);
};

struct TProperty_EngineResource : public TProperty_ResourceString
{
	static TTypeInfoPrim GetRTTI();
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef TProperty_ResourceString Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const TProperty_EngineResource* CheckRTTI();
protected:
	virtual void RemapResource(TString& strData);
};

struct TProperty_Image : public TProperty_EngineResource
{
	static TTypeInfoPrim GetRTTI();
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef TProperty_EngineResource Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const TProperty_Image* CheckRTTI();
	TProperty_Image();
	virtual ~TProperty_Image();
	virtual TProperty* NewProperty() const;
	virtual const char* GetPropTypeName() const;
	virtual unsigned int GetPropType() const;
};

struct TProperty_Material : public TProperty_EngineResource
{
	static TTypeInfoPrim GetRTTI();
	virtual TTypeInfoPrim GetTypeInfo() const;
	typedef TProperty_EngineResource Parent;
	virtual bool IsTypeOf(TTypeInfoPrim) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	static const char* GetRTTIName();
	virtual const char* GetTypeName();
	static const TProperty_Material* CheckRTTI();
	TProperty_Material();
	virtual ~TProperty_Material();
	virtual TProperty* NewProperty() const;
	virtual const char* GetPropTypeName() const;
	virtual unsigned int GetPropType() const;
};


// This family uses name-based RTTI with no separate type ID.
#define PROPERTY_TEMPLATE_RTTI(Class) \
	inline TTypeInfoPrim Class::GetRTTI() { return TTypeInfoPrim(#Class, sizeof(#Class), 0); } \
	inline TTypeInfoPrim Class::GetTypeInfo() const { return GetRTTI(); } \
	inline bool Class::IsTypeOf(TTypeInfoPrim aTypeInfo) const { return GetRTTI() == aTypeInfo || Parent::IsTypeOf(aTypeInfo); } \
	inline TTypeInfoPrim Class::GetParentTypeInfo() const { return Parent::GetRTTI(); } \
	inline const char* Class::GetRTTIName() { return #Class; } \
	inline const char* Class::GetTypeName() { return GetRTTIName(); }

PROPERTY_TEMPLATE_RTTI(TProperty_Bool)
PROPERTY_TEMPLATE_RTTI(TProperty_Integer)
PROPERTY_TEMPLATE_RTTI(TProperty_ShortInteger)
PROPERTY_TEMPLATE_RTTI(TProperty_Float)
PROPERTY_TEMPLATE_RTTI(TProperty_Color)
PROPERTY_TEMPLATE_RTTI(TProperty_ColorModel)
PROPERTY_TEMPLATE_RTTI(TProperty_String)
PROPERTY_TEMPLATE_RTTI(TProperty_LongString)
PROPERTY_TEMPLATE_RTTI(TProperty_IDString)
PROPERTY_TEMPLATE_RTTI(TProperty_LongIDString)
PROPERTY_TEMPLATE_RTTI(TProperty_Transform)
PROPERTY_TEMPLATE_RTTI(TProperty_Vector)

PROPERTY_TEMPLATE_RTTI(TProperty_DropList)
PROPERTY_TEMPLATE_RTTI(TProperty_StringDropList)
PROPERTY_TEMPLATE_RTTI(TProperty_DropIDList)
PROPERTY_TEMPLATE_RTTI(TProperty_StringDropIDList)
PROPERTY_TEMPLATE_RTTI(TProperty_DynamicDropIDStrList)
PROPERTY_TEMPLATE_RTTI(TProperty_DataDropIDStrList)
PROPERTY_TEMPLATE_RTTI(TProperty_DynamicDropList)
PROPERTY_TEMPLATE_RTTI(TProperty_DataDropList)
PROPERTY_TEMPLATE_RTTI(TProperty_Resource)
PROPERTY_TEMPLATE_RTTI(TProperty_ResourceString)
PROPERTY_TEMPLATE_RTTI(TProperty_EngineResource)
PROPERTY_TEMPLATE_RTTI(TProperty_Image)

PROPERTY_TEMPLATE_RTTI(TProperty_Material)
PROPERTY_TEMPLATE_RTTI(TProperty_FlagBit)
PROPERTY_TEMPLATE_RTTI(TProperty_Flags)
PROPERTY_TEMPLATE_RTTI(TProperty_Group)
PROPERTY_TEMPLATE_RTTI(TProperty_Controller)



inline TProperty_Bool::TProperty_Bool() {}
inline TProperty_Bool::~TProperty_Bool() {}
inline unsigned int TProperty_Bool::GetPropType() const { return eptBool; }
inline const char* TProperty_Bool::GetPropTypeName() const { return "Boolean"; }
inline bool TProperty_Bool::GetUninitValue() const { return false; }

inline TProperty_Integer::TProperty_Integer() {}
inline TProperty_Integer::~TProperty_Integer() {}
inline unsigned int TProperty_Integer::GetPropType() const { return eptInteger; }
inline const char* TProperty_Integer::GetPropTypeName() const { return "Integer"; }
inline int TProperty_Integer::GetUninitValue() const { return MathRange(nMin, 0, nMax); }

inline TProperty_ShortInteger::TProperty_ShortInteger() {}
inline TProperty_ShortInteger::~TProperty_ShortInteger() {}
inline unsigned int TProperty_ShortInteger::GetPropType() const { return eptShortInteger; }
inline const char* TProperty_ShortInteger::GetPropTypeName() const { return "Short Integer"; }
inline short TProperty_ShortInteger::GetUninitValue() const { return MathRange(nMin, 0, nMax); }

inline TProperty_Float::TProperty_Float() {}
inline TProperty_Float::~TProperty_Float() {}
inline unsigned int TProperty_Float::GetPropType() const { return eptFloat; }
inline const char* TProperty_Float::GetPropTypeName() const { return "Real"; }
inline float TProperty_Float::GetUninitValue() const { return MathRange(fMin, 0.0f, fMax); }

inline TProperty_Color::TProperty_Color() {}
inline TProperty_Color::~TProperty_Color() {}
inline unsigned int TProperty_Color::GetPropType() const { return eptColor; }
inline const char* TProperty_Color::GetPropTypeName() const { return "Color"; }
inline TRGB TProperty_Color::GetUninitValue() const { return TRGB(0.0f, 0.0f, 0.0f); }

inline TProperty_ColorModel::TProperty_ColorModel() {}
inline TProperty_ColorModel::~TProperty_ColorModel() {}
inline unsigned int TProperty_ColorModel::GetPropType() const { return eptColorModel; }
inline const char* TProperty_ColorModel::GetPropTypeName() const { return "ColorModel"; }
inline TColorModel TProperty_ColorModel::GetUninitValue() const { return TColorModel(); }

inline TProperty_String::~TProperty_String() {}
inline unsigned int TProperty_String::GetPropType() const { return eptString; }
inline const char* TProperty_String::GetPropTypeName() const { return "String"; }
inline TString TProperty_String::GetUninitValue() const { return TString(""); }

inline TProperty_LongString::~TProperty_LongString() {}
inline unsigned int TProperty_LongString::GetPropType() const { return eptString; }
inline const char* TProperty_LongString::GetPropTypeName() const { return "String"; }
inline TString TProperty_LongString::GetUninitValue() const { return TString(""); }

inline TProperty_IDString::~TProperty_IDString() {}
inline unsigned int TProperty_IDString::GetPropType() const { return eptString; }
inline const char* TProperty_IDString::GetPropTypeName() const { return "String"; }
inline TIDString TProperty_IDString::GetUninitValue() const { return TIDString(""); }

inline TProperty_LongIDString::~TProperty_LongIDString() {}
inline unsigned int TProperty_LongIDString::GetPropType() const { return eptString; }
inline const char* TProperty_LongIDString::GetPropTypeName() const { return "String"; }
inline TIDString TProperty_LongIDString::GetUninitValue() const { return TIDString(""); }

inline TProperty_Transform::TProperty_Transform() {}
inline TProperty_Transform::~TProperty_Transform() {}
inline unsigned int TProperty_Transform::GetPropType() const { return eptTransform; }
inline const char* TProperty_Transform::GetPropTypeName() const { return "Transform"; }
inline TMatrix4 TProperty_Transform::GetUninitValue() const { return TMatrix4(true); }

inline TProperty_Vector::TProperty_Vector() {}
inline TProperty_Vector::~TProperty_Vector() {}
inline unsigned int TProperty_Vector::GetPropType() const { return eptVector; }
inline const char* TProperty_Vector::GetPropTypeName() const { return "Vector"; }
inline TVector TProperty_Vector::GetUninitValue() const { return TVector(0.0f, 0.0f, 0.0f); }

inline TProperty_DropList::TProperty_DropList() {}
inline TProperty_DropList::~TProperty_DropList() {}
inline unsigned int TProperty_DropList::GetPropType() const { return eptDropList; }
inline const char* TProperty_DropList::GetPropTypeName() const { return "Drop List"; }
inline int TProperty_DropList::GetUninitValue() const { return 0; }

inline TProperty_StringDropList::TProperty_StringDropList() {}
inline TProperty_StringDropList::~TProperty_StringDropList() {}
inline unsigned int TProperty_StringDropList::GetPropType() const { return eptDropList; }
inline const char* TProperty_StringDropList::GetPropTypeName() const { return "Drop List"; }
inline TString TProperty_StringDropList::GetUninitValue() const { return TString(dChoose[0]); }

inline TProperty_DropIDList::TProperty_DropIDList() {}
inline TProperty_DropIDList::~TProperty_DropIDList() {}
inline unsigned int TProperty_DropIDList::GetPropType() const { return eptDropList; }
inline const char* TProperty_DropIDList::GetPropTypeName() const { return "Drop List"; }
inline int TProperty_DropIDList::GetUninitValue() const { return 0; }

inline TProperty_StringDropIDList::TProperty_StringDropIDList() {}
inline TProperty_StringDropIDList::~TProperty_StringDropIDList() {}
inline unsigned int TProperty_StringDropIDList::GetPropType() const { return eptDropList; }
inline const char* TProperty_StringDropIDList::GetPropTypeName() const { return "Drop List"; }
inline TIDString TProperty_StringDropIDList::GetUninitValue() const { return dChoose[0]; }

inline TProperty_DynamicDropIDStrList::TProperty_DynamicDropIDStrList() {}
inline TProperty_DynamicDropIDStrList::~TProperty_DynamicDropIDStrList() {}
inline unsigned int TProperty_DynamicDropIDStrList::GetPropType() const { return eptDropList; }
inline const char* TProperty_DynamicDropIDStrList::GetPropTypeName() const { return "Drop List"; }
inline TIDString TProperty_DynamicDropIDStrList::GetUninitValue() const { return (*m_pDropIDStrArray)[0]; }

inline TProperty_DataDropIDStrList::TProperty_DataDropIDStrList() { m_nIDStrArrayOffset = -1; }
inline TProperty_DataDropIDStrList::~TProperty_DataDropIDStrList() {}
inline unsigned int TProperty_DataDropIDStrList::GetPropType() const { return eptDropList; }
inline const char* TProperty_DataDropIDStrList::GetPropTypeName() const { return "Drop List"; }
inline TIDString TProperty_DataDropIDStrList::GetUninitValue() const { return TIDStringLiteral(""); }

inline TProperty_DynamicDropList::TProperty_DynamicDropList() {}
inline TProperty_DynamicDropList::~TProperty_DynamicDropList() {}
inline unsigned int TProperty_DynamicDropList::GetPropType() const { return eptDropList; }
inline const char* TProperty_DynamicDropList::GetPropTypeName() const { return "Drop List"; }
inline TString TProperty_DynamicDropList::GetUninitValue() const { return TString((*m_pDropStringArray)[0]); }

inline TProperty_DataDropList::TProperty_DataDropList() { m_nStringArrayOffset = -1; }
inline TProperty_DataDropList::~TProperty_DataDropList() {}
inline unsigned int TProperty_DataDropList::GetPropType() const { return eptDropList; }
inline const char* TProperty_DataDropList::GetPropTypeName() const { return "Drop List"; }
inline TString TProperty_DataDropList::GetUninitValue() const { return TString(""); }

inline TProperty_Resource::TProperty_Resource() : pszPath(0), pszInitialFolder(0), pszExt(0) {}
inline TProperty_Resource::~TProperty_Resource() {}
inline const char* TProperty_Resource::GetPropTypeName() const { return "Resource"; }
inline unsigned int TProperty_Resource::GetPropType() const { return eptResource; }

inline unsigned int TProperty_ResourceString::GetPropType() const { return eptResourceString; }
inline TString TProperty_ResourceString::GetUninitValue() const { return TString(""); }
inline void TProperty_ResourceString::RemapResource(TString&) {}

inline TProperty_Image::TProperty_Image() { pszExt = ".syt"; }
inline TProperty_Image::~TProperty_Image() {}
inline TProperty* TProperty_Image::NewProperty() const { return new TProperty_Image; }
inline const char* TProperty_Image::GetPropTypeName() const { return "Image"; }
inline unsigned int TProperty_Image::GetPropType() const { return eptImage; }

inline TProperty_Material::TProperty_Material() { pszExt = ".mat"; }
inline TProperty_Material::~TProperty_Material() {}
inline TProperty* TProperty_Material::NewProperty() const { return new TProperty_Material; }
inline const char* TProperty_Material::GetPropTypeName() const { return "Material"; }
inline unsigned int TProperty_Material::GetPropType() const { return eptMaterial; }

inline TProperty_FlagBit::~TProperty_FlagBit() {}
inline unsigned int TProperty_FlagBit::GetPropType() const { return eptFlagBit; }
inline const char* TProperty_FlagBit::GetPropTypeName() const { return "Bit"; }

inline TProperty_Flags::TProperty_Flags()
{
	m_bDestroyChildren = false;
}

inline TProperty_Flags::TProperty_Flags(const char* _file, int _line)
{
	pCreatedFile = _file;
	nCreatedLine = _line;
	m_bDestroyChildren = false;
}

inline TProperty_Flags::~TProperty_Flags()
{
	if (m_bDestroyChildren)
		UnregisterPropertyArray(reinterpret_cast<TArray<TProperty*>&>(dBitList));
}

inline unsigned int TProperty_Flags::GetPropType() const { return eptFlags; }
inline const char* TProperty_Flags::GetPropTypeName() const { return "Flags"; }
inline TArray<TProperty_FlagBit*>* TProperty_Flags::GetBits() { return &dBitList; }
inline unsigned int TProperty_Flags::GetUninitValue() const { return 0; }

inline TProperty_Group::~TProperty_Group() {}

inline TProperty_Controller::TProperty_Controller()
{
	m_bDestroyChildren = false;
}

inline TProperty_Controller::TProperty_Controller(const char* _file, int _line)
{
	pCreatedFile = _file;
	nCreatedLine = _line;
	m_bDestroyChildren = false;
}

inline TProperty_Controller::~TProperty_Controller()
{
	if (m_bDestroyChildren)
		UnregisterPropertyArray(reinterpret_cast<TArray<TProperty*>&>(dChild));
}

inline unsigned int TProperty_Controller::GetPropType() const { return eptController; }
inline const char* TProperty_Controller::GetPropTypeName() const { return "Controller"; }

PROPERTY_TEMPLATE_RTTI(TProperty_FilterGroupInterface)
PROPERTY_TEMPLATE_RTTI(TProperty_FilterGroup)
PROPERTY_TEMPLATE_RTTI(TProperty_FilterGroupBool)
PROPERTY_TEMPLATE_RTTI(TProperty_IGroup)
PROPERTY_TEMPLATE_RTTI(TProperty_IGroupPtr)

#undef PROPERTY_TEMPLATE_RTTI

inline TProperty_FilterGroupInterface::~TProperty_FilterGroupInterface() {}
inline unsigned int TProperty_FilterGroupInterface::GetMaxLabelCount() const { return 256; }
inline unsigned int TProperty_FilterGroupInterface::GetPropType() const { return eptFilterGroup; }
inline const char* TProperty_FilterGroupInterface::GetPropTypeName() const { return "Filter Group"; }

inline TProperty_FilterGroup::~TProperty_FilterGroup() {}
inline TProperty_FilterGroupBool::~TProperty_FilterGroupBool() {}
inline unsigned int TProperty_FilterGroupBool::GetMaxLabelCount() const { return 2; }

inline TProperty_IGroup::TProperty_IGroup(const char* _file, int _line)
	: TProperty_GroupInterface(_file, _line)
{
}

inline TProperty_IGroup::~TProperty_IGroup() {}

inline TProperty_IGroupPtr::TProperty_IGroupPtr(const char* _file, int _line)
	: TProperty_GroupInterface(_file, _line)
{
}

inline TProperty_IGroupPtr::~TProperty_IGroupPtr() {}

#endif
