#ifndef IINSTANCE_H
#define IINSTANCE_H

#include "../../../Slayer/Standard/TPropertyHandler.h"
#include "../../../Slayer/Standard/StdIDString.hpp"
#include "../../../Slayer/Standard/StdDynArray.h"

struct TInstRenderData;

struct TTypeInfoPrim;
struct TScriptDef;
namespace InstanceTemplates { struct TXMLPropertyTemplate; }
struct TProperty;
struct TArchive;
struct TIDLinkHash;
struct TMatrix4;
// The names of the manager flags are #defines in the original: MANAGERFLAG_SINGLETON is in an assert's
// text (InstanceManager.h); the names of bits 3, 6 and 7 are not recorded.
#define MANAGERFLAG_UNK8 0x8
#define MANAGERFLAG_UNK40 0x40
#define MANAGERFLAG_UNK80 0x80
#define MANAGERFLAG_UNK100 0x100
#define MANAGERFLAG_UNK800 0x800
#define MANAGERFLAG_SINGLETON 0x8000
// The members one line of each instance class declares (iinstance.h:62 for IInstance): its RTTI, its
// script definition and IsEditorType. The macro's name is not recorded; INSTANCE_DECLARE is invented.
// INSTANCE_IMPLEMENT (InstanceManager.h) defines the script members.
#define INSTANCE_DECLARE(Class, ParentClass, bEditorType) 	RTTI_DECLARE(Class, ParentClass) 	static TScriptDef* GetClassScriptDef(); 	virtual TScriptDef* GetScriptDef(); 	virtual unsigned int GetScriptSize(); 	virtual const char* GetScriptName() const; 	static IInstance* GetSingleton(); 	virtual bool IsEditorType() const { return bEditorType; }

