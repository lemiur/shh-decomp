#include "RenderAPI.h"
#include "XMLHeader.h"
#include "StdDynArray.hpp"
#include "SHV_MapSystem.h"
#include "../../SrcCore/GCore/UIControllers.h"
#include "StdRtti.h"
struct TRTTI;
#include "../../SrcCore/GCore/UIScreenItems.h"
#include "SHV_SHELL_Map.h"
#include "../../SrcCore/GCore/IUIManager.h"
#include "../../SrcCore/GCore/MouseCursor.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../SrcCore/GMesh/GMAttachment.h"
#include "StdMathTrig.h"
#include "GO.h"
#include "CommandManager.h"
#include "SHV_DialogueTreeSystem.h"
#include "../../Slayer/Engine/eGraphics/MoviePlayer/RndPlaybackInterface.h"
#include "SHV_IInvestigation.h"
#include "IInteractiveMesh.h"
#include "ICharacter.h"
#include "ScriptCharacter.h"
#include "../../SrcCore/GScriptCore/Scripting.h"
namespace
{
	const unsigned char COMMAND_USE = 9;
	const unsigned char COMMAND_CAMERA_X = 19;
	const unsigned char COMMAND_CAMERA_Y = 20;
	const unsigned char COMMAND_UI_LEFT = 38;
	const unsigned char COMMAND_UI_RIGHT = 39;
	const unsigned char COMMAND_UI_STICK_LEFT = 42;
	const unsigned char COMMAND_UI_STICK_RIGHT = 43;
	const unsigned char COMMAND_UI_BACK = 49;
	const unsigned char COMMAND_UI_X = 54;
	const unsigned char COMMAND_RIGHT_THUMBSTICK_BUTTON = 68;
	const unsigned char COMMAND_MOUSE_LEFT_CLICK = 79;
}
// GLOBAL: SHH 0x118f9150

// Starts with the map screen closed and zoomed out.
_UI::TUIMapScript::TUIMapScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10d99530
	: TUISilentHillScript(pMasterScript), m_pCurrentMapScreenItem(0), m_bZoomedIn(false), m_bActive(false), m_bRenderedLastFrame(false)
{
}
// Nothing to release beyond the members.
_UI::TUIMapScript::~TUIMapScript() // FUNCTION: SHH 0x10d995c0
{
}

// Does nothing. The map screen is set up each time it opens.
void _UI::TUIMapScript::Init() // FUNCTION: SHH 0x10d99640
{
}

// Closes the map screen when the level is unloaded.
void _UI::TUIMapScript::OnMapUnload() // FUNCTION: SHH 0x10d99650
{
	if (IsActive())
		Deactivate();
}


// Opens the map screen, whatever the message says. Always returns true.
bool _UI::TUIMapScript::Call(TIDString) // FUNCTION: SHH 0x10d99680
{
	Activate();
	return true;
}

