// include: c:\slayer\pc\slayer\stdos
#include "SHV_SHELL_Options.h"
#include "SHV_ControllerRemap.h"
#include "SHV_SHELL_GameScript.h"
#include "../../SrcCore/GCore/IUIManager.h"
#include "../../Slayer/Engine/eGraphics/platform_specific/dx9/RndDriver_DX9.hpp"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../SrcCore/GCore/UIScreenItems.h"
#include "../../SrcCore/GCore/UIControllers.h"
#include "StdMathInclude.h"
#include "IRumbleRecorder.h"
#include "CommandManager.h"
#include "SHV_TSilentHillLoadSaveInterface.h"
#include "StdAssert.h"
#include "../../Slayer/Engine/eShellManager/gamemanager.h"
#include "../../SrcCore/GCore/MouseCursor.h"
#include "../../SrcCore/GCore/gameexec.h"
#include "SHV_Main.h"
#include "SHV_IRadio.h"
namespace _UI
{
static const char* s_sliderHoverNames[Slider_Count] =
{
	"BrightnessSliderHover",
	"MusicSliderHover",
	"VoiceSliderHover",
	"EffectsSliderHover",
	"RadioSliderHover",
	"BrightnessSliderHover",
	"SensitivitySliderHover"
};

static const char* s_sliderBarHoverNames[Slider_Count] =
{
	"BrightnessSliderBarHover",
	"MusicSliderBarHover",
	"VoiceSliderBarHover",
	"EffectsSliderBarHover",
	"RadioSliderBarHover",
	"BrightnessSliderBarHover",
	"SensitivitySliderBarHover"
};
// PC command values used by the options screen.
enum
{
	COMMAND_HeavyAttack = 4,
	COMMAND_LightAttack = 5,
	COMMAND_Defense = 6,
	COMMAND_Reload = 9,
	COMMAND_Invalid = 93
};











unsigned char ConvertOptionCommandToGameCommand(EOptionsScreenCommandType eType) // FUNCTION: SHH 0x10dab770
{
	switch (eType)
	{
	case OptionsCommand_HeavyAttack: return COMMAND_HeavyAttack;
	case OptionsCommand_Reload: return COMMAND_Reload;
	case OptionsCommand_LightAttack: return COMMAND_LightAttack;
	case OptionsCommand_Defense: return COMMAND_Defense;
	default:
		return COMMAND_Invalid;
	}
}

}
_UI::TUIOptionToggleScript::TUIOptionToggleScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10dab7c0
	: TUISilentHillScript(pMasterScript)
{
}

_UI::TUIOptionToggleScript::~TUIOptionToggleScript() // FUNCTION: SHH 0x10dab7f0
{
}
void _UI::TUIOptionToggleScript::Init() // FUNCTION: SHH 0x10dab820
{
	m_dOptionToggleList[Toggle_InvertedAim] = rtti_cast<TUITextScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("GameOptionsScreen"))->GetScreenItem("AimToggle"));
	m_dOptionToggleList[Toggle_Subtitles] = rtti_cast<TUITextScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("GameOptionsScreen"))->GetScreenItem("SubtitlesToggle"));
	m_dOptionToggleList[Toggle_Vibration] = rtti_cast<TUITextScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("GameOptionsScreen"))->GetScreenItem("VibrationToggle"));
}

bool _UI::TUIOptionToggleScript::Call(TIDString message) // FUNCTION: SHH 0x10dab9c0
{
	if (message == TIDStringLiteral("UpdateToggleList"))
	{
		UpdateToggleList();
	}
	else if (message == TIDStringLiteral("ToggleAim"))
	{
		SwitchToggle(Toggle_InvertedAim);
	}
	else if (message == TIDStringLiteral("ToggleVibration"))
	{
		SwitchToggle(Toggle_Vibration);
	}
	else if (message == TIDStringLiteral("ToggleSubtitles"))
	{
		SwitchToggle(Toggle_Subtitles);
	}
	else if (message == TIDStringLiteral("ToggleStorageDevice"))
	{
		int userId = Sessions::TSilentHillLoadSaveInterface::Instance()->GetCurrentUserId();
		if (Sessions::TSilentHillLoadSaveInterface::Instance()->IsUserSignedIn(userId))
		{
			Sessions::TSilentHillLoadSaveInterface::Instance()->ForceSelectDevice(Sessions::TSilentHillLoadSaveInterface::Instance()->GetCurrentUserId(), 0x33bc00);
		}
		else
		{
			TPopupMessageData popupData;
			popupData.textTag = TIDStringLiteral("IDS_SHELL_NO_USER_STORAGE_DEVICE");
			popupData.activeTime = 3.0f;
			popupData.eType = PopupType_Confirmation;
			GetSilentHillScriptInterface()->PopupMessage_Queue(popupData, false);
		}
	}
	return true;
}

void _UI::TUIOptionToggleScript::UpdateToggleList() // FUNCTION: SHH 0x10dabf50
{
	UpdateToggle(Toggle_InvertedAim, IStandard->base.pIF->pDynamicParams->cameraInvertFirstVert);
	UpdateToggle(Toggle_Subtitles, IStandard->base.pIF->pDynamicParams->subTitles);
	UpdateToggle(Toggle_Vibration, IStandard->base.pIF->pDynamicParams->rumble);
}

void _UI::TUIOptionToggleScript::UpdateToggle(_UI::EOptionsScreenToggleType eType, bool bOn) // FUNCTION: SHH 0x10dabfc0
{
	if (!m_dOptionToggleList[eType])
	{
		Log(TString("UIError: Missing Toggle Type"));
		return;
	}
	if (bOn)
		m_dOptionToggleList[eType]->SetText(TIDStringLiteral("IDS_SHELL_ON"));
	else
		m_dOptionToggleList[eType]->SetText(TIDStringLiteral("IDS_SHELL_OFF"));
}

