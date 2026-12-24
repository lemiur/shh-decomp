#include "RenderAPI.h"
#include "../../SrcCore/GCore/UIControllers.h"
#include "StdRtti.h"
#include "SHV_SHELL_HealthBar.h"
#include "StdDynArray.hpp"
#include "../../SrcCore/GCore/UIScreenItems.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "GO.h"
#include "SHV_ICharacterSilentHill.h"
#include "IHealthQuery.h"
#include "../../SrcCore/GCore/VariableSystem.h"
#include "StdMathTrig.h"
static inline TEInterface* IEngine() { return IStandard->base.pIF; }
// Starts with the bar hidden, showing zero health and with no fill graphic chosen.
_UI::TUIHealthBarScript::TUIHealthBarScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10d8e2d0
	: TUISilentHillScript(pMasterScript), m_pHealthBarFill(0), m_activeTimeCountdown(0.0f), m_currentHealth(0.0f), m_bActive(false)
{
}
// Nothing to release beyond the members.
_UI::TUIHealthBarScript::~TUIHealthBarScript() // FUNCTION: SHH 0x10d8e380
{
}
// Fills in the table of graphics for the eleven bar sizes.
void _UI::TUIHealthBarScript::Init() // FUNCTION: SHH 0x10d8e400
{
	InitHealthBarData();
}
// Starts the bar at the health carried over from the last map, or at the player's current health if none.
void _UI::TUIHealthBarScript::InitInLevel() // FUNCTION: SHH 0x10d8e420
{
	int savedPlayerHealth = static_cast<int>(IEngine()->pStaticParams->playerHealth);
	if (savedPlayerHealth == 0)
	{
		IObject* pPlayer = TGO::GetPlayer();
		if (pPlayer)
			m_currentHealth = pPlayer->m_health.current;
	}
	else
	{
		m_currentHealth = static_cast<float>(savedPlayerHealth);
	}
}
// Hides the bar when the map is unloaded.
void _UI::TUIHealthBarScript::OnMapUnload() // FUNCTION: SHH 0x10d8e480
{
	if (IsActive())
		Deactivate();
}
// Moves the bar to the player's health at 30 points a second. A change shows it for 10 seconds, unless silent.
void _UI::TUIHealthBarScript::Tick(float elapsed) // FUNCTION: SHH 0x10d8e4b0
{
	if (!GetSilentHillScriptInterface()->IsHUDActive())
		return;

	if (IsActive())
	{
		m_activeTimeCountdown -= elapsed;
		if (m_activeTimeCountdown < 0.0f)
			Deactivate();
	}

	ICharacterSilentHill* pCharacter = rtti_cast<ICharacterSilentHill>(TGO::GetPlayer());
	float currentHealth = pCharacter->Health_Get();
	float maxHealth = pCharacter->Health_GetMax();
	float healthChangeRate = elapsed * 30.0f;

	if (m_currentHealth != currentHealth)
	{
		if (IHealthChange::m_sbDontTriggerHealthBar)
		{
			m_currentHealth = currentHealth;
			IHealthChange::m_sbDontTriggerHealthBar = false;
		}
		else
		{
			Activate(10.0f);
		}

		if (m_currentHealth < currentHealth)
			m_currentHealth = MMin(m_currentHealth + healthChangeRate, currentHealth);
		else
			m_currentHealth = MMax(m_currentHealth - healthChangeRate, currentHealth);
	}

	if (!IsActive())
		return;

	float percent = MClamp(m_currentHealth / maxHealth, 0.0f, 1.0f);

	if (m_pHealthBarFill)
	{
		float heightScale = m_pHealthBarFill->GetHeightScale();
		float baseHeight = static_cast<float>(m_pHealthBarFill->GetBaseHeight());
		float realHeight = baseHeight * heightScale;
		float topWaste = m_dHealthBarDataList[m_activeBarIndex].topWastePixels * heightScale;
		float bottomWaste = m_dHealthBarDataList[m_activeBarIndex].bottomWastePixels * heightScale;

		float minV = topWaste / realHeight;
		float maxV = (realHeight - bottomWaste) / realHeight;
		float adjustedPercent = percent * (maxV - minV);

		m_pHealthBarFill->SetUV(0.0f, 1.0f, maxV - adjustedPercent, maxV);
		m_pHealthBarFill->SetBaseYCoordinate(360.0f - (bottomWaste * 0.5f) + (((maxV - adjustedPercent) * realHeight) * 0.5f));
	}
}
// Shows the bar for at least this many seconds, at the size that matches the health upgrades found.
void _UI::TUIHealthBarScript::Activate(float activeTime) // FUNCTION: SHH 0x10d8e8b0
{
	if (m_activeTimeCountdown < activeTime)
		m_activeTimeCountdown = activeTime;

	if (IsActive())
		return;

	m_bActive = true;
	m_activeBarIndex = GetMaxHealthIncreasesFound();
	m_pHealthBarFill = rtti_cast<TUIHeavyTextureScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem(m_dHealthBarDataList[m_activeBarIndex].fillName));

	TurnOffAllHealthBars();
	TurnOnActiveHealthBar();

	TUIControllerTimer* pAlphaOffTimer = rtti_cast<TUIControllerTimer>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController("HealthBarDeactivate_Alpha"));
	if (pAlphaOffTimer && pAlphaOffTimer->IsTriggered())
		pAlphaOffTimer->Untrigger();

	TUIController* pController = GetHealthBarActivateController();
	if (pController)
		pController->Trigger(0);
}
// Hides the bar, unless the weapon wheel or the inventory wheel is open.
void _UI::TUIHealthBarScript::Deactivate() // FUNCTION: SHH 0x10d8ea90
{
	if (!IsActive())
		return;

	if (GetSilentHillScriptInterface()->CombatWheel_IsActive() || GetSilentHillScriptInterface()->QuickInventory_IsActive())
		return;

	m_bActive = false;
	TUIController* pController = GetHealthBarDeactivateController();
	if (pController)
		pController->Trigger(0);
}
// Switches to the bar size for the new number of health upgrades and plays the growth of the previous size.
void _UI::TUIHealthBarScript::IncreaseMax() // FUNCTION: SHH 0x10d8eb10
{
	m_activeBarIndex = GetMaxHealthIncreasesFound();
	m_pHealthBarFill = rtti_cast<TUIHeavyTextureScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem(m_dHealthBarDataList[m_activeBarIndex].fillName));

	TurnOffAllHealthBars();
	TurnOnActiveHealthBar();

	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController(m_dHealthBarDataList[m_activeBarIndex - 1].growControllerName));
	if (pController)
		pController->Trigger(0);
}
// Hides the frame and fill graphics of every bar size.
void _UI::TUIHealthBarScript::TurnOffAllHealthBars() // FUNCTION: SHH 0x10d8ec80
{
	for (int i = 0; i < static_cast<int>(sizeof(m_dHealthBarDataList) / sizeof(m_dHealthBarDataList[0])); ++i)
	{
		TUIHeavyTextureScreenItem* pTopVeil = rtti_cast<TUIHeavyTextureScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem(m_dHealthBarDataList[i].topVeilName));
		TUIHeavyTextureScreenItem* pBottomVeil = rtti_cast<TUIHeavyTextureScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem(m_dHealthBarDataList[i].bottomVeilName));
		TUIHeavyTextureScreenItem* pFill = rtti_cast<TUIHeavyTextureScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem(m_dHealthBarDataList[i].fillName));

		if (pTopVeil)
			pTopVeil->SetVisible(false);
		if (pBottomVeil)
			pBottomVeil->SetVisible(false);
		if (pFill)
			pFill->SetVisible(false);
	}
}
// Shows the frame and fill of the current bar size, and applies that size's scale to the fill.
void _UI::TUIHealthBarScript::TurnOnActiveHealthBar() // FUNCTION: SHH 0x10d8eea0
{
	TUIHeavyTextureScreenItem* pTopVeil = rtti_cast<TUIHeavyTextureScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem(m_dHealthBarDataList[m_activeBarIndex].topVeilName));
	TUIHeavyTextureScreenItem* pBottomVeil = rtti_cast<TUIHeavyTextureScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem(m_dHealthBarDataList[m_activeBarIndex].bottomVeilName));
	TUIHeavyTextureScreenItem* pFill = rtti_cast<TUIHeavyTextureScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem(m_dHealthBarDataList[m_activeBarIndex].fillName));

	if (pTopVeil)
		pTopVeil->SetVisible(true);
	if (pBottomVeil)
		pBottomVeil->SetVisible(true);
	if (pFill)
	{
		pFill->SetVisible(true);
		pFill->SetHeightScale(m_dHealthBarDataList[m_activeBarIndex].fillHeightScale);
		pFill->SetWidthScale(m_dHealthBarDataList[m_activeBarIndex].fillWidthScale);
	}
}
// Returns the number of maximum-health upgrades found, capped at 10 with a warning, or 0 if it is not set.
int _UI::TUIHealthBarScript::GetMaxHealthIncreasesFound() const // FUNCTION: SHH 0x10d8f130
{
	TVariableDefinition variableDef;
	if (TVariableSystem::GetInstance()->GetVariableDefinition(TIDStringLiteral("MaxHealthIncreasesFound"), variableDef))
	{
		if (variableDef.m_nValue > 10)
		{
			Warning(WARNING_LevelDesign, "More than 10 Max Health Increases placed in the game.");
			return 10;
		}
		return variableDef.m_nValue;
	}
	return 0;
}
// Returns the HUD controller that brings the health bar onto the screen.
_UI::TUIController* _UI::TUIHealthBarScript::GetHealthBarActivateController() const // FUNCTION: SHH 0x10d8f2c0
{
	return rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController("HealthBarActivate"));
}
// Returns the HUD controller that takes the health bar off the screen.
_UI::TUIController* _UI::TUIHealthBarScript::GetHealthBarDeactivateController() const // FUNCTION: SHH 0x10d8f370
{
	return rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController("HealthBarDeactivate"));
}
// Sets frame, fill graphic, scale and unused texture rows for each bar size, from 100 to 200 in steps of 10.
void _UI::TUIHealthBarScript::InitHealthBarData() // FUNCTION: SHH 0x10d8f420
{
	m_dHealthBarDataList[0].topVeilName = TIDStringLiteral("Test_HealthBar_Veil_100_Top");
	m_dHealthBarDataList[0].bottomVeilName = TIDStringLiteral("Test_HealthBar_Veil_100_Bottom");
	m_dHealthBarDataList[0].fillName = TIDStringLiteral("Test_HealthBar_Fill_Extra_Small");
	m_dHealthBarDataList[0].topWastePixels = 44;
	m_dHealthBarDataList[0].bottomWastePixels = 44;
	m_dHealthBarDataList[0].fillWidthScale = 1.08f;
	m_dHealthBarDataList[0].fillHeightScale = 1.14f;
	m_dHealthBarDataList[0].growControllerName = TIDStringLiteral("HealthBarGrow_Extra_Large");

	m_dHealthBarDataList[1].topVeilName = TIDStringLiteral("Test_HealthBar_Veil_110_Top");
	m_dHealthBarDataList[1].bottomVeilName = TIDStringLiteral("Test_HealthBar_Veil_110_Bottom");
	m_dHealthBarDataList[1].fillName = TIDStringLiteral("Test_HealthBar_Fill_Extra_Small");
	m_dHealthBarDataList[1].topWastePixels = 44;
	m_dHealthBarDataList[1].bottomWastePixels = 44;
	m_dHealthBarDataList[1].fillWidthScale = 1.2f;
	m_dHealthBarDataList[1].fillHeightScale = 1.2f;
	m_dHealthBarDataList[1].growControllerName = TIDStringLiteral("HealthBarGrow_Extra_Large");

	m_dHealthBarDataList[2].topVeilName = TIDStringLiteral("Test_HealthBar_Veil_120_Top");
	m_dHealthBarDataList[2].bottomVeilName = TIDStringLiteral("Test_HealthBar_Veil_120_Bottom");
	m_dHealthBarDataList[2].fillName = TIDStringLiteral("Test_HealthBar_Fill_Small");
	m_dHealthBarDataList[2].topWastePixels = 34;
	m_dHealthBarDataList[2].bottomWastePixels = 34;
	m_dHealthBarDataList[2].fillWidthScale = 1.08f;
	m_dHealthBarDataList[2].fillHeightScale = 1.15f;
	m_dHealthBarDataList[2].growControllerName = TIDStringLiteral("HealthBarGrow_Extra_Large");

	m_dHealthBarDataList[3].topVeilName = TIDStringLiteral("Test_HealthBar_Veil_130_Top");
	m_dHealthBarDataList[3].bottomVeilName = TIDStringLiteral("Test_HealthBar_Veil_130_Bottom");
	m_dHealthBarDataList[3].fillName = TIDStringLiteral("Test_HealthBar_Fill_Small");
	m_dHealthBarDataList[3].topWastePixels = 34;
	m_dHealthBarDataList[3].bottomWastePixels = 34;
	m_dHealthBarDataList[3].fillWidthScale = 1.2f;
	m_dHealthBarDataList[3].fillHeightScale = 1.2f;
	m_dHealthBarDataList[3].growControllerName = TIDStringLiteral("HealthBarGrow_Extra_Large");

	m_dHealthBarDataList[4].topVeilName = TIDStringLiteral("Test_HealthBar_Veil_140_Top");
	m_dHealthBarDataList[4].bottomVeilName = TIDStringLiteral("Test_HealthBar_Veil_140_Bottom");
	m_dHealthBarDataList[4].fillName = TIDStringLiteral("Test_HealthBar_Fill_Medium");
	m_dHealthBarDataList[4].topWastePixels = 26;
	m_dHealthBarDataList[4].bottomWastePixels = 26;
	m_dHealthBarDataList[4].fillWidthScale = 1.08f;
	m_dHealthBarDataList[4].fillHeightScale = 1.16f;
	m_dHealthBarDataList[4].growControllerName = TIDStringLiteral("HealthBarGrow_Extra_Large");

	m_dHealthBarDataList[5].topVeilName = TIDStringLiteral("Test_HealthBar_Veil_150_Top");
	m_dHealthBarDataList[5].bottomVeilName = TIDStringLiteral("Test_HealthBar_Veil_150_Bottom");
	m_dHealthBarDataList[5].fillName = TIDStringLiteral("Test_HealthBar_Fill_Medium");
	m_dHealthBarDataList[5].topWastePixels = 26;
	m_dHealthBarDataList[5].bottomWastePixels = 26;
	m_dHealthBarDataList[5].fillWidthScale = 1.2f;
	m_dHealthBarDataList[5].fillHeightScale = 1.2f;
	m_dHealthBarDataList[5].growControllerName = TIDStringLiteral("HealthBarGrow_Extra_Large");

	m_dHealthBarDataList[6].topVeilName = TIDStringLiteral("Test_HealthBar_Veil_160_Top");
	m_dHealthBarDataList[6].bottomVeilName = TIDStringLiteral("Test_HealthBar_Veil_160_Bottom");
	m_dHealthBarDataList[6].fillName = TIDStringLiteral("Test_HealthBar_Fill_Large");
	m_dHealthBarDataList[6].topWastePixels = 19;
	m_dHealthBarDataList[6].bottomWastePixels = 19;
	m_dHealthBarDataList[6].fillWidthScale = 1.08f;
	m_dHealthBarDataList[6].fillHeightScale = 1.16f;
	m_dHealthBarDataList[6].growControllerName = TIDStringLiteral("HealthBarGrow_Extra_Large");

	m_dHealthBarDataList[7].topVeilName = TIDStringLiteral("Test_HealthBar_Veil_170_Top");
	m_dHealthBarDataList[7].bottomVeilName = TIDStringLiteral("Test_HealthBar_Veil_170_Bottom");
	m_dHealthBarDataList[7].fillName = TIDStringLiteral("Test_HealthBar_Fill_Large");
	m_dHealthBarDataList[7].topWastePixels = 19;
	m_dHealthBarDataList[7].bottomWastePixels = 19;
	m_dHealthBarDataList[7].fillWidthScale = 1.2f;
	m_dHealthBarDataList[7].fillHeightScale = 1.2f;
	m_dHealthBarDataList[7].growControllerName = TIDStringLiteral("HealthBarGrow_Extra_Large");

	m_dHealthBarDataList[8].topVeilName = TIDStringLiteral("Test_HealthBar_Veil_180_Top");
	m_dHealthBarDataList[8].bottomVeilName = TIDStringLiteral("Test_HealthBar_Veil_180_Bottom");
	m_dHealthBarDataList[8].fillName = TIDStringLiteral("Test_HealthBar_Fill_Extra_Large");
	m_dHealthBarDataList[8].topWastePixels = 7;
	m_dHealthBarDataList[8].bottomWastePixels = 7;
	m_dHealthBarDataList[8].fillWidthScale = 1.02f;
	m_dHealthBarDataList[8].fillHeightScale = 1.12f;
	m_dHealthBarDataList[8].growControllerName = TIDStringLiteral("HealthBarGrow_Extra_Large");

	m_dHealthBarDataList[9].topVeilName = TIDStringLiteral("Test_HealthBar_Veil_190_Top");
	m_dHealthBarDataList[9].bottomVeilName = TIDStringLiteral("Test_HealthBar_Veil_190_Bottom");
	m_dHealthBarDataList[9].fillName = TIDStringLiteral("Test_HealthBar_Fill_Extra_Large");
	m_dHealthBarDataList[9].topWastePixels = 7;
	m_dHealthBarDataList[9].bottomWastePixels = 7;
	m_dHealthBarDataList[9].fillWidthScale = 1.08f;
	m_dHealthBarDataList[9].fillHeightScale = 1.16f;
	m_dHealthBarDataList[9].growControllerName = TIDStringLiteral("HealthBarGrow_Extra_Large");

	m_dHealthBarDataList[10].topVeilName = TIDStringLiteral("Test_HealthBar_Veil_200_Top");
	m_dHealthBarDataList[10].bottomVeilName = TIDStringLiteral("Test_HealthBar_Veil_200_Bottom");
	m_dHealthBarDataList[10].fillName = TIDStringLiteral("Test_HealthBar_Fill_Extra_Large");
	m_dHealthBarDataList[10].topWastePixels = 7;
	m_dHealthBarDataList[10].bottomWastePixels = 7;
	m_dHealthBarDataList[10].fillWidthScale = 1.2f;
	m_dHealthBarDataList[10].fillHeightScale = 1.2f;
	m_dHealthBarDataList[10].growControllerName = TIDStringLiteral("HealthBarGrow_Extra_Large");
}





























// FUNCTION: SHH 0x10d911a0 ??$rtti_cast@UTUIControllerTimer@_UI@@@@YAPAUTUIControllerTimer@_UI@@PAUTRTTI@@@Z


// FUNCTION: SHH 0x10d91040 ??_ETUIHealthBarScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10d91080 ??0THealthBarData@@QAE@XZ
// FUNCTION: SHH 0x10d91110 ??1THealthBarData@@QAE@XZ
