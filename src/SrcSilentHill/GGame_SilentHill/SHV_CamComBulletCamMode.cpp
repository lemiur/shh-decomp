#include "CameraPriorityNames.h"
#include "CameraDebugModes.h"
#include "XMLHeader.h"
#include "SHV_CharClassNames.h"
#include <Slayer\standard\TXMLPropertyFormatter.h>
#include "SHV_CamComBulletCamMode.h"
#include "StdDynArray.hpp"
#include "InstanceManager.h"
// include: c:\slayer\PC
// include: c:\slayer\pc\slayer\standard
#include <limits.h>
#include <TXMLPropertyFormatter.hpp>
// GLOBAL: SHH 0x11de90a3
bool TCamComBulletCamMode::s_bIsActive;
#ifdef GetObject
#undef GetObject
#endif
#include "GO.h"
#include "ICameraControl.h"
#include "ILetterBox.h"
#include "SHV_IAlex.h"
TCamComBulletCamMode::TCamComBulletCamMode() : m_interpTime(10.0f), m_state(BCS_UNINITIALIZED), m_minDistForBulletCamSq(200.0f * 200.0f), m_deathLingerTime(10.0f) // FUNCTION: SHH 0x10d00f80
{
}

// Starts at the point of impact. The time scale and the linger time are not set until they are read.
TCamComBulletCamMode::TDeathCamPos::TDeathCamPos() : m_pos(0.0f, 0.0f, 0.0f) // FUNCTION: SHH 0x10d01050
{
}
// Reads the camera position, the time scale while watching from it, and how many seconds to stay there.
void TCamComBulletCamMode::TDeathCamPos::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d010b0
{
	f.XML_Attr("x", m_pos.x);
	f.XML_Attr("y", m_pos.y);
	f.XML_Attr("z", m_pos.z);
	f.XML_Attr("timeScale", m_timeScale);
	f.XML_Attr("lingerSecs", m_lingerSecs);
}



// Creates a camera position for watching a death and reads it, if the XML element has the matching name;
// otherwise returns null. The caller owns the new object.
inline TCamComBulletCamMode::TDeathCamPos* TDeathCamPositionController::operator()(TXMLPropertyFormatter& f, const char* name) const // FUNCTION: SHH 0x10d03280
{
	if (StrICmp(name, TCamComBulletCamMode::TDeathCamPos::XML_GetName()) == 0)
	{
		TCamComBulletCamMode::TDeathCamPos* pPosition = new TCamComBulletCamMode::TDeathCamPos;
		pPosition->XML_Serialize(f);
		return pPosition;
	}
	return 0;
}

// Reads the bullet's travel time, the minimum distance for following a bullet (stored squared), and the camera
// positions for watching the victim die.
void TCamComBulletCamMode::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d01130
{
	f.XML_Attr("TravelTime", m_interpTime);
	f.XML_Attr("MinDistForBulletCam", m_minDistForBulletCamSq);
	m_minDistForBulletCamSq *= m_minDistForBulletCamSq;
	f.XML_ElementInstanceList(TDeathCamPositionController(this), m_deathCamPositions, INT_MAX);
	TCameraControlComponentBase::XML_Serialize(f);
}

// Marks the bullet camera as active. Setup() starts the actual sequence.
void TCamComBulletCamMode::Trigger() // FUNCTION: SHH 0x10d011c0
{
	s_bIsActive = true;
}
// Marks the bullet camera as inactive.
void TCamComBulletCamMode::UnTrigger() // FUNCTION: SHH 0x10d011e0
{
	s_bIsActive = false;
}
void TCamComBulletCamMode::GotoState(BulletCamModeState newState) // FUNCTION: SHH 0x10d01200
{
	m_state = newState;
	switch (m_state)
	{
	case BCS_TRACINGPATHOFBULLET:
		{
			TCameraPFF cam0;
			TCameraPFF cam1;
			cam0.Set(m_attackerPos, m_bulletImpactPos, 45.0f);
			cam1.Set(m_bulletImpactPos, m_bulletImpactPos, 45.0f);
			m_camInterp.Init(cam0, cam1, ITP_LINEAR, m_interpTime);
		}
		break;
	case BCS_WATCHINGCHARACTERDIE:
		{
			IAlex* pHarry = rtti_cast<IAlex>(TGO::GetPlayer());
			TGO::SetTimeFreezeMode(false);
			TMatrix4 bulletImpactSpaceToWorldSpace;
			bulletImpactSpaceToWorldSpace.rz = m_attackerPos - m_bulletImpactPos;
			bulletImpactSpaceToWorldSpace.rz.Normalize();
			bulletImpactSpaceToWorldSpace.ry = TVector::UNITY;
			bulletImpactSpaceToWorldSpace.rx = bulletImpactSpaceToWorldSpace.rz % bulletImpactSpaceToWorldSpace.ry;
			bulletImpactSpaceToWorldSpace.rx.Normalize();
			bulletImpactSpaceToWorldSpace.rl = m_bulletImpactPos;
			bulletImpactSpaceToWorldSpace.Normalize();
			bool bFindCameraPos = true;
			unsigned int iTest = 0;
			int count = 0;
			TVector worldPos;
			while (bFindCameraPos && count < m_deathCamPositions.Length() * 2)
			{
				iTest = TGO::RandInt(m_deathCamPositions.Length());
				TCollision tCollisionInfo;
				IObject* pLookatObj = TGO::GetObject(m_dyingCharacterObjID, false);
				TVector focVec;
				if (pLookatObj)
				{
					focVec = TGO::GetEyeLocation(pLookatObj);
				}
				worldPos = m_deathCamPositions[iTest]->m_pos + focVec;
				TGO::TestCollision_LineTrace(tCollisionInfo, worldPos, focVec, 0.0f, 0x6001c, 0, 0);
				bFindCameraPos = tCollisionInfo.detected;
				++count;
			}
			Log(TString("TCamComBulletCamMode: death cam found a good position after %d tries.", count));
			TDeathCamPos& deathCamPos = *m_deathCamPositions.At(iTest);
			Matrix4Transform(&m_vantagePoint, &bulletImpactSpaceToWorldSpace, &deathCamPos.m_pos);
			TGO::TimeScalePush(0, deathCamPos.m_timeScale);
			m_lingerCountdown = deathCamPos.m_lingerSecs;
		}
		break;
	}
}









