// Opens the map screen on the map button if nothing prevents it. While open, runs paging, zoom and panning.
void _UI::TUIMapScript::Tick(float elapsed) // FUNCTION: SHH 0x10d996e0
{
	unsigned char inputStream = static_cast<unsigned char>(GetSilentHillScriptInterface()->GetPlayerInputStream());

	if (!IsActive())
	{
		if (!GetScriptInterface()->GetManager()->IsInputEnabled())
			return;

		if (static_cast<IDialogueTreeManager*>(IDialogueTreeManager::GetSingleton())->IsDialogueTreeActive())
			return;

		if (!TGO::GetButton(COMMAND_USE, inputStream, true))
			return;

		if (!GetSilentHillScriptInterface()->IsHUDActive())
			return;

		if (GetSilentHillScriptInterface()->QuickInventory_IsActive())
			return;

		if (GetSilentHillScriptInterface()->CombatWheel_IsActive())
			return;

		if (GetSilentHillScriptInterface()->StrugglePrompt_IsActive())
			return;

		if (IInvestigation::AnInvestigationIsActive() && !IInvestigation::IsCurrentInvestigationInviting())
			return;

		if (GetSilentHillScriptInterface()->Inspection_IsActive())
			return;

		if (TRndPlaybackInterface::GetFullscreenPlaybackInterface())
			return;

		if (IInteractiveMesh::IsPlayerInInteractiveMesh())
			return;

		ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());

		if (!pPlayer)
			return;

		if (pPlayer->m_script->GetCurrentState()->GetScore() == 8)
			return;

		if (pPlayer->m_script->GetCurrentState()->GetScore() == 6)
			return;

		if (TGO::Cine_IsCutsceneRunning())
			return;

		if (TGO::IsGameFrozen())
			return;

		TString mapName;

		TGO::Map_QueryName(mapName);


		if (!StrICmp(mapName.GetBufPtr(), "m15_010_010")) return;
		if (!StrICmp(mapName.GetBufPtr(), "M15_020")) return;
		if (!StrICmp(mapName.GetBufPtr(), "m15_030_010")) return;
		if (!StrICmp(mapName.GetBufPtr(), "M15_040")) return;
		if (!StrICmp(mapName.GetBufPtr(), "m15_045_010")) return;
		if (!StrICmp(mapName.GetBufPtr(), "M15_060")) return;
		if (!StrICmp(mapName.GetBufPtr(), "m09_050B_Lake")) return;

		Activate();
		return;
	}
	bool bMouseClicked = false; if ((!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())) bMouseClicked = TGO::GetButton(COMMAND_MOUSE_LEFT_CLICK, inputStream, true);
	if (TGO::GetButton(COMMAND_UI_BACK, inputStream, true))
	{
		if (GetSilentHillScriptInterface()->ObjectiveList_IsActive())
		{ GetSilentHillScriptInterface()->ObjectiveList_Deactivate(); return; }
		if ((!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) && IsZoomedIn()) { ToggleZoomIn(); UpdateCurrentMap(); UpdateNavigationArrows(); return; }
		Deactivate();

		return;
	}
	if ((!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())) { if (bMouseClicked && m_pObjectivesHover && m_pObjectivesHover->IsHovering() && !GetSilentHillScriptInterface()->ObjectiveList_IsActive()) GetSilentHillScriptInterface()->ObjectiveList_Activate(); } else if (TGO::GetButton(COMMAND_UI_X, inputStream, true)) { if (GetSilentHillScriptInterface()->ObjectiveList_IsActive()) GetSilentHillScriptInterface()->ObjectiveList_Deactivate(); else GetSilentHillScriptInterface()->ObjectiveList_Activate(); return; }
	if (GetSilentHillScriptInterface()->ObjectiveList_IsActive())
		return;

	if (TGO::GetButton(COMMAND_USE, inputStream, true))
	{
		Deactivate();
		return;
	}
	if (m_pCurrentMapScreenItem && (!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) && bMouseClicked && m_pZoomHover && m_pZoomHover->IsHovering() && !IsZoomedIn()) { ToggleZoomIn(); UpdateCurrentMap(); UpdateNavigationArrows(); }
	if (m_pCurrentMapScreenItem && TGO::GetButton(COMMAND_RIGHT_THUMBSTICK_BUTTON, inputStream, true))
	{
		ToggleZoomIn();
		UpdateCurrentMap();
		UpdateNavigationArrows();
	}

	if (IsZoomedIn())
	{
		TVector mapPosition;
		m_pCurrentMapScreenItem->GetBasePosition(mapPosition);

		float deltaX = 0.0f;
		float deltaY = 0.0f;

		float controlX = TGO::GetControl(COMMAND_CAMERA_X, inputStream);
		float controlY = TGO::GetControl(COMMAND_CAMERA_Y, inputStream);
		if (!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
		{
			static float s_mouseScrollScale = 25.0f; deltaX = elapsed * 1000.0f * controlX * s_mouseScrollScale; // PC-only: scales mouse panning of the zoomed map
			deltaY = elapsed * 1200.0f * controlY * s_mouseScrollScale;
		}
		else
		{
			if (controlX < -0.25f || controlX > 0.25f)
				deltaX = elapsed * 1000.0f * controlX;

			if (controlY < -0.25f || controlY > 0.25f)
				deltaY = elapsed * 1200.0f * controlY;
		}
		mapPosition.x -= deltaX;
		mapPosition.y += deltaY;

		mapPosition.x = MClamp(mapPosition.x, -160.0f, 1440.0f);
		mapPosition.y = MClamp(mapPosition.y, -740.0f, 1460.0f);

		m_pCurrentMapScreenItem->SetBasePosition(mapPosition);
	}
	else
	{


		m_countdownUntilNextInput -= elapsed;

		if (m_countdownUntilNextInput > 0.0f)
			return;

		if (TGO::GetButton(COMMAND_UI_LEFT, inputStream, false) || TGO::GetControl(COMMAND_UI_STICK_LEFT, inputStream) < -0.5f || ((!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) && bMouseClicked && m_pLeftArrowHover && m_pLeftArrowHover->IsHovering()))
		{
			m_countdownUntilNextInput = GetTimeCountdown();

			if (DecrementCurrentIndex())
			{
				UpdateCurrentMap();
				UpdateNoCurrentMapText();
			}
		}

		if (TGO::GetButton(COMMAND_UI_RIGHT, inputStream, false) || TGO::GetControl(COMMAND_UI_STICK_RIGHT, inputStream) > 0.5f || ((!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled()) && bMouseClicked && m_pRightArrowHover && m_pRightArrowHover->IsHovering()))
		{
			m_countdownUntilNextInput = GetTimeCountdown();

			if (IncrementCurrentIndex())
			{
				UpdateCurrentMap();
				UpdateNoCurrentMapText();
			}
		}
	}

	if (!m_pCurrentMapScreenItem)
		return;


	m_pCurrentMapScreenItem->UpdateMesh(0.0f);

	UpdatePlayerArrow(elapsed);
	UpdateNotationList(elapsed);
}
// Draws the notes and the player arrow on top of the map, one frame after the map mesh has loaded.
void _UI::TUIMapScript::Render() // FUNCTION: SHH 0x10d9a500
{
	if (!m_pCurrentMapScreenItem)
	{
		m_bRenderedLastFrame = false;
		return;
	}

	if (!m_pCurrentMapScreenItem->IsLoaded())
	{

		m_bRenderedLastFrame = false;
		return;
	}
	if (!m_bRenderedLastFrame)
	{
		m_bRenderedLastFrame = true;
		return;
	}

	if (!m_pCurrentMapEntity)
		return;

	for (int i = 0; i < m_dNotationList.Length(); ++i)
	{
		if (!m_dNotationList[i]->Ghosted())
			m_dNotationList[i]->GetMapNotation()->Render(m_pCurrentMapScreenItem->GetRenderAlpha());
	}

	if (m_pCurrentMapEntity == ICurrentMap::GetCurrentMap())
		m_pCurrentMapEntity->GetPlayerArrow()->Render(m_pCurrentMapScreenItem->GetRenderAlpha());
}

