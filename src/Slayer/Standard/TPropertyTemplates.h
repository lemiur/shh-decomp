#ifndef TPROPERTYTEMPLATES_H
#define TPROPERTYTEMPLATES_H

#include "TProperty.h"
#include "StdArchive.h"
#include "StdDynArray.hpp"
#include "StdIDString.hpp"
#include "StdMathMatrix.h"
#include "StdString.h"
#include "TColorModel.h"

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

#endif
