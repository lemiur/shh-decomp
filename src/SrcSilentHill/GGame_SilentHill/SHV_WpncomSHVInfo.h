#ifndef SHV_WPNCOMSHVINFO_H
#define SHV_WPNCOMSHVINFO_H

#include "IWeapon.h"

enum ePickupType
{
	PICKUP_TYPE_ITEM = 0,
	PICKUP_TYPE_WEAPON = 1,
	PICKUP_TYPE_PHOTO = 2,
	PICKUP_TYPE_CLUE = 3,
	PICKUP_TYPE_NONE = 4,
	PICKUP_ACTION_COUNT = 5
};

struct TTypeInfoPrim;
struct TRndTexture;
struct TXMLPropertyFormatter;
struct IWeapon;
struct TGTickParams;
struct TWeaponComponentSHVInfo : public TWeaponComponentBase
{
	RTTI_DECLARE(TWeaponComponentSHVInfo, TWeaponComponentBase)
 // FUNCTION: SHH 0x10ee7e10 // FUNCTION: SHH 0x10ee7e40 // FUNCTION: SHH 0x10ee7ec0 // FUNCTION: SHH 0x10ee7ef0
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10ee7df0
	static const char* XML_GetName() { return "SHVInfo"; }
	TString iconFileName; /* +0x010 */
private:
	TResource<TRndTexture> m_pSmallIconTexture; /* +0x014 */
	ePickupType m_ePickupType; /* +0x018 */
	TString m_smallIconFileName; /* +0x01C */
	TIDString m_titleTextTag; /* +0x020 */
	TIDString m_descriptionTextTag; /* +0x02C */
	TIDString m_pickupTextTag; /* +0x038 */
	TIDString m_scriptFunctionWhenUsed; /* +0x044 */
	TIDString m_scriptFunctionWhenPickedUp; /* +0x050 */
	float m_inspectionDepth; /* +0x05C */
	float m_inspectionXRotation; /* +0x060 */
	float m_inspectionYRotation; /* +0x064 */
	float m_inspectionZRotation; /* +0x068 */
	bool m_bBeingInspected; /* +0x06C */
	bool m_bDeleteOnUse; /* +0x06D */
	bool m_bRemoveFromInventoryOnUse; /* +0x06E */
	bool m_bStackItem; /* +0x06F */
	bool m_bQuickInventoryItem; /* +0x070 */
	bool m_bAddedToCharacterLookAt; /* +0x071 */
	bool m_bStopped; /* +0x072 */
public:
	TWeaponComponentSHVInfo(); // shv_wpncomshvinfo.cpp:28
	virtual ~TWeaponComponentSHVInfo(); // override, shv_wpncomshvinfo.cpp:33
	virtual void PreCache(TXMLPropertyFormatter& f); // override, shv_wpncomshvinfo.cpp:38
	virtual bool Init(IWeapon* owner); // override, shv_wpncomshvinfo.cpp:49
	virtual bool ReInitialize(); // override, shv_wpncomshvinfo.cpp:64
	virtual bool Question(eWeaponQuestions questionAsked, void* questionData); // override, shv_wpncomshvinfo.cpp:72
	virtual void XML_Serialize(TXMLPropertyFormatter& f); // override, shv_wpncomshvinfo.cpp:88
	virtual void Tick(const TGTickParams& params); // override, shv_wpncomshvinfo.cpp:110
	virtual bool BeginAction(const int actionToFulfill, void* actionData); // override, shv_wpncomshvinfo.cpp:119
	virtual bool EndAction(const int actionToFinish); // override, shv_wpncomshvinfo.cpp:144
	ePickupType GetPickupType() const;
	void GetSmallIconTexture(TResource<TRndTexture>& pTexture); // shv_wpncomshvinfo.cpp:83
	const char* GetSmallIconFileName() const { return *m_smallIconFileName; } // shv_wpncomshvinfo.h:78
	TIDString GetTitleTextTag() const { return m_titleTextTag; } // shv_wpncomshvinfo.h:80
	TIDString GetDescriptionTextTag() const { return m_descriptionTextTag; } // shv_wpncomshvinfo.h:81
	TIDString GetPickupTextTag() const { return m_pickupTextTag; } // shv_wpncomshvinfo.h:82 // FUNCTION: SHH 0x10da8940
	TIDString GetScriptFunctionWhenUsed() const { return m_scriptFunctionWhenUsed; } // shv_wpncomshvinfo.h:83 // FUNCTION: SHH 0x10dc01c0
	TIDString GetScriptFunctionWhenPickedUp() const { return m_scriptFunctionWhenPickedUp; } // shv_wpncomshvinfo.h:84 // FUNCTION: SHH 0x10dd6ef0
	float GetInspectionDepth() const { return m_inspectionDepth; } // shv_wpncomshvinfo.h:86
	float GetInspectionXRotation() const { return m_inspectionXRotation; } // shv_wpncomshvinfo.h:87
	float GetInspectionYRotation() const { return m_inspectionYRotation; } // shv_wpncomshvinfo.h:88
	float GetInspectionZRotation() const { return m_inspectionZRotation; } // shv_wpncomshvinfo.h:89
	bool DeleteOnUse() const { return m_bDeleteOnUse; } // shv_wpncomshvinfo.h:91
	bool RemoveFromInventoryOnUse() const { return m_bRemoveFromInventoryOnUse; } // shv_wpncomshvinfo.h:92
	bool StackItem() const;
	bool IsQuickInventoryItem() const { return m_bQuickInventoryItem; } // shv_wpncomshvinfo.h:94
private:
	void StopHeadTracking(); // shv_wpncomshvinfo.cpp:176
	void StartHeadTracking(); // shv_wpncomshvinfo.cpp:199
}; // sizeof 0x74

struct TTypeInfoPrim;
struct TString;
struct IWeapon;
struct TXMLPropertyFormatter;
struct TEventParams_Bump;
struct TEventOutput_Bump;
struct TWeaponComponentAmmoSource : public TWeaponComponentBase
{
	RTTI_DECLARE(TWeaponComponentAmmoSource, TWeaponComponentBase)
 // FUNCTION: SHH 0x10ee7f70 // FUNCTION: SHH 0x10ee7fa0 // FUNCTION: SHH 0x10ee8020 // FUNCTION: SHH 0x10ee8050
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10ee7f50
	static const char* XML_GetName() { return "AmmoSource"; }
protected:
	TArray<TString> m_dReloadWeaponNames; /* +0x010 */
	bool ShouldReloadWeapon(IWeapon* pWeapon); // shv_wpncomshvinfo.cpp:283
public:
	TWeaponComponentAmmoSource(); // shv_wpncomshvinfo.cpp:229
	virtual ~TWeaponComponentAmmoSource(); // override, shv_wpncomshvinfo.cpp:233
	virtual void XML_Serialize(TXMLPropertyFormatter& f); // override, shv_wpncomshvinfo.cpp:237
	virtual void Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output); // override, shv_wpncomshvinfo.cpp:243
}; // sizeof 0x30

#endif