// Returns true if the map is drawn without a turn, which means that its markers need a quarter turn.
bool _UI::TUIMapScript::IsMapHorizontal() const // FUNCTION: SHH 0x10d9a640
{
	if (!m_pCurrentMapScreenItem)
		return false;

	if (m_pCurrentMapScreenItem->GetZRotation() == 0.0)
		return true;
	return false;
}
// Forgets the notes that belong to the map shown last.
void _UI::TUIMapScript::ClearNotationList() // FUNCTION: SHH 0x10d9a690
{
	m_dNotationList.Clear();
}
// Empties the list of maps the player can page through.
void _UI::TUIMapScript::ClearMapList() // FUNCTION: SHH 0x10d9a6b0
{
	m_dMapList.Clear();
}
// Collects the notes linked to the shown map. There are none for a map that belongs to another level.
void _UI::TUIMapScript::SetupNotationList() // FUNCTION: SHH 0x10d9a6d0
{
	if (!m_pCurrentMapEntity)
		return;

	TArray<IInstancePtr<IObject> > dNotationList;
	m_pCurrentMapEntity->GetLinkedNotations(dNotationList);

	for (int i = 0; i < dNotationList.Length(); ++i)
	{
		if (rtti_cast<IMapNotation>(dNotationList[i].GetPtr()))
			m_dNotationList.Add(rtti_cast<IMapNotation>(dNotationList[i].GetPtr()));
	}
}
// Collects every map in the database that the player has unlocked.
void _UI::TUIMapScript::SetupMapList() // FUNCTION: SHH 0x10d9a7d0
{
	TArray<TSilentHillMap> dMapList;
	static_cast<ISilentHillMapManager*>(ISilentHillMapManager::GetSingleton())->GetDatabase()->GetMapList(dMapList);

	for (int i = 0; i < dMapList.Length(); ++i)
	{
		if (dMapList[i].GetMapState() == MapState_Locked)
			continue;

		m_dMapList.Add(dMapList[i]);
	}
}
// Opens the map screen, zoomed out, on the map of the current area if the player has it.
void _UI::TUIMapScript::Activate() // FUNCTION: SHH 0x10d9a890
{
	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("HUD"))->GetController("SwitchToMapScreen"));

	if (pController)
		pController->Trigger(0);




	m_bActive = true;

	m_bZoomedIn = false;


	ClearMapList();

	SetupMapList();
	m_currentIndex = 0;
	m_countdownUntilNextInput = 0.0f;
	ICurrentMap* pCurrentMap = ICurrentMap::GetCurrentMap();
	if (pCurrentMap)
	{
		for (int i = 0; i < m_dMapList.Length(); ++i)
			if (m_dMapList[i].GetMapName() == pCurrentMap->GetMapName())
				m_currentIndex = i;
	}
	else if (m_dMapList.Length() > 0)
	{
		m_currentIndex = -1;
	}

	UpdateNavigationArrows();
	UpdateNoMapsText();
	UpdateNoCurrentMapText();
	UpdateCurrentMap();
	m_pLeftArrowHover = rtti_cast<TUICursorHoverController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("MapScreen"))->GetController("HoverController_LeftArrow")); m_pRightArrowHover = rtti_cast<TUICursorHoverController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("MapScreen"))->GetController("HoverController_RightArrow")); m_pObjectivesHover = rtti_cast<TUICursorHoverController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("MapScreen"))->GetController("ObjectivesHover")); m_pZoomHover = rtti_cast<TUICursorHoverController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("MapScreen"))->GetController("ZoomHover")); unsigned char inputStream = static_cast<unsigned char>(GetSilentHillScriptInterface()->GetPlayerInputStream()); static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IgnoreCommandUntilRelease(inputStream, COMMAND_UI_STICK_LEFT, true); static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IgnoreCommandUntilRelease(inputStream, COMMAND_UI_STICK_RIGHT, true);
}
void _UI::TUIMapScript::Deactivate() // FUNCTION: SHH 0x10d9ae10
{
	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("MapScreen"))->GetController("SwitchToHUD"));

	if (pController)
		pController->Trigger(0);

	if (GetSilentHillScriptInterface()->ObjectiveList_IsActive())
		GetSilentHillScriptInterface()->ObjectiveList_Deactivate();



	m_bActive = false;
	if (m_pCurrentMapScreenItem)
		m_pCurrentMapScreenItem->SetVisible(false);
	m_pCurrentMapScreenItem = NULL;
}
// Shows the "no maps" text while the player has not unlocked any map.
void _UI::TUIMapScript::UpdateNoMapsText() // FUNCTION: SHH 0x10d9af10
{
	TUITextScreenItem* pTextScreenItem = rtti_cast<TUITextScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("MapScreen"))->GetScreenItem("NoMapsText"));

	if (pTextScreenItem)
	{
		if (m_dMapList.Length() <= 0)
			pTextScreenItem->SetVisible(true);
		else
			pTextScreenItem->SetVisible(false);
	}
}
// Shows the "no current map" text while no map is selected, because the area has none.
void _UI::TUIMapScript::UpdateNoCurrentMapText() // FUNCTION: SHH 0x10d9afe0
{
	TUITextScreenItem* pTextScreenItem = rtti_cast<TUITextScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("MapScreen"))->GetScreenItem("NoCurrentMapText"));

	if (pTextScreenItem)
	{
		if (m_currentIndex == -1)
			pTextScreenItem->SetVisible(true);
		else
			pTextScreenItem->SetVisible(false);
	}
}
// Shows the page arrows when there are at least two maps and the view is not zoomed in.
void _UI::TUIMapScript::UpdateNavigationArrows() // FUNCTION: SHH 0x10d9b0b0
{
	TUIScreenItem* pLeftArrow = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("MapScreen"))->GetScreenItem("Map_LeftArrow"));
	TUIScreenItem* pRightArrow = rtti_cast<TUIScreenItem>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("MapScreen"))->GetScreenItem("Map_RightArrow"));

	if (!pLeftArrow || !pRightArrow)
		return;

	if (m_dMapList.Length() > 1 && !IsZoomedIn())
	{
		pLeftArrow->SetVisible(true);
		pRightArrow->SetVisible(true);
	}
	else
	{
		pLeftArrow->SetVisible(false);
		pRightArrow->SetVisible(false);
	}
}
// Switches between zoomed in and out. With the mouse, the cursor is hidden while zoomed in.
void _UI::TUIMapScript::ToggleZoomIn() // FUNCTION: SHH 0x10d9b220
{
	if (m_bZoomedIn == true) m_bZoomedIn = false; else m_bZoomedIn = true;

	if (!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
		if (m_bZoomedIn) IUIManager::Instance()->DisableCursor(); else IUIManager::Instance()->EnableCursor();
}
// Finds the object in the level that describes the map with this name, or returns NULL if there is none.
ICurrentMap* _UI::TUIMapScript::FindMapInLevel(const TIDString& mapName) // FUNCTION: SHH 0x10d9b2a0
{
	TArray<IObject *> dObjectList;
	TGO::List_GetNearObject(dObjectList, TProximity(), ICurrentMap::GetClassScriptDef(), true, (unsigned int)-1, false);

	for (int i = 0; i < dObjectList.Length(); ++i)
	{
		ICurrentMap* pCurrentMap = rtti_cast<ICurrentMap>(dObjectList[i]);

		if (pCurrentMap)
		{
			if (pCurrentMap->GetMapName() == mapName)
				return pCurrentMap;
		}
	}

	return NULL;
}
// Shows the selected map at the current zoom, streams it in, and places its notes and the player arrow.
void _UI::TUIMapScript::UpdateCurrentMap() // FUNCTION: SHH 0x10d9b480
{
	if (m_pCurrentMapScreenItem)
		m_pCurrentMapScreenItem->SetVisible(false);

	if (m_dMapList.Length() <= 0)
		return;

	if (m_currentIndex < 0)
		return;

	TIDString mapName = m_dMapList[m_currentIndex].GetMapName();

	m_pCurrentMapScreenItem = rtti_cast<TUIMeshScreenItem>(GetSilentHillScriptInterface()->GetManager()->GetScreenList()->GetCurrentScreen()->GetScreenItem(mapName));
	m_pCurrentMapEntity = FindMapInLevel(mapName);

	if (!m_pCurrentMapScreenItem)
		return;

	m_pCurrentMapScreenItem->SetVisible(true);

	ClearNotationList();

	SetupNotationList();

	UpdateNotationList(0.0f);
	UpdatePlayerArrow(0.0f);

	TUIControllerStreamGroup* pStreamGroup = m_pCurrentMapScreenItem->GetStreamGroup();

	if (pStreamGroup)
		pStreamGroup->Trigger(0);

	if (IsZoomedIn())
		m_pCurrentMapScreenItem->SetBaseZCoordinate(m_dMapList[m_currentIndex].GetZoomMapDepth());
	else
	{
		m_pCurrentMapScreenItem->SetBaseXCoordinate(640.0f);


		if (m_pCurrentMapScreenItem->GetName() == TIDStringLiteral("M10B_Town_Map"))
			m_pCurrentMapScreenItem->SetBaseYCoordinate(225.0f);
		else
			m_pCurrentMapScreenItem->SetBaseYCoordinate(360.0f);

		m_pCurrentMapScreenItem->SetBaseZCoordinate(m_dMapList[m_currentIndex].GetNormalMapDepth());
	}


	m_pCurrentMapScreenItem->UpdateMesh(0.0f);
}
// Returns the attachment that marks the upper left corner of the map, or NULL. Needs a map to be shown.
TGMAttachment* _UI::TUIMapScript::GetUpperLeftCorner() const // FUNCTION: SHH 0x10d9b850
{
	return m_pCurrentMapScreenItem->GetAttachment(TIDStringLiteral("ATT_UpperLeftCorner"));
}
// Returns the attachment that marks the lower right corner of the map, or NULL. Needs a map to be shown.
TGMAttachment* _UI::TUIMapScript::GetLowerRightCorner() const // FUNCTION: SHH 0x10d9b8e0
{
	return m_pCurrentMapScreenItem->GetAttachment(TIDStringLiteral("ATT_LowerRightCorner"));
}
// Returns the width of the shown map between its corner attachments, or 0 if one is missing.
float _UI::TUIMapScript::GetMapWidth() const // FUNCTION: SHH 0x10d9b970
{
	TGMAttachment* pUpperLeft = GetUpperLeftCorner();
	TGMAttachment* pLowerRight = GetLowerRightCorner();

	if (!pUpperLeft)
		return 0.0f;

	if (!pLowerRight)
		return 0.0f;

	TVector upperLeft = pUpperLeft->GetWorld().GetTranslation();
	TVector lowerRight = pLowerRight->GetWorld().GetTranslation();

	return MathAbs(upperLeft.x - lowerRight.x);
}
// Returns the height of the shown map between its corner attachments, or 0 if one is missing.
float _UI::TUIMapScript::GetMapHeight() const // FUNCTION: SHH 0x10d9bad0
{
	TGMAttachment* pUpperLeft = GetUpperLeftCorner();
	TGMAttachment* pLowerRight = GetLowerRightCorner();

	if (!pUpperLeft)
		return 0.0f;

	if (!pLowerRight)
		return 0.0f;

	TVector upperLeft = pUpperLeft->GetWorld().GetTranslation();
	TVector lowerRight = pLowerRight->GetWorld().GetTranslation();

	return MathAbs(upperLeft.y - lowerRight.y);
}
// Moves and turns the arrow to match the player. Only the map of the current area has an arrow.
void _UI::TUIMapScript::UpdatePlayerArrow(float elapsed) // FUNCTION: SHH 0x10d9bc30
{
	if (m_pCurrentMapEntity != ICurrentMap::GetCurrentMap())
		return;

	TVector worldSpacePosition;
	float rotation;

	if (!GetObjectPosition(TGO::GetPlayer(), worldSpacePosition))
		return;

	if (!GetObjectRotation(TGO::GetPlayer(), TVector(0.0f, 0.0f, -1.0f), rotation))
		return;



	worldSpacePosition.z -= 0.01f;
	m_pCurrentMapEntity->GetPlayerArrow()->SetRenderPosition(worldSpacePosition);
	m_pCurrentMapEntity->GetPlayerArrow()->SetRotation(rotation);
	m_pCurrentMapEntity->GetPlayerArrow()->Tick(elapsed);
}
// Works out where an object belongs on the map. Returns false for a map of another level or without corners.
bool _UI::TUIMapScript::GetObjectPosition(IInstancePtr<IObject> pObject, TVector& position) // FUNCTION: SHH 0x10d9be20
{
	if (!m_pCurrentMapEntity)
		return false;

	if (!GetUpperLeftCorner())
		return false;

	if (!GetLowerRightCorner())
		return false;

	TVector2 ratio;
	m_pCurrentMapEntity->GetObjectRatio(pObject, ratio);

	float mapWidth = GetMapWidth();
	float mapHeight = GetMapHeight();
	TVector upperLeft = GetUpperLeftCorner()->GetWorld().GetTranslation();
	float scaledWidth = mapWidth * (1.0f / GetUpperLeftCorner()->GetScale());
	float scaledHeight = mapHeight * (1.0f / GetUpperLeftCorner()->GetScale());
	if (IsMapHorizontal())
	{
		upperLeft.x += (scaledWidth - mapWidth) * 0.5f; upperLeft.y += (scaledHeight - mapHeight) * 0.5f;
		position.x = upperLeft.x - scaledWidth * ratio.y; position.y = upperLeft.y - scaledHeight * ratio.x;
		position.z = upperLeft.z - 0.01f;
	}
	else
	{
		upperLeft.x -= (scaledWidth - mapWidth) * 0.5f; upperLeft.y += (scaledHeight - mapHeight) * 0.5f;
		position.x = upperLeft.x + scaledWidth * ratio.x; position.y = upperLeft.y - scaledHeight * ratio.y;
		position.z = upperLeft.z - 0.01f;
	}
	return true;
}
// Works out the angle in degrees of an object's marker on the map. Returns false for a map of another level.
bool _UI::TUIMapScript::GetObjectRotation(IInstancePtr<IObject> pObject, const TVector& initialOrientation, float& rotation) // FUNCTION: SHH 0x10d9c200
{
	if (!m_pCurrentMapEntity)
		return false;

	m_pCurrentMapEntity->GetObjectRotation(pObject, initialOrientation, rotation);

	if (IsMapHorizontal())
	{
		rotation += 90.0f;
	}

	return true;
}
// Selects the next map, wrapping round. Returns false with fewer than two maps or while one is loading.
bool _UI::TUIMapScript::IncrementCurrentIndex() // FUNCTION: SHH 0x10d9c2b0
{
	if (m_dMapList.Length() <= 1)
		return false;

	if (m_pCurrentMapScreenItem && !m_pCurrentMapScreenItem->IsLoaded())
		return false;

	if (!m_bRenderedLastFrame && m_currentIndex != -1)
		return false;

	++m_currentIndex;

	if (m_currentIndex == m_dMapList.Length())
		m_currentIndex = 0;

	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("MapScreen"))->GetController("IncrementMap"));

	if (pController)
		pController->Trigger(0);

	return true;
}
// Selects the previous map, wrapping round. Returns false with fewer than two maps or while one is loading.
bool _UI::TUIMapScript::DecrementCurrentIndex() // FUNCTION: SHH 0x10d9c3f0
{
	if (m_dMapList.Length() <= 1)
		return false;

	if (m_pCurrentMapScreenItem && !m_pCurrentMapScreenItem->IsLoaded())
		return false;

	if (!m_bRenderedLastFrame && m_currentIndex != -1)
		return false;

	--m_currentIndex;

	if (m_currentIndex < 0)
		m_currentIndex = m_dMapList.Length() - 1;

	TUIController* pController = rtti_cast<TUIController>(GetScriptInterface()->GetManager()->GetScreenList()->GetScreen(TIDStringLiteral("MapScreen"))->GetController("DecrementMap"));

	if (pController)
		pController->Trigger(0);

	return true;
}
// Puts each note of the shown map in place. Turns models the way their object faces, but not texts.
void _UI::TUIMapScript::UpdateNotationList(float elapsed) // FUNCTION: SHH 0x10d9c530
{
	for (int i = 0; i < m_dNotationList.Length(); ++i)
	{
		TVector worldSpacePosition;
		float rotation;

		if (!GetObjectPosition(m_dNotationList[i], worldSpacePosition))
			continue;

		if (!GetObjectRotation(m_dNotationList[i], TVector(0.0f, 0.0f, -1.0f), rotation))
			continue;

		m_dNotationList[i]->GetMapNotation()->SetRenderPosition(worldSpacePosition);
		m_dNotationList[i]->GetMapNotation()->SetRotation(rotation);
		m_dNotationList[i]->GetMapNotation()->Tick(elapsed);
	}
}
// Returns the pause between two page turns, a quarter of a second.
float _UI::TUIMapScript::GetTimeCountdown() const // FUNCTION: SHH 0x10d9c7e0
{
	return 0.25f;
}








