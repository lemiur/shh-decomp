#ifndef TPROPERTY_H
#define TPROPERTY_H

#include "StdRtti.h"
#include "StdAssert.h"
#include "StdDynArray.h"
#include "StdArchive.h"

template <class T> struct TArray;
template <class T> struct THash;

struct TTypeInfoPrim;
struct TPropertySystem;
struct TString;
struct TArchive;
struct TProperty : public TRTTI /* +0x0 */ {
	RTTI_DECLARE_NO_ID(TProperty, TRTTI)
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
// A property that contains other properties, such as a struct shown as an expandable group.
struct TProperty_GroupInterface : public TProperty
{
	RTTI_DECLARE_NO_ID(TProperty_GroupInterface, TProperty)

	const char* pCreatedFile;
	int nCreatedLine;
	TArray<TProperty*> dChild;
	bool m_bDestroyChildren;
	// Starts as an empty group that will not delete its children.
	TProperty_GroupInterface() { pCreatedFile = 0; nCreatedLine = 0; m_bDestroyChildren = false; } // FUNCTION: SHH 0x100f51e0 // The original-unit byte and referent check is pending.
	TProperty_GroupInterface(const char* _file, int _line) { pCreatedFile = _file; nCreatedLine = _line; m_bDestroyChildren = false; }
	virtual ~TProperty_GroupInterface() { if (m_bDestroyChildren) ClearAndDelete(dChild); }
	virtual void SetConstraints(const TArray<TProperty*>& aPropertyArray);
	virtual void InitProperty(const TProperty* pProperty);
	virtual int GetListLength(void* const aPropertyDataPtr) const;
	virtual unsigned int GetPropType() const;
	virtual const char* GetPropTypeName() const { return "Group"; }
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
// Remembers a parent property and the start address of the data that its children describe.
inline TPropertyInstanceInfo::TPropertyInstanceInfo(TProperty* _pParent, void* _aPropertyDataPtr)
	: pParent(_pParent), aPropertyDataPtr(_aPropertyDataPtr)
{
}
// Creates and destroys the data object behind one of the choices of a controller property.
struct TControllerHandler
{
	void* (*aConstructor)();
	void (*aDestructor)(void*);

	TControllerHandler() : aConstructor(0), aDestructor(0) {}
	TControllerHandler(void* (*_aConstructor)(), void (*_aDestructor)(void*))
		: aConstructor(_aConstructor), aDestructor(_aDestructor) {}
	TControllerHandler(const TControllerHandler& aControllerHandler)
		: aConstructor(aControllerHandler.aConstructor), aDestructor(aControllerHandler.aDestructor) {}
};
// Name and handler of one choice of a controller property.
struct TControllerItemData
{
	const char* pszDesc;
	TControllerHandler aControllerHandler;
};

// Only TControllerInterface<int,void> is recorded (tproperty.h:105-114), so which template parameter is the
// trait and which the data type is read off that one instance.
template <class TTrait, class TData>
struct TControllerInterface {
	typedef TControllerInterface<int, void> TControllerTrait;
	TControllerInterface(); // tproperty.h:105
	~TControllerInterface(); // tproperty.h:106
	TControllerInterface<int, void>* GetController() { return reinterpret_cast<TControllerInterface<int, void>*>(this); }
	TTrait GetTrait();
	TTrait GetTrait() const; // tproperty.h:111
	TData* GetData();
	TData* GetData() const; // tproperty.h:114
protected: friend struct TProperty_Controller;
	TTrait m_nTrait; /* +0x000 */
	TData* m_pData; /* +0x004 */
}; // sizeof 0x8
// Starts with no choice made: trait -1 and no data.
template <class TTrait, class TData>
inline TControllerInterface<TTrait, TData>::TControllerInterface()
	: m_nTrait(static_cast<TTrait>(-1)), m_pData(0)
{
}
// Does not delete the data; TProperty_Controller does that when the choice changes.
template <class TTrait, class TData>
inline TControllerInterface<TTrait, TData>::~TControllerInterface()
{
}
// Returns the index of the current choice, or -1 when nothing has been chosen.
template <class TTrait, class TData>
inline TTrait TControllerInterface<TTrait, TData>::GetTrait()
{
	return m_nTrait;
}
// Const version of the accessor above.
template <class TTrait, class TData>
inline TTrait TControllerInterface<TTrait, TData>::GetTrait() const
{
	return m_nTrait;
}
// Returns the data object of the current choice, which may be null.
template <class TTrait, class TData>
inline TData* TControllerInterface<TTrait, TData>::GetData()
{
	return m_pData;
}
// Const version of the accessor above.
template <class TTrait, class TData>
inline TData* TControllerInterface<TTrait, TData>::GetData() const
{
	return m_pData;
}
// Base for data that can refer to other objects. By default it holds no references.
struct TRefLinkBase
{