void _UI::TUIOptionToggleScript::SwitchToggle(_UI::EOptionsScreenToggleType eType) // FUNCTION: SHH 0x10dac150
{
	bool bValue;
	switch (eType)
	{
	case Toggle_InvertedAim:
		bValue = !IStandard->base.pIF->pDynamicParams->cameraInvertFirstVert;
		IStandard->base.pIF->pDynamicParams->cameraInvertFirstVert = bValue;
		break;
	case Toggle_Subtitles:
		bValue = !IStandard->base.pIF->pDynamicParams->subTitles;
		IStandard->base.pIF->pDynamicParams->subTitles = bValue;
		break;
	case Toggle_Vibration:
		bValue = !IStandard->base.pIF->pDynamicParams->rumble;
		IStandard->base.pIF->pDynamicParams->rumble = bValue;
		if (bValue)
			static_cast<IRumbleRecorder*>(IRumbleRecorder::GetSingleton())->PlayRumble(GetScriptInterface()->GetPlayerInputStream(), "TurnOnRumble", 0.25f, 0.0f, 0.0f, false, 0, 0.0f);
		else
			static_cast<TCommandManager*>(TCommandManager::GetSingleton())->StopAllRumble();
		break;
	}
	UpdateToggle(eType, bValue);
}



































_UI::TUIOptionSliderScript::~TUIOptionSliderScript() // FUNCTION: SHH 0x10dac300
{
}


void _UI::TUIOptionSliderScript::Init() // FUNCTION: SHH 0x10dac330
{
}

bool _UI::TUIOptionSliderScript::Call(TIDString message) // FUNCTION: SHH 0x10dac340
{
	if (message == TIDStringLiteral("UpdateSliderList"))
	{
		UpdateSliderList();
	}
	else if (message == TIDStringLiteral("IncrementBrightness"))
	{
		IncrementSlider(Slider_Brightness, IStandard->base.pIF->pDynamicParams->gamma, -1.0f, 0.0f);
		TRndDeviceManager::SetGammaAdjustment(IStandard->base.pIF->pDynamicParams->gamma);
	}
	else if (message == TIDStringLiteral("IncrementForceBrightness"))
	{
		IncrementSlider(Slider_ForceBrightness, IStandard->base.pIF->pDynamicParams->gamma, -1.0f, 0.0f);
		TRndDeviceManager::SetGammaAdjustment(IStandard->base.pIF->pDynamicParams->gamma);
	}
	else if (message == TIDStringLiteral("IncrementMusic"))
	{
		IncrementSlider(Slider_MusicVolume, IStandard->base.pIF->pDynamicParams->soundVolumeMusic, 0.0f, 1.0f);
	}
	else if (message == TIDStringLiteral("IncrementVoice"))
	{
		IncrementSlider(Slider_VoiceVolume, IStandard->base.pIF->pDynamicParams->soundVolumeVoice, 0.0f, 1.0f);
	}
	else if (message == TIDStringLiteral("IncrementRadio"))
	{
		IncrementSlider(Slider_RadioVolume, ISilentHillRadio::s_globalRadioVolume, 0.0f, 1.0f);
	}
	else if (message == TIDStringLiteral("IncrementEffects"))
	{
		IncrementSlider(Slider_EffectsVolume, IStandard->base.pIF->pDynamicParams->soundVolumeFX, 0.0f, 1.0f);
	}
	else if (message == TIDStringLiteral("IncrementSensitivity"))
	{
		IncrementSlider(Slider_MouseSensitivity, IStandard->base.pIF->pDynamicParams->rMouseSpeed, 0.25f, 4.0f);
	}
	else if (message == TIDStringLiteral("DecrementBrightness"))
	{
		DecrementSlider(Slider_Brightness, IStandard->base.pIF->pDynamicParams->gamma, -1.0f, 0.0f);
		TRndDeviceManager::SetGammaAdjustment(IStandard->base.pIF->pDynamicParams->gamma);
	}
	else if (message == TIDStringLiteral("DecrementForceBrightness"))
	{
		DecrementSlider(Slider_ForceBrightness, IStandard->base.pIF->pDynamicParams->gamma, -1.0f, 0.0f);
		TRndDeviceManager::SetGammaAdjustment(IStandard->base.pIF->pDynamicParams->gamma);
	}
	else if (message == TIDStringLiteral("DecrementMusic"))
	{
		DecrementSlider(Slider_MusicVolume, IStandard->base.pIF->pDynamicParams->soundVolumeMusic, 0.0f, 1.0f);
	}
	else if (message == TIDStringLiteral("DecrementVoice"))
	{
		DecrementSlider(Slider_VoiceVolume, IStandard->base.pIF->pDynamicParams->soundVolumeVoice, 0.0f, 1.0f);
	}
	else if (message == TIDStringLiteral("DecrementRadio"))
	{
		DecrementSlider(Slider_RadioVolume, ISilentHillRadio::s_globalRadioVolume, 0.0f, 1.0f);
	}
	else if (message == TIDStringLiteral("DecrementEffects"))
	{
		DecrementSlider(Slider_EffectsVolume, IStandard->base.pIF->pDynamicParams->soundVolumeFX, 0.0f, 1.0f);
	}
	else if (message == TIDStringLiteral("DecrementSensitivity"))
	{
		DecrementSlider(Slider_MouseSensitivity, IStandard->base.pIF->pDynamicParams->rMouseSpeed, 0.25f, 4.0f);
	}

	return true;
}

_UI::TUIOptionSliderScript::TUIOptionSliderScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10dac290
	: TUISilentHillScript(pMasterScript)
{
	for (int i = 0; i < Slider_Count; ++i)
	{
		m_dOptionSliderList[i] = 0;
		m_dSliderLeftArrowList[i] = 0;
		m_dSliderRightArrowList[i] = 0;
	}
}

_UI::TUIVideoScript::TUIVideoScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10dae8e0
	: TUISilentHillScript(pMasterScript), m_bSettingsChanged(false)
{
}

_UI::TUIVideoScript::~TUIVideoScript() // FUNCTION: SHH 0x10dae950
{
}

