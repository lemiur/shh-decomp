// include: c:\slayer\PC
#include "Slayer\standard\TXMLPropertyFormatter.h"
#include "SHV_CamComCockpitHat.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "InstanceManager.h"
#include "StdColor.h"
#include "StdMathTrig.h"
#include <limits.h>
#undef GetObject
#include "GO.h"
#include "ICharacter.h"
#include "CameraTools.h"
#include "StdMathInclude.h"
#include "./PC/StdMathMatrix_pc.hpp"
#include "CameraPriorityNames.h"
#include "CameraDebugModes.h"
#include "XMLHeader.h"
#include "SHV_CharClassNames.h"
#include "VariableOperationNames.h"








// Starts looking straight ahead, 50 units from the player, with limits of 90 degrees in every direction.
TCamComCockpitHat::TCamComCockpitHat() : m_lookLeft(-90.0f), m_lookRight(90.0f), m_lookUp(-90.0f), m_lookDown(90.0f), m_dip(1.0f), m_slideOutWhileLookingDown(0.5f), m_slideInWhileLookingUp(0.5f), m_distAwayFromPlayer(50.0f), m_curLookDeg(0.0f, 0.0f), m_targetLookDeg(0.0f, 0.0f), m_useAltFocusLogic(false), m_curAltFocusVertDeg(0.0f), m_curAltFocusHorzDeg(0.0f), m_smoothHorzVel(0.0f), m_smoothVertVel(0.0f), m_curLookVel(0.0f, 0.0f), m_smoothTime(0.1f) // FUNCTION: SHH 0x10d03d10
{
}
// Has nothing to release beyond the base component.
TCamComCockpitHat::~TCamComCockpitHat() // FUNCTION: SHH 0x10d03e90
{
}
// Exposes the look limits, the dip, slide and distance settings, and the alternative focus.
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













// Reads the look limits, the dip, slide and distance settings, the smoothing time, and the alternative focus
// with its camera positions for a full look to the left and right.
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

















// Adds nothing to the setup of the base component.
void TCamComCockpitHat::Init(ICameraControl* pOwner) // FUNCTION: SHH 0x10d04200
{
	Parent::Init(pOwner);
}
// Does nothing: the look angles are kept from the last use.
void TCamComCockpitHat::Trigger() // FUNCTION: SHH 0x10d04220
{
}

// Does nothing.
void TCamComCockpitHat::UnTrigger() // FUNCTION: SHH 0x10d04230
{
}
// Swings the camera around the player with the look stick, and dips and slides it for a look up or down.
void TCamComCockpitHat::ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime) // FUNCTION: SHH 0x10d04240
{
	m_targetLookDeg.x = (input.m_rotInput.x > 0.0) ? input.m_rotInput.x * m_lookRight : -input.m_rotInput.x * m_lookLeft;
	m_targetLookDeg.y = (input.m_rotInput.y > 0.0) ? input.m_rotInput.y * m_lookDown : -input.m_rotInput.y * m_lookUp;

	m_curLookDeg = Smooth(m_curLookDeg, m_targetLookDeg, m_curLookVel, m_smoothTime, modified.m_elapsed);

	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	TMatrix4 playerMtx = pPlayer->Mtx_GetWorld();

	TVector newPos;
	newPos.x = cosf(m_curLookDeg.x * 0.017453292f - 1.5707964f) * m_distAwayFromPlayer;
	newPos.z = sinf(m_curLookDeg.x * 0.017453292f - 1.5707964f) * m_distAwayFromPlayer;
	newPos.y = 0.0f;

	TVector offset = modified.m_foc - modified.m_pos;
	TVector offset2(0.0f, offset.y, offset.LengthHoriz());
	SpinViewAroundX(m_curLookDeg.y * 0.017453292f, offset2);

	TMatrix4 playerPlusCamPosMtx(playerMtx);
	playerPlusCamPosMtx.rl = modified.m_pos;
	playerPlusCamPosMtx.rl += playerMtx.rz * m_distAwayFromPlayer;

	TVector newPosWorld;
	Matrix4Transform(&newPosWorld, &playerPlusCamPosMtx, &newPos);
	newPosWorld.y = modified.m_pos.y;
	modified.m_pos = newPosWorld;

	if (m_useAltFocusLogic)
	{
		float horzDegNeg1to1 = (m_curLookDeg.x < 0.0) ? -(m_curLookDeg.x / m_lookLeft) : (m_curLookDeg.x / m_lookRight);
		TVector posToFoc = modified.m_foc - modified.m_pos;
		float newHorz = m_altFocusHorzDeg * 0.017453292f * horzDegNeg1to1;
		float newVert = m_altFocusVertDeg * 0.017453292f * horzDegNeg1to1;

		m_curAltFocusHorzDeg = Smooth(m_curAltFocusHorzDeg, newHorz, m_smoothHorzVel, m_smoothTime, modified.m_elapsed);
		m_curAltFocusVertDeg = Smooth(m_curAltFocusVertDeg, newVert, m_smoothVertVel, m_smoothTime, modified.m_elapsed);

		TRotator rot(0.0f, m_curAltFocusHorzDeg, 0.0f);
		TMatrix3 mtx; mtx = rot.ToMatrix3(1, 2, 3);
		TVector rotPosToFoc;
		Matrix3Transform(&rotPosToFoc, &mtx, &posToFoc);
		modified.m_foc = modified.m_pos + rotPosToFoc;

		float alpha = (horzDegNeg1to1 < 0.0) ? -horzDegNeg1to1 : horzDegNeg1to1;
		TMatrix4 invPlayerMtx;
		Matrix4Inverse(&invPlayerMtx, &playerMtx);
		TVector noLookTargetPos = invPlayerMtx * modified.m_pos;

		TVector interpPos;
		if (horzDegNeg1to1 < 0.0)
		{
			interpPos = m_altFocusFullLookLeftTargetPos * alpha + noLookTargetPos * (1.0f - alpha);
		}
		else
		{
			interpPos = m_altFocusFullLookRightTargetPos * alpha + noLookTargetPos * (1.0f - alpha);
		}

		TVector interpPosWorld;
		Matrix4TransformList(&interpPosWorld, &playerMtx, &interpPos, 1, sizeof(TVector));
		modified.m_pos = interpPosWorld;
	}
	else
	{
		modified.m_foc = playerMtx.rl;
		modified.m_foc.y = modified.m_pos.y + offset2.y;
	}

	float camToFloor = modified.m_pos.y - playerMtx.rl.y;
	modified.m_pos.y += camToFloor * (m_curLookDeg.y / 90.0f) * m_dip;

	TVector camToPlayer = playerMtx.rl - modified.m_pos;
	camToPlayer.y = 0.0f;
	modified.m_pos += camToPlayer * (m_curLookDeg.y / 90.0) * ((m_curLookDeg.y < 0.0) ? -m_slideInWhileLookingUp : m_slideOutWhileLookingDown);
}






















// Adds the look limits, the present and wanted look angles, and the slide, dip, alternative focus and smoothing
// settings to the debug text.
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

// FUNCTION: SHH 0x10d05fd0 ??$Smooth@UTVector2@@@@YA?AUTVector2@@ABU0@0AAU0@MM@Z

// FUNCTION: SHH 0x10d05680 static ValidateName
