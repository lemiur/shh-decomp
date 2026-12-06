#ifndef SHV_IWATERRIPPLETRIGGER_H
#define SHV_IWATERRIPPLETRIGGER_H

#include "StdIDString.hpp"
#include "StdString.h"
#include "StdDynArray.hpp"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
#include "../../SrcCore/GCore/GSound.h"
#include "../../SrcCore/GCore/GObjects/IPoint.h"
#include "../../SrcCore/GCore/GObjects/ITrigger.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"

struct TScriptDef;
struct TFXHandle;
struct ICharacter;
struct TInstRenderData;
struct TRndModel;
struct TRndRenderable;
struct TRndTexture;
struct TRndTextureProcedure_DynamicWater;
struct IMesh;
struct TGTickParams;
struct TEventParams_TakeDamage;
struct TEventParams_Touch;
struct TEventParams_UnTouch;

struct TWaterRippleParticleData {
	TWaterRippleParticleData(); // shv_iwaterrippletrigger.cpp:128
	~TWaterRippleParticleData(); // shv_iwaterrippletrigger.cpp:133
	void PreCache(); // shv_iwaterrippletrigger.cpp:151
	void Init(); // shv_iwaterrippletrigger.cpp:159
	void Prop_Serialize(TScriptDef* pScriptDef); // shv_iwaterrippletrigger.cpp:142
	TFXHandle* m_pFXEvent; /* +0x000 */
	TIDString m_particleEffectName; /* +0x004 */
	TString m_characterName; /* +0x010 */
}; // sizeof 0x14

struct TWaterRippleCharacterData {
	IInstancePtr<ICharacter> m_pCharacter; /* +0x000 */
	TVector m_lastLocation; /* +0x010 */
}; // sizeof 0x20

struct IWaterRipplePoint : public IPoint /* +0x0 */ {
	INSTANCE_DECLARE(IWaterRipplePoint, IPoint, true) // FUNCTION: SHH 0x10e40980 // FUNCTION: SHH 0x10e409b0 // FUNCTION: SHH 0x10e40a50 // FUNCTION: SHH 0x10e40a80 // FUNCTION: SHH 0x10e40aa0
	IWaterRipplePoint(); // shv_iwaterrippletrigger.cpp:36
	virtual void Prop_Serialize(); // override, shv_iwaterrippletrigger.cpp:43
	float GetWidth() const { return m_width; } // shv_iwaterrippletrigger.h:23
	float GetFrequency() const;
	float GetMagnitude() const;
	virtual void Trigger(); // override, shv_iwaterrippletrigger.cpp:63
	virtual void UnTrigger(); // override, shv_iwaterrippletrigger.cpp:68
	virtual void Tick(const TGTickParams& params); // override, shv_iwaterrippletrigger.cpp:75
	virtual void RenderSetup(const TGTickParams& params); // override, shv_iwaterrippletrigger.cpp:102
	float GetPower() const; // shv_iwaterrippletrigger.cpp:110
	bool IsDripping() const; // shv_iwaterrippletrigger.cpp:118
private:
	float m_width; /* +0x220 */
	float m_dropFrequency; /* +0x224 */
	float m_magnitude; /* +0x228 */
	float m_period; /* +0x22C */
	float m_interval; /* +0x230 */
	float m_rippleFrequency; /* +0x234 */
}; // sizeof 0x240