void _UI::TUIVideoScript::Init() // FUNCTION: SHH 0x10dae9c0
{
	if (gpD3D)
	{
		const unsigned int nAdapterModes = gpD3D->GetAdapterModeCount(D3DADAPTER_DEFAULT, D3DFMT_X8R8G8B8);
		unsigned int i, j;
		for (i = 0; i < nAdapterModes; ++i)
		{
			D3DDISPLAYMODE mode;
			gpD3D->EnumAdapterModes(D3DADAPTER_DEFAULT, D3DFMT_X8R8G8B8, i, &mode);
			if (mode.Width < 640)
				continue;

			const unsigned int nModes = m_screenModes.Length();
			for (j = 0; j < nModes; ++j)
			{
				TScreenMode& screenMode = m_screenModes[j];
				if (mode.Width == screenMode.m_width && mode.Height == screenMode.m_height)
				{
					screenMode.m_refreshRates.Add(mode.RefreshRate);
					break;
				}
			}
			if (j == nModes)
			{
				TScreenMode screenMode;
				screenMode.m_width = mode.Width;
				screenMode.m_height = mode.Height;
				screenMode.m_refreshRates.Add(mode.RefreshRate);
				m_screenModes.Add(screenMode);
			}
		}
	}
	ResetToCurrentValues();
}

bool _UI::TUIVideoScript::Call(TIDString message) // FUNCTION: SHH 0x10daeb20
{
	ParseScriptMessage(message);
	return true;
}

void _UI::TUIVideoScript::Tick(float elapsed) // FUNCTION: SHH 0x10daeb90
{
}

void _UI::TUIVideoScript::ParseScriptMessage(TIDString scriptMessage) // FUNCTION: SHH 0x10daeba0 (3063/3063, 1 extra 4-byte temp slot at ebp-0xd8 in DecrementResolution)
{
	if (scriptMessage == TIDStringLiteral("EnterMenu"))
	{
		ResetToCurrentValues();
		UpdateText();
	}
	else if (scriptMessage == TIDStringLiteral("IncrementResolution"))
	{
		m_bSettingsChanged = true;
		unsigned int prevRefresh = m_screenModes[m_resolutionIndex].m_refreshRates[m_refreshIndex];
		m_resolutionIndex++;
		if (m_resolutionIndex >= (unsigned int)m_screenModes.Length())
			m_resolutionIndex = 0;
		SetToPreviousRefresh(prevRefresh);
		UpdateText();
	}
	else if (scriptMessage == TIDStringLiteral("DecrementResolution"))
	{
		m_bSettingsChanged = true;
		unsigned int prevRefresh = m_screenModes[m_resolutionIndex].m_refreshRates[m_refreshIndex];
		if (m_resolutionIndex > 0)
			m_resolutionIndex--;
		else
			m_resolutionIndex = m_screenModes.Length() - 1;
		SetToPreviousRefresh(prevRefresh);
		UpdateText();
	}
	else if (scriptMessage == TIDStringLiteral("IncrementRefresh"))
	{
		m_bSettingsChanged = true;
		m_refreshIndex++;
		if (m_refreshIndex >= (unsigned int)m_screenModes[m_resolutionIndex].m_refreshRates.Length())
			m_refreshIndex = 0;
		UpdateText();
	}
	else if (scriptMessage == TIDStringLiteral("DecrementRefresh"))
	{
		m_bSettingsChanged = true;
		if (m_refreshIndex > 0)
			m_refreshIndex--;
		else
			m_refreshIndex = m_screenModes[m_resolutionIndex].m_refreshRates.Length() - 1;
		UpdateText();
	}
	else if (scriptMessage == TIDStringLiteral("IncrementQuality"))
	{
		m_bSettingsChanged = true;
		m_quality++;
		if (m_quality >= 2)
			m_quality = 0;
		UpdateText();
	}
	else if (scriptMessage == TIDStringLiteral("DecrementQuality"))
	{
		m_bSettingsChanged = true;
		if (m_quality > 0)
			m_quality--;
		else
			m_quality = 1;
		UpdateText();
	}
	else if (scriptMessage == TIDStringLiteral("AcceptSettings"))
	{
		if (IStandard->base.pIF->pDynamicParams->ScreenResWidth != (int)m_screenModes[m_resolutionIndex].m_width ||
			IStandard->base.pIF->pDynamicParams->ScreenResHeight != (int)m_screenModes[m_resolutionIndex].m_height ||
			IStandard->base.pIF->pDynamicParams->ScreenRefresh != (int)m_screenModes[m_resolutionIndex].m_refreshRates[m_refreshIndex] ||
			IStandard->base.pIF->pDynamicParams->LowQualityShaders != (m_quality == 0))
		{
			g_ReloadVidRes = m_screenModes[m_resolutionIndex].m_width;
			g_ReloadVidResH = m_screenModes[m_resolutionIndex].m_height;
			g_ReloadRefresh = m_screenModes[m_resolutionIndex].m_refreshRates[m_refreshIndex];
			g_ReloadLowQualityRendering = (m_quality == 0);
			if (m_bSettingsChanged)
			{
				IStandard->base.pRelaunch(TString());
			}
			TGameManager::m_flags |= 1;
		}
	}
}



