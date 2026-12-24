#ifndef XMLSPECIALFXMANAGER_H
#define XMLSPECIALFXMANAGER_H

#include "StdString.h"
#include "StdDynArray.hpp"
#include "IObject.h"
#include "XMLSpecialFXObjects.h"
#include "xmlspecialfx_depthoffieldfx.hpp"
#include "TXMLPropertyFormatter.h"
#include "StdMem_Track.h"
#include <limits.h>

struct TXMLPropertyFormatter;
struct TXMLSpecialFX;
struct TDbgXmlPropertyReader;
struct TGTickParams;
// Creates the effect that belongs to an XML element name, when a list of effects is read.
struct TXMLSpecialFXGroupList
{
	TXMLSpecialFX* operator()(TXMLPropertyFormatter& f, const char* name) const;
};
// A named list of special effects from XML. The group owns its effects.
struct TXMLEffectsGroup
{
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x1035eb40
	static const char* XML_GetName() { return "EffectsGroup"; }
	// Starts without effects.
	TXMLEffectsGroup() {} // FUNCTION: SHH 0x10362140
	// Deletes the effects in the group.
	~TXMLEffectsGroup() // FUNCTION: SHH 0x1035ea40
	{
		for (int i = 0; i < m_effects.Length(); ++i)
			delete m_effects[i];
		m_effects.Clear();
	}
	// Transfers the name of the group and its effects to or from XML.
	void XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x103621b0
	{
		f.XML_Attr("Name", m_name);
		f.XML_ElementInstanceList(TXMLSpecialFXGroupList(), m_effects, INT_MAX);
	}

	TString m_name; /* +0x004 */
	TArray<TXMLSpecialFX *> m_effects; /* +0x008 */
	virtual bool IsGlobal() = 0; // vtbl slot 1
}; // sizeof 0x28
// The default effects, at most one per type, each overridden while a triggerable effect of its type runs.
struct TGlobalEffectsList : public TXMLEffectsGroup
{
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10362220
	static const char* XML_GetName() { return "Global"; }
	virtual bool IsGlobal() { return true; } // FUNCTION: SHH 0x10362240
};
// The effects that are started by name, such as the blur while the player inspects something.
struct TTriggerableEffectsList : public TXMLEffectsGroup
{
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10362250
	static const char* XML_GetName() { return "Triggerable"; }
	virtual bool IsGlobal() { return false; } // FUNCTION: SHH 0x10362270
};
// Creates the group that belongs to an XML element name, when a list of groups is read.
struct TXMLEffectsGroupList
{
	TXMLEffectsGroup* operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x10361f90
	{
		if (StrICmp(name, TGlobalEffectsList::XML_GetName()) == 0)
		{
			TXMLEffectsGroup* pGroup = new TGlobalEffectsList;
			pGroup->XML_Serialize(f);
			return pGroup;
		}
		if (StrICmp(name, TTriggerableEffectsList::XML_GetName()) == 0)
		{
			TXMLEffectsGroup* pGroup = new TTriggerableEffectsList;
			pGroup->XML_Serialize(f);
			return pGroup;
		}
		return 0;
	}
};
// Holds the global and the triggerable effects, and deletes them in the end.
struct TXMLEffectsGroupManager
{
	TXMLEffectsGroupManager() // FUNCTION: SHH 0x1081acc0
	{
		m_effectsGroup.Clear();
	}
	~TXMLEffectsGroupManager() // FUNCTION: SHH 0x1035e950
	{
		for (int i = 0; i < m_effectsGroup.Length(); ++i)
			delete m_effectsGroup[i];
		m_effectsGroup.Clear();
	}

