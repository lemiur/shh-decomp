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

struct TIDString;
struct TProfiled {
	TArray<TIDString> m_dProfileName; /* +0x000 */
	void XML_Serialize(TXMLPropertyFormatter& f); // iinteractivemesh.cpp:148
}; // sizeof 0x20

struct TCharacterClassRestrictions {
	TArray<TString> m_dDisallowCharacterClassNames; /* +0x000 */
	TArray<enum EAICharClass> m_dDisallowCharClasses; /* +0x020 */
	TArray<TString> m_dAllowCharacterClassNames; /* +0x040 */
	TArray<enum EAICharClass> m_dAllowCharClasses; /* +0x060 */
	void XML_Serialize(TXMLPropertyFormatter& f); // iinteractivemesh.cpp:156
}; // sizeof 0x80

struct TInteractiveFeedback {
	TArray<TIDString> m_dOnTouchText; /* +0x000 */
	int m_indexOnTouchText; /* +0x020 */
	float m_delayOnTouchText; /* +0x024 */
	TArray<TIDString> m_dOnTouchNotEquipedText; /* +0x028 */
	int m_indexOnTouchNotEquipedText; /* +0x048 */
	float m_delayOnTouchNotEquipedText; /* +0x04C */
	TArray<TIDString> m_dOnTouchMissingRequirementText; /* +0x050 */
	int m_indexOnTouchMissingRequirementText; /* +0x070 */
	float m_delayOnTouchMissingRequirementText; /* +0x074 */
	TArray<TIDString> m_dOnTouchHasRequirementText; /* +0x078 */
	int m_indexOnTouchHasRequirementText; /* +0x098 */
	float m_delayOnTouchHasRequirementText; /* +0x09C */
	TArray<TIDString> m_dOnSuccessText; /* +0x0A0 */
	int m_indexOnSuccessText; /* +0x0C0 */
	float m_onSuccessTextTime; /* +0x0C4 */
	TArray<TIDString> m_dOnFailedText; /* +0x0C8 */
	int m_indexOnFailedText; /* +0x0E8 */
	float m_onFailedTextTime; /* +0x0EC */
	TArray<TIDString> m_dOnFailedMissingRequirementText; /* +0x0F0 */
	int m_indexOnFailedMissingRequirementText; /* +0x110 */
	float m_onFailedMissingRequirementTextTime; /* +0x114 */
	TArray<TIDString> m_dOnFailedNotEquipedText; /* +0x118 */
	int m_indexOnFailedNotEquipedText; /* +0x138 */
	float m_onFailedNotEquipedTextTime; /* +0x13C */
	TInteractiveFeedback(); // iinteractivemesh.cpp:1791
	void XML_Serialize(TXMLPropertyFormatter& f); // iinteractivemesh.cpp:1795
}; // sizeof 0x140

#endif
