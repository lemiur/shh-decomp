#include "StdDynArray.hpp"
#include "SHV_MapSystem.h"
#include "../../SrcCore/GCore/UIControllers.h"
#include "StdRTTI.h"
struct TRTTI;
#include "../../SrcCore/GCore/UIScreenItems.h"
#include "SHV_SHELL_Map.h"
#include "../../SrcCore/GCore/IUIManager.h"
#include "../../SrcCore/GCore/MouseCursor.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../SrcCore/GMesh/GMAttachment.h"
#include "StdMathTrig.h"




























_UI::TUIMapScript::TUIMapScript(TUISilentHillScriptInterface* pMasterScript) // FUNCTION: SHH 0x10d99530
	: TUISilentHillScript(pMasterScript), m_pCurrentMapScreenItem(0), m_bZoomedIn(false), m_bActive(false), m_bRenderedLastFrame(false)
{
}

_UI::TUIMapScript::~TUIMapScript() // FUNCTION: SHH 0x10d995c0
{
}


void _UI::TUIMapScript::Init() // FUNCTION: SHH 0x10d99640
{
}


void _UI::TUIMapScript::OnMapUnload() // FUNCTION: SHH 0x10d99650
{
	if (IsActive())
		Deactivate();
}



bool _UI::TUIMapScript::Call(TIDString) // FUNCTION: SHH 0x10d99680
{
	Activate();
	return true;
}


void _UI::TUIMapScript::Tick(float elapsed) // STUB: SHH 0x10d996e0
{
	// statement

	// statement

	// statement


	// statement


	// statement


	// statement


	// statement


	// statement


	// statement


	// statement


	// statement


	// statement


	// statement


	// statement

	// statement


	// statement


	// statement


	// statement


	// statement


	// statement

	// statement


	// statement

	// statement

	// statement
	// statement






	// statement

	// statement
	// statement
	// statement
	// statement

	// statement


	// statement


	// statement

	// statement
	// statement


	// statement

	// statement
	// statement
	// statement


	// statement




	// statement


	// statement

	// statement


	// statement

	// statement


	// statement

	// statement


	// statement

	// statement


	// statement
	// statement

	// statement

	// statement

	// statement

	// statement


	// statement



	// statement

	// statement
	// statement



	// statement



	// statement

	// statement
	// statement




	// statement



	// statement

	// statement
	// statement
}

void _UI::TUIMapScript::Render() // STUB: SHH 0x10d9a500
{
	// statement

	// statement



	// statement


	// statement


	// statement

	// statement



	// statement


	// statement

	// statement
	// statement


	// statement
	// statement
}


bool _UI::TUIMapScript::IsMapHorizontal() const // FUNCTION: SHH 0x10d9a640
{
	if (!m_pCurrentMapScreenItem)
		return false;

	if (m_pCurrentMapScreenItem->GetZRotation() == 0.0)
		return true;
	return false;
}

void _UI::TUIMapScript::ClearNotationList() // FUNCTION: SHH 0x10d9a690
{
	m_dNotationList.Clear();
}

void _UI::TUIMapScript::ClearMapList() // FUNCTION: SHH 0x10d9a6b0
{
	m_dMapList.Clear();
}

void _UI::TUIMapScript::SetupNotationList() // STUB: SHH 0x10d9a6d0
{
	// statement


	// statement
	// statement

	// statement

	// statement
	// statement

}

void _UI::TUIMapScript::SetupMapList() // STUB: SHH 0x10d9a7d0
{
	// statement
	// statement

	// statement

	// statement


	// statement

}

void _UI::TUIMapScript::Activate() // STUB: SHH 0x10d9a890
{
	// statement

	// statement
	// statement




	// statement

	// statement


	// statement

	// statement



	// statement

	// statement
	// statement


	// statement

	// statement


	// statement
	// statement
	// statement
	// statement
}

void _UI::TUIMapScript::Deactivate() // STUB: SHH 0x10d9ae10
{
	// statement

	// statement
	// statement

	// statement
	// statement



	// statement
	// statement

	// statement
}

void _UI::TUIMapScript::UpdateNoMapsText() // STUB: SHH 0x10d9af10
{
	// statement

	// statement

	// statement
	// statement

	// statement

}

void _UI::TUIMapScript::UpdateNoCurrentMapText() // STUB: SHH 0x10d9afe0
{
	// statement

	// statement

	// statement
	// statement

	// statement

}

void _UI::TUIMapScript::UpdateNavigationArrows() // STUB: SHH 0x10d9b0b0
{
	// statement
	// statement

	// statement


	// statement

	// statement
	// statement



	// statement
	// statement

}