void _UI::TUIOptionSliderScript::Tick(float elapsed) // FUNCTION: SHH 0x10dad260
{
	if (!IStandard->base.pIF->pDynamicParams->inputstream || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
	{
		const TCommandState& state = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetCommandState(
			(unsigned char)IStandard->base.pIF->pDynamicParams->inputstream, 0x4f, false, 0);

		if (!state.m_Info.m_on)
			m_draggedSlider = -1;

		if (state.m_Info.m_on && state.m_Info.m_FirstOn)
		{
			for (int i = 0; i < Slider_Count; ++i)
			{
				if (m_dSliderRightArrowList[i] &&
					GetScriptInterface()->GetManager()->GetScreenList()->GetCurrentScreen()->GetName() == m_dSliderRightArrowList[i]->GetScreen()->GetName() &&
					m_dSliderRightArrowList[i]->IsHovering())
				{
					m_draggedSlider = i;
					break;
				}
			}

			if (m_draggedSlider == -1)
			{
				for (int i = 0; i < Slider_Count; ++i)
				{
					if (m_dSliderLeftArrowList[i] &&
						GetScriptInterface()->GetManager()->GetScreenList()->GetCurrentScreen()->GetName() == m_dSliderLeftArrowList[i]->GetScreen()->GetName() &&
						m_dSliderLeftArrowList[i]->IsHovering())
					{
						m_draggedSlider = i;
						break;
					}
				}
			}
		}

		if (m_draggedSlider != -1 && state.m_Info.m_on)
		{
			float cursorX, cursorY;
			static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->GetCursorPos(cursorX, cursorY);
			cursorX = (float)(cursorX * 1280.0);
			cursorY = (float)(cursorY * 720.0);
			float value = (float)((cursorX - 221.0) / 294.0);
			switch (m_draggedSlider)
			{
			case Slider_Brightness:
			case Slider_ForceBrightness:
				SetSlider((EOptionsScreenSliderType)m_draggedSlider, IStandard->base.pIF->pDynamicParams->gamma, value, -1.0f, 0.0f);
				TRndDeviceManager::SetGammaAdjustment(IStandard->base.pIF->pDynamicParams->gamma);
				break;
			case Slider_MusicVolume:
				SetSlider((EOptionsScreenSliderType)m_draggedSlider, IStandard->base.pIF->pDynamicParams->soundVolumeMusic, value, 0.0f, 1.0f);
				break;
			case Slider_VoiceVolume:
				SetSlider((EOptionsScreenSliderType)m_draggedSlider, IStandard->base.pIF->pDynamicParams->soundVolumeVoice, value, 0.0f, 1.0f);
				break;
			case Slider_EffectsVolume:
				SetSlider((EOptionsScreenSliderType)m_draggedSlider, IStandard->base.pIF->pDynamicParams->soundVolumeFX, value, 0.0f, 1.0f);
				break;
			case Slider_RadioVolume:
				SetSlider((EOptionsScreenSliderType)m_draggedSlider, ISilentHillRadio::s_globalRadioVolume, value, 0.0f, 1.0f);
				break;
			case Slider_MouseSensitivity:
				SetSlider((EOptionsScreenSliderType)m_draggedSlider, IStandard->base.pIF->pDynamicParams->rMouseSpeed, value, 0.25f, 4.0f);
				break;
			}
		}
	}
}

void _UI::TUIOptionSliderScript::UpdateSliderList() // FUNCTION: SHH 0x10dad990
{
	if (TManager_SilentHill::GameMode() == 0)
	{
		m_dOptionSliderList[Slider_Brightness] = rtti_cast<TUITextureScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("VideoScreen"))->GetScreenItem("BrightnessSlider"));
		m_dOptionSliderList[Slider_ForceBrightness] = rtti_cast<TUITextureScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("BrightnessScreen"))->GetScreenItem("BrightnessSlider"));
		m_dOptionSliderList[Slider_MouseSensitivity] = rtti_cast<TUITextureScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("MouseControlsScreen"))->GetScreenItem("SensitivitySlider"));
	}
	else
	{
		m_dOptionSliderList[Slider_Brightness] = rtti_cast<TUITextureScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("DisplayScreen"))->GetScreenItem("BrightnessSlider"));
	}

	m_dOptionSliderList[Slider_MusicVolume] = rtti_cast<TUITextureScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("DisplayScreen"))->GetScreenItem("MusicSlider"));
	m_dOptionSliderList[Slider_VoiceVolume] = rtti_cast<TUITextureScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("DisplayScreen"))->GetScreenItem("VoiceSlider"));
	m_dOptionSliderList[Slider_RadioVolume] = rtti_cast<TUITextureScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("DisplayScreen"))->GetScreenItem("RadioSlider"));
	m_dOptionSliderList[Slider_EffectsVolume] = rtti_cast<TUITextureScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("DisplayScreen"))->GetScreenItem("EffectsSlider"));

	for (int i = 0; i < Slider_Count; ++i)
	{
		if (i == Slider_Brightness && TManager_SilentHill::GameMode() == 0)
		{
			m_dSliderLeftArrowList[i] = rtti_cast<TUICursorHoverController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("VideoScreen"))->GetController(s_sliderBarHoverNames[i]));
			m_dSliderRightArrowList[i] = rtti_cast<TUICursorHoverController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("VideoScreen"))->GetController(s_sliderHoverNames[i]));
		}
		else if (i == Slider_ForceBrightness && TManager_SilentHill::GameMode() == 0)
		{
			m_dSliderLeftArrowList[i] = rtti_cast<TUICursorHoverController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("BrightnessScreen"))->GetController(s_sliderBarHoverNames[i]));
			m_dSliderRightArrowList[i] = rtti_cast<TUICursorHoverController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("BrightnessScreen"))->GetController(s_sliderHoverNames[i]));
		}
		else if (i == Slider_MouseSensitivity)
		{
			if (TManager_SilentHill::GameMode() == 0)
			{
				m_dSliderLeftArrowList[i] = rtti_cast<TUICursorHoverController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("MouseControlsScreen"))->GetController(s_sliderBarHoverNames[i]));
				m_dSliderRightArrowList[i] = rtti_cast<TUICursorHoverController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("MouseControlsScreen"))->GetController(s_sliderHoverNames[i]));
			}
		}
		else
		{
			m_dSliderLeftArrowList[i] = rtti_cast<TUICursorHoverController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("DisplayScreen"))->GetController(s_sliderBarHoverNames[i]));
			m_dSliderRightArrowList[i] = rtti_cast<TUICursorHoverController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("DisplayScreen"))->GetController(s_sliderHoverNames[i]));
		}
	}

	UpdateSlider(Slider_Brightness, (float)((IStandard->base.pIF->pDynamicParams->gamma - -1.0) / 1.0));
	UpdateSlider(Slider_MusicVolume, (float)((IStandard->base.pIF->pDynamicParams->soundVolumeMusic - 0.0) / 1.0));
	UpdateSlider(Slider_VoiceVolume, (float)((IStandard->base.pIF->pDynamicParams->soundVolumeVoice - 0.0) / 1.0));
	UpdateSlider(Slider_RadioVolume, (float)((ISilentHillRadio::s_globalRadioVolume - 0.0) / 1.0));
	UpdateSlider(Slider_EffectsVolume, (float)((IStandard->base.pIF->pDynamicParams->soundVolumeFX - 0.0) / 1.0));
	UpdateSlider(Slider_MouseSensitivity, (float)((IStandard->base.pIF->pDynamicParams->rMouseSpeed - 0.25) / 3.75));
	if (TManager_SilentHill::GameMode() == 0)
	{
		UpdateSlider(Slider_ForceBrightness, (float)((IStandard->base.pIF->pDynamicParams->gamma - -1.0) / 1.0));
	}
}