// Stops the bullet camera at once: goes back to the camera named in Setup(), and restores normal time and the
// full picture without letterbox bars. Does nothing if the bullet camera is not active.
void TCamComBulletCamMode::Abort() // FUNCTION: SHH 0x10d01a80
{	if (s_bIsActive)
	{
		Log("TCamComBulletCamMode: Aborting bullet cam.");
		TGO::GetCameraManager()->UnTriggerDefaultCamera("BulletCam");
		TGO::GetCameraManager()->TriggerDefaultCamera(m_pGoBackToCamera, false, true);
		TGO::SetTimeFreezeMode(false);
		TGO::TimeScalePop(0);
		((ILetterBox*)ILetterBox::GetSingleton())->Activate(false, 0.0f, 0.0001f);
		UnTrigger();
	}
}

// Starts the sequence: follows the bullet, unless the shot is short or bForceWatch is set, and then watches the
// victim die. The letterbox bars it switches on are too thin to see. Nothing calls this.
void TCamComBulletCamMode::Setup(const char* pGoBackToCamera, int dyingCharacterObjID, const TVector& attackerPos, const TVector& bulletImpactPos, bool bForceWatch) // FUNCTION: SHH 0x10d01b70
{	m_playerMatrix = TGO::GetPlayer()->Mtx_GetWorld();
	m_pGoBackToCamera = pGoBackToCamera;
	m_attackerPos = attackerPos;
	m_bulletImpactPos = bulletImpactPos;
	m_dyingCharacterObjID = dyingCharacterObjID;

	((ILetterBox*)ILetterBox::GetSingleton())->Activate(true, 0.0f, 0.0001f);

	if (bForceWatch)
	{
		GotoState(BCS_WATCHINGCHARACTERDIE);
	}
	else
	{
		TVector distance = attackerPos - bulletImpactPos;
		if (distance.LengthSquared() < m_minDistForBulletCamSq)
		{
			GotoState(BCS_WATCHINGCHARACTERDIE);
		}
		else
		{
			GotoState(BCS_TRACINGPATHOFBULLET);
		}
	}
}







// Moves the camera along the bullet's path for at most one second while time stands still. Then watches the
// dying character from the chosen position for its linger time, and finally switches back to the earlier
// camera, normal time and the full picture.
void TCamComBulletCamMode::ModifyCameraData(TCamData& modified, TControlInput& input, bool firstTime) // FUNCTION: SHH 0x10d01c80
{	if (firstTime)
	{
		m_OriginalModified = modified;
	}
	switch (m_state)
	{
	case BCS_TRACINGPATHOFBULLET:
		{
			IAlex* pHarry = rtti_cast<IAlex>(TGO::GetPlayer());
			m_camInterp.Tick(TGO::Time_GetTrueElapsed());
			TGO::GetCameraManager()->m_blender.m_elapsed += TGO::Time_GetTrueElapsed();
			TMatrix4 m;
			m_camInterp.GetMat(m);
			if (m_camInterp.m_elapsed > 0.05)
			{
				TGO::SetTimeFreezeMode(true);
			}
			if (m.rl == m_camInterp.m_end.m_foc || m_camInterp.m_elapsed >= 1.0)
			{
				GotoState(BCS_WATCHINGCHARACTERDIE);
			}
			else
			{
				modified.m_pos = m.rl;
				modified.m_foc = m_camInterp.m_end.m_foc;
			}
		}
		break;
	case BCS_WATCHINGCHARACTERDIE:
		{
			IAlex* pHarry = rtti_cast<IAlex>(TGO::GetPlayer());
			modified.m_pos = m_vantagePoint;
			IObject* pLookatObj = TGO::GetObject(m_dyingCharacterObjID, false);
			if (pLookatObj)
			{
				modified.m_foc = TGO::GetEyeLocation(pLookatObj);
			}
			m_lingerCountdown -= modified.m_elapsed;
			if (m_lingerCountdown < 0.0)
			{
				modified = m_OriginalModified;
				m_lingerCountdown = -1.0f;
				GotoState(BCS_DONE);
			}
		}
		break;
	case BCS_DONE:
		{
			if (m_lingerCountdown < -5.0)
			{
				TGO::GetCameraManager()->UnTriggerDefaultCamera("BulletCam");
				TGO::GetCameraManager()->TriggerDefaultCamera(m_pGoBackToCamera, false, true);
				TGO::SetTimeFreezeMode(false);
				IAlex* pHarry = rtti_cast<IAlex>(TGO::GetPlayer());
				TGO::TimeScalePop(0);
				((ILetterBox*)ILetterBox::GetSingleton())->Activate(false, 0.0f, 0.0001f);
			}
			else
			{
				m_lingerCountdown -= 1.0;
			}
		}
		break;
	}
}





































