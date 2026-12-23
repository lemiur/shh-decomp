
#ifndef INSTANCEMANAGER_H
#define INSTANCEMANAGER_H
#include <exception>
#include "IInstance.h"
#include "../../../Slayer/Standard/TPropertySystem.h"
#include "TProperty.h"
#include "../../../Slayer/Standard/StdDynArray.h"
#include "../../../Slayer/Standard/StdAssert.h"
#include "../../../Slayer/Standard/StdMem_Track.h"
#include "InstanceProperties.h"
#include "../IInstancePtr.hpp"

template <class T> struct THash;
template <class T, int N> struct THashString;

struct TScriptDef;
struct IInstance;
struct TTypeInfoPrim;
struct TIDString;
struct TProperty;
struct TInstanceManager {
	static TScriptDef* GetScriptDefRoot(); // instancemanager.cpp:38
	static void AddScriptDef(TScriptDef* pScriptDef); // instancemanager.cpp:43
	static IInstance* DuplicateInstance(IInstance* pInstance); // instancemanager.cpp:57
	static unsigned char* GetInstanceData(IInstance* pInstance, int& nSize); // instancemanager.cpp:74
	static bool SetInstanceData(IInstance* pInstance, unsigned char* pData, int nSize); // instancemanager.cpp:94
	static unsigned char* GetInstanceDataForTransmission(IInstance* pInstance, int& nSize); // instancemanager.cpp:115
	static IInstance* CreateInstanceFromTransmissionData(unsigned char* pData, int nSize); // instancemanager.cpp:135
	static IInstance* CreateInstance(TScriptDef* pDef); // instancemanager.cpp:193
	static IInstance* CreateInstance(TTypeInfoPrim); // instancemanager.cpp:173
	static IInstance* CreateInstance(const char* pszScript); // instancemanager.cpp:157
	static TScriptDef* FindScriptDef(TTypeInfoPrim); // instancemanager.cpp:272
	static TScriptDef* FindScriptDef(const char* pszScript); // instancemanager.cpp:216
	static TScriptDef* FindEstimatedScriptDef(const char* pszScript, const TArray<TTypeInfoPrim>& dTypes); // instancemanager.cpp:233
	static TIDString BuildName(const char* pszScript, int nID) { return TIDString(TString("%s_%u", pszScript, nID)); } // instancemanager.h:67 // FUNCTION: SHH 0x10117b20
	static void ReassembleScriptDefTree(); // instancemanager.cpp:293
	static void UpdateScriptDefProperties(bool dynamicsOnly); // instancemanager.cpp:359
	static void ClearScriptDefProperties(); // instancemanager.cpp:374
	static void ClearDefaultInstances(bool forceDelete); // instancemanager.cpp:387
	static void RemoveNonPersistentData(); // instancemanager.cpp:430
	static void OnMapUnload(); // instancemanager.cpp:395
	static TProperty* ShareProperty(TProperty* pProperty, bool& bShared); // instancemanager.cpp:460
	static TProperty* ShareProperty(TProperty* pInput); // instancemanager.cpp:453
	static void ClearRenderProfile();
protected:
	static void InsertScriptDef(TScriptDef*& pScriptDefFirst, TScriptDef* pScriptDef); // instancemanager.cpp:334
	static void BuildScriptDefLookup(); // instancemanager.cpp:245
	static void FillScriptDefLookup(TScriptDef* pDef); // instancemanager.cpp:260
	static TScriptDef* sm_pScriptDefRoot;
	static TScriptDef* sm_pScriptDefLast;
	static THashString<TProperty *,1513>* sm_property;
	static THash<TScriptDef *>* sm_scriptDefLookup;
	static THashString<TScriptDef *,237>* sm_scriptDefStringLookup;
	static TArray<TScriptDef *>* sm_dAllScriptDef;
}; // sizeof 0x1

enum ESceneComponentType {
	esctBound = 0,
	esctSectorBound = 1,
	esctSector = 2,
	esctPortal = 3,
	esctCollision = 4,
	esctLight = 5,
	esctModel = 6,
	esctTotal = 7,
}; // sizeof 0x4

