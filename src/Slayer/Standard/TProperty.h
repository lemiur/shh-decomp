#ifndef TPROPERTY_H
#define TPROPERTY_H

#include "StdRTTI.h"
#include "StdDynArray.h"

template <class T> struct TArray;
template <class T> struct THash;

struct TTypeInfoPrim;
struct TPropertySystem;
struct TString;
struct TArchive;
struct TProperty : public TRTTI /* +0x0 */ {
	RTTI_DECLARE(TProperty, TRTTI)
	short offset; /* +0x004 */
	short maxItem; /* +0x006 */
	const char* pszDesc; /* +0x008 */
	unsigned short flags; /* +0x00C */
	short nInstanceCount; /* +0x00E */
	unsigned short nSlayEdPropType; /* +0x010 */
	const char* pszHelpText; // PC help text, +0x014
	TPropertySystem* pPropertySystemOwner; /* +0x018 */
	TProperty* pHashNext; /* +0x01C */
	TProperty* m_pPropertyNext; /* +0x020 */
	TProperty* m_pPropertyPrev; /* +0x024 */
	TProperty(); // tproperty.cpp:17
	virtual ~TProperty(); // override, tproperty.cpp:37
	virtual void Init(short _offset, const char* _pszDesc, unsigned short _flags); // vtbl slot 5, tproperty.cpp:182
	virtual void InitProperty(const TProperty* pProperty); // vtbl slot 6, tproperty.cpp:193
	virtual TProperty* DuplicateProperty() const; // vtbl slot 7, tproperty.cpp:209
	virtual TProperty* NewProperty() const = 0; // vtbl slot 8
	virtual unsigned int GetPropType() const = 0; // vtbl slot 9
	virtual const char* GetPropTypeName() const = 0; // vtbl slot 10
	virtual void SetString(const TString&, void* const, short) = 0; // vtbl slot 11
	virtual TString GetString(void* const, short) const = 0; // vtbl slot 12
	virtual TString GetConstraintsString() const; // vtbl slot 13, tproperty.cpp:388
	virtual const char* GetHelpText(); // vtbl slot 14, tproperty.cpp:220
	TProperty* SetHelpText(const char*); // PC; the X360 build has an inline _SetHelpText() (tproperty.h:253)
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const; // vtbl slot 15, tproperty.cpp:238
	virtual void SerializeProperty(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex); // vtbl slot 16, tproperty.cpp:393
	virtual void ConstrainProperty(void* aPropertyDataPtr, short nArrayIndex); // vtbl slot 17, tproperty.cpp:399
	virtual void SetToDefault(void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex); // vtbl slot 18, tproperty.cpp:256
	virtual TArray<TProperty *>* GetChildren(); // vtbl slot 19, tproperty.cpp:290
	virtual int GetListLength(void* const) const = 0; // vtbl slot 20
	virtual int AddItem(void* const aPropertyDataPtr, void* const aPropertyDataPtrDefault); // vtbl slot 21, tproperty.h:267
	virtual void RemoveItem(void* const aPropertyDataPtr, short nArrayIndex); // vtbl slot 22, tproperty.h:268
	virtual bool IsEqual(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void* aPropertyDataPtrDefault, short nArrayIndex); // vtbl slot 23, tproperty.cpp:295
	virtual bool IsSameAsDefault(void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex); // vtbl slot 24, tproperty.cpp:378
	virtual void* GetPropertyDataPtr(void* const aPropertyDataPtr) const; // vtbl slot 25, tproperty.h:273
	virtual bool IsPropertyReadOnly(); // vtbl slot 26, tproperty.h:274
	virtual void UpdateRefLinks(void* const aPropertyDataPtr, THash<unsigned char *>& aRefLinkHash, int nRefType); // vtbl slot 27, tproperty.h:276
	virtual bool IsRef(void* const aPropertyDataPtr, unsigned char* nRef, int nRefType); // vtbl slot 28, tproperty.h:277
	virtual void UpdateRef(void* const aPropertyDataPtr, unsigned char* nRefOld, unsigned char* nRefNew, int nRefType); // vtbl slot 29, tproperty.h:278
	virtual void AccumulateRef(void* const aPropertyDataPtr, TArray<unsigned char *>& aRefArray, int nRefType); // vtbl slot 30, tproperty.h:279
	virtual void Register(); // vtbl slot 31, tproperty.cpp:54
	virtual bool Unregister(); // vtbl slot 32, tproperty.cpp:72
	static TProperty* FindProperty(TArray<TProperty *>& aPropertyArray, int nOffset, bool bScanChildren); // tproperty.cpp:128
	static TProperty* FindProperty(TArray<TProperty *>& aPropertyArray, const char* pszDescription, bool bScanChildren); // tproperty.cpp:155
	static void UnregisterPropertyArray(TArray<TProperty *>& aPropertyArray); // tproperty.cpp:113
protected:
	virtual bool IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void* aPropertyDataPtrDefault, short nArrayIndex); // vtbl slot 33, tproperty.cpp:333
	virtual void Serialize(TArchive&, void*, void*, short) = 0; // vtbl slot 34
	virtual void Constrain(void*, short) = 0; // vtbl slot 35
	virtual TProperty* GetFirstProperty(); // vtbl slot 36, tproperty.cpp:41
	virtual void SetFirstProperty(TProperty* pProperty); // vtbl slot 37, tproperty.cpp:49
}; // sizeof 0x28