void _UI::TUIOptionSliderScript::UpdateSlider(_UI::EOptionsScreenSliderType eType, float percent) // FUNCTION: SHH 0x10dae5f0
{
	percent = MathRange(percent, 0.0, 1.0);



	float xCoordinate = percent * 294.0f + 221.0f;
	if (m_dOptionSliderList[eType]) m_dOptionSliderList[eType]->SetBaseXCoordinate(xCoordinate);
}

void _UI::TUIOptionSliderScript::IncrementSlider(_UI::EOptionsScreenSliderType eType, float& currentValue, float minValue, float maxValue) // FUNCTION: SHH 0x10dae6b0
{
	if (currentValue > maxValue)
		currentValue = maxValue;

	float increment = (maxValue - minValue) / 50.0f;

	currentValue += increment;

	if (currentValue > maxValue)
		currentValue = maxValue;

	UpdateSlider(eType, (currentValue - minValue) / (maxValue - minValue));
}

void _UI::TUIOptionSliderScript::DecrementSlider(_UI::EOptionsScreenSliderType eType, float& currentValue, float minValue, float maxValue) // FUNCTION: SHH 0x10dae770
{
	if (currentValue < minValue)
		currentValue = minValue;

	float decrement = (maxValue - minValue) / 50.0f;

	currentValue -= decrement;

	if (currentValue < minValue)
		currentValue = minValue;

	UpdateSlider(eType, (currentValue - minValue) / (maxValue - minValue));
}

void _UI::TUIOptionSliderScript::SetSlider(_UI::EOptionsScreenSliderType eType, float& currentValue, float percent, float minValue, float maxValue) // FUNCTION: SHH 0x10dae830
{
	currentValue = minValue + (maxValue - minValue) * percent;
	if (currentValue < minValue)
		currentValue = minValue;
	if (currentValue > maxValue)
		currentValue = maxValue;
	UpdateSlider(eType, (currentValue - minValue) / (maxValue - minValue));
}

_UI::TUIStartScript::TUIStartScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10db2420
	: TUISilentHillScript(pMasterScript)
{
}

_UI::TUIStartScript::~TUIStartScript() // FUNCTION: SHH 0x10db2450
{
}

bool _UI::TUIStartScript::Call(TIDString message) // FUNCTION: SHH 0x10db2480
{
	ParseScriptMessage(message);
	return true;
}

void _UI::TUIStartScript::Tick(float elapsed) // FUNCTION: SHH 0x10db24f0
{
}

void _UI::TUIStartScript::ParseScriptMessage(TIDString scriptMessage) // FUNCTION: SHH 0x10db2500
{
	if (scriptMessage == TIDStringLiteral("ExitGame"))
		TGameManager::m_flags |= 1;
}

void _UI::TUIControlsScript::StartPolling(unsigned char command) // FUNCTION: SHH 0x10db21d0
{
	if (!m_bPolling)
	{
		m_bPolling = true;
		m_polledCommand = command;
		m_pollDelay = 0.5f;
		IUIManager::Instance()->DisableCursor();
		UpdateText();
	}
}

void _UI::TUIControlsScript::StopPolling() // FUNCTION: SHH 0x10db2220
{
	if (m_bPolling)
	{
		IUIManager::Instance()->EnableCursor();
		m_bPolling = false;
		UpdateText();
	}
}

// FUNCTION: SHH 0x10db4c60 ??0?$TArray@UTScreenMode@TUIVideoScript@_UI@@@@QAE@XZ
template TArray<_UI::TUIVideoScript::TScreenMode>::TArray();
// FUNCTION: SHH 0x10db4ce0 ??1?$TArray@UTScreenMode@TUIVideoScript@_UI@@@@UAE@XZ
template TArray<_UI::TUIVideoScript::TScreenMode>::~TArray();
// FUNCTION: SHH 0x10db4de0 ?OnHeapSwitch@?$TArray@UTScreenMode@TUIVideoScript@_UI@@@@UAEXXZ
template void TArray<_UI::TUIVideoScript::TScreenMode>::OnHeapSwitch();
// FUNCTION: SHH 0x10db4e20 ?OnHeapReset@?$TArray@UTScreenMode@TUIVideoScript@_UI@@@@UAEXXZ
template void TArray<_UI::TUIVideoScript::TScreenMode>::OnHeapReset();
// FUNCTION: SHH 0x10db4f30 ?At@?$TArray@UTScreenMode@TUIVideoScript@_UI@@@@QAEAAUTScreenMode@TUIVideoScript@_UI@@H@Z
template _UI::TUIVideoScript::TScreenMode& TArray<_UI::TUIVideoScript::TScreenMode>::At(int);
// FUNCTION: SHH 0x10db5020 ?Add@?$TArray@UTScreenMode@TUIVideoScript@_UI@@@@QAEHABUTScreenMode@TUIVideoScript@_UI@@@Z
template int TArray<_UI::TUIVideoScript::TScreenMode>::Add(_UI::TUIVideoScript::TScreenMode const&);
// FUNCTION: SHH 0x10db5240 ??$Destroy@PAUTScreenMode@TUIVideoScript@_UI@@@opt@@YAXPAUTScreenMode@TUIVideoScript@_UI@@0@Z
template void opt::Destroy<_UI::TUIVideoScript::TScreenMode*>(_UI::TUIVideoScript::TScreenMode*, _UI::TUIVideoScript::TScreenMode*);
// FUNCTION: SHH 0x10db52b0 ?Expand@?$TArray@UTScreenMode@TUIVideoScript@_UI@@@@AAEXH@Z
template void TArray<_UI::TUIVideoScript::TScreenMode>::Expand(int);
// FUNCTION: SHH 0x10db5350 ?MoveToNewBuffer@?$TArray@UTScreenMode@TUIVideoScript@_UI@@@@AAEXXZ
template void TArray<_UI::TUIVideoScript::TScreenMode>::MoveToNewBuffer();
// FUNCTION: SHH 0x10db53d0 ?SetAllocLength@?$TArray@UTScreenMode@TUIVideoScript@_UI@@@@QAEXH@Z
template void TArray<_UI::TUIVideoScript::TScreenMode>::SetAllocLength(int);
// FUNCTION: SHH 0x10db5540 ?Allocate@?$TArray@UTScreenMode@TUIVideoScript@_UI@@@@CAPAUTScreenMode@TUIVideoScript@_UI@@H@Z
template _UI::TUIVideoScript::TScreenMode* TArray<_UI::TUIVideoScript::TScreenMode>::Allocate(int);
// FUNCTION: SHH 0x10db5680 ?Erase@?$TArray@UTScreenMode@TUIVideoScript@_UI@@@@QAEXPAUTScreenMode@TUIVideoScript@_UI@@0@Z
template void TArray<_UI::TUIVideoScript::TScreenMode>::Erase(_UI::TUIVideoScript::TScreenMode*, _UI::TUIVideoScript::TScreenMode*);
// FUNCTION: SHH 0x10db4ef0 ??_G?$TArray@UTScreenMode@TUIVideoScript@_UI@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10db42d0 ??_GTUIOptionToggleScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10db4600 ??_GTUIOptionSliderScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10db4780 ??_GTUIVideoScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10db4920 ??_GTUICursorScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10db4aa0 ??_ETUIControlsScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10db4c20 ??_ETUIStartScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10db47c0 ??1TScreenMode@TUIVideoScript@_UI@@QAE@XZ