// FUNCTION: SHH 0x10d9d6c0 ??0?$TArray@PAUIMapNotation@@@@QAE@XZ
// FUNCTION: SHH 0x10d9d740 ??1?$TArray@PAUIMapNotation@@@@UAE@XZ
// FUNCTION: SHH 0x10d9d830 ?Clear@?$TArray@PAUIMapNotation@@@@QAEXXZ
// FUNCTION: SHH 0x10d9d8b0 ?OnHeapSwitch@?$TArray@PAUIMapNotation@@@@UAEXXZ
// FUNCTION: SHH 0x10d9d8f0 ?OnHeapReset@?$TArray@PAUIMapNotation@@@@UAEXXZ
// FUNCTION: SHH 0x10d9d9b0 ?Add@?$TArray@PAUIMapNotation@@@@QAEHABQAUIMapNotation@@@Z
// FUNCTION: SHH 0x10d9dbf0 ??_E?$TArray@PAUIMapNotation@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10d9dc30 ?At@?$TArray@PAUIMapNotation@@@@QAEAAPAUIMapNotation@@H@Z
// FUNCTION: SHH 0x10d9dd20 ?Expand@?$TArray@PAUIMapNotation@@@@AAEXH@Z
// FUNCTION: SHH 0x10d9ddc0 ?MoveToNewBuffer@?$TArray@PAUIMapNotation@@@@AAEXXZ
// FUNCTION: SHH 0x10d9dee0 ?SetAllocLength@?$TArray@PAUIMapNotation@@@@QAEXH@Z
// FUNCTION: SHH 0x10d9e090 ?Allocate@?$TArray@PAUIMapNotation@@@@CAPAPAUIMapNotation@@H@Z
// FUNCTION: SHH 0x10d9e0e0 ?Erase@?$TArray@PAUIMapNotation@@@@QAEXPAPAUIMapNotation@@0@Z














// FUNCTION: SHH 0x10d9d630 ?Clear@?$TArray@UTSilentHillMap@@@@QAEXXZ

// FUNCTION: SHH 0x10d9db10 ??$rtti_cast@UTUICursorHoverController@_UI@@@@YAPAUTUICursorHoverController@_UI@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10d9db80 ??$rtti_cast@UICurrentMap@@@@YAPAUICurrentMap@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x10d9de70 ??$rtti_cast@UIMapNotation@@@@YAPAUIMapNotation@@PAUTRTTI@@@Z


// FUNCTION: SHH 0x10d9d5f0 ??_GTUIMapScript@_UI@@UAEPAXI@Z
