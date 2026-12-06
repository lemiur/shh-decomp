#ifndef SHV_SHELL_OPTIONS_H
#define SHV_SHELL_OPTIONS_H

#include "SHV_UIScript.h"

extern int g_ReloadVidRes;
extern int g_ReloadVidResH;
extern int g_ReloadRefresh;
extern int g_ReloadLowQualityRendering;

namespace _UI
{
struct TUITextScreenItem;
struct TUITextureScreenItem;
struct TUICursorHoverController;

enum EOptionsScreenCommandType
{
	OptionsCommand_CombatMode,
	OptionsCommand_FireGun,
	OptionsCommand_Flashlight,
	OptionsCommand_WeaponWheel,
	OptionsCommand_HeavyAttack,
	OptionsCommand_Reload,
	OptionsCommand_LightAttack,
	OptionsCommand_Defense,
	OptionsCommand_Count
};

unsigned char ConvertOptionCommandToGameCommand(EOptionsScreenCommandType eType);

enum EOptionsScreenToggleType
{
	Toggle_InvertedAim,
	Toggle_Subtitles,
	Toggle_Vibration,
	Toggle_Count
};

enum EOptionsScreenSliderType
{
	Slider_Brightness,
	Slider_MusicVolume,
	Slider_VoiceVolume,
	Slider_EffectsVolume,
	Slider_RadioVolume,
	Slider_ForceBrightness,
	Slider_MouseSensitivity,
	Slider_Count
};

struct TUIOptionToggleScript : public TUISilentHillScript
{
	TUIOptionToggleScript(TUISilentHillScriptInterface* pMasterScript);
	virtual ~TUIOptionToggleScript();
	virtual TIDString GetScriptName() { return TIDStringLiteral("OptionToggleScript"); } // FUNCTION: SHH 0x10db4190
	RTTI_DECLARE(TUIOptionToggleScript, TUISilentHillScript) // FUNCTION: SHH 0x10db41d0 // FUNCTION: SHH 0x10db4200 // FUNCTION: SHH 0x10db4280 // FUNCTION: SHH 0x10db42b0
	virtual void Init();
	virtual bool Call(TIDString);
protected:
	void UpdateToggleList();
	void UpdateToggle(EOptionsScreenToggleType eType, bool bOn);
	void SwitchToggle(EOptionsScreenToggleType eType);
private:
	TUITextScreenItem* m_dOptionToggleList[Toggle_Count];
};

struct TUIOptionSliderScript : public TUISilentHillScript
{
	TUIOptionSliderScript(TUISilentHillScriptInterface* pMasterScript);
	virtual ~TUIOptionSliderScript();
	virtual TIDString GetScriptName() { return TIDStringLiteral("OptionSliderScript"); } // FUNCTION: SHH 0x10db44c0
	RTTI_DECLARE(TUIOptionSliderScript, TUISilentHillScript) // FUNCTION: SHH 0x10db4500 // FUNCTION: SHH 0x10db4530 // FUNCTION: SHH 0x10db45b0 // FUNCTION: SHH 0x10db45e0
	virtual void Init();
	virtual bool Call(TIDString);
	virtual void Tick(float elapsed);
protected:
	void UpdateSliderList();
	void UpdateSlider(EOptionsScreenSliderType eType, float percent);
	void IncrementSlider(EOptionsScreenSliderType eType, float& currentValue, float minValue, float maxValue);
	void DecrementSlider(EOptionsScreenSliderType eType, float& currentValue, float minValue, float maxValue);
	void SetSlider(EOptionsScreenSliderType eType, float& currentValue, float minValue, float maxValue, float percent);
private:
	TUITextureScreenItem* m_dOptionSliderList[Slider_Count];
	TUICursorHoverController* m_dSliderLeftArrowList[Slider_Count];
	TUICursorHoverController* m_dSliderRightArrowList[Slider_Count];
	int m_draggedSlider; /* +0x5C */
};

struct TUIVideoScript : public TUISilentHillScript
{
	// PC display modes group all refresh rates for each resolution.
	struct TScreenMode
	{
		unsigned int m_width;
		unsigned int m_height;
		TArray<unsigned int> m_refreshRates;
	};