// FUNCTION: SHH 0x10db5590 ??$UninitializedCopy@PAUTScreenMode@TUIVideoScript@_UI@@PAU123@@opt@@YAXPAUTScreenMode@TUIVideoScript@_UI@@00@Z
// FUNCTION: SHH 0x10db5790 ??$MoveOpt@PAUTScreenMode@TUIVideoScript@_UI@@PAU123@@detail@opt@@YAXPAUTScreenMode@TUIVideoScript@_UI@@00U?$IsPODTag@$0A@@01@@Z

void _UI::TUIVideoScript::SetToPreviousRefresh(unsigned int refreshRate) // FUNCTION: SHH 0x10daf910
{
	TScreenMode& mode = m_screenModes[m_resolutionIndex];
	m_refreshIndex = 0;
	for (int i = 0; i < mode.m_refreshRates.Length(); ++i)
	{
		if (mode.m_refreshRates[i] == refreshRate)
		{
			m_refreshIndex = i;
			break;
		}
	}
}

_UI::TUICursorScript::TUICursorScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10dafcf0
	: TUISilentHillScript(pMasterScript)
{
}

_UI::TUICursorScript::~TUICursorScript() // FUNCTION: SHH 0x10dafd20
{
}

void _UI::TUICursorScript::Init() // FUNCTION: SHH 0x10dafd50
{
}

bool _UI::TUICursorScript::Call(TIDString message) // FUNCTION: SHH 0x10dafd60
{
	ParseScriptMessage(message);
	return true;
}

void _UI::TUICursorScript::Tick(float elapsed) // FUNCTION: SHH 0x10dafdd0
{
}

void _UI::TUICursorScript::ParseScriptMessage(TIDString scriptMessage) // FUNCTION: SHH 0x10dafde0
{
	if (scriptMessage == TIDStringLiteral("EnableCursor"))
		IUIManager::Instance()->EnableCursor();
	else if (scriptMessage == TIDStringLiteral("DisableCursor"))
		IUIManager::Instance()->DisableCursor();
}

_UI::TUIControlsScript::TUIControlsScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10daff70
	: TUISilentHillScript(pMasterScript)
{
}

_UI::TUIControlsScript::~TUIControlsScript() // FUNCTION: SHH 0x10daffa0
{
}

void _UI::TUIControlsScript::Init() // FUNCTION: SHH 0x10daffd0
{
	m_bPolling = false;
}

bool _UI::TUIControlsScript::Call(TIDString message) // FUNCTION: SHH 0x10dafff0
{
	ParseScriptMessage(message);
	return true;
}

void _UI::TUIControlsScript::Tick(float elapsed) // FUNCTION: SHH 0x10db0060
{
	if (m_bPolling)
	{
		m_pollDelay -= elapsed;
		if (m_pollDelay > 0.0f)
			return;

		unsigned char deviceIndex = 0;
		if (static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IsAnyKeyboardKeyDown())
		{
			if (static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IsKeyBoardKeyDown(1))
			{
				StopPolling();
				return;
			}
			unsigned char key = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetKeyboardKeyDown(deviceIndex);
			RemapCommandWithBinding(m_polledCommand, 0, deviceIndex, 0, key);
			StopPolling();
		}
		else if (static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IsAnyMouseButtonDown())
		{
			unsigned char button = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetMouseButtonDown(deviceIndex);
			RemapCommandWithBinding(m_polledCommand, 1, deviceIndex, 2, button);
			StopPolling();
		}
		else if (static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IsAnyControllerAxisMoving())
		{
			unsigned char axis = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetControllerAxisMoving(deviceIndex);
			RemapCommandWithBinding(m_polledCommand, 2, deviceIndex, 1, axis);
			StopPolling();
		}
		else if (static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IsAnyControllerButtonDown())
		{
			unsigned char button = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetControllerButtonDown(deviceIndex);
			RemapCommandWithBinding(m_polledCommand, 2, deviceIndex, 2, button);
			StopPolling();
		}
	}
}

