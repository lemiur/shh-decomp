#ifndef SHV_TSILENTHILLOPTIONS_H
#define SHV_TSILENTHILLOPTIONS_H

#include "StdString.h"
// Silent Hill debug settings for the console. Only the spline and vermin drawing settings are ever read.
struct TSilentHillOptions
{
	bool m_RenderAHO;
	bool m_EnableMouseSmoothing;
	bool m_RenderLedgeShimmyDebugInfo;
	bool m_RenderPushObjectGrid;
	bool m_bLoadPersistentData;
	bool m_bObjectSystemDebug;
	bool m_DrawSpline;
	float m_SplineIncrement;
	float m_SplineAccuracy;
	bool m_bVerminSystemDebug;
	bool m_bVerminDebug;
	bool m_bTipsActive;
	bool m_CivilianDebug;
	bool m_loadSessionFromIOP;
	int m_CameraIndex;
	int m_CombatCameraMode;
	int m_SaveSlot;
	int m_SaveGame;
	int m_CheckpointIndex;
	int m_lastMapIndex;
	int m_playerInputStreams[2];
	TString m_MapEntranceName;
	float m_headMinSpeed;
	float m_headMaxSpeed;
	float m_headMaxSpeedAtDist;
	float m_bodyMinSpeed;
	float m_bodyMaxSpeed;
	float m_bodyMaxSpeedAtDist;
	float m_maxLagDist;
	bool m_bDrawAimingSpheres;
	float m_raycastDistanceDown;
	float m_groundAscendingGain;
	float m_groundDescendingGain;
	float m_footPlantedGain;
	float m_footRaisedGain;
	float m_onOffGain;
	bool m_footPlacementOn;
	int unk78; // PC-only option initialized by the constructor.

	TSilentHillOptions();
};
// Turns off all debug drawing and tips, sets the default aiming speeds, and selects no save or checkpoint.
inline TSilentHillOptions::TSilentHillOptions() // FUNCTION: SHH 0x10dee1a0
{
	m_RenderAHO = false;
	m_EnableMouseSmoothing = false;
	m_CameraIndex = 0;
	m_CombatCameraMode = 1;
	m_lastMapIndex = 0;
	m_RenderLedgeShimmyDebugInfo = false;
	m_bLoadPersistentData = false;
	m_RenderPushObjectGrid = false;
	m_bObjectSystemDebug = false;
	m_CivilianDebug = false;
	m_loadSessionFromIOP = false;
	m_headMinSpeed = 0.1f;
	m_headMaxSpeed = 100.0f;
	m_headMaxSpeedAtDist = 700.0f;
	m_bodyMinSpeed = 0.1f;
	m_bodyMaxSpeed = 80.0f;
	m_bodyMaxSpeedAtDist = 900.0f;
	m_maxLagDist = 2000.0f;
	m_bDrawAimingSpheres = false;
	m_SaveSlot = -1;
	m_SaveGame = -1;
	m_CheckpointIndex = -1;
	m_playerInputStreams[0] = -1;
	m_playerInputStreams[1] = -1;
	m_DrawSpline = false;
	m_SplineIncrement = 0.25f;
	m_SplineAccuracy = 0.002f;
	m_bVerminSystemDebug = false;
	m_bVerminDebug = false;
	m_bTipsActive = false;
	unk78 = 0;
}

#endif