struct TTypeInfoPrim;
struct IInstance;
struct TIDString;
struct IObject;
struct TMatrix4;
struct TProperty;
struct TGMMeshSpec;
struct TString;
struct TScriptDef : public TInstanceManager /* +0x10 */, public TPropertySystem /* +0x0 */ {
	struct TTimeProfile {
		float m_microSeconds; /* +0x000 */
		float m_spikeTime; /* +0x004 */
		int m_spikeID; /* +0x008 */
		int m_sortOrder; /* +0x00C */
		short m_objectCount; /* +0x010 */
		bool m_drawnLastFrame; /* +0x012 */
		TTimeProfile() { m_sortOrder = -1; m_drawnLastFrame = false; } // instancemanager.h:115
		void Reset() { m_objectCount = 0; m_spikeTime = 0.0f; m_microSeconds = 0.0f; m_spikeID = -1; } // instancemanager.h:116
		void Accum(float time, int id) { m_objectCount++; m_microSeconds += time; if (time > m_spikeTime) { m_spikeTime = time; m_spikeID = id; } } // instancemanager.h:117
	}; // sizeof 0x14
	typedef bool (*TScriptDefCallback)(TScriptDef*, int, void*);
	static bool ForEachScriptDef(bool (*callback)(TScriptDef*, int, void*), void* pAppData, TScriptDef* pRoot, int depth); // instancemanager.cpp:801
	TScriptDef(const char* pszScript, const char* pszScriptParent, unsigned int nScriptSize, int isMultiplayerInstance); // instancemanager.cpp:532
	virtual ~TScriptDef(); // override, instancemanager.cpp:577
	virtual const char* GetScriptName(); // override, instancemanager.cpp:1232
	virtual TScriptDef* Find(const char* pszScript); // vtbl slot 108, instancemanager.cpp:845
	virtual TScriptDef* Find(TTypeInfoPrim); // vtbl slot 107, instancemanager.cpp:885
	virtual int NameMatchScore(const char* pszScript); // vtbl slot 109, instancemanager.cpp:708
	virtual void FindEstimatedScriptDef(const char* pszScript, int* pBestScore, TScriptDef** pBestDef, const TArray<TTypeInfoPrim>& dTypes); // vtbl slot 110, instancemanager.cpp:749
	virtual void UpdateScriptDefProperties(bool dynamicsOnly); // vtbl slot 111, instancemanager.cpp:928
	virtual void ClearProperties(bool bRecursive); // vtbl slot 112, instancemanager.cpp:1029
	virtual void ClearDefaultInstances(bool forceDelete); // vtbl slot 113, instancemanager.cpp:1049
	virtual void OnMapUnload(bool bRecursive); // vtbl slot 114, instancemanager.cpp:1007
	virtual IInstance* GetDefaultInstance(); // vtbl slot 115, instancemanager.cpp:1069
	virtual TIDString BuildDefaultName(int nID) { return TInstanceManager::BuildName(m_szScript, nID); } // vtbl slot 116, instancemanager.h:143 // FUNCTION: SHH 0x10117ad0
	virtual bool IsMultiplayerInstance() const { return m_isMultiplayerInstance != 0; } // vtbl slot 117, instancemanager.h:144 // FUNCTION: SHH 0x10117bc0
	virtual bool IsStaticMultiplayerInstance() const { return m_isMultiplayerInstance == 1; } // vtbl slot 118, instancemanager.h:146 // FUNCTION: SHH 0x10117be0
	virtual bool IsDynamicMultiplayerInstance() const { return m_isMultiplayerInstance == 2; } // vtbl slot 119, instancemanager.h:148 // FUNCTION: SHH 0x10117c00
	virtual IInstance* CreateInstance() = 0; // vtbl slot 120
	virtual TTypeInfoPrim GetTypeInfo() = 0; // vtbl slot 121
	virtual void Object_Add(IObject* pObject); // vtbl slot 122, instancemanager.cpp:1088
	virtual void Object_Remove(IObject* pObject); // vtbl slot 123, instancemanager.cpp:1107
	virtual void Object_QueryList(TArray<IObject *>& aObjectList, bool bIncludeChildren); // vtbl slot 124, instancemanager.cpp:1135
	virtual TPropertySystem* GetParentPropertySystem(); // override, instancemanager.cpp:1268
	virtual void RemoveNonPersistentData(); // vtbl slot 125, instancemanager.cpp:780
	virtual void SetPersistent(bool bPersistent) { m_bIsPersistent = bPersistent; } // vtbl slot 126, instancemanager.h:160 // FUNCTION: SHH 0x10117c20
	virtual bool IgnoreDropListAsserts(); // override, instancemanager.cpp:1293
	virtual TScriptDef* GetWorkingScriptDef(); // vtbl slot 127, instancemanager.cpp:1258
	InstanceTemplates::TXMLPropertyTemplateContainer& GetPropertyTemplateContainer() { return m_templateContainer; } // instancemanager.h:165
	virtual TArray<TPropertyInstanceInfo>& GetPropertyStack(); // override, instancemanager.cpp:1263
	virtual TArray<TProperty *>& GetPropertyArray(); // override, instancemanager.cpp:1273
	virtual TProperty* Prop_AddTfmInst(const char* pFieldName, TMatrix4& matrix, unsigned short flags); // vtbl slot 128, instancemanager.cpp:1298
	virtual TProperty* Prop_AddTfmInstList(const char* pFieldName, TArray<TMatrix4>& matrix, short nMaxItems, unsigned short flags); // vtbl slot 129, instancemanager.cpp:1308
	virtual TProperty* Prop_AddClass(const char* pFieldName, TTypeInfoPrim& field, unsigned short flags); // vtbl slot 132, instancemanager.cpp:1340
	virtual TProperty* Prop_AddClass(const char* pFieldName, TTypeInfoPrim& field, unsigned short flags, TTypeInfoPrim); // vtbl slot 131, instancemanager.cpp:1347
	virtual TProperty* Prop_AddClass(const char* pFieldName, TTypeInfoPrim& field, unsigned short flags, const TArray<TTypeInfoPrim>& aRuntimeIDList); // vtbl slot 130, instancemanager.cpp:1372
	virtual TProperty* Prop_AddClassList(const char* pFieldName, TArray<TTypeInfoPrim>& field, short nMaxItems, unsigned short flags); // vtbl slot 135, instancemanager.cpp:1356
	virtual TProperty* Prop_AddClassList(const char* pFieldName, TArray<TTypeInfoPrim>& field, short nMaxItems, unsigned short flags, TTypeInfoPrim); // vtbl slot 134, instancemanager.cpp:1363
	virtual TProperty* Prop_AddClassList(const char* pFieldName, TArray<TTypeInfoPrim>& field, short nMaxItems, unsigned short flags, const TArray<TTypeInfoPrim>& aRuntimeIDList); // vtbl slot 133, instancemanager.cpp:1383
	virtual TProperty* Prop_AddMesh(const char* pFieldName, const char* pszPath, TGMMeshSpec& field, unsigned short flags); // vtbl slot 136, instancemanager.cpp:1394
	virtual TProperty* Prop_AddMeshList(const char* pFieldName, const char* pszPath, TArray<TGMMeshSpec>& field, short nMaxItems, unsigned short flags); // vtbl slot 137, instancemanager.cpp:1406
	virtual TProperty* Prop_AddMapMesh(const char* pFieldName, const char* pszPath, TGMMeshSpec& field, unsigned short flags); // vtbl slot 138, instancemanager.cpp:1418
	virtual TProperty* Prop_AddSnd(const char* pFieldName, const char* pszPath, const char* pszInitialFolder, TString& field, unsigned short flags); // vtbl slot 139, instancemanager.cpp:1430
	virtual TProperty* Prop_AddSndList(const char* pFieldName, const char* pszPath, const char* pszInitialFolder, TArray<TString>& field, short nMaxItems, unsigned short flags); // vtbl slot 140, instancemanager.cpp:1442
	virtual TProperty* Prop_AddMusic(const char* pFieldName, const char* pszPath, const char* pszInitialFolder, TString& field, unsigned short flags); // vtbl slot 141, instancemanager.cpp:1454
	virtual TProperty* Prop_AddMusicList(const char* pFieldName, const char* pszPath, const char* pszInitialFolder, TArray<TString>& field, short nMaxItems, unsigned short flags); // vtbl slot 142, instancemanager.cpp:1466
	virtual TProperty* Prop_AddRes(const char* pFieldName, const char* pszPath, const char* pszInitialFolder, const char* pszExt, TString& field, unsigned short flags); // override, instancemanager.cpp:1478
	virtual TProperty* Prop_AddResList(const char* pFieldName, const char* pszPath, const char* pszInitialFolder, const char* pszExt, TArray<TString>& field, short nMaxItems, unsigned short flags); // override, instancemanager.cpp:1491
	virtual TProperty* Prop_AddComp(const char* pFieldName, TString& field, unsigned short flags, ESceneComponentType eSceneComponentType); // vtbl slot 143, instancemanager.cpp:1504
	virtual TProperty* Prop_AddCompList(const char* pFieldName, TArray<TString>& field, short nMaxItems, unsigned short flags, ESceneComponentType eSceneComponentType); // vtbl slot 144, instancemanager.cpp:1515
	virtual TProperty* Prop_AddPNG(const char* pFieldName, int& field, unsigned short flags); // vtbl slot 145, instancemanager.cpp:1526
	virtual TProperty* Prop_AddPNGList(const char* pFieldName, TArray<int>& field, short nMaxItems, unsigned short flags); // vtbl slot 146, instancemanager.cpp:1536
	virtual TProperty* Prop_AddFlgBit(const char* pFieldName, unsigned int& field, unsigned short flags, unsigned int nMask); // override, instancemanager.cpp:1546
	virtual void Prop_AddFlg_End(); // override, instancemanager.cpp:1599
	virtual TProperty* Prop_AddFlg_Begin_(const char* pFieldName, unsigned int& field, unsigned short flags, const char* pFile, int line); // override, instancemanager.cpp:1557
	virtual TProperty* Prop_AddFlgList_Begin_(const char* pFieldName, TArray<unsigned int>& field, short nMaxItems, unsigned short flags, const char* pFile, int line); // override, instancemanager.cpp:1578
	template <class T> TProperty* Prop_AddGrpList_(const char* pFieldName, TArray<T>& field, short nMaxItems, unsigned short flags, const char* pFile, int line) { return Prop_AddGrpList__<T, TScriptDef>(pFieldName, field, nMaxItems, flags, pFile, line); } template <class T> TProperty* Prop_Controller_Add_(const char* pszDesc, T& field, const char* pFile, int line) { return Prop_Controller_Add__<T, TScriptDef>(pszDesc, field, TControllerItemInterface<T>::PropConstructor, TControllerItemInterface<T>::Destructor, pFile, line); }
	template <class T> TProperty* Prop_AddGrp_(const char* pFieldName, T& field, unsigned short flags, const char* pFile, int line)
	{
		return Prop_AddGrp__<T, TScriptDef>(pFieldName, field, flags, pFile, line);
	}
	template <class T>
	TProperty* Prop_Controller_Add_(const char* pFieldName, T& field, void* (*aConstructor)(), void (*aDestructor)(void*), const char* pFile, int line)
	{
		return Prop_Controller_Add__<T, TScriptDef>(pFieldName, field, aConstructor, aDestructor, pFile, line);
	}
	template <class T> TProperty* Prop_AddInstPtr(const char* pFieldName, IInstancePtr<T>& field, unsigned short flags);
	template <class T> TProperty* Prop_AddInstPtrList(const char* pFieldName, TArray<IInstancePtr<T> >& field, short nMaxItems, unsigned short flags);
	template <class T> TProperty* Prop_AddInstPtrList(const char* pFieldName, TArray<IInstancePtr<T> >& field, short nMaxItems, unsigned short flags, const TArray<TTypeInfoPrim>& aRuntimeIDList); template <class T> TProperty* Prop_AddInstPtrList(const char* pFieldName, TArray<IInstancePtr<T> >& field, short nMaxItems, unsigned short flags, TTypeInfoPrim nID);
	static int GetPropertyCount(); // instancemanager.cpp:923
	static void ClearAllProperties(); // instancemanager.cpp:1074
	char m_szScript[40]; /* +0x010 */
	char m_szScriptParent[40]; /* +0x038 */
	int m_isMultiplayerInstance; /* +0x060 */
	int unk64; /* +0x064 */
	float m_initTime; /* +0x068 */
	float m_initInLevelTime; /* +0x06C */
	int m_initCount; /* +0x070 */
	int m_fileBytes; /* +0x074 */
	int m_fileCount; /* +0x078 */
	int m_memAllocs; /* +0x07C */
	int m_memFrees; /* +0x080 */
	void Begin_Init(); // instancemanager.cpp:616
	void Begin_InitInLevel(); // instancemanager.cpp:637
	void EndTime_Init(); // instancemanager.cpp:624
	void EndTime_InitInLevel(); // instancemanager.cpp:645
	static void LogInitTimers(); // instancemanager.cpp:674
	// Offsets in comments below are X360 (+4 on PC from m_initTime onward).