	void XML_Serialize(TXMLPropertyFormatter& f)
	{
		f.XML_ElementInstanceList(TXMLEffectsGroupList(), m_effectsGroup, INT_MAX);
	}
	TArray<TXMLEffectsGroup *> m_effectsGroup; /* +0x000 */
}; // sizeof 0x20
// Loads the special effects (fog, weather, camera filters) from XML and starts and stops them.
struct TXMLSpecialFXManager : public IObject /* +0x0 */ {
	INSTANCE_DECLARE(TXMLSpecialFXManager, IObject, true) // FUNCTION: SHH 0x1081ab70 // FUNCTION: SHH 0x1081aba0 // FUNCTION: SHH 0x1081ac20 // FUNCTION: SHH 0x1081ac50 // FUNCTION: SHH 0x1081ac70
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
	static const char* GetEffectGroupNameByType(int type);
	virtual void ReInitEffects(); // vtbl slot 129, xmlspecialfxmanager.cpp:376
	virtual void Tick(const TGTickParams& params); // override, xmlspecialfxmanager.cpp:397
	virtual void CleanupSingleton(); // override, xmlspecialfxmanager.cpp:220
	TDepthOfFieldFX m_SHVHack; /* +0x220 */
	void SHVDOFHackFunction(float Near, float FocusPoint, float Far, float Power, bool bEnabled, float rampTime, int channel); // xmlspecialfxmanager.cpp:575
	void SerializeConsoleDbgInfo(TDbgXmlPropertyReader& f); // xmlspecialfxmanager.cpp:434
	bool SetEditorEffect(bool triggerable, const char* groupName, const char* effectName); // xmlspecialfxmanager.cpp:439
	TXMLSpecialFX* CreateNewFX(bool triggerable, const char* groupName, const char* effectName); // xmlspecialfxmanager.cpp:470
	bool IsActiveFX(TXMLSpecialFX* fx); // xmlspecialfxmanager.cpp:552
private:
	bool MergeEffectSubGroups(const char* pGroupName, TXMLEffectsGroupManager& targetGroup, const TXMLEffectsGroupManager& sourceGroup); // xmlspecialfxmanager.cpp:84
	void GetEffectInGroup(TXMLEffectsGroup* pGroup, const char* groupName, const char* effectName, TArray<int>& indices); // xmlspecialfxmanager.cpp:407
	TXMLEffectsGroupManager m_effectsGroupMgr; /* +0x244 */
}; // sizeof 0x270 (X360: 0x260)

#include "xmlspecialfx_fogfx.hpp"
#include "xmlspecialfx_weatherfxtextures.hpp"
#include "xmlspecialfx_weatherrainfx.hpp"
#include "xmlspecialfx_weathersnowfx.hpp"
#include "xmlspecialfx_weatherfogfx.hpp"
#include "xmlspecialfx_cinemafiltertintfx.hpp"
#include "xmlspecialfx_cinemafilterbrightnessfx.hpp"
#include "xmlspecialfx_cinemafiltertonemapfx.hpp"
#include "xmlspecialfx_cinemafilterbloomfx.hpp"
#include "xmlspecialfx_cinemafilterdepthoffieldfx.hpp"
#include "xmlspecialfx_cinemafiltergrainfx.hpp"
#include "xmlspecialfx_weatherparticlefogfx.hpp"
#include "xmlspecialfx_motionblur.hpp"
#include "xmlspecialfx_heathazefx.hpp"

// The PDB places one factory branch per line. The macro name is unrecorded.
#define XML_SPECIAL_FX(Type) \
	if (!StrICmp(name, Type::XML_GetName())) \
	{ \
		TXMLSpecialFX* p = new Type; \
		p->XML_Serialize(f); \
		return p; \
	}
// Creates the effect with this XML element name and reads its settings. Returns null for an unknown name.
inline TXMLSpecialFX* TXMLSpecialFXGroupList::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x10362550
{
	XML_SPECIAL_FX(TDepthOfFieldFX)
	XML_SPECIAL_FX(TFogFX)
	XML_SPECIAL_FX(TWeatherFXTextures)
	XML_SPECIAL_FX(TWeatherRainFX)
	XML_SPECIAL_FX(TWeatherSnowFX)
	XML_SPECIAL_FX(TWeatherFogFX)
	XML_SPECIAL_FX(TCinemaFilterTintFX)
	XML_SPECIAL_FX(TCinemaFilterBrightnessFX)
	XML_SPECIAL_FX(TCinemaFilterToneMapFX)
	XML_SPECIAL_FX(TCinemaFilterBloomFX)
	XML_SPECIAL_FX(TCinemaFilterDepthOfFieldFX)
	XML_SPECIAL_FX(TCinemaFilterGrainFX)
	XML_SPECIAL_FX(TWeatherParticleFogFX)
	XML_SPECIAL_FX(TMotionBlurFX)
	XML_SPECIAL_FX(THeatHazeFX)

	return 0;
}

#undef XML_SPECIAL_FX


#endif
