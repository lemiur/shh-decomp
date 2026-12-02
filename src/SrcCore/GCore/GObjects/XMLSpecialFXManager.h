#ifndef XMLSPECIALFXMANAGER_H
#define XMLSPECIALFXMANAGER_H

#include "StdString.h"
#include "StdDynArray.h"
#include "IObject.h"
#include "XMLSpecialFXObjects.h"
#include "xmlspecialfx_depthoffieldfx.hpp"

struct TXMLPropertyFormatter;
struct TXMLSpecialFX;
struct TDbgXmlPropertyReader;
struct TGTickParams;

struct TXMLEffectsGroup {
	// vfptr /* +0x000 */, 2-slot vtable
	virtual const char* XML_GetInstName() const; // vtbl slot 0, xmlspecialfxmanager.h:96
	static const char* XML_GetName();
	TXMLEffectsGroup(); // xmlspecialfxmanager.h:98
	~TXMLEffectsGroup(); // xmlspecialfxmanager.h:103
	void XML_Serialize(TXMLPropertyFormatter& f); // xmlspecialfxmanager.h:110
	TString m_name; /* +0x004 */
	TArray<TXMLSpecialFX *> m_effects; /* +0x008 */
	virtual bool IsGlobal() = 0; // vtbl slot 1
}; // sizeof 0x28

struct TXMLEffectsGroupManager {
	TXMLEffectsGroupManager() // STUB: SHH 0x1081acc0
	{
		m_effectsGroup.Clear();
	}
	~TXMLEffectsGroupManager(); // xmlspecialfxmanager.h:150
	void XML_Serialize(TXMLPropertyFormatter& f); // xmlspecialfxmanager.h:157
	TArray<TXMLEffectsGroup *> m_effectsGroup; /* +0x000 */
}; // sizeof 0x20

struct TXMLSpecialFXManager : public IObject /* +0x0 */ {
	INSTANCE_DECLARE(TXMLSpecialFXManager, IObject, true) // STUB: SHH 0x1081ab70 // STUB: SHH 0x1081aba0 // STUB: SHH 0x1081ac20 // STUB: SHH 0x1081ac50 // STUB: SHH 0x1081ac70
	typedef IObject Parent;
	TXMLSpecialFXManager(); // xmlspecialfxmanager.cpp:45
	virtual ~TXMLSpecialFXManager(); // override, xmlspecialfxmanager.cpp:52
	void BeginSerialization(); // xmlspecialfxmanager.cpp:68
	bool SerializeDataFromXML(const char* pFilename, bool reload); // xmlspecialfxmanager.cpp:155
	void EndSerialization(); // xmlspecialfxmanager.cpp:198
	void BeginPreCache(); // xmlspecialfxmanager.cpp:250
	void PreCacheDataFromXML(const char* pFilename); // xmlspecialfxmanager.cpp:254
	void EndPreCache(); // xmlspecialfxmanager.cpp:285
	bool SetEffect(const char* groupName, const char* effectTypeName, const char* effectName, int channel); // xmlspecialfxmanager.cpp:306
	bool SetTriggerableEffect(const char* effectTypeName, const char* effectName, int channel); // xmlspecialfxmanager.cpp:300
	bool ResetTriggerableEffect(const char* effectTypeName, bool firstTime); // xmlspecialfxmanager.cpp:337
	void ClearEffectChannel(int channel); // xmlspecialfxmanager.cpp:402
	virtual bool Init(); // override, xmlspecialfxmanager.cpp:369
	virtual void ReInitEffects(); // vtbl slot 129, xmlspecialfxmanager.cpp:376
	virtual void Tick(const TGTickParams& params); // override, xmlspecialfxmanager.cpp:397
	virtual void CleanupSingleton(); // override, xmlspecialfxmanager.cpp:220
	TDepthOfFieldFX m_SHVHack; /* +0x210 */
	void SHVDOFHackFunction(float Near, float FocusPoint, float Far, float Power, bool bEnabled, float rampTime, int channel); // xmlspecialfxmanager.cpp:575
	void SerializeConsoleDbgInfo(TDbgXmlPropertyReader& f); // xmlspecialfxmanager.cpp:434
	bool SetEditorEffect(bool triggerable, const char* groupName, const char* effectName); // xmlspecialfxmanager.cpp:439
	TXMLSpecialFX* CreateNewFX(bool triggerable, const char* groupName, const char* effectName); // xmlspecialfxmanager.cpp:470
	bool IsActiveFX(TXMLSpecialFX* fx); // xmlspecialfxmanager.cpp:552
private:
	bool MergeEffectSubGroups(const char* pGroupName, TXMLEffectsGroupManager& targetGroup, const TXMLEffectsGroupManager& sourceGroup); // xmlspecialfxmanager.cpp:84
	void GetEffectInGroup(TXMLEffectsGroup* pGroup, const char* groupName, const char* effectName, TArray<int>& indices); // xmlspecialfxmanager.cpp:407
	TXMLEffectsGroupManager m_effectsGroupMgr; /* +0x234 */
}; // sizeof 0x260

#endif