void _UI::TUIMapScript::ToggleZoomIn() // FUNCTION: SHH 0x10d9b220
{
	if (m_bZoomedIn == true) m_bZoomedIn = false; else m_bZoomedIn = true;

	if (!static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream) || static_cast<IMouseCursor*>(IMouseCursor::GetSingleton())->IsCursorEnabled())
		if (m_bZoomedIn) IUIManager::Instance()->DisableCursor(); else IUIManager::Instance()->EnableCursor();
}

ICurrentMap* _UI::TUIMapScript::FindMapInLevel(const TIDString& mapName) // STUB: SHH 0x10d9b2a0
{
	// statement
	// statement

	// statement

	// statement

	// statement

	// statement
	// statement



	return 0;
}

void _UI::TUIMapScript::UpdateCurrentMap() // STUB: SHH 0x10d9b480
{
	// statement
	// statement

	// statement


	// statement


	// statement

	// statement
	// statement

	// statement
	// statement

	// statement

	// statement

	// statement

	// statement
	// statement

	// statement

	// statement
	// statement

	// statement
	// statement
	// statement

	// statement


	// statement
	// statement
	// statement
	// statement

	// statement



	// statement
}

TGMAttachment* _UI::TUIMapScript::GetUpperLeftCorner() const // FUNCTION: SHH 0x10d9b850
{
	return m_pCurrentMapScreenItem->GetAttachment(TIDStringLiteral("ATT_UpperLeftCorner"));
}

TGMAttachment* _UI::TUIMapScript::GetLowerRightCorner() const // FUNCTION: SHH 0x10d9b8e0
{
	return m_pCurrentMapScreenItem->GetAttachment(TIDStringLiteral("ATT_LowerRightCorner"));
}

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

void _UI::TUIMapScript::UpdatePlayerArrow(float elapsed) // STUB: SHH 0x10d9bc30
{
	// statement





	// statement


	// statement





	// statement

	// statement
}

bool _UI::TUIMapScript::GetObjectPosition(IInstancePtr<IObject>, TVector&) // STUB: SHH 0x10d9be20
{
	// statement
	// statement

	// statement
	// statement

	// statement
	// statement


	// statement

	// statement
	// statement
	// statement

	// statement



	// statement

	// statement



	// statement


	return false;
}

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

bool _UI::TUIMapScript::IncrementCurrentIndex() // STUB: SHH 0x10d9c2b0
{
	// statement
	// statement

	// statement
	// statement

	// statement
	// statement

	// statement

	// statement
	// statement

	// statement

	// statement
	// statement

	return false;
}

bool _UI::TUIMapScript::DecrementCurrentIndex() // STUB: SHH 0x10d9c3f0
{
	// statement
	// statement

	// statement
	// statement

	// statement
	// statement

	// statement

	// statement
	// statement

	// statement

	// statement
	// statement

	return false;
}

void _UI::TUIMapScript::UpdateNotationList(float elapsed) // STUB: SHH 0x10d9c530
{
	// statement




	// statement


	// statement


	// statement
	// statement
	// statement

}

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

template TArray<IMapNotation*>::TArray();
template TArray<IMapNotation*>::~TArray();
template void TArray<IMapNotation*>::Clear();
template void TArray<IMapNotation*>::OnHeapSwitch();
template void TArray<IMapNotation*>::OnHeapReset();
template int TArray<IMapNotation*>::Add(IMapNotation* const&);
template IMapNotation*& TArray<IMapNotation*>::At(int);
template void TArray<IMapNotation*>::Expand(int);
template void TArray<IMapNotation*>::MoveToNewBuffer();
template void TArray<IMapNotation*>::SetAllocLength(int);
template IMapNotation** TArray<IMapNotation*>::Allocate(int);
template void TArray<IMapNotation*>::Erase(IMapNotation**, IMapNotation**);

// FUNCTION: SHH 0x10d9d630 ?Clear@?$TArray@UTSilentHillMap@@@@QAEXXZ
template void TArray<TSilentHillMap>::Clear();
// FUNCTION: SHH 0x10d9db10 ??$rtti_cast@UTUICursorHoverController@_UI@@@@YAPAUTUICursorHoverController@_UI@@PAUTRTTI@@@Z
template _UI::TUICursorHoverController* rtti_cast<_UI::TUICursorHoverController>(TRTTI*);
// FUNCTION: SHH 0x10d9db80 ??$rtti_cast@UICurrentMap@@@@YAPAUICurrentMap@@PAUTRTTI@@@Z
template ICurrentMap* rtti_cast<ICurrentMap>(TRTTI*);
// FUNCTION: SHH 0x10d9de70 ??$rtti_cast@UIMapNotation@@@@YAPAUIMapNotation@@PAUTRTTI@@@Z
template IMapNotation* rtti_cast<IMapNotation>(TRTTI*);

// FUNCTION: SHH 0x10d9d5f0 ??_GTUIMapScript@_UI@@UAEPAXI@Z
