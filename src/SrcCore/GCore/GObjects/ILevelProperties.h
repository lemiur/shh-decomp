#ifndef ILEVELPROPERTIES_H
#define ILEVELPROPERTIES_H

#include "StdString.h"
#include "StdColor.h"
#include "StdDynArray.h"
#include "IInstance.h"
#include "../IInstancePtr.hpp"

struct TTypeInfoPrim;
struct TScriptDef;
struct IStreamGroup;
struct GSound;
struct TXactInfoReader;
struct TReactionTable;
struct TGTickParams;
struct TArchive;

struct TLevelPropertiesPersistent {
	TLevelPropertiesPersistent(); // ilevelproperties.cpp:70
	~TLevelPropertiesPersistent(); // ilevelproperties.cpp:75
	TArray<TString> m_xmlEffectsList; /* +0x000 */
}; // sizeof 0x20

struct ILevelProperties : public IInstance /* +0x0 */ {
	INSTANCE_DECLARE(ILevelProperties, IInstance, true) // FUNCTION: SHH 0x1035e800 // FUNCTION: SHH 0x1035e830 // FUNCTION: SHH 0x1035e8b0 // FUNCTION: SHH 0x1035e8e0 // FUNCTION: SHH 0x1035e900
	typedef IInstance Parent;
	ILevelProperties(); // ilevelproperties.cpp:93
	virtual ~ILevelProperties(); // override, ilevelproperties.cpp:123
	virtual void Prop_Serialize(); // override, ilevelproperties.cpp:339
	virtual void PreCache(); // override, ilevelproperties.cpp:134
	virtual bool Init(); // override, ilevelproperties.cpp:152
	virtual void SlayEd_Init(); void GetSoundCategory(TString& soundBank, TString& cue, TString& category); // PC only
	virtual void InitLevelLoaded(); // override, ilevelproperties.cpp:318
	virtual void Tick(const TGTickParams& params); // vtbl slot 43, ilevelproperties.cpp:372
	static TArray<TString>& GetXMLEffectsList(); // ilevelproperties.cpp:602
	void GetScriptDefNames(TArray<TString>& nameArray, TScriptDef* pScriptDef); // ilevelproperties.cpp:607
	void SetActionLevel(bool bOn); // ilevelproperties.cpp:311
	TRGBA QueryBufferClearColor(const TRGB* fogColor); // ilevelproperties.cpp:593
	void UpdatePlayerSegment(); // ilevelproperties.cpp:520
	void Segment_SkipDebugDelay(); // ilevelproperties.cpp:534
	void QueryStreamInfo(TArray<TString>& dString, TArray<bool>& dActive); // ilevelproperties.cpp:549
	virtual void SerializeProperties(TArchive& aArchive); // override, ilevelproperties.cpp:143
	static ILevelProperties* GetGlobalInstance() { return s_globalInstance; } // ilevelproperties.h:104
	static void SetGlobalInstance(ILevelProperties* p) { s_globalInstance = p; } // ilevelproperties.h:105
	TString m_strMYSFile; /* +0x034 */
	TString dialogueFile; /* +0x038 */
	TString m_xmlSpecialFXFile; /* +0x03C */
	TString m_soundLevelDependencyFile; /* +0x040 */
	TString m_soundLevelConfigFile; /* +0x044 */
	TString unk48; /* +0x048, PC only */
	TXactInfoReader* m_pXactInfoReader; /* +0x04C, PC only */
	TRGB m_sceneAmbientColor; /* +0x050 */
	TRGB m_characterAmbientColor; /* +0x05C */
	TRGB m_playerAmbientColor; /* +0x068 */
	TRGB m_staticMeshAmbientColor; /* +0x074 */
	TRGB m_dynamicMeshAmbientColor; /* +0x080 */
	TRGBA m_blendScreen; /* +0x08C */
	bool m_allowCharFade; /* +0x09C */
	bool m_noActionLevel; /* +0x09D */
	bool m_EnableBloom; /* +0x09E */
	bool m_EnableWeather; /* +0x09F */
	bool m_depthOfField; /* +0x0A0 */
	float m_HavokBroadPhaseSize; /* +0x0A4 */
	float clipDepth; /* +0x0A8 */
	int m_defaultSpawnPointID; /* +0x0AC */
	TArray<IInstancePtr<IStreamGroup> > m_dStreamGroup; /* +0x0B0 */
	TArray<short> m_dSectorToStreamGroupList; /* +0x0D0 */
	IInstancePtr<IStreamGroup> m_pForcedStreamGroup; /* +0x0F0 */
	unsigned int m_segmentToLoad; /* +0x0F4 */
	int m_iSegmentPlayer; /* +0x0F8 */
	TArray<TString> m_dStreamError; /* +0x0FC */
	float m_postCinematic_DelayTime; /* +0x11C */
	GSound* m_postCinematic_Audio; /* +0x120 */
	int m_sequentialExportID; /* +0x124 */
	TReactionTable* m_pReactionTable; /* +0x128 */
	TReactionTable* m_pProjectileTable; /* +0x12C */
	TReactionTable* m_pWeaponTable; /* +0x130 */
protected:
	static ILevelProperties* s_globalInstance;
}; // sizeof 0x134 (X360: 0x11C)

#include "StdMemory.h"
#include "TSystemsManager.h"

struct TLevelPropertiesData : public TPersistentData<TLevelPropertiesPersistent>
{
	typedef TLevelPropertiesData IInitAfterType;
	static TSystemsManagerItemBase* GetSystemsManagerItemBase();
	static TSystemsManagerItem<TLevelPropertiesData, IInitAfterType> sm_aSystemsManagerItem;
};

#endif