void _UI::TUIControlsScript::ParseScriptMessage(TIDString scriptMessage) // FUNCTION: SHH 0x10db0210
{
	if (scriptMessage == TIDStringLiteral("EnterMenu"))
	{
		if (GetScriptInterface()->GetManager()->GetScreenList()->GetCurrentScreen()->GetName() == TIDStringLiteral("MouseControlsScreen"))
			m_controllerType = 0;
		else
			m_controllerType = 1;

		IStandard->base.pIF->pDynamicParams->inputstream = 0;
		gGame->BindPlayerToInputStream(IStandard->base.pIF->pDynamicParams->inputstream);
		m_bPolling = false;
		UpdateText();
	}
	else if (scriptMessage == TIDStringLiteral("LeaveMenu"))
	{
		IStandard->base.pIF->pDynamicParams->inputstream = m_controllerType;
		gGame->BindPlayerToInputStream(IStandard->base.pIF->pDynamicParams->inputstream);
	}
	else if (scriptMessage == TIDStringLiteral("EscapeHandler"))
	{
		if (m_bPolling)
		{
			StopPolling();
		}
		else
		{
			rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(GetScriptInterface()->GetManager()->GetScreenList()->GetCurrentScreen()->GetName())->GetController("SwitchToOptionsScreen"))->Trigger(NULL);
		}
	}
	else if (scriptMessage == TIDStringLiteral("Bind_MoveForward"))
	{
		StartPolling(0);
	}
	else if (scriptMessage == TIDStringLiteral("Bind_MoveBack"))
	{
		StartPolling(1);
	}
	else if (scriptMessage == TIDStringLiteral("Bind_StrafeRight"))
	{
		StartPolling(3);
	}
	else if (scriptMessage == TIDStringLiteral("Bind_StrafeLeft"))
	{
		StartPolling(2);
	}
	else if (scriptMessage == TIDStringLiteral("Bind_Use"))
	{
		StartPolling(0x22);
	}
	else if (scriptMessage == TIDStringLiteral("Bind_Target"))
	{
		StartPolling(7);
	}
	else if (scriptMessage == TIDStringLiteral("Bind_LightAttack"))
	{
		StartPolling(5);
	}
	else if (scriptMessage == TIDStringLiteral("Bind_HeavyAttack"))
	{
		StartPolling(4);
	}
	else if (scriptMessage == TIDStringLiteral("Bind_Dodge"))
	{
		StartPolling(6);
	}
	else if (scriptMessage == TIDStringLiteral("Bind_Reload"))
	{
		StartPolling(0x3f);
	}
	else if (scriptMessage == TIDStringLiteral("Bind_NextWeapon"))
	{
		StartPolling(0x1d);
	}
	else if (scriptMessage == TIDStringLiteral("Bind_PrevWeapon"))
	{
		StartPolling(0x1c);
	}
	else if (scriptMessage == TIDStringLiteral("Bind_Weapons"))
	{
		StartPolling(0xa);
	}
	else if (scriptMessage == TIDStringLiteral("Bind_Inventory"))
	{
		StartPolling(8);
	}
	else if (scriptMessage == TIDStringLiteral("Bind_Map"))
	{
		StartPolling(9);
	}
	else if (scriptMessage == TIDStringLiteral("Bind_Flashlight"))
	{
		StartPolling(0x1a);
	}
	else if (scriptMessage == TIDStringLiteral("Bind_Look"))
	{
		StartPolling(0x44);
	}
	else if (scriptMessage == TIDStringLiteral("Bind_TurnLeft"))
	{
		StartPolling(0x59);
	}
	else if (scriptMessage == TIDStringLiteral("Bind_TurnRight"))
	{
		StartPolling(0x5a);
	}
	else if (scriptMessage == TIDStringLiteral("Bind_LookUp"))
	{
		StartPolling(0x5b);
	}
	else if (scriptMessage == TIDStringLiteral("Bind_LookDown"))
	{
		StartPolling(0x5c);
	}
	else if (scriptMessage == TIDStringLiteral("Bind_Walk"))
	{
		StartPolling(0xb);
	}
	else if (scriptMessage == TIDStringLiteral("Bind_Pause"))
	{
		StartPolling(0x16);
	}
	else if (scriptMessage == TIDStringLiteral("Bind_Fire"))
	{
		StartPolling(0x18);
	}
}

void _UI::TUIVideoScript::ResetToCurrentValues() // FUNCTION: SHH 0x10daf7a0
{
	m_resolutionIndex = 0;
	m_refreshIndex = 0;
	m_quality = 0;

	unsigned int count = m_screenModes.Length();
	for (unsigned int i = 0; i < count; ++i)
	{
		TScreenMode& mode = m_screenModes[i];
		if ((unsigned int)IStandard->base.pIF->pDynamicParams->ScreenResWidth == mode.m_width &&
			(unsigned int)IStandard->base.pIF->pDynamicParams->ScreenResHeight == mode.m_height)
		{
			m_resolutionIndex = i;
			break;
		}
	}

	for (int i = 0; i < m_screenModes[m_resolutionIndex].m_refreshRates.Length(); ++i)
	{
		if ((unsigned int)IStandard->base.pIF->pDynamicParams->ScreenRefresh == m_screenModes[m_resolutionIndex].m_refreshRates[i])
		{
			m_refreshIndex = i;
			break;
		}
	}

	if (IStandard->base.pIF->pDynamicParams->LowQualityShaders)
		m_quality = 0;
	else
		m_quality = 1;
}

void _UI::TUIVideoScript::UpdateText() // FUNCTION: SHH 0x10daf990
{
	TScreenMode& curMode = m_screenModes[m_resolutionIndex];
	TString str("%i x %i", curMode.m_width, curMode.m_height);
	TUINonLocalizedTextScreenItem* pText = rtti_cast<TUINonLocalizedTextScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("VideoScreen"))->GetScreenItem("ResolutionValueText"));
	pText->SetNonLocalizedText(str);

	str.Set("%i Hz", curMode.m_refreshRates[m_refreshIndex]);
	pText = rtti_cast<TUINonLocalizedTextScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("VideoScreen"))->GetScreenItem("RefreshValueText"));
	pText->SetNonLocalizedText(str);

	TUITextScreenItem* pScreenItem = rtti_cast<TUITextScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("VideoScreen"))->GetScreenItem("QualityValueText"));
	if (m_quality == 0)
		pScreenItem->SetText(TIDStringLiteral("IDS_SHELL_QUALITY_MEDIUM"));
	else
		pScreenItem->SetText(TIDStringLiteral("IDS_SHELL_QUALITY_HIGH"));
}

