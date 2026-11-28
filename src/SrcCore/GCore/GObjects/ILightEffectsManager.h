#ifndef ILIGHTEFFECTSMANAGER_H
#define ILIGHTEFFECTSMANAGER_H

#include "../IInstancePtr.hpp"
#include "../../../Slayer/Standard/StdString.h"
#include "../../../Slayer/Standard/StdIDString.hpp"
#include "../../../Slayer/Standard/StdMathVector.h"

struct TScriptDef;
struct TLightEffectInstance;
struct TMatrix4;
struct TRGB;
struct TLightEffectTemplate;
struct ILightEffectsManager;
struct IObject;
struct TLightEffectInfo {
	TString m_templateName; /* +0x000 */
	TIDString m_attachmentName; /* +0x004 */
	TIDString m_boneName; /* +0x010 */
	IInstancePtr<ILightEffectsManager> m_pLightManager; /* +0x01C */
	unsigned int m_instanceID; /* +0x020 */
	IInstancePtr<IObject> m_pObject; /* +0x024 */
	TVector m_offset; /* +0x030 */
	TVector m_offsetRot; /* +0x040 */
	bool m_bUseOffset; /* +0x050 */
	TLightEffectInfo(); // ilighteffectsmanager.cpp:353
	void Prop_Serialize(TScriptDef* pDef); // ilighteffectsmanager.cpp:357
	bool Init(); // ilighteffectsmanager.cpp:429
	void Enable(const bool& enable); // ilighteffectsmanager.cpp:372
	void Ghost(); // ilighteffectsmanager.cpp:400
	void UnGhost(); // ilighteffectsmanager.cpp:414
	bool IsEnabled(); // ilighteffectsmanager.cpp:386
	bool ChangeTemplate(const TString& TemplateName); // ilighteffectsmanager.cpp:511
	bool ChangeTemplate(const TLightEffectInstance& inst); // ilighteffectsmanager.cpp:506
	void GetInstanceWorld(TMatrix4& mat); // ilighteffectsmanager.cpp:521
	void GetParentWorld(TMatrix4& mat); // ilighteffectsmanager.cpp:530
	void SetInstanceWorld(TMatrix4& mat); // ilighteffectsmanager.cpp:554
	void GetOffset(TMatrix4& mat); // ilighteffectsmanager.cpp:582
	void SetOffset(const TMatrix4& mat); // ilighteffectsmanager.cpp:595
	void EnableOffset(const bool& enable); // ilighteffectsmanager.cpp:487
	void GetTemplateColor(TRGB& color); // ilighteffectsmanager.cpp:673
	void SetColor(const TRGB& color); // ilighteffectsmanager.cpp:608
	void GetColor(TRGB& color); // ilighteffectsmanager.cpp:621
	void FadeIn(const float& fadeInTime); // ilighteffectsmanager.cpp:634
	void FadeOut(const float& fadeOutTime); // ilighteffectsmanager.cpp:647
	void Pulse(const float& cycleTime, const float& minAlpha, const float& maxAlpha); // ilighteffectsmanager.cpp:660
	void Event_Delete(); // ilighteffectsmanager.cpp:497
	TLightEffectInstance* GetManagerInstance(); // ilighteffectsmanager.cpp:688
	TLightEffectTemplate* GetManagerTemplate(); // ilighteffectsmanager.cpp:696
}; // sizeof 0x60

#endif
