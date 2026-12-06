#include "SHV_CamComNavigationSHV.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "InstanceManager.h"
#include "GO.h"
#include <limits.h>
#include "StdMathTrig.h"
#include "IObject.h"
static const double RADIANS_TO_DEGREES = (float)(180.0 / 3.14159265358979323846);
#include "CamComAnimatedCamera.h"
#include "../GScript_SilentHill/SHV_ScriptMessage.h"































































TCamComNavigationSHV::TCamComNavigationSHV() // FUNCTION: SHH 0x10d2a810
	: m_InitialOffset(0.0f, 0.0f, 0.0f), m_CollisionOffset(0.0f, 0.0f, 0.0f), m_CameraFocus(0.0f, 0.0f, 1.0f), m_CameraFocusSmoothing(0.0f, 0.0f, 0.0f), m_CameraPosition(0.0f, 0.0f, 0.0f), m_CameraPositionSmoothing(0.0f, 0.0f, 0.0f), m_CameraFocusWorking(0.0f, 0.0f, 1.0f), m_CameraPositionWorking(0.0f, 0.0f, 0.0f), m_Pitch(-10.0f), m_TargetPitch(-10.0f), m_PitchMin(89.0f), m_PitchMax(-89.0f), m_PitchRate(1.0f), m_PitchSmoothing(0.0f), m_YawRate(0.0f), m_Yaw(0.0f), m_YawSmoothing(0.0f), m_CameraDistance(130.0f), m_CameraDistanceSmoothing(0.0f), m_TargetCameraDistance(0.0f), m_CameraDistanceSmoothingVelocity(0.0f), m_resetTimer(0.0f), m_resetTime(0.0f), m_eReturningFromAnimatedCameraState(DO_NOTHING), m_returningFromAnimCamDistance(0.0f), m_animCamInitialOffset(TVector::ZERO), m_animCamInitialFocusOffset(TVector::ZERO), m_t(0.0f), m_interpToDaveVModeTime(0.0f), m_lastPlayerPosition(TVector::ZERO), m_interpTimePerApplication(0.0f)
{
}




TCamComNavigationSHV::~TCamComNavigationSHV() // FUNCTION: SHH 0x10d2ac80
{
}





void TCamComNavigationSHV::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10d2acf0
{
	f.XML_Element("Offset", m_InitialOffset, 0, "id");
	f.XML_Element("CollisionOffset", m_CollisionOffset, 0, "id");
	f.XML_Attr("YawRate", m_YawRate);
	f.XML_Attr("PitchRate", m_PitchRate);
	f.XML_Attr("PitchMin", m_PitchMin);
	f.XML_Attr("PitchMax", m_PitchMax);
	f.XML_Attr("Distance", m_CameraDistance);
	f.XML_Attr("ReturnFromAnimCamInterTime", m_interpToDaveVModeTime);
	f.XML_Attr("CameraDistanceSmoothing", m_CameraDistanceSmoothing);
	f.XML_ElementList("CameraMode", m_dCameraModes, INT_MAX);
}







// STUB: SHH 0x10d2adf0 ?ModifyCameraData@TCamComNavigationSHV@@UAEXAAUTCamData@@AAUTControlInput@@_N@Z // Camera update control flow and engine calls need reconstruction.


































































































































































































































































































void TCamComNavigationSHV::Trigger() // FUNCTION: SHH 0x10d2c8e0
{
	m_Pitch = MASin(TGO::GetCamera()->Mtx_GetWorld().rz.y) * RADIANS_TO_DEGREES;
	ResetVariables();
}






void TCamComNavigationSHV::Reset(TCamData& camData, float resetTime) // FUNCTION: SHH 0x10d2c920
{
	if (resetTime > 0.0f)
	{
		m_resetTime = resetTime;
		m_resetTimer = 0.0f;
		m_TargetPitch = m_Pitch;
	}
	else
		m_Pitch = -10.0f;
	ResetVariables();
	camData.m_foc = m_CameraFocusWorking;
	camData.m_pos = m_CameraPositionWorking;
}









// STUB: SHH 0x10d2c9e0 ?ResetVariables@TCamComNavigationSHV@@IAEXXZ // Retail body needs reconstruction.









































































































// STUB: SHH 0x10d2d4f0 ?GetDebugStrings@TCamComNavigationSHV@@UAEXAAU?$TArray@UTColorString@@@@@Z // Not emitted by the reconstructed callers.


















