	virtual void Serialize(TArchive&) = 0;
	virtual void UpdateRefLinks(THash<unsigned char *>&, unsigned int) {}
	virtual bool IsRef(unsigned char* nRef, unsigned int nRefType) { return false; }
	virtual void UpdateRef(unsigned char*, unsigned char*, unsigned int nRefType) {}
	virtual void AccumulateRef(TArray<unsigned char *>&, unsigned int nRefType) {}

};
#include "StdSimple.h"

enum EPropType {
	eptBool = 0,
	eptInteger = 1,
	eptShortInteger = 2,
	eptFloat = 3,
	eptString = 4,
	eptDropList = 5,
	eptGroup = 6,
	eptFlagBit = 7,
	eptFlags = 8,
	eptController = 9,
	eptColor = 10,
	eptTransform = 11,
	eptResource = 12,
	eptResourceString = 13,
	eptData = 14,
	eptDataPtr = 15,
	eptColorModel = 16,
	eptFilterGroup = 17,
	eptImage = 18,
	eptMaterial = 19,
	eptVector = 20,
	eptTotal = 21,
};
inline unsigned int TProperty_GroupInterface::GetPropType() const { return eptGroup; }
inline void TProperty_GroupInterface::SetString(const TString&, void* const, short) { Warning(WARNING_LevelDesign, TErrorString(TString("Unable to set property %s because it is a Group", pszDesc))); }







































// Asserts and returns -1: a plain property is not a list. List properties override this.
inline int TProperty::AddItem(void* const, void* const) // FUNCTION: SHH 0x100c79b0
{
	ASSERTMSG(false, TString("TProperty - not a list!"));
	return -1;
}















// TPropertyTemplateBase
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



// Appends an item to the list, gives it the default value for that position and returns its index.
template <class TClass, class TData, class TBase, class TValue>
inline int TPropertyTemplateBase<TClass, TData, TBase, TValue>::AddItem(void* const aPropertyDataPtr, void* const aPropertyDataPtrDefault)
{
	int nIndex = GetList(aPropertyDataPtr).Add(TData());

	this->SetToDefault(aPropertyDataPtr, aPropertyDataPtrDefault, nIndex);

	return nIndex;
}
template <class TClass, class TData, class TBase, class TValue>
inline void TPropertyTemplateBase<TClass, TData, TBase, TValue>::RemoveItem(void* const aPropertyDataPtr, short nArrayIndex)
{
	GetList(aPropertyDataPtr).Remove(nArrayIndex);
}
template <class TClass, class TData, class TBase, class TValue>
inline int TPropertyTemplateBase<TClass, TData, TBase, TValue>::GetListLength(void* const aPropertyDataPtr) const
{
	return GetList(aPropertyDataPtr).Length();
}
template <class TClass, class TData, class TBase, class TValue>
inline void TPropertyTemplateBase<TClass, TData, TBase, TValue>::SetToDefault(void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex)
{
	SetValue(aPropertyDataPtr, GetValue(aPropertyDataPtrDefault, nArrayIndex), nArrayIndex);
}


// Reads or writes the whole list when the property is a list and the index is -1, otherwise a single item.
template <class TClass, class TData, class TBase, class TValue>
inline void TPropertyTemplateBase<TClass, TData, TBase, TValue>::Serialize(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex)
{
	if (this->maxItem && nArrayIndex == -1)
	{
		SerializeList(aArchive, aPropertyDataPtr, aPropertyDataPtrDefault);
	}
	else
	{
		SerializeItem(aArchive, aPropertyDataPtr, aPropertyDataPtrDefault, nArrayIndex);
	}
}
template <class TClass, class TData, class TBase, class TValue>
inline void TPropertyTemplateBase<TClass, TData, TBase, TValue>::Constrain(void* aPropertyDataPtr, short nArrayIndex)
{
	if (this->maxItem && nArrayIndex == -1)
	{
		for (int ii = 0, iTotal = GetListLength(aPropertyDataPtr); ii < iTotal; ++ii)
		{
			ConstrainItem(aPropertyDataPtr, ii);
		}

	}
	else
	{
		ConstrainItem(aPropertyDataPtr, nArrayIndex);
	}
}
template <class TClass, class TData, class TBase, class TValue>
inline TArray<TData>& TPropertyTemplateBase<TClass, TData, TBase, TValue>::GetList(void* const aPropertyDataPtr) const
{
	ASSERT(aPropertyDataPtr);
	return *static_cast<TDataArray*>(this->GetPropertyDataPtr(aPropertyDataPtr));
}
// Returns the field itself, or the item at the given index when the property is a list.
template <class TClass, class TData, class TBase, class TValue>
inline TData& TPropertyTemplateBase<TClass, TData, TBase, TValue>::GetData(void* const aPropertyDataPtr, short nArrayIndex) const {
	ASSERT(aPropertyDataPtr);
	return this->maxItem ? GetList(aPropertyDataPtr)[nArrayIndex] : *static_cast<TData*>(this->GetPropertyDataPtr(aPropertyDataPtr));
}

// tproperty.h:318
template <class TClass, class TData, class TBase, class TValue>
inline TProperty* TPropertyTemplateBase<TClass, TData, TBase, TValue>::NewProperty() const
{
	return new TClass;
}

// tproperty.h:390
template <class TClass, class TData, class TBase, class TValue>
inline bool TPropertyTemplateBase<TClass, TData, TBase, TValue>::IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void* aPropertyDataPtrDefault, short nArrayIndex)
{
	return GetValue(aPropertyDataPtr, nArrayIndex) == rtti_cast<TClass>(pProperty2)->GetValue(aPropertyDataPtr2, nArrayIndex);
}
















// Asserts and returns 0: a plain group is not a list. TProperty_GroupList overrides this.
inline int TProperty_GroupInterface::GetListLength(void* const aPropertyDataPtr) const // FUNCTION: SHH 0x100d6400
{
	ASSERTMSG(false, TString("TPropertyGroup - not a list!"));
	return 0;
}

// A list of records, each edited as a group of child properties (tproperty.h:452).
template <class T>
struct TProperty_GroupList : public TPropertyTemplateBase<TProperty_GroupList<T>, T, TProperty_GroupInterface, T*>
{
	typedef TPropertyTemplateBase<TProperty_GroupList<T>, T, TProperty_GroupInterface, T*> TParentGroupTemplate;
	RTTI_DECLARE_NO_ID(TProperty_GroupList, TParentGroupTemplate)

