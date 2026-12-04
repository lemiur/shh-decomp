#include "SHV_CamComAlignedMelee.h"
#include "StdDynArray.hpp"
#include "../../Slayer/standard/TXMLPropertyFormatter.hpp"
#include "InstanceManager.h"

#include <limits.h>




























TCamComAlignedMelee::TCamComAlignedMelee() : m_horzOffsetDeg(0.0f), m_vertOffsetDeg(0.0f), m_horzRotSpeedDegPerSec(45.0f), m_vertRotSpeedDegPerSec(45.0f), m_farDist(50.0f), m_nearDist(10.0f), m_curDist(0.0f), m_scriptedOffset(0.0f, 0.0f, 0.0f), m_scriptedOffsetInterpSecs(0.0f), m_scriptedOffsetCurTime(0.0f), m_lockedTargetID(0) // FUNCTION: SHH 0x10cf8780
{
}




TCamComAlignedMelee::~TCamComAlignedMelee() // FUNCTION: SHH 0x10cf8880
{
}





void TCamComAlignedMelee::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10cf88a0
{
	Parent::Prop_Serialize(pScriptDef);
}





// STUB: SHH 0x10cf88c0 ?XML_Serialize@TCamComAlignedMelee@@UAEXAAUTXMLPropertyFormatter@@@Z // Retail body needs reconstruction.























// STUB: SHH 0x10cf89c0 ?InterpRelOffsets@TCamComAlignedMelee@@IAEXXZ // Retail body needs reconstruction.













































// STUB: SHH 0x10cf8e00 ?ModifyCameraData@TCamComAlignedMelee@@UAEXAAUTCamData@@AAUTControlInput@@_N@Z // Camera update control flow and engine calls need reconstruction.


























































void TCamComAlignedMelee::Trigger() // FUNCTION: SHH 0x10cf91b0
{

	m_horzOffsetDeg = m_vertOffsetDeg = 0.0f;
	m_lastScriptedOffset.Zero();
	m_lockedTargetID = 0;
}
// STUB: SHH 0x10cf9230 ?UnTrigger@TCamComAlignedMelee@@UAEXXZ // Retail body needs reconstruction.



















void TCamComAlignedMelee::Move(const TVector& offset, float seconds) // FUNCTION: SHH 0x10cf9350
{
	if (m_scriptedOffsetInterpSecs != 0.0)
	{
		m_lastScriptedOffset = m_scriptedOffset;
	}
	m_scriptedOffset = offset;
	m_scriptedOffsetInterpSecs = seconds;
}

void TCamComAlignedMelee::LockTo(int objectID) // FUNCTION: SHH 0x10cf93d0
{
	m_lockedTargetID = objectID;
}

void TCamComAlignedMelee::UnlockTarget() // FUNCTION: SHH 0x10cf93f0
{
	m_lockedTargetID = 0;
}





// STUB: SHH 0x10cf9410 ?GetDebugStrings@TCamComAlignedMelee@@UAEXAAU?$TArray@UTColorString@@@@@Z // Not emitted by the reconstructed callers.


























// FUNCTION: SHH 0x10cfb0d0 ??_GTCamComAlignedMelee@@UAEPAXI@Z // Body requires reconstruction. 
#include "SHV_CamComInterpPosOverride.h"
#include "StdRTTI.h"

struct TRTTI;

// FUNCTION: SHH 0x10cfb110 ??$rtti_cast@UTCamComInterpPosOverride@@@@YAPAUTCamComInterpPosOverride@@PAUTRTTI@@@Z
template TCamComInterpPosOverride* rtti_cast<TCamComInterpPosOverride>(TRTTI*);

// STUB: SHH 0x10cfa660 static ValidateName // Assertion file-path spelling differs from retail.
