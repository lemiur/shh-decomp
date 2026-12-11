#ifndef TPROPERTYSYSTEM_H
#define TPROPERTYSYSTEM_H

#include "StdDynArray.h"
#include "TProperty.h"

template <class T, class U> struct TControllerInterface;

struct TProperty;
struct TPropertyHandler;
struct TRGB;
struct TColorModel;
struct TString;
struct TIDString;
struct TMatrix4;
struct TVector;
struct TPropertyGroupInterface;
struct TControllerItemData;
struct TPropertySystem {
	friend struct TProperty;
	static void ConvertStringList(const char* const* const pszList, unsigned int nListCount, TArray<const char*>& aList); // tpropertysystem.cpp:193
	TPropertySystem(); // tpropertysystem.cpp:15
	virtual ~TPropertySystem(); // vtbl slot 0, tpropertysystem.cpp:22
	virtual const char* GetScriptName(); // vtbl slot 1, tpropertysystem.cpp:81
	virtual TPropertySystem* GetParentPropertySystem(); // vtbl slot 2, tpropertysystem.cpp:86
protected:
public:
	virtual TProperty* FindProperty(const char* pszDescription, bool bScanChildren); // vtbl slot 5, tpropertysystem.cpp:26
	virtual TProperty* FindProperty(int nOffset, bool bScanChildren); // vtbl slot 4, tpropertysystem.cpp:31
protected:
	virtual TProperty** FindProperty(TArray<TProperty *>& aPropertyArray, int nOffset, bool bScanChildren); // vtbl slot 3, tpropertysystem.cpp:36
public:
	virtual void UpdateProperties(TPropertyHandler* pPropertyHandler); // vtbl slot 6, tpropertysystem.cpp:61
	virtual void Prop_DefineType(void* aPropertyDataPtr); // vtbl slot 7, tpropertysystem.cpp:69
	virtual void Prop_UndefineType(); // vtbl slot 8, tpropertysystem.cpp:75
	virtual bool IsPropertyNameAlreadyUsed(TArray<TProperty *>& aPropertyArray, TProperty* pProperty); // vtbl slot 9, tpropertysystem.cpp:157
	virtual bool IsPropertyBeingDefined(); // vtbl slot 10, tpropertysystem.cpp:173
	virtual bool IsDefaultTemplateProperty(const TProperty* prop) const; // vtbl slot 11, tpropertysystem.h:46
	virtual void* Prop_GetBeginOffset(); // vtbl slot 12, tpropertysystem.cpp:178
	virtual short Prop_GetOffset(void* aPropertyDataPtr); // vtbl slot 13, tpropertysystem.cpp:183
	virtual void Prop_ConvertToList(TProperty* pProperty, void* pAddressCorrection, short maxItem); // vtbl slot 14, tpropertysystem.cpp:221
	virtual void Prop_CorrectListOffset(TProperty* pProperty, short delta); // vtbl slot 15, tpropertysystem.cpp:203
	virtual bool IgnoreDropListAsserts(); // vtbl slot 16, tpropertysystem.cpp:235
	virtual void Prop_ReadOnly(void* aPropertyDataPtr, bool bReadOnly); // vtbl slot 17, tpropertysystem.cpp:240
	virtual void Prop_ReadOnlyEditor(void* aPropertyDataPtr, bool bReadOnly); // vtbl slot 18, tpropertysystem.cpp:261
	virtual void Prop_Show(void* aPropertyDataPtr, bool bShow); // vtbl slot 19, tpropertysystem.cpp:284
	virtual void Prop_ShowAll(TPropertySystem* pPropertySystem, bool bShow); // vtbl slot 20, tpropertysystem.cpp:307
	virtual void Prop_PushNamespace(const char* pszNamespace); // vtbl slot 21, tpropertysystem.cpp:334
	virtual void Prop_PopNamespace(const char* pszNamespace); // vtbl slot 22, tpropertysystem.cpp:342
	virtual TArray<TPropertyInstanceInfo>& GetPropertyStack() = 0; // vtbl slot 23
	virtual TArray<TProperty *>& GetPropertyArray() = 0; // vtbl slot 24
	virtual TProperty* Prop_AddBool(const char* pFieldName, bool& field, unsigned short flags); // vtbl slot 25, tpropertysystem.cpp:407
	virtual TProperty* Prop_AddBoolList(const char* pFieldName, TArray<bool>& field, short nMaxItems, unsigned short flags); // vtbl slot 26, tpropertysystem.cpp:417
	virtual TProperty* Prop_AddInt(const char* pFieldName, int& field, unsigned short flags, int min, int max); // vtbl slot 27, tpropertysystem.cpp:427
	virtual TProperty* Prop_AddIntList(const char* pFieldName, TArray<int>& field, short nMaxItems, unsigned short flags, int min, int max); // vtbl slot 28, tpropertysystem.cpp:438
	virtual TProperty* Prop_AddShrtInt(const char* pFieldName, short& field, unsigned short flags, short min, short max); // vtbl slot 29, tpropertysystem.cpp:449
	virtual TProperty* Prop_AddShrtIntList(const char* pFieldName, TArray<short>& field, short nMaxItems, unsigned short flags, short min, short max); // vtbl slot 30, tpropertysystem.cpp:460
	virtual TProperty* Prop_AddFlt(const char* pFieldName, float& field, unsigned short flags, float min, float max); // vtbl slot 31, tpropertysystem.cpp:471
	virtual TProperty* Prop_AddFltList(const char* pFieldName, TArray<float>& field, short nMaxItems, unsigned short flags, float min, float max); // vtbl slot 32, tpropertysystem.cpp:482
	virtual TProperty* Prop_AddClr(const char* pFieldName, TRGB& field, unsigned short flags); // vtbl slot 33, tpropertysystem.cpp:493
	virtual TProperty* Prop_AddClrList(const char* pFieldName, TArray<TRGB>& field, short nMaxItems, unsigned short flags); // vtbl slot 34, tpropertysystem.cpp:503
	virtual TProperty* Prop_AddClrMdl(const char* pFieldName, TColorModel& field, unsigned short flags); // vtbl slot 35, tpropertysystem.cpp:513
	virtual TProperty* Prop_AddClrMdlList(const char* pFieldName, TArray<TColorModel>& field, short nMaxItems, unsigned short flags); // vtbl slot 36, tpropertysystem.cpp:523
	virtual TProperty* Prop_AddStr(const char* pFieldName, TString& field, unsigned short flags); // vtbl slot 37, tpropertysystem.cpp:533
	virtual TProperty* Prop_AddStrList(const char* pFieldName, TArray<TString>& field, short nMaxItems, unsigned short flags); // vtbl slot 38, tpropertysystem.cpp:543
	virtual TProperty* Prop_AddLngStr(const char* pFieldName, TString& field, unsigned short flags); // vtbl slot 39, tpropertysystem.cpp:553
	virtual TProperty* Prop_AddLngStrList(const char* pFieldName, TArray<TString>& field, short nMaxItems, unsigned short flags); // vtbl slot 40, tpropertysystem.cpp:563
	virtual TProperty* Prop_AddIDStr(const char* pFieldName, TIDString& field, unsigned short flags); // vtbl slot 41, tpropertysystem.cpp:573
	virtual TProperty* Prop_AddIDStrList(const char* pFieldName, TArray<TIDString>& field, short nMaxItems, unsigned short flags); // vtbl slot 42, tpropertysystem.cpp:583
	virtual TProperty* Prop_AddLngIDStr(const char* pFieldName, TIDString& field, unsigned short flags); // vtbl slot 43, tpropertysystem.cpp:593
	virtual TProperty* Prop_AddLngIDStrList(const char* pFieldName, TArray<TIDString>& field, short nMaxItems, unsigned short flags); // vtbl slot 44, tpropertysystem.cpp:603
	virtual TProperty* Prop_AddDrp(const char* pFieldName, unsigned int& field, unsigned short flags, const char* const* const pDropList, unsigned int listCount); // vtbl slot 46, tpropertysystem.cpp:613
	virtual TProperty* Prop_AddDrp(const char* pFieldName, unsigned int& field, unsigned short flags, const TArray<const char*>& aDropList); // vtbl slot 45, tpropertysystem.cpp:622
	virtual TProperty* Prop_AddDrpList(const char* pFieldName, TArray<unsigned int>& field, short nMaxItems, unsigned short flags, const char* const* const pDropList, unsigned int listCount); // vtbl slot 48, tpropertysystem.cpp:634
	virtual TProperty* Prop_AddDrpList(const char* pFieldName, TArray<unsigned int>& field, short nMaxItems, unsigned short flags, const TArray<const char*>& aDropList); // vtbl slot 47, tpropertysystem.cpp:643
	virtual TProperty* Prop_AddDrpStr(const char* pFieldName, TString& field, unsigned short flags, const char* const* const pDropList, unsigned int listCount); // vtbl slot 50, tpropertysystem.cpp:655
	virtual TProperty* Prop_AddDrpStr(const char* pFieldName, TString& field, unsigned short flags, const TArray<const char*>& aDropList); // vtbl slot 49, tpropertysystem.cpp:664
	virtual TProperty* Prop_AddDrpStrList(const char* pFieldName, TArray<TString>& field, short nMaxItems, unsigned short flags, const char* const* const pDropList, unsigned int listCount); // vtbl slot 52, tpropertysystem.cpp:676
	virtual TProperty* Prop_AddDrpStrList(const char* pFieldName, TArray<TString>& field, short nMaxItems, unsigned short flags, const TArray<const char*>& aDropList); // vtbl slot 51, tpropertysystem.cpp:685
	virtual TProperty* Prop_AddDrpID(const char* pFieldName, unsigned int& field, unsigned short flags, const TArray<TIDString>& aDropIDList); // vtbl slot 53, tpropertysystem.cpp:697
	virtual TProperty* Prop_AddDrpIDList(const char* pFieldName, TArray<unsigned int>& field, short nMaxItems, unsigned short flags, TArray<TIDString>& aDropIDList); // vtbl slot 54, tpropertysystem.cpp:709
	virtual TProperty* Prop_AddDrpIDStr(const char* pFieldName, TIDString& field, unsigned short flags, const TArray<TIDString>& aDropIDList); // vtbl slot 55, tpropertysystem.cpp:721
	virtual TProperty* Prop_AddDrpIDStrList(const char* pFieldName, TArray<TIDString>& field, short nMaxItems, unsigned short flags, TArray<TIDString>& aDropIDList); // vtbl slot 56, tpropertysystem.cpp:733
	virtual TProperty* Prop_AddDynDrpStr(const char* pFieldName, TString& field, unsigned short flags, TArray<TString>& aDropList); // vtbl slot 57, tpropertysystem.cpp:745
	virtual TProperty* Prop_AddDynDrpStrList(const char* pFieldName, TArray<TString>& field, short nMaxItems, unsigned short flags, TArray<TString>& aDropList); // vtbl slot 58, tpropertysystem.cpp:757
	virtual TProperty* Prop_AddDataDrpStr(const char* pFieldName, TString& field, unsigned short flags, TArray<TString>& aDropList); // vtbl slot 59, tpropertysystem.cpp:769
	virtual TProperty* Prop_AddDataDrpStrList(const char* pFieldName, TArray<TString>& field, short nMaxItems, unsigned short flags, TArray<TString>& aDropList); // vtbl slot 60, tpropertysystem.cpp:781
	virtual TProperty* Prop_AddDynDrpIDStr(const char* pFieldName, TIDString& field, unsigned short flags, TArray<TIDString>& aDropList); // vtbl slot 61, tpropertysystem.cpp:801
	virtual TProperty* Prop_AddDynDrpIDStrList(const char* pFieldName, TArray<TIDString>& field, short nMaxItems, unsigned short flags, TArray<TIDString>& aDropList); // vtbl slot 62, tpropertysystem.cpp:813
	virtual TProperty* Prop_AddDataDrpIDStr(const char* pFieldName, TIDString& field, unsigned short flags, TArray<TIDString>& aDropList); // vtbl slot 63, tpropertysystem.cpp:825
	virtual TProperty* Prop_AddDataDrpIDStrList(const char* pFieldName, TArray<TIDString>& field, short nMaxItems, unsigned short flags, TArray<TIDString>& aDropList); // vtbl slot 64, tpropertysystem.cpp:838
	virtual TProperty* Prop_AddTfm(const char* pFieldName, TMatrix4& matrix, unsigned short flags); // vtbl slot 65, tpropertysystem.cpp:859
	virtual TProperty* Prop_AddTfmList(const char* pFieldName, TArray<TMatrix4>& matrix, short nMaxItems, unsigned short flags); // vtbl slot 66, tpropertysystem.cpp:869
	virtual TProperty* Prop_AddVec(const char* pFieldName, TVector& vector, unsigned short flags); // vtbl slot 67, tpropertysystem.cpp:879
	virtual TProperty* Prop_AddVecList(const char* pFieldName, TArray<TVector>& vector, short nMaxItems, unsigned short flags); // vtbl slot 68, tpropertysystem.cpp:889
	virtual TProperty* Prop_AddRes(const char* pFieldName, const char* pszPath, const char* pszInitialFolder, const char* pszExt, TString& field, unsigned short flags); // vtbl slot 69, tpropertysystem.cpp:898
	virtual TProperty* Prop_AddResList(const char* pFieldName, const char* pszPath, const char* pszInitialFolder, const char* pszExt, TArray<TString>& field, short nMaxItems, unsigned short flags); // vtbl slot 70, tpropertysystem.cpp:911
	virtual TProperty* Prop_AddImg(const char* pFieldName, const char* pszInitialFolder, TString& field, unsigned short flags); // vtbl slot 71, tpropertysystem.cpp:924
	virtual TProperty* Prop_AddImgList(const char* pFieldName, const char* pszInitialFolder, TArray<TString>& field, short nMaxItems, unsigned short flags); // vtbl slot 72, tpropertysystem.cpp:936
	virtual TProperty* Prop_AddMat(const char* pFieldName, const char* pszInitialFolder, TString& field, unsigned short flags); // vtbl slot 73, tpropertysystem.cpp:948
	virtual TProperty* Prop_AddMatList(const char* pFieldName, const char* pszInitialFolder, TArray<TString>& field, short nMaxItems, unsigned short flags); // vtbl slot 74, tpropertysystem.cpp:960
	virtual TProperty* Prop_AddFlgBit(const char* pFieldName, unsigned int& field, unsigned short flags, unsigned int nMask); // vtbl slot 75, tpropertysystem.cpp:972
	virtual void Prop_AddFlg_End(); // vtbl slot 76, tpropertysystem.cpp:1005
	virtual void Prop_AddGrpEnd(); // vtbl slot 77, tpropertysystem.h:156
	virtual void Prop_Controller_AddNull(const char* pszDesc); // vtbl slot 78, tpropertysystem.cpp:1161
	virtual void Prop_Controller_End(); // vtbl slot 79, tpropertysystem.cpp:1172
	virtual void Prop_AddFltrGrp_Label(const char* strLabel); // vtbl slot 80, tpropertysystem.cpp:1225
	virtual void Prop_AddFltrGrp_End(); // vtbl slot 81, tpropertysystem.cpp:1237
	virtual TProperty* Prop_AddIGrp_(const char* pFieldName, TPropertyGroupInterface& field, unsigned short flags, const char* pFile, int line); // vtbl slot 82, tpropertysystem.cpp:1010
	virtual TProperty* Prop_AddIGrpPtr_(const char* pFieldName, TPropertyGroupInterface*& field, unsigned short flags, const char* pFile, int line); // vtbl slot 83, tpropertysystem.cpp:1027
	virtual TProperty* Prop_AddGrpBegin_(void* aPropertyDataPtr, const char* pFieldName, unsigned short flags, const char* pFile, int line); // vtbl slot 84, tpropertysystem.cpp:1045
	virtual TProperty* Prop_AddFltrGrpBegin_(const char* pFieldName, int& field, unsigned short flags, const char* pFile, int line); // vtbl slot 86, tpropertysystem.cpp:1187
	virtual TProperty* Prop_AddFltrGrpBegin_(const char* pFieldName, bool& field, unsigned short flags, const char* pFile, int line); // vtbl slot 85, tpropertysystem.cpp:1206
	virtual TProperty* Prop_AddFlg_Begin_(const char* pFieldName, unsigned int& field, unsigned short flags, const char* pFile, int line); // vtbl slot 87, tpropertysystem.cpp:983
	virtual TProperty* Prop_AddFlgList_Begin_(const char* pFieldName, TArray<unsigned int>& field, short nMaxItems, unsigned short flags, const char* pFile, int line); // vtbl slot 88, tpropertysystem.cpp:994
	virtual TProperty* Prop_Controller_Begin_(const char* pFieldName, TControllerInterface<int,void>& field, unsigned short flags, const char* pFile, int line); // vtbl slot 89, tpropertysystem.cpp:1091
	virtual TProperty* Prop_ControllerList_Begin_(const char* pFieldName, TArray<TControllerInterface<int,void> >& field, short nMaxItems, unsigned short flags, const char* pFile, int line); // vtbl slot 90, tpropertysystem.cpp:1111
	template <class T> TProperty* Prop_AddData(const char* pFieldName, T& field, unsigned short flags);
	template <class T> TProperty* Prop_AddDataPtr(const char* pFieldName, T*& field, unsigned short flags); template <class T> TProperty* Prop_AddGrpList_(const char* pFieldName, TArray<T>& field, short nMaxItems, unsigned short flags, const char* pFile, int line) { return Prop_AddGrpList__<T, TPropertySystem>(pFieldName, field, nMaxItems, flags, pFile, line); }
protected:
	template <class T, class TPropSystem> TProperty* Prop_AddGrp__(const char* pFieldName, T& field, unsigned short flags, const char* pFile, int line);
	template <class T, class TPropSystem> TProperty* Prop_AddGrpList__(const char* pFieldName, TArray<T>& field, short nMaxItems, unsigned short flags, const char* pFile, int line);
	template <class T, class TPropSystem>
	TProperty* Prop_Controller_Add__(const char* pszDesc, T& field, void* (*aConstructor)(), void (*aDestructor)(void*), const char* pFile, int line);
	virtual TProperty* Prop_Group_Init__(void* aPropertyDataPtr, const char* pFieldName, unsigned short flags, const char* pFile, int line, bool& bShared); // vtbl slot 91, tpropertysystem.cpp:1062
	virtual void Prop_Group_Begin__(TProperty* pProperty); // vtbl slot 92, tpropertysystem.cpp:1072
	virtual void Prop_GroupList_Begin__(TProperty* pProperty); // vtbl slot 93, tpropertysystem.cpp:1077
	virtual void Prop_Group_End__(); // vtbl slot 94, tpropertysystem.cpp:1082
	virtual TProperty* Prop_Controller_Add_NextRef__(); // vtbl slot 95, tpropertysystem.cpp:1130
	virtual TProperty* Prop_Controller_Add_Init__(void* aPropertyDataPtr, TControllerItemData& aControllerItemData, const char* pFile, int line, bool& bShared); // vtbl slot 96, tpropertysystem.cpp:1136
	virtual void Prop_Controller_Add_End__(); // vtbl slot 97, tpropertysystem.cpp:1155
	virtual TProperty* DuplicateProperty(TProperty* pProperty); // vtbl slot 98, tpropertysystem.cpp:91
	virtual bool Prop_StandardPropertyAdd(TProperty*& pProperty, void* aPropertyDataPtr, const char* pszDesc, unsigned short nFlags, short nMaxItems); // vtbl slot 99, tpropertysystem.cpp:96
	virtual bool Prop_StandardPropertyAddData(TProperty*& pProperty, void* pItemData); // vtbl slot 100, tpropertysystem.cpp:104
	virtual void BuildCurrentNamespace(); // vtbl slot 101, tpropertysystem.cpp:364
	virtual const char* GetDescription(const char* pszDesc); // vtbl slot 102, tpropertysystem.cpp:385
	virtual TArray<const char*>& GetNamespaceArray(); // vtbl slot 103, tpropertysystem.cpp:352
	virtual TString& GetCurrentNamespace(); // vtbl slot 104, tpropertysystem.cpp:358
	virtual TProperty* GetFirstProperty() = 0; // vtbl slot 105
	virtual void SetFirstProperty(TProperty*) = 0; // vtbl slot 106
	TProperty* m_pPropertyControllerIterator; /* +0x004 */
	int m_nPropertyControlChildIndex; /* +0x008 */
	bool m_bIgnoreControllerAdds; /* +0x00C */
}; // sizeof 0x10