void TCamComNavigationSHV::ReceiveMessage(int MessageId, TScriptMessage* pScriptMessage) // FUNCTION: SHH 0x10d2e680
{
	if (pScriptMessage)
		MessageId = pScriptMessage->m_MessageId;

	switch (MessageId)
	{
	case SCRIPT_MESSAGE_CHANGE_NAV_CAM_SETTING:
	{
		TNavCamMessage* pNavCamMessage = static_cast<TNavCamMessage*>(pScriptMessage);
		SwitchCameraSettings(pNavCamMessage->m_SettingsName);
		break;
	}
	case SCRIPT_MESSAGE_NAV_CAM_LOCK_TO_ANIM_CAM_POSITION:
		if (pScriptMessage)
			m_interpTimePerApplication = static_cast<TFloatMessage*>(pScriptMessage)->m_Value;
		else
			m_interpTimePerApplication = m_interpToDaveVModeTime;
		m_eReturningFromAnimatedCameraState = GO_TO_DAVEVMODE_CAMERA;
		TCamComAnimatedCamera::sm_sharedState.m_bKeepHackingTillThisWorks = false;
		m_returningFromAnimCamDistance = 0.0f;
		m_animCamInitialOffset = TVector::ZERO;
		m_animCamInitialFocusOffset = TVector::ZERO;
		m_lastPlayerPosition = TVector::ZERO;
		m_t = 0.0f;
		break;
	}
}










void TCamComNavigationSHV::SwitchCameraSettings(const TIDString& SettingsName) // FUNCTION: SHH 0x10d2e7b0
{
	for (int i = 0, Count = m_dCameraModes.Length(); i < Count; ++i)
	{
		TCameraMode& mode = m_dCameraModes[i];
		if (SettingsName == mode.m_Name)
		{
			m_InitialOffset = mode.m_InitialOffset;
			m_CollisionOffset = mode.m_CollisionOffset;
			m_YawRate = mode.m_YawRate;
			m_PitchRate = mode.m_PitchRate;
			m_PitchMin = mode.m_PitchMin;
			m_PitchMax = mode.m_PitchMax;
			m_TargetCameraDistance = mode.m_CameraDistance;
			m_CameraMode = SettingsName;
		}
	}
}


void TCamComNavigationSHV::UnTrigger() // FUNCTION: SHH 0x10d2e8c0
{
	TCamComAnimatedCamera::sm_sharedState.m_bKeepHackingTillThisWorks = false;
}


void TCamComNavigationSHV::Init(ICameraControl* pOwner) // FUNCTION: SHH 0x10d2e8e0
{
	TCameraControlComponentBase::Init(pOwner);

	SwitchCameraSettings(TIDString("Idle"));
}

















TCamComNavigationSHV::TCameraMode::TCameraMode() : m_InitialOffset(0.0f, 0.0f, 0.0f), m_CollisionOffset(0.0f, 0.0f, 0.0f), m_PitchMin(89.0f), m_PitchMax(-89.0f), m_PitchRate(60.0f), m_YawRate(0.0f), m_CameraDistance(130.0f) // FUNCTION: SHH 0x10d2e960
{
}





void TCamComNavigationSHV::TCameraMode::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d2ea40
{
	f.XML_Attr("Name", m_Name);
	f.XML_Element("Offset", m_InitialOffset);
	f.XML_Element("CollisionOffset", m_CollisionOffset);
	f.XML_Attr("YawRate", m_YawRate);
	f.XML_Attr("PitchRate", m_PitchRate);
	f.XML_Attr("PitchMin", m_PitchMin);
	f.XML_Attr("PitchMax", m_PitchMax);
	f.XML_Attr("Distance", m_CameraDistance);
}