	TProperty_GroupList() {}
	TProperty_GroupList(const char* _file, int _line) { this->pCreatedFile = _file; this->nCreatedLine = _line; }

	virtual TProperty* NewProperty() const { return new TProperty_GroupList<T>(this->pCreatedFile, this->nCreatedLine); }
	virtual void* GetPropertyDataPtrForItem(void* const aPropertyDataPtr, short nArrayIndex) const { return GetValue(aPropertyDataPtr, nArrayIndex); }

	virtual T* GetValue(void* const aPropertyDataPtr, short nArrayIndex) const
	{
		bool bUninit = true;

		if (aPropertyDataPtr && (!this->maxItem || (nArrayIndex >= 0 && nArrayIndex < this->GetListLength(aPropertyDataPtr))))
		{
			bUninit = false;
		}

		return bUninit ? 0 : &this->GetData(aPropertyDataPtr, nArrayIndex);
	}

	virtual void SetValue(void* aPropertyDataPtr, T* const& aValue, short nArrayIndex)
	{
		this->GetData(aPropertyDataPtr, nArrayIndex) = aValue ? *aValue : T();
	}

protected:
	virtual void SerializeList(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault)
	{
		int nTotal = this->GetListLength(aPropertyDataPtr);

		aArchive << nTotal;
		if (aArchive.IsReading())
		{
			this->GetList(aPropertyDataPtr).SetLength(nTotal, T());
		}

		for (int ii = 0; ii < nTotal; ++ii)
		{
			SerializeItem(aArchive, aPropertyDataPtr, aPropertyDataPtrDefault, ii);
		}
	}

	virtual void SerializeItem(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex)
	{
		TProperty_GroupInterface::SerializeItem(aArchive, GetPropertyDataPtrForItem(aPropertyDataPtr, nArrayIndex), GetPropertyDataPtrForItem(aPropertyDataPtrDefault, nArrayIndex));
	}

	virtual void ConstrainItem(void* aPropertyDataPtr, short nArrayIndex)
	{
		TProperty_GroupInterface::ConstrainItem(GetPropertyDataPtrForItem(aPropertyDataPtr, nArrayIndex));
	}
};
// Supplies the create and delete callbacks for a controller choice of type T.
template <class T>
struct TControllerItemInterface
{
	static void* PropConstructor() { return Constructor(); }
	static T* Constructor() { return new T; }
	static void Destructor(void* pItem) { delete static_cast<T*>(pItem); }
};


























// Common base of the properties for data that has its own serialization and can't be edited as text.
struct TProperty_DataInterface : public TProperty {
	RTTI_DECLARE_NO_ID(TProperty_DataInterface, TProperty)
};


// Property for a T stored inside the object. It saves the data through T::Serialize() and passes reference
// queries on to it.
template <class T>
struct TProperty_Data : public TProperty_DataInterface {
	RTTI_DECLARE_NO_ID(TProperty_Data, TProperty_DataInterface)


	TProperty_Data() {}
	virtual ~TProperty_Data() {}

	virtual TProperty* NewProperty() const { return new TProperty_Data<T>; }

