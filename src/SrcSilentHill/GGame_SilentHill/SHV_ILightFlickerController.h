#ifndef SHV_ILIGHTFLICKERCONTROLLER_H
#define SHV_ILIGHTFLICKERCONTROLLER_H

#include "../../SrcCore/GCore/GObjects/ILightControl.h"

struct TInstRenderData;

struct ILightFlickerController : public IEntity
{



















	INSTANCE_DECLARE(ILightFlickerController, IEntity, true) // FUNCTION: SHH 0x10e2adf0 // FUNCTION: SHH 0x10e2ae20 // FUNCTION: SHH 0x10e2aeb0 // FUNCTION: SHH 0x10e2aee0 // FUNCTION: SHH 0x10e2af00
	enum EFlickerPhaseType
	{
		PHASETYPE_Strobe = 0,
		PHASETYPE_On = 1,
		PHASETYPE_Off = 2,
		PHASETYPE_RampUp = 3,
		PHASETYPE_RampDown = 4
	};
	enum EStrobeSubphase
	{
		None = 0,
		Off = 1,
		On = 2
	};
	struct TFlickerPhase
	{
		TFlickerPhase(); // shv_ilightflickercontroller.cpp:181
		ILightFlickerController::EFlickerPhaseType eType;
		float fStrobe_LightOnMin;
		float fStrobe_LightOnMax;
		float fStrobe_LightOffMin;
		float fStrobe_LightOffMax;
		float fDuration;
		void Prop_Serialize(TScriptDef* pScriptDef); // shv_ilightflickercontroller.cpp:155
	};
	struct TFlickeringLight
	{
		TFlickeringLight(); // shv_ilightflickercontroller.cpp:192
		struct TControlledLightSimple : public ILightControl::TControlledLight
		{
			void Prop_Serialize(TScriptDef* pScriptDef); // shv_ilightflickercontroller.cpp:424
		};
		void InitInLevel(ILightFlickerController* pOwner); // shv_ilightflickercontroller.cpp:197
		void Trigger(); // shv_ilightflickercontroller.cpp:231
		void UnTrigger(); // shv_ilightflickercontroller.cpp:251
		void Tick(float fElapsed); // shv_ilightflickercontroller.cpp:323
		void Prop_Serialize(TScriptDef* pScriptDef); // shv_ilightflickercontroller.cpp:410
		void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& renderList, ILightFlickerController* pOwner); // shv_ilightflickercontroller.cpp:117
	protected:
		void StartPhase(unsigned int iPhase); // shv_ilightflickercontroller.cpp:265
		void SetLightIntensity(float fZeroToOne); // shv_ilightflickercontroller.cpp:395
		bool m_bTriggerOnStartup;
		TArray<ILightFlickerController::TFlickerPhase> m_dPhases;
		int m_iCurrentPhase;
		ILightFlickerController::TFlickeringLight::TControlledLightSimple m_light;
		float m_fTimeInPhase;
		TRGB m_initialColor;
		float m_fCurrentIntensity;
		unsigned int m_flags;
		float m_fStrobeInSubphaseTime;
		float m_fStrobeSubphaseDuration;
		ILightFlickerController::EStrobeSubphase m_eStrobeSubphase;
		ILightFlickerController* m_pOwner;
	};
	enum EFlags
	{
		FLAG_TriggerOnStartup = 1,
		FLAG_Loop = 2
	};
	ILightFlickerController(); // shv_ilightflickercontroller.cpp:25
	virtual ~ILightFlickerController(); // shv_ilightflickercontroller.cpp:30
	virtual bool Init(); // shv_ilightflickercontroller.cpp:35
	virtual void InitInLevel(); // shv_ilightflickercontroller.cpp:48
	virtual void Tick(const TGTickParams& params); // shv_ilightflickercontroller.cpp:90
	virtual void Trigger(); // shv_ilightflickercontroller.cpp:64
	virtual void UnTrigger(); // shv_ilightflickercontroller.cpp:77
	virtual void Prop_Serialize(); // shv_ilightflickercontroller.cpp:98
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& renderList); // shv_ilightflickercontroller.cpp:107
protected:
	TArray<ILightFlickerController::TFlickeringLight> m_dFlickeringLights;
};

#endif
