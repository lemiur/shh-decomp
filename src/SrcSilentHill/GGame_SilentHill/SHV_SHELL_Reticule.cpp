#include "SHV_SHELL_Reticule.h"

#include "../../SrcCore/GCore/GObjects/ICameraControl.h"
#include "GO.h"





















_UI::TUIReticuleScript::TUIReticuleScript(_UI::TUISilentHillScriptInterface* pMasterScript) : Parent(pMasterScript), m_bActive(false), m_bDisabled(false) // FUNCTION: SHH 0x10dc0250
{

}

_UI::TUIReticuleScript::~TUIReticuleScript() // FUNCTION: SHH 0x10dc02d0
{

}

bool _UI::TUIReticuleScript::ShouldReticuleBeActive() const // FUNCTION: SHH 0x10dc0350
{
	return StrICmp(TGO::GetCameraManager()->GetPrimaryCamera()->GetName(), "Precision") == 0;
}

bool _UI::TUIReticuleScript::ShouldOuterCircleBeActive() const // STUB: SHH 0x10dc0390 // Needs the accuracy and precision mode rules.
{
	// Needs the accuracy and precision mode rules.
	return false;









}

float _UI::TUIReticuleScript::GetAccuracy() const // STUB: SHH 0x10dc0410 // Needs the Silent Hill player accuracy accessor.
{
	// Needs the Silent Hill player accuracy accessor.
	return 0.0f;




}

void _UI::TUIReticuleScript::Init() // FUNCTION: SHH 0x10dc0450
{
	SetupReticulePartList();
}


void _UI::TUIReticuleScript::Tick(float elapsed) // STUB: SHH 0x10dc0470 // Needs the UI controller, sizing and visibility logic.
{































}

void _UI::TUIReticuleScript::UpdateReticuleSize() // STUB: SHH 0x10dc0530 // Needs the UI controller, sizing and visibility logic.
{


























}

void _UI::TUIReticuleScript::Activate() // STUB: SHH 0x10dc07e0 // Needs the UI controller, sizing and visibility logic.
{











}

void _UI::TUIReticuleScript::Deactivate() // STUB: SHH 0x10dc0840 // Needs the UI controller, sizing and visibility logic.
{









}

void _UI::TUIReticuleScript::SetColor(const TRGBA& color) // STUB: SHH 0x10dc0890 // Needs the UI controller, sizing and visibility logic.
{





}

void _UI::TUIReticuleScript::SetupReticulePartList() // STUB: SHH 0x10dc0900 // Needs the UI controller, sizing and visibility logic.
{




















































































}

_UI::TUIController* _UI::TUIReticuleScript::GetReticuleTurnOnController() const // STUB: SHH 0x10dc11d0 // Needs the controller lookup by animation name.
{
	// Needs the controller lookup by animation name.
	return 0;

}

_UI::TUIController* _UI::TUIReticuleScript::GetReticuleTurnOffController() const // STUB: SHH 0x10dc1280 // Needs the controller lookup by animation name.
{
	// Needs the controller lookup by animation name.
	return 0;

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10dc18a0 ??_GTUIReticuleScript@_UI@@UAEPAXI@Z
// FUNCTION: SHH 0x10dc18e0 ??0TReticuleData@_UI@@QAE@XZ
// FUNCTION: SHH 0x10dc1900 ??1TReticuleData@_UI@@QAE@XZ
TIDString _UI::TUIReticuleScript::GetScriptName() // FUNCTION: SHH 0x10dc1760
{
	return TIDStringLiteral("ReticuleScript");
}
