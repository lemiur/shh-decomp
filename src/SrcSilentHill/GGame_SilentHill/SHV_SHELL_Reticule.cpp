#include "RenderAPI.h"
#include "SHV_SHELL_Reticule.h"
#include "../../SrcCore/GCore/GObjects/ICameraControl.h"
#include "GO.h"
#include "../../SrcCore/GCore/UIControllers.h"
#include "../../SrcCore/GCore/UIScreenItems.h"

#include "SHV_ICharacterSilentHill.h"
#include "CharacterInventory.h"
#include "IPickup.h"
#include "CameraPriorityNames.h"
#include "CameraDebugModes.h"












// Starts with the aiming reticule hidden but allowed to appear.
_UI::TUIReticuleScript::TUIReticuleScript(_UI::TUISilentHillScriptInterface* pMasterScript) : Parent(pMasterScript), m_bActive(false), m_bDisabled(false) // FUNCTION: SHH 0x10dc0250
{

}
// Nothing to release beyond the members.
_UI::TUIReticuleScript::~TUIReticuleScript() // FUNCTION: SHH 0x10dc02d0
{

}
// Returns true while the player is aiming, which means that the "Precision" camera is the main camera.
bool _UI::TUIReticuleScript::ShouldReticuleBeActive() const // FUNCTION: SHH 0x10dc0350
{
	return StrICmp(TGO::GetCameraManager()->GetPrimaryCamera()->GetName(), "Precision") == 0;
}
// Returns true if the player holds the shotgun, the only weapon with an outer circle around the reticule.
bool _UI::TUIReticuleScript::ShouldOuterCircleBeActive() const // FUNCTION: SHH 0x10dc0390
{
	ICharacterSilentHill* pPlayer = rtti_cast<ICharacterSilentHill>(TGO::GetPlayer());

	if (!pPlayer)
		return false;

	IPickup* pHeldItem = pPlayer->Inventory()->HeldItem();

	if (!pHeldItem)
		return false;

	return !StrICmp("shotgun", pHeldItem->GetName());
}
// Returns the player's current aiming accuracy, or 1 (perfect) if there is no player.
float _UI::TUIReticuleScript::GetAccuracy() const // FUNCTION: SHH 0x10dc0410
{
	ICharacterSilentHill* unk1 = rtti_cast<ICharacterSilentHill>(TGO::GetPlayer());
	if (unk1) return unk1->m_accuracy;
	return 1.0f;



}
// Looks up the parts of the reticule and sets their sizes and positions.
void _UI::TUIReticuleScript::Init() // FUNCTION: SHH 0x10dc0450
{
	SetupReticulePartList();
}

