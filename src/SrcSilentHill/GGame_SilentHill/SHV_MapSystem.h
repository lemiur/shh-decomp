#ifndef SHV_MAPSYSTEM_H
#define SHV_MAPSYSTEM_H

#include "IEntity.h"
#include "StdIDString.hpp"
#include "StdDynArray.hpp"
#include "StdString.h"
#include "../../Slayer/Standard/StdMathVector.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"

struct TXMLPropertyFormatter;
struct TArchive;
struct TRndTexture;
struct TGMMesh;
struct TInstRenderData;
struct IObject;

enum EMapState {
	MapState_Locked = 0,
	MapState_Unlocked = 1,
	MapState_Count = 2,
};

enum EMapNotationType {
	MapNotation_OpenDoor = 0,
	MapNotation_LockedDoor = 1,
	MapNotation_DeadDoor = 2,
	MapNotation_Barrier = 3,
	MapNotation_Impassible = 4,
	MapNotation_ActionRequired = 5,
	MapNotation_IncompleteObjective = 6,
	MapNotation_CompleteObjective = 7,
	MapNotation_SavePoint = 8,
	MapNotation_Custom = 9,
};

struct TMapNotation {
	TMapNotation();
	virtual ~TMapNotation() {} // FUNCTION: SHH 0x10d79be0
	virtual void PreCache() {} // FUNCTION: SHH 0x10d79b70
	virtual void Init() {} // FUNCTION: SHH 0x10d79b80
	virtual void Tick(float elapsed) {} // FUNCTION: SHH 0x10d79b90
	virtual void Render(float) = 0;
	void SetRenderPosition(const TVector& renderPosition);
	void SetRotation(float rotation);
	void SetScale(float scale);
protected:
	TVector m_renderPosition; /* +0x010 */
	float m_xRotation; /* +0x020 */
	float m_yRotation; /* +0x024 */
	float m_zRotation; /* +0x028 */
	float m_scale; /* +0x02C */
};

struct TMapNotationText : public TMapNotation {
	TMapNotationText(const TIDString& notationTextTag);
	virtual void Render(float alphaValue);
private:
	TIDString m_notationTextTag; /* +0x030 */
};

struct TMapNotationMesh : public TMapNotation {
	TMapNotationMesh(const TString& meshFileName);
	virtual ~TMapNotationMesh();
	virtual void PreCache();
	virtual void Init();
	virtual void Tick(float elapsed);
	virtual void Render(float alphaValue);
private:
	TVector m_center; /* +0x030 */
	TGMMesh* m_pMesh; /* +0x040 */
	TString m_meshFileName; /* +0x044 */
};

struct IMapCorner : public IEntity /* +0x0 */ {
	INSTANCE_DECLARE(IMapCorner, IEntity, true) // FUNCTION: SHH 0x10d79cc0 // FUNCTION: SHH 0x10d79cf0 // FUNCTION: SHH 0x10d79d80 // FUNCTION: SHH 0x10d79db0 // FUNCTION: SHH 0x10d79dd0
	IMapCorner();
};

struct IMapPositionOffset : public IEntity /* +0x0 */ {
	INSTANCE_DECLARE(IMapPositionOffset, IEntity, true) // FUNCTION: SHH 0x10d79e20 // FUNCTION: SHH 0x10d79e50 // FUNCTION: SHH 0x10d79ee0 // FUNCTION: SHH 0x10d79f10 // FUNCTION: SHH 0x10d79f30
	IMapPositionOffset();
	virtual void Prop_Serialize();
	virtual void Trigger();
	virtual void UnTrigger();
	void GetOffset(TVector& offset) const { offset = m_offset; }
private:
	TVector m_offset; /* +0x220 (PDB +0x210) */
};

struct IMapNotation : public IEntity /* +0x0 */ {
	INSTANCE_DECLARE(IMapNotation, IEntity, true) // FUNCTION: SHH 0x10d79f80 // FUNCTION: SHH 0x10d79fb0 // FUNCTION: SHH 0x10d7a040 // FUNCTION: SHH 0x10d7a070 // FUNCTION: SHH 0x10d7a090
	IMapNotation();
	virtual ~IMapNotation();
	virtual void Serialize(TArchive& aArchive);
	virtual bool SerializePersistentData(TArchive& aArchive);
	virtual void PreCache();
	virtual bool Init();
	virtual void Object_Remove();
	virtual void Prop_Serialize();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList);
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void UnGhost();
	TMapNotation* GetMapNotation() const { return m_pMapNotation; }
protected:
	void GetNotationFileName(TString& fileName);
private:
	TMapNotation* m_pMapNotation; /* +0x220 (PDB +0x210) */
	float m_notationScale; /* +0x224 */
	EMapNotationType m_eNotationType; /* +0x228 */
	TString m_customNotationFileName; /* +0x22C */
	TIDString m_notationTextTag; /* +0x230 */
	bool m_bGhostAtStartup; /* +0x23C */
};