// FUNCTION: SHH 0x10d2fe70 ??_GTCamComNavigationSHV@@UAEPAXI@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d303b0 ??_E?$TArray@UTCameraMode@TCamComNavigationSHV@@@@UAEPAXI@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d30a40 ??1TCameraMode@TCamComNavigationSHV@@QAE@XZ // Body requires reconstruction. 
// FUNCTION: SHH 0x10d30ba0 ??0TCameraMode@TCamComNavigationSHV@@QAE@ABU01@@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d311f0 ??4TCameraMode@TCamComNavigationSHV@@QAEAAU01@ABU01@@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d2feb0 ??0?$TArray@UTCameraMode@TCamComNavigationSHV@@@@QAE@XZ
template TArray<TCamComNavigationSHV::TCameraMode>::TArray();
// FUNCTION: SHH 0x10d2ff30 ??1?$TArray@UTCameraMode@TCamComNavigationSHV@@@@UAE@XZ
template TArray<TCamComNavigationSHV::TCameraMode>::~TArray();
// FUNCTION: SHH 0x10d30030 ?OnHeapSwitch@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@UAEXXZ
template void TArray<TCamComNavigationSHV::TCameraMode>::OnHeapSwitch();
// FUNCTION: SHH 0x10d30070 ?OnHeapReset@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@UAEXXZ
template void TArray<TCamComNavigationSHV::TCameraMode>::OnHeapReset();
// FUNCTION: SHH 0x10d303f0 ?At@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@QAEAAUTCameraMode@TCamComNavigationSHV@@H@Z
template TCamComNavigationSHV::TCameraMode& TArray<TCamComNavigationSHV::TCameraMode>::At(int);
// FUNCTION: SHH 0x10d30a60 ?SetLength@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@QAEXHABUTCameraMode@TCamComNavigationSHV@@@Z
template void TArray<TCamComNavigationSHV::TCameraMode>::SetLength(int, TCamComNavigationSHV::TCameraMode const&);
// FUNCTION: SHH 0x10d30ca0 ?Add@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@QAEHABUTCameraMode@TCamComNavigationSHV@@@Z
template int TArray<TCamComNavigationSHV::TCameraMode>::Add(TCamComNavigationSHV::TCameraMode const&);
// FUNCTION: SHH 0x10d30ef0 ?Erase@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@QAEXPAUTCameraMode@TCamComNavigationSHV@@0@Z
template void TArray<TCamComNavigationSHV::TCameraMode>::Erase(TCamComNavigationSHV::TCameraMode*, TCamComNavigationSHV::TCameraMode*);
// STUB: SHH 0x10d30fe0 ?SetAllocLength@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@QAEXH@Z // Record move/copy helper stack layout differs from retail.
template void TArray<TCamComNavigationSHV::TCameraMode>::SetAllocLength(int);
// FUNCTION: SHH 0x10d31150 ?Expand@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@AAEXH@Z
template void TArray<TCamComNavigationSHV::TCameraMode>::Expand(int);
// FUNCTION: SHH 0x10d312c0 ?Allocate@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@CAPAUTCameraMode@TCamComNavigationSHV@@H@Z
template TCamComNavigationSHV::TCameraMode* TArray<TCamComNavigationSHV::TCameraMode>::Allocate(int);
// FUNCTION: SHH 0x10d31310 ?MoveToNewBuffer@?$TArray@UTCameraMode@TCamComNavigationSHV@@@@AAEXXZ
template void TArray<TCamComNavigationSHV::TCameraMode>::MoveToNewBuffer();

// STUB: SHH 0x10d30140 ??$XML_ElementList@UTCameraMode@TCamComNavigationSHV@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTCameraMode@TCamComNavigationSHV@@@@H@Z // Not emitted by the reconstructed callers.
#include "XMLDataLoader.hpp"
template void TXMLPropertyFormatter::XML_ElementList<TCamComNavigationSHV::TCameraMode>(char const*, TArray<TCamComNavigationSHV::TCameraMode>&, int);
// FUNCTION: SHH 0x10d30340 ??$rtti_cast@UTCamComConstrainFOV@@@@YAPAUTCamComConstrainFOV@@PAUTRTTI@@@Z
template TCamComConstrainFOV* rtti_cast<TCamComConstrainFOV>(TRTTI*);
// FUNCTION: SHH 0x10d304e0 ??$Destroy@PAUTCameraMode@TCamComNavigationSHV@@@opt@@YAXPAUTCameraMode@TCamComNavigationSHV@@0@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d30540 ??$XML_ElementList@UTCameraMode@TCamComNavigationSHV@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCameraMode@TCamComNavigationSHV@@@@H@Z // Not emitted by the reconstructed callers.
template void TXMLPropertyTextStreamReader::XML_ElementList<TCamComNavigationSHV::TCameraMode>(TXMLPropertyFormatter&, char const*, TArray<TCamComNavigationSHV::TCameraMode>&, int);
// FUNCTION: SHH 0x10d30720 ??$XML_ElementList@UTCameraMode@TCamComNavigationSHV@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCameraMode@TCamComNavigationSHV@@@@H@Z // Not emitted by the reconstructed callers.
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TCamComNavigationSHV::TCameraMode>(TXMLPropertyFormatter&, char const*, TArray<TCamComNavigationSHV::TCameraMode>&, int);
// FUNCTION: SHH 0x10d30870 ??$XML_ElementList@UTCameraMode@TCamComNavigationSHV@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCameraMode@TCamComNavigationSHV@@@@H@Z // Not emitted by the reconstructed callers.
template void TXMLPropertyTextStreamWriter::XML_ElementList<TCamComNavigationSHV::TCameraMode>(TXMLPropertyFormatter&, char const*, TArray<TCamComNavigationSHV::TCameraMode>&, int);
// FUNCTION: SHH 0x10d31390 ??$UninitializedCopy@PAUTCameraMode@TCamComNavigationSHV@@PAU12@@opt@@YAXPAUTCameraMode@TCamComNavigationSHV@@00@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d31450 ??$MoveOpt@PAUTCameraMode@TCamComNavigationSHV@@PAU12@@detail@opt@@YAXPAUTCameraMode@TCamComNavigationSHV@@00U?$IsPODTag@$0A@@01@@Z // Awaiting the owning inline or template body.

// STUB: SHH 0x10d2eb00 static ValidateName // Assertion file-path spelling differs from retail.