struct IInstance : public TPropertyHandler /* +0x0 */ {
	union UInstance {
		int nID; /* +0x000 */
		IInstance* pInstance; /* +0x000 */
	}; // sizeof 0x4
	INSTANCE_DECLARE(IInstance, TPropertyHandler, false)
	int id; /* +0x004 */
	TIDString m_instanceName; /* +0x008 */
	unsigned int managerFlags; /* +0x014 */
	IInstance(); // iinstance.cpp:52
	virtual ~IInstance(); // override, iinstance.cpp:63
	void SetManagerFlags(unsigned int newManagerFlags); // iinstance.cpp:67
	virtual void Prop_ConstructDefaults() {} // override, iinstance.h:74 // FUNCTION: SHH 0x101130a0
	virtual void Prop_Serialize(); // override, iinstance.cpp:125
	virtual void XML_ConstructDefaults() {} // vtbl slot 20, iinstance.h:76 // FUNCTION: SHH 0x101130b0
	virtual void XML_Serialize(InstanceTemplates::TXMLPropertyTemplate& t); // vtbl slot 21, iinstance.h:77
	virtual void Script_Setup(); // vtbl slot 22, iinstance.h:78
	virtual void* Prop_GetPropertyDataPtr(); // override, iinstance.cpp:73
	virtual void* Prop_GetPropertyDataPtrDefault(); // override, iinstance.cpp:78
	virtual TArray<TProperty *>& Prop_GetPropertyArray(); // override, iinstance.cpp:83
	virtual TProperty* Prop_FindProperty(const char* pszDesc); // override, iinstance.cpp:88
	virtual void PreCache() {} // vtbl slot 23, iinstance.h:86 // FUNCTION: SHH 0x101130c0
	virtual void PreCacheForLevelSpecificSingleton() {} // vtbl slot 24, iinstance.h:87 // FUNCTION: SHH 0x101130d0
	virtual bool Init(); // vtbl slot 25, iinstance.h:89
	virtual void InitLevelLoaded() {} // vtbl slot 26, iinstance.h:90 // FUNCTION: SHH 0x101130e0
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // iinstance.cpp:565
	virtual void SlayEd_Init() {} // iinstance.h:93 // FUNCTION: SHH 0x101130f0
	virtual int SlayEd_Tick(float fElapsed); // iinstance.cpp:546
	virtual void SlayEd_Trigger() {} // FUNCTION: SHH 0x10113100
	virtual void SlayEd_Select(bool bSelected) {} // iinstance.h:96 // FUNCTION: SHH 0x10113110
	virtual void SlayEd_PropertyChanged(unsigned int propType); // iinstance.cpp:551
	virtual TScriptDef* GetDuplicationScriptDef() { return GetScriptDef(); } // vtbl slot 27, iinstance.h:100 // FUNCTION: SHH 0x10113120
	virtual bool IsExportable() const;
	virtual int NewID(); // vtbl slot 28, iinstance.cpp:93
	virtual int GetID() const { return id; } // vtbl slot 29, iinstance.h:105 // FUNCTION: SHH 0x10113140
	virtual void SetID(int nID); // vtbl slot 30, iinstance.cpp:101
	virtual void ResetNameToDefault(); // vtbl slot 31, iinstance.cpp:111
	virtual TIDString GetDefaultName(); // vtbl slot 32, iinstance.cpp:116
	virtual void OnNew(); // vtbl slot 33, iinstance.cpp:121
	virtual void Serialize(TArchive& aArchive); // override, iinstance.cpp:218
	virtual void SerializeClass(TArchive& aArchive); // vtbl slot 34, iinstance.cpp:241
	virtual void SerializeProperties(TArchive& aArchive); // override, iinstance.cpp:226
	virtual void SerializeHierarchy(TArchive& aArchive); // vtbl slot 35, iinstance.cpp:245
	virtual IInstance* Duplicate(); // vtbl slot 36, iinstance.cpp:249
	virtual int QueryInputStreamId() { return -1; } // vtbl slot 37, iinstance.h:118 // FUNCTION: SHH 0x10113160
	const InstanceTemplates::TXMLPropertyTemplate* FindPropertyTemplate(const TIDString& name); // iinstance.cpp:198
	virtual bool IsDefaultTemplateProperty(const TProperty* prop); // override, iinstance.cpp:211
	void AssignTemplateProperties(); // iinstance.cpp:184
	virtual void UpdateIDLinks(TIDLinkHash& aIDLinkHash, unsigned int nUpdateTypes); // vtbl slot 38, iinstance.cpp:272
	virtual void FixupInstancePtrs(); // vtbl slot 39, iinstance.cpp:288
	virtual bool IsInstanceRef(IInstance* pInstance, unsigned int nUpdateTypes); // vtbl slot 40, iinstance.cpp:315
	virtual void UpdateInstanceRef(IInstance* pInstanceOld, IInstance* pInstanceNew, unsigned int nUpdateTypes); // vtbl slot 41, iinstance.cpp:339
	virtual void AccumulateInstanceRef(TArray<IInstance *>& aInstanceArray, unsigned int nUpdateTypes); // vtbl slot 42, iinstance.cpp:355
	void SetSlayEdPtr(void*);
	void* GetSlayEdPtr();
	static int GetNextID(); // iinstance.h:148
	static void SetCameraTransform(const TMatrix4* pCameraTransform) { sm_pCameraTransform = pCameraTransform; } // iinstance.h:150
	static const TMatrix4* GetCameraTransform(); // iinstance.h:151
	static void SetPlayerTransform(const TMatrix4* pPlayerTransform) { sm_pPlayerTransform = pPlayerTransform; } // iinstance.h:153
	static const TMatrix4* GetPlayerTransform() { return sm_pPlayerTransform; } // iinstance.h:154
	static void SetSceneArchiveVersion(unsigned int ver) { sm_nSceneArchiveVersion = ver; } // iinstance.h:156
	static unsigned int GetSceneArchiveVersion();
protected:
	static int sm_nLastID;
	static unsigned int sm_nSceneArchiveVersion;
	static const TMatrix4* sm_pCameraTransform;
	static const TMatrix4* sm_pPlayerTransform;
private:
	TIDString m_templateName; /* +0x018 */
	// PC only (the editor build): not in the X360 PDB.
	void* unk24; /* +0x024 */
	TIDString unk28; /* +0x028 */
}; // sizeof 0x34 (X360: 0x24)

inline void IInstance::XML_Serialize(InstanceTemplates::TXMLPropertyTemplate& t)
{
}

inline void IInstance::Script_Setup()
{
}

inline bool IInstance::Init()
{
	return true;
}

inline bool IInstance::IsExportable() const
{
	return false;
}

TArchive& operator<<(TArchive& aArchive, IInstance*& pInstance); // iinstance.cpp:429

#endif