inline bool TPropertySystem::IsDefaultTemplateProperty(const TProperty* prop) const
{
	return false;
}

inline void TPropertySystem::Prop_AddGrpEnd()
{
	Prop_Group_End__();
}
















template <class T>
inline TProperty* TPropertySystem::Prop_AddData(const char* pFieldName, T& field, unsigned short flags)
{
	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	TProperty_Data<T> aProperty;
	TProperty* pProperty = &aProperty;
	Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, 0);
	return pProperty;
}
template <class T>
inline TProperty* TPropertySystem::Prop_AddDataPtr(const char* pFieldName, T*& field, unsigned short flags)
{
	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));
	TProperty_DataPtr<T> aProperty;
	TProperty* pProperty = &aProperty;
	Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, 0);
	return pProperty;
}








template <class T, class TPropSystem>
inline TProperty* TPropertySystem::Prop_AddGrp__(const char* pFieldName, T& field, unsigned short flags, const char* pFile, int line)
{
	bool bShared = true;
	TProperty* pProperty = Prop_Group_Init__(&field, pFieldName, flags, pFile, line, bShared);
	if (!bShared)
	{
		Prop_Group_Begin__(pProperty);
		field.Prop_Serialize(static_cast<TPropSystem*>(this));
		Prop_Group_End__();
	}
	return pProperty;
}