// Draws nothing.
void TCamComBulletCamMode::RenderCameraDebug() // FUNCTION: SHH 0x10d02050
{
}


// Adds the title "RANGED MODE" and the camera's height to the debug text, but nothing about the bullet.
void TCamComBulletCamMode::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10d02060
{
	dStrings.Add(TColorString(g_colorCyan, "    << RANGED MODE >>"));
	TMatrix4 mat = TGO::GetCamera()->Mtx_GetWorld();
	TString TempString("Camera height = %f", mat.rl.y);
	dStrings.Add(TColorString(TempString));
}







// FUNCTION: SHH 0x10d02b50 ??_ETCamComBulletCamMode@@UAEPAXI@Z // Not emitted by the reconstructed callers.
// FUNCTION: SHH 0x10d03060 ??_E?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@UAEPAXI@Z // Body requires reconstruction. 
#include "SHV_CamComBulletCamMode.h"
#include "StdDynArray.hpp"

// FUNCTION: SHH 0x10d02c20 ??0?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@QAE@XZ

// FUNCTION: SHH 0x10d02ca0 ??1?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@UAE@XZ

// FUNCTION: SHH 0x10d02d90 ?OnHeapSwitch@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@UAEXXZ

// FUNCTION: SHH 0x10d02dd0 ?OnHeapReset@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@UAEXXZ

// FUNCTION: SHH 0x10d030a0 ?At@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@QAEAAPAUTDeathCamPos@TCamComBulletCamMode@@H@Z

// FUNCTION: SHH 0x10d03780 ?Add@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@QAEHABQAUTDeathCamPos@TCamComBulletCamMode@@@Z

// FUNCTION: SHH 0x10d038e0 ?Expand@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@AAEXH@Z

// FUNCTION: SHH 0x10d03980 ?MoveToNewBuffer@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@AAEXXZ

// FUNCTION: SHH 0x10d03a30 ?SetAllocLength@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@QAEXH@Z

// FUNCTION: SHH 0x10d03be0 ?Allocate@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@CAPAPAUTDeathCamPos@TCamComBulletCamMode@@H@Z

// FUNCTION: SHH 0x10d03c30 ?Erase@?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@QAEXPAPAUTDeathCamPos@TCamComBulletCamMode@@0@Z


// FUNCTION: SHH 0x10d027f0 ??0TCameraInterpPFF@@QAE@XZ
// FUNCTION: SHH 0x10d02a00 ??1TCameraInterpPFF@@QAE@XZ

// FUNCTION: SHH 0x10d02e90 ??$XML_ElementInstanceList@UTDeathCamPos@TCamComBulletCamMode@@UTDeathCamPositionController@@@TXMLPropertyFormatter@@QAEXABUTDeathCamPositionController@@AAU?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@H@Z
// FUNCTION: SHH 0x10d02ff0 ??$rtti_cast@UIAlex@@@@YAPAUIAlex@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x10d03190 ??$XML_ElementInstanceList@UTDeathCamPos@TCamComBulletCamMode@@UTDeathCamPositionController@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTDeathCamPositionController@@AAU?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@H@Z
// FUNCTION: SHH 0x10d03350 ??$XML_ElementInstanceList@UTDeathCamPos@TCamComBulletCamMode@@UTDeathCamPositionController@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@ABUTDeathCamPositionController@@AAU?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@H@Z
// FUNCTION: SHH 0x10d03470 ??$XML_ElementInstanceList@UTDeathCamPos@TCamComBulletCamMode@@UTDeathCamPositionController@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTDeathCamPositionController@@AAU?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@H@Z
// FUNCTION: SHH 0x10d03660 ??$XML_ElementInstanceList@UTDeathCamPos@TCamComBulletCamMode@@UTDeathCamPositionController@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@ABUTDeathCamPositionController@@AAU?$TArray@PAUTDeathCamPos@TCamComBulletCamMode@@@@H@Z

// FUNCTION: SHH 0x10d021e0 static ValidateName