// Shows the reticule while the player aims, and hides it in cutscenes or when it is disabled.
void _UI::TUIReticuleScript::Tick(float elapsed) // FUNCTION: SHH 0x10dc0470
{
	if (TGO::Cine_IsCutsceneRunning())
	{
		if (IsActive())
			Deactivate();

		return;
	}

	if (IsDisabled())
	{
		if (IsActive())
			Deactivate();

		return;
	}

	if (IsActive())
	{
		if (!ShouldReticuleBeActive())
		{
			Deactivate();
			return;
		}

		UpdateReticuleSize();
	}
	else
	{
		if (ShouldReticuleBeActive())
			Activate();
	}
}
// Spreads the parts of the reticule as accuracy drops. They are fully apart at an accuracy of 0.5 or less.
void _UI::TUIReticuleScript::UpdateReticuleSize() // FUNCTION: SHH 0x10dc0530
{
	float accuracy = MClamp(2.0f * (1.0f - GetAccuracy()), 0.0f, 1.0f);
	bool bOuterActive = ShouldOuterCircleBeActive();

	for (int i = 0; i < static_cast<int>(sizeof(m_dReticuleDataList) / sizeof(m_dReticuleDataList[0])); ++i)
	{
		if (!m_dReticuleDataList[i].pScreenItem)
			continue;

		float heightScale = m_dReticuleDataList[i].minimumHeightScale + (m_dReticuleDataList[i].maximumHeightScale - m_dReticuleDataList[i].minimumHeightScale) * accuracy;
		float widthScale = m_dReticuleDataList[i].minimumWidthScale + (m_dReticuleDataList[i].maximumWidthScale - m_dReticuleDataList[i].minimumWidthScale) * accuracy;
		float xPosition = m_dReticuleDataList[i].minimumXPosition + (m_dReticuleDataList[i].maximumXPosition - m_dReticuleDataList[i].minimumXPosition) * accuracy;
		float yPosition = m_dReticuleDataList[i].minimumYPosition + (m_dReticuleDataList[i].maximumYPosition - m_dReticuleDataList[i].minimumYPosition) * accuracy;

		m_dReticuleDataList[i].pScreenItem->SetHeightScale(heightScale);
		m_dReticuleDataList[i].pScreenItem->SetWidthScale(widthScale);
		m_dReticuleDataList[i].pScreenItem->SetBaseXCoordinate(xPosition);
		m_dReticuleDataList[i].pScreenItem->SetBaseYCoordinate(yPosition);

		if (i == 1 || i == 0 || i == 2 || i == 3)
		{
			if (bOuterActive)
				m_dReticuleDataList[i].pScreenItem->SetVisible(true);
			else
				m_dReticuleDataList[i].pScreenItem->SetVisible(false);
		}
	}
}
// Shows the reticule at the size that fits the current accuracy, unless it is showing already.
void _UI::TUIReticuleScript::Activate() // FUNCTION: SHH 0x10dc07e0
{
	if (IsActive())
	{

		return;
	}
	m_bActive = true;

	UpdateReticuleSize();

	TUIController* pController = GetReticuleTurnOnController();
	if (pController) { pController->Trigger(0); }
}
// Hides the reticule if it is showing.
void _UI::TUIReticuleScript::Deactivate() // FUNCTION: SHH 0x10dc0840
{
	if (!IsActive())
	{

		return;
	}
	m_bActive = false;

	TUIController* pController = GetReticuleTurnOffController();
	if (pController) { pController->Trigger(0); }
}
// Gives every part of the reticule this colour.
void _UI::TUIReticuleScript::SetColor(const TRGBA& color) // FUNCTION: SHH 0x10dc0890
{
	for (int i = 0; i < static_cast<int>(sizeof(m_dReticuleDataList) / sizeof(m_dReticuleDataList[0])); ++i)
	{
		if (m_dReticuleDataList[i].pScreenItem)
			m_dReticuleDataList[i].pScreenItem->SetColor(TColor(color));
	}
}
// Sets the tightest and widest size and position of each of the eight parts, and looks up their HUD items.
void _UI::TUIReticuleScript::SetupReticulePartList() // FUNCTION: SHH 0x10dc0900
{
	m_dReticuleDataList[0].reticulePartName = TIDStringLiteral("Reticule_Outside_Right");
	m_dReticuleDataList[0].minimumHeightScale = 0.88f;
	m_dReticuleDataList[0].minimumWidthScale = 0.88f;
	m_dReticuleDataList[0].minimumXPosition = 669.0f;
	m_dReticuleDataList[0].minimumYPosition = 360.0f;
	m_dReticuleDataList[0].maximumHeightScale = 0.88f;
	m_dReticuleDataList[0].maximumWidthScale = 0.38f;
	m_dReticuleDataList[0].maximumXPosition = 703.0f;
	m_dReticuleDataList[0].maximumYPosition = 360.0f;

	m_dReticuleDataList[1].reticulePartName = TIDStringLiteral("Reticule_Outside_Left");
	m_dReticuleDataList[1].minimumHeightScale = 0.88f;
	m_dReticuleDataList[1].minimumWidthScale = 0.88f;
	m_dReticuleDataList[1].minimumXPosition = 611.0f;
	m_dReticuleDataList[1].minimumYPosition = 360.0f;
	m_dReticuleDataList[1].maximumHeightScale = 0.88f;
	m_dReticuleDataList[1].maximumWidthScale = 0.38f;
	m_dReticuleDataList[1].maximumXPosition = 577.0f;
	m_dReticuleDataList[1].maximumYPosition = 360.0f;

	m_dReticuleDataList[2].reticulePartName = TIDStringLiteral("Reticule_Outside_Top");
	m_dReticuleDataList[2].minimumHeightScale = 0.7f;
	m_dReticuleDataList[2].minimumWidthScale = 0.65f;
	m_dReticuleDataList[2].minimumXPosition = 640.0f;
	m_dReticuleDataList[2].minimumYPosition = 334.0f;
	m_dReticuleDataList[2].maximumHeightScale = 0.88f;
	m_dReticuleDataList[2].maximumWidthScale = 0.38f;
	m_dReticuleDataList[2].maximumXPosition = 640.0f;
	m_dReticuleDataList[2].maximumYPosition = 297.0f;

	m_dReticuleDataList[3].reticulePartName = TIDStringLiteral("Reticule_Outside_Bottom");
	m_dReticuleDataList[3].minimumHeightScale = 0.7f;
	m_dReticuleDataList[3].minimumWidthScale = 0.65f;
	m_dReticuleDataList[3].minimumXPosition = 640.0f;
	m_dReticuleDataList[3].minimumYPosition = 386.0f;
	m_dReticuleDataList[3].maximumHeightScale = 0.88f;
	m_dReticuleDataList[3].maximumWidthScale = 0.38f;
	m_dReticuleDataList[3].maximumXPosition = 640.0f;
	m_dReticuleDataList[3].maximumYPosition = 421.0f;

	m_dReticuleDataList[6].reticulePartName = TIDStringLiteral("Reticule_Inside_Top");
	m_dReticuleDataList[6].minimumHeightScale = 0.3f;
	m_dReticuleDataList[6].minimumWidthScale = 0.3f;
	m_dReticuleDataList[6].minimumXPosition = 640.0f;
	m_dReticuleDataList[6].minimumYPosition = 349.0f;
	m_dReticuleDataList[6].maximumHeightScale = 0.4f;
	m_dReticuleDataList[6].maximumWidthScale = 0.24f;
	m_dReticuleDataList[6].maximumXPosition = 640.0f;
	m_dReticuleDataList[6].maximumYPosition = 328.0f;

	m_dReticuleDataList[4].reticulePartName = TIDStringLiteral("Reticule_Inside_Right");
	m_dReticuleDataList[4].minimumHeightScale = 0.3f;
	m_dReticuleDataList[4].minimumWidthScale = 0.3f;
	m_dReticuleDataList[4].minimumXPosition = 649.0f;
	m_dReticuleDataList[4].minimumYPosition = 366.0f;
	m_dReticuleDataList[4].maximumHeightScale = 0.4f;
	m_dReticuleDataList[4].maximumWidthScale = 0.24f;
	m_dReticuleDataList[4].maximumXPosition = 667.0f;
	m_dReticuleDataList[4].maximumYPosition = 376.0f;

	m_dReticuleDataList[5].reticulePartName = TIDStringLiteral("Reticule_Inside_Left");
	m_dReticuleDataList[5].minimumHeightScale = 0.3f;
	m_dReticuleDataList[5].minimumWidthScale = 0.3f;
	m_dReticuleDataList[5].minimumXPosition = 630.0f;
	m_dReticuleDataList[5].minimumYPosition = 366.0f;
	m_dReticuleDataList[5].maximumHeightScale = 0.4f;
	m_dReticuleDataList[5].maximumWidthScale = 0.24f;
	m_dReticuleDataList[5].maximumXPosition = 612.0f;
	m_dReticuleDataList[5].maximumYPosition = 376.0f;

	m_dReticuleDataList[7].reticulePartName = TIDStringLiteral("Reticule_Inside_Dot");
	m_dReticuleDataList[7].minimumHeightScale = 0.33f;
	m_dReticuleDataList[7].minimumWidthScale = 0.33f;
	m_dReticuleDataList[7].minimumXPosition = 640.0f;
	m_dReticuleDataList[7].minimumYPosition = 360.0f;
	m_dReticuleDataList[7].maximumHeightScale = 0.33f;
	m_dReticuleDataList[7].maximumWidthScale = 0.33f;
	m_dReticuleDataList[7].maximumXPosition = 640.0f;
	m_dReticuleDataList[7].maximumYPosition = 360.0f;

	for (int i = 0; i < static_cast<int>(sizeof(m_dReticuleDataList) / sizeof(m_dReticuleDataList[0])); ++i)
	{
		m_dReticuleDataList[i].pScreenItem = rtti_cast<TUIHeavyTextureScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetScreenItem(m_dReticuleDataList[i].reticulePartName));
	}
}
// Returns the HUD controller that shows the reticule.
_UI::TUIController* _UI::TUIReticuleScript::GetReticuleTurnOnController() const // FUNCTION: SHH 0x10dc11d0
{
	return rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController("ReticuleActivate"));
}
// Returns the HUD controller that hides the reticule.
_UI::TUIController* _UI::TUIReticuleScript::GetReticuleTurnOffController() const // FUNCTION: SHH 0x10dc1280
{
	return rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController("ReticuleDeactivate"));
}






// Compiler-generated in this object:
// FUNCTION: SHH 0x10dc18a0 ??_GTUIReticuleScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10dc18e0 ??0TReticuleData@_UI@@QAE@XZ
// FUNCTION: SHH 0x10dc1900 ??1TReticuleData@_UI@@QAE@XZ
inline TIDString _UI::TUIReticuleScript::GetScriptName() // FUNCTION: SHH 0x10dc1760
{
	return TIDStringLiteral("ReticuleScript");
}
