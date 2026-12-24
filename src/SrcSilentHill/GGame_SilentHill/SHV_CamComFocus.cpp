#include <Slayer\standard\TXMLPropertyFormatter.h>
#include "SHV_CamComFocus.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "InstanceManager.h"
// include: c:\slayer\PC
#include <limits.h>
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#include "GO.h"
#include "ICharacter.h"
#include "CameraTools.h"
#include "CameraPriorityNames.h"
#include "CameraDebugModes.h"
#include "XMLHeader.h"
#include "SHV_CharClassNames.h"
#include "VariableOperationNames.h"
// Starts with the same follow speed on all three axes: 5 times the distance, but at least 85 units per second.
TCamComFocus::TCamComFocus() : m_FocusXUpdateRateScale(5.0f), m_FocusXUpdateRateMinimum(85.0f), m_FocusYUpdateRateScale(5.0f), m_FocusYUpdateRateMinimum(85.0f), m_FocusZUpdateRateScale(5.0f), m_FocusZUpdateRateMinimum(85.0f) // FUNCTION: SHH 0x10d23bd0
{
}












// Nothing to release beyond the members.
TCamComFocus::~TCamComFocus() // FUNCTION: SHH 0x10d23ca0
{
}



// Exposes the object to focus on, and for each axis how fast the view follows it: a factor for the distance and
// a minimum speed.
void TCamComFocus::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10d23cd0
{

	pScriptDef->Prop_AddGrp_("Focus Object", m_Focus, 0, __FILE__, __LINE__)->SetHelpText("A focal object.");
	pScriptDef->Prop_AddFlt("FocusXUpdateRateScale", m_FocusXUpdateRateScale, 0, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddFlt("FocusXUpdateRateMinimum", m_FocusXUpdateRateMinimum, 0, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddFlt("FocusYUpdateRateScale", m_FocusYUpdateRateScale, 0, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddFlt("FocusYUpdateRateMinimum", m_FocusYUpdateRateMinimum, 0, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddFlt("FocusZUpdateRateScale", m_FocusZUpdateRateScale, 0, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddFlt("FocusZUpdateRateMinimum", m_FocusZUpdateRateMinimum, 0, -1.0e38f, 1.0e38f);
	Parent::Prop_Serialize(pScriptDef);
}







// Reads or writes the focus and its follow speeds. A focus object other than the player is not stored.
void TCamComFocus::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d23e90
{
	f.XML_Element("Focus", m_Focus);
	f.XML_Attr("FocusXUpdateRateScale", m_FocusXUpdateRateScale);
	f.XML_Attr("FocusXUpdateRateMinimum", m_FocusXUpdateRateMinimum);
	f.XML_Attr("FocusYUpdateRateScale", m_FocusYUpdateRateScale);
	f.XML_Attr("FocusYUpdateRateMinimum", m_FocusYUpdateRateMinimum);
	f.XML_Attr("FocusZUpdateRateScale", m_FocusZUpdateRateScale);
	f.XML_Attr("FocusZUpdateRateMinimum", m_FocusZUpdateRateMinimum);
}









// Looks up the focus object and starts with the view directly on it.
void TCamComFocus::Init(ICameraControl* pOwner) // FUNCTION: SHH 0x10d23f50
{
	Parent::Init(pOwner);

	m_Focus.Init();
	m_Focus.Update(0);
	m_Focus.GetFocalPoint(m_FocusPoint);
}




// Puts the view directly on the focus object, without a glide.
void TCamComFocus::Trigger() // FUNCTION: SHH 0x10d23fb0
{
	m_Focus.Update(0);
	m_Focus.GetFocalPoint(m_FocusPoint);
}



// Continues from the point the camera looks at now, so that the view glides to the focus object from there. The
// reset time is ignored.
void TCamComFocus::Reset(TCamData& camData, float resetTime) // FUNCTION: SHH 0x10d23ff0
{
	m_FocusPoint = camData.m_foc;
}


// Moves the point the camera looks at towards the focus object. The further away the object is, the faster the
// view follows. If the object is a character that rides on a parent, the parent's movement is added to the
// speed.
void TCamComFocus::ModifyCameraData(TCamData& modified, TControlInput& input, bool bFirstTime) // FUNCTION: SHH 0x10d24030
{
	float fElapsed = TGO::GetElapsedTimeThisFrame();
	m_Focus.Update(0);
	TVector vTarget;
	m_Focus.GetFocalPoint(vTarget);
	TVector vDiff = vTarget - m_FocusPoint;
	TVector vRate;
	vRate.x = m_FocusXUpdateRateScale * MAbs(vDiff.x) * fElapsed;
	vRate.y = m_FocusYUpdateRateScale * MAbs(vDiff.y) * fElapsed;
	vRate.z = m_FocusZUpdateRateScale * MAbs(vDiff.z) * fElapsed;
	vRate.x = MClamp(vRate.x, m_FocusXUpdateRateMinimum * fElapsed, 1.0e38f);
	vRate.y = MClamp(vRate.y, m_FocusYUpdateRateMinimum * fElapsed, 1.0e38f);
	vRate.z = MClamp(vRate.z, m_FocusZUpdateRateMinimum * fElapsed, 1.0e38f);
	IObject* pObj = m_Focus.m_point.m_pObject;
	if (m_Focus.m_point.m_bUsePlayer)
		pObj = TGO::GetPlayer();
	if (pObj->Hier_GetParent() && pObj->IsTypeOf(ICharacter::GetRTTI()))
	{
		ICharacter* pChar = static_cast<ICharacter*>(pObj);
		vRate.x += MAbs(pChar->m_parentMovement.x);
		vRate.y += MAbs(pChar->m_parentMovement.y);
		vRate.z += MAbs(pChar->m_parentMovement.z);
	}
	TCameraTools::AddRate(m_FocusPoint, m_FocusPoint, vDiff, vRate);
	modified.m_foc = m_FocusPoint;
}





















// Adds the state of the focus object to the camera's debug text.
void TCamComFocus::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10d245d0
{


	dStrings.Add(TColorString(g_colorCyan, "    << FOCUS >>"));

	TString TempString("      %s", m_Focus.GetDebugString().GetBufPtr());
	dStrings.Add(TColorString(TempString));


}




// Draws a yellow sphere at the focus object, with the radius of the focus.
void TCamComFocus::RenderCameraDebug() // FUNCTION: SHH 0x10d24710
{
	TMatrix4 mat(true);



	m_Focus.GetFocalPoint(mat.rl);
	TRnd3DPrim::Sphere(mat, m_Focus.GetRadius(), g_colorYellow, 8, 8, true, false, -1);



}



// FUNCTION: SHH 0x10d24d30 ??_ETCamComFocus@@UAEPAXI@Z // Body requires reconstruction. 

// FUNCTION: SHH 0x10d24790 static ValidateName