template <class T, class TPropSystem>
inline TProperty* TPropertySystem::Prop_AddGrpList__(const char* pFieldName, TArray<T>& field, short nMaxItems, unsigned short flags, const char* pFile, int line) {
	ASSERTMSG(IsPropertyBeingDefined(), TString("You can't create a property now!"));

	TProperty_GroupList<T> aProperty(pFile, line);
	TProperty* pProperty = &aProperty;

	if (Prop_StandardPropertyAdd(pProperty, &field, pFieldName, flags, nMaxItems))
	{
		if (field.Length() != 0)
		{
			Prop_GroupList_Begin__(pProperty);
			field.At(0).Prop_Serialize(static_cast<TPropSystem*>(this));
			Prop_Group_End__();
		}
		else
		{
			field.Add(); // the default argument, as the XML list readers use it
			Prop_GroupList_Begin__(pProperty);
			field.At(0).Prop_Serialize(static_cast<TPropSystem*>(this));
			Prop_Group_End__();
			field.Remove(0);
		}
	}
	return pProperty;
}

template <class T, class TPropSystem>
inline TProperty* TPropertySystem::Prop_Controller_Add__(const char* pszDesc, T& field, void* (*aConstructor)(), void (*aDestructor)(void*), const char* pFile, int line)
{
	TProperty* pProperty = 0;

	if (m_bIgnoreControllerAdds)
	{
		pProperty = Prop_Controller_Add_NextRef__();
	}
	else
	{
		bool bShared = true;
		TControllerItemData aControllerItemData;
		aControllerItemData.pszDesc = pszDesc;
		aControllerItemData.aControllerHandler = TControllerHandler(aConstructor, aDestructor);

		pProperty = Prop_Controller_Add_Init__(&field, aControllerItemData, pFile, line, bShared);

		if (!bShared)
		{
			field.Prop_Serialize(static_cast<TPropSystem*>(this));
			Prop_Controller_Add_End__();
		}
	}

	return pProperty;
}

#endif