	unsigned int m_nScriptSize; /* +0x080 */
	unsigned int m_spawnCount; /* +0x084 */
	IInstance* m_pInstanceDefault; /* +0x088 */
	IObject* m_pObjectFirst; /* +0x08C */
	IObject* m_pObjectLast; /* +0x090 */
	TScriptDef* m_pScriptDefParent; /* +0x094 */
	TScriptDef* m_pScriptDefNextSibling; /* +0x098 */
	TScriptDef* m_pScriptDefChild; /* +0x09C */
	TScriptDef::TTimeProfile m_renderProfile; /* +0x0A0 */
	TScriptDef::TTimeProfile m_tickProfile; /* +0x0B4 */
	bool m_bMayContainPropertyInstances; /* +0x0C8 */
	bool m_disabledByGameMode; /* +0x0C9 */
protected:
	virtual IInstance* CreateDefaultInstance() = 0; // vtbl slot 147
	virtual TProperty* Prop_AddInst__(const char* pFieldName, int& field, bool bID, unsigned short flags, const TArray<TTypeInfoPrim>& aRuntimeIDList); // vtbl slot 148, instancemanager.cpp:1318
	virtual TProperty* Prop_AddInstList__(const char* pFieldName, TArray<int>& field, bool bID, short nMaxItems, unsigned short flags, const TArray<TTypeInfoPrim>& aRuntimeIDList); // vtbl slot 149, instancemanager.cpp:1329
	virtual void Prop_DefineType(void* aPropertyDataPtr); // override, instancemanager.cpp:1158
	virtual void Prop_UndefineType(); // override, instancemanager.cpp:1164
	virtual void Prop_Log(int indent, const TProperty* pProperty, void* aPropertyDataPtr); // vtbl slot 150, instancemanager.cpp:1170
	virtual bool Prop_StandardPropertyAddData(TProperty*& pProperty, void* pItemData); // override, instancemanager.cpp:1242
	virtual TProperty* GetFirstProperty(); // override, instancemanager.cpp:1283
	virtual void SetFirstProperty(TProperty* pProperty); // override, instancemanager.cpp:1288
	virtual TProperty* DuplicateProperty(TProperty* pProperty); // override, instancemanager.cpp:1237
	static TProperty* GetFirstInstanceProperty(); // instancemanager.cpp:1278
	TArray<TProperty *> m_aPropertyArray; /* +0x0CC */
	TArray<TPropertyInstanceInfo> m_aPropertyStack; /* +0x0EC */
	InstanceTemplates::TXMLPropertyTemplateContainer m_templateContainer; /* +0x10C */
	bool m_bIsPersistent; /* +0x130 */
	short m_treeDepth; /* +0x132 */
	bool m_ignoreFlagAdds; /* +0x134 */
	TProperty* m_flagsQuickProp; /* +0x138 */
	int m_flagsQuickIdx; /* +0x13C */
private:
	static TScriptDef* sm_pScriptDefProp;
	static int sm_nPropertyCount;
	static TProperty* sm_pPropertyFirst;
}; // sizeof 0x140





