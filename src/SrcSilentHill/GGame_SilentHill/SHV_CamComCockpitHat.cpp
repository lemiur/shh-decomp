#include "SHV_CamComCockpitHat.h"
#include "StdDynArray.hpp"
#include "../../Slayer/standard/TXMLPropertyFormatter.hpp"
#include "InstanceManager.h"

#include <limits.h>





















TCamComCockpitHat::TCamComCockpitHat() : m_lookLeft(-90.0f), m_lookRight(90.0f), m_lookUp(-90.0f), m_lookDown(90.0f), m_dip(1.0f), m_slideOutWhileLookingDown(0.5f), m_slideInWhileLookingUp(0.5f), m_distAwayFromPlayer(50.0f), m_curLookDeg(0.0f, 0.0f), m_targetLookDeg(0.0f, 0.0f), m_useAltFocusLogic(false), m_curAltFocusVertDeg(0.0f), m_curAltFocusHorzDeg(0.0f), m_smoothHorzVel(0.0f), m_smoothVertVel(0.0f), m_curLookVel(0.0f, 0.0f), m_smoothTime(0.1f) // FUNCTION: SHH 0x10d03d10
{
}

TCamComCockpitHat::~TCamComCockpitHat() // FUNCTION: SHH 0x10d03e90
{
}

// STUB: SHH 0x10d03eb0 ?Prop_Serialize@TCamComCockpitHat@@UAEXPAUTScriptDef@@@Z // Property or editor behavior needs reconstruction.















// STUB: SHH 0x10d040c0 ?XML_Serialize@TCamComCockpitHat@@UAEXAAUTXMLPropertyFormatter@@@Z // Retail body needs reconstruction.


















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



































































































// STUB: SHH 0x10d04c20 ?GetDebugStrings@TCamComCockpitHat@@UAEXAAU?$TArray@UTColorString@@@@@Z // Not emitted by the reconstructed callers.


















// FUNCTION: SHH 0x10d05f90 ??_GTCamComCockpitHat@@UAEPAXI@Z // Body requires reconstruction. 

// STUB: SHH 0x10d05fd0 ??$Smooth@UTVector2@@@@YA?AUTVector2@@ABU0@0AAU0@MM@Z // Not emitted by the reconstructed callers.

// STUB: SHH 0x10d05680 static ValidateName // Assertion file-path spelling differs from retail.
