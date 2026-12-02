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
struct TReactionTable;
struct TGTickParams;
struct TArchive;

struct TLevelPropertiesPersistent {
	TLevelPropertiesPersistent(); // ilevelproperties.cpp:70
	~TLevelPropertiesPersistent(); // ilevelproperties.cpp:75
	TArray<TString> m_xmlEffectsList; /* +0x000 */
}; // sizeof 0x20

struct ILevelProperties : public IInstance /* +0x0 */ {
	INSTANCE_DECLARE(ILevelProperties, IInstance, true) // STUB: SHH 0x1035e800 // STUB: SHH 0x1035e830 // STUB: SHH 0x1035e8b0 // STUB: SHH 0x1035e8e0 // STUB: SHH 0x1035e900
	typedef IInstance Parent;
	ILevelProperties(); // ilevelproperties.cpp:93
	virtual ~ILevelProperties(); // override, ilevelproperties.cpp:123
	virtual void Prop_Serialize(); // override, ilevelproperties.cpp:339
	virtual void PreCache(); // override, ilevelproperties.cpp:134
	virtual bool Init(); // override, ilevelproperties.cpp:152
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
	static ILevelProperties* GetGlobalInstance(); // ilevelproperties.h:104
	static void SetGlobalInstance(ILevelProperties* p); // ilevelproperties.h:105
	TString m_strMYSFile; /* +0x024 */
	TString dialogueFile; /* +0x028 */
	TString m_xmlSpecialFXFile; /* +0x02C */
	TString m_soundLevelDependencyFile; /* +0x030 */
	TString m_soundLevelConfigFile; /* +0x034 */
	TRGB m_sceneAmbientColor; /* +0x038 */
	TRGB m_characterAmbientColor; /* +0x044 */
	TRGB m_playerAmbientColor; /* +0x050 */
	TRGB m_staticMeshAmbientColor; /* +0x05C */
	TRGB m_dynamicMeshAmbientColor; /* +0x068 */
	TRGBA m_blendScreen; /* +0x074 */
	bool m_allowCharFade; /* +0x084 */
	bool m_noActionLevel; /* +0x085 */
	bool m_EnableBloom; /* +0x086 */
	bool m_EnableWeather; /* +0x087 */
	bool m_depthOfField; /* +0x088 */
	float m_HavokBroadPhaseSize; /* +0x08C */
	float clipDepth; /* +0x090 */
	int m_defaultSpawnPointID; /* +0x094 */
	TArray<IInstancePtr<IStreamGroup> > m_dStreamGroup; /* +0x098 */
	TArray<short> m_dSectorToStreamGroupList; /* +0x0B8 */
	IInstancePtr<IStreamGroup> m_pForcedStreamGroup; /* +0x0D8 */
	unsigned int m_segmentToLoad; /* +0x0DC */
	int m_iSegmentPlayer; /* +0x0E0 */
	TArray<TString> m_dStreamError; /* +0x0E4 */
	float m_postCinematic_DelayTime; /* +0x104 */
	GSound* m_postCinematic_Audio; /* +0x108 */
	int m_sequentialExportID; /* +0x10C */
	TReactionTable* m_pReactionTable; /* +0x110 */
	TReactionTable* m_pProjectileTable; /* +0x114 */
	TReactionTable* m_pWeaponTable; /* +0x118 */
protected:
	static ILevelProperties* s_globalInstance;
}; // sizeof 0x11C

#endif