struct TProperty_GroupInterface : public TProperty
{
	RTTI_DECLARE_NO_ID(TProperty_GroupInterface, TProperty)

	const char* pCreatedFile;
	int nCreatedLine;
	TArray<TProperty*> dChild;
	bool m_bDestroyChildren;

	TProperty_GroupInterface();
	TProperty_GroupInterface(const char* _file, int _line);
	virtual ~TProperty_GroupInterface();
	virtual void SetConstraints(const TArray<TProperty*>& aPropertyArray);
	virtual void InitProperty(const TProperty* pProperty);
	virtual int GetListLength(void* const aPropertyDataPtr) const;
	virtual unsigned int GetPropType() const;
	virtual const char* GetPropTypeName() const;
	virtual void SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex);
	virtual TString GetString(void* const aPropertyDataPtr, short nArrayIndex) const;
	virtual int GetValidChildCount(void* const aPropertyDataPtr, short nArrayIndex) const;
	virtual bool IsChildValid(int nIndex, void* const aPropertyDataPtr, short nArrayIndex) const;
	virtual TArray<TProperty*>* GetChildren();
	virtual void* GetPropertyDataPtrForItem(void* const aPropertyDataPtr, short nArrayIndex) const = 0;
	virtual void UpdateRefLinks(void* const aPropertyDataPtr, THash<unsigned char*>& aRefLinkHash, int nRefType);
	virtual bool IsRef(void* const aPropertyDataPtr, unsigned char* nRef, int nRefType);
	virtual void UpdateRef(void* const aPropertyDataPtr, unsigned char* nRefOld, unsigned char* nRefNew, int nRefType);
	virtual void AccumulateRef(void* const aPropertyDataPtr, TArray<unsigned char*>& aRefArray, int nRefType);
protected:
	virtual bool IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void* aPropertyDataPtrDefault, short nArrayIndex);
	virtual void SerializeItem(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault);
	virtual void ConstrainItem(void* aPropertyDataPtr);
};

struct TProperty;
struct TPropertyInstanceInfo {
	TProperty* pParent; /* +0x000 */
	void* aPropertyDataPtr; /* +0x004 */
	TPropertyInstanceInfo(TProperty* _pParent, void* _aPropertyDataPtr); // tproperty.h:610
	TPropertyInstanceInfo();
}; // sizeof 0x8

// Only TControllerInterface<int,void> is recorded (tproperty.h:105-114), so which template parameter is the
// trait and which the data type is read off that one instance.
template <class TTrait, class TData>
struct TControllerInterface {
	typedef TControllerInterface<int, void> TControllerTrait;
	TControllerInterface(); // tproperty.h:105
	~TControllerInterface(); // tproperty.h:106
	TControllerInterface<int, void>* GetController();
	TTrait GetTrait() { return m_nTrait; }
	TTrait GetTrait() const; // tproperty.h:111
	TData* GetData() { return m_pData; }
	TData* GetData() const; // tproperty.h:114
protected:
	TTrait m_nTrait; /* +0x000 */
	TData* m_pData; /* +0x004 */
}; // sizeof 0x8

struct TRefLinkBase
{

	virtual void Serialize(TArchive&) = 0;
	virtual void UpdateRefLinks(THash<unsigned char *>&, unsigned int) {}
	virtual bool IsRef(unsigned char* nRef, unsigned int nRefType);
	virtual void UpdateRef(unsigned char*, unsigned char*, unsigned int nRefType);
	virtual void AccumulateRef(TArray<unsigned char *>&, unsigned int nRefType);



};

template <class TClass, class TData, class TBase, class TValue>
struct TPropertyTemplateBase : public TBase
{
	typedef TClass _TClass;
	typedef TData _TData;
	typedef TBase _TBase;
	typedef TValue _TValue;
	typedef TBase TParentTemplateBase;
	typedef TPropertyTemplateBase<TClass, TData, TBase, TValue> TParentTemplate;
	typedef TArray<TData> TDataArray;

	TPropertyTemplateBase() {}
	virtual TProperty* NewProperty() const;
	virtual int AddItem(void* const aPropertyDataPtr, void* const aPropertyDataPtrDefault);
	virtual void RemoveItem(void* const aPropertyDataPtr, short nArrayIndex);
	virtual int GetListLength(void* const aPropertyDataPtr) const;
	virtual void SetToDefault(void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex);
	virtual TValue GetValue(void* const aPropertyDataPtr, short nArrayIndex) const = 0;
	virtual void SetValue(void* aPropertyDataPtr, const TValue& aValue, short nArrayIndex) = 0;
	virtual void Serialize(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex);
	virtual void Constrain(void* aPropertyDataPtr, short nArrayIndex);

protected:
	virtual TDataArray& GetList(void* const aPropertyDataPtr) const;
	virtual TData& GetData(void* const aPropertyDataPtr, short nArrayIndex) const;
	virtual bool IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void* aPropertyDataPtrDefault, short nArrayIndex);
	virtual void SerializeList(TArchive&, void*, void*) = 0;
	virtual void SerializeItem(TArchive&, void*, void*, short) = 0;
	virtual void ConstrainItem(void*, short) = 0;
};

struct TControllerHandler
{
	void* (*aConstructor)();
	void (*aDestructor)(void*);

	TControllerHandler();
	TControllerHandler(void* (*_aConstructor)(), void (*_aDestructor)(void*));
	TControllerHandler(const TControllerHandler& aControllerHandler);
};

#endif