// Adds a property for a pointer to an instance of T or of a class derived from it.
template <class T> inline
TProperty* TScriptDef::Prop_AddInstPtr(const char* pFieldName, IInstancePtr<T>& field, unsigned short flags) // FUNCTION: SHH 0x102b83d0 // FUNCTION: SHH 0x102b0ca0 // FUNCTION: SHH 0x1084bff0
{
	TArray<TTypeInfoPrim> aRuntimeIDList;
	aRuntimeIDList.Add(T::GetRTTI());
	return Prop_AddInst__(pFieldName, (int&)field, false, flags, aRuntimeIDList);
}

// Adds a property for a list of pointers to instances of T, with nMaxItems as the item limit.
template <class T> inline
TProperty* TScriptDef::Prop_AddInstPtrList(const char* pFieldName, TArray<IInstancePtr<T> >& field, short nMaxItems, unsigned short flags) // FUNCTION: SHH 0x1044e7f0
{
	TArray<TTypeInfoPrim> aRuntimeIDList;
	aRuntimeIDList.Add(T::GetRTTI());
	return Prop_AddInstList__(pFieldName, (TArray<int>&)field, false, nMaxItems, flags, aRuntimeIDList);
}
// Adds a property for a list of instance pointers, limited to the given types instead of T.
template <class T> inline
TProperty* TScriptDef::Prop_AddInstPtrList(const char* pFieldName, TArray<IInstancePtr<T> >& field, short nMaxItems, unsigned short flags, const TArray<TTypeInfoPrim>& aRuntimeIDList)
{
	return Prop_AddInstList__(pFieldName, reinterpret_cast<TArray<int>&>(field), false, nMaxItems, flags, aRuntimeIDList);
}
// Adds a property for a list of instance pointers, limited to one given type instead of T.
template <class T> inline
TProperty* TScriptDef::Prop_AddInstPtrList(const char* pFieldName, TArray<IInstancePtr<T> >& field, short nMaxItems, unsigned short flags, TTypeInfoPrim nID)
{
	TArray<TTypeInfoPrim> aRuntimeIDList;
	aRuntimeIDList.Add(nID);
	return Prop_AddInstList__(pFieldName, (TArray<int>&)field, false, nMaxItems, flags, aRuntimeIDList);
}





























































































































