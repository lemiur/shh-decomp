#include <Slayer\standard\TXMLPropertyFormatter.h>
#include "SHV_CamComBulletCamMode.h"
#include "StdDynArray.hpp"
#include "InstanceManager.h"
// include: c:\slayer\PC
#include <limits.h>
#include <Slayer\standard\TXMLPropertyFormatter.hpp>
// GLOBAL: SHH 0x11de90a3
bool TCamComBulletCamMode::s_bIsActive;












TCamComBulletCamMode::TCamComBulletCamMode() : m_interpTime(10.0f), m_state(BCS_UNINITIALIZED), m_minDistForBulletCamSq(200.0f * 200.0f), m_deathLingerTime(10.0f) // STUB: SHH 0x10d00f80 // Retail reserves a larger frame in the constructor and its unwind funclets use that layout.
{
}


TCamComBulletCamMode::TDeathCamPos::TDeathCamPos() : m_pos(0.0f, 0.0f, 0.0f) // FUNCTION: SHH 0x10d01050
{
}

void TCamComBulletCamMode::TDeathCamPos::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d010b0
{
	f.XML_Attr("x", m_pos.x);
	f.XML_Attr("y", m_pos.y);
	f.XML_Attr("z", m_pos.z);
	f.XML_Attr("timeScale", m_timeScale);
	f.XML_Attr("lingerSecs", m_lingerSecs);
}





TCamComBulletCamMode::TDeathCamPos* TDeathCamPositionController::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x10d03280
{
	if (StrICmp(name, TCamComBulletCamMode::TDeathCamPos::XML_GetName()) == 0)
	{
		TCamComBulletCamMode::TDeathCamPos* pPosition = new TCamComBulletCamMode::TDeathCamPos;
		pPosition->XML_Serialize(f);
		return pPosition;
	}
	return 0;
}



void TCamComBulletCamMode::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10d01130 // Retail retains more temporary storage around the XML formatter calls.
{
	f.XML_Attr("TravelTime", m_interpTime);
	f.XML_Attr("MinDistForBulletCam", m_minDistForBulletCamSq);
	m_minDistForBulletCamSq *= m_minDistForBulletCamSq;
	f.XML_ElementInstanceList(TDeathCamPositionController(this), m_deathCamPositions, INT_MAX);
}



void TCamComBulletCamMode::Trigger() // FUNCTION: SHH 0x10d011c0
{
	s_bIsActive = true;
}

void TCamComBulletCamMode::UnTrigger() // FUNCTION: SHH 0x10d011e0
{
	s_bIsActive = false;
}
// STUB: SHH 0x10d01200 ?GotoState@TCamComBulletCamMode@@QAEXW4BulletCamModeState@1@@Z // Retail body needs reconstruction.

































































































// STUB: SHH 0x10d01a80 ?Abort@TCamComBulletCamMode@@QAEXXZ // Retail body needs reconstruction.














// STUB: SHH 0x10d01b70 ?Setup@TCamComBulletCamMode@@QAEXPBDHABUTVector@@1_N@Z // Retail body needs reconstruction.



































// STUB: SHH 0x10d01c80 ?ModifyCameraData@TCamComBulletCamMode@@UAEXAAUTCamData@@AAUTControlInput@@_N@Z // Camera update control flow and engine calls need reconstruction.






































































































void TCamComBulletCamMode::RenderCameraDebug() // FUNCTION: SHH 0x10d02050
{
}



// STUB: SHH 0x10d02060 ?GetDebugStrings@TCamComBulletCamMode@@UAEXAAU?$TArray@UTColorString@@@@@Z // Not emitted by the reconstructed callers.













// FUNCTION: SHH 0x10d02b50 ??_ETCamComBulletCamMode@@UAEPAXI@Z // Not emitted by the reconstructed callers.
// FUNCTION: SHH 0x10d03060 ??_E?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@UAEPAXI@Z // Body requires reconstruction. 
#include "SHV_CamComBulletCamMode.h"
#include "StdDynArray.hpp"