void _UI::TUIControlsScript::UpdateText() // FUNCTION: SHH 0x10db1c30
{
	static const TIDString s_bindTextNames[24] = {
		TIDStringLiteral("MoveForwardBindText"),
		TIDStringLiteral("MoveBackBindText"),
		TIDStringLiteral("StrafeRightBindText"),
		TIDStringLiteral("StrafeLeftBindText"),
		TIDStringLiteral("UseBindText"),
		TIDStringLiteral("TargetBindText"),
		TIDStringLiteral("LightAttackBindText"),
		TIDStringLiteral("HeavyAttackBindText"),
		TIDStringLiteral("DodgeBindText"),
		TIDStringLiteral("ReloadBindText"),
		TIDStringLiteral("NextWeaponBindText"),
		TIDStringLiteral("PrevWeaponBindText"),
		TIDStringLiteral("WeaponsBindText"),
		TIDStringLiteral("InventoryBindText"),
		TIDStringLiteral("MapBindText"),
		TIDStringLiteral("FlashlightBindText"),
		TIDStringLiteral("LookBindText"),
		TIDStringLiteral("LookUpBindText"),
		TIDStringLiteral("LookDownBindText"),
		TIDStringLiteral("TurnLeftBindText"),
		TIDStringLiteral("TurnRightBindText"),
		TIDStringLiteral("WalkBindText"),
		TIDStringLiteral("PauseBindText"),
		TIDStringLiteral("FireBindText"),
	};
	static const unsigned char s_commands[24] = {
		0, 1, 3, 2, 34, 7, 5, 4, 6, 63, 29, 28,
		10, 8, 9, 26, 68, 91, 92, 89, 90, 11, 22, 24,
	};
	const int kNumCommands = 24;
	TInputStream* pStream = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetInputStream(IStandard->base.pIF->pDynamicParams->inputstream);
	if (!pStream)
		return;
	unsigned char device = 3;
	unsigned char devIdx = 0xff;
	unsigned char eObject = 3;
	for (int i = 0; i < kNumCommands; ++i)
	{
		TUINonLocalizedTextScreenItem* pText = rtti_cast<TUINonLocalizedTextScreenItem>(
			GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(
				GetScriptInterface()->GetManager()->GetScreenList()->GetCurrentScreen()->GetName())->GetScreenItem(s_bindTextNames[i]));
		if (pText)
		{
			unsigned char command = s_commands[i];
			if ((command == 0x59 || command == 0x5a) && !IStandard->base.pIF->pStaticParams->totallySweetHack_CamX)
				command = 0x13;
			if ((command == 0x5b || command == 0x5c) && !IStandard->base.pIF->pStaticParams->totallySweetHack_CamY)
				command = 0x14;
			unsigned char binding = static_cast<ISilentHillControllerRemapManager*>(ISilentHillControllerRemapManager::GetSingleton())->GetCurrentBinding(m_controllerType, command, device, devIdx, eObject);
			pText->SetNonLocalizedText(TString(static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetPrettyObjectBindString(eObject, binding)));
			if (m_bPolling && m_polledCommand == s_commands[i])
				pText->SetTextColorName(TIDStringLiteral("Green"));
			else
				pText->SetTextColorName(TIDStringLiteral("InventoryYellow"));
		}
	}
}

void _UI::TUIControlsScript::RemapCommandWithBinding(unsigned char command, unsigned char device, unsigned char deviceIndex, unsigned char object, unsigned char binding) // FUNCTION: SHH 0x10db2250
{
	if (device != 3)
	{
		if (command == 0x59 || command == 0x5a)
		{
			if (object == 1)
			{
				IStandard->base.pIF->pStaticParams->totallySweetHack_CamX = false;
				command = 0x13;
				RemapCommandWithBinding(0x59, 3, 0, 0, 0);
				RemapCommandWithBinding(0x5a, 3, 0, 0, 0);
			}
			else
			{
				IStandard->base.pIF->pStaticParams->totallySweetHack_CamX = true;
			}
		}
		if (command == 0x5b || command == 0x5c)
		{
			if (object == 1)
			{
				IStandard->base.pIF->pStaticParams->totallySweetHack_CamY = false;
				command = 0x14;
				RemapCommandWithBinding(0x5b, 3, 0, 0, 0);
				RemapCommandWithBinding(0x5c, 3, 0, 0, 0);
			}
			else
			{
				IStandard->base.pIF->pStaticParams->totallySweetHack_CamY = true;
			}
		}
	}
	static_cast<ISilentHillControllerRemapManager*>(ISilentHillControllerRemapManager::GetSingleton())->RemapCommand(m_controllerType, command, device, deviceIndex, object, binding);
	UpdateText();
	if (m_controllerType == 1)
	{
		static const unsigned char s_linkedCommands[11][4] = {
			{ 0, 44, 93, 93 },
			{ 1, 45, 93, 93 },
			{ 3, 43, 93, 93 },
			{ 2, 42, 93, 93 },
			{ 34, 46, 93, 93 },
			{ 4, 54, 93, 93 },
			{ 6, 49, 93, 93 },
			{ 10, 50, 93, 93 },
			{ 8, 51, 93, 93 },
			{ 9, 55, 93, 93 },
			{ 22, 48, 69, 93 },
		};
		const int kMaxLinked = 3;
		const int kNumRows = 11;
		for (int i = 0; i < kNumRows; ++i)
		{
			if (command == s_linkedCommands[i][0])
			{
				for (int j = 1; j < kMaxLinked + 1; ++j)
				{
					if (s_linkedCommands[i][j] != 0x5d)
					{
						static_cast<ISilentHillControllerRemapManager*>(ISilentHillControllerRemapManager::GetSingleton())->RemapCommand(m_controllerType, s_linkedCommands[i][j], device, deviceIndex, object, binding);
					}
				}
			}
		}
	}
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10db4400 ??1TPopupMessageData@@QAE@XZ
