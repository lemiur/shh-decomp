#include <Slayer\standard\TXMLPropertyFormatter.h>
#include "SHV_CamComFocus.h"
#include "StdDynArray.hpp"
#include <Slayer\standard\TXMLPropertyFormatter.hpp>
#include "InstanceManager.h"
// include: c:\slayer\PC
#include <limits.h>
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"










TCamComFocus::TCamComFocus() : m_FocusXUpdateRateScale(5.0f), m_FocusXUpdateRateMinimum(85.0f), m_FocusYUpdateRateScale(5.0f), m_FocusYUpdateRateMinimum(85.0f), m_FocusZUpdateRateScale(5.0f), m_FocusZUpdateRateMinimum(85.0f) // FUNCTION: SHH 0x10d23bd0
{
}













TCamComFocus::~TCamComFocus() // FUNCTION: SHH 0x10d23ca0
{
}





// STUB: SHH 0x10d23cd0 ?Prop_Serialize@TCamComFocus@@UAEXPAUTScriptDef@@@Z // Property or editor behavior needs reconstruction.



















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










void TCamComFocus::Init(ICameraControl* pOwner) // FUNCTION: SHH 0x10d23f50
{
	Parent::Init(pOwner);

	m_Focus.Init();
	m_Focus.Update(0);
	m_Focus.GetFocalPoint(m_FocusPoint);
}





void TCamComFocus::Trigger() // FUNCTION: SHH 0x10d23fb0
{
	m_Focus.Update(0);
	m_Focus.GetFocalPoint(m_FocusPoint);
}





void TCamComFocus::Reset(TCamData& camData, float resetTime) // FUNCTION: SHH 0x10d23ff0
{
	m_FocusPoint = camData.m_foc;
}





// STUB: SHH 0x10d24030 ?ModifyCameraData@TCamComFocus@@UAEXAAUTCamData@@AAUTControlInput@@_N@Z // Camera update control flow and engine calls need reconstruction.

















































void TCamComFocus::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10d245d0
{


	dStrings.Add(TColorString(g_colorCyan, "    << FOCUS >>"));

	TString TempString("      %s", m_Focus.GetDebugString().GetBufPtr());
	dStrings.Add(TColorString(TempString));


}





void TCamComFocus::RenderCameraDebug() // FUNCTION: SHH 0x10d24710
{
	TMatrix4 mat(true);



	m_Focus.GetFocalPoint(mat.rl);
	TRnd3DPrim::Sphere(mat, m_Focus.GetRadius(), g_colorYellow, 8, 8, true, false, -1);



}



// FUNCTION: SHH 0x10d24d30 ??_ETCamComFocus@@UAEPAXI@Z // Body requires reconstruction. 

// FUNCTION: SHH 0x10d24790 static ValidateName
