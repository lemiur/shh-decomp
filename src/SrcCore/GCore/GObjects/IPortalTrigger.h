#ifndef IPORTALTRIGGER_H
#define IPORTALTRIGGER_H

#include "IEntity.h"
#include "StdDynArray.hpp"
#include "StdString.h"
#include "StdIDString.hpp"

template <class T> struct TArray;
struct TScriptDef;
struct TResource_Base;
struct TSectorPortalEntry {
	// vfptr /* +0x000 */, 1-slot vtable
	bool m_IsEnabled; /* +0x004 */
	int m_SectorIndex; /* +0x008 */
	TString m_PortalName; /* +0x00C */
	TIDString m_PortalNameId; /* +0x010 */
	static TArray<TString> s_dLevelSectorPortalList;
	TSectorPortalEntry(); // iportaltrigger.cpp:19
	virtual void Prop_Serialize(TScriptDef* pScriptDef); // vtbl slot 0, iportaltrigger.cpp:24
	static void ClearLevelSectorPortalList(); // iportaltrigger.cpp:39
	static void AddLevelSectorPortal(const TString& sectorPortalIDString); // iportaltrigger.cpp:46
}; // sizeof 0x1C

struct IPortalTrigger : public IEntity
{
	INSTANCE_DECLARE(IPortalTrigger, IEntity, true) // FUNCTION: SHH 0x102b4910 // FUNCTION: SHH 0x102b4940 // FUNCTION: SHH 0x102b49d0 // FUNCTION: SHH 0x102b4a00 // FUNCTION: SHH 0x102b4a20
protected:
	TArray<TSectorPortalEntry> m_dSectorPortalList; /* +0x210 */
	static void StreamingCallbackLoad(TResource_Base* pMasterResource, void* pThisInstance, void* pData);
	static void StreamingCallbackActivate(TResource_Base* pMasterResource, void* pThisInstance, void* pData);
	static void StreamingCallbackDeactivate(TResource_Base* pMasterResource, void* pThisInstance, void* pData);
	static void StreamingCallbackUnload(TResource_Base* pMasterResource, void* pThisInstance, void* pData);
public:
	IPortalTrigger();
	virtual ~IPortalTrigger();
	virtual const char* SlayEd_QueryDrawSpriteID();
	virtual void Prop_Serialize();
	virtual void InitInLevel();
	void LinkSectors();
	void UpdatePortals();
	virtual void Trigger();
	virtual void UnTrigger();
};

#endif
