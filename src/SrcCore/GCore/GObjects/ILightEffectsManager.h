#ifndef ILIGHTEFFECTSMANAGER_H
#define ILIGHTEFFECTSMANAGER_H

#include "../IInstancePtr.hpp"
#include "../../../Slayer/Standard/StdString.h"
#include "../../../Slayer/Standard/StdIDString.hpp"
#include "../../../Slayer/Standard/StdMathVector.h"
#include "StdString.h"
#include "StdIDString.hpp"
#include "StdMathMatrix.h"
#include "StdColor.h"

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

struct TGMAttachment;
struct TRndProjectorLight;
struct TGMMesh;
struct TLensFlare;
struct TLightEffectInstance {
	// vfptr /* +0x000 */, 1-slot vtable
	unsigned int m_instanceID; /* +0x010 */
	IInstancePtr<ILightEffectsManager> m_pLightManager; /* +0x014 */
	IInstancePtr<IObject> m_pObject; /* +0x018 */
	TString m_templateName; /* +0x01C */
	TLightEffectTemplate* m_pTemplate; /* +0x020 */
	TIDString m_attachmentName; /* +0x024 */
	TGMAttachment* m_pAttachment; /* +0x030 */
	TIDString m_boneName; /* +0x034 */
	short m_boneIndex; /* +0x040 */
	bool m_bUseOffset; /* +0x042 */
	TMatrix4 m_matOffset; /* +0x050 */ // check alignment
	bool m_bEnabled; /* +0x090 */
	bool m_bGhosted; /* +0x091 */
	unsigned int m_state; /* +0x094 */
	TRndProjectorLight* m_pProjectorLight; /* +0x098 */
	TRGB m_color; /* +0x09C */
	TRGB m_currentColor; /* +0x0A8 */
	float m_timer; /* +0x0B4 */
	float m_time; /* +0x0B8 */
	float m_minAlpha; /* +0x0BC */
	float m_maxAlpha; /* +0x0C0 */
	float m_cycleTimer; /* +0x0C4 */
	float m_halfCycleTime; /* +0x0C8 */
	TGMMesh* m_pMesh; /* +0x0CC */
	TLensFlare* m_pLensFlare; /* +0x0D0 */
	TLightEffectInstance(); // ilighteffectsmanager.cpp:73
	virtual ~TLightEffectInstance(); // vtbl slot 0, ilighteffectsmanager.cpp:77
	void Prop_Serialize(TScriptDef* pDef); // ilighteffectsmanager.cpp:92
	bool Init(); // ilighteffectsmanager.cpp:123
	void Enable(const bool& enable); // ilighteffectsmanager.cpp:102
	void Ghost(); // ilighteffectsmanager.cpp:111
	void UnGhost(); // ilighteffectsmanager.cpp:118
	void FadeIn(const float& fadeInTime); // ilighteffectsmanager.cpp:293
	void FadeOut(const float& fadeOutTime); // ilighteffectsmanager.cpp:308
	void Pulse(const float& cycleTime, const float& minAlpha, const float& maxAlpha); // ilighteffectsmanager.cpp:330
	bool ChangeTemplate(const TLightEffectInstance& inst); // ilighteffectsmanager.cpp:179
	bool ChangeTemplate(const TString& TemplateName); // ilighteffectsmanager.cpp:184
	void GetOffset(TMatrix4& mat); // ilighteffectsmanager.cpp:271
	void SetOffset(const TMatrix4& mat); // ilighteffectsmanager.cpp:276
	void EnableOffset(const bool& enable); // ilighteffectsmanager.cpp:266
	void GetTemplateColor(TRGB&);
	void SetColor(const TRGB& color); // ilighteffectsmanager.cpp:287
	void GetColor(TRGB& color); // ilighteffectsmanager.cpp:282
	void Event_Delete(); // ilighteffectsmanager.cpp:169
}; // sizeof 0xE0
// Blends from start to end: t = 0 gives start and t = 1 gives end. t is not clamped.
inline void InterpColor(TRGB& out, const TRGB& start, const TRGB& end, const float& t) // FUNCTION: SHH 0x107c18b0
{
	const float r = start.r + (end.r - start.r) * t;
	const float g = start.g + (end.g - start.g) * t;
	const float b = start.b + (end.b - start.b) * t;
	out.r = r;
	out.g = g;
	out.b = b;
}

#endif