	virtual unsigned int GetPropType() const { return eptData; }
	virtual const char* GetPropTypeName() const { return "Data"; }
	// Only warns: this kind of data has no text form to set it from.
	virtual void SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) { Warning(WARNING_LevelDesign, TString("Unable to set property %s because it is a Generic Data", pszDesc)); } // FUNCTION: SHH 0x107670a0
	virtual TString GetString(void* const aPropertyDataPtr, short nArrayIndex) const { return "{ Data! }"; }


	virtual int GetListLength(void* const aPropertyDataPtr) const { ASSERTMSG(false, TString("TProperty_Data - not a list!")); return 0; }

protected:
	virtual T& GetValue(void* const aPropertyDataPtr, short nArrayIndex) const { ASSERTMSG(!maxItem, TString("TProperty_Data - not a list!")); return *static_cast<T*>(GetPropertyDataPtr(aPropertyDataPtr)); }

	virtual void Serialize(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex) { aArchive.SizePush(); GetValue(aPropertyDataPtr, -1).Serialize(aArchive); aArchive.SizePop(); }




	virtual void Constrain(void* aPropertyDataPtr, short nArrayIndex) {}
	virtual void UpdateRefLinks(void* const aPropertyDataPtr, THash<unsigned char*>& aRefLinkHash, int nRefType) { GetValue(aPropertyDataPtr, -1).UpdateRefLinks(aRefLinkHash, nRefType); }
	virtual bool IsRef(void* const aPropertyDataPtr, unsigned char* nRef, int nRefType) { return GetValue(aPropertyDataPtr, -1).IsRef(nRef, nRefType); }
	virtual void UpdateRef(void* const aPropertyDataPtr, unsigned char* nRefOld, unsigned char* nRefNew, int nRefType) { GetValue(aPropertyDataPtr, -1).UpdateRef(nRefOld, nRefNew, nRefType); }
	virtual void AccumulateRef(void* const aPropertyDataPtr, TArray<unsigned char*>& aRefArray, int nRefType) { GetValue(aPropertyDataPtr, -1).AccumulateRef(aRefArray, nRefType); }
};




// Property for a T that the object points to. A null pointer simply holds no references.
template <class T>
struct TProperty_DataPtr : public TProperty_DataInterface {
	RTTI_DECLARE_NO_ID(TProperty_DataPtr, TProperty_DataInterface)


	TProperty_DataPtr() {}
	virtual ~TProperty_DataPtr() {}

	virtual TProperty* NewProperty() const { return new TProperty_DataPtr<T>; }

	virtual unsigned int GetPropType() const { return eptDataPtr; }
	virtual const char* GetPropTypeName() const { return "Data Ptr"; }

	virtual void SetString(const TString& strValue, void* const aPropertyDataPtr, short nArrayIndex) { Warning(WARNING_LevelDesign, TString("Unable to set property %s because it is a Generic Data", pszDesc)); }
	virtual TString GetString(void* const aPropertyDataPtr, short nArrayIndex) const { return "{ Data Ptr! }"; }

	virtual int GetListLength(void* const aPropertyDataPtr) const { ASSERTMSG(false, TString("TProperty_DataPtr - not a list!")); return 0; }

protected:
	virtual T*& GetValue(void* const aPropertyDataPtr, short nArrayIndex) const { ASSERTMSG(!maxItem, TString("TProperty_DataPtr - not a list!")); return *static_cast<T**>(GetPropertyDataPtr(aPropertyDataPtr)); }

	virtual void Serialize(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex) {
		aArchive.SizePush();
		aArchive << GetValue(aPropertyDataPtr, -1);
		aArchive.SizePop();
	}
	virtual void Constrain(void* aPropertyDataPtr, short nArrayIndex) {}
	virtual void UpdateRefLinks(void* const aPropertyDataPtr, THash<unsigned char*>& aRefLinkHash, int nRefType) { T* pValue = GetValue(aPropertyDataPtr, -1); if (pValue) pValue->UpdateRefLinks(aRefLinkHash, nRefType); }
	virtual bool IsRef(void* const aPropertyDataPtr, unsigned char* nRef, int nRefType) { return GetValue(aPropertyDataPtr, -1) ? GetValue(aPropertyDataPtr, -1)->IsRef(nRef, nRefType) : false; }
	virtual void UpdateRef(void* const aPropertyDataPtr, unsigned char* nRefOld, unsigned char* nRefNew, int nRefType) { T* pValue = GetValue(aPropertyDataPtr, -1); if (pValue) pValue->UpdateRef(nRefOld, nRefNew, nRefType); }
	virtual void AccumulateRef(void* const aPropertyDataPtr, TArray<unsigned char*>& aRefArray, int nRefType) { T* pValue = GetValue(aPropertyDataPtr, -1); if (pValue) pValue->AccumulateRef(aRefArray, nRefType); }
};
#endif