// FUNCTION: SHH 0x10d02c20 ??0?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@QAE@XZ
template TArray<TCamComBulletCamMode::TDeathCamPos*>::TArray();
// FUNCTION: SHH 0x10d02ca0 ??1?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@UAE@XZ
template TArray<TCamComBulletCamMode::TDeathCamPos*>::~TArray();
// FUNCTION: SHH 0x10d02d90 ?OnHeapSwitch@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@UAEXXZ
template void TArray<TCamComBulletCamMode::TDeathCamPos*>::OnHeapSwitch();
// FUNCTION: SHH 0x10d02dd0 ?OnHeapReset@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@UAEXXZ
template void TArray<TCamComBulletCamMode::TDeathCamPos*>::OnHeapReset();
// FUNCTION: SHH 0x10d030a0 ?At@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@QAEAAPAUTDeathCamPos@TCamComBulletCamMode@@H@Z
template TCamComBulletCamMode::TDeathCamPos*& TArray<TCamComBulletCamMode::TDeathCamPos*>::At(int);
// FUNCTION: SHH 0x10d03780 ?Add@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@QAEHABQAUTDeathCamPos@TCamComBulletCamMode@@@Z
template int TArray<TCamComBulletCamMode::TDeathCamPos*>::Add(TCamComBulletCamMode::TDeathCamPos* const&);
// FUNCTION: SHH 0x10d038e0 ?Expand@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@AAEXH@Z
template void TArray<TCamComBulletCamMode::TDeathCamPos*>::Expand(int);
// FUNCTION: SHH 0x10d03980 ?MoveToNewBuffer@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@AAEXXZ
template void TArray<TCamComBulletCamMode::TDeathCamPos*>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d03a30 ?SetAllocLength@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@QAEXH@Z
template void TArray<TCamComBulletCamMode::TDeathCamPos*>::SetAllocLength(int);
// FUNCTION: SHH 0x10d03be0 ?Allocate@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@CAPAPAUTDeathCamPos@TCamComBulletCamMode@@H@Z
template TCamComBulletCamMode::TDeathCamPos** TArray<TCamComBulletCamMode::TDeathCamPos*>::Allocate(int);
// FUNCTION: SHH 0x10d03c30 ?Erase@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@QAEXPAPAUTDeathCamPos@TCamComBulletCamMode@@0@Z
template void TArray<TCamComBulletCamMode::TDeathCamPos*>::Erase(TCamComBulletCamMode::TDeathCamPos**, TCamComBulletCamMode::TDeathCamPos**);

// STUB: SHH 0x10d027f0 ??0TCameraInterpPFF@@QAE@XZ // Not emitted by the reconstructed callers.
// FUNCTION: SHH 0x10d02a00 ??1TCameraInterpPFF@@QAE@XZ // Not emitted by the reconstructed callers.

// STUB: SHH 0x10d02e90 ??$XML_ElementInstanceList@UTDeathCamPos@TCamComBulletCamMode@@UTDeathCamPositionController@@@TXMLPropertyFormatter@@QAEXABUTDeathCamPositionController@@AAU?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@H@Z // Not emitted by the reconstructed callers.
// STUB: SHH 0x10d02ff0 ??$rtti_cast@UIAlex@@@@YAPAUIAlex@@PAUTRTTI@@@Z // Not emitted by the reconstructed callers.
// STUB: SHH 0x10d03190 ??$XML_ElementInstanceList@UTDeathCamPos@TCamComBulletCamMode@@UTDeathCamPositionController@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTDeathCamPositionController@@AAU?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@H@Z // Not emitted by the reconstructed callers.
// STUB: SHH 0x10d03350 ??$XML_ElementInstanceList@UTDeathCamPos@TCamComBulletCamMode@@UTDeathCamPositionController@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTDeathCamPositionController@@AAU?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@H@Z // Not emitted by the reconstructed callers.
// STUB: SHH 0x10d03470 ??$XML_ElementInstanceList@UTDeathCamPos@TCamComBulletCamMode@@UTDeathCamPositionController@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTDeathCamPositionController@@AAU?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@H@Z // Not emitted by the reconstructed callers.
// STUB: SHH 0x10d03660 ??$XML_ElementInstanceList@UTDeathCamPos@TCamComBulletCamMode@@UTDeathCamPositionController@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTDeathCamPositionController@@AAU?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@H@Z // Not emitted by the reconstructed callers.

// STUB: SHH 0x10d021e0 static ValidateName // The retail assertion path still needs a project comparison.