struct ICurrentMap : public IEntity /* +0x0 */ {
	static ICurrentMap* GetCurrentMap() { return m_spCurrentMap; }
	INSTANCE_DECLARE(ICurrentMap, IEntity, true) // FUNCTION: SHH 0x10d7a0e0 // FUNCTION: SHH 0x10d7a110 // FUNCTION: SHH 0x10d7a1a0 // FUNCTION: SHH 0x10d7a1d0 // FUNCTION: SHH 0x10d7a1f0
	ICurrentMap();
	virtual void Prop_Serialize();
	virtual void Serialize(TArchive& aArchive);
	virtual void PreCache();
	virtual bool Init();
	virtual void Object_Remove();
	virtual void Trigger();
	virtual void UnTrigger();
	void SetCurrentOffset(IInstancePtr<IMapPositionOffset> pOffset);
	void ClearCurrentOffset();
	float GetMapWidth() const;
	float GetMapHeight() const;
	TIDString GetMapName() const { return m_mapName; } // STUB: SHH 0x10d7a2b0 // The inline getter needs a reconstructed streaming caller that emits it.
	TMapNotationMesh* GetPlayerArrow() const { return m_pMapNotationMesh; }
	IMapCorner* GetUpperLeftCorner() const { return m_pUpperLeftCorner; }
	IMapCorner* GetLowerRightCorner() const { return m_pLowerRightCorner; }
	void GetObjectRatio(IInstancePtr<IObject> pObject, TVector2& ratio) const;
	void GetObjectRotation(IInstancePtr<IObject> pObject, const TVector& position, float& rotation) const;
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList);
	virtual const char* SlayEd_QueryDrawSpriteID();
	void GetLinkedNotations(TArray<IInstancePtr<IObject> >& dNotationList) const;
protected:
	void GetOffset(TVector& offset) const;
	void StartStreaming();
private:
	static ICurrentMap* m_spCurrentMap;
	TArray<IInstancePtr<IObject> > m_dLinkedNotations; /* +0x220 (PDB +0x210) */
	TMapNotationMesh* m_pMapNotationMesh; /* +0x240 */
	IInstancePtr<IMapCorner> m_pUpperLeftCorner; /* +0x244 */
	IInstancePtr<IMapCorner> m_pLowerRightCorner; /* +0x248 */
	IInstancePtr<IMapPositionOffset> m_pPositionOffset; /* +0x24C */
	TIDString m_mapName; /* +0x250 */
	bool m_bSetAsCurrentMapAtStartup; /* +0x25C */
};

struct ISilentHillMapEntryTrigger : public IEntity /* +0x0 */ {
	INSTANCE_DECLARE(ISilentHillMapEntryTrigger, IEntity, true) // FUNCTION: SHH 0x10d7a300 // FUNCTION: SHH 0x10d7a330 // FUNCTION: SHH 0x10d7a3c0 // FUNCTION: SHH 0x10d7a3f0 // FUNCTION: SHH 0x10d7a410
	ISilentHillMapEntryTrigger();
	virtual void Prop_Serialize();
	virtual void Trigger();
private:
	TIDString m_mapName; /* +0x220 (PDB +0x210) */
	EMapState m_eMapState; /* +0x22C */
};

struct TSilentHillMap {
	TSilentHillMap();
	~TSilentHillMap();
	static const char* XML_GetName() { return "Map"; }
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10d7a4a0
	void XML_Serialize(TXMLPropertyFormatter& f);
	void PreCache();
	void Init();
	bool SerializePersistentData(TArchive& aArchive);
	void Destroy();
	void SetMapState(EMapState eState) { m_eMapState = eState; }
	EMapState GetMapState() const { return m_eMapState; }
	TIDString GetMapName() const { return m_entryName; } // FUNCTION: SHH 0x10d7a4e0
	int GetNormalMapDepth() const { return m_normalMapDepth; }
	int GetZoomMapDepth() const { return m_zoomMapDepth; }
private:
	TIDString m_entryName; /* +0x004 */
	int m_normalMapDepth; /* +0x010 */
	int m_zoomMapDepth; /* +0x014 */
	TResource<TRndTexture> m_pTexture; /* +0x018 */
	EMapState m_eMapState; /* +0x01C */
};

struct TSilentHillMapDatabase {
	TSilentHillMapDatabase();
	~TSilentHillMapDatabase();
	static const char* XML_GetName() { return "MapList"; }
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10d7a4c0
	void XML_Serialize(TXMLPropertyFormatter& f);
	void PreCache();
	void Init();
	bool SerializePersistentData(TArchive& aArchive);
	void SetMapState(TIDString entryName, EMapState eState);
	EMapState GetMapState(TIDString entryName) const;
	void SlayEd_GetMapNameList(TArray<TIDString>& dMapNameList);
	void GetMapList(TArray<TSilentHillMap>& dMapList);
	void Reset();
private:
	TArray<TSilentHillMap> m_dEntries; /* +0x004 */
};

struct ISilentHillMapManager : public IEntity /* +0x0 */ {
	INSTANCE_DECLARE(ISilentHillMapManager, IEntity, false) // FUNCTION: SHH 0x10d7a530 // FUNCTION: SHH 0x10d7a560 // FUNCTION: SHH 0x10d7a5f0 // FUNCTION: SHH 0x10d7a620 // FUNCTION: SHH 0x10d7a640
	ISilentHillMapManager();
	virtual void PreCache();
	virtual bool Init();
	virtual bool SerializePersistentData(TArchive& aArchive);
	virtual void Object_Remove();
	static void SlayEd_GetMapNameList(TArray<TIDString>& dMapNameList);
	TSilentHillMapDatabase* GetDatabase() const { return m_pDatabase; }
	void ResetDatabase();
protected:
	static void LoadXMLFile();
private:
	static TSilentHillMapDatabase* m_pDatabase;
};

struct ISilentHillTriggerMapScreen : public IEntity /* +0x0 */ {
	INSTANCE_DECLARE(ISilentHillTriggerMapScreen, IEntity, true) // FUNCTION: SHH 0x10d7a690 // FUNCTION: SHH 0x10d7a6c0 // FUNCTION: SHH 0x10d7a750 // FUNCTION: SHH 0x10d7a780 // FUNCTION: SHH 0x10d7a7a0
	ISilentHillTriggerMapScreen();
	virtual void Trigger();
};

#endif
