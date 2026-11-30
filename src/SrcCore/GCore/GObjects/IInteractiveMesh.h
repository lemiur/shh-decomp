#ifndef IINTERACTIVEMESH_H
#define IINTERACTIVEMESH_H

#include "StdDynArray.h"
#include "../IInstancePtr.hpp"
#include "StdIDString.hpp"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"

struct TString;
struct TTypeInfoPrim;
template <class T> struct IInstancePtr;
struct IPickup;
struct TScriptDef;
struct IInteractiveMesh;
struct TInstRenderData;
struct TXMLPropertyFormatter;
struct TInteractiveItem {
	TArray<TString> dItemType; /* +0x000 */
	TArray<TTypeInfoPrim> m_dItemType; /* +0x020 */
	TArray<TString> m_dWeaponName; /* +0x040 */
	TArray<IInstancePtr<IPickup> > m_dpSpecificItem; /* +0x060 */
	TInteractiveItem(); // iinteractivemesh.cpp:4347
	void Prop_Serialize(TScriptDef* pScriptDef); // iinteractivemesh.cpp:4351
	void SlayEd_QueryDrawInfo(IInteractiveMesh* pThis, TArray<TInstRenderData *>& dList); // iinteractivemesh.cpp:4371
	void XML_Serialize(TXMLPropertyFormatter& f); // iinteractivemesh.cpp:4379
}; // sizeof 0x80

struct IObject;
template <class T> struct TArray;
struct TArchive;
struct TInteractiveTriggerList {
	IInstancePtr<IObject> m_pObject; /* +0x000 */
	bool m_bUntrigger; /* +0x004 */
	bool m_bOnce; /* +0x005 */
	float m_percentage; /* +0x008 */
	TIDString m_idsStateName; /* +0x00C */
	TIDString m_idsAttachmentName; /* +0x018 */
	bool m_bTriggered; /* +0x024 */
	TInteractiveTriggerList(); // iinteractivemesh.cpp:4562
	void Prop_Serialize(TScriptDef* pScriptDef); // iinteractivemesh.cpp:4568
	void SlayEd_QueryDrawInfo(IInteractiveMesh* pThis, TArray<TInstRenderData *>& dList); // iinteractivemesh.cpp:4590
	bool SerializePersistentData(TArchive& aArchive); // iinteractivemesh.cpp:4650
}; // sizeof 0x28

struct IMesh;
template <class T> struct TArray;
struct TLinkedMeshMapEntry {
	TIDString m_idsMountName; /* +0x000 */
	IInstancePtr<IMesh> m_pIMesh; /* +0x00C */
	bool m_bNeedsTick; /* +0x010 */
	TLinkedMeshMapEntry(); // iinteractivemesh.cpp:617
	void Prop_Serialize(TScriptDef* pScriptDef); // iinteractivemesh.cpp:621
	void SlayEd_QueryDrawInfo(IInteractiveMesh* pThis, TArray<TInstRenderData *>& dList); // iinteractivemesh.cpp:635
}; // sizeof 0x14

namespace HavokAnimationAPI { struct THavokAnimData; }
struct TInteractiveLinkedMesh;
struct TInteractivePlayState;
struct TInteractiveMeshModify;
struct TInternalLinkedMesh {
	TIDString m_idsMountName; /* +0x000 */
	TResource<HavokAnimationAPI::THavokAnimData> m_AnimationHandle; /* +0x00C */
	float m_animationSpeed; /* +0x010 */
	float m_totalAnimTime; /* +0x014 */
	float m_currentAnimTime; /* +0x018 */
	float m_tweenTicks; /* +0x01C */
	float m_animationTween; /* +0x020 */
	bool m_bPlayBackward; /* +0x024 */
	bool m_bPlayAfterFinished; /* +0x025 */
	bool m_bSyncAnimToCharacter; /* +0x026 */
	TInteractiveLinkedMesh* m_pLinkedMesh; /* +0x028 */
	TArray<TInteractivePlayState> m_dSoundState; /* +0x02C */
	TArray<TInteractivePlayState> m_dFXState; /* +0x04C */
	TArray<TInteractivePlayState> m_dChunkState; /* +0x06C */
	TArray<TInteractiveMeshModify> m_dMeshModify; /* +0x08C */
	TInternalLinkedMesh(); // iinteractivemesh.cpp:3956
}; // sizeof 0xAC

#endif