	TUIVideoScript(TUISilentHillScriptInterface* pMasterScript);
	virtual ~TUIVideoScript();
	virtual TIDString GetScriptName() { return TIDStringLiteral("VideoScript"); } // FUNCTION: SHH 0x10db4640
	RTTI_DECLARE(TUIVideoScript, TUISilentHillScript) // FUNCTION: SHH 0x10db4680 // FUNCTION: SHH 0x10db46b0 // FUNCTION: SHH 0x10db4730 // FUNCTION: SHH 0x10db4760
	virtual void Init();
	virtual bool Call(TIDString);
	virtual void Tick(float elapsed);
protected:
	void ParseScriptMessage(TIDString);
	void ResetToCurrentValues();
	void SetToPreviousRefresh(unsigned int refreshRate);
	void UpdateText();
private:
	TArray<TScreenMode> m_screenModes;
	unsigned int m_resolutionIndex;
	unsigned int m_refreshIndex;
	unsigned int m_quality;
	bool m_bSettingsChanged;
};

struct TUICursorScript : public TUISilentHillScript
{
	TUICursorScript(TUISilentHillScriptInterface* pMasterScript);
	virtual ~TUICursorScript();
	virtual TIDString GetScriptName() { return TIDStringLiteral("CursorScript"); } // FUNCTION: SHH 0x10db47e0
	RTTI_DECLARE(TUICursorScript, TUISilentHillScript) // FUNCTION: SHH 0x10db4820 // FUNCTION: SHH 0x10db4850 // FUNCTION: SHH 0x10db48d0 // FUNCTION: SHH 0x10db4900
	virtual void Init();
	virtual bool Call(TIDString);
	virtual void Tick(float elapsed);
protected:
	void ParseScriptMessage(TIDString);
};

struct TUIControlsScript : public TUISilentHillScript
{
	TUIControlsScript(TUISilentHillScriptInterface* pMasterScript);
	virtual ~TUIControlsScript();
	virtual TIDString GetScriptName() { return TIDStringLiteral("ControlsScript"); } // FUNCTION: SHH 0x10db4960
	RTTI_DECLARE(TUIControlsScript, TUISilentHillScript) // FUNCTION: SHH 0x10db49a0 // FUNCTION: SHH 0x10db49d0 // FUNCTION: SHH 0x10db4a50 // FUNCTION: SHH 0x10db4a80
	virtual void Init();
	virtual bool Call(TIDString);
	virtual void Tick(float elapsed);
protected:
	void ParseScriptMessage(TIDString);
	void UpdateText();
	void StartPolling(unsigned char command);
	void StopPolling();
	void RemapCommandWithBinding(unsigned char, unsigned char, unsigned char, unsigned char, unsigned char);
private:
	bool m_bPolling;
	unsigned char m_polledCommand;
	float m_pollDelay;
	unsigned char m_controllerType;
};

struct TUIStartScript : public TUISilentHillScript
{
	TUIStartScript(TUISilentHillScriptInterface* pMasterScript);
	virtual ~TUIStartScript();
	virtual TIDString GetScriptName() { return TIDStringLiteral("StartScript"); } // FUNCTION: SHH 0x10db4ae0
	RTTI_DECLARE(TUIStartScript, TUISilentHillScript) // FUNCTION: SHH 0x10db4b20 // FUNCTION: SHH 0x10db4b50 // FUNCTION: SHH 0x10db4bd0 // FUNCTION: SHH 0x10db4c00
	virtual bool Call(TIDString);
	virtual void Tick(float elapsed);
protected:
	void ParseScriptMessage(TIDString);
};
}

#endif