#define INSTANCE_IMPLEMENT_MP(Class, ParentClass) INSTANCE_IMPLEMENT_NAMED(Class, #ParentClass, 1)
#define INSTANCE_IMPLEMENT_ROOT(Class) INSTANCE_IMPLEMENT_NAMED(Class, 0, 0) // the root of the script def tree: retail passes no parent
// The members INSTANCE_DECLARE (IInstance.h) declares. The macro's name is not recorded; INSTANCE_IMPLEMENT
// is invented. __s_<Class>ScriptDef is the recorded name of the script definition.
#define INSTANCE_IMPLEMENT_NAMED(Class, pszParent, isMultiplayerInstance) 	TScriptDefTemplate<Class> __s_##Class##ScriptDef(#Class, pszParent, sizeof(Class), isMultiplayerInstance); 	TScriptDef* Class::GetClassScriptDef() { return &__s_##Class##ScriptDef; } 	TScriptDef* Class::GetScriptDef() { return &__s_##Class##ScriptDef; } 	unsigned int Class::GetScriptSize() { return sizeof(Class); } 	const char* Class::GetScriptName() const { return #Class; } 	IInstance* Class::GetSingleton() 	{ 		IInstance* pInstance = GetClassScriptDef()->m_pInstanceDefault; 		return (pInstance && (pInstance->managerFlags & MANAGERFLAG_SINGLETON)) ? pInstance : 0; 	}
#define INSTANCE_IMPLEMENT(Class, ParentClass) INSTANCE_IMPLEMENT_NAMED(Class, #ParentClass, 0)
template <class T>
struct TScriptDefTemplate : public TScriptDef
{
	TScriptDefTemplate(const char* pszScript, const char* pszScriptParent, unsigned int nScriptSize, int isMultiplayerInstance)
		: TScriptDef(pszScript, pszScriptParent, nScriptSize, isMultiplayerInstance)
	{
		TInstanceManager::AddScriptDef(this);
	}