struct IWaterRippleTrigger : public ITrigger /* +0x0 */ {
	INSTANCE_DECLARE(IWaterRippleTrigger, ITrigger, true) // FUNCTION: SHH 0x10e40af0 // FUNCTION: SHH 0x10e40b20 // FUNCTION: SHH 0x10e40bc0 // FUNCTION: SHH 0x10e40bf0 // FUNCTION: SHH 0x10e40c10
	IWaterRippleTrigger(); // shv_iwaterrippletrigger.cpp:181
	virtual ~IWaterRippleTrigger(); // override, shv_iwaterrippletrigger.cpp:186
	virtual void PreCache(); // override, shv_iwaterrippletrigger.cpp:191
	virtual bool Init(); // override, shv_iwaterrippletrigger.cpp:212
	virtual void Object_Remove(); // override, shv_iwaterrippletrigger.cpp:262
	virtual void Trigger(); // override, shv_iwaterrippletrigger.cpp:282
	virtual void UnTrigger(); // override, shv_iwaterrippletrigger.cpp:376
	virtual void Tick(const TGTickParams& params); // override, shv_iwaterrippletrigger.cpp:520
	virtual void Event_TakeDamage(TEventParams_TakeDamage& params); // override, shv_iwaterrippletrigger.cpp:399
	virtual void Event_Touch(const TEventParams_Touch& params); // override, shv_iwaterrippletrigger.cpp:437
	virtual void Event_UnTouch(const TEventParams_UnTouch& params); // override, shv_iwaterrippletrigger.cpp:456
	virtual void Prop_Serialize(); // override, shv_iwaterrippletrigger.cpp:795
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList); // vtbl slot 153, shv_iwaterrippletrigger.cpp:848
	virtual const char* SlayEd_QueryDrawSpriteID(); // vtbl slot 154, shv_iwaterrippletrigger.cpp:857
	static void StreamingCallbackActivate(TResource_Base* pMasterResource, void* pThisInstance, void* pData); // shv_iwaterrippletrigger.cpp:766
	static void StreamingCallbackDeactivate(TResource_Base* pMasterResource, void* pThisInstance, void* pData); // shv_iwaterrippletrigger.cpp:780
protected:
	float CalculatePower(float velocity, float width); // shv_iwaterrippletrigger.cpp:473
	int FindCharacter(IInstancePtr<ICharacter>) const; // shv_iwaterrippletrigger.cpp:424
	void UpdateActiveCharacterList(); // shv_iwaterrippletrigger.cpp:489
	TFXHandle* GetCharacterFXHandle(IInstancePtr<ICharacter>) const; // shv_iwaterrippletrigger.cpp:478
	TRndRenderable* GetRenderable(); // shv_iwaterrippletrigger.cpp:685
	TResource<TRndModel> GetModel(); // shv_iwaterrippletrigger.cpp:653
	TRndTextureProcedure_DynamicWater* GetDynamicWaterProcedure(); // shv_iwaterrippletrigger.cpp:611
	void AddSplat(const TVector& position, const TVector& direction, float width, float magnitude); // shv_iwaterrippletrigger.cpp:621
	void ShutdownSimulation(); // shv_iwaterrippletrigger.cpp:385
private:
	IInstancePtr<IMesh> m_pWaterMesh; /* +0x2C0 */
	TString m_SceneMeshName; /* +0x2C4 */
	int m_SceneMeshID; /* +0x2C8 */
	GSound m_sound; /* +0x2CC */
	TVector m_dimensions; /* +0x300 */
	TIDString m_projectileParticleEffectName; /* +0x310 */
	TIDString m_characterParticleEffectName; /* +0x31C */
	TFXHandle* m_pProjectileFXEvent; /* +0x328 */
	TFXHandle* m_pCharacterFXEvent; /* +0x32C */
	TArray<TWaterRippleParticleData> m_dParticleEffectList; /* +0x330 */
	TArray<TWaterRippleCharacterData> m_dActiveCharacterList; /* +0x350 */
	TResource<TRndTexture> m_pSplatTexture; /* +0x370 */
	float m_widthModifier; /* +0x374 */
	float m_frequenceyModifier; /* +0x378 */
	float m_magnitudeModifier; /* +0x37C */
	TIDString m_ReflectionPlaneName; /* +0x380 */
	TRndRenderable* m_pProcedureListRenderable; /* +0x38C */
	bool m_SimulationIsAllocated; /* +0x390 */
	bool m_bActiveWhenStreamedOut; /* +0x391 */
	bool m_bRegisteredStreamingMesh; /* +0x392 */
}; // sizeof 0x3A0

#endif
