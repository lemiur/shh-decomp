// include: c:\slayer\PC\Slayer\standard
#include <TXMLPropertyFormatter.h>
#include "SHV_CamComCockpitHat.h"
#include "StdDynArray.hpp"
#include <TXMLPropertyFormatter.hpp>
#include "InstanceManager.h"
#include "StdColor.h"
#include "StdMathTrig.h"
#include <limits.h>





















TCamComCockpitHat::TCamComCockpitHat() : m_lookLeft(-90.0f), m_lookRight(90.0f), m_lookUp(-90.0f), m_lookDown(90.0f), m_dip(1.0f), m_slideOutWhileLookingDown(0.5f), m_slideInWhileLookingUp(0.5f), m_distAwayFromPlayer(50.0f), m_curLookDeg(0.0f, 0.0f), m_targetLookDeg(0.0f, 0.0f), m_useAltFocusLogic(false), m_curAltFocusVertDeg(0.0f), m_curAltFocusHorzDeg(0.0f), m_smoothHorzVel(0.0f), m_smoothVertVel(0.0f), m_curLookVel(0.0f, 0.0f), m_smoothTime(0.1f) // FUNCTION: SHH 0x10d03d10
{
}

TCamComCockpitHat::~TCamComCockpitHat() // FUNCTION: SHH 0x10d03e90
{
}

void TCamComCockpitHat::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10d03eb0
{
	pScriptDef->Prop_AddFlt("LookLeft", m_lookLeft, (unsigned short)-90, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddFlt("LookRight", m_lookRight, 90, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddFlt("LookUp", m_lookUp, (unsigned short)-90, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddFlt("LookDown", m_lookDown, 90, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddFlt("Dip", m_dip, 1, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddFlt("SlideInWhileLookingUp", m_slideInWhileLookingUp, 1, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddFlt("SlideOutWhileLookingDown", m_slideOutWhileLookingDown, 1, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddFlt("DistAwayFromPlayer", m_distAwayFromPlayer, 50, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddBool("UseAltFocusLogic", m_useAltFocusLogic, 0);
	pScriptDef->Prop_AddFlt("AltFocusHorzDeg", m_altFocusHorzDeg, 0, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddFlt("AltFocusVertDeg", m_altFocusVertDeg, 0, -1.0e38f, 1.0e38f);
	Parent::Prop_Serialize(pScriptDef);
}















void TCamComCockpitHat::XML_Serialize(TXMLPropertyFormatter& formatter) // FUNCTION: SHH 0x10d040c0
{
	formatter.XML_Attr("LookLeft", m_lookLeft);
	formatter.XML_Attr("LookRight", m_lookRight);
	formatter.XML_Attr("LookDown", m_lookDown);
	formatter.XML_Attr("LookUp", m_lookUp);
	formatter.XML_Attr("Dip", m_dip);
	formatter.XML_Attr("SlideInWhileLookingUp", m_slideInWhileLookingUp);
	formatter.XML_Attr("SlideOutWhileLookingDown", m_slideOutWhileLookingDown);
	formatter.XML_Attr("DistAwayFromPlayer", m_distAwayFromPlayer);
	formatter.XML_Attr("UseAltFocusLogic", m_useAltFocusLogic);
	formatter.XML_Attr("AltFocusHorzDeg", m_altFocusHorzDeg);
	formatter.XML_Attr("AltFocusVertDeg", m_altFocusVertDeg);
	formatter.XML_Attr("SmoothTime", m_smoothTime);
	formatter.XML_Element("AltFocusFullLookRightTargetPos", m_altFocusFullLookRightTargetPos, 0, "id");
	formatter.XML_Element("AltFocusFullLookLeftTargetPos", m_altFocusFullLookLeftTargetPos, 0, "id");
}


















void TCamComCockpitHat::Init(ICameraControl* pOwner) // FUNCTION: SHH 0x10d04200
{
	Parent::Init(pOwner);
}

void TCamComCockpitHat::Trigger() // FUNCTION: SHH 0x10d04220
{
}


void TCamComCockpitHat::UnTrigger() // FUNCTION: SHH 0x10d04230
{
}

// STUB: SHH 0x10d04240 ?ModifyCameraData@TCamComCockpitHat@@UAEXAAUTCamData@@AAUTControlInput@@_N@Z // Camera update control flow and engine calls need reconstruction.



































































































void TCamComCockpitHat::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10d04c20
{
	dStrings.Add(TColorString(g_colorCyan, "    << COCKPIT HAT >>"));
	dStrings.Add(TColorString(g_colorWhite, *TString("      Look left/right/up/down: %.1f/%.1f/%.1f/%.1f", m_lookLeft, m_lookRight, m_lookUp, m_lookDown)));
	dStrings.Add(TColorString(g_colorWhite, *TString("      Current look horz/vert: %.1f/%.1f", m_curLookDeg.x, m_curLookDeg.y)));
	dStrings.Add(TColorString(g_colorWhite, *TString("      Target  look horz/vert: %.1f/%.1f", m_targetLookDeg.x, m_targetLookDeg.y)));
	dStrings.Add(TColorString(g_colorWhite, *TString("      Slide in/out factor during look up/down: %.2f/%.2f", m_slideInWhileLookingUp, m_slideOutWhileLookingDown)));
	dStrings.Add(TColorString(g_colorWhite, *TString("      Dip up/down factor during look up/down: %.1f", m_dip)));
	dStrings.Add(TColorString(g_colorWhite, *TString("      use alt focus logic: %d", m_useAltFocusLogic)));
	dStrings.Add(TColorString(g_colorWhite, *TString("      max alt focus degrees horz/vert: %.3f/%.3f", m_altFocusHorzDeg, m_altFocusVertDeg)));
	dStrings.Add(TColorString(g_colorWhite, *TString("      cur alt focus degrees horz/vert: %.3f/%.3f", m_curAltFocusHorzDeg * 57.29578f, m_curAltFocusVertDeg * 57.29578f)));
	dStrings.Add(TColorString(g_colorWhite, *TString("      smooth time: %.3f seconds", m_smoothTime)));
}


















// FUNCTION: SHH 0x10d05f90 ??_GTCamComCockpitHat@@UAEPAXI@Z // Body requires reconstruction. 

// STUB: SHH 0x10d05fd0 ??$Smooth@UTVector2@@@@YA?AUTVector2@@ABU0@0AAU0@MM@Z // Not emitted by the reconstructed callers.

// FUNCTION: SHH 0x10d05680 static ValidateName