	// PC only: the X360 build's destructor is implicit, and its lines from here on are 4 lower.
	virtual ~TScriptDefTemplate()
	{
	}
	// Creates a new instance, calls its OnNew and counts it; asserts if the class is a singleton.
	virtual IInstance* CreateInstance() // FUNCTION: SHH 0x104da7f0 // FUNCTION: SHH 0x103344a0 // FUNCTION: SHH 0x107ba080 // FUNCTION: SHH 0x104d9480 // FUNCTION: SHH 0x104f5f10 // FUNCTION: SHH 0x10381c20 // FUNCTION: SHH 0x1035bf10 // FUNCTION: SHH 0x1042c4a0 // FUNCTION: SHH 0x104b0d90 // FUNCTION: SHH 0x104bb110 // FUNCTION: SHH 0x104d4900 // FUNCTION: SHH 0x104d84f0 // FUNCTION: SHH 0x10383700 // FUNCTION: SHH 0x102b8490 // FUNCTION: SHH 0x102b70c0 // FUNCTION: SHH 0x102b0d60 // FUNCTION: SHH 0x1044e9e0 // FUNCTION: SHH 0x106d4630 // FUNCTION: SHH 0x1084c0b0 // FUNCTION: SHH 0x106d2730
	{
		ASSERTMSG(!(m_pInstanceDefault && (MANAGERFLAG_SINGLETON & m_pInstanceDefault->managerFlags)), TString("CreateInstance called for a IInstance type (%s) which is a Singleton.", T::GetRTTIName()));

		IInstance* pInstance = CreateDefaultInstance();

		pInstance->OnNew();

		m_spawnCount++;

		return pInstance;
	}
	// Returns the runtime type of the class that this definition describes.
	virtual TTypeInfoPrim GetTypeInfo() // FUNCTION: SHH 0x104da970 // FUNCTION: SHH 0x10334620 // FUNCTION: SHH 0x107ba200 // FUNCTION: SHH 0x104d9600 // FUNCTION: SHH 0x104f6090 // FUNCTION: SHH 0x10381da0 // FUNCTION: SHH 0x1035c090 // FUNCTION: SHH 0x1042c620 // FUNCTION: SHH 0x104b0f10 // FUNCTION: SHH 0x104bb290 // FUNCTION: SHH 0x104d4a80 // FUNCTION: SHH 0x104d8670 // FUNCTION: SHH 0x10383880 // FUNCTION: SHH 0x102b8610 // FUNCTION: SHH 0x102b7240 // FUNCTION: SHH 0x102b0ee0 // FUNCTION: SHH 0x1044eb60 // FUNCTION: SHH 0x106d47b0 // FUNCTION: SHH 0x1084c230 // FUNCTION: SHH 0x106d28b0
	{
		return T::GetRTTI();
	}

protected:
	virtual IInstance* CreateDefaultInstance() // FUNCTION: SHH 0x104da9a0 // FUNCTION: SHH 0x10334650 // FUNCTION: SHH 0x107ba230 // FUNCTION: SHH 0x104d9630 // FUNCTION: SHH 0x104f60c0 // FUNCTION: SHH 0x10381dd0 // FUNCTION: SHH 0x1035c0c0 // FUNCTION: SHH 0x1042c650 // FUNCTION: SHH 0x104b0f40 // FUNCTION: SHH 0x104bb2c0 // FUNCTION: SHH 0x104d4ab0 // FUNCTION: SHH 0x104d86a0 // FUNCTION: SHH 0x103838b0 // FUNCTION: SHH 0x102b8640 // FUNCTION: SHH 0x102b7270 // FUNCTION: SHH 0x102b0f10 // FUNCTION: SHH 0x1044eb90 // FUNCTION: SHH 0x106d47e0 // FUNCTION: SHH 0x1084c260 // FUNCTION: SHH 0x106d28e0
	{
		ASSERTMSG(!m_disabledByGameMode, TString("Attempting to spawn instance '%s', which is 'disabled by game mode'!", m_szScript));

		IInstance* pInstance = new T;

		pInstance->XML_ConstructDefaults();
		pInstance->Prop_ConstructDefaults();

		return pInstance;
	}
};

#endif
