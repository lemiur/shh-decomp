#include "RenderAPI.h"
#include "XMLHeader.h"
#include "VariableOperationNames.h"
#include "CameraPriorityNames.h"
#include "CameraDebugModes.h"
#include "HintBoundTypeNames.h"
#include "StdDynArray.hpp"
// include: c:\slayer\PC
#include <Slayer\standard\StdSortedArray.h>
#include "GObjects/ICinematicsManager.h"
#include "StdColor.h"
#include "StdFuncProfiler.h"
#include "ICharacterManager.h"
#include "StdRtti.h"
#include "StdStatistics.h"
#include "../../Slayer/StdGlobal/StdGlobalStream.h"
#include "StdMathVector.h"
#include "../../Slayer/StdAudio/StdAudioHierarchy.h"
#include "GameConsoleDebugDisplays.h"
#include "Manager_Object.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "GOTypes.h"
#include "StdSequenceOptimizers.hpp"
#include "../../Slayer/StdAudio/Compat/TSoundAPI.h"
#include "StdTimer.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd2DPrim.h"
TConsoleDebugDisplayActiveFX* TConsoleDebugDisplayActiveFX::s_pGlobal;
int TConsoleLayeredAnimationDebugInfo::dumpMode = 0;
bool TConsoleDebugDisplayTimer::s_bLogNextFrame = false;
bool TConsoleDebugDisplayStreaming::s_forceRender = false;
bool TConsoleDebugDisplayStreaming::s_bExpand = false;
bool TConsoleDebugDisplayAnimatedCamera::m_atLeastOneCameraPlayed = false;
TConsoleDebugDisplayTimer* TConsoleDebugDisplayTimer::s_pGlobal = 0;
int TConsoleDebugDisplayActiveFX::s_nSortOrder;
int TConsoleLayeredAnimationDebugInfo::expandIndex;
TConsoleDebugDisplayNetwork* TConsoleDebugDisplayNetwork::s_pGlobal = 0;
unsigned int TConsoleDebugDisplayTrigger::m_nLastEventID = 0;
int TConsoleDebugDisplayDialogLoad::nTrack = 0;
TConsoleDebugDisplayMemory* TConsoleDebugDisplayMemory::s_pGlobal = 0;
TConsoleDebugDisplayStatistics* TConsoleDebugDisplayStatistics::s_pGlobal = 0;
// include: c:\slayer\pc\slayer\engine\egraphics
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "Scene/RndScene.h"
#include "System/RndDisplayManager.h"
#include <stdlib.h>
#include "StdMathTrig.h"
#include "StdMemory.h"
#include "../../Slayer/Engine/eGraphics/system/rndDeviceManager.h"
#include "AIDebug.h"
#include "GObjects/IDirector.h"
#include "GObjects/CamComAnimatedCamera.h"
#include <dinput.h>
struct TStreamingBucketSizeMeter
{
	TRectangle rect;
	TRGBA color;
	bool bFill;
};
void Mem_QueryAllocations(unsigned int* pNews, unsigned int* pDeletes);
void* TConsoleDebugDisplayStreaming::displayHandle = 0;
#include "gameexec.h"
#include "GameUI.h"
#include "ICameraControl.h"
#include "ICharacter.h"
#include "TGameFacialAnimation.h"
static inline TEInterface* IEngine() { return IStandard->base.pIF; }
#include <stdio.h>
#include "GObjects/CharacterInventory.h"
#include "GObjects/IPickup.h"
#include "StdTextReader.h"
#include "AI.h"
static void GetTextColor(TColor& color, bool bActive, bool bSelected);
#include "../../Slayer/Engine/ENet/networkimplement.h"
#undef GetObject
#include "../../Slayer/Engine/eGraphics/Helpers/RndFont.h"
#include "StdThreadMgr.h"


#undef GetClassName
#include "GObjects/ICharacterProfile.h"
#include "IFXHandleManager.h"
#include "GObjects/IFXGroup.h"
#include "../../Slayer/Engine/eGraphics/particles/FXInstanceManager.h"
#include "IAudioManager.h"
#include "Slayer\standard\StdBitField.h"
#include "GObjects/TNavMeshRenderer.h"
#include "SrcCore\GCore\GOPhysics.h"
#include "AIMgr.h"
#include "Geometry/RndImm.h"
#include "GameInfoManager.h"
#include "GObjects/ILevelProperties.h"
#include "GObjects/ICutscene.h"
#include "GObjects/TCinematics.h"
#include "GObjects/TCinematic.h"
#include "../GMesh/GMAnimMesh.h"
#include "IUIManager.h"
#include "UIScreenItems.h"
#include "UIControllers.h"
#include "bindstrings.h"
#include "InstanceManager.h"
#include "GObjects/IStreamedCinematicManager.h"
#include "GObjects/DialogueEngine.h"
#include "StdPhoneme.h"
#include "../../Slayer/Engine/eGraphics/particles/FXParticleTemplate.h"
#include "../../Slayer/Engine/eGraphics/particles/FXParticleInstance.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
// Peak level and clipping ratio for up to eight channels of the sound debug display.
struct TSoundPeakMeter
{
	float fRMSPeakLevels[8];
	float fClippingRatio[8];
};
// GLOBAL: SHH 0x11a72a28
static TSoundPeakMeter m_PeakMeterData;
#include "GObjects/CharScriptImplement.h"
#include "GObjects/GCharGrappling.h"
#include "../GScriptCore/Style.h"
#include "../../Slayer/Tools/HavokTools/HavokSystem.h"
#include "System/RndMemory.h"
#include "TGCoreInterface.h"
#include "StdMem_util.h"
// Returns the label for a memory budget group, or "?" for an unknown one.
static inline const char* GetBudgetMemoryGroupName(TMemoryGroup group)
{
	switch (group)
	{
	case MEMORYGROUP_ENVIRONMENT_ART: return "<EnvironmentArt>";
	case MEMORYGROUP_CHARACTER_ART: return "<CharacterArt>";
	case MEMORYGROUP_SCRIPT_ANIMATION: return "<Script/Animation>";
	case MEMORYGROUP_LEVEL_DESIGN: return "<LevelDesign>";
	case MEMORYGROUP_CINEMATIC: return "<Cinematic>";
	case MEMORYGROUP_FX_UI: return "<FX/UI>";
	case MEMORYGROUP_AUDIO: return "<Audio>";
	case MEMORYGROUP_PROGRAMMING: return "<Code>";
	case MEMORYGROUP_RENDERER_SYSTEM: return "<RendererSystem>";
	case MEMORYGROUP_FIXED_OVERHEAD: return "<FixedOverhead>";
	case MEMORYGROUP_UNCATEGORIZED: return "<Uncategorized>";
	default: return "?";
	}
}


// Sorts script timers by name, ignoring case.
static int L_CompareScriptTimer(const TScriptTimer* t1, const TScriptTimer* t2) // FUNCTION: SHH 0x10177e30 static L_CompareScriptTimer
{ return StrICmp(t1->pName, t2->pName); }

// Writes a table of script timings to a debug window: for each script the total, player and highest time in
// microseconds, the number of samples after the first and the slowest character. Scripts below 2 microseconds
// in total are left out, unless their name starts with '<'. A non-zero accumTime is printed above the table.
static void L_WriteProfilers(TArray<TProfiler*>& dAllProfiler, TArray<TProfiler*>& dPlayerProfiler, void* m_hDbgWnd, int objectCount, const TVector2& vTextExtent, float accumTime, float averageAccumCount) // FUNCTION: SHH 0x101775f0 static L_WriteProfilers
{
	TArray<TScriptTimer> dTimer;
	for (int listIdx = 0; listIdx < 2; listIdx++)
	{
		TArray<TProfiler*>& dProf = (listIdx == 0) ? dAllProfiler : dPlayerProfiler;
		for (int i = 0; i < dProf.Length(); i++)
		{
			TProfiler* pProf = dProf[i];
			ASSERT(pProf->pDesc);
			float time = pProf->GetMicroseconds();
			bool found = false;
			for (int j = 0; j < dTimer.Length(); j++)
			{
				if (StrCmp(dTimer[j].pName, pProf->pDesc) == 0)
				{
					found = true;
					dTimer[j].numChars++;
					if (listIdx != 0)
						dTimer[j].playerTime += time;
					else
						dTimer[j].sumTime += time;
					if (time > dTimer[j].highVal)
					{
						dTimer[j].pHighChar = (ICharacter*)pProf->pAppData;
						dTimer[j].highVal = time;
					}
					break;
				}
			}
			if (!found)
			{
				TScriptTimer timer;
				timer.pName = pProf->pDesc;
				timer.sumTime = 0.0f;
				timer.playerTime = 0.0f;
				timer.numChars = 0;
				if (listIdx != 0)
					timer.playerTime = time;
				else
					timer.sumTime = time;
				timer.pHighChar = (ICharacter*)pProf->pAppData;
				timer.highVal = time;
				dTimer.Add(timer);
			}
		}
	}
	dTimer.Sort(L_CompareScriptTimer);
	TRGBA useColor(1.0f, 1.0f, 1.0f, 1.0f);
	TVector2 vOffset(0.0f, 0.0f);
	if (accumTime != 0.0)
	{
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("Total microseconds: %8.2f   Total miliseconds: %8.4f  (%.2f)", accumTime, accumTime / 1000.0, averageAccumCount).GetBufPtr(), vOffset, useColor, DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	}
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-23s  Cnt(%2d)  Player  Num\t   High", "Script (microseconds)", objectCount).GetBufPtr(), vOffset, useColor, DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-23s  -------  ------  ----  ------", "---------------------").GetBufPtr(), vOffset, useColor, DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;
	TString str;
	TString name;
	const char* pszName;
	for (int i = 0; i < dTimer.Length(); i++)
	{
		if (dTimer[i].pName[0] != '<' && dTimer[i].sumTime < 2.0)
			continue;
		if (StrLen(dTimer[i].pName) > 20)
		{
			name = dTimer[i].pName;
			name.SetLength(20);
			pszName = *name;
		}
		else
		{
			pszName = dTimer[i].pName;
		}
		str.Set("%-25s%6d  %6d  %4d\t %6d (%s : %s)", pszName, (int)dTimer[i].sumTime, (int)dTimer[i].playerTime, dTimer[i].numChars, (int)dTimer[i].highVal, *dTimer[i].pHighChar->m_SpeakerTag, dTimer[i].pHighChar->GetScriptName());
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *str, vOffset, useColor, DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	}
}
#include "../../Slayer/Tools/HavokTools/GNavMesh/tnavmesh.h"
#include "Scene/RndCamera.hpp"
#include "AIDatabase.h"
#include "AIGoalBase.h"
#include "AIPlanner.h"
#include "AIActionMgr.h"
#include "AIActionBase.h"
#include "AIMovement.h"
#include "IContainmentRegion.h"
#include "AITarget.h"
#include "AISquadMgr.h"
#include "AISquad.h"
#include "AIActivity.h"
#include "AIAttackMgr.h"
#include "AINavigationMgr_NavMesh.h"
#include "AIPathFinder.h"
#include "AIStateBase.h"
#include "AIEnumStrings.h"
#include "AIStimulusMgr.h"
#include "AIWorkingMemory.h"
#include "../GMesh/GMAnimMeshAHO.h"
#include "../../Slayer/Tools/HavokTools/GNavMesh/nm_pathnode.h"











// Starts with every section switched off and the cursor on "World Collision".
TConsoleDebugDisplayCollision::TConsoleDebugDisplayCollision() : m_eSection(SECTION_WorldCollision), m_bSectionEnabled() // FUNCTION: SHH 0x1015a560
{

}
// Draws the normal world again and allows full-screen effects.
void TConsoleDebugDisplayCollision::Hide() // FUNCTION: SHH 0x1015a5e0 // Verify the renderer flag accessor.
{
	TRndScene::SetActive(TRndScene::GetDefaultWorldListID(), true);
	TRndDisplayManager::DisableDebugRenderMode(RND_DEBUGMODE_NOFULLSCREENFX);
}
// Switches the sections on or off as stored in the collisionWindowSettings parameter.
void TConsoleDebugDisplayCollision::Show() // FUNCTION: SHH 0x1015a610 // Verify the retail collision section mask and loop.
{
	const int& settings = IStandard->base.pIF->pDynamicParams->collisionWindowSettings;
	for (unsigned int i = 0; i < SECTION_MAX; ++i)
	{
		m_bSectionEnabled[i] = ((1 << i) & settings) > 0;
	}
}
// Draws the menu, lets the arrow keys pick and toggle sections, and renders the enabled collision data.
void TConsoleDebugDisplayCollision::DrawDebugInfo(const TRectangle& rect, const TVector2& vTextExtent) // FUNCTION: SHH 0x1015a670
{
	TVector2 vOffset(0.0f, 0.0f);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "Menu", vOffset, TColor(255, 0, 255, 255), DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;

	int& windowSettings = IStandard->base.pIF->pDynamicParams->collisionWindowSettings;

	static const char* s_debugDisplaySectionNames[SECTION_MAX] =
	{
		"World Collision",
		"Static Objects",
		"Dynamic Objects",
		"Phantoms",
		"NavMesh",
		"  Show Nodes",
		"  Show Faces",
		"  Show Blocked",
		"  Show Sectors",
		"Meshes",
	};

	if (IEngine()->Input()->DebugKeyState(DIK_RIGHT) == 1 || IEngine()->Input()->DebugKeyState(DIK_LEFT) == 1)
	{
		m_bSectionEnabled[m_eSection] = !m_bSectionEnabled[m_eSection];
		if (m_bSectionEnabled[m_eSection])
			windowSettings |= (1 << m_eSection);
		else
			windowSettings &= ~(1 << m_eSection);
	}

	if (IEngine()->Input()->DebugKeyState(DIK_UP) == 2)
	{
		if (m_eSection > 0)
			m_eSection--;
		else
			m_eSection = SECTION_MAX - 1;
	}

	if (IEngine()->Input()->DebugKeyState(DIK_DOWN) == 2)
	{
		if (m_eSection < SECTION_MAX - 1)
			m_eSection++;
		else
			m_eSection = 0;
	}

	for (unsigned int iSection = 0; iSection < SECTION_MAX; iSection++)
	{
		char szSection[256] = { 0 };
		if (m_eSection == iSection)
			StrCat(szSection, " > ");
		else
			StrCat(szSection, "   ");

		StrCat(szSection, s_debugDisplaySectionNames[iSection]);
		StrCat(szSection, ": ");
		StrCat(szSection, m_bSectionEnabled[iSection] ? "On" : "Off");

		if (m_bSectionEnabled[iSection])
		{
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szSection, vOffset, TColor(255, 255, 255, 0), DBGALIGN_LEFT);
			vOffset.y += vTextExtent.y;
		}
		else
		{
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szSection, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
			vOffset.y += vTextExtent.y;
		}
	}

	int renderFlags = 0;
	if (m_bSectionEnabled[SECTION_Static])
		renderFlags |= 2;
	if (m_bSectionEnabled[SECTION_Dynamic])
		renderFlags |= 4;
	if (m_bSectionEnabled[SECTION_Phantoms])
		renderFlags |= 1;

	if (m_bSectionEnabled[SECTION_NavMesh])
	{
		TAIMgr::GetNavMeshRenderer()->RenderFlag_Unset(NMRENDER_SHOWNODES);
		TAIMgr::GetNavMeshRenderer()->RenderFlag_Unset(NMRENDER_SHOWFACEIDS);
		TAIMgr::GetNavMeshRenderer()->RenderFlag_Unset(NMRENDER_SHOWBLOCKED);
		TAIMgr::GetNavMeshRenderer()->RenderFlag_Unset(NMRENDER_SHOWSECTORS);
		TAIMgr::GetNavMeshRenderer()->RenderFlag_Set(NMRENDER_SHOWEDGES);

		if (m_bSectionEnabled[SECTION_NavMesh_ShowNodeIDs])
			TAIMgr::GetNavMeshRenderer()->RenderFlag_Set(NMRENDER_SHOWNODES);
		else if (m_bSectionEnabled[SECTION_NavMesh_ShowFaceIDs])
			TAIMgr::GetNavMeshRenderer()->RenderFlag_Set(NMRENDER_SHOWFACEIDS);

		if (m_bSectionEnabled[SECTION_NavMesh_ShowSectors])
			TAIMgr::GetNavMeshRenderer()->RenderFlag_Set(NMRENDER_SHOWSECTORS);
		if (m_bSectionEnabled[SECTION_NavMesh_ShowBlockedFaces])
			TAIMgr::GetNavMeshRenderer()->RenderFlag_Set(NMRENDER_SHOWBLOCKED);

		TAIMgr::GetNavMeshRenderer()->Render();
	}

	if (renderFlags)
		physics::debug::RenderScene(renderFlags);

	if (m_bSectionEnabled[SECTION_WorldCollision])
	{
		if (!physics::debug::DrawWorldCollision())
		{
			vOffset += vTextExtent.y;
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "Could not draw world collision data, may be out of memory", vOffset, TColor(255, 255, 0, 0), DBGALIGN_LEFT);
			vOffset.y += vTextExtent.y;
		}
	}

	if (!m_bSectionEnabled[SECTION_Meshes])
	{
		TRndScene::SetActive(TRndScene::GetDefaultWorldListID(), false);
		TRndDisplayManager::DisableDebugRenderMode(RND_DEBUGMODE_NOFULLSCREENFX);
	}
	else
	{
		TRndScene::SetActive(TRndScene::GetDefaultWorldListID(), true);
		TRndDisplayManager::EnableDebugRenderMode(RND_DEBUGMODE_NOFULLSCREENFX);
	}
}
































































































































































































// Sorts objects by distance to the player, nearest first, or to the world origin if there is no player.
int CompareCharacterDistance(IObject* const* p1, IObject* const* p2) // FUNCTION: SHH 0x1015aef0
{

	TVector center;
	if (TGO::GetPlayer())
		center = TGO::GetPlayer()->Mtx_GetWorld().rl;
	else
		center = TVector(0.0f, 0.0f, 0.0f);
	float fDist1 = ((*p1)->Mtx_GetWorld().rl - center).LengthSquared();
	float fDist2 = ((*p2)->Mtx_GetWorld().rl - center).LengthSquared();
	return static_cast<int>(fDist1 - fDist2);
}

















TArray<TRectangle> g_dConsoleBars; // GLOBAL: SHH 0x11a732a0
TArray<TColor> g_dBarColors; // GLOBAL: SHH 0x11a73540

// Draws a bar from vLow to vHigh (fractions of the space right of x) and adds it to g_dConsoleBars.
static void DrawBar(int x, int y, int height, float vLow, float vHigh, const TRGBA& color, bool bSolid, bool bAlpha) // FUNCTION: SHH 0x1016be70 static DrawBar
{
	TVector2 vCanvasExtent;
	TRectangle rect;
	float low, width;
	TRndDeviceManager::GetCanvasResolution(vCanvasExtent.x, vCanvasExtent.y, NULL);
	if (x < vCanvasExtent.x)
	{
		width = vCanvasExtent.x - x;
		low = vLow * width;
		x += (int)low;
		int barWidth = MMax(1, (int)(vHigh * width - low));

		rect.Set((float)x, (float)y, (float)MMin(barWidth, (int)width), (float)MMax(1, height));

		TRnd2DPrim::Rectangle(rect, bSolid, TColor(color), bAlpha, 0.0f, false, -1);

		g_dConsoleBars.Add(rect);
		g_dBarColors.Add(TColor(color));
	}
}
// Sorts objects by distance to the camera, nearest first; without a camera, to the player or the origin.
int CompareCharacterDistanceToCamera(IObject* const* p1, IObject* const* p2) // FUNCTION: SHH 0x1015aff0
{

	TVector center;
	if (TGO::GetCamera())
		center = TGO::GetCamera()->Mtx_GetWorld().rl;
	else if (TGO::GetPlayer())
		center = TGO::GetPlayer()->Mtx_GetWorld().rl;
	else
		center = TVector(0.0f, 0.0f, 0.0f);
	float fDist1 = ((*p1)->Mtx_GetWorld().rl - center).LengthSquared();
	float fDist2 = ((*p2)->Mtx_GetWorld().rl - center).LengthSquared();
	return static_cast<int>(fDist1 - fDist2);
}

































































// Sorts character profiles by total time, slowest first.
inline int TProfRecord::Sort(const TProfRecord* p1, const TProfRecord* p2) // FUNCTION: SHH 0x10197610
{
	if (p1->totalTime > p2->totalTime)
		return -1;
	else if (p1->totalTime == p2->totalTime)
		return 0;
	else
		return 1;
}






// Lists how many active characters there are of each script type, and the total. The header for the tick and
// render times is drawn as well, but the times themselves never are.
void TConsoleDebugDisplayActiveCharacters::DrawDebugInfo(const TRectangle& rect, const TVector2& textExtent) // FUNCTION: SHH 0x1015b120
{
	TVector2 offset(0.0f, 0.0f);
	static TString buf;
	static TArray<TProfRecord> sortedList;
	const TArray<TCharacterProfile*>& profilers = ((IActiveCharacterProfileManager*)IActiveCharacterProfileManager::GetSingleton())->GetActiveProfilers();

	sortedList.Clear();
	for (int i = 0; i < profilers.Length(); i++)
	{
		TProfRecord rec;
		rec.prof = profilers[i];
		rec.totalTime = rec.prof->GetTotalActiveTime();
		sortedList.Add(rec);
	}
	sortedList.Sort(TProfRecord::Sort);

	TColor yellow(0xffffff00);

	buf.Set("%-23s       Tick  FixedTick  CapTick  Render    Total", "Character");
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *buf, offset, yellow, DBGALIGN_LEFT);
	offset.y += textExtent.y;

	buf.Set("%-23s     ------  ---------  -------  ------  -------", "---------------------");
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *buf, offset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
	offset.y += textExtent.y;

	TColor lineColor(0xffffffff);

	static TArray<TCharTypeRecord> charTypes;
	charTypes.Clear();

	for (int i = 0, len = sortedList.Length(); i < len; i++)
	{
		TCharacterProfile* prof = sortedList[i].prof;
		ICharacter* ch = prof->m_pCharacter;

		bool found = false;
		for (int j = 0, len2 = charTypes.Length(); j < len2; j++)
		{
			if (StrCmp(ch->GetScriptName(), charTypes[j].name) == 0)
			{
				found = true;
				charTypes[j].count++;
				break;
			}
		}
		if (!found)
		{
			TCharTypeRecord rec;
			rec.count = 1;
			rec.name = ch->GetScriptName();
			charTypes.Add(rec);
		}

		float tickTime = prof->m_activeCharProfilers[0].GetMicroseconds();
		float fixedTickTime = prof->m_activeCharProfilers[1].GetMicroseconds();
		float capsuleTime = prof->m_activeCharProfilers[2].GetMicroseconds();
		float renderTime = prof->m_activeCharProfilers[3].GetMicroseconds();
		float totalTick = tickTime + fixedTickTime + capsuleTime;

		if (!TGO::WasRenderedThisFrame(prof->m_pCharacter))
			lineColor.Set(0xff999999);
		else
			lineColor.Set(0xffffffff);
	}

	offset.y += textExtent.y;

	int sum = 0;
	for (int i = 0, len = charTypes.Length(); i < len; i++)
	{
		sum += charTypes[i].count;
		buf.Set("%d %s", charTypes[i].count, charTypes[i].name);
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *buf, offset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		offset.y += textExtent.y;
	}
	buf.Set("Total = %d", sum);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *buf, offset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
	offset.y += textExtent.y;
}











// Starts without names and with both counts at 0.
inline TFXHandleRecord::TFXHandleRecord() : fxName(0), ownerName(0), active(0), inactive(0)
{
}


// Sorts effect records by their number of handles, active and inactive together, highest first.
inline int TFXHandleRecord::SortTotal(const TFXHandleRecord* p1, const TFXHandleRecord* p2) // FUNCTION: SHH 0x101977c0
{
	int total1 = p1->active + p1->inactive;
	int total2 = p2->active + p2->inactive;
	if (total1 > total2)
		return -1;
	else if (total1 == total2)
		return 0;
	else return 1;
}
inline int TFXHandleRecord::SortInactive(const TFXHandleRecord* p1, const TFXHandleRecord* p2) // FUNCTION: SHH 0x10197820
{
	if (p1->inactive > p2->inactive)
		return -1;
	else if (p1->inactive == p2->inactive)
		return 0;
	else return 1;
}
inline int TFXHandleRecord::SortActive(const TFXHandleRecord* p1, const TFXHandleRecord* p2) // FUNCTION: SHH 0x10197860
{
	if (p1->active > p2->active)
		return -1;
	else if (p1->active == p2->active)
		return 0;
	else
		return 1;
}


// Makes this the global instance of the window.
TConsoleDebugDisplayActiveFX::TConsoleDebugDisplayActiveFX() // FUNCTION: SHH 0x1015b6d0
{
	s_pGlobal = this;
}
// Switches the sort order of the effects list (total, inactive, active) with the arrow or numpad keys.
void TConsoleDebugDisplayActiveFX::Tick(float elapsed) // FUNCTION: SHH 0x1015b740
{
	if (IEngine()->Input()->DebugKeyState(DIK_UP) == 1 || IEngine()->Input()->DebugKeyState(DIK_NUMPAD8) == 1 ||
		IEngine()->Input()->DebugKeyState(DIK_RIGHT) == 1 || IEngine()->Input()->DebugKeyState(DIK_NUMPAD6) == 1)
	{
		if (--s_nSortOrder < 0)
			s_nSortOrder = 2;
	}
	else if (IEngine()->Input()->DebugKeyState(DIK_DOWN) == 1 || IEngine()->Input()->DebugKeyState(DIK_NUMPAD2) == 1 ||
		IEngine()->Input()->DebugKeyState(DIK_LEFT) == 1 || IEngine()->Input()->DebugKeyState(DIK_NUMPAD4) == 1)
	{
		if (++s_nSortOrder >= 3)
			s_nSortOrder = 0;
	}
}


// Shows how many of the 700 effect handles are in use, the current and peak instance counts, and a table of at
// most 60 rows with the active and inactive handles of each effect group and owner. Rows without an active
// handle are grey.
void TConsoleDebugDisplayActiveFX::DrawDebugInfo(const TRectangle& rect, const TVector2& textExtent) // FUNCTION: SHH 0x1015bb20
{
	TVector2 offset(0.0f, 0.0f);

	const TArray<TFXHandle*>& activeFX = ((IFXHandleManager*)IFXHandleManager::GetSingleton())->GetActiveFX();

	static TArray<TFXHandleRecord> records;
	records.Clear();

	for (int i = 0; i < activeFX.Length(); i++)
	{
		TFXHandle* pHandle = activeFX[i];
		const char* fxName = *pHandle->GetFXGroup()->GetGroupName();
		const char* ownerName = pHandle->m_ownerTypeName;
		bool active = pHandle->IsEffectActive();

		bool found = false;
		for (int j = 0, len2 = records.Length(); j < len2; j++)
		{
			TFXHandleRecord& rec = records[j];
			if (StrICmp(fxName, rec.fxName) == 0 && (ownerName == rec.ownerName || (ownerName && StrICmp(ownerName, rec.ownerName) == 0)))
			{
				found = true;
				if (active)
					rec.active++;
				else
					rec.inactive++;
				break;
			}
		}
		if (!found)
		{
			TFXHandleRecord rec;
			rec.fxName = fxName;
			rec.ownerName = ownerName;
			if (active)
				rec.active++;
			else
				rec.inactive++;
			records.Add(rec);
		}
	}

	static TString buf;
	buf.Empty();

	buf.Set("FX handles allocated: %d / %d", activeFX.Length(), 700);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *buf, offset, TColor(0xffffff00), DBGALIGN_LEFT);
	offset.y += textExtent.y;
	buf.Set("Instances active: p:%d m:%d", TFXEffectsInstanceManager::GetInstanceActive(1), TFXEffectsInstanceManager::GetInstanceActive(2));
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *buf, offset, TColor(0xffffff00), DBGALIGN_LEFT);
	offset.y += textExtent.y;
	buf.Set("Instance peaks: p:%d m:%d", TFXEffectsInstanceManager::GetInstancePeak(1), TFXEffectsInstanceManager::GetInstancePeak(2));
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *buf, offset, TColor(0xffffff00), DBGALIGN_LEFT);
	offset.y += textExtent.y;

	switch (s_nSortOrder)
	{
	case 0:
		buf.Set("%-25s  %-20s  Active  Inactive", "FX Group", "Owner");
		records.Sort(TFXHandleRecord::SortTotal);
		break;
	case 1:
		buf.Set("%-25s  %-20s  Active  *Inactive", "FX Group", "Owner");
		records.Sort(TFXHandleRecord::SortInactive);
		break;
	case 2:
		buf.Set("%-25s  %-20s  *Active  Inactive", "FX Group", "Owner");
		records.Sort(TFXHandleRecord::SortActive);
		break;
	}
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *buf, offset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
	offset.y += textExtent.y;

	buf.Set("%-25s  %-20s  --------  --------", "-------------------------", "--------------------");
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *buf, offset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
	offset.y += textExtent.y;

	TColor lineColor(0xffffffff);
	TColor yellow(0xffffff00);

	int maxRecs = 60;
	for (int i = 0, len = MMin(records.Length(), maxRecs); i < len; i++)
	{
		TFXHandleRecord& rec = records[i];
		if (rec.active <= 0)
			lineColor.Set(0xff999999);
		else
			lineColor.Set(0xffffffff);
		buf.Set("%-25s  %-20s  %8d  %8d", rec.fxName, rec.ownerName, rec.active, rec.inactive);
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *buf, offset, lineColor, DBGALIGN_LEFT);
		offset.y += textExtent.y;
	}
	offset.y += textExtent.y;
}














// Returns the living AI character nearest to the camera whose AI is enabled, or NULL if there is none. Ghosted
// characters are skipped. Without a camera, the distance is measured from the player or the world origin.
ICharacter* TConsoleDebugDisplayGOAP::GetCharacterClosestToCamera() // FUNCTION: SHH 0x1015c1e0
{
	float bestDist = 1e12f;
	ICharacter* pClosestChar = NULL;
	TArray<IObject*> dList;
	TGO::List_GetNearObject(dList, TProximity(), ICharacter::GetClassScriptDef(), true, (unsigned int)-1, false);

	ICameraControlManager* pCamera = rtti_cast<ICameraControlManager>(TGO::GetCamera());
	TVector center;
	if (pCamera)
		center = pCamera->Mtx_GetPosition();
	else if (TGO::GetPlayer())
		center = TGO::GetPlayer()->Mtx_GetPosition();
	else
		center.Set(0.0f, 0.0f, 0.0f);

	for (int n = 0; n < dList.Length(); ++n)
	{
		ICharacter* pChar = (ICharacter*)dList.At(n);
		if (pChar->IsAIControlled() && pChar->m_health.current > 0.0 && !pChar->Ghosted())
		{
			float dist = (pChar->Mtx_GetPosition() - center).LengthSquared();
			if (dist < bestDist && pChar->GetAI() && pChar->GetAI()->Enabled())
			{
				pClosestChar = (ICharacter*)dList.At(n);
				bestDist = dist;
			}
		}
	}

	return pClosestChar;
}





















// Sorts AI debug messages by time, newest first.
int TConsoleDebugDisplayGOAP::MessageSortFunction(const TAIDebugMsg** p1, const TAIDebugMsg** p2) // FUNCTION: SHH 0x1015c540 // Verify the saved message and timestamp locals.
{

	const TAIDebugMsg* pMsg1 = *p1;
	const TAIDebugMsg* pMsg2 = *p2;
	float fMsgTime1 = pMsg1->m_fTime;
	float fMsgTime2 = pMsg2->m_fTime;

	if (fMsgTime1 < fMsgTime2)
		return 1;
	else if (fMsgTime1 > fMsgTime2)
		return -1;
	else
		return 0;
}

// Shows the AI state of the living AI character nearest to the camera: goal, action, brain values and position.
// The left and right keys pick a second page (trace, plan, target and squad, senses, attacks, navigation), and
// up, down, Page Up and Page Down scroll the trace. Also marks the character's head and chest in the world. The
// K key logs the navigation mesh face nearest to the camera.
void TConsoleDebugDisplayGOAP::DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent) // FUNCTION: SHH 0x1015c5b0
{
	if (IEngine()->Input()->DebugKeyState(DIK_K) == 1)
	{
		TNMFaceLocater face;
		float dist;
		TNavMesh::GetInstance()->FindNearestFace(TRndCamera::GetCurrent()->GetMatrix().rl, face, dist);
		if (face.IsValid())
			Log(TString("Face: %d", face.m_face));
		else
			Log("No face");
	}

	TVector2 vOffset(0.0f, 0.0f);

	ICharacter* pCharacter = GetCharacterClosestToCamera();

	TAIDB_ConstantsRecord* pConstantsDB = TAIDatabaseMgr::GetInstance()->GetConstantsRecord();

	int debugFlags = TAIDebugMgr::m_nDebugLevelFlags;

	char szBuffer[256] = { 0 };
	sprintf(szBuffer, "Debug: ");
	if (debugFlags & AIDEBUG_FLAG_SHOWGENERAL) strcat(szBuffer, "Gn,");
	if (debugFlags & AIDEBUG_FLAG_SHOWACTIONS) strcat(szBuffer, "Ac,");
	if (debugFlags & AIDEBUG_FLAG_SHOWGOALS) strcat(szBuffer, "Go,");
	if (debugFlags & AIDEBUG_FLAG_SHOWPLANNING) strcat(szBuffer, "Pl,");
	if (debugFlags & AIDEBUG_FLAG_SHOWTARGETING) strcat(szBuffer, "Tg,");
	if (debugFlags & AIDEBUG_FLAG_SHOWSENSING) strcat(szBuffer, "Sn,");
	if (debugFlags & AIDEBUG_FLAG_SHOWASTAR) strcat(szBuffer, "As,");
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 0, 187, 187), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
	memset(szBuffer, 0, sizeof(szBuffer));

	if (!pCharacter)
	{
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "No NPCs found", vOffset, TColor(255, 255, 255, 0), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
		return;
	}
	else if (!pCharacter->IsAIControlled())
	{
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "Not AI controlled", vOffset, TColor(255, 255, 255, 0), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
		return;
	}
	else if (!pCharacter->GetAI())
	{
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "No AI", vOffset, TColor(255, 255, 255, 0), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
		return;
	}
	else if (!pCharacter->GetAI()->Enabled())
	{
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "AI not enabled", vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
		return;
	}

	if (IEngine()->Input()->DebugKeyState(DIK_RIGHT) == 1 && m_eState < Nav)
		m_eState++;

	if (IEngine()->Input()->DebugKeyState(DIK_LEFT) == 1 && m_eState > 0)
		m_eState--;

	if (IEngine()->Input()->DebugKeyState(DIK_UP) == 2)
		m_nTraceOffset--;

	if (IEngine()->Input()->DebugKeyState(DIK_DOWN) == 2)
		m_nTraceOffset++;

	if (IEngine()->Input()->DebugKeyState(DIK_NEXT) == 1)
		m_nTraceOffset += 20.0f;

	if (IEngine()->Input()->DebugKeyState(DIK_PRIOR) == 1)
		m_nTraceOffset -= 20.0f;

	if (m_nTraceOffset < 0)
		m_nTraceOffset = 0;

	TAI* pAI = pCharacter->GetAI();

	memset(szBuffer, 0, sizeof(szBuffer));
	sprintf(szBuffer, "%-14s (%d)", pCharacter->GetScriptName(), pCharacter->GetID());
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;

	memset(szBuffer, 0, sizeof(szBuffer));
	sprintf(szBuffer, "%-18s %.2fs", "Current Time:", TAITools::GetElapsedTime());
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
	memset(szBuffer, 0, sizeof(szBuffer));
	sprintf(szBuffer, "%-18s %.2fs", "Since Plan:", TAITools::GetElapsedTime() - pAI->GetBrain()->Get_LastPlanTime());
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
	memset(szBuffer, 0, sizeof(szBuffer));
	sprintf(szBuffer, "%-18s %.2fs", "Since Sensors:", TAITools::GetElapsedTime() - pAI->GetBrain()->Get_LastSensorUpdateTime());
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
	memset(szBuffer, 0, sizeof(szBuffer));
	sprintf(szBuffer, "%-18s %.2fs", "Since Stick Press:", TAITools::GetElapsedTime() - pAI->GetBrain()->Get_LastStickPressTime());
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;

	for (unsigned int iLine = 0; iLine < pAI->m_debugLines.Length(); iLine += 2)
	{
		TVector& vFrom = pAI->m_debugLines.At(iLine);
		TVector& vTo = pAI->m_debugLines.At(iLine + 1);
		TRnd3DPrim::Line(vFrom, vTo, 1.0f, TRGB(1.0f, 0.0f, 0.0f), false, -1);
	}

	const TAIGoalBase* pCurrentGoal = NULL;
	TAIPlan* pCurrentPlan = NULL;
	TArray<TString> dGoalMsgs;
	TArray<TString> dActionMsgs;
	TArray<TAIActionBase*> dPlanActions;
	pCurrentGoal = pAI->GetBrain()->Get_CurrentGoal();
	if (pCurrentGoal)
		pCurrentGoal->DebugText(dGoalMsgs, pAI);
	else
		dGoalMsgs.Add("(No Plan/Goal)");

	pCurrentPlan = pAI->GetBrain()->Get_CurrentPlan();
	if (pCurrentPlan)
	{
		int iStep = pCurrentPlan->m_iPlanStep;
		if (iStep >= 0 && iStep < pCurrentPlan->m_dAIPlanSteps.Length())
		{
			EAIActionType eAction = pCurrentPlan->m_dAIPlanSteps[iStep]->eAIAction;
			TAIActionBase* pAction = TAIMgr::GetActionMgr()->GetAIAction(eAction);
			if (pAction)
			{
				pAction->DebugText(dActionMsgs, pAI);
				dPlanActions.Add(pAction);
			}
		}
	}
	if (dActionMsgs.Length() == 0)
		dActionMsgs.Add("(No Plan/Action)");

	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "-Goal-----------------------------", vOffset, TColor(255, 170, 221, 170), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
	for (int iGoalMsg = 0; iGoalMsg < dGoalMsgs.Length(); iGoalMsg++)
		{ IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, dGoalMsgs.At(iGoalMsg).GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y; }
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "-Action---------------------------", vOffset, TColor(255, 170, 221, 170), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
	for (int iActionMsg = 0; iActionMsg < dActionMsgs.Length(); iActionMsg++)
		{ IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, dActionMsgs.At(iActionMsg).GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y; }

	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "-State----------------------------", vOffset, TColor(255, 170, 221, 170), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
	memset(szBuffer, 0, sizeof(szBuffer));
	static TArray<TString> dStateMsgs;
	dStateMsgs.Clear();
	for (unsigned int iState = 0; iState < TAITools::GetNumStates(); iState++)
	{
		TAIStateBase* pState = pAI->GetActiveState((EAIState)iState);
		if (pState)
		{
			StrCat(szBuffer, TString("%s [%s] (%s)", TAITools::StateNameFromEnum((EAIState)iState), pState->m_sStateName.ToCharPtr(), s_stateStatusNames[pState->GetStatus()]).GetBufPtr());
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
			pState->DebugText(dStateMsgs, pAI);
			for (unsigned int iText = 0; iText < dStateMsgs.Length(); iText++)
				{ IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, dStateMsgs.At(iText).GetBufPtr(), vOffset, TColor(255, 221, 221, 221), DBGALIGN_LEFT); vOffset.y += vTextExtent.y; }
		}
	}

	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "-Character-Info-------------------", vOffset, TColor(255, 170, 221, 170), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
	memset(szBuffer, 0, sizeof(szBuffer));
	sprintf(szBuffer, "Awareness: %s", TAITools::AwarenessNameFromEnum(pAI->GetBrain()->Get_Awareness()));
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
	memset(szBuffer, 0, sizeof(szBuffer));
	sprintf(szBuffer, "NavStatus: %s", TAITools::NavStatusNameFromEnum(pAI->GetBrain()->Get_NavStatus()));
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
	memset(szBuffer, 0, sizeof(szBuffer));
	sprintf(szBuffer, "NavMode:   %s", TAITools::NavModeNameFromEnum(pAI->GetBrain()->Get_NavMode()));
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;

	if (pConstantsDB->m_dAggressionLevels.Length() > 0)
	{
		memset(szBuffer, 0, sizeof(szBuffer));
		sprintf(szBuffer, "Aggression:   %s", pConstantsDB->m_dAggressionLevels[pAI->GetBrain()->Get_AggressionLevel()].ToCharPtr());
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
	}

	memset(szBuffer, 0, sizeof(szBuffer));
	sprintf(szBuffer, "Confidence:   %.2f", pAI->GetBrain()->Get_Confidence() - 100.0);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;

	memset(szBuffer, 0, sizeof(szBuffer));
	sprintf(szBuffer, "PathType:  %s", TAITools::PathTypeNameFromEnum(pAI->GetBrain()->Get_PathType()));
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
	memset(szBuffer, 0, sizeof(szBuffer));
	sprintf(szBuffer, "MemFacts:  %d", pAI->GetWorkingMemory()->GetFactList().Length());
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
	memset(szBuffer, 0, sizeof(szBuffer));
	sprintf(szBuffer, "Urgency:   %s", s_urgencyValues[pAI->GetBrain()->Get_MoveUrgency()]);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
	memset(szBuffer, 0, sizeof(szBuffer));
	sprintf(szBuffer, "Movement Rigidity: %.2f", pAI->GetBrain()->Get_MovementRigidity());
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
	memset(szBuffer, 0, sizeof(szBuffer));
	sprintf(szBuffer, "Drive Vars: A=%.2f, B=%.2f, G=%.2f", pAI->GetBrain()->Get_AlphaDrive(), pAI->GetBrain()->Get_BetaDrive(), pAI->GetBrain()->Get_GammaDrive());
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
	memset(szBuffer, 0, sizeof(szBuffer));
	sprintf(szBuffer, "Optimization: %.2f", pAI->GetBrain()->Get_OptimizationDelayFactor());
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
	memset(szBuffer, 0, sizeof(szBuffer));
	sprintf(szBuffer, "Plans: %d, Paths: %d, CN: %d, W: %d", TAIDebugMgr::GetNumPlans(pAI), TAIDebugMgr::GetNumPaths(pAI), TAIDebugMgr::GetNumClosestNodes(pAI), TAIDebugMgr::GetNumWalkable(pAI));
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;

	bool bTask = false;
	const TArray<TAIWMFact*>& lst = pAI->GetWorkingMemory()->GetFactList();
	TAIWMFact* pFactTask = NULL;
	for (unsigned int q = 0; q < lst.Length(); q++)
	{
		pFactTask = lst.At(q);
		if (pFactTask->GetFactType() == FACT_Task)
		{
			bTask = true;
			break;
		}
	}
	if (bTask && pFactTask)
	{
		memset(szBuffer, 0, sizeof(szBuffer));
		sprintf(szBuffer, "Task: Yes, %d ", pFactTask->IsSet(TAIWMFact::FACTMASK_TargetObject) ? pFactTask->GetTargetObject() : 0);
		if (pFactTask && pFactTask->IsSet(TAIWMFact::FACTMASK_FactFlags) && (pFactTask->GetFactFlags() & FLAG_Scripted) > 0)
			strcat(szBuffer, "(Scripted)");
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
	}
	else
	{
		memset(szBuffer, 0, sizeof(szBuffer));
		sprintf(szBuffer, "Task: No ");
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
	}

	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "-Positional-Data------------------", vOffset, TColor(255, 170, 221, 170), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
	const TVector& vFacing = pAI->m_pCharacter->m_intendedFacingDir;
	const TVector& vDest = pAI->GetBrain()->Get_DestPos();
	const TVector& vPos = pAI->GetPosition();
	memset(szBuffer, 0, sizeof(szBuffer));
	sprintf(szBuffer, "Facing:    %4.2f,%4.2f,%4.2f", vFacing.x, vFacing.y, vFacing.z);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
	memset(szBuffer, 0, sizeof(szBuffer));
	sprintf(szBuffer, "Dest:      %4.2f,%4.2f,%4.2f", vDest.x, vDest.y, vDest.z);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
	memset(szBuffer, 0, sizeof(szBuffer));
	sprintf(szBuffer, "Pos:       %4.2f,%4.2f,%4.2f", vPos.x, vPos.y, vPos.z);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
	memset(szBuffer, 0, sizeof(szBuffer));
	sprintf(szBuffer, "Face:       %d/%d", pAI->GetBrain()->Get_NavMeshFace().m_area, pAI->GetBrain()->Get_NavMeshFace().m_face);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;

	if (pAI->GetBrain()->Get_TargetObject())
	{
		memset(szBuffer, 0, sizeof(szBuffer));
		sprintf(szBuffer, "Dist. From Enemy: %.2f", pAI->GetBrain()->Get_DistanceToEnemy());
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
	}

	if (pAI->GetBrain()->Get_ContainmentRegion())
	{
		memset(szBuffer, 0, sizeof(szBuffer));
		sprintf(szBuffer, "Contained To: %d (%s)", pAI->GetBrain()->Get_ContainmentRegion()->GetID(), TAITools::HintTypeNameFromEnum(pAI->GetBrain()->Get_ContainmentRegion()->GetHintType()));
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
	}

	if (pAI->GetCurrentHint(false))
	{
		memset(szBuffer, 0, sizeof(szBuffer));
		sprintf(szBuffer, "At Hint: %d (%s)", pAI->GetCurrentHint(false)->GetID(), TAITools::HintTypeNameFromEnum(pAI->GetCurrentHint(false)->GetHintType()));
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
	}
	else if (pAI->GetBrain()->Get_DestinationHint())
	{
		memset(szBuffer, 0, sizeof(szBuffer));
		TAIWMFact factHintTask;
		factHintTask.SetFactType(FACT_Task, 1.0f);
		factHintTask.SetTargetObject(pAI->GetBrain()->Get_DestinationHint()->GetID(), 1.0f);
		TAIWMFact* pFactHint = pAI->GetWorkingMemory()->FindWMFact(factHintTask);
		if (pFactHint)
			sprintf(szBuffer, "Dest Hint: %d (%s)", pAI->GetBrain()->Get_DestinationHint()->GetID(), TAITools::HintTypeNameFromEnum(pAI->GetBrain()->Get_DestinationHint()->GetHintType()));
		else
			sprintf(szBuffer, "Dest Hint (Task): %d (%s)", pAI->GetBrain()->Get_DestinationHint()->GetID(), TAITools::HintTypeNameFromEnum(pAI->GetBrain()->Get_DestinationHint()->GetHintType()));
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
	}

	if (pAI->GetBrain()->Get_TargetVisibleFromEye())
		TRnd3DPrim::Line(TGO::GetEyeLocation(pAI->m_pCharacter), pAI->GetTarget()->GetVisiblePosition(), 0.2f, TRGB(1.0f, 0.0f, 1.0f), false, -1);

	if (pAI->m_pCharacter)
	{
		TVector vDummy;
		TMatrix4 bone;
		TAnimationAPI::Skel_GetBoneTransformInWorldSpace(pAI->m_pCharacter->m_pMesh->GetSkelInst(), pAI->m_pCharacter->m_chestBoneIndex, bone);
		bone.Get_Matrix3()->ExtractScale(&vDummy);
		TRnd3DPrim::Sphere(bone, 3.0f, TRGBA(1.0f, 0.0f, 1.0f, 1.0f), 12, 6, false, true, -1);

		TAnimationAPI::Skel_GetBoneTransformInWorldSpace(pAI->m_pCharacter->m_pMesh->GetSkelInst(), pAI->m_pCharacter->m_headtrackmgr.HeadBoneIndex(), bone);
		TRnd3DPrim::Sphere(bone, 3.0f, TRGBA(1.0f, 1.0f, 1.0f, 0.0f), 12, 6, false, true, -1);
		bone.Get_Matrix3()->ExtractScale(&vDummy);
		TRnd3DPrim::CoordinateSystem(bone, TVector(12.0f, 12.0f, 12.0f), TVector(0.0f, 0.0f, 0.0f), 1.5f, true, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), TRGBA(1.0f, 0.0f, 1.0f, 0.0f), TRGBA(1.0f, 0.0f, 0.0f, 1.0f), -1);
	}

	ICameraControlManager* pCamera = rtti_cast<ICameraControlManager>(TGO::GetCamera());

	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "-System-Info----------------------", vOffset, TColor(255, 170, 221, 170), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
	TString sStim;
	TAIMgr::GetStimulusMgr()->DebugText(sStim, pAI);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *sStim, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
	memset(szBuffer, 0, sizeof(szBuffer));
	sprintf(szBuffer, "Squads: %d", TAIMgr::GetSquadMgr()->GetNumSquads());
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;

	TAIDebugMgr::DeleteOldMessages(90.0f, pAI, 300);
	TAIDebugMgr::DeleteOldMessages(90.0f, NULL, 300);

	TArray<TAIDebugMsg*> dTraceMessages;
	TArray<TAIDebugMsg*> dSenseMessages;
	TArray<TAIDebugMsg*> dTargetMessages;
	TArray<TString> dTargetMsgs;
	TAIDebugMsg* pMsg = NULL;
	TAITarget* pTarget = NULL;
	int nNumMessages = 0; // R36: never read; the X360 _d build has the same local

	vOffset.y += 20.0;

	for (int i = 0; s_aiDebugStateNames[i]; i++)
	{
		float fWidth = TRndFont::GetASCIIStringWidth(NULL, s_aiDebugStateNames[i], 0.5f);
		if (i == m_eState)
			{ IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, s_aiDebugStateNames[i], vOffset, TColor(255, 255, 255, 0), DBGALIGN_LEFT); vOffset.y += vTextExtent.y; vOffset.y -= vTextExtent.y; vOffset.x += fWidth + 20.0; }
		else
			{ IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, s_aiDebugStateNames[i], vOffset, TColor(255, 221, 221, 221), DBGALIGN_LEFT); vOffset.y += vTextExtent.y; vOffset.y -= vTextExtent.y; vOffset.x += fWidth + 20.0; }
	}

	vOffset.x = 300.0f;
	vOffset.y = 0.0f;

	unsigned int iMsg = 0;

	pMsg = TAIDebugMgr::GetMessages(pAI);
	while (pMsg)
	{
		if ((pMsg->m_debugLevel & (AIDEBUG_FLAG_SHOWGENERAL | AIDEBUG_FLAG_SHOWACTIONS | AIDEBUG_FLAG_SHOWGOALS | AIDEBUG_FLAG_SHOWPLANNING | AIDEBUG_FLAG_SHOWASTAR)) > 0)
			dTraceMessages.Add(pMsg);
		else if ((pMsg->m_debugLevel & AIDEBUG_FLAG_SHOWTARGETING) > 0)
			dTargetMessages.Add(pMsg);
		else if ((pMsg->m_debugLevel & AIDEBUG_FLAG_SHOWSENSING) > 0)
			dSenseMessages.Add(pMsg);
		pMsg = pMsg->m_pNext;
	}

	pMsg = TAIDebugMgr::GetMessages(NULL);
	while (pMsg)
	{
		if ((pMsg->m_debugLevel & (AIDEBUG_FLAG_SHOWGENERAL | AIDEBUG_FLAG_SHOWACTIONS | AIDEBUG_FLAG_SHOWGOALS | AIDEBUG_FLAG_SHOWPLANNING | AIDEBUG_FLAG_SHOWASTAR)) > 0)
			dTraceMessages.Add(pMsg);
		else if ((pMsg->m_debugLevel & AIDEBUG_FLAG_SHOWTARGETING) > 0)
			dTargetMessages.Add(pMsg);
		else if ((pMsg->m_debugLevel & AIDEBUG_FLAG_SHOWSENSING) > 0)
			dSenseMessages.Add(pMsg);
		pMsg = pMsg->m_pNext;
	}

	TAISquad* pSquad = NULL;
	unsigned int squadID = (unsigned int)-1;
	const scripting::TSequence* pPlannedAttack = NULL;
	const scripting::TSequence* pCurrentAttack = NULL;

	const TArray<TAITrans>& dTransList = pCharacter->pState->GetTransList();

	switch (m_eState)
	{
	case ShowTrace:
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "-Trace-----------", vOffset, TColor(255, 170, 221, 170), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
		if (m_nTraceOffset > dTraceMessages.Length())
			m_nTraceOffset = dTraceMessages.Length();
		memset(szBuffer, 0, sizeof(szBuffer));
		sprintf(szBuffer, "(Showing %d+)", m_nTraceOffset + 1);
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 221, 221, 221), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
		for (iMsg = m_nTraceOffset; iMsg < dTraceMessages.Length(); iMsg++)
		{
			TAIDebugMsg* pMsg = dTraceMessages.At(iMsg);
			memset(szBuffer, 0, sizeof(szBuffer));
			sprintf(szBuffer, "%-5.2f: %s", pMsg->m_fTime, pMsg->m_debugMsg.GetBufPtr());
			if (pMsg->m_pAI)
				{ IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y; }
			else
				{ IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 221, 221, 221), DBGALIGN_LEFT); vOffset.y += vTextExtent.y; }
			if (iMsg - m_nTraceOffset > 300)
				break;
		}
		m_nPrevTraceCount = dTraceMessages.Length();
		break;

	case Plan:
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "-Plan----------", vOffset, TColor(255, 170, 221, 170), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "Steps:", vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
		if (pCurrentPlan)
		{
			for (int iStep = 0; iStep < pCurrentPlan->m_dAIPlanSteps.Length(); iStep++)
			{
				TAIActionBase* pAction = TAIMgr::GetActionMgr()->GetAIAction(pCurrentPlan->m_dAIPlanSteps[iStep]->eAIAction);
				if (pAction && iStep == pCurrentPlan->m_iPlanStep)
					{ IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TAITools::ActionNameFromEnum(pAction->m_eActionType), vOffset, TColor(255, 255, 255, 0), DBGALIGN_LEFT); vOffset.y += vTextExtent.y; }
				else if (pAction)
					{ IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TAITools::ActionNameFromEnum(pAction->m_eActionType), vOffset, TColor(255, 221, 221, 221), DBGALIGN_LEFT); vOffset.y += vTextExtent.y; }
			}
		}
		break;

	case Target:
		if (pAI->m_pCharacter->GetEnemy(false))
		{
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "-Enemy Attack Status---", vOffset, TColor(255, 170, 221, 170), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
			TString statusSummary; // R36: never used; the X360 _d build has the same local
			unsigned int flags = pAI->GetBrain()->Get_MeleeTargetStatusFlags();
			memset(szBuffer, 0, sizeof(szBuffer));
			if (flags & 1) strcat(szBuffer, "attacking,");
			if (flags & 2) strcat(szBuffer, "blocking,");
			if (flags & 8) strcat(szBuffer, "down,");
			if (flags & 0x10) strcat(szBuffer, "facedown,");
			if (flags & 0x20) strcat(szBuffer, "dead,");
			if (flags & 0x40) strcat(szBuffer, "grappled1,");
			if (flags & 0x80) strcat(szBuffer, "grappled2,");
			if (flags & 0x100) strcat(szBuffer, "atk_by_us,");
			if (flags & 0x200) strcat(szBuffer, "atk_by_else,");
			if (flags & 0x400) strcat(szBuffer, "recovered,");
			if (flags & 0x800) strcat(szBuffer, "reacting,");
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
		}

		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "-Squad------", vOffset, TColor(255, 170, 221, 170), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
		squadID = TAIMgr::GetSquadMgr()->GetSquadID(pAI);
		if (squadID != (unsigned int)-1)
		{
			pSquad = TAIMgr::GetSquadMgr()->FindSquad(squadID);
			if (pSquad)
			{
				memset(szBuffer, 0, sizeof(szBuffer));
				sprintf(szBuffer, "Squad ID: %d %s", squadID, pAI == pSquad->GetSquadLeader() ? "(Leader)" : "");
				IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;

				TAIActivity* pActivity = pSquad->GetCurrentActivity();
				memset(szBuffer, 0, sizeof(szBuffer));
				if (pActivity)
					sprintf(szBuffer, "Activity: %s (%s)", TAITools::ActivityNameFromEnum(pActivity->GetActivityType()), s_activityStatusNames[pActivity->GetStatus()]);
				else
					sprintf(szBuffer, "No Activity");
				IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;

				const TArray<TAI*>& squadMembers = pSquad->GetSquadMembers();
				memset(szBuffer, 0, sizeof(szBuffer));
				sprintf(szBuffer, "Members: %d", squadMembers.Length());
				IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
				IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "Partners", vOffset, TColor(255, 255, 255, 0), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
				for (unsigned int iMember = 0; iMember < squadMembers.Length(); iMember++)
				{
					if (squadMembers[iMember] != pAI)
					{
						memset(szBuffer, 0, sizeof(szBuffer));
						sprintf(szBuffer, "%s", squadMembers[iMember]->m_pCharacter->GetScriptName());
						IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
					}
				}
			}
		}
		else
			{ IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "Not in a squad", vOffset, TColor(255, 221, 221, 221), DBGALIGN_LEFT); vOffset.y += vTextExtent.y; }

		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "-Target------", vOffset, TColor(255, 170, 221, 170), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
		pTarget = pAI->GetTarget();
		if (pTarget)
			pTarget->DebugText(dTargetMsgs, pAI);
		for (unsigned int iTgtMsg = 0; iTgtMsg < dTargetMsgs.Length(); iTgtMsg++)
			{ IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, dTargetMsgs.At(iTgtMsg).GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y; }

		for (iMsg = 0; iMsg < dTargetMessages.Length(); iMsg++)
		{
			TAIDebugMsg* pMsg = dTargetMessages.At(iMsg);
			memset(szBuffer, 0, sizeof(szBuffer));
			sprintf(szBuffer, "%-5.2f: %s", pMsg->m_fTime, pMsg->m_debugMsg.GetBufPtr());
			if (pMsg->m_pAI)
				{ IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y; }
			else
				{ IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 221, 221, 221), DBGALIGN_LEFT); vOffset.y += vTextExtent.y; }
		}
		break;

	case Senses:
		for (iMsg = 0; iMsg < dSenseMessages.Length(); iMsg++)
		{
			TAIDebugMsg* pMsg = dSenseMessages.At(iMsg);
			memset(szBuffer, 0, sizeof(szBuffer));
			sprintf(szBuffer, "%-5.2f: %s", pMsg->m_fTime, pMsg->m_debugMsg.GetBufPtr());
			if (pMsg->m_pAI)
				{ IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y; }
			else
				{ IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 221, 221, 221), DBGALIGN_LEFT); vOffset.y += vTextExtent.y; }
		}
		break;

	case Trans:
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "-Attacks ------", vOffset, TColor(255, 170, 221, 170), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
		pPlannedAttack = pAI->GetAttackMgr()->GetSelectedAttack();
		pCurrentAttack = pAI->GetAttackMgr()->GetCurrentAttack();
		if (pPlannedAttack)
		{
			memset(szBuffer, 0, sizeof(szBuffer));
			sprintf(szBuffer, "Selected Attack: %s", pPlannedAttack->GetName());
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
		}
		else
			{ IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "Selected Attack: N/A", vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y; }
		if (pCurrentAttack)
		{
			memset(szBuffer, 0, sizeof(szBuffer));
			sprintf(szBuffer, "Current Attack: %s", pCurrentAttack->GetName());
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
		}
		else
			{ IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "Current Attack: N/A", vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y; }

		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "-Available AI Trans ---", vOffset, TColor(255, 170, 221, 170), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
		vOffset.y += vTextExtent.y;
		if (dTransList.Length())
		{
			for (int n = 0; n < dTransList.Length(); n++)
			{
				TString maxRangeString("%.2f", dTransList[n].maxRange);
				if (dTransList[n].maxRange > 9999999.0)
					maxRangeString = "Infinite";
				TString rangeString("%.2f, %s", dTransList[n].minRange, maxRangeString.GetBufPtr());
				TString string("%-25s %-15s", dTransList[n].pSequence->GetName(), rangeString.GetBufPtr());
				if (dTransList[n].bValidRange)
				{
					if (pAI->m_pCharacter->m_script->m_scriptData->pState->IsCategory(dTransList[n].pSequence, _sqcat_counter))
						{ IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *string, vOffset, TColor(255, 0, 187, 187), DBGALIGN_LEFT); vOffset.y += vTextExtent.y; }
					else
						{ IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *string, vOffset, TColor(255, 0, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y; }
				}
				else
				{
					if (pAI->m_pCharacter->m_script->m_scriptData->pState->IsCategory(dTransList[n].pSequence, _sqcat_counter))
						{ IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *string, vOffset, TColor(255, 187, 187, 187), DBGALIGN_LEFT); vOffset.y += vTextExtent.y; }
					else
						{ IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *string, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y; }
				}
			}
		}
		break;

	case Nav:
		{
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "-Movement Controllers ---", vOffset, TColor(255, 170, 221, 170), DBGALIGN_LEFT); vOffset.y += vTextExtent.y;
		static TArray<TString> dMovementMessages;
		dMovementMessages.Clear();
		pAI->GetMovement()->DebugText(dMovementMessages, pAI);
		for (unsigned int i = 0; i < dMovementMessages.Length(); i++)
			{ IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, dMovementMessages.At(i).GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y; }
		pAI->GetMovement()->RenderDebug(pAI);

		const TAIPath& path = pAI->GetNavigation()->GetCurrentPath();
		if (path.GetLength() > 0)
		{
			TMatrix4 mOffset(TMatrix4::IDENTITY);
			mOffset.rl.y += 4.0;
			TVector vPrevLocation = pAI->GetPosition();
			TVector vPrevLocationNO = pAI->GetPosition();
			TNM_PathNode* pPrevNode = NULL;
			for (unsigned int iNode = 0; iNode < path.GetLength(); iNode++)
			{
				const TAIPathNode& node = path.dPathNodes.At(iNode);
				const TVector& vPathNodeLoc = node.vUsePos;
				const TVector& vPrevPathNodeLoc = vPrevLocation;
				const TVector& vPathNodeLocNO = node.pPathNode->m_vLocation;
				const TVector& vPrevPathNodeLocNO = vPrevLocationNO;
				if (iNode > 0)
				{
					if (node.pPathNode->m_fCost >= TAIMgr::GetNavMeshRenderer()->GetHighCostThreshold())
						TRnd3DPrim::Line(mOffset, vPrevPathNodeLoc, vPathNodeLoc, 0.5f, TRGB(1.0f, 0.0f, 0.0f), false, -1);
					else
						TRnd3DPrim::Line(mOffset, vPrevPathNodeLoc, vPathNodeLoc, 0.5f, TRGB(0.0f, 1.0f, 0.0f), false, -1);
					TRnd3DPrim::Line(mOffset, vPrevPathNodeLocNO, vPathNodeLocNO, 0.5f, TRGB(0.5f, 0.5f, 0.5f), false, -1);
				}
				char szText[128] = { 0 };
				sprintf(szText, "%d  (%.2f)", node.pPathNode->m_data.m_edge, node.pPathNode->m_fHeat);
				const char* pBuffer[1];
				pBuffer[0] = szText;
				TRndFont::DebugText3D(pCamera->GetRenderCamera(), 1, pBuffer, vPathNodeLoc, TRGBA(1.0f, 1.0f, 1.0f, 1.0f));
				vPrevLocation = vPathNodeLoc;
				vPrevLocationNO = vPathNodeLocNO;
			}
		}

		if (pAI->GetMovement()->IsSet() && pAI->GetMovement()->IsUsingSpline())
		{
			const TBezierCurve& spline = pAI->GetMovement()->GetMovementSpline();
			TMatrix4 mDrawFrom(TMatrix4::IDENTITY);
			mDrawFrom.rl = spline.GetStartPoint();
			mDrawFrom.rl.y += 6.0;
			TRnd3DPrim::Sphere(mDrawFrom, 3.0f, TRGB(1.0f, 0.0f, 0.0f), 6, 6, true, false, -1);
			mDrawFrom.rl = spline.GetEndPoint();
			mDrawFrom.rl.y += 6.0;
			TRnd3DPrim::Sphere(mDrawFrom, 3.0f, TRGB(0.0f, 0.0f, 1.0f), 6, 6, true, false, -1);
			mDrawFrom.rl = spline.GetFirstTangentPoint();
			mDrawFrom.rl.y += 6.0;
			TRnd3DPrim::Sphere(mDrawFrom, 4.0f, TRGB(0.5f, 0.5f, 0.5f), 6, 6, true, false, -1);
			mDrawFrom.rl = spline.GetSecondTangentPoint();
			mDrawFrom.rl.y += 6.0;
			TRnd3DPrim::Sphere(mDrawFrom, 4.0f, TRGB(0.0f, 0.0f, 0.0f), 6, 6, true, false, -1);
			for (float t = 0.0f; t < 1.0; t += 0.1f)
			{
				spline.GetPointAtT(t, mDrawFrom.rl);
				mDrawFrom.rl.y += 6.0;
				TRnd3DPrim::Sphere(mDrawFrom, 0.5f, TRGB(0.0f, 1.0f, 0.0f), 6, 6, true, false, -1);
			}
		}

		TMatrix4 mDest(TMatrix4::IDENTITY);
		mDest.rl = vDest;
		TRnd3DPrim::Matrix(mDest, 2.0f, 1.0f);

		TVector vLineStart = pAI->GetPosition();
		TVector vLineEnd = vLineStart + pAI->GetBrain()->Get_MoveDir().Normal() * 12.0f;
		vLineStart.y += 12.0;
		vLineEnd.y += 12.0;
		TRnd3DPrim::Line(vLineStart, vLineEnd, 2.0f, TRGBA(1.0f, 1.0f, 1.0f, 1.0f), false, -1);

		if (pAI->GetBrain()->Get_NavStatus() == NAV_Set)
		{
			vLineStart = pAI->GetPosition();
			vLineEnd = vDest;
			vLineStart.y += 24.0;
			vLineEnd.y = vLineStart.y;
			TRnd3DPrim::Line(vLineStart, vLineEnd, 2.0f, TRGBA(1.0f, 0.0f, 0.0f, 1.0f), false, -1);
		}

		if (pAI->GetMovement()->IsSet())
		{
			vLineStart = pAI->GetPosition();
			vLineEnd = pAI->GetMovement()->GetMovementDest();
			vLineEnd.y += 12.0;
			vLineStart.y += 12.0;
			TRnd3DPrim::Line(vLineStart, vLineEnd, 2.0f, TRGBA(1.0f, 0.0f, 1.0f, 0.0f), false, -1);
		}

		for (unsigned int iLine = 0; iLine < pAI->GetBrain()->dDebugLines.Length(); iLine++)
		{
			TAIBrain::TDebugLine& line = pAI->GetBrain()->dDebugLines.At(iLine);
			TRnd3DPrim::Line(line.v1, line.v2, 2.0f, line.color, false, -1);
		}
		}
		break;
	}
}

































































































































































































// Shows the debug text and the available attack transitions of the nearest character whose AI is enabled. If
// there is none, it names a character and says why its AI is off; that is the last one in the list, not the
// nearest. The distance is measured from the player, or from the camera while it is in a debug mode.
void TConsoleDebugDisplayAIInfo::DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent) // FUNCTION: SHH 0x10163cf0
{





	TVector2 vOffset(0.0f, 0.0f);
	ICharacter* pCharacter = NULL;

	ICharacter* pClosest = NULL;


	TArray<IObject*> dList;
	TProximity prox;
	TGO::List_GetNearObject(dList, prox, ICharacter::GetClassScriptDef(), true, (unsigned int)-1, false);

	float closestDist = 1.0e12f;
	ICameraControlManager* pCamera = rtti_cast<ICameraControlManager>(TGO::GetCamera());
	TVector center;
	if (pCamera && pCamera->Debug_IsDebugMode())
		center = pCamera->Mtx_GetPosition();
	else if (TGO::GetPlayer())
		center = TGO::GetPlayer()->Mtx_GetPosition();
	else
		center.Zero();

	for (int i = 0; i < dList.Length(); i++)
	{
		ICharacter* pChar = static_cast<ICharacter*>(dList[i]);
		float dist = (pChar->Mtx_GetPosition() - center).LengthSquared();

		if (dist < closestDist)
		{
			pClosest = static_cast<ICharacter*>(dList[i]);
			if (pChar->AI() && pChar->GetAI()->Enabled())
			{
				closestDist = dist;
				pCharacter = static_cast<ICharacter*>(dList[i]);
			}
		}
	}

	if (!pCharacter)
	{
		if (pClosest)
		{
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "-------------------------------", vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
			vOffset.y += vTextExtent.y;
			TString string("%-15s", pClosest->GetScriptName());
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *string, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
			vOffset.y += vTextExtent.y;
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "-------------------------------", vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
			vOffset.y += vTextExtent.y;
			vOffset.y += vTextExtent.y;

			if (!pClosest->IsAIControlled())
			{
				IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "Not AI controlled", vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
				vOffset.y += vTextExtent.y;
			}
			else if (!pClosest->GetAI())
			{
				IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "No AI", vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
				vOffset.y += vTextExtent.y;
			}
			else if (!pClosest->GetAI()->Enabled())
			{
				IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "AI not enabled", vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
				vOffset.y += vTextExtent.y;
			}
		}
		return;
	}

	TArray<TString> dString;
	if (IStandard->base.pIF->pDynamicParams->aiPlayerInvisible)
	{
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "set playerinvisible 1", vOffset, TColor(255, 0, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	}
	if (IStandard->base.pIF->pDynamicParams->aiAttackDisabled)
	{
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "set attackDisabled 1", vOffset, TColor(255, 0, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	}

	ASSERT(TGO::GetPlayer()->IsTypeOf( GETID( ICharacter ) ));
	ICharacter* pPlayer = static_cast<ICharacter*>(TGO::GetPlayer());
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "-------------------------------", vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;
	vOffset.y += vTextExtent.y;
	dString.Clear();
	for (int i = 0; i < dString.Length(); i++)
		{ IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *dString[i], vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y; }
	vOffset.y += vTextExtent.y;

	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "-------------------------------", vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;
	vOffset.y += vTextExtent.y;
	dString.Clear();
	for (int i = 0; i < dString.Length(); i++)
		{ IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *dString[i], vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y; }
	vOffset.y += vTextExtent.y;

	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "-------------------------------", vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;
	vOffset.y += vTextExtent.y;
	dString.Clear();
	pCharacter->AI()->DebugGetInfo(dString);
	for (int i = 0; i < dString.Length(); i++)
		{ IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *dString[i], vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y; }

	const TArray<TAITrans>& dTrans = pCharacter->pState->GetTransList();
	vOffset.Set(400.0f, 0.0f);
	if (dTrans.Length())
	{
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "--------------------------------------", vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "Available AI Trans", vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "--------------------------------------", vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
		vOffset.y += vTextExtent.y;
		for (int i = 0; i < dTrans.Length(); i++)
		{
			TString maxRangeString("%.2f", dTrans[i].maxRange);
			if (dTrans[i].maxRange > 9999999.0)
				maxRangeString = "Infinite";
			TString rangeString("%.2f, %s", dTrans[i].minRange, maxRangeString.GetBufPtr());
			TString string("%-25s %-15s", dTrans[i].pSequence->GetName(), rangeString.GetBufPtr());
			if (dTrans[i].bValidRange)
			{
				if (pCharacter->pState->IsCategory(dTrans[i].pSequence, _sqcat_counter))
					{ IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *string, vOffset, TColor(255, 0, 187, 187), DBGALIGN_LEFT); vOffset.y += vTextExtent.y; }
				else
					{ IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *string, vOffset, TColor(255, 0, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y; }
			}
			else
			{
				if (pCharacter->pState->IsCategory(dTrans[i].pSequence, _sqcat_counter))
					{ IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *string, vOffset, TColor(255, 187, 187, 187), DBGALIGN_LEFT); vOffset.y += vTextExtent.y; }
				else
					{ IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *string, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT); vOffset.y += vTextExtent.y; }
			}
		}
	}
}



// Nothing to set up; the window reads its data from the UI manager when it is drawn.
TConsoleDebugDisplayUserInterface::TConsoleDebugDisplayUserInterface() // FUNCTION: SHH 0x10165240
{

}
// Shows the UI screen, the input focus, the last command and the item set in the watchscreenitem variable.
void TConsoleDebugDisplayUserInterface::DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent) // FUNCTION: SHH 0x101652a0
{
	_UI::IUIManager* pManager = _UI::IUIManager::Instance();
	TVector2 vOffset(0.0f, 0.0f);

	TString currentScreen("Current Screen: %s", pManager->GetScreenList()->GetCurrentScreen()->GetName().ToCharPtr());
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, currentScreen.GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;
	if (!pManager->IsManagerEnabled())
	{
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "MANAGER IS DISABLED", vOffset, TColor(255, 255, 0, 0), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	}

	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "[---Input---]", vOffset, TColor(255, 170, 221, 170), DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;
	if (_UI::TUIControllerInputListener::IsInputDisabled())
	{
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "INPUT DISABLED", vOffset, TColor(255, 255, 0, 0), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	}

	TString currentInputFocus("Current Focus: %s", pManager->GetScreenList()->GetCurrentScreen()->GetCurrentInputFocus().ToCharPtr());
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, currentInputFocus.GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;
	TString timeSinceLastScan("Time Since Last Input: %f", _UI::TUIControllerInputListener::GetTimeSinceLastScan());
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, timeSinceLastScan.GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;
	if (_UI::TUIControllerInputListener::GetLastValidCommand() != 93)
	{
		TString lastCommand("Last Command: %s", GetInpuCommandsStringArray()[_UI::TUIControllerInputListener::GetLastValidCommand()]);
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, lastCommand.GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	}
	else
	{
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "Last Command: None", vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	}

	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "[---Watch Screen Item---]", vOffset, TColor(255, 170, 221, 170), DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;
	if (IStandard->base.pIF->pDynamicParams->debugWatchScreenItem.IsEmpty())
	{
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "No Screen Item Being Watched", vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	}
	else
	{
		TString screenItemName = IStandard->base.pIF->pDynamicParams->debugWatchScreenItem;
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, screenItemName.GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
		_UI::TUIScreenItem* pScreenItem = pManager->GetScreenList()->GetScreenItem(TIDString(screenItemName));
		if (!pScreenItem)
		{
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "NOT FOUND", vOffset, TColor(255, 255, 0, 0), DBGALIGN_LEFT);
			vOffset.y += vTextExtent.y;
		}
		else
		{
			bool bVisible = pScreenItem->IsVisible();
			float renderalpha = pScreenItem->GetRenderAlpha();
			TVector renderPosition;
			pScreenItem->GetRenderPosition(renderPosition);

			if (bVisible)
			{
				IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "Visible: TRUE", vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
				vOffset.y += vTextExtent.y;
			}
			else
			{
				IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "Visible: FALSE", vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
				vOffset.y += vTextExtent.y;
			}

			TString alphaString("Render Alpha: %f", renderalpha);
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, alphaString.GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
			vOffset.y += vTextExtent.y;

			TString positionString("Position: X:%f Y:%f", renderPosition.x, renderPosition.y);
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, positionString.GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
			vOffset.y += vTextExtent.y;
		}
	}
}























// Nothing to set up; the window reads the player's inventory when it is drawn.
TConsoleDebugDisplayInventory::TConsoleDebugDisplayInventory() // FUNCTION: SHH 0x10165e80
{

}
// Lists the item the player holds and everything in his inventory. Draws nothing without a player.
void TConsoleDebugDisplayInventory::DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent) // FUNCTION: SHH 0x10165ee0
{
	TVector2 vOffset(0.0f, 0.0f);
	ICharacter* pCharacter = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (!pCharacter)
		return;

	if (pCharacter->Inventory()->HeldItem())
	{
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("Held Item: %s", pCharacter->Inventory()->HeldItem()->GetName()).GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	}

	const TArray<IPickup*> dItems = pCharacter->Inventory()->Items();
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "Inventory Items:", vOffset, TColor(255, 170, 221, 170), DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;
	for (int i = 0; i < dItems.Length(); i++)
	{
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%d: %s", i, dItems[i]->GetName()).GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	}
}
// Shows up to three characters within 3000 units of the camera, nearest first if there is a player.
void TConsoleSimpleDebugDisplayDebugInfo::DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent) // FUNCTION: SHH 0x101661f0
{

	TVector2 vOffset(0.0f, 0.0f);
	TArray<IObject*> dObjects;
	TProximity prox(TGO::GetCamera()->Mtx_GetWorld().rl, 3000.0f);
	TGO::List_GetNearObject(dObjects, prox, ICharacter::GetClassScriptDef(), true, (unsigned int)-1, false);

	if (TGO::GetPlayer())
		dObjects.Sort(CompareCharacterDistanceToCamera);

	int numInRange = dObjects.Length();
	if (dObjects.Length() > 3)

		dObjects.SetLength(3, NULL);


	char buf[256];
	sprintf(buf, "======= %d chars shown (%d in range) =======", dObjects.Length(), numInRange);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, buf, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;

	for (int i = 0; i < dObjects.Length(); i++)
	{
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "", vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
		DrawCharDebug(vOffset, static_cast<ICharacter*>(dObjects[i]), false, vTextExtent);
	}
}

// Prints one character's name, playing sequences with animation and timing, grapple partners, position, range,
// health, held item and extra debug lines. Remapped animations and speeds other than 1 are yellow. isPrimary is
// not used.
void TConsoleSimpleDebugDisplayDebugInfo::DrawCharDebug(TVector2& vOffset, ICharacter* lpCharacter, bool isPrimary, const TVector2& vTextExtent) // FUNCTION: SHH 0x101664e0
{
	char szBuf[256];





	TVector pos = lpCharacter->Mtx_GetPosition();




	sprintf(szBuf, "*** %s, id=%d ***", lpCharacter->pScriptData->pCharacter->ClassName(), lpCharacter->id);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuf, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;

	if (lpCharacter->m_script->m_scriptData && !lpCharacter->m_script->m_scriptData->pState->m_label.IsEmpty())
	{
		sprintf(szBuf, "Label: %s", lpCharacter->m_script->m_scriptData->pState->m_label.GetBufPtr());
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuf, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	}

	for (int i = 0; i < scripting::TScriptCharacter::MaxSequences; i++)
	{
		scripting::TSequence* pSeq = lpCharacter->m_script->GetSeqPtrAtSlot(i);
		if (!pSeq)
			continue;

		sprintf(szBuf, "%d: SEQ [ %s ]  STATE [ %s ]", i, pSeq->GetName(),
			lpCharacter->m_script->GetCurrentState() ? lpCharacter->m_script->GetCurrentState()->GetName() : "<Uninitialized>");
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuf, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;

		TResource<HavokAnimationAPI::THavokAnimData> hAnim = pSeq->GetAnim();
		scripting::TStyle* pRemappedAnim = lpCharacter->m_script->GetRemappedSequence(pSeq->GetSeqIndex());
		if (pRemappedAnim)
			hAnim = pRemappedAnim->GetAnimRef(0);
		sprintf(szBuf, "   anim %s", TAnimationAPI::Anim_GetName(hAnim));
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuf, vOffset, pRemappedAnim ? TColor(255, 255, 255, 0) : TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;

		float animTick = lpCharacter->m_script->GetAnimTick(i);
		float animDuration = TAnimationAPI::Anim_GetLength(hAnim);
		int seqTickLen = pSeq->GetSequenceTicks();
		int seqTick = lpCharacter->m_script->GetSequenceTick(i);

		sprintf(szBuf, "   [A:%3d/%3d] [S:%3d/%3d(%3d/%3d)]", (int)animTick, (int)(animDuration * TTickTime::m_tps), seqTick, seqTickLen,
			TTickTime::TimeToTicks(lpCharacter->m_script->Sequence_GetTotalElapsed(0)), (int)((double)seqTickLen / lpCharacter->m_script->Anim_GetSpeed(i)));
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuf, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;

		sprintf(szBuf, "   SeqSpeed: %.4f", lpCharacter->m_script->Anim_GetSpeed(i));
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuf, vOffset,
			lpCharacter->m_script->Anim_GetSpeed(i) == 1.0f ? TColor(255, 255, 255, 255) : TColor(255, 255, 255, 0), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	}

















	float range;
	if (TGO::GetPlayer())
		range = (TGO::GetPlayer()->Mtx_GetPosition() - pos).Length();
	else
	{
		ICharacter* pPrimary = TGO::GetPrimaryCharacter();
		ICharacter* pSecondary = TGO::GetSecondaryCharacter();
		if (pPrimary == lpCharacter && pSecondary)
			range = (pSecondary->Mtx_GetPosition() - pos).Length();
		else
			range = (pPrimary->Mtx_GetPosition() - pos).Length();
	}

	TGrappleManager* pGrapple = lpCharacter->pScriptData->m_grappleManager;
	if (pGrapple->IsDriver())
	{
		TString string("Grappling with: ");
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *string, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
		for (int i = 0; i < pGrapple->GetNumPartners(); i++)
		{
			ICharacter* pPartner = pGrapple->GetPartner(i);
			string.Set("  %s_%d", pPartner->GetScriptName(), pPartner->GetID());
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *string, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
			vOffset.y += vTextExtent.y;
		}
	}








	TString string("Position  [%.3f,%.3f,%.3f] - Range  %.2f", pos.x, pos.y, pos.z, range);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *string, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;

	sprintf(szBuf, "Health %d", (int)lpCharacter->m_health.current);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuf, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;

	TArray<TString> dString;
	lpCharacter->GetDebugInfo(dString);
	for (int i = 0; i < dString.Length(); i++)
	{
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, dString[i].GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	}










	if (lpCharacter->Inventory())
	{
		IPickup* pItem = lpCharacter->Inventory()->HeldItem();
		if (pItem)
		{
			TString itemInfo("%s  %d", pItem->GetScriptName(), (int)pItem->m_health.current);
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *itemInfo, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
			vOffset.y += vTextExtent.y;
		}
	}
	TArray<TString> dExtraInfo;
	lpCharacter->QueryAdditionalSimpleDebugInfo(dExtraInfo);
	for (int i = 0; i < dExtraInfo.Length(); i++)
	{
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, dExtraInfo[i].GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	}
}







// Reads the arrow keys: up and down choose the character to show in detail, left and right switch between its
// active animations and the ones that are fading out.
void TConsoleLayeredAnimationDebugInfo::Tick(float fElapsed) // FUNCTION: SHH 0x10167790
{
	if (IEngine()->Input()->DebugKeyState(DIK_DOWN) == 1)
		expandIndex++;

	if (IEngine()->Input()->DebugKeyState(DIK_UP) == 1)

		expandIndex--;

	if (IEngine()->Input()->DebugKeyState(DIK_LEFT) == 1 && dumpMode > 0)


		dumpMode--;

	if (IEngine()->Input()->DebugKeyState(DIK_RIGHT) == 1 && dumpMode < 1)


		dumpMode++;

}
// Lists the animation slots of the characters within 1000 units of the camera, one of them in detail.
void TConsoleLayeredAnimationDebugInfo::DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent) // FUNCTION: SHH 0x10167980
{

	TVector2 vOffset(0.0f, 0.0f);
	TArray<IObject*> dObjects;
	TProximity prox(TGO::GetCamera()->Mtx_GetWorld().rl, 1000.0f);
	TGO::List_GetNearObject(dObjects, prox, ICharacter::GetClassScriptDef(), true, (unsigned int)-1, false);

	if (TGO::GetPlayer())
		dObjects.Sort(CompareCharacterDistanceToCamera);

	int maxIndex = dObjects.Length() - 1;

	expandIndex = MClamp(expandIndex, -1, maxIndex);

	for (int i = 0; i < dObjects.Length(); i++)
	{
		if (i > 0)
		{
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "", vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
			vOffset.y += vTextExtent.y;
		}
		DrawCharDebug(vOffset, static_cast<ICharacter*>(dObjects[i]), false, vTextExtent, expandIndex == i);
	}
}
// Prints the active animation slots of a character with weight and time, optionally with their details.
void TConsoleLayeredAnimationDebugInfo::DrawCharDebug(TVector2& vOffset, ICharacter* lpCharacter, bool isPrimary, const TVector2& vTextExtent, bool showDetails) // FUNCTION: SHH 0x10167bc0
{
	char szBuf[256];

	if (showDetails)
		sprintf(szBuf, "=>%s (%s)", lpCharacter->GetScriptName(), dumpMode == 0 ? "Active Anims" : "Fading Out Anims");
	else
		sprintf(szBuf, "  %s (%s)", lpCharacter->GetScriptName(), dumpMode == 0 ? "Active Anims" : "Fading Out Anims");
	IStandard->base.pIF->lpConsole->DrawDebugString(
		m_hDbgWnd,
		szBuf,
		vOffset,
		TColor(255, 255, 255, 255),
		DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;

	TGMAnimMesh* pMesh = static_cast<TGMAnimMesh*>(lpCharacter->Mesh());
	ASSERT(pMesh);
	for (int i = 0; i < pMesh->GetNumSlots(); ++i)
	{
		float weight, elapsed, duration;
		TString name;
		TString details;
		TString fadeDetails;



		if (!pMesh->GetSlotState(i).m_active)
			continue;

		TString slotDisplay;
		if (i == 0)
			slotDisplay = "  pr";
		else
			slotDisplay.Set("  %2d", i);
		TString display;

		if (pMesh->QueryDebugState(i, weight, name, elapsed, duration, details, fadeDetails))
		{
			display.Set("  %s:  [w=%4.2f] [%3d/%3d] %s", *slotDisplay, weight, (int)(elapsed * TTickTime::m_tps + 0.001f), (int)(duration * TTickTime::m_tps + 0.001f), name.GetBufPtr());
		}
		else
		{
			display.Set("  %s:  - empty -", *slotDisplay);
		}

		IStandard->base.pIF->lpConsole->DrawDebugString(
			m_hDbgWnd, *display, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);

		vOffset.y += vTextExtent.y;

		if (showDetails)
		{
			TArray<TString> tokenizedDetails;
			if (dumpMode == 0)
				details.GetDelimited(tokenizedDetails, '\n', false);
			else if (dumpMode == 1)
				fadeDetails.GetDelimited(tokenizedDetails, '\n', false);

			for (int i = 0; i < tokenizedDetails.Length(); ++i)
			{
				if (tokenizedDetails[i].GetBufPtr()[0] == '*')
				{
					IStandard->base.pIF->lpConsole->DrawDebugString(
						m_hDbgWnd, tokenizedDetails[i].GetBufPtr(), vOffset, TColor(255, 255, 255, 0), DBGALIGN_LEFT);
				}
				else
				{
					IStandard->base.pIF->lpConsole->DrawDebugString(
						m_hDbgWnd, tokenizedDetails[i].GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
				}
				vOffset.y += vTextExtent.y;
			}
		}
	}
}
// Prints a character's distance to the primary one, position, state, ticks, expression name and health.
void TConsoleDebugDisplayDebugInfo::DrawCharDebug(TVector2& vOffset, ICharacter* lpCharacter, bool isPrimary, const TVector2& vTextExtent) // FUNCTION: SHH 0x10168240
{

	char szBuf[256];





	if (isPrimary)
	{





		sprintf(szBuf, "cam: [ %5.2f %5.2f %5.2f ]", TGO::GetCamera()->Mtx_GetWorld().rl.x, TGO::GetCamera()->Mtx_GetWorld().rl.y, TGO::GetCamera()->Mtx_GetWorld().rl.z);
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuf, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;




















		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "", vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	}
	TMatrix4 playerMatrix(lpCharacter->Mtx_GetWorld());


	sprintf(szBuf, "Character %s", lpCharacter->m_script->GetClassificationList()[2].GetBufPtr());
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuf, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;




	if (!isPrimary)
	{
		TMatrix4 matrixPrimary;
		matrixPrimary = TGO::GetPrimaryCharacter()->Mtx_GetWorld();
		TVector vectorSecondary(lpCharacter->Mtx_GetWorld().rl);
		TVector delta = vectorSecondary - matrixPrimary.rl;
		delta.y = 0.0f;
		float distance = delta.Length();
		TMatrix4 matrix_toPrimary;
		Matrix4Inverse(&matrix_toPrimary, &matrixPrimary);
		TVector localVec = matrix_toPrimary * vectorSecondary;
		float angle = MATan(localVec.x, localVec.z) * 57.29578f - 90.0;
		if (angle < 0.0)
			angle += 360.0;
		sprintf(szBuf, "Dist: %6.1f in, Angle: %4.1f dgs", distance, angle);
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuf, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	}










	sprintf(szBuf, "plr: [ %5.2f %5.2f %5.2f ]", playerMatrix.rl.x, playerMatrix.rl.y, playerMatrix.rl.z);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuf, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;








	sprintf(szBuf, "state: %s", lpCharacter->m_script->GetCurrentState()->GetName());
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuf, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;


	float animTime;


	lpCharacter->pState->GetAnimTime(animTime);
	scripting::TSequence* seq;
	if (lpCharacter->pState->m_runMode == 2)
		seq = NULL;
	else
		seq = lpCharacter->pState->pCurrentSequence;
	int seqTickLen = seq ? seq->GetAnimTicks() : 0;
	int seqTick = lpCharacter->m_script->GetSequenceTick(0);

	TResource<HavokAnimationAPI::THavokAnimData> pAnim = lpCharacter->m_script->GetPrimarySequence()->GetAnim();
	float animLen = TAnimationAPI::Anim_GetLength(pAnim);




	sprintf(szBuf, "tick %4d [A:(%d)/%3d] [S:%3d/%3d]", lpCharacter->m_script->GetSequenceTick(0), (int)(animTime * (float)TTickTime::m_tps), (int)(animLen * (float)TTickTime::m_tps), seqTick, seqTickLen);










	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuf, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;


	const char* pName = TAnimationAPI::Anim_GetName(pAnim); // RULE-EXCEPTION: R17, retail queries the name and leaves the result unused.





	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuf, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;


	TArray<TString> playing;
	if (lpCharacter->GetFA().GetDebugStrings(playing))
	{
		for (int i = 0, max = playing.Length(); i < max; i++)
		{




			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, playing[i].GetBufPtr(), vOffset, TColor(255, 0, 255, 255), DBGALIGN_LEFT);
			vOffset.y += vTextExtent.y;
		}
	}




	sprintf(szBuf, "Health %.1f / %.1f", lpCharacter->m_health.current, lpCharacter->m_health.max);




	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuf, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;
	// The original prints the health line twice.
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuf, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;
}

// Prints debug lines for the characters within 1000 units of the player, or for all if there is no player.
void TConsoleDebugDisplayDebugInfo::DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent) // FUNCTION: SHH 0x10168de0
{
	TVector2 vOffset(0.0f, 0.0f);
	TArray<IObject*> dObjects;
	TProximity prox(TGO::GetPlayer() ? TVector(TGO::GetPlayer()->Mtx_GetPosition()) : TVector(0.0f, 0.0f, 0.0f), TGO::GetPlayer() ? 1000.0f : 1.0e38f);
	TGO::List_GetNearObject(dObjects, prox, ICharacter::GetClassScriptDef(), true, (unsigned int)-1, false);

	if (TGO::GetPlayer())
		dObjects.Sort(CompareCharacterDistance);

	for (int i = 0; i < dObjects.Length(); i++)
	{
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "", vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
		DrawCharDebug(vOffset, static_cast<ICharacter*>(dObjects[i]), false, vTextExtent);
	}
}

// Shows FPS, overdraw, draw calls, FOV, player and camera position, and polygon counts per category.
void TConsoleDebugDisplayStandard::DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent) // FUNCTION: SHH 0x10169090
{
	TProfilePoly total = profileInfo.scene + profileInfo.character + profileInfo.mesh + profileInfo.particles + profileInfo.effects + profileInfo.shadow + profileInfo.other + profileInfo.water + profileInfo.welded;
	TVector2 vOffset(0.0f, 0.0f);
	char szDisplay[128];
	TColor color;

	sprintf(szDisplay, "FPS: %5.2f", gGame->m_pUI->frameQueueDisplay_Full);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szDisplay, vOffset, TColor(255, 255, 255, 255), DBGALIGN_RIGHT);
	vOffset.y += vTextExtent.y;

	sprintf(szDisplay, "OVD: %5.2f", profileInfo.texture.overdraw);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szDisplay, vOffset, TColor(255, 255, 255, 255), DBGALIGN_RIGHT);
	vOffset.y += vTextExtent.y;

	color = TColor(255, 255, 255, 255);
	sprintf(szDisplay, "<%4d ip> <%4d up> <%4d ms>", total.nDrawPrimitive, total.nDrawPrimitiveUp, total.nDrawPrimitiveMs);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szDisplay, vOffset, color, DBGALIGN_RIGHT);
	vOffset.y += vTextExtent.y;

	sprintf(szDisplay, "FOV: %.1f", TGO::Interface_MasterCamera()->GetFOV());
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szDisplay, vOffset, TColor(255, 255, 255, 255), DBGALIGN_RIGHT);
	vOffset.y += vTextExtent.y;

	if (TGO::GetPlayer())
	{
		sprintf(szDisplay, "plr: %.2f %.2f %.2f", TGO::GetPlayer()->Mtx_GetWorld().rl.x, TGO::GetPlayer()->Mtx_GetWorld().rl.y, TGO::GetPlayer()->Mtx_GetWorld().rl.z);
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szDisplay, vOffset, TColor(255, 255, 255, 255), DBGALIGN_RIGHT);
		vOffset.y += vTextExtent.y;
	}

	TMatrix4 mCamera(TGO::GetCamera()->Mtx_GetWorld());
	sprintf(szDisplay, "Cam: %.2f %.2f %.2f", mCamera.rl.x, mCamera.rl.y, mCamera.rl.z);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szDisplay, vOffset, TColor(255, 255, 255, 255), DBGALIGN_RIGHT);
	vOffset.y += vTextExtent.y;

	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "", vOffset, TColor(255, 255, 255, 255), DBGALIGN_RIGHT);
	vOffset.y += vTextExtent.y;
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "<Polys>", vOffset, TColor(255, 255, 255, 255), DBGALIGN_RIGHT);
	vOffset.y += vTextExtent.y;

	sprintf(szDisplay, "Scn%6d t,%4d vb,%4d ib, %3d kb", profileInfo.scene.nClipped, profileInfo.scene.nVertexBuffer, profileInfo.scene.nIndexBuffer, profileInfo.scene.nLocked / 1024);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szDisplay, vOffset, TColor(255, 255, 255, 255), DBGALIGN_RIGHT);
	vOffset.y += vTextExtent.y;
	sprintf(szDisplay, "Chr%6d t,%4d vb,%4d ib, %3d kb", profileInfo.character.nClipped, profileInfo.character.nVertexBuffer, profileInfo.character.nIndexBuffer, profileInfo.character.nLocked / 1024);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szDisplay, vOffset, TColor(255, 255, 255, 255), DBGALIGN_RIGHT);
	vOffset.y += vTextExtent.y;
	sprintf(szDisplay, "Msh%6d t,%4d vb,%4d ib, %3d kb", profileInfo.mesh.nClipped, profileInfo.mesh.nVertexBuffer, profileInfo.mesh.nIndexBuffer, profileInfo.mesh.nLocked / 1024);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szDisplay, vOffset, TColor(255, 255, 255, 255), DBGALIGN_RIGHT);
	vOffset.y += vTextExtent.y;
	sprintf(szDisplay, "Wld%6d t,%4d vb,%4d ib, %3d kb", profileInfo.welded.nClipped, profileInfo.welded.nVertexBuffer, profileInfo.welded.nIndexBuffer, profileInfo.welded.nLocked / 1024);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szDisplay, vOffset, TColor(255, 255, 255, 255), DBGALIGN_RIGHT);
	vOffset.y += vTextExtent.y;
	sprintf(szDisplay, "Prt%6d t,%4d vb,%4d ib, %3d kb", profileInfo.particles.nClipped, profileInfo.particles.nVertexBuffer, profileInfo.particles.nIndexBuffer, profileInfo.particles.nLocked / 1024);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szDisplay, vOffset, TColor(255, 255, 255, 255), DBGALIGN_RIGHT);
	vOffset.y += vTextExtent.y;
	sprintf(szDisplay, "FX %6d t,%4d vb,%4d ib, %3d kb", profileInfo.effects.nClipped, profileInfo.effects.nVertexBuffer, profileInfo.effects.nIndexBuffer, profileInfo.effects.nLocked / 1024);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szDisplay, vOffset, TColor(255, 255, 255, 255), DBGALIGN_RIGHT);
	vOffset.y += vTextExtent.y;
	sprintf(szDisplay, "Lgh%6d t,%4d vb,%4d ib, %3d kb", profileInfo.lighting.nClipped, profileInfo.lighting.nVertexBuffer, profileInfo.lighting.nIndexBuffer, profileInfo.lighting.nLocked / 1024);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szDisplay, vOffset, TColor(255, 255, 255, 255), DBGALIGN_RIGHT);
	vOffset.y += vTextExtent.y;
	sprintf(szDisplay, "Shd%6d t,%4d vb,%4d ib, %3d kb", profileInfo.shadow.nClipped, profileInfo.shadow.nVertexBuffer, profileInfo.shadow.nIndexBuffer, profileInfo.shadow.nLocked / 1024);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szDisplay, vOffset, TColor(255, 255, 255, 255), DBGALIGN_RIGHT);
	vOffset.y += vTextExtent.y;
	sprintf(szDisplay, "Wtr%6d t,%4d vb,%4d ib, %3d kb", profileInfo.water.nClipped, profileInfo.water.nVertexBuffer, profileInfo.water.nIndexBuffer, profileInfo.water.nLocked / 1024);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szDisplay, vOffset, TColor(255, 255, 255, 255), DBGALIGN_RIGHT);
	vOffset.y += vTextExtent.y;
	sprintf(szDisplay, "Oth%6d t,%4d vb,%4d ib, %3d kb", profileInfo.other.nClipped, profileInfo.other.nVertexBuffer, profileInfo.other.nIndexBuffer, profileInfo.other.nLocked / 1024);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szDisplay, vOffset, TColor(255, 255, 255, 255), DBGALIGN_RIGHT);
	vOffset.y += vTextExtent.y;
	sprintf(szDisplay, "   %6d t,%4d vb,%4d ib, %3d kb", total.nClipped, total.nVertexBuffer, total.nIndexBuffer, total.nLocked / 1024);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szDisplay, vOffset, TColor(255, 255, 255, 255), DBGALIGN_RIGHT);
	vOffset.y += vTextExtent.y;
}




























































































































































// Shows how many objects are awake and asleep, and lists either the awake or the sleeping ones by type, most
// frequent type first.
void TConsoleDebugDisplaySleep::DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent) // FUNCTION: SHH 0x10169eb0
{
	TSleepStats sleepStats;
	TVector2 vOffset(0.0f, 0.0f);
	char szBuf[256];




	gGame->m_pManagerObject->Sleep_QueryStats(sleepStats, s_bShowAwake);

	for (int i = 0; i < sleepStats.dType.Length() - 1; i++)
	{
		for (int j = i + 1; j < sleepStats.dType.Length(); j++)
		{

			bool bSwapped = false;
			int nCountI = sleepStats.dType[i].count;
			int nCountJ = sleepStats.dType[j].count;
			if (nCountI < nCountJ || (nCountI == nCountJ && sleepStats.dType[i].className == sleepStats.dType[j].className))
			{
				TSleepStats::TType temp = sleepStats.dType[i];
				sleepStats.dType[i] = sleepStats.dType[j];
				sleepStats.dType[j] = temp;
			}
		}
	}



	sprintf(szBuf, "%d awake objects, %d asleep objects", sleepStats.nAwake, sleepStats.nAsleep);





	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuf, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);




	vOffset.y += vTextExtent.y;





	sprintf(szBuf, "*** %s objects: ***", s_bShowAwake ? "AWAKE" : "ASLEEP");
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuf, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);

	vOffset.y += vTextExtent.y;




	for (int i = 0; i < sleepStats.dType.Length(); i++)
	{




		sprintf(szBuf, "%-20s : %d", *sleepStats.dType[i].className, sleepStats.dType[i].count);
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuf, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	}
}

// GLOBAL: SHH 0x118e3448
bool TConsoleDebugDisplaySleep::s_bShowAwake = true;












// Switches the object list between awake and sleeping when a left or right key is pressed.
void TConsoleDebugDisplaySleep::Tick(float elapsed) // FUNCTION: SHH 0x1016a430
{
	if (IEngine()->Input()->DebugKeyState(DIK_LEFT) == 1 || IEngine()->Input()->DebugKeyState(DIK_NUMPAD4) == 1 ||
		IEngine()->Input()->DebugKeyState(DIK_RIGHT) == 1 || IEngine()->Input()->DebugKeyState(DIK_NUMPAD6) == 1)
		s_bShowAwake = !s_bShowAwake;

}
// Becomes the global instance and starts on timer context 1 with the sub-timers of a group shown.
TConsoleDebugDisplayTimer::TConsoleDebugDisplayTimer() // FUNCTION: SHH 0x1016a5f0
{
	s_pGlobal = this;
	m_expandIndex = 0;
	m_timerContextIndex = 1;
	m_showSub = true;
	m_lastDisplayTime = 0.0f;
	m_hasShown = false;
	m_budgetLoaded = false;
}
// Smooths the display time of an enabled timer and its enabled descendants and adds the times to dTime.
void TConsoleDebugDisplayTimer::AccumulateTimerValue(TTimer* pMgr, TArray<float>& dTime) // FUNCTION: SHH 0x1016a6f0 // Verify the timer smoothing expression and child traversal.
{
	if (!pMgr->enabled)
		return;

	pMgr->results.displayTime = pMgr->results.displayTime * 0.9f + pMgr->results.aveTime * 0.1f;
	dTime.Add(pMgr->results.displayTime);

	for (TTimer* pChild = pMgr->pChild; pChild; pChild = pChild->pSibling)
	{
		AccumulateTimerValue(pChild, dTime);
	}
}
// Writes a time with two decimals, optionally a hit count, and a name to buffer, without using sprintf.
void FastTimerString(char* buffer, float time, int count, const char* string, bool displayCounts) // FUNCTION: SHH 0x1016a780
{
	int adjTime = (int)(time * 100.0 + 0.5);
	int len = 4;
	if (adjTime > 9999)
	{
		len++;
		if (adjTime > 99999)
			len++;
	}





	buffer[len] = '0' + adjTime % 10;
	adjTime /= 10;
	buffer[len - 1] = '0' + adjTime % 10;
	adjTime /= 10;
	buffer[len - 2] = '.';
	buffer[len - 3] = '0' + adjTime % 10;
	if (len > 3)
	{
		adjTime /= 10;
		buffer[len - 4] = '0' + adjTime % 10;
		if (len > 4)
		{
			adjTime /= 10;
			buffer[len - 5] = '0' + adjTime % 10;
			if (len > 5)
				buffer[len - 6] = '0' + adjTime / 10;
		}
	}

	if (buffer[0] == '0')
		buffer[0] = ' ';
	buffer += len + 1;
	*buffer++ = ' ';
	if (displayCounts)
	{
		int value = count;
		len = (value >= 100) + 1;
		for (int i = len; i >= 0; i--)
		{
			if (i == 3 || value)
				buffer[i] = (char)(value % 10) + '0';
			else
				buffer[i] = ' ';
			value /= 10;
		}
		buffer += len + 1;
		*buffer++ = ' ';
	}

	StrCpy(buffer, string);

}
// Raises the peak at once when time exceeds it. Otherwise the peak drops after about a second, ever faster.
inline void AdjustPeak(float time, float& peakTime, float& peakFallOff) // FUNCTION: SHH 0x10198020
{



	if (time > peakTime)
	{
		peakTime = time;
		peakFallOff = 0.0f;
	}
	else if (time < peakTime)
	{
		peakFallOff += 2.0 / gGame->m_pUI->frameQueueDisplay_Full;
		if (peakFallOff > 2.0)
		{
			peakTime -= peakFallOff - 2.0;
			if (peakTime < time)
				peakTime = time;
		}
	}
}

























































// Draws the budget bars that DrawTimer collected for this frame, and clears the list.
void TConsoleDebugDisplayTimer::PostRender() // FUNCTION: SHH 0x1016a980 // Verify the bar renderer arguments and array accessor expansion.
{


	for (int i = 0; i < m_dBarRect.Length(); ++i)
	{
		TRnd2DPrim::Rectangle(m_dBarRect[i], true, m_dBarColor[i], true, 0.0f, true, -1);
	}

	m_dBarRect.Clear();
	m_dBarColor.Clear();
}
// Draws one timer as a text row with time and peak bars, then its children down to maxDepth.
void TConsoleDebugDisplayTimer::DrawTimer(const TRectangle& rcArea, TVector2& vOffset, int depth, TTimer* pMgr, const TVector2& vTextExtent, float minTime, int maxDepth, TTimer* pHighlight) // FUNCTION: SHH 0x1016aa30
{
	if (!pMgr->enabled)
		return;
	char szBuf[256];
	TVector2 vTmp;
	vTmp = vOffset;
	vTmp.x += depth * 9;



	AdjustPeak(pMgr->results.time, pMgr->results.peakTime, pMgr->results.peakFallOff);

	TColor color = IStandard->base.pIF->pDynamicParams->timerAveraging ? TColor(255, 255, 255, 255) : TColor(255, 255, 255, 0);


	if (pMgr->results.displayTime > minTime)
	{
		float frameTime = IStandard->base.pIF->pDynamicParams->timerAveraging ? pMgr->results.aveTime : pMgr->results.time;
		if (frameTime > 0.0)
		{
			int averageCount = (int)(float)pMgr->results.count;

			MemSet(szBuf, ' ', depth);
			int height = (int)vTextExtent.y - 1;
			FastTimerString(szBuf + depth, frameTime, averageCount, pMgr->desc, pMgr->depth > 1);
			float fps = frameTime > 0.01f ? 1000.0 / frameTime : 0.0;
			if (depth == 0 && StrIStr(pMgr->desc, "root") && fps > 0.0 && fps < 120.0)
				StrCat(szBuf, TString(" (%6.2f fps)", fps).GetBufPtr());



			if (pMgr == pHighlight)
				IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "=>", vOffset, color, DBGALIGN_LEFT);


			if (pMgr->depth == 1 && m_budget[pMgr->group] != 0.0 && pMgr->results.aveTime > m_budget[pMgr->group])
				color.Set(255, 200, 40, 40);
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, szBuf, vTmp, color, DBGALIGN_LEFT);



















			if (pMgr->depth == 1 && maxDepth == 1)
			{
				bool overBudget = false; // RULE-EXCEPTION: R36, retail computes this flag without reading it.
				if (m_budget[pMgr->group] != 0.0)
					overBudget = pMgr->results.aveTime > m_budget[pMgr->group];
				int widthBudget = (int)(m_budget[pMgr->group] / 33.0 * 66.0);
				int widthBar = (int)(pMgr->results.aveTime / 33.0 * 66.0);
				TRectangle rect;
				rect.x = (int)vOffset.x + rcArea.x + 150.0;
				rect.y = (int)vOffset.y + rcArea.y;
				rect.width = MMin(widthBar, widthBudget);
				rect.height = height - 1;

				if (rect.width != 0.0)
				{
					m_dBarColor.Add(TColor(128, 255, 255, 0));
					m_dBarRect.Add(rect);
				}
				if (widthBar > widthBudget)
				{
					m_dBarColor.Add(TColor(128, 255, 0, 0));
					TRectangle over;
					over.x = rect.x;
					over.y = rect.y;
					over.width = rect.width;
					over.height = rect.height;
					over.x += widthBudget;
					over.width = widthBar - widthBudget;
					m_dBarRect.Add(over);
				}
				rect.width = 1.0f;
				rect.y -= 1.0;
				rect.height += 2.0;
				m_dBarColor.Add(TColor(128, 255, 255, 255));
				m_dBarRect.Add(rect);
				rect.x += widthBudget;
				m_dBarColor.Add(TColor(128, 255, 255, 255));
				m_dBarRect.Add(rect);
			}
			if (s_bLogNextFrame)
			{
				MemSet(szBuf, ' ', depth);
				sprintf(szBuf + depth, "%8.2f %8d %s %8.2f %8.2f", frameTime, averageCount, pMgr->desc, pMgr->results.time, pMgr->results.peakTime);
				Log(TString(szBuf));
			}



			int x = (int)((int)vOffset.x + m_vLastExtent.x + rcArea.x);
			int y = (int)((int)vOffset.y + rcArea.y);
			float vl = frameTime * 0.01f;
			float vh = pMgr->results.peakTime * 0.01f;
			TRGBA barColor(0.5f, 1.0f, 1.0f, 0.0f);
			DrawBar(x, y, height, 0.0f, vl, barColor, true, true);
			DrawBar(x, y, height, vl, vh, TRGBA(0.5f, 1.0f, 0.0f, 0.0f), true, true);
			DrawBar(x, y, height, vh, vh, TRGBA(0.5f, 1.0f, 1.0f, 1.0f), true, false);
			if (depth == 0)
			{
				DrawBar(x, y - 1, height + 2, 0.16666666f, 0.16666666f, TRGBA(0.5f, 1.0f, 1.0f, 1.0f), true, false);
				DrawBar(x, y - 1, height + 2, 0.33333331f, 0.33333331f, TRGBA(0.5f, 1.0f, 1.0f, 1.0f), true, false);
				DrawBar(x, y - 1, height + 2, 0.66666663f, 0.66666663f, TRGBA(0.5f, 1.0f, 1.0f, 1.0f), true, false);
			}
			if (m_timerContextIndex == 0)
			{
				DrawBar(x, y, height, 0.16f, 0.16f, TRGBA(0.8f, 0.0f, 0.0f, 1.0f), true, false);
				DrawBar(x, y, height, 0.32f, 0.32f, TRGBA(0.8f, 0.0f, 0.0f, 1.0f), true, false);
				DrawBar(x, y, height, 0.48f, 0.48f, TRGBA(0.8f, 0.0f, 0.0f, 1.0f), true, false);
				DrawBar(x, y, height, 0.64f, 0.64f, TRGBA(0.8f, 0.0f, 0.0f, 1.0f), true, false);
			}
			vOffset.y += vTextExtent.y;
		}
	}




	int nTimer = 0;
	TTimer* dTimer[256];
	for (TTimer* pChild = pMgr->pChild; pChild; pChild = pChild->pSibling)
	{
		if (depth == 0)
			pChild->SortChildren(TTimerManager::GetOtherTimerContext(m_timerContextIndex), false);
		ASSERT(nTimer < 256);
		dTimer[nTimer++] = pChild;
	}





	{
		int nCPU;
		if (depth != 0)
		{
			bool swapped = true;
			while (swapped)
			{
				swapped = false;
				for (int i = 0; i < nTimer - 1; i++)
				{
					float fTime0 = IStandard->base.pIF->pDynamicParams->timerAveraging ? dTimer[i]->results.aveTime : dTimer[i]->results.time;
					float fTime1 = IStandard->base.pIF->pDynamicParams->timerAveraging ? dTimer[i + 1]->results.aveTime : dTimer[i + 1]->results.time;
					if (fTime0 < fTime1)
					{
						TTimer* pSwap = dTimer[i + 1];
						dTimer[i + 1] = dTimer[i];
						dTimer[i] = pSwap;
						swapped = true;
					}
				}
			}
			int nTimerGPU = 0;
			TTimer* dTimerGPU[256];
			nCPU = nTimer;
			for (int i = 0; i < nCPU; i++)
			{
				if (m_timerContextIndex == 0)
				{
					dTimerGPU[nTimerGPU++] = dTimer[i];
					for (int j = i; j < nCPU - 1; j++)
						dTimer[j] = dTimer[j + 1];
					nCPU--;
					i--;
				}
			}
			for (int i = 0; i < nTimerGPU; i++)
				dTimer[i + nCPU] = dTimerGPU[i];
		}
	}

	if (depth < maxDepth && nTimer)
	{
		// RULE-EXCEPTION: R36, retail caps against the member array but removes entries from the local list.
		while (m_dTimer.Length() > IStandard->base.pIF->pDynamicParams->timerMaxCount)
		{
			int iSmallest = 0;
			float fShortestTime = m_dTimer[0]->results.time + m_dTimer[0]->results.aveTime;
			for (int i = 1; i < m_dTimer.Length(); i++)
			{
				float time = m_dTimer[i]->results.time + m_dTimer[i]->results.aveTime;
				if (time < fShortestTime)
				{
					iSmallest = i;
					fShortestTime = time;
				}
			}
			nTimer--;
			for (int i = iSmallest; i < nTimer; i++)
				dTimer[i] = dTimer[i + 1];
		}
		for (int i = 0; i < nTimer; i++)
			DrawTimer(rcArea, vOffset, depth + 1, dTimer[i], vTextExtent, minTime, maxDepth, pHighlight);
	}














}
// Loads the time budget of each timer group from PerfBudget_PC.txt. Groups that are not listed get none.
void TConsoleDebugDisplayTimer::LoadBudgets() // FUNCTION: SHH 0x1016bfd0
{
	m_budgetLoaded = true;
	MemSet(m_budget, 0, sizeof(m_budget));
	const char* pBudgetName = "PerfBudget_PC.txt";
	if (StdFile::Exists(TFileName(pBudgetName).GetFilePath(), false))
	{
		TTextReaderParams params(":=", "'\"", " \t", "#");
		params.bReturnSeparators = false;
		TTextReader reader(TFileName(pBudgetName), params);
		if (reader.m_bInitialized)
		{
			for (unsigned int i = 0; i < reader.nLines; ++i)
			{
				if (reader.dLine[i].indexStringCount >= 2)
				{
					const char* pFirst = reader.GetLineString(i, 0);
					const char* pSecond = reader.GetLineString(i, 1);
					bool found = false;
					for (int j = 0; j < 16; ++j)
					{
						if (!StrICmp(pFirst, TTimerManager::CategoryEnumName((ETimerGroup)j)))
						{
							m_budget[j] = TString("%s", pSecond).ToFloat();
							found = true;
							break;
						}
					}
					if (!found)
					{
						Warning(WARNING_Programming, TString("Couldn't identify budget of name '%s'", pFirst));
					}
				}
			}
		}
	}
}

// Draws the timer groups of the selected thread and, if switched on, the slowest timers of one group below
// them. Until the user presses a key, that is the group with the highest average time. Also writes the timers
// to the log once when s_bLogNextFrame is set.
void TConsoleDebugDisplayTimer::DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent) // FUNCTION: SHH 0x1016c330
{
	if (!m_budgetLoaded)
		LoadBudgets();
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_STDTIMER_THREAD_START));
	TTimerManagerContext* pTimer = TTimerManager::GetOtherTimerContext(m_timerContextIndex);
	if (!m_hasShown)
	{
		int bestIndex = 0;
		for (int i = 1; i < 16; ++i)
		{
			if (pTimer->dGroup[i].enabled && pTimer->dGroup[i].results.aveTime > pTimer->dGroup[bestIndex].results.aveTime)
				bestIndex = i;
		}
		m_expandIndex = bestIndex;
	}
	TVector2 vOffset(0.0f, 0.0f);
	if (s_bLogNextFrame)
	{
		Log("TGO::DumpTimerHierarchy : Begin dump...");
		Log("Average Time, Hit Count, Description, ActualTime, PeakTime ");
		Log("-----------------------------------------------------------");
	}
	g_dConsoleBars.Clear();
	g_dBarColors.Clear();
	const char* pName;
	if (m_timerContextIndex == 0)
		pName = "GPU Thread";
	else if (pTimer->m_threadIndex > -1)
		pName = TThreadManager::GetThreadNameByIndex(pTimer->m_threadIndex);
	else
		pName = "";
	TString threadName("%s", pName);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *threadName, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;
	DrawTimer(rcArea, vOffset, 0, &pTimer->root, vTextExtent, -1.0f, 1, m_showSub ? &pTimer->dGroup[m_expandIndex] : NULL);
	if (m_showSub)
	{
		m_lastDisplayTime = TGO::GetTotalElapsedGameTime() + 0.25;
		TArray<float> dTime;
		AccumulateTimerValue(&pTimer->dGroup[m_expandIndex], dTime);
		float minTime = 0.0f;
		int n = dTime.Length();
		float* f = dTime.Begin();
		for (int i = 0; i < n - 1; ++i)
		{
			for (int j = i + 1; j < n; ++j)
			{
				if (f[i] < f[j])
				{
					float t = f[i];
					f[i] = f[j];
					f[j] = t;
				}
			}
		}
		n = MMin(dTime.Length(), IStandard->base.pIF->pDynamicParams->timerMaxCount);
		if (n == 0)
			minTime = 0.0f;
		else
			minTime = dTime.At(n - 1);
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "==========================", vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
		DrawTimer(rcArea, vOffset, 1, &TTimerManager::GetOtherTimerContext(m_timerContextIndex)->dGroup[m_expandIndex], vTextExtent, minTime, 2, NULL);
	}
	if (s_bLogNextFrame)
		Log("-----------------------------------------------------------");
	s_bLogNextFrame = false;
}






















// Reads the keys of the timer window. Up and down pick a group that has time, left and right show or hide its
// timers, and Ctrl with left or right picks another thread. Ctrl+F3 switches averaging on or off or, while no
// time passes, whether the timers update when the game is frozen.
void TConsoleDebugDisplayTimer::Tick(float elapsed) // FUNCTION: SHH 0x1016c8e0
{
	TCriticalSectionLocker __aStdCriticalSectionLocker__(TCriticalSection::StdCriticalSection(STD_CRITSEC_STDTIMER_THREAD_START));

	TTimerManagerContext* pTimer = TTimerManager::GetOtherTimerContext(s_pGlobal->m_timerContextIndex);
	bool bScan;
	if (L_HoldingControl() && !L_HoldingAlt() && !L_HoldingShift())
	{




		bScan = true;


		TTimerManagerContext* pNewTimer = 0;

		if (IEngine()->Input()->DebugKeyState(DIK_LEFT) == 1 ||
			IEngine()->Input()->DebugKeyState(DIK_NUMPAD4) == 1)
		{

			while (bScan)
			{
				s_pGlobal->m_timerContextIndex--;
				if (s_pGlobal->m_timerContextIndex < 0) s_pGlobal->m_timerContextIndex = 9;

				pNewTimer = TTimerManager::GetOtherTimerContext(s_pGlobal->m_timerContextIndex);


				if (pNewTimer->dGroup[16].results.time != 0.0f) bScan = false;
			}
		}
		if (IEngine()->Input()->DebugKeyState(DIK_RIGHT) == 1 ||
			IEngine()->Input()->DebugKeyState(DIK_NUMPAD6) == 1)
		{
			while (bScan)
			{
				s_pGlobal->m_timerContextIndex++;
				if (s_pGlobal->m_timerContextIndex >= 10) s_pGlobal->m_timerContextIndex = 0;

				pNewTimer = TTimerManager::GetOtherTimerContext(s_pGlobal->m_timerContextIndex);


				if (pNewTimer->dGroup[16].results.time != 0.0f) bScan = false;
			}
		}
	}
	else
	{
		if (IEngine()->Input()->DebugKeyState(DIK_LEFT) == 1 || IEngine()->Input()->DebugKeyState(DIK_NUMPAD4) == 1 ||
			IEngine()->Input()->DebugKeyState(DIK_RIGHT) == 1 || IEngine()->Input()->DebugKeyState(DIK_NUMPAD6) == 1)
		{
			s_pGlobal->m_showSub = !s_pGlobal->m_showSub;
			s_pGlobal->m_hasShown = true;
		}
	}
	if (IEngine()->Input()->DebugKeyState(DIK_UP) == 1 || IEngine()->Input()->DebugKeyState(DIK_NUMPAD8) == 1)
	{
		s_pGlobal->m_expandIndex--;
		float fTime = 0.0f;
		if (s_pGlobal->m_expandIndex > -1)
		{
			TTimer& timer = pTimer->dGroup[s_pGlobal->m_expandIndex];
			fTime = IStandard->base.pIF->pDynamicParams->timerAveraging ? timer.results.aveTime : timer.results.time;
		}
		while (s_pGlobal->m_expandIndex < 0 || !pTimer->dGroup[s_pGlobal->m_expandIndex].enabled || fTime == 0.0f)
		{
			if (s_pGlobal->m_expandIndex < 0)
				s_pGlobal->m_expandIndex = 15;
			else
				s_pGlobal->m_expandIndex--;

			if (s_pGlobal->m_expandIndex > -1)
			{
				TTimer& timer = pTimer->dGroup[s_pGlobal->m_expandIndex];
				fTime = IStandard->base.pIF->pDynamicParams->timerAveraging ? timer.results.aveTime : timer.results.time;
			}
		}
		s_pGlobal->m_hasShown = true;
	}
	if (IEngine()->Input()->DebugKeyState(DIK_DOWN) == 1 || IEngine()->Input()->DebugKeyState(DIK_NUMPAD2) == 1)
	{
		s_pGlobal->m_expandIndex++;
		float fTime = 0.0f;
		if (s_pGlobal->m_expandIndex < 16)
		{
			TTimer& timer = pTimer->dGroup[s_pGlobal->m_expandIndex];
			fTime = IStandard->base.pIF->pDynamicParams->timerAveraging ? timer.results.aveTime : timer.results.time;
		}
		while (s_pGlobal->m_expandIndex >= 16 || !pTimer->dGroup[s_pGlobal->m_expandIndex].enabled || fTime == 0.0f)
		{
			if (s_pGlobal->m_expandIndex >= 16)
				s_pGlobal->m_expandIndex = 0;
			else
				s_pGlobal->m_expandIndex++;

			if (s_pGlobal->m_expandIndex < 16)
			{
				TTimer& timer = pTimer->dGroup[s_pGlobal->m_expandIndex];
				fTime = IStandard->base.pIF->pDynamicParams->timerAveraging ? timer.results.aveTime : timer.results.time;
			}
		}
		s_pGlobal->m_hasShown = true;
	}






	if (IEngine()->Input()->DebugKeyState(DIK_F3) == 1)
	{
		if (L_HoldingControl() && !L_HoldingAlt() && !L_HoldingShift())
		{
			if (elapsed == 0.0f)
				IStandard->base.pIF->pDynamicParams->timerUpdateWhileFrozen = !IStandard->base.pIF->pDynamicParams->timerUpdateWhileFrozen;
			else
				IStandard->base.pIF->pDynamicParams->timerAveraging = !IStandard->base.pIF->pDynamicParams->timerAveraging;
		}
	}

}

















// Starts with all counters at 0 and without any characters.
TConsoleDebugDisplayBoneUpdateInfo::TConsoleDebugDisplayBoneUpdateInfo() : m_NumberOfBonesUpdated_Pickups(0), m_NumberOfBonesUpdated_Capsules(0), 	  m_InTimeFreezeMode(false), m_Saved_Pickups(0), m_Saved_Capsules(0) // FUNCTION: SHH 0x1016d4d0
{
}


// Shows how many bones were updated for each character (root-relative and for capsules) and in total, and
// resets the counters for the next frame. While time is frozen, the last counts stay on screen. No code reports
// bone updates, so only zero totals appear.
void TConsoleDebugDisplayBoneUpdateInfo::DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent) // FUNCTION: SHH 0x1016d5b0
{
	if (!m_InTimeFreezeMode)
	{
		if (TGO::InTimeFreezeMode())
			m_InTimeFreezeMode = true;
		UpdateSavedData();
	}
	else
	{
		if (!TGO::InTimeFreezeMode())
			m_InTimeFreezeMode = false;
		if (TGO::Time_GetModifiedElapsed() > 0.0f)
			UpdateSavedData();
	}
	ResetWorkingData();
	TRectangle WholeWindow;
	WholeWindow.x = rcArea.x;
	WholeWindow.y = rcArea.y;
	WholeWindow.width = 40.0f;
	WholeWindow.height = m_dSavedBoneUpdatesPerCharacter.Length() * vTextExtent.y;
	TColor WholeWindowColor(30, 30, 30, 30);
	TColor TextColor(255, 255, 255, 255);
	TRnd2DPrim::Rectangle(WholeWindow, true, WholeWindowColor, true, 0.0f, true, -1);
	TVector2 ScreenPosition;
	ScreenPosition.x = rcArea.x;
	ScreenPosition.y = rcArea.y;
	char Buffer[256];
	sprintf(Buffer, "Character       RootRel  Capsule");
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, Buffer, ScreenPosition, TextColor, DBGALIGN_LEFT);
	ScreenPosition.y += vTextExtent.y;
	TBoneUpdatesPerCharacter** Index = m_dSavedBoneUpdatesPerCharacter.Begin();
	TBoneUpdatesPerCharacter** End = m_dSavedBoneUpdatesPerCharacter.End();
	for (; Index != End; ++Index)
	{
		ScreenPosition.x = rcArea.x;
		TBoneUpdatesPerCharacter* pBoneUpdatesPerCharacter = *Index;
		const char* pTemp = pBoneUpdatesPerCharacter->m_pCharacterName;
		sprintf(Buffer, "%s", pTemp);
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, Buffer, ScreenPosition, TextColor, DBGALIGN_LEFT);
		int Length = StrLen(pTemp);
		ScreenPosition.x += vTextExtent.x * MMax(Length, 16);
		sprintf(Buffer, "%4i     %4i", pBoneUpdatesPerCharacter->m_NumberOfBonesUpdated_Pickups, pBoneUpdatesPerCharacter->m_NumberOfBonesUpdated_Capsules);
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, Buffer, ScreenPosition, TextColor, DBGALIGN_LEFT);
		ScreenPosition.y += vTextExtent.y;
	}
	ScreenPosition.x = rcArea.x;
	ScreenPosition.y += vTextExtent.y;
	sprintf(Buffer, "Totals          %4i     %4i", m_Saved_Pickups, m_Saved_Capsules);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, Buffer, ScreenPosition, TextColor, DBGALIGN_LEFT);
}






































// Does nothing.
void TConsoleDebugDisplayBoneUpdateInfo::PostRender() // FUNCTION: SHH 0x1016d9b0
{
}




// Sets the bone counters of all characters and the totals back to 0, but keeps the character records.
void TConsoleDebugDisplayBoneUpdateInfo::ResetWorkingData() // FUNCTION: SHH 0x1016d9c0
{
	TBoneUpdatesPerCharacter** pIt = m_dBoneUpdatesPerCharacter.Begin();
	TBoneUpdatesPerCharacter** pEnd = m_dBoneUpdatesPerCharacter.End();
	for (; pIt != pEnd; ++pIt)
	{
		TBoneUpdatesPerCharacter* pUpdates = *pIt;
		pUpdates->m_NumberOfBonesUpdated_Pickups = 0;
		pUpdates->m_NumberOfBonesUpdated_Capsules = 0;
	}
	m_NumberOfBonesUpdated_Pickups = 0;
	m_NumberOfBonesUpdated_Capsules = 0;
}







// Copies the current counters to the ones that are shown, and adds a record for each new character. Relies on
// both lists having the same order.
void TConsoleDebugDisplayBoneUpdateInfo::UpdateSavedData() // FUNCTION: SHH 0x1016da40
{


	if (m_dSavedBoneUpdatesPerCharacter.Length() != m_dBoneUpdatesPerCharacter.Length())
	{
		for (int i = m_dSavedBoneUpdatesPerCharacter.Length(); i < m_dBoneUpdatesPerCharacter.Length(); ++i)
		{
			TBoneUpdatesPerCharacter* unk1 = m_dBoneUpdatesPerCharacter[i];

			TBoneUpdatesPerCharacter* pNew = new TBoneUpdatesPerCharacter(unk1->m_pCharacterName);
			m_dSavedBoneUpdatesPerCharacter.Add(pNew);
		}
	}



	TBoneUpdatesPerCharacter** unk2 = m_dBoneUpdatesPerCharacter.Begin();
	TBoneUpdatesPerCharacter** unk3 = m_dBoneUpdatesPerCharacter.End();

	TBoneUpdatesPerCharacter** unk4 = m_dSavedBoneUpdatesPerCharacter.Begin();
	TBoneUpdatesPerCharacter** unk5 = m_dSavedBoneUpdatesPerCharacter.End();

	for (; unk2 != unk3 && unk4 != unk5; ++unk2, ++unk4)
	{
		TBoneUpdatesPerCharacter* unk7 = *unk2;
		TBoneUpdatesPerCharacter* unk6 = *unk4;
		unk6->m_NumberOfBonesUpdated_Pickups = unk7->m_NumberOfBonesUpdated_Pickups;
		unk6->m_NumberOfBonesUpdated_Capsules = unk7->m_NumberOfBonesUpdated_Capsules;
	}

	m_Saved_Pickups = m_NumberOfBonesUpdated_Pickups;
	m_Saved_Capsules = m_NumberOfBonesUpdated_Capsules;
}


// Adds a record with zero counts for a character and returns it. The name is not copied, and an existing record
// with the same name is not looked for.
TConsoleDebugDisplayBoneUpdateInfo::TBoneUpdatesPerCharacter* TConsoleDebugDisplayBoneUpdateInfo::AddBoneUpdatesPerCharacter(const char* pName) // FUNCTION: SHH 0x1016dbe0 // Verify the inline record constructor and array insertion.
{
	TBoneUpdatesPerCharacter* pBoneUpdatesPerCharacter = new TBoneUpdatesPerCharacter(pName);

	m_dBoneUpdatesPerCharacter.Add(pBoneUpdatesPerCharacter);

	return pBoneUpdatesPerCharacter;
}




// Returns the record of the character with this name, ignoring case, or NULL if there is none.
TConsoleDebugDisplayBoneUpdateInfo::TBoneUpdatesPerCharacter* TConsoleDebugDisplayBoneUpdateInfo::GetBoneUpdatesPerCharacter(const char* pName) // FUNCTION: SHH 0x1016dc60
{
	TBoneUpdatesPerCharacter** pIt = m_dBoneUpdatesPerCharacter.Begin();
	TBoneUpdatesPerCharacter** pEnd = m_dBoneUpdatesPerCharacter.End();
	for (; pIt != pEnd; ++pIt)
	{
		TBoneUpdatesPerCharacter* pUpdates = *pIt;
		const char* pCharacterName = pUpdates->m_pCharacterName;
		if (StrICmp(pName, pCharacterName) == 0)
			return pUpdates;
	}
	return 0;
}








// Returns true if there is a record for the character with this name.
bool TConsoleDebugDisplayBoneUpdateInfo::BoneUpdatesPerCharacterContains(const char* pName) // FUNCTION: SHH 0x1016dce0
{
	if (GetBoneUpdatesPerCharacter(pName))
		return true;
	return false;

}


TArray<TNetworkInfo> TConsoleDebugDisplayNetwork::m_dNetworkInfo;
// Becomes the global instance and starts on the first entry with the details shown.
TConsoleDebugDisplayNetwork::TConsoleDebugDisplayNetwork() // FUNCTION: SHH 0x1016dd10
{
	s_pGlobal = this;
	m_expandIndex = 0;
	m_showSub = true;
}

// Draws nothing; the network window has no contents.
void TConsoleDebugDisplayNetwork::DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent) // FUNCTION: SHH 0x1016dd90
{


















































































































































}
// Reads the keys and drops events after 30 seconds. Has no effect, because networking is never active.
void TConsoleDebugDisplayNetwork::Tick(float elapsed) // FUNCTION: SHH 0x1016dda0
{
	if (!TNetwork::IsActive())
		return;
	unsigned short numSystems = 0;
	TNetwork::GetConnectionList(NULL, &numSystems);
	if (IEngine()->Input()->DebugKeyState(DIK_LEFT) == 1 || IEngine()->Input()->DebugKeyState(DIK_NUMPAD4) == 1 ||
		IEngine()->Input()->DebugKeyState(DIK_RIGHT) == 1 || IEngine()->Input()->DebugKeyState(DIK_NUMPAD6) == 1)
		s_pGlobal->m_showSub = !s_pGlobal->m_showSub;
	if (IEngine()->Input()->DebugKeyState(DIK_UP) == 1 || IEngine()->Input()->DebugKeyState(DIK_NUMPAD8) == 1)
	{
		s_pGlobal->m_expandIndex--;
		if (s_pGlobal->m_expandIndex < 0)
			s_pGlobal->m_expandIndex = numSystems;
	}
	if (IEngine()->Input()->DebugKeyState(DIK_DOWN) == 1 || IEngine()->Input()->DebugKeyState(DIK_NUMPAD2) == 1)
	{
		s_pGlobal->m_expandIndex++;
		if (s_pGlobal->m_expandIndex >= numSystems)
			s_pGlobal->m_expandIndex = 0;
	}
	for (int i = 0; i < m_dNetworkInfo.Length(); ++i)
	{
		m_dNetworkInfo[i].fTimeSinceEvent -= elapsed;
		if (m_dNetworkInfo[i].fTimeSinceEvent < -30.0)
		{
			m_dNetworkInfo.Remove(i);
			break;
		}
	}
}





// Adds a message about a player to the network window's event list, with its age set to 0.
void TConsoleDebugDisplayNetwork::AddNewNetworkEvent(const int playerId, const TString& msg, const bool isImportant) // FUNCTION: SHH 0x1016e280
{
	m_dNetworkInfo.Add(TNetworkInfo(playerId, msg, isImportant, 0.0f));
}











































































































// Lists the last three hits with attacker, defender, attack, reaction, location, damage and momentum. Below
// that it shows the details of the most recent one: each result (damage, homing, tween, power level, sound,
// effect and so on) with the name of the table it came from, or "None".
void TConsoleDebugDisplayReaction::DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent) // FUNCTION: SHH 0x1016e310
{
	TVector2 vOffset(0.0f, 0.0f);
	if (gGame->m_pUI->nReaction == 0)
	{
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "< None >", vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	}
	else
	{
		float fWidth;
		float fHeight;
		int fieldWidth = 10;
		int moveFieldWidth = 10;
		char* pFormat = "%-10s %-10s %-10s %-15s %-10s %-8s %-10s %-10s";
		const char* separator = "-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------";
		TRndDeviceManager::GetDisplayResolution(fWidth, fHeight, 0);
		if (fWidth <= 640.0)
		{
			pFormat = "%-8s %-8s %-8s %-8s %-8s %-8s %-8s %-10s";
			fieldWidth = 8;
			moveFieldWidth = 8;
		}
		else if (fWidth > 800.0)
		{
			pFormat = "%-15s %-15s %-20s %-20s %-10s %-10s %-10s %-10s";
			fieldWidth = 15;
			moveFieldWidth = 20;
		}
		TString title(pFormat, "Attacker", "Defender", "Attack", "Reaction", "Location", "Damage", "Momentum", "AttackerReaction");
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, title.GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, separator, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
		for (int i = 0; i < gGame->m_pUI->nReaction; i++)
		{
			const TReactionDesc& desc = gGame->m_pUI->dReaction[i];
			float fWidth;
			float fHeight;
			TRndDeviceManager::GetDisplayResolution(fWidth, fHeight, 0);
			TString momentumString("%i, %i, %i", desc.momentumX, desc.momentumY, desc.momentumZ);
			if (fWidth <= 640.0)
				momentumString = TString("%i,%i,%i", desc.momentumX, desc.momentumY, desc.momentumZ);
			if (desc.momentumBlock > 0.0f)
			{
				momentumString = TString("%i, %i, %i, %i", desc.momentumX, desc.momentumY, desc.momentumZ, desc.momentumBlock);
				if (fWidth <= 640.0)
					momentumString = TString("%i,%i,%i,%i", desc.momentumX, desc.momentumY, desc.momentumZ, desc.momentumBlock);
			}
			TString damageString("%.2f", desc.damage);
			if (desc.modifiedDamage != desc.damage && desc.modifiedDamage >= 0.0f)
				damageString = TString("%.1f->%.1f", desc.damage, desc.modifiedDamage);
			else if (desc.damageTicks && desc.damage > 0.0f)
				damageString = TString("%.1f(%i)", desc.damage, desc.damageTicks);
			TArray<TString> hitLocs;
			desc.hitLocation.GetDelimited(hitLocs, ' ', false);
			TString firstHitLoc = hitLocs.Length() ? hitLocs[0] : TString("");
			TString attackMove;
			if (desc.dReactionEntryNames.Length())
				attackMove = desc.dReactionEntryNames[0];
			TString entry(pFormat, desc.attacker.Left(fieldWidth).GetBufPtr(), desc.defender.Left(fieldWidth).GetBufPtr(), attackMove.Left(moveFieldWidth).GetBufPtr(), desc.reaction.Left(moveFieldWidth).GetBufPtr(), firstHitLoc.GetBufPtr(), damageString.GetBufPtr(), momentumString.GetBufPtr(), desc.reactionAttacker.GetBufPtr());
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, entry.GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
			vOffset.y += vTextExtent.y;
			for (int j = 1; j < hitLocs.Length(); j++)
			{
				TString entry(pFormat, "", "", "", "", hitLocs.At(j).GetBufPtr(), "", "", "");
				IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, entry.GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
				vOffset.y += vTextExtent.y;
			}
		}
		vOffset.y += vTextExtent.y * 2.0;
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "----------------------------------------------------------------------", vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y * 2.0;
		const TReactionDesc& desc = gGame->m_pUI->dReaction[gGame->m_pUI->nReaction - 1];
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%s attacks %s:", desc.attacker.GetBufPtr(), desc.defender.GetBufPtr()).GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y * 2.0;
		const TReactionDescDetailed* pDetailed = &TGO::GetDetailedReaction();
		TString moveTypeString;
		for (int i = 0; i < pDetailed->moveTypes.Length(); i++)
		{
			if (i)
				moveTypeString.Append(TString(", "));
			moveTypeString.Append(pDetailed->moveTypes.At(i));
		}
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20s", "Move List Types", moveTypeString.GetBufPtr()).GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
		TString attackerClassString;
		for (int i = 0; i < pDetailed->attackerClassTypes.Length(); i++)
		{
			if (i)
				attackerClassString.Append(TString(", "));
			attackerClassString.Append(pDetailed->attackerClassTypes.At(i));
		}
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20s", "Attacker Types", attackerClassString.GetBufPtr()).GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
		TString defenderClassString;
		for (int i = 0; i < pDetailed->defenderClassTypes.Length(); i++)
		{
			if (i)
				defenderClassString.Append(TString(", "));
			defenderClassString.Append(pDetailed->defenderClassTypes.At(i));
		}
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20s", "Defender Types", defenderClassString.GetBufPtr()).GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
		vOffset.y += vTextExtent.y * 2.0;
		if (pDetailed->reaction_table)
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20s %-15s", "Reaction", pDetailed->reaction.GetBufPtr(), pDetailed->reaction_table->GetName()).GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		else
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20s %-15s", "Reaction", "", "None").GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
		TString damageString;
		if (pDetailed->damage == pDetailed->modifiedDamage || pDetailed->modifiedDamage < 0.0f)
			damageString = TString("%.1f", pDetailed->damage);
		else
			damageString = TString("%.1f->%.1f", pDetailed->damage, pDetailed->modifiedDamage);
		if (pDetailed->damage_table)
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20s %-15s", "Damage", damageString.GetBufPtr(), pDetailed->damage_table->GetName()).GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		else
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20s %-15s", "Damage", "", "None").GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
		if (pDetailed->damageTicks > 0)
		{
			if (pDetailed->damage_table)
				IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20i %-15s", "Damage Ticks", pDetailed->damageTicks, pDetailed->damage_table->GetName()).GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
			else
				IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20s %-15s", "Damage Ticks", "", "None").GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
			vOffset.y += vTextExtent.y;
		}
		if (pDetailed->homingTicks_table)
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20i %-15s", "Homing Ticks", pDetailed->homingTicks, pDetailed->homingTicks_table->GetName()).GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		else
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20s %-15s", "Homing Ticks", "", "None").GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
		if (pDetailed->homingOffset_table)
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20i %-15s", "Homing Offset", pDetailed->homingOffset, pDetailed->homingOffset_table->GetName()).GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		else
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20s %-15s", "Homing Offset", "", "None").GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
		if (pDetailed->skip_table)
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20i %-15s", "Skip", pDetailed->skip, pDetailed->skip_table->GetName()).GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		else
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20s %-15s", "Skip", "", "None").GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
		if (pDetailed->tween_table)
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20i %-15s", "Tween", pDetailed->tween, pDetailed->tween_table->GetName()).GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		else
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20s %-15s", "Tween", "", "None").GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
		if (pDetailed->lengthMod_table)
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20i %-15s", "Length Mod", pDetailed->lengthMod, pDetailed->lengthMod_table->GetName()).GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		else
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20s %-15s", "Length Mod", "", "None").GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
		if (pDetailed->lengthModBlock_table)
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20i %-15s", "Length Mod Block", pDetailed->lengthModBlock, pDetailed->lengthModBlock_table->GetName()).GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		else
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20s %-15s", "Length Mod Block", "", "None").GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
		TString momentumString("%i, %i, %i", (int)pDetailed->momentumVector.x, (int)pDetailed->momentumVector.y, (int)pDetailed->momentumVector.z);
		if (pDetailed->momentumBlockValue > 0.0f)
		{
			if (pDetailed->bHitBlockingCharacter)
				momentumString = TString("%i, %i, %i, [ %i ]", (int)pDetailed->momentumVector.x, (int)pDetailed->momentumVector.y, (int)pDetailed->momentumVector.z, (int)pDetailed->momentumBlockValue);
			else
				momentumString = TString("[ %i, %i, %i ], %i", (int)pDetailed->momentumVector.x, (int)pDetailed->momentumVector.y, (int)pDetailed->momentumVector.z, (int)pDetailed->momentumBlockValue);
		}
		if (pDetailed->momentumVector != pDetailed->modifiedMomentumVector)
		{
			TString modifiedMomentumString("%i, %i, %i -> %i, %i, %i", (int)pDetailed->momentumVector.x, (int)pDetailed->momentumVector.y, (int)pDetailed->momentumVector.z, (int)pDetailed->modifiedMomentumVector.x, (int)pDetailed->modifiedMomentumVector.y, (int)pDetailed->modifiedMomentumVector.z);
			if (pDetailed->momentumBlockValue > 0.0f)
				modifiedMomentumString = TString("%i, %i, %i, %i -> %i, %i, %i, %i", (int)pDetailed->momentumVector.x, (int)pDetailed->momentumVector.y, (int)pDetailed->momentumVector.z, (int)pDetailed->momentumBlockValue, (int)pDetailed->modifiedMomentumVector.x, (int)pDetailed->modifiedMomentumVector.y, (int)pDetailed->modifiedMomentumVector.z, (int)pDetailed->modifiedMomentumBlockValue);
			if (pDetailed->momentum_table)
				IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20s %-15s", "Momentum", modifiedMomentumString.GetBufPtr(), pDetailed->momentum_table->GetName()).GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
			else
				IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20s %-15s", "Momentum", "", "None").GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
			vOffset.y += vTextExtent.y;
		}
		else
		{
			if (pDetailed->momentum_table)
				IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20s %-15s", "Momentum", momentumString.GetBufPtr(), pDetailed->momentum_table->GetName()).GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
			else
				IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20s %-15s", "Momentum", "", "None").GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
			vOffset.y += vTextExtent.y;
		}
		if (pDetailed->modifiedPowerLevel != -1)
		{
			TString powerString("%i->%i", pDetailed->powerLevel, pDetailed->modifiedPowerLevel);
			if (pDetailed->powerLevel_table)
				IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20s %-15s", "Power Level", powerString.GetBufPtr(), pDetailed->powerLevel_table->GetName()).GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
			else
				IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20s %-15s", "Power Level", "", "None").GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
			vOffset.y += vTextExtent.y;
		}
		else
		{
			if (pDetailed->powerLevel_table)
				IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20i %-15s", "Power Level", pDetailed->powerLevel, pDetailed->powerLevel_table->GetName()).GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
			else
				IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20s %-15s", "Power Level", "", "None").GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
			vOffset.y += vTextExtent.y;
		}
		TString ranks;
		TString modifiedRanks;
		for (int i = 0; i < 32; i++)
		{
			int flag = 1 << i;
			if (flag & pDetailed->rankFlags)
			{
				const char* pRank = TGCoreInterface::GetGCoreInterface()->ConvertRankToString(i);
				ranks.Append(TString(pRank));
				ranks.Append(' ');
			}
			if (pDetailed->modifiedRankFlags != -1 && (flag & pDetailed->modifiedRankFlags))
			{
				const char* pRank = TGCoreInterface::GetGCoreInterface()->ConvertRankToString(i);
				modifiedRanks.Append(TString(pRank));
				modifiedRanks.Append(' ');
			}
		}
		if (pDetailed->modifiedRankFlags != -1)
		{
			TString rankString("%s->%s", ranks.GetBufPtr(), modifiedRanks.GetBufPtr());
			if (pDetailed->powerLevel_table)
				IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20s %-15s", "Rank Flag", rankString.GetBufPtr(), pDetailed->powerLevel_table->GetName()).GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
			else
				IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20s %-15s", "Rank Flag", "", "None").GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
			vOffset.y += vTextExtent.y;
		}
		else
		{
			if (pDetailed->powerLevel_table)
				IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20s %-15s", "Rank Flag", ranks.GetBufPtr(), pDetailed->powerLevel_table->GetName()).GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
			else
				IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20s %-15s", "Rank Flag", "", "None").GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
			vOffset.y += vTextExtent.y;
		}
		if (pDetailed->sound_table)
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20s %-15s", "Sound", pDetailed->sound.GetBufPtr(), pDetailed->sound_table->GetName()).GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		else
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20s %-15s", "Sound", "", "None").GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
		TString soundVolumeString = pDetailed->sound.IsEmpty() ? TString("") : TString("%.2f", pDetailed->soundVolume);
		if (pDetailed->sound_table)
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20s %-15s", "Sound Volume", soundVolumeString.GetBufPtr(), pDetailed->sound_table->GetName()).GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		else
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20s %-15s", "Sound Volume", "", "None").GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
		if (pDetailed->effect_table)
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20s %-15s", "Effect", pDetailed->effect.ToCharPtr(), pDetailed->effect_table->GetName()).GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		else
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20s %-15s", "Effect", "", "None").GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
		if (pDetailed->characterSkinDamageType_table)
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20s %-15s", "SkinDamage", pDetailed->strCharacterSkinDamageType.GetBufPtr(), pDetailed->characterSkinDamageType_table->GetName()).GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		else
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20s %-15s", "SkinDamage", "", "None").GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
		if (pDetailed->reactionAttacker_table)
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20s %-15s", "Attacker Reaction", pDetailed->reactionAttacker.GetBufPtr(), pDetailed->reactionAttacker_table->GetName()).GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		else
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20s %-15s", "Attacker Reaction", "", "None").GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
		if (pDetailed->skipAttacker_table)
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20i %-15s", "Skip Attacker", pDetailed->skipAttacker, pDetailed->skipAttacker_table->GetName()).GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		else
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20s %-15s", "Skip Attacker", "", "None").GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
		if (pDetailed->tweenAttacker_table)
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20i %-15s", "Tween Attacker", pDetailed->tweenAttacker, pDetailed->tweenAttacker_table->GetName()).GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		else
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%-20s %-20s %-15s", "Tween Attacker", "", "None").GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	}
}
// Shows the player's recent button presses, stick speed and angle, camera stick input and tap counts.
void TConsoleDebugInput::DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent) // FUNCTION: SHH 0x10171f40
{
	static const char* buttonName[] =
	{
		"Forward", "Backward", "Left", "Rigt", "Punch", "Kick",
		"Jump", "Stalk", "Block", "Use", "Reload", NULL,
	};
	TVector2 vOffset(0.0f, 0.0f);
	char buff[256];
	char buff2[256];





	unsigned char stream = static_cast<ICharacter*>(TGO::GetPlayer())->inputId;



















	sprintf(buff, "%-10s", "button");
	for (int Count = 0; Count < 30; Count++)
	{
		int Number = Count % 10;
		if (Number == 0)
			Number = Count;

		sprintf(buff2, "%-2d", Number);
		strcat(buff, buff2);
	}
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, buff, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);


	for (int i = 0; buttonName[i]; i++)
	{
		vOffset.y += vTextExtent.y;
		int c = 9;
		bool bTriggered = false;
		sprintf(buff, "%-10s", buttonName[i]);


		const TCommandState& CommandState = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetCommandStateDirect(stream, i, true, 0);

		for (int j = 0; j < MAX_INPUT_FRAMES && j < 30; j++)
		{
			if (static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetCommandStateDirect(stream, i, true, j).m_Info.m_on > 0)
			{
				buff[++c] = '*';
				bTriggered = true;
			}
			else
			{
				buff[++c] = '.';
			}

			if (j % 5)
				buff[++c] = ' ';
			else
				buff[++c] = '|';
		}

		c++;

		sprintf(buff + c, " %5.2f", CommandState.m_Info.m_value);


		if (bTriggered)
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, buff, vOffset, TColor(255, 255, 255, 0), DBGALIGN_LEFT);
		else
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, buff, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);

	}


	vOffset.y += vTextExtent.y;


	for (int LoopIndex = 0; LoopIndex < 4; LoopIndex++)
	{
		const int StartIndex = LoopIndex * 15;

		vOffset.y += vTextExtent.y;

		int c = 9;

		MemSet(buff, 0, sizeof(buff));
		sprintf(buff, "%10s", " ");

		for (int j = 0; j < 15; j++)
		{
			sprintf(buff2, "%4d", j + StartIndex);
			strcat(buff, buff2);
		}

		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, buff, vOffset, TColor(255, 255, 255, 0), DBGALIGN_LEFT);

		int InputTick = 0;
		TInputStream::TStickState* pStickState = NULL;
		bool bTriggered;
		InputTick = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetInputFrame();
		InputTick -= StartIndex;
		if (InputTick < 0)
			InputTick += MAX_INPUT_FRAMES;

		pStickState = &static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetInputStream(stream)->m_StickStateArray[InputTick];

		vOffset.y += vTextExtent.y;

		c = 9;

		bTriggered = false;



		sprintf(buff, "%10s", "Speed");

		for (int j = 0; j < MAX_INPUT_FRAMES && j < 15; j++)
		{
			const float& StickAngle = pStickState->m_StickAngle;
			const float& StickSpeed = pStickState->m_StickSpeed;

			if (StickSpeed >= 0.01f)
			{
				bTriggered = true;
				sprintf(buff2, "%4.1f", StickSpeed);
			}
			else
			{
				sprintf(buff2, "%4.1f", 0.0);
			}

			int Length = StrLen(buff2);
			if (c + Length > 255)
				break;

			StrCat(buff + c, buff2);
			c += Length;

			InputTick--;
			pStickState--;

			if (InputTick < 0)
			{
				InputTick = MAX_INPUT_FRAMES - 1;
				pStickState = &static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetInputStream(stream)->m_StickStateArray[InputTick];
			}
		}

		if (bTriggered)
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, buff, vOffset, TColor(255, 255, 255, 0), DBGALIGN_LEFT);
		else
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, buff, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);


		InputTick = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetInputFrame();
		InputTick -= StartIndex;
		if (InputTick < 0)
			InputTick += MAX_INPUT_FRAMES;

		pStickState = &static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetInputStream(stream)->m_StickStateArray[InputTick];

		vOffset.y += vTextExtent.y;
		c = 9;
		bTriggered = false;



		sprintf(buff, "%10s", "Angle");

		for (int j = 0; j < MAX_INPUT_FRAMES && j < 15; j++)
		{
			const float& StickAngle = pStickState->m_StickAngle;
			const float& StickSpeed = pStickState->m_StickSpeed;

			if (StickSpeed >= 0.01f)
			{
				bTriggered = true;
				sprintf(buff2, "%4.0f", StickAngle);
			}
			else
			{
				sprintf(buff2, "%4.0f", 0.0);
			}

			int Length = StrLen(buff2);
			if (c + Length > 255)
				break;

			StrCat(buff + c, buff2);
			c += Length;

			InputTick--;
			pStickState--;

			if (InputTick < 0)
			{
				InputTick = MAX_INPUT_FRAMES - 1;
				pStickState = &static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetInputStream(stream)->m_StickStateArray[InputTick];
			}
		}

		if (bTriggered)
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, buff, vOffset, TColor(255, 255, 255, 0), DBGALIGN_LEFT);
		else
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, buff, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);

	}












	{
		int NumberOfStickTaps = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->StickTaps(IEngine()->pDynamicParams->inputstream, 0.0f, 45.0f, 1, 60, 10, 59, false, false, 0);

		sprintf(buff, "stick taps: %d", NumberOfStickTaps);

		vOffset.y += vTextExtent.y;
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, buff, vOffset, TColor(255, 255, 255, 0), DBGALIGN_LEFT);
	}









	{
		int NumberOfPunchTaps = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->CommandTaps(IEngine()->pDynamicParams->inputstream, 4, 1, 1, 59, false, 0);

		sprintf(buff, "punch taps: %d", NumberOfPunchTaps);

		vOffset.y += vTextExtent.y;
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, buff, vOffset, TColor(255, 255, 255, 0), DBGALIGN_LEFT);
	}

	vOffset.y += vTextExtent.y;


	for (int LoopIndex = 0; LoopIndex < 1; LoopIndex++)
	{
		const int StartIndex = LoopIndex * 15;

		vOffset.y += vTextExtent.y;

		int c = 9;

		MemSet(buff, 0, sizeof(buff));
		sprintf(buff, "%10s", " ");

		for (int j = 0; j < 15; j++)
		{
			sprintf(buff2, "%4d", j + StartIndex);
			strcat(buff, buff2);
		}

		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, buff, vOffset, TColor(255, 255, 255, 0), DBGALIGN_LEFT);

		int InputTick = 0;
		bool bTriggered;
		InputTick = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetInputFrame();
		InputTick -= StartIndex;
		if (InputTick < 0)
			InputTick += MAX_INPUT_FRAMES;

		vOffset.y += vTextExtent.y;

		c = 9;

		bTriggered = false;



		sprintf(buff, "%10s", "Camera X");

		for (int j = 0; j < MAX_INPUT_FRAMES && j < 15; j++)
		{
			const TCommandState& CameraStickX = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetCommandState(stream, 19, true, InputTick);

			if (MAbs(CameraStickX.m_Info.m_value) >= 0.01f)
			{
				bTriggered = true;
				sprintf(buff2, "%5.2f", CameraStickX.m_Info.m_value);
			}
			else
			{
				sprintf(buff2, "%5.2f", 0.0);
			}

			int Length = StrLen(buff2);
			if (c + Length > 255)
				break;

			StrCat(buff + c, buff2);
			c += Length;

			InputTick--;

			if (InputTick < 0)
				InputTick = MAX_INPUT_FRAMES - 1;
		}

		if (bTriggered)
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, buff, vOffset, TColor(255, 255, 255, 0), DBGALIGN_LEFT);
		else
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, buff, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);


		InputTick = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetInputFrame();
		InputTick -= StartIndex;
		if (InputTick < 0)
			InputTick += MAX_INPUT_FRAMES;

		vOffset.y += vTextExtent.y;
		c = 9;
		bTriggered = false;



		sprintf(buff, "%10s", "Camera Y");

		for (int j = 0; j < MAX_INPUT_FRAMES && j < 15; j++)
		{
			const TCommandState& CameraStickY = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetCommandState(stream, 20, true, InputTick);

			if (MAbs(CameraStickY.m_Info.m_value) >= 0.01f)
			{
				bTriggered = true;
				sprintf(buff2, "%5.2f", CameraStickY.m_Info.m_value);
			}
			else
			{
				sprintf(buff2, "%5.2f", 0.0);
			}

			int Length = StrLen(buff2);
			if (c + Length > 255)
				break;

			StrCat(buff + c, buff2);
			c += Length;

			InputTick--;

			if (InputTick < 0)
				InputTick = MAX_INPUT_FRAMES - 1;
		}

		if (bTriggered)
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, buff, vOffset, TColor(255, 255, 255, 0), DBGALIGN_LEFT);
		else
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, buff, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
	}

}
// Draws nothing; there is no debug text for music.
void TConsoleDebugDisplayMusic::DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent) // FUNCTION: SHH 0x10173580
{
}
// Lists the running cinematics with time, length and update modes, and the current cutscene if any.
void TConsoleDebugDisplayCinematics::DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent) // FUNCTION: SHH 0x10173590
{
	TVector2 vOffset(0.0f, 0.0f);

	TArraySorted<TCinematicInfo, IObject*> dCineInfo;
	static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->GetCinematicsInfo(dCineInfo);

	if (static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->IsPaused())
	{
		IStandard->base.pIF->lpConsole->DrawDebugString(
			m_hDbgWnd,
			"Paused",
			vOffset,
			TColor(255, 255, 0, 0),
			DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	}





















	if (ICutscene* pCutscene = ICutscene::GetCurrent())
	{
		TString strDesc(
			"Cutscene(%d '%s') \"%s %s\"",
			pCutscene->GetID(),
			pCutscene->m_instanceName.ToCharPtr(),
			ICutscene::GetSkipModeName(pCutscene->GetSkipMode()),
			ICutscene::IsCurrentSkipping() ? "*Skipping*" : "");
		IStandard->base.pIF->lpConsole->DrawDebugString(
			m_hDbgWnd,
			*strDesc,
			vOffset,
			TColor(255, 0, 255, 0),
			DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	}

	TString strHeader("   PR   Time Ticks    Length   Sequence                   Object");
	IStandard->base.pIF->lpConsole->DrawDebugString(
		m_hDbgWnd,
		*strHeader,
		vOffset,
		TColor(255, 255, 255, 255),
		DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;
	strHeader.Set("__________________________________________________________");
	IStandard->base.pIF->lpConsole->DrawDebugString(
		m_hDbgWnd,
		*strHeader,
		vOffset,
		TColor(255, 255, 255, 255),
		DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;

	for (int ii = 0; ii < dCineInfo.Length(); ++ii)
	{
		IObject* pObject = 0;
		TCinematicInfo aInfo;
		aInfo = dCineInfo.Get(ii, pObject);

		TColor aColor(255, 255, 255, 255);
		if (IDirector* pDirector = rtti_cast<IDirector>(pObject))
		{
			aColor = TColor(255, 255, 255, 0);
		}

		char cPosUpdateMode;
		switch (pObject->m_pCinematics->GetCurrentCinematic()->GetTranslationUpdateMode())
		{
		case CINE_UPDATEMODE_FREE:		cPosUpdateMode = 'F'; break;
		case CINE_UPDATEMODE_RELATIVE:	cPosUpdateMode = 'R'; break;
		case CINE_UPDATEMODE_LOCKED:	cPosUpdateMode = 'L'; break;
		default:						cPosUpdateMode = 'E'; break;
		}

		char cRotUpdateMode;
		switch (pObject->m_pCinematics->GetCurrentCinematic()->GetOrientationUpdateMode())
		{
		case CINE_UPDATEMODE_FREE:		cRotUpdateMode = 'F'; break;
		case CINE_UPDATEMODE_RELATIVE:	cRotUpdateMode = 'R'; break;
		case CINE_UPDATEMODE_LOCKED:	cRotUpdateMode = 'L'; break;
		default:						cRotUpdateMode = 'E'; break;
		}

		float seconds = pObject->m_pCinematics->GetTime();
		int ticks = TTickTime::TimeToTicks(seconds);

		TString strDesc(
			"%c%c %c%c %6.2f (%d) / %6.2f : %-24s : '%s'",
			aInfo.bRunningBeforeCurrentCutscene ? 'B' : ' ',
			pObject->Cine_GetState() == CINESTATE_DIRECTOR_PLAYING ? 'D' : ' ',
			cPosUpdateMode,
			cRotUpdateMode,
			seconds,
			ticks,
			pObject->m_pCinematics->GetCurrentCinematic()->GetLastEventTime(),
			pObject->m_pCinematics->GetCurrentCinematic()->GetName(),
			pObject->m_instanceName.ToCharPtr());
		IStandard->base.pIF->lpConsole->DrawDebugString(
			m_hDbgWnd,
			*strDesc,
			vOffset,
			aColor,
			DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	}
}



























































































TConsoleDebugDisplayStreaming* TConsoleDebugDisplayStreaming::s_pGlobalInst = 0;
TArray<TTriggerInfo> TConsoleDebugDisplayTrigger::m_dTriggers;
// GLOBAL: SHH 0x118e344c
int TConsoleDebugDisplayTrigger::m_FilterToDisplay = -1;
// Nothing to set up; the event list and the filter are static.
TConsoleDebugDisplayTrigger::TConsoleDebugDisplayTrigger() // FUNCTION: SHH 0x10173b40
{
}
// Lists the trigger events, newest first. Up and down choose one trigger filter (0 to 8) or all.
void TConsoleDebugDisplayTrigger::DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent) // FUNCTION: SHH 0x10173ba0
{
	TVector2 vOffset(0.0f, 0.0f);
	TRGBA useColor(0.8f, 1.0f, 1.0f, 1.0f);
	TString TempString;
	TempString.Set("F = Failed    U = Untrigger    C = Cinematic Trigger");
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *TempString, vOffset, TColor(useColor), DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;
	vOffset.y += vTextExtent.y;
	TString FilterString;
	if (m_FilterToDisplay == -1)
		FilterString.Set("Trigger List: ALL");
	else
		FilterString.Set("Trigger List: %d", m_FilterToDisplay);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *FilterString, vOffset, TColor(useColor), DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;
	for (int ii = m_dTriggers.Length() - 1; ii >= 0; --ii)
	{
		TTriggerInfo& aInfo = m_dTriggers[ii];
		aInfo.m_TriggerFilter = MClamp(aInfo.m_TriggerFilter, 0, 8);
		if (m_FilterToDisplay != -1 && m_FilterToDisplay != aInfo.m_TriggerFilter)
			continue;
		TString strInfo;
		GetTriggerInfoString(aInfo, strInfo);
		TString strFullInfo("%6.2f %s", aInfo.fTimeSinceEvent, *strInfo);
		useColor.Set(0.8f, 1.0f, 1.0f, 1.0f);
		if (aInfo.bCinematicsTrigger)
			useColor.Set(0.8f, 0.0f, 1.0f, 0.0f);
		if (aInfo.bUntrigger)
			useColor.Set(0.8f, 1.0f, 1.0f, 0.0f);
		if (!aInfo.bResult)
			useColor.Set(0.8f, 1.0f, 0.0f, 0.0f);
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *strFullInfo, vOffset, TColor(useColor), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	}
	if (IEngine()->Input()->DebugKeyState(DIK_UP) == 1 || IEngine()->Input()->DebugKeyState(DIK_NUMPAD8) == 1)
	{
		m_FilterToDisplay--;
		if (m_FilterToDisplay < -1)
			m_FilterToDisplay = 8;
	}
	if (IEngine()->Input()->DebugKeyState(DIK_DOWN) == 1 || IEngine()->Input()->DebugKeyState(DIK_NUMPAD2) == 1)
	{
		m_FilterToDisplay++;
		if (m_FilterToDisplay > 8)
			m_FilterToDisplay = -1;
	}
}















// Adds an event to the list and returns its new ID, or updates the listed event with the same ID. Only the last
// 24 events are kept. An event that the window's current filter hides is not recorded. Also writes the event to
// the log if trigger logging is on.
unsigned int TConsoleDebugDisplayTrigger::AddNewTriggerEvent(const TTriggerInfo& aInfo) // FUNCTION: SHH 0x10174200
{
	if (m_FilterToDisplay != -1 && m_FilterToDisplay != aInfo.m_TriggerFilter)
		return aInfo.nEventID;

	int nIndex = GetIndexFromEventID(aInfo.nEventID);


	if (nIndex < 0)
	{
		m_dTriggers.Add(aInfo);
		m_nLastEventID++;

		m_dTriggers[m_dTriggers.Length() - 1].nEventID = m_nLastEventID;


		if (m_dTriggers.Length() > 24)

			m_dTriggers.Remove(0);




		if (IStandard->base.pIF->pDynamicParams->bLogTriggers)
		{
			TString strInfo;
			GetTriggerInfoString(aInfo, strInfo);
			TString strLog("%.2f @T ID=%d %s", TGO::TimeGetTotalElapsed(), aInfo.nEventID, *strInfo);
			Log(strLog);
		}
		return m_nLastEventID;
	}
	else
	{
		m_dTriggers.At(nIndex) = aInfo;
		if (IStandard->base.pIF->pDynamicParams->bLogTriggers)
		{
			TString strInfo;
			GetTriggerInfoString(aInfo, strInfo);
			TString strLog("%.2f @T ID=%d UPDATE %s", TGO::TimeGetTotalElapsed(), aInfo.nEventID, *strInfo);
			Log(strLog);
		}
		return aInfo.nEventID;
	}


}
// Returns the list index of the event with this ID, or -1 if it is not listed or the ID is 0.
int TConsoleDebugDisplayTrigger::GetIndexFromEventID(unsigned int nEventID) // FUNCTION: SHH 0x10174490
{
	if (nEventID)
	{
		for (int i = 0; i < m_dTriggers.Length(); ++i)
		{
			if (nEventID == m_dTriggers[i].nEventID)

				return i;
		}
	}
	return -1;
}

// Returns the event with this ID, or NULL if it is not listed. The pointer is only valid until the list
// changes.
TTriggerInfo* TConsoleDebugDisplayTrigger::GetTriggerEvent(unsigned int nEventID) // FUNCTION: SHH 0x101744f0
{
	int i = GetIndexFromEventID(nEventID);
	if (i >= 0)
		return &m_dTriggers[i];
	return 0;
}

// Formats an event as ID, flags (F failed, U untrigger, C cinematic), source, target and sequence.
void TConsoleDebugDisplayTrigger::GetTriggerInfoString(const TTriggerInfo& aInfo, TString& strInfo) // FUNCTION: SHH 0x10174530
{
	char pszDepthSpaces[65];
	MemSet(pszDepthSpaces, 0, sizeof(pszDepthSpaces));
	for (int i = 0; i < aInfo.nTriggerStackDepth; i++)
		pszDepthSpaces[i] = '-';









	strInfo.Set("%d %c%c%c %s%-35s -> %-35s", aInfo.nEventID, aInfo.bResult ? ' ' : 'F', aInfo.bUntrigger ? 'U' : ' ', aInfo.bCinematicsTrigger ? 'C' : ' ', pszDepthSpaces, *aInfo.strSource, *aInfo.strDest);

	if (aInfo.bCinematicsTrigger)
		strInfo.Append(TString(" : %s", *aInfo.strSequence));
}
// Ages the events and removes one that is older than 30 seconds, but never one of the ten oldest.
void TConsoleDebugDisplayTrigger::Tick(float fElapsed) // FUNCTION: SHH 0x10174660
{
	for (int i = m_dTriggers.Length() - 1; i >= 0; --i)
		m_dTriggers[i].fTimeSinceEvent -= fElapsed;


	for (int i = m_dTriggers.Length() - 1; i >= 10; --i)
	{
		if (m_dTriggers[i].fTimeSinceEvent < -30.0f)
		{
			m_dTriggers.Remove(i);
			break;
		}
	}
}


// Draws nothing; the CameraControls window shows the camera data instead.
void TConsoleDebugDisplayCamera::DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent) // FUNCTION: SHH 0x10174720
{


}


// Shows the debug lines of the camera manager in their own colors.
void TConsoleDebugDisplayCameraControl::DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent) // FUNCTION: SHH 0x10174730
{
	TVector2 vPos(0.0f, 0.0f);
	TArray<TColorString> dStrings;
	TGO::GetCameraManager()->GetDebugStrings(dStrings);
	for (int i = 0; i < dStrings.Length(); i++)
	{
		TColor color(dStrings[i].m_color);
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, dStrings[i].m_string.GetBufPtr(), vPos, color, DBGALIGN_LEFT);
		vPos.y += vTextExtent.y;
	}
}








// Shows the debug lines of the character managers that are active.
void TConsoleDebugDisplayCharacterManager::DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent) // FUNCTION: SHH 0x10174860
{
	TVector2 vPos(0.0f, 0.0f);
	TArray<TColorString> dStrings;
	TArray<IObject*> dManagers;
	TGO::List_GetNearObject(dManagers, TProximity(), ICharacterManager::GetClassScriptDef(), true, (unsigned int)-1, false);
	for (int i = 0; i < dManagers.Length(); i++)
	{
		ICharacterManager* pManager = rtti_cast<ICharacterManager>(dManagers[i]);
		if (pManager->Active())
			pManager->GetDebugStrings(dStrings);
	}

	for (int i = 0; i < dStrings.Length(); i++)
	{
		TColor color(dStrings[i].m_color);
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, dStrings[i].m_string.GetBufPtr(), vPos, color, DBGALIGN_LEFT);
		vPos.y += vTextExtent.y;
	}
}







// Draws nothing; there is no debug text for chunks.
void TConsoleDebugDisplayChunks::DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent) // FUNCTION: SHH 0x10174a80
{

}

// Shows the dialogue engine's current camera, animation and event directions, the lines that are playing,
// queued and stopped, and up to 20 recent feedback messages.
void TConsoleDebugDisplayDialogue::DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent) // FUNCTION: SHH 0x10174a90
{
	TVector2 vOffset(0.0f, 0.0f);
	enum { CAMERA_ABSOLUTE = 1, THREAD_ID_MASK = 0x00ffffff };

	TDialogueEngine* de = TGO::Interface_DialogueEngine();
	TCameraDirection* CD = de->bInitialized ? de->CurrentCameraDirection : NULL;
	TCameraDirection* defCD = NULL;
	if (de->bInitialized && de->DefaultCameraDirectionIndex >= 0)
		defCD = &de->DialogueDirections.m_cameraDirections[de->DefaultCameraDirectionIndex];
	if (!CD) {
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "CAM:   None", vOffset, TColor(255, 0, 0, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	} else {
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *TString("CAM:   %s %s", *de->CurrentCameraFocusTag, CD == defCD ? "Default" : (CD->Flags & CAMERA_ABSOLUTE ? "Absolute" : "Relative")), vOffset, TColor(255, 255, 255, 0), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	}
	TAnimationDirection* AD = de->bInitialized ? de->CurrentAnimationDirection : NULL;
	if (!AD) {
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "ANIM:  None", vOffset, TColor(255, 0, 0, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	} else {
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *TString("ANIM:  %s B:%s E:%s A:%s M:%d %d %d %d", *de->CurrentAnimationDirectionTag, AD->m_animName.Length() ? *AD->m_animName : "None", AD->m_expression > 0 ? *de->Expressions[AD->m_expression - 1].Name : "None", AD->m_action > 0 ? *de->Actions[AD->m_action - 1].Name : "None", AD->m_morphs[0].m_frame, AD->m_morphs[1].m_frame, AD->m_morphs[2].m_frame, AD->m_morphs[3].m_frame), vOffset, TColor(255, 255, 255, 0), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	}
	if (!de->CurrentEvent.Length()) {
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "EVENT: None", vOffset, TColor(255, 0, 0, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	} else {
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *TString("EVENT: %s", *de->CurrentEvent), vOffset, TColor(255, 255, 255, 0), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	}
	vOffset.y += vTextExtent.y;
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *TString("Playing [%d] (average audio latency: %.2f)", de->Playing.Length(), de->m_audioLatency), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;
	for (int i = 0; i < de->Playing.Length(); i++) {
		TDialoguePlaying& p = de->Playing[i];
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *TString("<%d> idx:%d thd:%d snd:%s lat:%.2f phn:%d id:%s chr:%s", i, p.Index, p.Thread & THREAD_ID_MASK, *de->Lines[p.Index].SoundName, p.AudioLatency, p.Phonemes ? p.Phonemes->GetFlags() : (unsigned int)-1, *de->Lines[p.Index].Name, p.Actor ? p.Actor->m_instanceName.ToCharPtr() : "NULL"), vOffset, TColor(255, 255, 255, 0), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	}
	vOffset.y += vTextExtent.y;
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "Queued:", vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;
	for (int i = 0; i < de->Queued.Length(); i++) {
		TDialogueQueued& q = de->Queued[i];
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *TString("<%d> idx:%d thd:%d snd:%s id:%s chr:%s", i, q.Index, q.Thread & THREAD_ID_MASK, *de->Lines[q.Index].SoundName, *de->Lines[q.Index].Name, q.Actor ? q.Actor->m_instanceName.ToCharPtr() : "NULL"), vOffset, TColor(255, 255, 255, 0), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	}
	vOffset.y += vTextExtent.y;
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "Stopped:", vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;
	for (int i = 0; i < de->Stopped.Length(); i++) {
		TDialogueStopped& s = de->Stopped[i];
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *TString("<%d> idx:%d thd:%d snd:%s id:%d tic:%.2f", i, s.m_index, s.m_thread & THREAD_ID_MASK, *de->Lines[s.m_index].SoundName, *de->Lines[s.m_index].Name, s.m_destroyTime - TGO::GetTotalElapsedGameTime()), vOffset, TColor(255, 255, 255, 0), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	}
	vOffset.y += vTextExtent.y;
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "------ Debug Feedback ------", vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;
	TArray<TColorString> dStrings;
	g_feedbackEngine.GetColorStrings(dStrings, 20, 10.0f);
	for (int i = 0; i < dStrings.Length(); i++) {
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *dStrings[i].m_string, vOffset, dStrings[i].m_color, DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	}

}

// Draws nothing; the head tracking window stays empty.
void TConsoleDebugDisplayHeadTracking::DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent) // FUNCTION: SHH 0x10175990
{



























}
// Draws nothing; the LayeredAnimations window shows the playing animations instead.
void TConsoleDebugDisplayAnimation::DrawDebugInfo(const TRectangle& __formal, const TVector2& vTextExtent) // FUNCTION: SHH 0x101759a0
{


















}
// Shows the selected player character's class and an expression name, which is always "Normal".
void TConsoleDebugDisplayFacialAnimation::DrawDebugInfo(const TRectangle& __formal, const TVector2& vTextExtent) // FUNCTION: SHH 0x101759b0
{
	TVector2 vPos(0.0f, 0.0f);
	ICharacter* pCharacter = gGame ? gGame->GetSelectedPlayer() : NULL;
	if (pCharacter)
	{
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, pCharacter->GetScriptName(), vPos, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vPos.y += vTextExtent.y;

		TArray<TString> dStrings;
		if (pCharacter->GetFA().GetDebugStrings(dStrings))
		{
			for (int i = 0, nStrings = dStrings.Length(); i < nStrings; i++)
			{
				IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, dStrings[i].GetBufPtr(), vPos, TColor(255, 0, 255, 255), DBGALIGN_LEFT);
				vPos.y += vTextExtent.y;
			}
		}
	}
}


// Lists dynamically spawned objects, newest first, with age, ID and type, and drops them after 60 seconds. The
// age starts at 0 when the window first sees the object, and only grows while the window is drawn. Shows at
// most 31 objects. Empties the object manager's list of new spawns.
void TConsoleDebugDisplaySpawner::DrawDebugInfo(const TRectangle& __formal, const TVector2& vTextExtent) // FUNCTION: SHH 0x10175b70
{
	float elapsed = TGO::GetElapsedTimeThisFrame();
	for (int i = m_dObject.Length() - 1; i >= 0; --i)
	{
		m_dObject[i].elapsed += elapsed;
		if (m_dObject[i].elapsed >= 60.0)
			m_dObject.Remove(i);
	}
	for (int i = 0; i < gGame->m_pManagerObject->m_dDynamicSpawn.Length(); ++i)
	{
		TObject obj;
		obj.id = gGame->m_pManagerObject->m_dDynamicSpawn[i];
		obj.elapsed = 0.0f;
		m_dObject.Add(obj);
	}
	gGame->m_pManagerObject->m_dDynamicSpawn.Clear();
	TVector2 vOffset(0.0f, 0.0f);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("Dynamically spawned %d objects", m_dObject.Length()).GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;
	int count = 0;
	for (int i = m_dObject.Length() - 1; i >= 0; --i)
	{
		if (count > 30)
		{
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("<%d more>", i).GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
			vOffset.y += vTextExtent.y;
			break;
		}
		IObject* pObject = TGO::GetObject(m_dObject[i].id, false);
		if (pObject)
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("<%2d> %08X %s", (int)m_dObject[i].elapsed, pObject->id, pObject->GetScriptName()).GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		else
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("<%2d> %08X <Deleted object>", (int)m_dObject[i].elapsed, m_dObject[i].id).GetBufPtr(), vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
		++count;
	}
}





















































































































// Lists the recent cinematic events, newest first, with the seconds since each one. The color shows the kind:
// blue for a cutscene, green for a start, yellow for a stop, cyan for an adjustment and white for the rest.
void TConsoleDebugDisplayCinematicEvents::DrawDebugInfo(const TRectangle& __formal, const TVector2& vTextExtent) // FUNCTION: SHH 0x10176090
{
	TVector2 vOffset(0.0f, 0.0f);
	TRGBA useColor;
	const TArray<TCineEventInfo>* pdEvent;
	static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->GetEventList(pdEvent);

	for (int i = pdEvent->Length() - 1; i >= 0; --i)
	{
		const TCineEventInfo& info = (*pdEvent)[i];
		TString strInfo("-%6.2f : %s", info.fTimeSince, *info.strDesc);
		useColor.Set(0.8f, 1.0f, 1.0f, 1.0f);

		switch (info.nType)
		{
		case TCineEventInfo::CE_Cutscene:
			useColor.Set(0.8f, 0.0f, 0.0f, 1.0f);
			break;
		case TCineEventInfo::CE_Start:
			useColor.Set(0.8f, 0.0f, 1.0f, 0.0f);
			break;
		case TCineEventInfo::CE_Stop:
			useColor.Set(0.8f, 1.0f, 1.0f, 0.0f);
			break;
		case TCineEventInfo::CE_Adjust:
			useColor.Set(0.8f, 0.0f, 1.0f, 1.0f);
			break;
		}





		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *strInfo, vOffset, TColor(useColor), DBGALIGN_LEFT);

		vOffset.y += vTextExtent.y;
	}
}


TArray<TConsoleDebugDisplayDamage::TDamageInfo> TConsoleDebugDisplayDamage::m_dInfo; // GLOBAL: SHH 0x11a73250

// Lists the recent hits, newest first, with age, damage, attacker, target, impact point and velocity.
void TConsoleDebugDisplayDamage::DrawDebugInfo(const TRectangle& __formal, const TVector2& vTextExtent) // FUNCTION: SHH 0x10176310
{
	TVector2 vOffset(0.0f, 0.0f);
	TRGBA useColor(0.8f, 1.0f, 1.0f, 1.0f);
	TRGBA useColor2(0.8f, 0.7f, 0.7f, 0.7f);


	for (int i = m_dInfo.Length() - 1; i >= 0; --i)
	{
		TString strFullDesc("-%6.2f %s", m_dInfo[i].fTimeSinceEvent, m_dInfo[i].pszDesc1);



		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *strFullDesc, vOffset, TColor(useColor), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;





		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, m_dInfo[i].pszDesc2, vOffset, TColor(useColor2), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	}
}

// Ages the damage entries and removes those that are 10 seconds old.
void TConsoleDebugDisplayDamage::Tick(float fElapsed) // FUNCTION: SHH 0x10176510
{
	for (int i = m_dInfo.Length() - 1; i >= 0; --i)
	{
		m_dInfo[i].fTimeSinceEvent += fElapsed;
		if (m_dInfo[i].fTimeSinceEvent >= 10.0f)
		{
			m_dInfo[i].Free();
			m_dInfo.Remove(i);
		}
	}
}
// Adds a hit to the damage list, which keeps only the last ten.
void TConsoleDebugDisplayDamage::AddDamageInfo(const TGDamage& aDamage) // FUNCTION: SHH 0x101765e0
{



	TDamageInfo aInfo;
	aInfo.fTimeSinceEvent = 0.0f;

	TString strAttackerName;
	if (aDamage.pObjectAttacker)
		strAttackerName.Set("%s('%s')", aDamage.pObjectAttacker->GetScriptName(), aDamage.pObjectAttacker->m_instanceName.ToCharPtr());
	else
		strAttackerName.Set("[NULL]");

	TString strObjectName;
	if (aDamage.pObject)
		strObjectName.Set("%s('%s')", aDamage.pObject->GetScriptName(), aDamage.pObject->m_instanceName.ToCharPtr());
	else
		strObjectName.Set("[NULL]");

	char buf[256];
	char num[64];


	FToA(aDamage.damage, buf, 2);
	strcat(buf, "  ");
	strcat(buf, *strAttackerName);
	strcat(buf, " -> ");
	strcat(buf, *strObjectName);
	TString strDesc1(buf);

	strcat(buf, FToA(aDamage.vImpactPoint.x, num, 6));
	strcat(buf, ", ");
	strcat(buf, FToA(aDamage.vImpactPoint.y, num, 6));
	strcat(buf, ", ");
	strcat(buf, FToA(aDamage.vImpactPoint.z, num, 6));
	strcat(buf, ")  V(");
	strcat(buf, FToA(aDamage.vImpactVelocity.x, num, 6));
	strcat(buf, ", ");
	strcat(buf, FToA(aDamage.vImpactVelocity.y, num, 6));
	strcat(buf, ", ");
	strcat(buf, FToA(aDamage.vImpactVelocity.z, num, 6));
	strcat(buf, ")");
	TString strDesc2(buf);





	aInfo.pszDesc1 = new char[strDesc1.Length() + 1];
	StrCpy(aInfo.pszDesc1, *strDesc1);
	aInfo.pszDesc2 = new char[strDesc2.Length() + 1];
	StrCpy(aInfo.pszDesc2, *strDesc2);
	m_dInfo.Add(aInfo);





	if (m_dInfo.Length() > 10)
	{
		m_dInfo[0].Free();
		m_dInfo.Remove(0);
	}






}

// Deletes the texts that are in the level heap and empties the list, because that heap goes away.
void TConsoleDebugDisplayDamage::OnMapUnload() // FUNCTION: SHH 0x10177040
{
	for (unsigned int i = 0; i < m_dInfo.Length(); ++i)
	{
		TDamageInfo& info = m_dInfo.At(i);
		if (info.pszDesc1 && !Mem_DataIsInGlobalHeap(info.pszDesc1))
		{
			delete info.pszDesc1;
			info.pszDesc1 = 0;
		}
		if (info.pszDesc2 && !Mem_DataIsInGlobalHeap(info.pszDesc2))
		{
			delete info.pszDesc2;
			info.pszDesc2 = 0;
		}
	}

	m_dInfo.Clear();
}




// Meant to show the script time of all characters that are awake, enabled and not ghosted, with the player's
// share in a separate column. Nothing starts the timers, so the only rows are those for sequences, animations
// and interpolation, and they stay at 0.
void TConsoleDebugDisplayScriptTime::DrawDebugInfo(const TRectangle& __formal, const TVector2& vTextExtent) // FUNCTION: SHH 0x10177110
{
	IObject* pPlayer = TGO::GetPlayer();
	TArray<ICharacter*> dCharacter;
	TGO::List_GetNearObject((TArray<IObject*>&)dCharacter, TProximity(), ICharacter::GetClassScriptDef(), true, 0xffffffff, false);
	TArray<TProfiler*> dAll;
	TArray<TProfiler*> dPlayer;
	TArray<TProfiler*> dList;
	int count = 0;
	float accumTime = 0.0f;
	int totalCount = 0;
	int execCount = 0;
	for (int i = 0; i < dCharacter.Length(); i++)
	{
		if (dCharacter[i]->Disabled() || dCharacter[i]->Ghosted() || dCharacter[i]->m_sleepData.Asleep())
			continue;
		ICharacter* pChar = dCharacter[i];
		count++;
		dList.Clear();
		dList.Add(&pChar->pState->profileSequence);
		dList.Add(&pChar->pState->profileAnim);
		dList.Add(&pChar->pState->profileInterp);
		dList.Add(pChar->pState->dProfileScript);
		dList.Add(pChar->m_profile->m_scriptProfiler.GetProfilers());
		for (int j = 0; j < dList.Length(); j++)
			dList[j]->pAppData = pChar;
		if (pChar == pPlayer)
			dPlayer.Add(dList);
		for (int j = 0; j < dList.Length(); j++)
		{
			accumTime += dList[j]->GetRecentMicroseconds();
			execCount += dList[j]->execCounter;
			totalCount++;
		}
		dAll.Add(dList);
	}
	L_WriteProfilers(dAll, dPlayer, m_hDbgWnd, count, vTextExtent, accumTime, (float)execCount != 0.0 ? (float)((float)execCount / (float)totalCount) : 0.0f);
}













// Starts without a profiler; the derived windows select one.
TConsoleDebugDisplayFuncTime::TConsoleDebugDisplayFuncTime() : m_pProfiler(0), m_frozenList(false), m_frameFuncsOnly(false) // FUNCTION: SHH 0x10177e50
{
}
// Takes a sorted list of the functions and starts the profiler. TFunctionProfiler::Start() is empty, though.
void TConsoleDebugDisplayFuncTime::Show() // FUNCTION: SHH 0x10177f00
{
	if (m_pProfiler && !m_pProfiler->IsActive())
	{
		m_frozenList = true;
		m_sortedList.Clear();
		m_pProfiler->GetSortedList(m_sortedList, true);
		m_pProfiler->Start(TFunctionProfiler::RunUntilShutdown);
	}
}
// Stops the profiler without logging, if it is running without a frame limit.
void TConsoleDebugDisplayFuncTime::Hide() // FUNCTION: SHH 0x10177f70
{
	if (m_pProfiler && m_pProfiler->IsActive() && m_pProfiler->GetMaxTimedFrames() == TFunctionProfiler::RunUntilShutdown)
		m_pProfiler->Stop(false);
}

// Lists up to 30 functions with calls and times in this frame, longer than 1 ms in red. The list only updates
// while the up key is held. Draws nothing in practice, because the profiler never becomes active.
void TConsoleDebugDisplayFuncTime::DrawDebugInfo(const TRectangle& rect, const TVector2& vTextExtent) // FUNCTION: SHH 0x10177fd0
{
	if (!m_pProfiler || !m_pProfiler->IsActive())
		return;

	TColor colorOn(g_colorWhite);
	TColor colorOff(255, 128, 128, 128);
	TColor color(colorOn);
	TVector2 offset(0.0f, 0.0f);

	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *TString("%-38s  Avg    Total  Calls  High", "Functions (microseconds)"), offset, color, DBGALIGN_LEFT);
	offset.y += vTextExtent.y;

	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *TString("%-38s  -----  -----  -----  -----", "-----------------------"), offset, color, DBGALIGN_LEFT);
	offset.y += vTextExtent.y;

	m_frozenList = true;
	if (IEngine()->Input()->DebugKeyState(DIK_UP))
	{
		m_frozenList = false;
	}

	if (IEngine()->Input()->DebugKeyState(DIK_RIGHT) == 1)
	{
		m_frameFuncsOnly = !m_frameFuncsOnly;
	}

	if (!m_frozenList)
	{
		m_sortedList.Clear();
		m_pProfiler->GetSortedList(m_sortedList, true);
	}
	TString str;
	TString name;
	int count = 0;
	for (int i = 0; i < m_sortedList.Length(); ++i)
	{
		const TFunctionProfiler::TEntry& ent = *m_sortedList[i];
		int frameCount = ent.m_frameCount;
		if (!m_frozenList && frameCount == 0)
			continue;


		if (m_pProfiler->GetCurrentFrame() != ent.m_frame)
		{
			if (m_frameFuncsOnly)
				continue;

			color = colorOff;
		}
		else
		{
			color = colorOn;
		}


		if (count > 29)
			continue;

		if (ent.m_frameMs > 1.0)
			color = TColor(g_colorRed);

		name = ent.m_name;
		if (name.Length() > 35)
			name.SetLength(35);

		int avg = 0;
		if (ent.m_frameCount > 0)
			avg = (int)(ent.m_frameMs / ent.m_frameCount * 1000.0);
		int total = (int)(ent.m_frameMs * 1000.0);
		int high = (int)(ent.m_high * 1000.0);
		str.Set("%-40s%5d  %5d  %4d  %5d", *name, avg, total, frameCount, high);

		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *str, offset, color, DBGALIGN_LEFT);
		offset.y += vTextExtent.y;

		++count;
	}

	float totalMs = m_pProfiler->GetTotalFrameTime();
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *TString("%-45s  %0.3f ms", "Total Execution Time:", totalMs), offset, TRGBA(1.0f, 1.0f, 1.0f, 0.0f), DBGALIGN_LEFT);
	offset.y += vTextExtent.y;

	TString modes;
	if (m_frozenList)
		modes += " Frozen,";
	if (m_frameFuncsOnly)
		modes += " FrameOnly,";
	if (!modes.IsEmpty())
	{
		modes.SetLength(modes.Length() - 1);
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *TString("Modes: %s", *modes), offset, TRGBA(1.0f, 1.0f, 1.0f, 1.0f), DBGALIGN_LEFT);
		offset.y += vTextExtent.y;
	}


	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "UP = Freeze List, RIGHT = Show only this frame", offset, TColor(TRGBA(1.0f, 0.75f, 0.75f, 0.75f)), DBGALIGN_LEFT);
	offset.y += vTextExtent.y;
}
// Selects the profiler for script functions, if the engine has function profilers.
TConsoleDebugDisplayScriptFuncTime::TConsoleDebugDisplayScriptFuncTime() // FUNCTION: SHH 0x101788e0
{
	if (IStandard->base.pIF->pFunctionProfilers)
		m_pProfiler = IStandard->base.pIF->pFunctionProfilers->GetScriptFuncProfiler();
}
// Selects the generic function profiler, if the engine has function profilers.
TConsoleDebugDisplayGenericFuncTime::TConsoleDebugDisplayGenericFuncTime() // FUNCTION: SHH 0x10178930
{
	if (IStandard->base.pIF->pFunctionProfilers)
		m_pProfiler = IStandard->base.pIF->pFunctionProfilers->GetGenericProfiler();
}


// Callback for ForEachScriptDef: adds the class to the TArray<TScriptDef*> passed as pData and continues.
static bool L_Gather(TScriptDef* pDef, int depth, void* pData) // FUNCTION: SHH 0x10178db0 static L_Gather
{
	((TArray<TScriptDef*>*)pData)->Add(pDef);
	return true;
}
static bool L_Accumulate(TScriptDef* pDef, int depth, void* pData) // FUNCTION: SHH 0x10178dd0 static L_Accumulate
{
	TRTTI* pDisplay = (TRTTI*)pData;
	TConsoleDebugDisplayRenderTime* pRenderDisplay = rtti_cast<TConsoleDebugDisplayRenderTime>(pDisplay);
	TConsoleDebugDisplayTickTime* pTickTime = rtti_cast<TConsoleDebugDisplayTickTime>(pDisplay);

	TScriptDef::TTimeProfile* pProfile = pRenderDisplay ? &pDef->m_renderProfile : &pDef->m_tickProfile;
	float microSeconds = pProfile->m_microSeconds;
	bool drawnLastFrame = pRenderDisplay ? pDef->m_renderProfile.m_drawnLastFrame : pDef->m_tickProfile.m_drawnLastFrame;
	if ((int)microSeconds > IStandard->base.pIF->pDynamicParams->microsecondMin || pDef == TInstanceManager::GetScriptDefRoot() || drawnLastFrame)
	{
		TShowInfo info;
		info.depth = (pDef != TInstanceManager::GetScriptDefRoot());
		info.sortOrder = pProfile->m_sortOrder;
		info.pClassName = pDef->m_szScript;
		info.count = pProfile->m_objectCount;
		info.time = pProfile->m_microSeconds;
		info.spikeTime = pProfile->m_spikeTime;
		info.spikeID = pProfile->m_spikeID;
		if (pRenderDisplay)
		{
			pDef->m_renderProfile.m_drawnLastFrame = true;
			pRenderDisplay->dInfo.Add(info);
		}
		if (pTickTime)
		{
			pDef->m_tickProfile.m_drawnLastFrame = true;
			pTickTime->dInfo.Add(info);
		}
	}
	return true;
}
static void L_RenderTimerInfo(TArray<TShowInfo>& dInfo, const TVector2& vTextExtent, void* hDbgWnd, TVector2& vOffset) // FUNCTION: SHH 0x10178f20 static L_RenderTimerInfo
{
	TRGBA useColor(1.0f, 1.0f, 1.0f, 1.0f);
	TString str;
	str.Set("---------------------------------------------------------");
	IStandard->base.pIF->lpConsole->DrawDebugString(hDbgWnd, *str, vOffset, useColor, DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;

	str.Set("%-35s Count    Time    High", "Class name");
	IStandard->base.pIF->lpConsole->DrawDebugString(hDbgWnd, *str, vOffset, useColor, DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;

	str.Set("%-35s------  ------  ------", "--------------------------------");
	IStandard->base.pIF->lpConsole->DrawDebugString(hDbgWnd, *str, vOffset, useColor, DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;

	for (int i = 0; i < dInfo.Length(); i++)
	{
		TShowInfo& info = dInfo.At(i);
		str.SetLength(0);
		for (int j = 0; j < info.depth; j++)
			str.Append(" ");
		str.Append(info.pClassName);
		if (str.Length() < 35)
		{
			char buffer[36];
			MemSet(buffer, ' ', 35 - str.Length());
			buffer[35 - str.Length()] = 0;
			str.Append(buffer);
		}
		else if (str.Length() > 35)
		{
			str.SetLength(35);
		}
		if (info.spikeTime != 0.0)
			str.Append(TString("%6d  %6d  %6d (id=%d)", info.count, (int)info.time, (int)info.spikeTime, info.spikeID));
		else
			str.Append(TString("%6d  %6d  %6d", info.count, (int)info.time, (int)info.spikeTime));
		IStandard->base.pIF->lpConsole->DrawDebugString(hDbgWnd, *str, vOffset, useColor, DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	}
}
static int L_SortInfo(const TShowInfo* p1, const TShowInfo* p2) // FUNCTION: SHH 0x10179360 static L_SortInfo
{
	if (p1->sortOrder > p2->sortOrder)
		return -1;
	if (p1->sortOrder < p2->sortOrder)
		return 1;
	return 0;
}




// Shows for each script class how many objects were asked to draw their debug graphics, the time this took and
// the slowest object, in microseconds. Normal rendering is not timed, so without a debug drawing option all
// values are 0. Classes at or below the "microsecondmin" setting are left out unless they were listed before.
// The order stays fixed until the up key is pressed, which sorts by time again.
void TConsoleDebugDisplayRenderTime::DrawDebugInfo(const TRectangle& __formal, const TVector2& vTextExtent) // FUNCTION: SHH 0x10178980
{
	bool bReset = false;
	if (IEngine()->Input()->DebugKeyState(DIK_UP) || !initialized)
	{
		bReset = true;
		initialized = true;
	}
	TArray<TScriptDef*> dDef;
	TScriptDef::ForEachScriptDef(L_Gather, &dDef, 0, 0);
	int maxVal = -1;
	for (int i = 0; i < dDef.Length(); i++)
	{
		if (bReset)
		{
			if (i == 0)
				dDef[i]->m_renderProfile.m_sortOrder = 0x7fffffff;
			else if ((int)dDef[i]->m_renderProfile.m_microSeconds > IStandard->base.pIF->pDynamicParams->microsecondMin)
			{
				dDef[i]->m_renderProfile.m_sortOrder = (int)(dDef[i]->m_renderProfile.m_microSeconds * 100.0);
				dDef[i]->m_renderProfile.m_drawnLastFrame = true;
			}
			else
			{
				dDef[i]->m_renderProfile.m_sortOrder = 0;
				dDef[i]->m_renderProfile.m_drawnLastFrame = false;
			}
		}
	}
	dInfo.Clear();
	TScriptDef::ForEachScriptDef(L_Accumulate, this, 0, 0);
	dInfo.Sort(L_SortInfo);
	TVector2 vOffset(0.0f, 0.0f);
	int count = 0;
	for (int i = 0; i < dInfo.Length(); i++)
		count += dInfo[i].count;
	char buffer[256];
	sprintf(buffer, "Object render : %d", count);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, buffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;
	L_RenderTimerInfo(dInfo, vTextExtent, m_hDbgWnd, vOffset);
}







// Shows for each script class how many objects were ticked and how long that took, sorted and filtered like the
// render time window. Also shows how many objects were sorted into sectors again in this frame.
void TConsoleDebugDisplayTickTime::DrawDebugInfo(const TRectangle& __formal, const TVector2& vTextExtent) // FUNCTION: SHH 0x10179390
{
	bool bReset = false;
	if (IEngine()->Input()->DebugKeyState(DIK_UP) || !initialized)
	{
		bReset = true;
		initialized = true;
	}
	TArray<TScriptDef*> dDef;
	TScriptDef::ForEachScriptDef(L_Gather, &dDef, 0, 0);
	int maxVal = -1;
	for (int i = 0; i < dDef.Length(); i++)
	{
		if (bReset)
		{
			if (i == 0)
				dDef[i]->m_tickProfile.m_sortOrder = 0x7fffffff;
			else if ((int)dDef[i]->m_tickProfile.m_microSeconds > IStandard->base.pIF->pDynamicParams->microsecondMin)
			{
				dDef[i]->m_tickProfile.m_sortOrder = (int)(dDef[i]->m_tickProfile.m_microSeconds * 100.0);
				dDef[i]->m_tickProfile.m_drawnLastFrame = true;
			}
			else
			{
				dDef[i]->m_tickProfile.m_sortOrder = 0;
				dDef[i]->m_tickProfile.m_drawnLastFrame = false;
			}
		}
	}
	dInfo.Clear();
	TScriptDef::ForEachScriptDef(L_Accumulate, this, 0, 0);
	dInfo.Sort(L_SortInfo);
	TVector2 vOffset(0.0f, 0.0f);
	int count = 0;
	for (int i = 0; i < dInfo.Length(); i++)
		count += dInfo[i].count;
	char buffer[256];
	sprintf(buffer, "Object tick count         : %d", count);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, buffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;
	sprintf(buffer, "Object re-sectorize count : %d", gGame->m_pManagerObject->m_objectsSortedIntoSectors);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, buffer, vOffset, TColor(255, 255, 255, 255), DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;
	L_RenderTimerInfo(dInfo, vTextExtent, m_hDbgWnd, vOffset);
}






// Meant to show how long awake characters spend on each movement check, with the player's share in a separate
// column. Only the bumping timer is used, and it stops right after it starts, so it measures no real work. Its
// time is never reset and slowly adds up. The other checks do not appear.
void TConsoleDebugDisplayCharPhysics::DrawDebugInfo(const TRectangle& __formal, const TVector2& vTextExtent) // FUNCTION: SHH 0x10179850
{
	IObject* pPlayer = TGO::GetPlayer();
	TArray<ICharacter*> dCharacter;
	TGO::List_GetNearObject((TArray<IObject*>&)dCharacter, TProximity(), ICharacter::GetClassScriptDef(), true, 0xffffffff, false);
	TArray<TProfiler*> dAll;
	TArray<TProfiler*> dPlayer;
	TArray<TProfiler*> dList;
	int count = 0;
	for (int i = 0; i < dCharacter.Length(); i++)
	{
		if (dCharacter[i]->Disabled() || dCharacter[i]->Ghosted() || dCharacter[i]->m_sleepData.Asleep())
			continue;
		ICharacter* pChar = dCharacter[i];
		count++;
		dList.Clear();
		for (int j = 0; j < 7; j++)
		{
			pChar->m_profile->m_dProfiler[j].pAppData = pChar;
			dList.Add(&pChar->m_profile->m_dProfiler[j]);
		}
		if (pChar == pPlayer)
			dPlayer.Add(dList);
		dAll.Add(dList);
	}
	L_WriteProfilers(dAll, dPlayer, m_hDbgWnd, count, vTextExtent, 0.0f, 0.0f);
}












TConsoleDebugDisplayDialogLoad::TTrackLine TConsoleDebugDisplayDialogLoad::dTrack[16];
int TConsoleDebugDisplayStreaming::s_groupFocus = 0;
unsigned __int64 TConsoleDebugDisplayDialogLoad::timerClocks;

// Starts timing a dialogue line that is about to be played, and clears the slot it is stored in. EndAddLine()
// ends the timing. The object may be NULL.
void TConsoleDebugDisplayDialogLoad::BeginAddLine(IObject* pObject) // FUNCTION: SHH 0x10179ba0
{
	TTrackLine& line = dTrack[nTrack];

	MemSet(&line, 0, sizeof(line));

	if (pObject)
	{
		line.id = pObject->id;
		StrNCpy(line.charClass, pObject->GetScriptName(), sizeof(line.charClass) - 1);
	}
	else
	{
		line.id = -1;
		StrCpy(line.charClass, "<Null>");
	}

	timerClocks = TTimerManager::GetClocks();
}
// Stores the time since BeginAddLine() in milliseconds and moves on to the next of the 16 slots.
void TConsoleDebugDisplayDialogLoad::EndAddLine() // FUNCTION: SHH 0x10179c30
{
	unsigned __int64 elapsedClocks = TTimerManager::GetClocks() - timerClocks;
	dTrack[nTrack].miliseconds = TTimerManager::ConvertClocksToMs(elapsedClocks);
	dTrack[nTrack].valid = true;

	nTrack = (nTrack + 1) & (sizeof(dTrack) / sizeof(dTrack[0]) - 1);
}
// Sets the file name of the line that is being timed, cut to 15 characters.
void TConsoleDebugDisplayDialogLoad::Line_SetFileName(const char* pName) // FUNCTION: SHH 0x10179ca0 // Verify the track stride and bounded copy.
{
	TTrackLine& line = dTrack[nTrack];
	StrNCpy(line.filename, pName, sizeof(line.filename) - 1);
}
// Sets the text of the line that is being timed, cut to 59 characters.
void TConsoleDebugDisplayDialogLoad::Line_SetText(const char* pText) // FUNCTION: SHH 0x10179cd0 // Verify the track stride and bounded copy.
{
	TTrackLine& line = dTrack[nTrack];
	StrNCpy(line.text, pText, sizeof(line.text) - 1);
}
// Lists the last 16 dialogue lines, newest first, with the time it took to start each and its speaker.
void TConsoleDebugDisplayDialogLoad::DrawDebugInfo(const TRectangle& __formal, const TVector2& vTextExtent) // FUNCTION: SHH 0x10179d00
{
	TRGBA useColor(1.0f, 1.0f, 1.0f, 1.0f);
	TVector2 vOffset(0.0f, 0.0f);

	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("Time Character Class      Char ID     Filename  Text    ").GetBufPtr(), vOffset, useColor, DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("---- -------------------- ----------  --------  --------").GetBufPtr(), vOffset, useColor, DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;

	for (int i = 0; i < 16; i++)
	{
		int index = nTrack - i - 1;
		index += 32;
		index &= 15;
		TTrackLine& line = dTrack[index];
		if (line.valid)
		{
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("%4.1f %-20s 0x%08x  %8s  %s", line.miliseconds, line.charClass, line.id, line.filename, line.text).GetBufPtr(), vOffset, useColor, DBGALIGN_LEFT);
			vOffset.y += vTextExtent.y;
		}
	}

}
// Lists the streamed cinematics with play state, size and load state, and details of the one playing.
void TConsoleDebugDisplayStreamCinematic::DrawDebugInfo(const TRectangle&, const TVector2& vTextExtent) // FUNCTION: SHH 0x10179fb0
{


	TRGBA useColor(1.0f, 1.0f, 1.0f, 1.0f);
	TVector2 vOffset(0.0f, 0.0f);
	TArray<IStreamedCinematicManager*> dCinematic;

	TGO::List_GetNearObject(reinterpret_cast<TArray<IObject*>&>(dCinematic), TProximity(), IStreamedCinematicManager::GetClassScriptDef(), true, (unsigned int)-1, false);







	for (int i = dCinematic.Length() - 1; i >= 0; --i)
	{

		if (!dCinematic[i]->HasCinematic())
			dCinematic.Remove(i);
	}
	{
		int n = dCinematic.Length();
		IStreamedCinematicManager** dList = dCinematic.Data();
		int l = 0;
		int r = dCinematic.Length() - 1;
		while (l < r)
		{
			while (l < n && dList[l]->m_dynamicLoad)
				++l;
			while (r >= 0 && !dList[r]->m_dynamicLoad)
				--r;
			if (l < r)
			{
				IStreamedCinematicManager* pTemp = dList[l];
				dList[l] = dList[r];
				dList[r] = pTemp;
			}
		}

		for (n = 0; n < dCinematic.Length(); ++n)
		{
			if (!dCinematic[n]->m_dynamicLoad)
				break;
		}

		for (int i = 1; i < n; ++i)
		{
			if (!dCinematic[i]->m_directorToLoadAfter)
			{
				IStreamedCinematicManager* pTemp = dList[i];
				dList[i] = dList[0];
				dList[0] = pTemp;
				break;
			}
		}

		for (int i = 1; i < n - 1; ++i)
		{
			for (int j = i + 1; j < n; ++j)
			{
				if (dList[j]->m_directorToLoadAfter == dList[i - 1])
				{
					IStreamedCinematicManager* pTemp = dList[i];
					dList[i] = dList[j];
					dList[j] = pTemp;
					break;
				}
			}
		}
	}
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("Cinematic in load [%d total]", dCinematic.Length()).GetBufPtr(), vOffset, useColor, DBGALIGN_LEFT);

	vOffset.y += vTextExtent.y;



	int nStreamBytes = 0; // The PC build leaves the streaming buffer readout disabled.
	if (nStreamBytes)
	{
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("Streaming buffer size: %d kb", nStreamBytes >> 10).GetBufPtr(), vOffset, TRGBA(1.0f, 0.5f, 0.8f, 0.5f), DBGALIGN_LEFT);

		vOffset.y += vTextExtent.y;
	}
	IStreamedCinematicManager* pCinPlaying = NULL;
	for (int i = 0; i < dCinematic.Length(); ++i)
	{
		IStreamedCinematicManager* pCin = dCinematic[i];
		if (pCin->HasCinematic())
		{
			const char* pStatus = "?";
			if (pCin->IsPlaying())
				pStatus = "*Playing*";
			else if (pCin->Played())
				pStatus = " Played  ";
			else
				pStatus = "NotPlayed";
			TStreamCinematicStatus status;

			pCin->GetPlayInfo(status);


			float kbSize = (float)pCin->GetCineSize() / 1024.0;
			TString display("     [%s] (%d) (%3d kb)", pStatus, pCin->GetID(), (int)kbSize);

			if (pCin->IsPlaying())
				display.Append(TString(" - <playing>    -"));
			else if (status.dynamicLoading)
				display.Append(TString(" - => %6.2f    -", 0)); // the original passes an int 0 to %6.2f
			else if (status.dynamicLoad && !status.inMemory)
				display.Append(TString(" - <unloaded>   -"));
			else
				display.Append(TString(" - Resident     -"));


			display.Append(TString(" %s", pCin->m_strCinematicStream.GetBufPtr()));


			TRGBA color(1.0f, 1.0f, 1.0f, 1.0f);


			if (status.dynamicLoad)
				color.Set(1.0f, 0.5f, 0.8f, 0.5f);

			if (pCin->IsPlaying())
				color.Set(1.0f, 1.0f, 1.0f, 0.0f);
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *display, vOffset, color, DBGALIGN_LEFT);

			vOffset.y += vTextExtent.y;

			if (pCin->IsPlaying())
				pCinPlaying = pCin;
		}
	}
	if (pCinPlaying)
	{
		vOffset.y += vTextExtent.y;

		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("[CURRENT STATE of %s]", pCinPlaying->m_strCinematicStream.GetBufPtr()).GetBufPtr(), vOffset, TRGBA(1.0f, 1.0f, 1.0f, 0.0f), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
		TStreamCinematicStatus status;
		pCinPlaying->GetPlayInfo(status);
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("    Frame: %d ", pCinPlaying->GetCurrentTick()).GetBufPtr(), vOffset, useColor, DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("    Elapsed :%8.4f ", status.elapsed).GetBufPtr(), vOffset, useColor, DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("    Length  :%8.4f", status.totalTime).GetBufPtr(), vOffset, useColor, DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("    Object count : %d", status.nObject).GetBufPtr(), vOffset, useColor, DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
		vOffset.y += vTextExtent.y;
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("    Segment         : %d of %d", status.iSegment + 1, status.nTotalSegment).GetBufPtr(), vOffset, useColor, DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("    Segment time    :%8.4f", status.elapsedInSegment).GetBufPtr(), vOffset, useColor, DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("    Segment objects : %d", status.nObjectsInSegment).GetBufPtr(), vOffset, useColor, DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
		if (status.dUnfoundObjects.Length())
		{
			vOffset.y += vTextExtent.y;
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("     %d unfound objects:", status.dUnfoundObjects.Length()).GetBufPtr(), vOffset, useColor, DBGALIGN_LEFT);
			vOffset.y += vTextExtent.y;
			for (int i = 0; i < status.dUnfoundObjects.Length(); ++i)
			{
				IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("      %s", status.dUnfoundObjects[i].ToCharPtr()).GetBufPtr(), vOffset, useColor, DBGALIGN_LEFT);
				vOffset.y += vTextExtent.y;
			}
		}
	}
}






// Draws nothing; no light times are measured for this window.
void TConsoleDebugDisplayLightTime::DrawDebugInfo(const TRectangle& __formal, const TVector2& vTextExtent) // FUNCTION: SHH 0x1017b6a0
{
}
// Shows time and particle counts of the recently active particle templates, and the particle pool use.
void TConsoleDebugDisplayParticleProfile::DrawDebugInfo(const TRectangle&, const TVector2& vTextExtent) // FUNCTION: SHH 0x1017b6b0
{

	TArray<TFXParticleTemplate*> dParams;
	for (TFXParticleTemplate* pScan = TFXParticleTemplate::s_pGlobalList; pScan; pScan = pScan->m_pNext)
	{
		if (pScan->m_profile.m_framesInactive < 10)
			dParams.Add(pScan);
	}

	TRGBA useColor(1.0f, 1.0f, 1.0f, 1.0f);


	TVector2 vOffset(0.0f, 0.0f);


	float time_emit = 0.0f;
	float time_render = 0.0f;
	float time_tick = 0.0f;
	float qty_emit = 0.0f;
	float qty_render = 0.0f;
	float qty_tick = 0.0f;
	for (int i = 0; i < dParams.Length(); i++)
	{
		time_emit += dParams[i]->m_profile.m_avgMillisecondEmit;
		time_tick += dParams[i]->m_profile.m_avgMillisecondTick;
		time_render += dParams[i]->m_profile.m_avgMillisecondRender;
		qty_emit += dParams[i]->m_profile.m_avgEmitParticle;
		qty_tick += dParams[i]->m_profile.m_avgTickParticle;
		qty_render += dParams[i]->m_profile.m_avgRenderParticle;
	}

	int clocks[3];

	clocks[0] = (int)(time_emit != 0.0 ? time_emit * 0.001f / qty_emit * TTimerManager::GetClocksPerSecond() : 0.0);
	clocks[1] = (int)(time_tick != 0.0 ? time_tick * 0.001f / qty_tick * TTimerManager::GetClocksPerSecond() : 0.0);

	clocks[2] = (int)(time_render != 0.0 ? time_render * 0.001f / qty_render * TTimerManager::GetClocksPerSecond() : 0.0);


	int nParticleInstActive = TFXEffectsInstanceManager::GetInstanceActive(FXPARTICLE);
	int nParticleInstPeak = TFXEffectsInstanceManager::GetInstancePeak(FXPARTICLE);
	int nMeshInstActive = TFXEffectsInstanceManager::GetInstanceActive(FXMESH);
	int nMeshInstPeak = TFXEffectsInstanceManager::GetInstancePeak(FXMESH);

	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("Emit time   : %5.3f (%3d%%) %5d cpp   ParticleInst : %3d Peak %d", time_emit, (int)(time_emit * 100.0 / (time_emit + time_tick + time_render)), clocks[0], nParticleInstActive, nParticleInstPeak).GetBufPtr(), vOffset, useColor, DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("Tick time   : %5.3f (%3d%%) %5d cpp   MeshInst     : %3d Peak %d", time_tick, (int)(time_tick * 100.0 / (time_emit + time_tick + time_render)), clocks[1], nMeshInstActive, nMeshInstPeak).GetBufPtr(), vOffset, useColor, DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("Render time : %5.3f (%3d%%) %5d cpp", time_render, (int)(time_render * 100.0 / (time_emit + time_tick + time_render)), clocks[2]).GetBufPtr(), vOffset, useColor, DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;
	vOffset.y += vTextExtent.y;

	int nAlloc = GetNumberOfActiveParticles();
	int nTotal = GetTotalNumberOfParticles();
	int nPages = GetNumberOfActivePages();
	int nPagesTotal = GetTotalNumberOfPages();

	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("Allocated : %3d of %3d (%7.3f%%)", nAlloc, nTotal, (float)nAlloc * 100.0 / (float)nTotal).GetBufPtr(), vOffset, useColor, DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;


	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("Pages : %3d of %3d (%7.3f%%)", nPages, nPagesTotal, (float)nPages * 100.0 / (float)nPagesTotal).GetBufPtr(), vOffset, useColor, DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;

	TString str("%-23s  TK  (tim) ##/Em Clock   RN  (tim) Qt  Totl", "NAME");
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *str, vOffset, useColor, DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;

	const char* pFormat = "%-23s  --  ----- -- -- -----   --  ----- --  ----";

	str.Set(pFormat, "-------------");
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *str, vOffset, useColor, DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;

	TFXParticleTemplateProfile total;
	TFXParticleTemplateProfile other;
	int nOther = 0;
	for (int i = 0; i <= dParams.Length(); i++)
	{
		TFileName resource("?");
		TFXParticleTemplateProfile* pProf;

		if (i == dParams.Length())
		{
			pProf = &other;
			resource = TString("<<Other[%d]>>", nOther);
		}
		else
		{
			pProf = &dParams[i]->m_profile;

			IStandard->base.pIF->pRes->QueryResourceNameFromData(resource, dParams[i], RESOURCETYPE_PARTICLE_TEMPLATE);
		}




		unsigned int clocksPer = (unsigned int)(pProf->m_avgTickParticle != 0.0 ? pProf->m_avgMillisecondTick * 0.001f / pProf->m_avgTickParticle * TTimerManager::GetClocksPerSecond() : 0.0);
		if (pProf->m_avgMillisecondTick + pProf->m_avgMillisecondRender < 0.01f)
		{
			other.m_avgTickCall += pProf->m_avgTickCall;
			other.m_avgMillisecondTick += pProf->m_avgMillisecondTick;
			other.m_avgMillisecondEmit += pProf->m_avgMillisecondEmit;
			other.m_avgRenderCall += pProf->m_avgRenderCall;
			other.m_avgMillisecondRender += pProf->m_avgMillisecondRender;
			other.m_avgRenderParticle += pProf->m_avgRenderParticle;
			other.m_avgEmitParticle += pProf->m_avgEmitParticle;
			++nOther;
		}
		else
		{






			str.Set("%-23s  %2d  %4.2f %3d %2d %5d   %2d  %4.2f %3d  %4.2f", resource.GetFile(REMOVE_EXT),
				MFloor(pProf->m_avgTickCall + 0.5), pProf->m_avgMillisecondTick + pProf->m_avgMillisecondEmit,
				MFloor(pProf->m_avgTickParticle + 0.5), MFloor(pProf->m_avgEmitParticle + 0.5), clocksPer,
				MFloor(pProf->m_avgRenderCall + 0.5), pProf->m_avgMillisecondRender, MFloor(pProf->m_avgRenderParticle + 0.5),
				pProf->m_avgMillisecondTick + pProf->m_avgMillisecondRender);
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *str, vOffset, useColor, DBGALIGN_LEFT);
			vOffset.y += vTextExtent.y;
		}

		if (i == dParams.Length())
			break;
		total.m_avgTickCall += pProf->m_avgTickCall;
		total.m_avgMillisecondTick += pProf->m_avgMillisecondTick;
		total.m_avgMillisecondEmit += pProf->m_avgMillisecondEmit;
		total.m_avgRenderCall += pProf->m_avgRenderCall;
		total.m_avgMillisecondRender += pProf->m_avgMillisecondRender;
		total.m_avgTickParticle += pProf->m_avgTickParticle;
		total.m_avgRenderParticle += pProf->m_avgRenderParticle;
		total.m_avgEmitParticle += pProf->m_avgEmitParticle;
	}
	str.Set(pFormat, "-------------");
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *str, vOffset, useColor, DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;
	unsigned int clocksPer = (unsigned int)(total.m_avgMillisecondTick * 0.001f / total.m_avgTickParticle * TTimerManager::GetClocksPerSecond());






	str.Set("%-23s  %2d  %4.2f %3d %2d %5d   %2d  %4.2f %3d  %4.2f", "TOTAL", MFloor(total.m_avgTickCall + 0.5),
		total.m_avgMillisecondTick + total.m_avgMillisecondEmit, MFloor(total.m_avgTickParticle + 0.5), MFloor(total.m_avgEmitParticle + 0.5), clocksPer,
		MFloor(total.m_avgRenderCall + 0.5), total.m_avgMillisecondRender, MFloor(total.m_avgRenderParticle + 0.5), total.m_avgMillisecondTick + total.m_avgMillisecondRender);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *str, vOffset, useColor, DBGALIGN_LEFT);

}

// Draws nothing; the PlatformMemory window has no contents.
void TConsoleDebugSKUMemory::DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent) // FUNCTION: SHH 0x1017cd00
{
}

























// Does nothing; there is no GPU tracking to start.
void TConsoleDebugGPUPerfTracking::Show() // FUNCTION: SHH 0x1017cd10
{
}






// Does nothing; there is no GPU tracking to stop.
void TConsoleDebugGPUPerfTracking::Hide() // FUNCTION: SHH 0x1017cd20
{
}








// Draws nothing; no GPU times are collected.
void TConsoleDebugGPUPerfTracking::DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent) // FUNCTION: SHH 0x1017cd30
{
}





























































































































































































































































// Becomes the global instance. Starts with the Havok memory pool (index 11) selected and only one group in
// detail.
TConsoleDebugDisplayMemory::TConsoleDebugDisplayMemory() // FUNCTION: SHH 0x1017cd40
{
	deletes = 0;
	news = 0;
	s_pGlobal = this;
	groupIndex = 11;
	showAll = false;
	m_alloc_count = 0;
	m_alloc_queue = 0;
}
// Clears the history of allocations per frame and takes the current counters as the new start.
void TConsoleDebugDisplayMemory::Show() // FUNCTION: SHH 0x1017ce10
{
	m_alloc_count = 0;
	m_alloc_queue = 0;
	Mem_QueryAllocations(&news, &deletes);
	int nString;
	IStandard->base.QueryStringAllocs(nString, true);
}
// Does nothing.
void TConsoleDebugDisplayMemory::PostRender() // FUNCTION: SHH 0x1017ce60
{
}
// Sends the memory use per group, details of one group (-1 for all but Havok) and allocation rates to output.
void TConsoleDebugDisplayMemory::Report(void (*output)(const char*, bool, bool), int groupIndex) // FUNCTION: SHH 0x1017ce70
{
	MemReport Report;
	Mem_GetAllocationStats(Report);
	int i;
	float fByteToMB = 1.0f / (1024.0f * 1024.0f);
	float fMByte = 1024.0f * 1024.0f; // Unused in the original.
	physics::TPhysicsMemoryStats physMemStats;
	physics::GetFixedMemoryStats(physMemStats, false);
	float pBudget[MEMORYGROUP_MAX];
	TGCoreInterface::GetGCoreInterface()->QueryMemoryBudgets(pBudget, false, false);
	char szDisplayBuffer[128];
	unsigned int numRndHeaps = 0;
	for (i = 0; i < numRndHeaps + MEMORYGROUP_MAX; i++)
	{
		bool error = false;
		if (i < MEMORYGROUP_MAX)
		{
			unsigned int bytesInUse = Report.GroupStats[i].TotalBytes;
			sprintf(szDisplayBuffer, "%-2s[%7.3f", (groupIndex == i) ? TString("%d", i).GetBufPtr() : "", bytesInUse * fByteToMB);
			if (pBudget[i] != 0.0)
			{
				sprintf(szDisplayBuffer + StrLen(szDisplayBuffer), " / %5.1f", pBudget[i]);
				if (pBudget[i] != 0.0 && bytesInUse * fByteToMB > pBudget[i])
					error = true;
			}
			sprintf(szDisplayBuffer + StrLen(szDisplayBuffer), ", %2dk %s]", Report.GroupStats[i].TotalAllocs >> 10, GetBudgetMemoryGroupName((TMemoryGroup)i));
			output(szDisplayBuffer, error, false);
			if (groupIndex != i && groupIndex != -1)
				continue;
			for (int j = 0; j < Report.NumCategories; j++)
			{
				const TMemoryCategory* pCategory = Report.pCategory[j];
				if (pCategory->current && pCategory->group == i)
				{
					sprintf(szDisplayBuffer, "    %6.3f (%3dk) %s", pCategory->current * fByteToMB, pCategory->countAllocs >> 10, pCategory->pDisplayName[0] ? pCategory->pDisplayName : pCategory->pName);
					output(szDisplayBuffer, false, false);
				}
			}
		}
		else
		{
			int index = i - MEMORYGROUP_MAX;
			TRndHeapDebugStats rndMemStats;
			TRndHeap::GetHeapStats(index, rndMemStats);
			sprintf(szDisplayBuffer, "%-2s[%7.3f", (groupIndex == i) ? TString("%d", i).GetBufPtr() : "", (rndMemStats.m_memBudget - rndMemStats.m_memRemaining + rndMemStats.m_memFailed) * fByteToMB);
			sprintf(szDisplayBuffer + StrLen(szDisplayBuffer), " / %5.1f", rndMemStats.m_memBudget * fByteToMB);
			if (rndMemStats.m_memFailed)
				error = true;
			sprintf(szDisplayBuffer + StrLen(szDisplayBuffer), ", <%s>]", rndMemStats.m_name);
			output(szDisplayBuffer, error, true);
			if (groupIndex != i && groupIndex != -1)
				continue;
			for (unsigned int k = 0; k < rndMemStats.m_numCategoryStats; k++)
			{
				sprintf(szDisplayBuffer, "    %6.3f (%3dk) %s", rndMemStats.m_categoryStats[k].m_allocSize * fByteToMB, rndMemStats.m_categoryStats[k].m_numAllocs >> 10, rndMemStats.m_categoryStats[k].m_pName);
				output(szDisplayBuffer, false, true);
			}
		}
	}
	bool bSelected = (groupIndex == numRndHeaps + MEMORYGROUP_MAX);
	sprintf(szDisplayBuffer, "%-2s[%7.3f of %7.3f <Havok Memory Pool>]", bSelected ? TString("%d", i).GetBufPtr() : "", (float)(physMemStats.nUsedBytes * fByteToMB), (float)(physMemStats.nFixedMemSizeBytes * fByteToMB));
	output(szDisplayBuffer, false, false);
	if (bSelected)
	{
		for (unsigned int j = 0; j < physMemStats.nNumCategories; j++)
		{
			sprintf(szDisplayBuffer, "    %6.3f %s", physMemStats.nBytesPerCat[j] * fByteToMB, physMemStats.aCategoryNames[j]);
			output(szDisplayBuffer, false, false);
		}
	}
	unsigned int newsOld = s_pGlobal->news;
	unsigned int deletesOld = s_pGlobal->deletes;
	Mem_QueryAllocations(&s_pGlobal->news, &s_pGlobal->deletes);
	int nString;
	IStandard->base.QueryStringAllocs(nString, true);
	TAllocTrack* pAllocTrack = &s_pGlobal->m_dAlloc[s_pGlobal->m_alloc_queue];
	s_pGlobal->m_alloc_queue = (s_pGlobal->m_alloc_queue + 1) % 32;
	s_pGlobal->m_alloc_count++;
	if (s_pGlobal->m_alloc_count > 32)
		s_pGlobal->m_alloc_count = 32;
	pAllocTrack->nString = nString;
	pAllocTrack->nTotal = s_pGlobal->news - newsOld;
	int allocCount;
	int strCount;
	strCount = allocCount = 0;
	for (int k = 0; k < s_pGlobal->m_alloc_count; k++)
	{
		int index = s_pGlobal->m_alloc_queue + 31 - k; // The original computes the ring index but sums m_dAlloc[k].
		index %= 32;
		strCount += s_pGlobal->m_dAlloc[k].nString;
		allocCount += s_pGlobal->m_dAlloc[k].nTotal;
	}
	sprintf(szDisplayBuffer, "AllocPerFrame : %d", allocCount / s_pGlobal->m_alloc_count);
	output(szDisplayBuffer, false, false);
	sprintf(szDisplayBuffer, "StringPerFrame: %d", strCount / s_pGlobal->m_alloc_count);
	output(szDisplayBuffer, false, false);
}



























































































































// Output callback for Report(): draws one line in the memory window and moves down to the next. Lines are
// white, or red when flagerror is set; for rsxMemory they are yellow and magenta instead.
void TConsoleDebugDisplayMemory::ReportLog(const char* pBuffer, bool flagerror, bool rsxMemory) // FUNCTION: SHH 0x1017d9c0
{
	TColor okCol = rsxMemory ? TColor(255, 255, 255, 0) : TColor(255, 255, 255, 255);
	TColor failCol = rsxMemory ? TColor(255, 255, 0, 255) : TColor(255, 255, 0, 0);
	TColor col = flagerror ? failCol : okCol;
	IStandard->base.pIF->lpConsole->DrawDebugString(s_pGlobal->m_hDbgWnd, pBuffer, s_pGlobal->vOffset, col, DBGALIGN_LEFT);
	s_pGlobal->vOffset.y += s_pGlobal->vTextExtent.y;
}
// Up and down pick the memory group, left and right switch between its details and those of all groups.
void TConsoleDebugDisplayMemory::Tick(float elapsed) // FUNCTION: SHH 0x1017daf0
{
	unsigned int totalMemGroups = 12;
	if (IEngine()->Input()->DebugKeyState(DIK_UP) == 1 || IEngine()->Input()->DebugKeyState(DIK_NUMPAD8) == 1)
	{
		s_pGlobal->groupIndex--;
		if (s_pGlobal->groupIndex < 0)
			s_pGlobal->groupIndex = totalMemGroups;
	}
	if (IEngine()->Input()->DebugKeyState(DIK_DOWN) == 1 || IEngine()->Input()->DebugKeyState(DIK_NUMPAD2) == 1)
	{
		s_pGlobal->groupIndex++;
		if ((unsigned int)s_pGlobal->groupIndex > totalMemGroups)
			s_pGlobal->groupIndex = 0;
	}
	if (IEngine()->Input()->DebugKeyState(DIK_LEFT) == 1 || IEngine()->Input()->DebugKeyState(DIK_NUMPAD4) == 1 ||
		IEngine()->Input()->DebugKeyState(DIK_RIGHT) == 1 || IEngine()->Input()->DebugKeyState(DIK_NUMPAD6) == 1)
		s_pGlobal->showAll = !s_pGlobal->showAll;
}


// Draws the memory report, with details for the selected group, or for every group except the Havok pool.
// Stores the window area and the text size first, because ReportLog() needs the text size.
void TConsoleDebugDisplayMemory::DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent) // FUNCTION: SHH 0x1017df00
{
	vOffset.x = 0.0f;
	vOffset.y = 0.0f;
	windowArea = rcArea;
	this->vTextExtent = vTextExtent;

	Report(ReportLog, showAll ? -1 : groupIndex);
}







// Becomes the global instance and starts with the first statistics category selected.
TConsoleDebugDisplayStatistics::TConsoleDebugDisplayStatistics() : groupIndex(0) // FUNCTION: SHH 0x1017df90
{
	s_pGlobal = this;

}
// Lists the statistics of one category with their values, sorted by name, and the total.
void TConsoleDebugDisplayStatistics::ShowGroup(EStatCategory cat, TVector2& vOffset, const TVector2& vTextExtent) // FUNCTION: SHH 0x1017e000
{
	char buffer[256];
	TRGBA useColor(1.0f, 1.0f, 1.0f, 1.0f);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "   --------------------", vOffset, useColor, DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y * 1.0f;

	static TArray<const TStatisticsManager::TStatisticsNode*> dMatch;
	dMatch.Clear();
	for (const TStatisticsManager::TStatisticsNode* pScan = TStatisticsManager::Query(cat); pScan; pScan = pScan->pNext)
	{
		if (pScan->category == cat)
			dMatch.Add(pScan);
	}

	for (int i = 0; i < dMatch.Length() - 1; i++)
	{
		for (int j = i + 1; j < dMatch.Length(); j++)
		{
			if (StrICmp(dMatch[i]->name.ToCharPtr(), dMatch[j]->name.ToCharPtr()) > 0)
			{
				const TStatisticsManager::TStatisticsNode* pTemp = dMatch[i];
				dMatch[i] = dMatch[j];
				dMatch[j] = pTemp;
			}
		}
	}

	int total = 0;

	for (int k = 0; k < dMatch.Length(); k++)
	{
		sprintf(buffer, "     %5d %s", dMatch[k]->value, dMatch[k]->name.ToCharPtr());
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, buffer, vOffset, useColor, DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y * 1.0f;
		total += dMatch[k]->value;
	}
	vOffset.y += vTextExtent.y * 0.5f;


	sprintf(buffer, "     %5d == Total ==", total);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, buffer, vOffset, useColor, DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y * 1.0f;

	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "   --------------------", vOffset, useColor, DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y * 1.0f;
}

// Lists the categories, the selected one with its values, and resets the counters that are not reset manually.
void TConsoleDebugDisplayStatistics::DrawDebugInfo(const TRectangle& __formal, const TVector2& vTextExtent) // FUNCTION: SHH 0x1017e520
{
	TRGBA useColor(1.0f, 1.0f, 1.0f, 1.0f);
	TVector2 vOffset(0.0f, 0.0f);
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "== Statistics types ==", vOffset, useColor, DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y * 1.0f;
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "======================", vOffset, useColor, DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y * 1.0f;
	for (int i = 0; i < ESTATCATEGORY_COUNT; i++)
	{
		bool isSelected = i == groupIndex;
		char buffer[256];
		sprintf(buffer, "%2s %s", isSelected ? "=>" : "", TStatisticsManager::Instance()->m_dCategoryName[i]);
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, buffer, vOffset, i == groupIndex ? TRGBA(1.0f, 0.0f, 1.0f, 0.0f) : useColor, DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y * 1.0f;

		if (i == groupIndex)
			ShowGroup((EStatCategory)i, vOffset, vTextExtent);
	}



	TStatisticsManager::ResetStandard();
}
// Up and down pick the statistics category that is shown in detail, going round at the ends.
void TConsoleDebugDisplayStatistics::Tick(float elapsed) // FUNCTION: SHH 0x1017e7f0
{
	if (IEngine()->Input()->DebugKeyState(DIK_UP) == 1 || IEngine()->Input()->DebugKeyState(DIK_NUMPAD8) == 1)
	{
		s_pGlobal->groupIndex--;
		if (s_pGlobal->groupIndex < 0)
			s_pGlobal->groupIndex = ESTATCATEGORY_COUNT - 1;
	}
	if (IEngine()->Input()->DebugKeyState(DIK_DOWN) == 1 || IEngine()->Input()->DebugKeyState(DIK_NUMPAD2) == 1)
	{
		s_pGlobal->groupIndex++;
		if (s_pGlobal->groupIndex >= ESTATCATEGORY_COUNT)
			s_pGlobal->groupIndex = 0;
	}
}






// Draws nothing; the Traces window has no contents.
void TConsoleDebugDisplayTrace::DrawDebugInfo(const TRectangle& __formal, const TVector2& vTextExtent) // FUNCTION: SHH 0x1017e9f0
{
}





















































































































// Draws nothing; the ProfileMeshes window has no contents.
void TConsoleDebugDisplayProfileMeshes::DrawDebugInfo(const TRectangle& __formal, const TVector2& vTextExtent) // FUNCTION: SHH 0x1017ea00
{
}

// Draws nothing. The Physics window is the one from physics::CreatePerformanceDebugDisplay().
void TConsoleDebugDisplayPhysicsEngine::DrawDebugInfo(const TRectangle& __formal, const TVector2& vTextExtent) // FUNCTION: SHH 0x1017ea10
{
}




















































float TConsoleDebugDisplayAnimatedCamera::m_messageAge = 0.0f; // GLOBAL: SHH 0x11a72aac
int TConsoleDebugDisplayAnimatedCamera::m_numAttempts = 0;
int TConsoleDebugDisplayAnimatedCamera::m_curAttempt = 0;
int TConsoleDebugDisplayAnimatedCamera::m_arrowNdx = 0;
TStreamingBucketSizeMeter TConsoleDebugDisplayStreaming::s_SizeMeters[16];
bool TConsoleDebugDisplayAnimatedCamera::m_isForcingPlay = false;

// Draws a message as a bullet point, wrapped at spaces into lines of about 58 characters.
void TConsoleDebugDisplayStreaming::DrawLineString(TVector2& vOffset, const TVector2& vTextExtent, const TRGBA& color, const TString& str) // FUNCTION: SHH 0x1017ea20
{
	if (str.Length() < 60)
	{
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("* %s", str.GetBufPtr()).GetBufPtr(), vOffset, color, DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	}
	else
	{
		TString toDisplay(str);
		for (int line = 0; toDisplay.Length(); line++)
		{
			int len = 58;
			if (len >= toDisplay.Length())
				len = toDisplay.Length();
			else
			{
				while (len > 10 && toDisplay.GetBufPtr()[len] != ' ')
					len--;
				len++;
			}

			TString temp("%s", *toDisplay + len);
			toDisplay.SetLength(len);
			if (line == 0)
				IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("* %s", toDisplay.GetBufPtr()).GetBufPtr(), vOffset, color, DBGALIGN_LEFT);
			else
				IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("  %s", toDisplay.GetBufPtr()).GetBufPtr(), vOffset, color, DBGALIGN_LEFT);
			vOffset.y += vTextExtent.y;

			toDisplay = temp;

		}
	}

}
// Ages the messages, and forces the window to show while the newest is less than 3 seconds old.
void TConsoleDebugDisplayStreaming::Frame(float elapsed) // FUNCTION: SHH 0x1017ed00
{
	for (TMessage* pMessage = m_pMessage; pMessage; pMessage = pMessage->pNext)
		pMessage->timeShown += elapsed;

	if (m_pMessage && m_pMessage->timeShown < 3.0f)
		s_forceRender = true;
	else
		s_forceRender = false;
}
// Draws the size meters that were added for this frame and then switches them off.
void TConsoleDebugDisplayStreaming::PostRender() // FUNCTION: SHH 0x1017ed80
{

	int i = sizeof(s_SizeMeters) / sizeof(s_SizeMeters[0]);

	while (i--)
	{



		TStreamingBucketSizeMeter& meter = s_SizeMeters[i];

		if (meter.color.a == 1.0f)
			TRnd2DPrim::Rectangle(meter.rect, meter.bFill, meter.color, false, 0.0f, false, -1);
		meter.color.a = 0.0f;
	}
}
// Puts a message at the top and forces the window to show. Keeps three; a repeated one moves up.
void TConsoleDebugDisplayStreaming::DisplayWarning(const TString& str) // FUNCTION: SHH 0x1017ee10
{
	s_forceRender = true;

	TMessage* pPrev = NULL;
	for (TMessage* pMsg = m_pMessage; pMsg; pMsg = pMsg->pNext)
	{
		if (pMsg->message == str)
		{
			if (pPrev)
			{
				pPrev->pNext = pMsg->pNext;
				pMsg->pNext = m_pMessage;
				m_pMessage = pMsg;
			}
			pMsg->timeShown = 0.0f;
			return;
		}
		pPrev = pMsg;
	}

	TMessage* pNewMessage;
	if (m_nMessage == 3)
	{
		pNewMessage = m_pMessage->pNext->pNext;
		m_pMessage->pNext->pNext = NULL;
		pNewMessage->pNext = m_pMessage;
		m_pMessage = pNewMessage;
	}
	else
	{
		pNewMessage = new TMessage;
		pNewMessage->pNext = m_pMessage;
		m_pMessage = pNewMessage;
		m_nMessage++;
	}
	pNewMessage->message = str;
	pNewMessage->timeShown = 0.0f;
}

enum { MAX_NUM_SIZE_METERS = 16 };
static const float SIZE_METER_WIDTH = 30.0f;
static const float SIZE_METER_HEIGHT = 8.0f;
void TConsoleDebugDisplayStreaming::AddSizeMeter(int index, float x, float y, float percent, bool bIsTotal) // FUNCTION: SHH 0x1017efc0
{ ASSERTMSG(index < MAX_NUM_SIZE_METERS, "Ran out of meters for stream bucket size display.");

	if (bIsTotal)
	{
		s_SizeMeters[index].rect.x = x;
		s_SizeMeters[index].rect.y = y;
		s_SizeMeters[index].color.a = 1.0f;
		s_SizeMeters[index].color.r = 1.0f;
		s_SizeMeters[index].color.g = 1.0f;
		s_SizeMeters[index].color.b = 1.0f;
		s_SizeMeters[index].rect.width = SIZE_METER_WIDTH;
		s_SizeMeters[index].rect.height = SIZE_METER_HEIGHT;
		s_SizeMeters[index].bFill = false;
	}
	else
	{
		s_SizeMeters[index].rect.x = x + 1.0f;
		s_SizeMeters[index].rect.y = y + 1.0f;
		s_SizeMeters[index].color.a = 1.0f;
		s_SizeMeters[index].color.r = 1.0f;
		s_SizeMeters[index].color.g = 1.0f;
		s_SizeMeters[index].color.b = 0.0f;
		s_SizeMeters[index].rect.width = SIZE_METER_WIDTH * percent - 1.0f;
		s_SizeMeters[index].rect.height = SIZE_METER_HEIGHT - 1.0f;
		s_SizeMeters[index].bFill = true;
	}




}
// Shows the stream buckets with size meters, warnings and messages, or why streaming is disabled.
void TConsoleDebugDisplayStreaming::DrawDebugInfo(const TRectangle& rect, const TVector2& vTextExtent) // FUNCTION: SHH 0x1017f210
{
	TVector2 vOffset(0.0f, 0.0f);

	if (ILevelProperties::GetGlobalInstance()->m_dStreamError.Length())
	{
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "Streaming disabled:", vOffset, TColor(TRGBA(1.0f, 1.0f, 1.0f, 1.0f)), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;

		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "===================", vOffset, TColor(TRGBA(1.0f, 1.0f, 1.0f, 1.0f)), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;

		for (int i = 0; i < ILevelProperties::GetGlobalInstance()->m_dStreamError.Length(); i++)
		{
			DrawLineString(vOffset, vTextExtent, TRGBA(1.0f, 1.0f, 1.0f, 1.0f), TString("* %s", ILevelProperties::GetGlobalInstance()->m_dStreamError[i].GetBufPtr()));
		}
	}
	else if (!IStandard->base.pIF->pStaticParams->enableStreaming)
	{
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "User-disabled streaming", vOffset, TColor(TRGBA(1.0f, 1.0f, 1.0f, 1.0f)), DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	}
	else
	{
		int meterIndex = 0;
		int iPlayer = ILevelProperties::GetGlobalInstance()->m_iSegmentPlayer;
		TArray<TString> dString;
		TArray<StreamingStatusAttributes> dAttributes;
		TArray<TString> dWarningStrings;
		IStandard->base.pIF->pStreamMgr->QueryStreamInfo(s_groupFocus, s_bExpand, dString, dAttributes, dWarningStrings);


		int numStrings = dString.Length();
		if (dWarningStrings.Length() == 0)
			numStrings--;

		for (int i = 0; i < numStrings; i++)
		{
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, dString[i].GetBufPtr(), vOffset, TColor(dAttributes[i].color), DBGALIGN_LEFT);
			if (dAttributes[i].percent >= 0.0)
			{



				AddSizeMeter(meterIndex++, (float)((rect.width - 40.0) + rect.x), (float)(vOffset.y + rect.y + 2.0), dAttributes[i].percent, false);
				AddSizeMeter(meterIndex++, (float)((rect.width - 40.0) + rect.x), (float)(vOffset.y + rect.y + 2.0), 1.0f, true);
			}
			vOffset.y += vTextExtent.y;
		}

		for (int i = 0; i < dWarningStrings.Length(); i++)
		{

			TRGBA color(1.0f, 1.0f, 0.0f, 0.0f);
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, dWarningStrings[i].GetBufPtr(), vOffset, TColor(color), DBGALIGN_LEFT);
			vOffset.y += vTextExtent.y;
		}





































		for (TMessage* pScan = m_pMessage; pScan != NULL; pScan = pScan->pNext)
		{
			DrawLineString(vOffset, vTextExtent, pScan->timeShown > 3.0 ? TRGBA(1.0f, 0.5f, 0.5f, 0.5f) : TRGBA(1.0f, 1.0f, 0.6f, 0.6f), pScan->message);
		}
	}
}
// Up and down move the focus between stream buckets, left and right switch the expanded view on or off.
void TConsoleDebugDisplayStreaming::Tick(float elapsed) // FUNCTION: SHH 0x1017fa90
{
	if (!s_pGlobalInst)
		return;
	if (IEngine()->Input()->DebugKeyState(DIK_UP) == 1 || IEngine()->Input()->DebugKeyState(DIK_NUMPAD8) == 1)
		s_groupFocus--;
	if (IEngine()->Input()->DebugKeyState(DIK_DOWN) == 1 || IEngine()->Input()->DebugKeyState(DIK_NUMPAD2) == 1)
		s_groupFocus++;
	if (IEngine()->Input()->DebugKeyState(DIK_LEFT) == 1 || IEngine()->Input()->DebugKeyState(DIK_NUMPAD4) == 1 ||
		IEngine()->Input()->DebugKeyState(DIK_RIGHT) == 1 || IEngine()->Input()->DebugKeyState(DIK_NUMPAD6) == 1)
		s_bExpand = !s_bExpand;
}








TAnimCamPlayAttempt TConsoleDebugDisplayAnimatedCamera::m_attempts[MAX_ATTEMPTS];
TAnimCamTraceCollPt TConsoleDebugDisplayAnimatedCamera::m_dummyPt;
bool TConsoleDebugDisplayAnimatedCamera::m_isShown = false;
bool TInteractiveConsoleDisplay::ms_bUseControllerInput = false;
bool TInteractiveConsoleDisplay::TElementGroup::ms_inputUsed = false;

// Nothing to set up; the recorded attempts are static.
TConsoleDebugDisplayAnimatedCamera::TConsoleDebugDisplayAnimatedCamera() // FUNCTION: SHH 0x1017fe60
{
}
// Returns a camera quadrant (0 to 4) as a Roman numeral from I to V, padded to three characters.
const char* TConsoleDebugDisplayAnimatedCamera::QuadrantToRomanNumeral(int quadrant) // FUNCTION: SHH 0x1017fec0
{
	switch (quadrant)
	{
	case 0: return "I  ";
	case 1: return "II ";
	case 2: return "III";
	case 3: return "IV ";
	case 4: return "V  ";
	default:
		ASSERT(FALSE);
		return "";
	}
}

// Shows the camera's offset from the player, or from the character that the camera animation is relative to,
// the camera quadrant and the progress of the animation. Below that it lists all candidate camera paths of the
// last choice with result and blend settings, and draws the collision rays of the paths that have them switched
// on. Needs a player.
void TConsoleDebugDisplayAnimatedCamera::DrawDebugInfo(const TRectangle& rect, const TVector2& vTextExtent) // FUNCTION: SHH 0x1017ff50
{
	TRGBA useColor(1.0f, 1.0f, 1.0f, 1.0f);

	TVector2 vOffset(0.0f, 0.0f);
	TString strRelativeToPlayer;
	ICameraControlManager* pManager = TGO::GetCameraManager();
	ASSERT(pManager);
	TCamComAnimatedCamera* pCamera = rtti_cast<TCamComAnimatedCamera>(pManager->GetPrimaryCamera()->FindComponent(0x10));

	int relativeID = TGO::GetPlayer()->GetID();

	if (pCamera)
	{
		TCameraPlaying playingCam = pCamera->GetCurrentCameraPlaying();
		relativeID = playingCam.m_relativeToCharacterID;
		if (!relativeID)
			relativeID = TGO::GetPlayer()->GetID();
	}
	TMatrix4 playerMtx(TGO::GetObject(relativeID, false)->Mtx_GetWorld());


	playerMtx.rl.Zero();

	TMatrix4 mtx;
	Matrix4Inverse(&mtx, &playerMtx);

	TVector fromVec = *mtx.Get_Matrix3() * (TGO::GetCamera()->Mtx_GetPosition() - TGO::GetObject(relativeID, false)->Mtx_GetPosition());

	if (relativeID == TGO::GetPlayer()->GetID())

		strRelativeToPlayer.Set("Relative to player: Offset(%.3f,%.3f,%.3f)", fromVec.x, fromVec.y, fromVec.z);

	else


		strRelativeToPlayer.Set("Relative to character %08x: Offset(%.3f,%.3f,%.3f)", relativeID, fromVec.x, fromVec.y, fromVec.z);



	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *strRelativeToPlayer, vOffset, useColor, DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;

	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *TString("Currently in quadrant: %s", QuadrantToRomanNumeral(IAnimCamManager::GetCurrentCameraQuadrant())), vOffset, useColor, DBGALIGN_LEFT);
	vOffset.y += vTextExtent.y;
	vOffset.y += vTextExtent.y;

	if (pCamera)
	{

		TCameraPlaying playingCam = pCamera->GetCurrentCameraPlaying();
		const TCamComAnimatedCameraState& camstate = pCamera->GetSharedState();
		if (m_atLeastOneCameraPlayed && playingCam.m_animationHandle != NULL)
		{
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *TString("Animation: %s path: %d of %d", TAnimationAPI::Anim_GetName(playingCam.m_animationHandle), playingCam.m_path, TAnimationAPI::Anim_GetNumCameraPaths(playingCam.m_animationHandle)), vOffset, useColor, DBGALIGN_LEFT);
			vOffset.y += vTextExtent.y;



			// Retail uses the same elapsed value for the elapsed and animation-time columns.

			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, TString("Animation total: %.2f secs   elapsed: %.2f (%.2f%c)  anim time: %.2f [frame %d]   Anim to dur ratio: %.2f",
				camstate.m_animTotal, camstate.m_animElapsed, camstate.m_animUnit * 100.0, '%', camstate.m_animElapsed,
				(int)(camstate.m_animElapsed * (float)TTickTime::m_tps), camstate.m_animToDurRatio).GetBufPtr(), vOffset, useColor, DBGALIGN_LEFT);
			vOffset.y += vTextExtent.y;


			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *TString("Cur tween blend: %.2f%c", camstate.m_tweenUnit * 100.0, '%'), vOffset, useColor, DBGALIGN_LEFT);
			vOffset.y += vTextExtent.y;


			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "----------------", vOffset, useColor, DBGALIGN_LEFT);
			vOffset.y += vTextExtent.y;


			for (int q = 0; q < m_numAttempts; q++)
			{
				TAnimCamPlayAttempt& Attemp = m_attempts[q];

				const char* resultStr = "";
				const char* interpStr = "";

				TRGBA lineColor(useColor);

				switch (Attemp.m_result)
				{
				case ANIMCAM_RESULT_COLLIDED: resultStr = "Rejected    "; lineColor.Set(1.0f, 1.0f, 0.75f, 0.75f); break;
				case ANIMCAM_RESULT_PLAYING: resultStr = "Accepted    "; lineColor.Set(1.0f, 0.75f, 1.0f, 0.75f); break;
				case ANIMCAM_RESULT_NOTATTEMPTED: resultStr = "Not analyzed"; lineColor.Set(1.0f, 0.75f, 0.75f, 0.75f); break;
				case ANIMCAM_RESULT_OUTOFRANGE: resultStr = "OUT OF RANGE"; lineColor.Set(1.0f, 1.0f, 0.0f, 0.0f); break;
				default: resultStr = "???"; lineColor.Set(1.0f, 1.0f, 0.0f, 0.0f); break;
				}

				switch (Attemp.m_interpType)
				{
				case ITP_NONE: interpStr = "None"; break;
				case ITP_LINEAR: interpStr = "Linear"; break;
				case ITP_SLOWFAST: interpStr = "SlowFast"; break;
				case ITP_FASTSLOW: interpStr = "FastSlow"; break;
				case ITP_SLOWFASTSLOW: interpStr = "SlowFastSlow"; break;
				default: interpStr = "???"; break;
				}










				TString attemptStr("%s path: %d result: %s | Begin/End Quad = %s/%s | Coll: %s | blend in/out: %.2f/%.2f interp: %s",
					q == m_arrowNdx ? "-->" : "   ", Attemp.m_path, resultStr, QuadrantToRomanNumeral(Attemp.m_startQuad), QuadrantToRomanNumeral(Attemp.m_endQuad),
					Attemp.m_collShown ? "ON " : "OFF", Attemp.m_blendIn, Attemp.m_blendOut, interpStr);
				IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *attemptStr, vOffset, lineColor, DBGALIGN_LEFT);
				vOffset.y += vTextExtent.y;

				if (Attemp.m_collShown)
				{
					for (int qq = 0; qq < Attemp.m_nextCollPt; qq++)
					{
						TAnimCamTraceCollPt& TraceCollPt = Attemp.m_collPts[qq];

						TRnd3DPrim::Line(TraceCollPt.m_CharacterPosition, TraceCollPt.m_CameraPosition, 0.1f, TraceCollPt.m_hasCollided ? TRGBA(0.5f, 1.0f, 0.0f, 0.0f) : TRGBA(0.5f, 0.0f, 1.0f, 0.0f), false, -1);

						TRnd3DPrim::Sphere(TraceCollPt.m_CharacterPosition, 0.1f, TRGBA(1.0f, 0.0f, 0.0f, 1.0f), 6, 3, false, false, -1);
						TRnd3DPrim::Sphere(TraceCollPt.m_CameraPosition, 0.1f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), 6, 3, false, false, -1);
					}

					for (int qq = 0; qq < Attemp.m_nextCollPt - 1; qq++)
					{
						TAnimCamTraceCollPt& TraceCollPt = Attemp.m_collPts[qq];
						TAnimCamTraceCollPt& NextTraceCollPt = Attemp.m_collPts[qq + 1];

						TRnd3DPrim::Line(TraceCollPt.m_CharacterPosition, NextTraceCollPt.m_CharacterPosition, 0.1f, TRGBA(1.0f, 0.0f, 0.0f, 1.0f), false, -1);
						TRnd3DPrim::Line(TraceCollPt.m_CameraPosition, NextTraceCollPt.m_CameraPosition, 0.1f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false, -1);
					}
				}
			}

			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "----------------", vOffset, useColor, DBGALIGN_LEFT);
			vOffset.y += vTextExtent.y;

			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "[C]=coll on/off [P]=play path", vOffset, TRGBA(1.0f, 0.5f, 0.5f, 0.5f), DBGALIGN_LEFT);
			vOffset.y += vTextExtent.y;
		}
	}
	else
	{
		IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "No animated camera component in current camera.", vOffset, useColor, DBGALIGN_LEFT);
		vOffset.y += vTextExtent.y;
	}

}
// Returns the next ray slot of the current attempt, reusing old ones, or a dummy during a forced play.
TAnimCamTraceCollPt& TConsoleDebugDisplayAnimatedCamera::GetNextTraceCollPt() // FUNCTION: SHH 0x101812a0
{
	if (m_isForcingPlay)
		return m_dummyPt;
	TAnimCamTraceCollPt& pt = m_attempts[m_curAttempt].m_collPts[m_attempts[m_curAttempt].m_nextCollPt];
	++m_attempts[m_curAttempt].m_nextCollPt;
	if (m_attempts[m_curAttempt].m_nextCollPt >= TAnimCamPlayAttempt::NUM_COLL_POINTS)
		m_attempts[m_curAttempt].m_nextCollPt = 0;
	return pt;
}
// While the window is shown, up and down pick a path, C shows or hides its rays and P plays it.
void TConsoleDebugDisplayAnimatedCamera::Tick(float elapsed) // FUNCTION: SHH 0x10181340
{
	if (!m_isShown) return;

	if (IEngine()->Input()->DebugKeyState(DIK_UP) == 1 || IEngine()->Input()->DebugKeyState(DIK_NUMPAD8) == 1)
	{
		m_arrowNdx--;
		if (m_arrowNdx < 0)
			m_arrowNdx = m_numAttempts - 1;
		return;
	}

	if (IEngine()->Input()->DebugKeyState(DIK_DOWN) == 1)
	{
		m_arrowNdx++;
		if (m_arrowNdx >= m_numAttempts)
			m_arrowNdx = 0;
		return;
	}

	if (IEngine()->Input()->DebugKeyState(DIK_C) == 1)
	{
		m_attempts[m_arrowNdx].m_collShown = !m_attempts[m_arrowNdx].m_collShown;

		if (m_attempts[m_arrowNdx].m_collShown && m_attempts[m_arrowNdx].m_result == ANIMCAM_RESULT_NOTATTEMPTED && m_atLeastOneCameraPlayed)
		{
			ICameraControlManager* pManager = TGO::GetCameraManager();
			ASSERT(pManager);
			TCamComAnimatedCamera* pCamera = rtti_cast<TCamComAnimatedCamera>(pManager->GetPrimaryCamera()->FindComponent(0x10));

			if (pCamera)
			{
				SetCurAttempt(m_arrowNdx);
				int cam = pCamera->GetCurrentCameraPlaying().m_camAnim;

				if (m_attempts[m_arrowNdx].m_path < static_cast<IAnimCamManager*>(IAnimCamManager::GetSingleton())->GetNumPaths(cam))
				{
					static_cast<IAnimCamManager*>(IAnimCamManager::GetSingleton())->IsObscured(cam, m_attempts[m_arrowNdx].m_path, rtti_cast<ICharacter>(TGO::GetPlayer()), 0.1f, 1.0f);

					if (0.8f) // R36: original tests constant 0.8f instead of IsObscured return value
					{
						m_attempts[m_arrowNdx].m_result = ANIMCAM_RESULT_COLLIDED;
					}
					else
					{
						m_attempts[m_arrowNdx].m_result = ANIMCAM_RESULT_PLAYING;
					}
				}
				else
				{
					SetAttempt(m_arrowNdx, m_attempts[m_arrowNdx].m_path, m_attempts[m_arrowNdx].m_blendIn, m_attempts[m_arrowNdx].m_blendOut, m_attempts[m_arrowNdx].m_bMoveWhileTweening, m_attempts[m_arrowNdx].m_interpType, -1, -1, ANIMCAM_RESULT_OUTOFRANGE);
				}
			}
		}
		return;
	}


	if (IEngine()->Input()->DebugKeyState(DIK_P) == 1)
	{

		m_isForcingPlay = true;

		ICameraControlManager* pManager = TGO::GetCameraManager();
		ASSERT(pManager);
		TCamComAnimatedCamera* pCamera = rtti_cast<TCamComAnimatedCamera>(pManager->GetPrimaryCamera()->FindComponent(0x10));

		if (pCamera)
		{
			int cam = pCamera->GetCurrentCameraPlaying().m_camAnim;
			if (cam != -1)
			{

				if (m_attempts[m_arrowNdx].m_path < static_cast<IAnimCamManager*>(IAnimCamManager::GetSingleton())->GetNumPaths(cam))
				{
					int relativeID = TGO::GetPlayer()->GetID();
					if (pCamera->GetCurrentCameraPlaying().GetCharacterYouAreRelativeTo())
						relativeID = pCamera->GetCurrentCameraPlaying().GetCharacterYouAreRelativeTo()->GetID();
					static_cast<IAnimCamManager*>(IAnimCamManager::GetSingleton())->PlayPath(
						cam,
						m_attempts[m_arrowNdx].m_path,
						m_attempts[m_arrowNdx].m_blendIn,
						m_attempts[m_arrowNdx].m_blendOut,
						m_attempts[m_arrowNdx].m_bMoveWhileTweening,
						m_attempts[m_arrowNdx].m_interpType,
						relativeID,
						pCamera->GetCurrentCameraPlaying().m_elapsedTime);
				}
				else
				{
					m_isForcingPlay = false;
					SetAttempt(m_arrowNdx, m_attempts[m_arrowNdx].m_path, m_attempts[m_arrowNdx].m_blendIn, m_attempts[m_arrowNdx].m_blendOut, m_attempts[m_arrowNdx].m_bMoveWhileTweening, m_attempts[m_arrowNdx].m_interpType, -1, -1, ANIMCAM_RESULT_OUTOFRANGE);
				}
			}
		}
		else
		{
			Warning(WARNING_Scripting, "Debug: Can't force play anim cam because this camera has no animated camera component.");
		}

		m_isForcingPlay = false;
	}
}






















































































































void* TInteractiveConsoleDisplay::ms_hDbgWnd;
unsigned int TInteractiveConsoleDisplay::TElement::ms_indent = 0;
bool TInteractiveConsoleDisplay::TElement::ms_curElementHasFocus;
TConsoleDebugDisplaySound* TConsoleDebugDisplaySound::m_pInstance = 0;
bool TConsoleDebugDisplaySound::m_bShowMeters = false;
TVector2 TInteractiveConsoleDisplay::ms_textPosition;
TVector2 TInteractiveConsoleDisplay::ms_textExtent;




// Draws an indented line at the current text position and moves the position down by one line. The line gets an
// arrow in front if the element has the focus.
void TInteractiveConsoleDisplay::TElement::AddLine(const TString& line, const TColor& color, DBGALIGN align) // FUNCTION: SHH 0x10181dd0
{
	TString spaces;
	for (unsigned int i = 0; i < ms_indent; i++)
		spaces.Append(' ');

	TString prefix("   ");
	if (ms_curElementHasFocus)
		prefix = "-> ";

	IStandard->base.pIF->lpConsole->DrawDebugString(ms_hDbgWnd, (spaces + prefix + line).GetBufPtr(), ms_textPosition, color, align);
	ms_textPosition.y += ms_textExtent.y;
}
// Does nothing; each kind of element draws itself.
void TInteractiveConsoleDisplay::TElement::TickAndDraw(bool hasFocus) // FUNCTION: SHH 0x10181f30
{
}

// Makes a white, left-aligned line with a title and an optional text. It cannot have the focus unless that is
// allowed later.
TInteractiveConsoleDisplay::TElementText::TElementText(const TString& title, const TString& text) // FUNCTION: SHH 0x10181f40
{
	m_text = text;
	m_title = title;
	m_color = TColor(255, 255, 255, 255);
	m_align = DBGALIGN_LEFT;
}
// Draws the title, followed by a colon and the text if there is one.
void TInteractiveConsoleDisplay::TElementText::TickAndDraw(bool hasFocus) // FUNCTION: SHH 0x10182000
{
	TElement::TickAndDraw(hasFocus);
	if (m_text.IsEmpty())
		AddLine(m_title, m_color, m_align);
	else
		AddLine(m_title + ": " + m_text, m_color, m_align);
}


































































































































































static char s_dikToChar[] =
{
	0, 0, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', 0, '\t',
	'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', 0, 0,
	'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`', 0, '\\',
	'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0, '*', 0, ' ',
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	'7', '8', '9', '-', '4', '5', '6', '+', '1', '2', '3', '0', '.'
};
static char s_dikToCharShift[] =
{
	0, 0, '!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '_', '+', 0, '\t',
	'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '{', '}', 0, 0,
	'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':', '"', '~', 0, '|',
	'Z', 'X', 'C', 'V', 'B', 'N', 'M', '<', '>', '?', 0, '*', 0, ' ',
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	'7', '8', '9', '-', '4', '5', '6', '+', '1', '2', '3', '0', '.'
};
// Edits the text while focused: Enter confirms, Escape restores it. Enter starts editing even without focus.
void TInteractiveConsoleDisplay::TElementTextEdit::TickAndDraw(bool hasFocus) // FUNCTION: SHH 0x10182130
{
	if (hasFocus && m_userChangedText)
	{
		for (int i = 1; i < sizeof(s_dikToChar); ++i)
		{
			if (s_dikToChar[i] && IEngine()->Input()->DebugKeyState(i) == 1)
			{
				bool caps = IEngine()->Input()->DebugKeyState(DIK_CAPITAL) != 0;
				if (IEngine()->Input()->DebugKeyState(DIK_LSHIFT) || IEngine()->Input()->DebugKeyState(DIK_RSHIFT))
					caps = !caps;

				if (caps)
					m_editedText.Append(s_dikToCharShift[i]);
				else
					m_editedText.Append(s_dikToChar[i]);

				m_userChangedText = true;
			}
		}

		if (IEngine()->Input()->DebugKeyState(DIK_BACK) == 1 && m_editedText.Length() > 0)
		{
			m_editedText.Remove(m_editedText.Length() - 1, 1);
			m_userChangedText = true;
		}

		if (IEngine()->Input()->DebugKeyState(DIK_RETURN) == 1 || IEngine()->Input()->DebugKeyState(DIK_NUMPADENTER) == 1 ||
			(static_cast<TCommandManager*>(TCommandManager::GetSingleton())->CommandWasOn(TGO::GetPlayer()->QueryInputStreamId(), 9, false, 0) && ms_bUseControllerInput))
		{
			m_text = m_editedText;
			m_userChangedText = false;
		}

		if (IEngine()->Input()->DebugKeyState(DIK_ESCAPE) == 1)
		{
			m_editedText = m_text;
			m_userChangedText = false;
		}

		bool changed = (m_text != m_editedText);

		AddLine(m_title + ": " + m_editedText + (changed ? TString("* (") + m_text + ")" : TString("*")), m_color, m_align);
	}
	else
	{
		if (IEngine()->Input()->DebugKeyState(DIK_RETURN) == 1 || IEngine()->Input()->DebugKeyState(DIK_NUMPADENTER) == 1 ||
			(static_cast<TCommandManager*>(TCommandManager::GetSingleton())->CommandWasOn(TGO::GetPlayer()->QueryInputStreamId(), 9, false, 0) && ms_bUseControllerInput))
		{
			m_userChangedText = true;
		}

		m_editedText = m_text;
		TElementText::TickAndDraw(hasFocus);
	}
}
// Makes a text field for a bool variable, which must live longer than the element.
TInteractiveConsoleDisplay::TElementVarEdit_Bool::TElementVarEdit_Bool(TString& title, bool& var) : TElementTextEdit(title, TString("Unknown")), m_var(var) // FUNCTION: SHH 0x10182b90
{
	m_canHaveFocus = true;
}
// Shows TRUE or FALSE. During editing the variable is true if the text starts with a capital T.
void TInteractiveConsoleDisplay::TElementVarEdit_Bool::TickAndDraw(bool hasFocus) // FUNCTION: SHH 0x10182c20
{
	if (m_var)
		m_text.Set("TRUE");
	else
		m_text.Set("FALSE");

	TElementTextEdit::TickAndDraw(hasFocus);
	m_text.ToUpper();
	if (m_userChangedText)
	{
		if (m_editedText.Length() > 0 && (*m_editedText)[0] == 'T')
		{
			m_var = true;
			m_text.Set("TRUE");
		}
		else
		{
			m_var = false;
			m_text.Set("FALSE");
		}
	}
}




// Makes a text field for a float variable, which must live longer than the element.
TInteractiveConsoleDisplay::TElementVarEdit_Float::TElementVarEdit_Float(const TString& title, float& var) : TElementTextEdit(title, TString("%f", var)), m_var(var) // FUNCTION: SHH 0x10182cf0
{
	m_canHaveFocus = true;
}
// Shows the variable and copies the text back each frame, which rounds it to six significant digits.
void TInteractiveConsoleDisplay::TElementVarEdit_Float::TickAndDraw(bool hasFocus) // FUNCTION: SHH 0x10182d90
{
	m_text.Set("%g", m_var);
	TElementTextEdit::TickAndDraw(hasFocus);
	m_var = (float)atof(*m_text);
}


// Makes a text field for an int variable, which must live longer than the element.
TInteractiveConsoleDisplay::TElementVarEdit_Slong::TElementVarEdit_Slong(const TString& title, int& var) : TElementTextEdit(title, TString("%i", var)), m_var(var) // FUNCTION: SHH 0x10182e00
{
	m_canHaveFocus = true;
}
// Shows the variable and copies the confirmed text back. Text that is not a number gives 0.
void TInteractiveConsoleDisplay::TElementVarEdit_Slong::TickAndDraw(bool hasFocus) // FUNCTION: SHH 0x10182ea0
{
	m_text.Set("%i", m_var);
	TElementTextEdit::TickAndDraw(hasFocus);
	m_var = atoi(*m_text);
}


// Makes a text field for an unsigned int variable, which must live longer than the element.
TInteractiveConsoleDisplay::TElementVarEdit_Ulong::TElementVarEdit_Ulong(const TString& title, unsigned int& var) : TElementTextEdit(title, TString("%i", var)), m_var(var) // FUNCTION: SHH 0x10182f00
{
	m_canHaveFocus = true;
}
// Like the int field: a value above INT_MAX is shown as a negative number, but keeps its value.
void TInteractiveConsoleDisplay::TElementVarEdit_Ulong::TickAndDraw(bool hasFocus) // FUNCTION: SHH 0x10182fa0
{
	m_text.Set("%i", m_var);
	TElementTextEdit::TickAndDraw(hasFocus);
	m_var = atoi(*m_text);
}


// Makes a text field for a string variable, which must live longer than the element.
TInteractiveConsoleDisplay::TElementVarEdit_TString::TElementVarEdit_TString(const TString& title, TString& var) : TElementTextEdit(title, var), m_var(var) // FUNCTION: SHH 0x10183000
{
	m_canHaveFocus = true;
}
// Shows the string and copies the confirmed text back to it.
void TInteractiveConsoleDisplay::TElementVarEdit_TString::TickAndDraw(bool hasFocus) // FUNCTION: SHH 0x10183040
{
	m_text.Set("%s", m_var.GetBufPtr());
	TElementTextEdit::TickAndDraw(hasFocus);
	m_var = m_text;
}


// Makes a title line and a float field for each of R, G and B. The color must live longer than the element.
TInteractiveConsoleDisplay::TElementVarEdit_TRGB::TElementVarEdit_TRGB(TString& title, TRGB& var) : m_var(var), m_userChangedText(false) // FUNCTION: SHH 0x101830a0
{
	m_canHaveFocus = true;
	m_elements.Add(new TElementText(title, TString("")));
	m_elements.Add(new TElementVarEdit_Float(TString("R"), m_var.r));
	m_elements.Add(new TElementVarEdit_Float(TString("G"), m_var.g));
	m_elements.Add(new TElementVarEdit_Float(TString("B"), m_var.b));
}
// Draws the fields with the focus on R, G or B, and notes whether one of them is being edited.
void TInteractiveConsoleDisplay::TElementVarEdit_TRGB::TickAndDraw(bool hasFocus) // FUNCTION: SHH 0x101833d0
{
	m_focus = MClamp((int)m_focus, 1, 3);
	TElementGroup::TickAndDraw(hasFocus);
	m_userChangedText = false;
	for (int i = m_elements.Length() - 1; i >= 1; --i)
	{
		m_userChangedText |= ((TElementVarEdit_Float*)m_elements[i])->m_userChangedText;
	}
}

// Makes a list to choose from, with its own copy of the entries, and selects the first one.
TInteractiveConsoleDisplay::TElementList::TElementList(const TString& title, TArray<TString>& list) : TElementText(title, TString("")), m_selected(0) // FUNCTION: SHH 0x10183490
{
	m_canHaveFocus = true;
	m_list = list;
	if (!m_list.IsEmpty())
		m_text = m_list[0];
}

// Draws the selected entry. Left and right choose another one while the list has the focus.
void TInteractiveConsoleDisplay::TElementList::TickAndDraw(bool hasFocus) // FUNCTION: SHH 0x10183570
{
	if (hasFocus)
	{
		if (IEngine()->Input()->DebugKeyState(DIK_LEFT) == 1 ||
			(static_cast<TCommandManager*>(TCommandManager::GetSingleton())->CommandWasOn(TGO::GetPlayer()->QueryInputStreamId(), 38, false, 0) && ms_bUseControllerInput))
			m_selected--;
		else if (IEngine()->Input()->DebugKeyState(DIK_RIGHT) == 1 ||
			(static_cast<TCommandManager*>(TCommandManager::GetSingleton())->CommandWasOn(TGO::GetPlayer()->QueryInputStreamId(), 39, false, 0) && ms_bUseControllerInput))
			m_selected++;
		if (m_selected >= m_list.Length())
			m_selected = 0;
		if (m_selected < 0)
			m_selected = m_list.Length() - 1;
	}
	if (!m_list.IsEmpty())
	{
		if (hasFocus)
			m_text = TString("<- ") + m_list[m_selected] + TString(" ->");
		else
			m_text = m_list[m_selected];
	}

	TElementText::TickAndDraw(hasFocus);
}


// Adds an element to the end of the group. The group deletes it later, unless it is in the global heap. The
// first element that can have the focus gets it. NULL is ignored.
void TInteractiveConsoleDisplay::TElementGroup::AddElement(TElement* element) // FUNCTION: SHH 0x101838b0
{
	if (element)
	{
		m_elements.Add(element);
		if (!m_canHaveFocus && element->m_canHaveFocus)
		{
			m_canHaveFocus = true;
			m_focus = m_elements.Length() - 1;
		}
	}
}
// Deletes the elements that are not in the global heap and empties the group. The others are not freed.
void TInteractiveConsoleDisplay::TElementGroup::DeleteElements() // FUNCTION: SHH 0x10183910
{
	for (int i = 0; i < m_elements.Length(); ++i)
	{
		if (!Mem_DataIsInGlobalHeap(m_elements[i]))
			delete m_elements[i];
	}
	m_elements.Reset();
}

// Draws the elements. Up and down move the focus, unless a nested group has already moved its own.
void TInteractiveConsoleDisplay::TElementGroup::TickAndDraw(bool hasFocus) // FUNCTION: SHH 0x101839b0
{
	for (int i = 0; i < m_elements.Length(); i++)
	{
		if (i == 1 && m_indentAfterFirst)
			ms_indent += 2;

		ms_curElementHasFocus = m_focus == i && hasFocus;
		m_elements[i]->TickAndDraw(ms_curElementHasFocus);
	}

	if (m_indentAfterFirst && m_elements.Length() > 1)
		ms_indent -= 2;

	if (hasFocus && !ms_inputUsed)
	{
		unsigned int oldFocus = m_focus;
		if (IEngine()->Input()->DebugKeyState(DIK_UP) == 1 || IEngine()->Input()->DebugKeyState(DIK_NUMPAD8) == 1 ||
			(static_cast<TCommandManager*>(TCommandManager::GetSingleton())->CommandWasOn(TGO::GetPlayer()->QueryInputStreamId(), 40, false, 0) && ms_bUseControllerInput))
		{
			int i = m_focus - 1;
			while (i != m_focus)
			{
				if (i < 0)
					break;
				if (m_elements[i]->m_canHaveFocus)
				{
					m_focus = i;
					m_elements[i]->GainedFocus(false);
					break;
				}
				i--;
			}
		}
		else if (IEngine()->Input()->DebugKeyState(DIK_DOWN) == 1 || IEngine()->Input()->DebugKeyState(DIK_NUMPAD2) == 1 ||
			(static_cast<TCommandManager*>(TCommandManager::GetSingleton())->CommandWasOn(TGO::GetPlayer()->QueryInputStreamId(), 41, false, 0) && ms_bUseControllerInput))
		{
			int i = m_focus + 1;
			while (i != m_focus)
			{
				if (i >= m_elements.Length())
					break;
				if (m_elements[i]->m_canHaveFocus)
				{
					m_focus = i;
					m_elements[i]->GainedFocus(true);
					break;
				}
				i++;
			}
		}



		if (oldFocus != m_focus)
			ms_inputUsed = true;
	}
}
// Moves the focus to the first element that can have it, or to the last one if fromTop is false.
void TInteractiveConsoleDisplay::TElementGroup::GainedFocus(bool fromTop) // FUNCTION: SHH 0x10183e90
{
	m_focus = 0;

	if (fromTop)
	{
		for (int i = 0; i < m_elements.Length(); i++)
		{
			if (m_elements[i]->m_canHaveFocus)
			{
				m_focus = i;
				if (m_elements[i] != this)
					m_elements[i]->GainedFocus(fromTop);
				break;
			}
		}
	}
	else
	{
		for (int i = m_elements.Length() - 1; i >= 0; i--)
		{
			if (m_elements[i]->m_canHaveFocus)
			{
				m_focus = i;
				if (m_elements[i] != this)
					m_elements[i]->GainedFocus(fromTop);
				break;
			}
		}
	}
}

// Makes a closed group with a title line; the elements added after it are indented.
TInteractiveConsoleDisplay::TElementCollapsibleGroup::TElementCollapsibleGroup(const TString& title) : m_collapsed(true) // FUNCTION: SHH 0x10183ff0
{
	m_canHaveFocus = true;
	m_indentAfterFirst = true;
	TElementText* pTitle = new TElementText(title, TString(""));
	pTitle->m_canHaveFocus = true;
	AddElement(pTitle);
}

// Draws the title with + or - and, if open, the elements. On the title, left closes and right opens the group.
void TInteractiveConsoleDisplay::TElementCollapsibleGroup::TickAndDraw(bool hasFocus) // FUNCTION: SHH 0x10184130
{
	if (hasFocus && (m_focus == 0 || m_collapsed))
	{
		if (IEngine()->Input()->DebugKeyState(DIK_LEFT) == 1 || IEngine()->Input()->DebugKeyState(DIK_NUMPAD4) == 1 ||
			(static_cast<TCommandManager*>(TCommandManager::GetSingleton())->CommandWasOn(TGO::GetPlayer()->QueryInputStreamId(), 38, false, 0) && ms_bUseControllerInput))
		{
			m_collapsed = true;
			m_focus = 0;
		}
		else if (IEngine()->Input()->DebugKeyState(DIK_RIGHT) == 1 || IEngine()->Input()->DebugKeyState(DIK_NUMPAD6) == 1 ||
			(static_cast<TCommandManager*>(TCommandManager::GetSingleton())->CommandWasOn(TGO::GetPlayer()->QueryInputStreamId(), 39, false, 0) && ms_bUseControllerInput))
		{
			m_collapsed = false;
			m_focus = 0;
		}
	}
	TElementText* pTitle = static_cast<TElementText*>(m_elements[0]);
	if (m_collapsed)
	{
		pTitle->m_title = TString("+ ") + pTitle->m_title;
		pTitle->TickAndDraw(hasFocus);
		pTitle->m_title.Remove(0, 2);
	}
	else
	{
		pTitle->m_title = TString("- ") + pTitle->m_title;
		TElementGroup::TickAndDraw(hasFocus);
		pTitle->m_title.Remove(0, 2);
	}
}
// Draws all elements, and moves the focus to the other end of the list when it runs past the first or last.
void TInteractiveConsoleDisplay::DrawDebugInfo(const TRectangle& rect, const TVector2& textExtent) // FUNCTION: SHH 0x10184560
{
	ms_textExtent = textExtent;
	ms_textPosition.Set(0.0f, 0.0f);
	ms_hDbgWnd = m_hDbgWnd;
	TElement::ms_indent = 0;
	TElementGroup::ms_inputUsed = false;
	m_mainGroup.TickAndDraw(true);


	if (!TElementGroup::ms_inputUsed)
	{
		if (IEngine()->Input()->DebugKeyState(DIK_UP) == 1 || IEngine()->Input()->DebugKeyState(DIK_NUMPAD8) == 1 ||
			(static_cast<TCommandManager*>(TCommandManager::GetSingleton())->CommandWasOn(TGO::GetPlayer()->QueryInputStreamId(), 40, false, 0) && ms_bUseControllerInput))
			m_mainGroup.GainedFocus(false);
		else if (IEngine()->Input()->DebugKeyState(DIK_DOWN) == 1 || IEngine()->Input()->DebugKeyState(DIK_NUMPAD2) == 1 ||
			(static_cast<TCommandManager*>(TCommandManager::GetSingleton())->CommandWasOn(TGO::GetPlayer()->QueryInputStreamId(), 41, false, 0) && ms_bUseControllerInput))
			m_mainGroup.GainedFocus(true);
	}
	ms_bUseControllerInput = false;
}
// Fills the window with the example elements.
TExampleConsoleDisplay::TExampleConsoleDisplay() // FUNCTION: SHH 0x10184830
{
	CreateElements();
}
// Adds samples of the element types, among them a list, edit fields and nested groups.
void TExampleConsoleDisplay::CreateElements() // FUNCTION: SHH 0x10184890
{
	m_mainGroup.AddElement(new TElementText(TString("Testing text element"), TString("")));
	m_mainGroup.AddElement(new TElementText(TString("Testing text element line 2"), TString("")));
	m_mainGroup.AddElement(new TElementText(TString("Testing text element line 3"), TString("")));
	m_mainGroup.AddElement(new TElementTextEdit(TString("Test edit"), TString("")));

	TArray<TString> list;
	list.Add("Selection 1");
	list.Add("Selection 2");
	list.Add("Selection 3");
	m_mainGroup.AddElement(new TElementList(TString("List test"), list));

	static int slongy = 45;
	static float floaty = 0.345f;
	static TString stringy("Stringy");

	m_mainGroup.AddElement(new TElementVarEdit_Slong(TString("Slong"), slongy));
	m_mainGroup.AddElement(new TElementVarEdit_Float(TString("Float"), floaty));
	m_mainGroup.AddElement(new TElementVarEdit_TString(TString("String"), stringy));

	TElementCollapsibleGroup* group = new TElementCollapsibleGroup(TString("Group"));
	group->AddElement(new TElementTextEdit(TString("Group Edit"), TString("")));
	group->AddElement(new TElementTextEdit(TString("Group Edit 2"), TString("")));

	TElementCollapsibleGroup* group2 = new TElementCollapsibleGroup(TString("Group 2"));
	group2->AddElement(new TElementTextEdit(TString("Group Edit"), TString("")));
	group2->AddElement(new TElementTextEdit(TString("Group Edit2"), TString("")));

	group->AddElement(group2);

	m_mainGroup.AddElement(group);
}

















































































































































































































































































































































// Shows the gamma adjustment and the current gamma. Holding up or down changes the adjustment by 0.01 per
// frame, within -1 to 1. Also covers the screen with the gamma test texture. If that fails to load, it is not
// tried again.
void TConsoleDebugDisplayGamma::DrawDebugInfo(const TRectangle& rect, const TVector2& textExtent) // FUNCTION: SHH 0x10185820
{
	TVector2 offset(0.0f, 0.0f);
	static TString buf;

	TColor yellow(0xffffff00);
	TColor white(0xffffffff);
	TColor gray(0xff5f5f5f);

	TRndGammaRamp ramp;
	TRndDeviceManager::GetGammaRamp(ramp);

	buf.Set("Current gamma adjustment: %.2f", TRndDeviceManager::GetGammaAdjustment());
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *buf, offset, yellow, DBGALIGN_LEFT);

	m_windowRect = rect;

	offset.y += 256.0f;
	buf.Set("Current gamma: %.2f", ramp.GetGeneratedFromGamma());
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *buf, offset, white, DBGALIGN_LEFT);
	offset.y += 13.0f;
	IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, "(up/dn arrow to change)", offset, gray, DBGALIGN_LEFT);



	if (IEngine()->Input()->DebugKeyState(DIK_DOWN))
	{
		float gammaAdj = TRndDeviceManager::GetGammaAdjustment();
		gammaAdj -= 0.01f;
		if (gammaAdj < -1.0f) gammaAdj = -1.0f;

		TRndDeviceManager::SetGammaAdjustment(gammaAdj);
		IStandard->base.pIF->pDynamicParams->gamma = gammaAdj;
	}


	if (IEngine()->Input()->DebugKeyState(DIK_UP))
	{
		float gammaAdj = TRndDeviceManager::GetGammaAdjustment();
		gammaAdj += 0.01f;
		if (gammaAdj > 1.0f) gammaAdj = 1.0f;

		TRndDeviceManager::SetGammaAdjustment(gammaAdj);
		IStandard->base.pIF->pDynamicParams->gamma = gammaAdj;
	}
	m_windowRect = rect;


	{
		static bool s_TextureFailedToLoad = false;
		static TResource<TRndTexture> s_pTexture;

		if (s_pTexture.IsPtrValid())
		{
			TRndImm::SetMaterial(s_pTexture, 0xc, RND_FINALBLEND_ALPHA, RND_ALPHATEST_GREATER, 2.0f);

			TRndImmStreamAPI* pVtx = TRndImm::Begin(TRndScene::Get2DDebugList(), 1, 4, RND2DCOORD_HOMOGENOUS, 3);

			if (pVtx)
			{
				pVtx->SetPosition(-1.0f, -1.0f, 0.0f);
				pVtx->SetColor(TRGBA(1.0f, 1.0f, 1.0f, 1.0f));
				pVtx->SetUV(0.0f, 1.0f);
				pVtx->Next();

				pVtx->SetPosition(-1.0f, 1.0f, 0.0f);
				pVtx->SetColor(TRGBA(1.0f, 1.0f, 1.0f, 1.0f));
				pVtx->SetUV(0.0f, 0.0f);
				pVtx->Next();

				pVtx->SetPosition(1.0f, -1.0f, 0.0f);
				pVtx->SetColor(TRGBA(1.0f, 1.0f, 1.0f, 1.0f));
				pVtx->SetUV(1.0f, 1.0f);
				pVtx->Next();

				pVtx->SetPosition(1.0f, 1.0f, 0.0f);
				pVtx->SetColor(TRGBA(1.0f, 1.0f, 1.0f, 1.0f));
				pVtx->SetUV(1.0f, 0.0f);
				pVtx->Next();

				TRndImm::End();
			}
		}
		else if (!s_TextureFailedToLoad)
		{
			IEngine()->Res()->BeginDebugLock();

			TGameInfoManager* pGameInfoManager = TGameInfoManager::GetSingleton();

			IStandard->base.pIF->pRes->GetResource(s_pTexture, pGameInfoManager->m_GammaTexture.GetBufPtr(), 4);
			IStandard->base.pIF->Res()->Lock(s_pTexture.m_pResBase, 0);
			if (!s_pTexture.IsPtrValid())
				s_TextureFailedToLoad = true;

			IEngine()->Res()->EndDebugLock();
		}
	}
}
// Draws the red channel of the current gamma ramp as a graph inside the window.
void TConsoleDebugDisplayGamma::PostRender() // FUNCTION: SHH 0x101860b0
{
	TRndGammaRamp ramp;
	TRndDeviceManager::GetGammaRamp(ramp);
	TVector2 graphBotLeft;
	graphBotLeft.x = m_windowRect.x;
	graphBotLeft.y = m_windowRect.y + 230.0f;
	float graphWidth = 220.0f;
	float graphHeight = 200.0f;
	float xRatio = graphWidth / 128.0f;
	float yScale = graphHeight / 65535.0f;






	TRnd2DPrim::Line(graphBotLeft, TVector2(graphBotLeft.x + graphWidth, graphBotLeft.y), 1.0f, TColor(255, 155, 155, 155), 1.0f, true, TRndScene::Get2DDebugList(), RND2DCOORD_VIRTUAL);
	TRnd2DPrim::Line(graphBotLeft, TVector2(graphBotLeft.x, graphBotLeft.y - graphHeight), 1.0f, TColor(255, 155, 155, 155), 1.0f, true, TRndScene::Get2DDebugList(), RND2DCOORD_VIRTUAL);


	TVector2 prevPoint = graphBotLeft;


	for (int i = 0; i < 128; i++)
	{
		TVector2 thisPoint = graphBotLeft;
		thisPoint.x += graphWidth * (i / 128.0f);
		float value = ramp.m_red[i].m_base;
		thisPoint.y -= value * yScale;
		TRnd2DPrim::Line(prevPoint, thisPoint, 1.0f, TColor(255, 255, 255, 0), 1.0f, true, TRndScene::Get2DDebugList(), RND2DCOORD_VIRTUAL);
		prevPoint = thisPoint;
	}
}

// Saves the console variables to disk, and with them the chosen gamma.
void TConsoleDebugDisplayGamma::Hide() // FUNCTION: SHH 0x10186440 // Verify the console preference save slot.
{
	IStandard->base.pIF->lpConsole->SaveVariables();
}






































// Becomes the global instance. The menus are only built when the window is shown.
TConsoleDebugDisplaySound::TConsoleDebugDisplaySound() // FUNCTION: SHH 0x10186470
{
	m_pInstance = this;
	m_nSubMenuColumn = 0;
	m_pMainGroup = 0;
	m_pSoundGroup = 0;
	m_pHierarchyGroup = 0;
	m_pGeneralGroup = 0;
	m_pReverbListGroup = 0;
	m_pReverbGroup = 0;
	m_SoundHandle = 0;
	m_bShowMeters = false;
}

// Prints the audio memory use, and builds the menus if the sound hierarchy has any entries.
void TConsoleDebugDisplaySound::Show() // FUNCTION: SHH 0x10186570
{
	TSoundAPI::GetSingleton()->DisplayMemoryUsage();



	const StdAudio::StdAudioHierarchy& hierarchy = TSoundAPI::GetSingleton()->GetGlobalHierarchy();
	if (hierarchy.m_Children.Length() > 0)
		Init();
}

// Stops the preview sound and deletes the menus.
void TConsoleDebugDisplaySound::Hide() // FUNCTION: SHH 0x101865b0
{
	Shutdown();
}

// Draws the sound menus side by side. Left and Right pick the column that gets the keys, skipping empty ones.
void TConsoleDebugDisplaySound::DrawDebugInfo(const TRectangle& rcArea, const TVector2& vTextExtent) // FUNCTION: SHH 0x101865d0
{
	Init();

	int nNumColumns = m_ActiveGroups.Length();
	if (IEngine()->Input()->DebugKeyState(DIK_RIGHT) == 1 || IEngine()->Input()->DebugKeyState(DIK_NUMPAD6) == 1)
	{
		do
		{
			m_nSubMenuColumn++;
			if (m_nSubMenuColumn >= nNumColumns)
				m_nSubMenuColumn = 0;
		} while (m_ActiveGroups[m_nSubMenuColumn]->m_ElementList.Length() == 0);
	}
	if (IEngine()->Input()->DebugKeyState(DIK_LEFT) == 1 || IEngine()->Input()->DebugKeyState(DIK_NUMPAD4) == 1)
	{
		do
		{
			m_nSubMenuColumn--;
			if (m_nSubMenuColumn < 0)
				m_nSubMenuColumn = nNumColumns - 1;
		} while (m_ActiveGroups[m_nSubMenuColumn]->m_ElementList.Length() == 0);
	}

	float fTime = TGO::GetTotalElapsedGameTime();
	TSoundDebugTextElement::ms_UpKeyRepeater.Update(fTime);
	TSoundDebugTextElement::ms_DownKeyRepeater.Update(fTime);


	TVector2 vColumnOffset(0.0f, 0.0f);
	for (int nColumn = 0; nColumn < m_ActiveGroups.Length(); nColumn++)
	{
		TSoundDebugScrollableGroupElement* pGroup = m_ActiveGroups[nColumn];
		bool bIsActive = (m_nSubMenuColumn == nColumn);

		if (bIsActive)
			pGroup->ProcessInput();

		if (pGroup->m_nLineOffset > 0)
		{
			TVector2 vOffset = vColumnOffset;
			vOffset.y -= vTextExtent.y;
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *TString("   %d <more>", pGroup->m_nLineOffset), vOffset, TColor(255, 170, 221, 170), DBGALIGN_LEFT);
			vOffset.y += vTextExtent.y;
		}
		TVector2 vExtent = vColumnOffset;
		int nSkipLines = 0;
		int nProcessedLines = 0;
		int nMaxLines = 32;
		pGroup->Draw(bIsActive, vColumnOffset, vTextExtent, nSkipLines, nMaxLines, nProcessedLines, vExtent);
		if (pGroup->m_nExtraLines > 0)
		{
			TVector2 vOffset = vColumnOffset;
			vOffset.y += vExtent.y;
			IStandard->base.pIF->lpConsole->DrawDebugString(m_hDbgWnd, *TString("   %d <more>", pGroup->m_nExtraLines), vOffset, TColor(255, 170, 221, 170), DBGALIGN_LEFT);
			vOffset.y += vTextExtent.y;
		}
		vColumnOffset.x = vExtent.x + 20.0;
	}


	IAudioManager::GetSingleton()->DisplayDebugInfo();
}

// Builds the leftmost column (General, Preview, Reverb, VU Meter) and selects General, which opens that menu.
// The General column must exist by then.
void TConsoleDebugDisplaySound::InitMainMenu() // FUNCTION: SHH 0x10186c10
{
	m_pMainGroup = new TSoundDebugScrollableGroupElement();
	m_pMainGroup->AddElement(new TSoundDebugGeneralElement());
	m_pMainGroup->AddElement(new TSoundDebugPreviewElement());
	m_pMainGroup->AddElement(new TSoundDebugReverbElement());
	m_pMainGroup->AddElement(new TSoundDebugVUMeterElement());
	m_pMainGroup->OnIncrement();
}

// Deletes the leftmost column and its entries.
void TConsoleDebugDisplaySound::ShutdownMainMenu() // FUNCTION: SHH 0x10186e10
{
	delete m_pMainGroup;
	m_pMainGroup = 0;
}

// Builds the General column: volume settings, loaded sound configurations and the sounds now playing.
void TConsoleDebugDisplaySound::InitGeneralMenu() // FUNCTION: SHH 0x10186e60
{
	m_pGeneralGroup = new TSoundDebugScrollableGroupElement();
	m_pGeneralGroup->AddElement(new TSoundDebugSettingsElement("Settings:"));

	m_pGeneralGroup->AddElement(new TSoundDebugTextElement("---------------"));
	m_pGeneralGroup->AddElement(new TSoundDebugConfigurationsElement("Configurations:"));

	m_pGeneralGroup->AddElement(new TSoundDebugTextElement("---------------"));
	m_pGeneralGroup->AddElement(new TSoundDebugActiveSoundsElement("Playing sounds:"));
	m_pGeneralGroup->OnIncrement();
}

// Deletes the General column and its entries.
void TConsoleDebugDisplaySound::ShutdownGeneralMenu() // FUNCTION: SHH 0x101870e0
{
	delete m_pGeneralGroup;
	m_pGeneralGroup = 0;
}

// Shows the General column next to the main menu and moves the keys back to the main menu.
void TConsoleDebugDisplaySound::ActivateGeneralMenu() // FUNCTION: SHH 0x10187130
{
	m_ActiveGroups.Clear();
	m_ActiveGroups.Add(m_pMainGroup);
	m_ActiveGroups.Add(m_pGeneralGroup);
	m_nSubMenuColumn = 0;
}

// Builds the Preview columns: the sound folders as a sorted, expandable tree, and a list of cues that is filled
// when a folder is selected.
void TConsoleDebugDisplaySound::InitPreviewMenu() // FUNCTION: SHH 0x10187180
{
	m_pSoundGroup = new TSoundDebugScrollableGroupElement();
	m_pHierarchyGroup = new TSoundDebugScrollableGroupElement();
	const StdAudio::StdAudioHierarchy& hierarchy = TSoundAPI::GetSingleton()->GetGlobalHierarchy();
	AddHierarchy(m_pHierarchyGroup, &hierarchy);
	m_pHierarchyGroup->SortElements();

	m_pHierarchyGroup->OnIncrement();
}

// Deletes the folder and cue columns of the Preview menu.
void TConsoleDebugDisplaySound::ShutdownPreviewMenu() // FUNCTION: SHH 0x10187290
{
	delete m_pSoundGroup;
	m_pSoundGroup = 0;

	delete m_pHierarchyGroup;
	m_pHierarchyGroup = 0;
}

// Shows the folder and cue columns next to the main menu and moves the keys back to the main menu.
void TConsoleDebugDisplaySound::ActivatePreviewMenu() // FUNCTION: SHH 0x10187310
{
	m_ActiveGroups.Clear();
	m_ActiveGroups.Add(m_pMainGroup);
	m_ActiveGroups.Add(m_pHierarchyGroup);
	m_ActiveGroups.Add(m_pSoundGroup);
	m_nSubMenuColumn = 0;
}

// Does nothing: the VU meter has no menu column of its own.
void TConsoleDebugDisplaySound::InitVUMeterMenu() // FUNCTION: SHH 0x10187370
{
}


// Does nothing, as there is no VU meter menu to delete.
void TConsoleDebugDisplaySound::ShutdownVUMeterMenu() // FUNCTION: SHH 0x10187380
{
}

// Does nothing, so the columns of the menu shown before stay on screen next to the VU meters.
void TConsoleDebugDisplaySound::ActivateVUMeterMenu() // FUNCTION: SHH 0x10187390
{
}

// Fills the cue column with the sounds directly inside the given folder, sorted by name, and selects the first.
void TConsoleDebugDisplaySound::SetPreviewHierarchy(const StdAudio::StdAudioHierarchy* pHierarchy) // FUNCTION: SHH 0x101873a0
{
	m_pSoundGroup->DeleteElements();
	for (int i = 0, nChildren = pHierarchy->m_Children.Length(); i < nChildren; i++)
	{
		const StdAudio::StdAudioHierarchy& child = pHierarchy->m_Children.At(i);
		if (!child.m_bIsGroup)
			m_pSoundGroup->AddElement(new TSoundDebugCueElement(&child));
	}

	m_pSoundGroup->SortElements();
	m_pSoundGroup->OnIncrement();
	m_pSoundGroup->m_nLineOffset = 0;
}

// Adds an expandable entry for every sound folder below pHierarchy, with its subfolders. Cues are left out.
void TConsoleDebugDisplaySound::AddHierarchy(TConsoleDebugDisplaySound::TSoundDebugGroupElement* pGroup, const StdAudio::StdAudioHierarchy* pHierarchy) // FUNCTION: SHH 0x101874b0
{
	for (int i = 0, nChildren = pHierarchy->m_Children.Length(); i < nChildren; i++)
	{
		const StdAudio::StdAudioHierarchy& child = pHierarchy->m_Children.At(i);
		if (child.m_bIsGroup)
		{
			TSoundDebugHierarchyElement* pChildGroup = new TSoundDebugHierarchyElement(&child);
			AddHierarchy(pChildGroup, &child);
			pChildGroup->SortElements();
			pGroup->AddElement(pChildGroup);
		}
	}
}

// Plays a cue, after stopping the one played before it. The handle is kept so that StopSound can end it.
void TConsoleDebugDisplaySound::PreviewSound(const TString& strCueName) // FUNCTION: SHH 0x101875a0
{
	StopSound();
	unsigned int handle;

	if (TSoundAPI::GetSingleton()->Play(handle, TString(), strCueName, 0, true))
		m_SoundHandle = handle;
}

// Stops the cue that is being previewed, if any, and forgets its handle. ReleaseHandle does nothing.
void TConsoleDebugDisplaySound::StopSound() // FUNCTION: SHH 0x10187630
{
	if (m_SoundHandle)
	{
		TSoundAPI::GetSingleton()->StopSound(m_SoundHandle, 0);
		TSoundAPI::GetSingleton()->ReleaseHandle(m_SoundHandle);
		m_SoundHandle = 0;
	}
}

// Stops the previewed sound and deletes all menus. The next draw builds them again.
void TConsoleDebugDisplaySound::OnMapUnload() // FUNCTION: SHH 0x10187680 // Verify the sound and menu cleanup call sequence.
{
	StopSound();
	ShutdownMainMenu();
	ShutdownGeneralMenu();
	ShutdownPreviewMenu();
	ShutdownReverbMenu();
}


// Builds the Reverb columns: a sorted list of the available presets, and an entry that shows the current
// preset. The list stays empty if no presets are loaded.
void TConsoleDebugDisplaySound::InitReverbMenu() // FUNCTION: SHH 0x101876c0
{
	m_pReverbListGroup = new TSoundDebugScrollableGroupElement();
	m_pReverbGroup = new TSoundDebugScrollableGroupElement();


	const char** ppPresetNames = TSoundAPI::GetSingleton()->GetReverbPresetNameStrings();
	if (ppPresetNames)
	{

		const char** ppName = ppPresetNames;
		while (*ppName)
		{
			m_pReverbListGroup->AddElement(new TSoundDebugReverbPresetElement(*ppName));
			ppName++;
		}
	}

	m_pReverbGroup->AddElement(new TSoundDebugCurrentReverbPresetElement());

	m_pReverbListGroup->SortElements();
	m_pReverbListGroup->OnIncrement();
	m_pReverbGroup->OnIncrement();
}

// Deletes both columns of the Reverb menu.
void TConsoleDebugDisplaySound::ShutdownReverbMenu() // FUNCTION: SHH 0x101878b0
{
	delete m_pReverbListGroup;
	m_pReverbListGroup = 0;

	delete m_pReverbGroup;
	m_pReverbGroup = 0;
}

// Shows the preset list and the current preset next to the main menu, and moves the keys to the main menu.
void TConsoleDebugDisplaySound::ActivateReverbMenu() // FUNCTION: SHH 0x10187930
{
	m_ActiveGroups.Clear();
	m_ActiveGroups.Add(m_pMainGroup);
	m_ActiveGroups.Add(m_pReverbListGroup);
	m_ActiveGroups.Add(m_pReverbGroup);
	m_nSubMenuColumn = 0;
}

// Builds all menus unless they exist already. The main menu comes last, because it opens the General menu.
void TConsoleDebugDisplaySound::Init() // FUNCTION: SHH 0x10187990
{
	if (!m_pMainGroup)
	{

		TSoundDebugTextElement::ms_UpKeyRepeater.Reset();
		TSoundDebugTextElement::ms_DownKeyRepeater.Reset();
		InitReverbMenu();
		InitPreviewMenu();
		InitGeneralMenu();
		InitMainMenu();
	}
}

// Stops the previewed sound and deletes all menus, if they were built.
void TConsoleDebugDisplaySound::Shutdown() // FUNCTION: SHH 0x101879e0
{
	if (m_pMainGroup)
	{
		StopSound();

		ShutdownMainMenu();
		ShutdownGeneralMenu();
		ShutdownPreviewMenu();
		ShutdownReverbMenu();
	}
}





TConsoleDebugDisplaySound::TSoundDebugKeyRepeater TConsoleDebugDisplaySound::TSoundDebugTextElement::ms_UpKeyRepeater(DIK_UP, DIK_NUMPAD8);
TConsoleDebugDisplaySound::TSoundDebugKeyRepeater TConsoleDebugDisplaySound::TSoundDebugTextElement::ms_DownKeyRepeater(DIK_DOWN, DIK_NUMPAD2);
// Watches two keys that do the same thing, such as the up arrow and 8 on the number pad.
TConsoleDebugDisplaySound::TSoundDebugKeyRepeater::TSoundDebugKeyRepeater(unsigned int nKey, unsigned int nAlternateKey)
	: m_nKey(nKey), m_nAlternateKey(nAlternateKey) // FUNCTION: SHH 0x10187a20
{
	Reset();
}
// Forgets the current key press and repeat time.
void TConsoleDebugDisplaySound::TSoundDebugKeyRepeater::Reset() // FUNCTION: SHH 0x10187a50
{
	m_bKeyPress = false;
	m_fNextRepeatTime = 0.0f;
}
// Sets m_bKeyPress when a key goes down, then again after 0.5 seconds and about 16 times a second while held.
void TConsoleDebugDisplaySound::TSoundDebugKeyRepeater::Update(float fTime) // FUNCTION: SHH 0x10187a80
{
	m_bKeyPress = false;
	if (IEngine()->Input()->DebugKeyState(m_nKey) == 1 || IEngine()->Input()->DebugKeyState(m_nAlternateKey) == 1)
	{
		m_bKeyPress = true;
		m_fNextRepeatTime = fTime + 0.5f;
	}
	else if (IEngine()->Input()->DebugKeyState(m_nKey) || IEngine()->Input()->DebugKeyState(m_nAlternateKey))
	{
		if (fTime >= m_fNextRepeatTime)
		{
			m_bKeyPress = true;
			m_fNextRepeatTime = fTime + 0.06125f;
		}
	}
	else
		m_fNextRepeatTime = 0.0f;
}

// Starts as a plain, unselected line of text that belongs to no group.
TConsoleDebugDisplaySound::TSoundDebugTextElement::TSoundDebugTextElement(const char* lpszText)
	: m_Text(lpszText), m_pParentElement(0), m_bSelected(false), m_bIsCue(false) // FUNCTION: SHH 0x10187cc0
{
}
// Highlights the line. The direction the selection came from makes no difference here.
void TConsoleDebugDisplaySound::TSoundDebugTextElement::OnSelected(bool bFromAbove) // FUNCTION: SHH 0x10187d40
{
	m_bSelected = true;
}

// Removes the highlight.
void TConsoleDebugDisplaySound::TSoundDebugTextElement::OnDeselected() // FUNCTION: SHH 0x10187d60
{
	m_bSelected = false;
}

// Passes the request to scroll the selected line into view up to the group that contains it.
void TConsoleDebugDisplaySound::TSoundDebugTextElement::OnSelectedItemNotVisible(bool bIsAbove) // FUNCTION: SHH 0x10187d80 // Verify the parent notification slot.
{
	if (m_pParentElement)
		m_pParentElement->OnSelectedItemNotVisible(bIsAbove);
}

// Asks the parent group to move the selection when the up or down key was pressed.
void TConsoleDebugDisplaySound::TSoundDebugTextElement::ProcessInput() // FUNCTION: SHH 0x10187db0
{
	if (m_pParentElement)
	{
		if (ms_UpKeyRepeater.m_bKeyPress) m_pParentElement->OnDecrement();
		else if (ms_DownKeyRepeater.m_bKeyPress) m_pParentElement->OnIncrement();
	}
}

// Draws the line, unless it is scrolled off the top (nSkipLines) or there is no room left (nMaxLines). If the
// selected line is hidden, asks the group to scroll to it. Cues with an unknown name are tinted red. Updates
// the line counts and extends vDrawExtents.
void TConsoleDebugDisplaySound::TSoundDebugTextElement::Draw(bool bActive, const TVector2& vPosition, const TVector2& vTextExtents, int& nSkipLines, int& nMaxLines, int& nProcessedLines, TVector2& vDrawExtents) // FUNCTION: SHH 0x10187e10
{
	if (nSkipLines > 0)
	{
		if (m_bSelected)
			OnSelectedItemNotVisible(true);
		nSkipLines--;
	}
	else if (nMaxLines == 0)
	{
		if (m_bSelected)
			OnSelectedItemNotVisible(false);
	}
	else
	{
		TColor color;
		GetTextColor(color, bActive, m_bSelected);
		if (m_bIsCue && !TSoundAPI::GetSingleton()->IsValidCueName(m_Text))
		{
			color.r = 255;
			color.g >>= 1;
			color.b >>= 1;
		}
		TString fullText;
		fullText.Set("%s%s", *m_Prefix, *m_Text);
		IStandard->base.pIF->lpConsole->DrawDebugString(m_pInstance->m_hDbgWnd, *fullText, vPosition, color, DBGALIGN_LEFT);
		TVector2 vExtents = vPosition;
		vExtents.y += vTextExtents.y;
		vExtents.x += m_Text.Length() * vTextExtents.x;
		if (vExtents.x > vDrawExtents.x)
			vDrawExtents.x = vExtents.x;
		if (vExtents.y > vDrawExtents.y)
			vDrawExtents.y = vExtents.y;
		nMaxLines--;
	}
	nProcessedLines++;
}

// Picks the colour of a menu line: yellow or cyan in the active column, white or grey in the others. The first
// of each pair is for the selected line.
static void GetTextColor(TColor& color, bool bActive, bool bSelected) // FUNCTION: SHH 0x10188030 static GetTextColor
{
	if (bActive) { if (bSelected) color = TColor(255, 255, 255, 0); else color = TColor(255, 0, 255, 255); }
	else { if (bSelected) color = TColor(255, 255, 255, 255); else color = TColor(255, 160, 160, 160); }
}




// Creates the heading of a list. The lines below it come from GetList each time it is drawn.
TConsoleDebugDisplaySound::TSoundDebugListElement::TSoundDebugListElement(const char* lpszText)
	: TSoundDebugTextElement(lpszText) // FUNCTION: SHH 0x101880c0
{
}
// Draws the heading and, indented below it, the lines that GetList returns, as far as they fit.
void TConsoleDebugDisplaySound::TSoundDebugListElement::Draw(bool bActive, const TVector2& vPosition, const TVector2& vTextExtents, int& nSkipLines, int& nMaxLines, int& nProcessedLines, TVector2& vDrawExtents) // FUNCTION: SHH 0x101880f0
{
	TArray<TString> dList;
	GetList(dList);

	TSoundDebugTextElement::Draw(bActive, vPosition, vTextExtents, nSkipLines, nMaxLines, nProcessedLines, vDrawExtents);


	TVector2 vEntryPosition = vPosition;
	vEntryPosition.x += vTextExtents.x * 3.0f;
	for (int i = 0, nCount = dList.Length(); i < nCount; i++)
	{
		if (nSkipLines > 0)
			nSkipLines--;
		else if (nMaxLines > 0)
		{
			vEntryPosition.y += vTextExtents.y;
			const TString& entry = dList[i];
			IStandard->base.pIF->lpConsole->DrawDebugString(m_pInstance->m_hDbgWnd, *entry, vEntryPosition, TColor(255, 160, 160, 160), DBGALIGN_LEFT);



			TVector2 vEnd = vEntryPosition;
			vEnd.y += vTextExtents.y;
			vEnd.x += entry.Length() * vTextExtents.x;
			if (vEnd.x > vDrawExtents.x)
				vDrawExtents.x = vEnd.x;
			if (vEnd.y > vDrawExtents.y)
				vDrawExtents.y = vEnd.y;

			nMaxLines--;
		}

		nProcessedLines++;
	}
}



// Starts empty, with no entry selected. The group owns the entries added to it.
TConsoleDebugDisplaySound::TSoundDebugGroupElement::TSoundDebugGroupElement(const char* lpszText)
	: TSoundDebugTextElement(lpszText), m_nCurrentElement(-1) // FUNCTION: SHH 0x10188330
{
}
// Deletes the entries that were added to the group.
TConsoleDebugDisplaySound::TSoundDebugGroupElement::~TSoundDebugGroupElement() // FUNCTION: SHH 0x101883a0
{
	DeleteElements();
}

// Selects the next entry. After the last one, deselects everything and lets the parent group move on.
void TConsoleDebugDisplaySound::TSoundDebugGroupElement::OnIncrement() // FUNCTION: SHH 0x10188430
{
	if (m_nCurrentElement >= 0)
		m_ElementList[m_nCurrentElement]->OnDeselected();


	if (m_nCurrentElement < m_ElementList.Length() - 1)
		m_nCurrentElement++;

	else

		m_nCurrentElement = -1;
	if (m_nCurrentElement >= 0)
		m_ElementList[m_nCurrentElement]->OnSelected(true);
	else if (m_pParentElement)
		m_pParentElement->OnIncrement();
}
// Selects the previous entry. Before the first one, deselects everything and lets the parent group move on.
void TConsoleDebugDisplaySound::TSoundDebugGroupElement::OnDecrement() // FUNCTION: SHH 0x10188510
{
	if (m_nCurrentElement >= 0)
		m_ElementList[m_nCurrentElement]->OnDeselected();


	if (m_nCurrentElement < 0)
		m_nCurrentElement = m_ElementList.Length() - 1;
	else if (m_nCurrentElement > 0)
		m_nCurrentElement--;
	else
		m_nCurrentElement = -1;

	if (m_nCurrentElement >= 0)
		m_ElementList[m_nCurrentElement]->OnSelected(false);
	else if (m_pParentElement)
		m_pParentElement->OnDecrement();
}

// Passes the keys on to the selected entry, if there is one.
void TConsoleDebugDisplaySound::TSoundDebugGroupElement::ProcessInput() // FUNCTION: SHH 0x10188600
{

	if (m_nCurrentElement >= 0)
		m_ElementList[m_nCurrentElement]->ProcessInput();
}

// Draws the entries below each other, moving down by the lines each one really used.
void TConsoleDebugDisplaySound::TSoundDebugGroupElement::Draw(bool bActive, const TVector2& vPosition, const TVector2& vTextExtents, int& nSkipLines, int& nMaxLines, int& nProcessedLines, TVector2& vDrawExtents) // FUNCTION: SHH 0x10188650
{


	TVector2 vChildPosition = vPosition;

	for (int i = 0, nCount = m_ElementList.Length(); i < nCount; i++)
	{
		TSoundDebugTextElement* pElement = m_ElementList.At(i);
		int nPrevMaxLines = nMaxLines;
		pElement->Draw(bActive, vChildPosition, vTextExtents, nSkipLines, nMaxLines, nProcessedLines, vDrawExtents);
		int nLinesUsed = nPrevMaxLines - nMaxLines;
		if (nLinesUsed > 0)
			vChildPosition.y += nLinesUsed * vTextExtents.y;
	}
}
// Adds an entry at the end. The group takes ownership and deletes it later.
void TConsoleDebugDisplaySound::TSoundDebugGroupElement::AddElement(TConsoleDebugDisplaySound::TSoundDebugTextElement* pElement) // FUNCTION: SHH 0x10188730
{
	pElement->m_pParentElement = this;
	m_ElementList.Add(pElement);
}

// Deletes all entries and clears the selection.
void TConsoleDebugDisplaySound::TSoundDebugGroupElement::DeleteElements() // FUNCTION: SHH 0x10188760
{
	ClearAndDelete(m_ElementList);
	m_nCurrentElement = -1;
}

// Sort callback that orders menu entries by their text.
int CompareSoundDebugTextElements(TConsoleDebugDisplaySound::TSoundDebugTextElement* const* ppElement1, TConsoleDebugDisplaySound::TSoundDebugTextElement* const* ppElement2) // FUNCTION: SHH 0x10188790
{
	if ((*ppElement1)->m_Text < (*ppElement2)->m_Text)
		return -1;
	if ((*ppElement1)->m_Text > (*ppElement2)->m_Text)
		return 1;
	return 0;
}


// Sorts the entries by their text. The selection index is not adjusted, so call this before anything is
// selected.
void TConsoleDebugDisplaySound::TSoundDebugGroupElement::SortElements() // FUNCTION: SHH 0x101887e0
{
	m_ElementList.Sort(CompareSoundDebugTextElements);
}

// Creates a menu column without a heading, scrolled to the top.
TConsoleDebugDisplaySound::TSoundDebugScrollableGroupElement::TSoundDebugScrollableGroupElement()
	: TSoundDebugGroupElement(0), m_nLineOffset(0), m_nProcessedLines(0), m_nMaxProcessableLines(0),
	  m_nSkipLines(0), m_nExtraLines(0) // FUNCTION: SHH 0x10188800
{
}
// Selects the next entry, and goes back to the first one after the last.
void TConsoleDebugDisplaySound::TSoundDebugScrollableGroupElement::OnIncrement() // FUNCTION: SHH 0x10188860
{

	int nElements = m_ElementList.Length();
	if (nElements > 0)
	{
		if (m_nCurrentElement < 0 || m_nCurrentElement == nElements - 1)
		{
			if (m_nCurrentElement >= 0 && m_ElementList[m_nCurrentElement]->m_bSelected)


				m_ElementList[m_nCurrentElement]->OnDeselected();
			m_nCurrentElement = 0;





			if (!m_ElementList[m_nCurrentElement]->m_bSelected)
				m_ElementList[m_nCurrentElement]->OnSelected(true);
		}


		else
			TSoundDebugGroupElement::OnIncrement();
	}
}
// Selects the previous entry, and goes on to the last one from the first.
void TConsoleDebugDisplaySound::TSoundDebugScrollableGroupElement::OnDecrement() // FUNCTION: SHH 0x10188970
{

	int nElements = m_ElementList.Length();
	if (nElements > 0)
	{
		if (m_nCurrentElement < 0 || m_nCurrentElement == 0)
		{
			if (m_nCurrentElement >= 0 && m_ElementList[m_nCurrentElement]->m_bSelected)


				m_ElementList[m_nCurrentElement]->OnDeselected();
			m_nCurrentElement = nElements - 1;


			if (!m_ElementList[m_nCurrentElement]->m_bSelected)



				m_ElementList[m_nCurrentElement]->OnSelected(false);
		}


		else
			TSoundDebugGroupElement::OnDecrement();
	}
}

// Scrolls towards the hidden selected line, by a third of the lines from it to the visible part (at least one).
void TConsoleDebugDisplaySound::TSoundDebugScrollableGroupElement::OnSelectedItemNotVisible(bool bIsAbove) // FUNCTION: SHH 0x10188a80
{


	if (bIsAbove)
	{
		int nScrollLines = m_nSkipLines / 3;
		if (nScrollLines <= 0)
			nScrollLines = 1;
		m_nLineOffset -= nScrollLines;
	}
	else
	{
		int nScrollLines = (m_nProcessedLines - m_nMaxProcessableLines) / 3;
		if (nScrollLines <= 0)
			nScrollLines = 1;
		m_nLineOffset += nScrollLines;
	}
}
// Draws the column from its own scroll position and counts the lines that no longer fit below (m_nExtraLines).
void TConsoleDebugDisplaySound::TSoundDebugScrollableGroupElement::Draw(bool bActive, const TVector2& vPosition, const TVector2& vTextExtents, int& nSkipLines, int& nMaxLines, int& nProcessedLines, TVector2& vDrawExtents) // FUNCTION: SHH 0x10188b00
{

	m_nSkipLines = m_nLineOffset;
	m_nProcessedLines = 0;
	m_nMaxProcessableLines = m_nLineOffset + nMaxLines;
	m_nExtraLines = 0;
	TSoundDebugGroupElement::Draw(bActive, vPosition, vTextExtents, m_nSkipLines, nMaxLines, m_nProcessedLines, vDrawExtents);

	m_nExtraLines = m_nProcessedLines - m_nMaxProcessableLines;
}
// Creates a closed group. Its prefix stays blank until it has an entry to show.
TConsoleDebugDisplaySound::TSoundDebugCollapsibleGroupElement::TSoundDebugCollapsibleGroupElement(const char* lpszName)
	: TSoundDebugGroupElement(lpszName), m_bExpanded(false) // FUNCTION: SHH 0x10188b80
{
	m_Prefix = " ";
}
// Moves the selection up. From the first entry it goes to the group's own heading.
void TConsoleDebugDisplaySound::TSoundDebugCollapsibleGroupElement::OnDecrement() // FUNCTION: SHH 0x10188bf0
{
	if (m_nCurrentElement == 0)
	{

		m_ElementList[0]->OnDeselected();
		m_nCurrentElement = -1;
		TSoundDebugTextElement::OnSelected(false);
	}
	else
		TSoundDebugGroupElement::OnDecrement();
}

// Selects the heading, or the last entry when the group is open and the selection comes from below.
void TConsoleDebugDisplaySound::TSoundDebugCollapsibleGroupElement::OnSelected(bool bFromAbove) // FUNCTION: SHH 0x10188c50
{
	if (bFromAbove || !m_bExpanded)
		TSoundDebugTextElement::OnSelected(bFromAbove);
	else
	{
		m_nCurrentElement = m_ElementList.Length() - 1;
		m_ElementList[m_nCurrentElement]->OnSelected(false);
	}
}

// On the heading, Space opens or closes the group; Down enters an open one. Else keys go to the selected entry.
void TConsoleDebugDisplaySound::TSoundDebugCollapsibleGroupElement::ProcessInput() // FUNCTION: SHH 0x10188cd0
{
	if (m_bSelected)
	{
		if (IEngine()->Input()->DebugKeyState(DIK_SPACE) == 1 && m_ElementList.Length() > 0)
		{
			m_bExpanded = !m_bExpanded;
			if (m_bExpanded)
				m_Prefix = "-";
			else
				m_Prefix = "+";
		}

		if (ms_DownKeyRepeater.m_bKeyPress)
		{
			if (m_bExpanded)
			{
				TSoundDebugTextElement::OnDeselected();
				m_nCurrentElement = 0;
				m_ElementList[m_nCurrentElement]->OnSelected(true);
			}
			else if (m_pParentElement)
				m_pParentElement->OnIncrement();
		}
		else
			TSoundDebugTextElement::ProcessInput();
	}
	else if (m_nCurrentElement >= 0)
		m_ElementList[m_nCurrentElement]->ProcessInput();
}






// Draws the heading and, if the group is open, its entries indented by two characters.
void TConsoleDebugDisplaySound::TSoundDebugCollapsibleGroupElement::Draw(bool bActive, const TVector2& vPosition, const TVector2& vTextExtents, int& nSkipLines, int& nMaxLines, int& nProcessedLines, TVector2& vDrawExtents) // FUNCTION: SHH 0x10188e60
{




	TVector2 vChildPosition = vPosition;
	int nOldMaxLines = nMaxLines;
	TSoundDebugTextElement::Draw(bActive, vChildPosition, vTextExtents, nSkipLines, nMaxLines, nProcessedLines, vDrawExtents);

	if (nMaxLines < nOldMaxLines)
		vChildPosition.y += vTextExtents.y;

	if (m_bExpanded)
	{
		vChildPosition.x += vTextExtents.x * 2.0f;
		TSoundDebugGroupElement::Draw(bActive, vChildPosition, vTextExtents, nSkipLines, nMaxLines, nProcessedLines, vDrawExtents);
	}
}
// Adds an entry. The first one changes the prefix to "+", which shows that the group can be opened.
void TConsoleDebugDisplaySound::TSoundDebugCollapsibleGroupElement::AddElement(TSoundDebugTextElement* pElement) // FUNCTION: SHH 0x10188f30
{

	if (m_ElementList.Length() == 0)
		m_Prefix = "+";
	TSoundDebugGroupElement::AddElement(pElement);
}

// Creates the "General" entry and at once shows the General menu, if the sound display exists.
TConsoleDebugDisplaySound::TSoundDebugGeneralElement::TSoundDebugGeneralElement() : TSoundDebugTextElement("General") // FUNCTION: SHH 0x10188f70
{
	if (m_pInstance)
		m_pInstance->ActivateGeneralMenu();
}

// Highlights the entry and shows the General menu.
void TConsoleDebugDisplaySound::TSoundDebugGeneralElement::OnSelected(bool bFromAbove) // FUNCTION: SHH 0x10188fe0 // Verify the base selection and menu activation.
{
	TSoundDebugTextElement::OnSelected(bFromAbove);
	if (m_pInstance)
		m_pInstance->ActivateGeneralMenu();
}


// Creates the "Preview" entry of the main menu.
TConsoleDebugDisplaySound::TSoundDebugPreviewElement::TSoundDebugPreviewElement()
	: TSoundDebugTextElement("Preview") // FUNCTION: SHH 0x10189010
{
}
// Highlights the entry, shows the Preview menu and turns the VU meters off.
void TConsoleDebugDisplaySound::TSoundDebugPreviewElement::OnSelected(bool bFromAbove) // FUNCTION: SHH 0x10189040 // Verify menu activation and meter visibility.
{
	TSoundDebugTextElement::OnSelected(bFromAbove);
	if (m_pInstance)
	{
		m_pInstance->ActivatePreviewMenu();
		m_bShowMeters = false;
	}
}


// Creates the "VU Meter" entry of the main menu.
TConsoleDebugDisplaySound::TSoundDebugVUMeterElement::TSoundDebugVUMeterElement()
	: TSoundDebugTextElement("VU Meter") // FUNCTION: SHH 0x10189080
{
}

// Draws a labelled quarter-circle meter. The needle goes from left to right as volume rises from 0 to 1.
void TConsoleDebugDisplaySound::TSoundDebugVUMeterElement::DrawVU(float x, float y, const TRGBA& backgroundColor, const TRGBA& lineColor, float volume, const TString& label) // FUNCTION: SHH 0x101890b0
{
	TArray<TVector2> points;
	points.SetLength(6, TVector2());
	points[0].Set(x, y);
	float dSin, dCos;
	MSinCos(3.14159265f * 1.25f, &dSin, &dCos);
	points[1].Set(x + dCos * 50.0f, y + dSin * 50.0f);
	MSinCos(3.14159265f * 1.375f, &dSin, &dCos);
	points[2].Set(x + dCos * 50.0f, y + dSin * 50.0f);
	MSinCos(3.14159265f * 1.5f, &dSin, &dCos);
	points[3].Set(x + dCos * 50.0f, y + dSin * 50.0f);
	MSinCos(3.14159265f * 1.625f, &dSin, &dCos);
	points[4].Set(x + dCos * 50.0f, y + dSin * 50.0f);
	MSinCos(3.14159265f * 1.75f, &dSin, &dCos);
	points[5].Set(x + dCos * 50.0f, y + dSin * 50.0f);
	TRnd2DPrim::Polygon(points, TColor(backgroundColor), 0.0f, false, -1, RND2DCOORD_ABSOLUTE);
	TRnd2DPrim::LineList(points, CONTEXTPRIM_LINELOOP, TColor(lineColor), 0.0f, 1.0f, false, -1, RND2DCOORD_ABSOLUTE);
	MSinCos(volume * (3.14159265f * 0.5f) + (3.14159265f * 1.25f), &dSin, &dCos);
	TRnd2DPrim::Line(TVector2(x, y), TVector2(x + dCos * 45.0f, y + dSin * 45.0f), 2.0f, TColor(lineColor), 0.0f, false, -1, RND2DCOORD_ABSOLUTE);
	TRndFont::DebugText(x, y + 10.0, *label, g_colorWhite, 0.5f);
}


// Draws a filled ellipse with the given half width and half height, in absolute screen coordinates. The outline
// has four times lineSegsTimes4 points.
void TConsoleDebugDisplaySound::TSoundDebugVUMeterElement::DrawFullCircle(const TVector2& center, float width, float height, int lineSegsTimes4, const TRGBA& color) // FUNCTION: SHH 0x10189650
{
	TArray<TVector2> points;
	points.SetLength(lineSegsTimes4 * 4, TVector2());

	for (int i = 0; i < lineSegsTimes4 * 4; i++)
	{
		float fSin, fCos;
		MSinCos(i / (lineSegsTimes4 * 4.0f) * 6.2831853f, &fSin, &fCos);
		points[i].Set(center.x + fCos * width, center.y + fSin * height);
	}
	TRnd2DPrim::Polygon(points, TColor(color), 0.0f, false, -1, RND2DCOORD_ABSOLUTE);
}





// Draws a meter for each of the six 5.1 channels, scaled from -96 to +6 dB, with a lamp that turns bright red
// when the channel clips. Nothing in this file fills m_PeakMeterData, so the needles stay at the left and the
// lamps stay dark.
void TConsoleDebugDisplaySound::TSoundDebugVUMeterElement::DrawLevels() // FUNCTION: SHH 0x101897c0
{
	TVector2 leftPos(590.0f, 160.0f);
	TVector2 rightPos(1140.0f, 160.0f);
	TVector2 centerPos(865.0f, 160.0f);
	TVector2 lfePos(865.0f, 500.0f);
	TVector2 leftSPos(590.0f, 560.0f);
	TVector2 rightSPos(1140.0f, 560.0f);
	TVector2 peakOffset(30.0f, -5.0f);


	float fRMSDecibels = log10(m_PeakMeterData.fRMSPeakLevels[0]) * 10.0;
	if (fRMSDecibels < -96.0)
		fRMSDecibels = -96.0f;
	fRMSDecibels += 96.0;
	fRMSDecibels /= 102.0;
	DrawVU(leftPos.x, leftPos.y, g_colorWhite, g_colorRed, fRMSDecibels, "L");
	DrawFullCircle(leftPos + peakOffset, 6.0f, 6.0f, 4, g_colorBlack);
	if (m_PeakMeterData.fClippingRatio[0] > 0.0)
		DrawFullCircle(leftPos + peakOffset, 5.0f, 5.0f, 4, g_colorRed);
	else
		DrawFullCircle(leftPos + peakOffset, 5.0f, 5.0f, 4, TRGBA(1.0f, 0.5f, 0.0f, 0.0f));


	fRMSDecibels = log10(m_PeakMeterData.fRMSPeakLevels[1]) * 10.0;
	if (fRMSDecibels < -96.0)
		fRMSDecibels = -96.0f;
	fRMSDecibels += 96.0;
	fRMSDecibels /= 102.0;
	DrawVU(rightPos.x, rightPos.y, g_colorWhite, g_colorRed, fRMSDecibels, "R");
	DrawFullCircle(rightPos + peakOffset, 6.0f, 6.0f, 4, g_colorBlack);
	if (m_PeakMeterData.fClippingRatio[1] > 0.0)
		DrawFullCircle(rightPos + peakOffset, 5.0f, 5.0f, 4, g_colorRed);
	else
		DrawFullCircle(rightPos + peakOffset, 5.0f, 5.0f, 4, TRGBA(1.0f, 0.5f, 0.0f, 0.0f));


	fRMSDecibels = log10(m_PeakMeterData.fRMSPeakLevels[2]) * 10.0;
	if (fRMSDecibels < -96.0)
		fRMSDecibels = -96.0f;
	fRMSDecibels += 96.0;
	fRMSDecibels /= 102.0;
	DrawVU(centerPos.x, centerPos.y, g_colorWhite, g_colorRed, fRMSDecibels, "C");
	DrawFullCircle(centerPos + peakOffset, 6.0f, 6.0f, 4, g_colorBlack);
	if (m_PeakMeterData.fClippingRatio[2] > 0.0)
		DrawFullCircle(centerPos + peakOffset, 5.0f, 5.0f, 4, g_colorRed);
	else
		DrawFullCircle(centerPos + peakOffset, 5.0f, 5.0f, 4, TRGBA(1.0f, 0.5f, 0.0f, 0.0f));


	fRMSDecibels = log10(m_PeakMeterData.fRMSPeakLevels[3]) * 10.0;
	if (fRMSDecibels < -96.0)
		fRMSDecibels = -96.0f;
	fRMSDecibels += 96.0;
	fRMSDecibels /= 102.0;
	DrawVU(lfePos.x, lfePos.y, g_colorWhite, g_colorRed, fRMSDecibels, "LFE");
	DrawFullCircle(lfePos + peakOffset, 6.0f, 6.0f, 4, g_colorBlack);
	if (m_PeakMeterData.fClippingRatio[3] > 0.0)
		DrawFullCircle(lfePos + peakOffset, 5.0f, 5.0f, 4, g_colorRed);
	else
		DrawFullCircle(lfePos + peakOffset, 5.0f, 5.0f, 4, TRGBA(1.0f, 0.5f, 0.0f, 0.0f));


	fRMSDecibels = log10(m_PeakMeterData.fRMSPeakLevels[4]) * 10.0;
	if (fRMSDecibels < -96.0)
		fRMSDecibels = -96.0f;
	fRMSDecibels += 96.0;
	fRMSDecibels /= 102.0;
	DrawVU(leftSPos.x, leftSPos.y, g_colorWhite, g_colorRed, fRMSDecibels, "Ls");
	DrawFullCircle(leftSPos + peakOffset, 6.0f, 6.0f, 4, g_colorBlack);
	if (m_PeakMeterData.fClippingRatio[4] > 0.0)
		DrawFullCircle(leftSPos + peakOffset, 5.0f, 5.0f, 4, g_colorRed);
	else
		DrawFullCircle(leftSPos + peakOffset, 5.0f, 5.0f, 4, TRGBA(1.0f, 0.5f, 0.0f, 0.0f));


	fRMSDecibels = log10(m_PeakMeterData.fRMSPeakLevels[5]) * 10.0;
	if (fRMSDecibels < -96.0)
		fRMSDecibels = -96.0f;
	fRMSDecibels += 96.0;
	fRMSDecibels /= 102.0;
	DrawVU(rightSPos.x, rightSPos.y, g_colorWhite, g_colorRed, fRMSDecibels, "Rs");
	DrawFullCircle(rightSPos + peakOffset, 6.0f, 6.0f, 4, g_colorBlack);
	if (m_PeakMeterData.fClippingRatio[5] > 0.0)
		DrawFullCircle(rightSPos + peakOffset, 5.0f, 5.0f, 4, g_colorRed);
	else
		DrawFullCircle(rightSPos + peakOffset, 5.0f, 5.0f, 4, TRGBA(1.0f, 0.5f, 0.0f, 0.0f));
}

// Draws the menu entry, and also the VU meters while they are switched on.
void TConsoleDebugDisplaySound::TSoundDebugVUMeterElement::Draw(bool bActive, const TVector2& vPosition, const TVector2& vTextExtents, int& nSkipLines, int& nMaxLines, int& nProcessedLines, TVector2& vDrawExtents) // FUNCTION: SHH 0x1018a970
{
	TSoundDebugTextElement::Draw(bActive, vPosition, vTextExtents, nSkipLines, nMaxLines, nProcessedLines, vDrawExtents);
	if (m_pInstance && m_bShowMeters == true)
		DrawLevels();
}



// Highlights the entry and switches the VU meters on. They stay on until the Preview entry is selected.
void TConsoleDebugDisplaySound::TSoundDebugVUMeterElement::OnSelected(bool bFromAbove) // FUNCTION: SHH 0x1018a9d0 // Verify menu activation and meter visibility.
{
	TSoundDebugTextElement::OnSelected(bFromAbove);
	if (m_pInstance)
	{
		m_pInstance->ActivateVUMeterMenu();
		m_bShowMeters = true;
	}
}




// Creates the "Reverb" entry of the main menu.
TConsoleDebugDisplaySound::TSoundDebugReverbElement::TSoundDebugReverbElement()
	: TSoundDebugTextElement("Reverb") // FUNCTION: SHH 0x1018aa10
{
}
// Highlights the entry and shows the Reverb menu.
void TConsoleDebugDisplaySound::TSoundDebugReverbElement::OnSelected(bool bFromAbove) // FUNCTION: SHH 0x1018aa40 // Verify the base selection and menu activation.
{
	TSoundDebugTextElement::OnSelected(bFromAbove);
	if (m_pInstance)
		m_pInstance->ActivateReverbMenu();
}



// Creates an expandable entry for a sound folder, labelled with the folder's name. The folder is not copied.
TConsoleDebugDisplaySound::TSoundDebugHierarchyElement::TSoundDebugHierarchyElement(const StdAudio::StdAudioHierarchy* pHierarchy)
	: TSoundDebugCollapsibleGroupElement(*pHierarchy->m_Name), m_pHierarchy(pHierarchy) // FUNCTION: SHH 0x1018aa70
{
}
// Moves the selection up. When it reaches this folder's heading, lists the folder's own cues again.
void TConsoleDebugDisplaySound::TSoundDebugHierarchyElement::OnDecrement() // FUNCTION: SHH 0x1018aab0 // Verify the hierarchy preview selection after decrementing.
{
	TSoundDebugCollapsibleGroupElement::OnDecrement();
	if (m_nCurrentElement < 0 && m_pInstance)
		m_pInstance->SetPreviewHierarchy(m_pHierarchy);
}




// Selects the folder or, when it is open and entered from below, its last subfolder. Lists the folder's cues in
// the next column if the heading itself is selected.
void TConsoleDebugDisplaySound::TSoundDebugHierarchyElement::OnSelected(bool bFromAbove) // FUNCTION: SHH 0x1018aaf0
{

	TSoundDebugCollapsibleGroupElement::OnSelected(bFromAbove);

	if (m_nCurrentElement < 0 && m_pInstance)


		m_pInstance->SetPreviewHierarchy(m_pHierarchy);

}


// Creates an entry for a sound cue. Marking it as a cue makes an unknown cue name show up in red.
TConsoleDebugDisplaySound::TSoundDebugCueElement::TSoundDebugCueElement(const StdAudio::StdAudioHierarchy* pHierarchy)
	: TSoundDebugTextElement(*pHierarchy->m_Name), m_pHierarchy(pHierarchy) // FUNCTION: SHH 0x1018ab30
{
	m_bIsCue = true;
}
// Plays the cue when Space is pressed, and lets the up and down keys move the selection.
void TConsoleDebugDisplaySound::TSoundDebugCueElement::ProcessInput() // FUNCTION: SHH 0x1018ab70
{
	if (IEngine()->Input()->DebugKeyState(DIK_SPACE) == 1 &&

		m_pInstance)
		m_pInstance->PreviewSound(m_pHierarchy->m_Name);


	TSoundDebugTextElement::ProcessInput();
}


// Creates an entry for one reverb preset, labelled with the preset's name.
TConsoleDebugDisplaySound::TSoundDebugReverbPresetElement::TSoundDebugReverbPresetElement(const char* lpszName)
	: TSoundDebugTextElement(lpszName) // FUNCTION: SHH 0x1018ac10
{
}
// Switches the game to this reverb preset when Space is pressed. Up and down move the selection.
void TConsoleDebugDisplaySound::TSoundDebugReverbPresetElement::ProcessInput() // FUNCTION: SHH 0x1018ac40
{

	if (IEngine()->Input()->DebugKeyState(DIK_SPACE) == 1 &&
		m_pInstance)
		TSoundAPI::GetSingleton()->SetReverbPreset(TIDString(m_Text));

	TSoundDebugTextElement::ProcessInput();
}



// Creates the "Current Preset:" line. Its text is filled in each time it is drawn.
TConsoleDebugDisplaySound::TSoundDebugCurrentReverbPresetElement::TSoundDebugCurrentReverbPresetElement()
	: TSoundDebugTextElement("") // FUNCTION: SHH 0x1018ad20
{
	m_Prefix = "Current Preset: ";
}
// Draws the name of the reverb preset in use, or "<none>" if there is none.
void TConsoleDebugDisplaySound::TSoundDebugCurrentReverbPresetElement::Draw(bool bActive, const TVector2& vPosition, const TVector2& vTextExtents, int& nSkipLines, int& nMaxLines, int& nProcessedLines, TVector2& vDrawExtents) // FUNCTION: SHH 0x1018ad90
{
	int nPreset = TSoundAPI::GetSingleton()->GetReverbPreset();
	if (nPreset >= 0)
		m_Text = TSoundAPI::GetSingleton()->GetReverbPresetName(nPreset);
	else
		m_Text = "<none>";

	TSoundDebugTextElement::Draw(bActive, vPosition, vTextExtents, nSkipLines, nMaxLines, nProcessedLines, vDrawExtents);
}


// Creates the heading of the list of volume settings.
TConsoleDebugDisplaySound::TSoundDebugSettingsElement::TSoundDebugSettingsElement(const char* lpszName)
	: TSoundDebugListElement(lpszName) // FUNCTION: SHH 0x1018ae10
{
}
// Lists the master, effects, music and dialogue volumes.
void TConsoleDebugDisplaySound::TSoundDebugSettingsElement::GetList(TArray<TString>& dList) const // FUNCTION: SHH 0x1018ae40
{
	dList.Add(TString("MasterVolume: %.2f", IStandard->base.pIF->pDynamicParams->soundVolume));
	dList.Add(TString("SFX Volume: %.2f", IStandard->base.pIF->pDynamicParams->soundVolumeFX));
	dList.Add(TString("Music Volume: %.2f", IStandard->base.pIF->pDynamicParams->soundVolumeMusic));
	dList.Add(TString("Dialogue Volume: %.2f", IStandard->base.pIF->pDynamicParams->soundVolumeVoice));
}



// Creates the heading of the list of sound configurations.
TConsoleDebugDisplaySound::TSoundDebugConfigurationsElement::TSoundDebugConfigurationsElement(const char* lpszName)
	: TSoundDebugListElement(lpszName) // FUNCTION: SHH 0x1018afd0
{
}
// Lists the names of the audio configurations that the sound system has loaded.
void TConsoleDebugDisplaySound::TSoundDebugConfigurationsElement::GetList(TArray<TString>& dList) const // FUNCTION: SHH 0x1018b000
{
	TSoundAPI::GetSingleton()->Debug_QueryConfigurations(dList);
}



// Creates the heading of the list of playing sounds.
TConsoleDebugDisplaySound::TSoundDebugActiveSoundsElement::TSoundDebugActiveSoundsElement(const char* lpszName)
	: TSoundDebugListElement(lpszName) // FUNCTION: SHH 0x1018b020
{
}



// Explicit template instances
struct TShowInfo;
struct TScriptTimer;
struct TCharTypeRecord;
struct TNetworkInfo;
struct TTriggerInfo;

struct IObject;
struct TTimer;
struct TProfiler;
struct IStreamedCinematicManager;
struct IPickup;
struct TAIActionBase;
struct TRectangle;
struct TColor;
struct TAIDebugMsg;
struct TRTTI;
struct TScriptDef;
struct TFXParticleTemplate;
struct TVector2;
struct TAI;
struct TFXHandle;
namespace scripting { struct TStyle; }
namespace scripting { struct TScriptState; }
struct TCharacterProfile;
struct TAIPlanStep;
struct TAIWMFact;
struct TProfRecord;
struct TFXHandleRecord;
// Lists the cues that the sound system is playing now.
void TConsoleDebugDisplaySound::TSoundDebugActiveSoundsElement::GetList(TArray<TString>& dList) const // FUNCTION: SHH 0x1018b050
{
	TSoundAPI::GetSingleton()->Debug_QueryActiveSounds(dList);
}

































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































#include "GameCharState.h"


















#include "../GScriptCore/Scripting.h"
#include "AIBrain.h"
#include "../GMesh/GMAnimMesh.h"
#include "AIPathFinder.h"
#include "Slayer\standard\StdBitField.h"

// FUNCTION: SHH 0x1019afc0 ??0?$TArray@M@@QAE@XZ
// FUNCTION: SHH 0x1019b040 ?SetLength@?$TArray@PAUIObject@@@@QAEXHABQAUIObject@@@Z
// FUNCTION: SHH 0x1019b140 ?Sort@?$TArray@PAUIObject@@@@QAEXP6AHPBQAUIObject@@0@Z@Z
// FUNCTION: SHH 0x1019b170 ??0?$TArray@PAUTTimer@@@@QAE@XZ
// FUNCTION: SHH 0x1019b1f0 ??1?$TArray@PAUTTimer@@@@UAE@XZ
// FUNCTION: SHH 0x1019b2e0 ?OnHeapSwitch@?$TArray@PAUTTimer@@@@UAEXXZ
// FUNCTION: SHH 0x1019b320 ?OnHeapReset@?$TArray@PAUTTimer@@@@UAEXXZ
// FUNCTION: SHH 0x1019b3e0 ?Clear@?$TArray@H@@QAEXXZ
// FUNCTION: SHH 0x1019b460 ??1?$TArray@PAUTProfiler@@@@UAE@XZ
// FUNCTION: SHH 0x1019b550 ?Clear@?$TArray@PAUTProfiler@@@@QAEXXZ
// FUNCTION: SHH 0x1019b5d0 ?OnHeapSwitch@?$TArray@PAUTProfiler@@@@UAEXXZ
// FUNCTION: SHH 0x1019b610 ?OnHeapReset@?$TArray@PAUTProfiler@@@@UAEXXZ
// FUNCTION: SHH 0x1019b760 ?Add@?$TArray@PAUTProfiler@@@@QAEHABQAUTProfiler@@@Z
// FUNCTION: SHH 0x1019bb50 ??0?$TArray@PAUIStreamedCinematicManager@@@@QAE@XZ
// FUNCTION: SHH 0x1019bf90 ??0?$TArray@PAUIPickup@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1019c060 ??1?$TArray@PAUIPickup@@@@UAE@XZ
// FUNCTION: SHH 0x1019c150 ?OnHeapSwitch@?$TArray@PAUIPickup@@@@UAEXXZ
// FUNCTION: SHH 0x1019c190 ?OnHeapReset@?$TArray@PAUIPickup@@@@UAEXXZ
// FUNCTION: SHH 0x1019c250 ??0?$TArray@PAUTAIActionBase@@@@QAE@XZ
// FUNCTION: SHH 0x1019c2d0 ??1?$TArray@PAUTAIActionBase@@@@UAE@XZ
// FUNCTION: SHH 0x1019c3c0 ?OnHeapSwitch@?$TArray@PAUTAIActionBase@@@@UAEXXZ
// FUNCTION: SHH 0x1019c400 ?OnHeapReset@?$TArray@PAUTAIActionBase@@@@UAEXXZ
// FUNCTION: SHH 0x1019c4c0 ?Add@?$TArray@PAUTAIActionBase@@@@QAEHABQAUTAIActionBase@@@Z
// FUNCTION: SHH 0x1019c620 ??0?$TArray@UTRectangle@@@@QAE@XZ
// FUNCTION: SHH 0x1019c6a0 ??1?$TArray@UTRectangle@@@@UAE@XZ
// FUNCTION: SHH 0x1019c7b0 ?Clear@?$TArray@UTRectangle@@@@QAEXXZ
// FUNCTION: SHH 0x1019c850 ?OnHeapSwitch@?$TArray@UTRectangle@@@@UAEXXZ
// FUNCTION: SHH 0x1019c890 ?OnHeapReset@?$TArray@UTRectangle@@@@UAEXXZ
// FUNCTION: SHH 0x1019c970 ?Add@?$TArray@UTRectangle@@@@QAEHABUTRectangle@@@Z
// FUNCTION: SHH 0x1019cb70 ??0?$TArray@UTColor@@@@QAE@XZ
// FUNCTION: SHH 0x1019cd60 ?OnHeapSwitch@?$TArray@UTColor@@@@UAEXXZ
// FUNCTION: SHH 0x1019d9c0 ??0?$TArray@PAUTEntry@TFunctionProfiler@@@@QAE@XZ
// FUNCTION: SHH 0x1019da40 ?Clear@?$TArray@PAUTEntry@TFunctionProfiler@@@@QAEXXZ
// FUNCTION: SHH 0x1019f920 ??0?$TArray@PAUTAIDebugMsg@@@@QAE@XZ
// FUNCTION: SHH 0x1019f9a0 ??1?$TArray@PAUTAIDebugMsg@@@@UAE@XZ
// FUNCTION: SHH 0x1019fa90 ?OnHeapSwitch@?$TArray@PAUTAIDebugMsg@@@@UAEXXZ
// FUNCTION: SHH 0x1019fad0 ?OnHeapReset@?$TArray@PAUTAIDebugMsg@@@@UAEXXZ
// FUNCTION: SHH 0x1019fb90 ?Add@?$TArray@PAUTAIDebugMsg@@@@QAEHABQAUTAIDebugMsg@@@Z
// FUNCTION: SHH 0x1019fd60 ??$rtti_cast@UICharacterManager@@@@YAPAUICharacterManager@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x1019fdd0 ??1?$TArray@PAUTScriptDef@@@@UAE@XZ
// FUNCTION: SHH 0x1019fec0 ?OnHeapSwitch@?$TArray@PAUTScriptDef@@@@UAEXXZ
// FUNCTION: SHH 0x1019ff00 ?OnHeapReset@?$TArray@PAUTScriptDef@@@@UAEXXZ
// FUNCTION: SHH 0x1019ffc0 ?Add@?$TArray@PAUTScriptDef@@@@QAEHABQAUTScriptDef@@@Z
// FUNCTION: SHH 0x101a0200 ??0?$TArray@PAUTFXParticleTemplate@@@@QAE@XZ
// FUNCTION: SHH 0x101a0280 ??1?$TArray@PAUTFXParticleTemplate@@@@UAE@XZ
// FUNCTION: SHH 0x101a0370 ?OnHeapSwitch@?$TArray@PAUTFXParticleTemplate@@@@UAEXXZ
// FUNCTION: SHH 0x101a03b0 ?OnHeapReset@?$TArray@PAUTFXParticleTemplate@@@@UAEXXZ
// FUNCTION: SHH 0x101a0470 ?Add@?$TArray@PAUTFXParticleTemplate@@@@QAEHABQAUTFXParticleTemplate@@@Z
// FUNCTION: SHH 0x101a05d0 ??0?$TArray@PBUTStatisticsNode@TStatisticsManager@@@@QAE@XZ
// FUNCTION: SHH 0x101a0650 ?Clear@?$TArray@PBUTStatisticsNode@TStatisticsManager@@@@QAEXXZ
// FUNCTION: SHH 0x101a06d0 ?OnHeapSwitch@?$TArray@PBUTStatisticsNode@TStatisticsManager@@@@UAEXXZ
// FUNCTION: SHH 0x101a0710 ?OnHeapReset@?$TArray@PBUTStatisticsNode@TStatisticsManager@@@@UAEXXZ
// FUNCTION: SHH 0x101a07d0 ?Add@?$TArray@PBUTStatisticsNode@TStatisticsManager@@@@QAEHABQBUTStatisticsNode@TStatisticsManager@@@Z
// FUNCTION: SHH 0x101a0930 ??0?$TArray@UStreamingStatusAttributes@@@@QAE@XZ
// FUNCTION: SHH 0x101a09b0 ??1?$TArray@UStreamingStatusAttributes@@@@UAE@XZ
// FUNCTION: SHH 0x101a0ac0 ?OnHeapSwitch@?$TArray@UStreamingStatusAttributes@@@@UAEXXZ
// FUNCTION: SHH 0x101a0b00 ?OnHeapReset@?$TArray@UStreamingStatusAttributes@@@@UAEXXZ
// FUNCTION: SHH 0x101a0db0 ??0?$TArray@UTVector2@@@@QAE@XZ
// FUNCTION: SHH 0x101a0f20 ?OnHeapSwitch@?$TArray@UTVector2@@@@UAEXXZ
// FUNCTION: SHH 0x101a1020 ?SetLength@?$TArray@UTVector2@@@@QAEXHABUTVector2@@@Z
// FUNCTION: SHH 0x101a1140 ??_E?$TArray@PAUTTimer@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101a1180 ??_G?$TArray@PAUTProfiler@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101a1240 ??_E?$TArray@PAUIPickup@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101a1280 ??_G?$TArray@PAUTAIActionBase@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101a12c0 ??_E?$TArray@UTRectangle@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101a1870 ??_G?$TArray@PAUTAIDebugMsg@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101a18b0 ??_G?$TArray@PAUTScriptDef@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101a18f0 ??_E?$TArray@PAUTFXParticleTemplate@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101a1970 ??1?$TArray@PBUTStatisticsNode@TStatisticsManager@@@@UAE@XZ
// FUNCTION: SHH 0x101a1a60 ??_E?$TArray@UStreamingStatusAttributes@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101a1ae0 ?Sort@?$TArray@PAUIObject@@@@QAEXHHP6AHPBQAUIObject@@0@Z@Z
// FUNCTION: SHH 0x101a1bf0 ?At@?$TArray@PAUTTimer@@@@QAEAAPAUTTimer@@H@Z
// FUNCTION: SHH 0x101a1dd0 ?At@?$TArray@PAUTAI@@@@QBEABQAUTAI@@H@Z
// FUNCTION: SHH 0x101a1ec0 ?At@?$TArray@PAUTProfiler@@@@QAEAAPAUTProfiler@@H@Z
// FUNCTION: SHH 0x101a1fb0 ?Expand@?$TArray@PAUTProfiler@@@@AAEXH@Z
// FUNCTION: SHH 0x101a2050 ?MoveToNewBuffer@?$TArray@PAUTProfiler@@@@AAEXXZ
// FUNCTION: SHH 0x101a2100 ??$Add@PBQAUTProfiler@@@?$TArray@PAUTProfiler@@@@QAEXPBQAUTProfiler@@0@Z
// FUNCTION: SHH 0x101a2230 ?At@?$TArray@PAUTFXHandle@@@@QBEABQAUTFXHandle@@H@Z
// FUNCTION: SHH 0x101a2410 ?At@?$TArray@PAUTStyle@scripting@@@@QAEAAPAUTStyle@scripting@@H@Z
// FUNCTION: SHH 0x101a2500 ?At@?$TArray@PAUTScriptState@scripting@@@@QBEABQAUTScriptState@scripting@@H@Z
// FUNCTION: SHH 0x101a2830 ?At@?$TArray@PAUTCharacterProfile@@@@QBEABQAUTCharacterProfile@@H@Z
// FUNCTION: SHH 0x101a2ba0 ?At@?$TArray@PAUTAIPlanStep@@@@QAEAAPAUTAIPlanStep@@H@Z
// FUNCTION: SHH 0x101a2c90 ?Expand@?$TArray@PAUTAIActionBase@@@@AAEXH@Z
// FUNCTION: SHH 0x101a2d30 ?MoveToNewBuffer@?$TArray@PAUTAIActionBase@@@@AAEXXZ
// FUNCTION: SHH 0x101a2de0 ?At@?$TArray@PAUTAIWMFact@@@@QBEABQAUTAIWMFact@@H@Z
// FUNCTION: SHH 0x101a2fc0 ?At@?$TArray@UTRectangle@@@@QAEAAUTRectangle@@H@Z
// FUNCTION: SHH 0x101a30b0 ?Expand@?$TArray@UTRectangle@@@@AAEXH@Z
// FUNCTION: SHH 0x101a3150 ?MoveToNewBuffer@?$TArray@UTRectangle@@@@AAEXXZ
// FUNCTION: SHH 0x101a31d0 ?At@?$TArray@UTColor@@@@QAEAAUTColor@@H@Z
// FUNCTION: SHH 0x101a32c0 ?Expand@?$TArray@UTColor@@@@AAEXH@Z
// FUNCTION: SHH 0x101a51e0 ?At@?$TArray@UStdAudioHierarchy@StdAudio@@@@QBEABUStdAudioHierarchy@StdAudio@@H@Z
// FUNCTION: SHH 0x101a5ff0 ?At@?$TArray@PAUTAIDebugMsg@@@@QAEAAPAUTAIDebugMsg@@H@Z
// FUNCTION: SHH 0x101a60e0 ?Expand@?$TArray@PAUTAIDebugMsg@@@@AAEXH@Z
// FUNCTION: SHH 0x101a6180 ?MoveToNewBuffer@?$TArray@PAUTAIDebugMsg@@@@AAEXXZ
// FUNCTION: SHH 0x101a6230 ?At@?$TArray@PAUTScriptDef@@@@QAEAAPAUTScriptDef@@H@Z
// FUNCTION: SHH 0x101a6320 ?Expand@?$TArray@PAUTScriptDef@@@@AAEXH@Z
// FUNCTION: SHH 0x101a63c0 ?MoveToNewBuffer@?$TArray@PAUTScriptDef@@@@AAEXXZ
// FUNCTION: SHH 0x101a6470 ?At@?$TArray@PAUTFXParticleTemplate@@@@QAEAAPAUTFXParticleTemplate@@H@Z
// FUNCTION: SHH 0x101a6560 ?Expand@?$TArray@PAUTFXParticleTemplate@@@@AAEXH@Z
// FUNCTION: SHH 0x101a6600 ?MoveToNewBuffer@?$TArray@PAUTFXParticleTemplate@@@@AAEXXZ
// FUNCTION: SHH 0x101a66b0 ?At@?$TArray@PBUTStatisticsNode@TStatisticsManager@@@@QAEAAPBUTStatisticsNode@TStatisticsManager@@H@Z
// FUNCTION: SHH 0x101a67a0 ?Expand@?$TArray@PBUTStatisticsNode@TStatisticsManager@@@@AAEXH@Z
// FUNCTION: SHH 0x101a6840 ?MoveToNewBuffer@?$TArray@PBUTStatisticsNode@TStatisticsManager@@@@AAEXXZ
// FUNCTION: SHH 0x101a68f0 ?At@?$TArray@UStreamingStatusAttributes@@@@QAEAAUStreamingStatusAttributes@@H@Z
// FUNCTION: SHH 0x101a69e0 ?At@?$TArray@UTVector2@@@@QAEAAUTVector2@@H@Z
// FUNCTION: SHH 0x101a6bb0 ?Expand@?$TArray@UTVector2@@@@AAEXH@Z
// FUNCTION: SHH 0x101a6de0 ?SetAllocLength@?$TArray@PAUTProfiler@@@@QAEXH@Z
// FUNCTION: SHH 0x101a6f90 ?Allocate@?$TArray@PAUTProfiler@@@@CAPAPAUTProfiler@@H@Z
// FUNCTION: SHH 0x101a6fe0 ??$Add@PBQAUIPickup@@@?$TArray@PAUIPickup@@@@QAEXPBQAUIPickup@@0@Z
// FUNCTION: SHH 0x101a7020 ?SetAllocLength@?$TArray@PAUTAIActionBase@@@@QAEXH@Z
// FUNCTION: SHH 0x101a71d0 ?Allocate@?$TArray@PAUTAIActionBase@@@@CAPAPAUTAIActionBase@@H@Z
// FUNCTION: SHH 0x101a7220 ?SetAllocLength@?$TArray@UTRectangle@@@@QAEXH@Z
// FUNCTION: SHH 0x101a7380 ?Allocate@?$TArray@UTRectangle@@@@CAPAUTRectangle@@H@Z
// FUNCTION: SHH 0x101a7640 ?Allocate@?$TArray@UTColor@@@@CAPAUTColor@@H@Z
// FUNCTION: SHH 0x101a92c0 ?SetAllocLength@?$TArray@PAUTAIDebugMsg@@@@QAEXH@Z
// FUNCTION: SHH 0x101a9470 ?Allocate@?$TArray@PAUTAIDebugMsg@@@@CAPAPAUTAIDebugMsg@@H@Z
// FUNCTION: SHH 0x101a94c0 ?SetAllocLength@?$TArray@PAUTScriptDef@@@@QAEXH@Z
// FUNCTION: SHH 0x101a9670 ?Allocate@?$TArray@PAUTScriptDef@@@@CAPAPAUTScriptDef@@H@Z
// FUNCTION: SHH 0x101a96c0 ?SetAllocLength@?$TArray@PAUTFXParticleTemplate@@@@QAEXH@Z
// FUNCTION: SHH 0x101a9870 ?Allocate@?$TArray@PAUTFXParticleTemplate@@@@CAPAPAUTFXParticleTemplate@@H@Z
// FUNCTION: SHH 0x101a98c0 ?SetAllocLength@?$TArray@PBUTStatisticsNode@TStatisticsManager@@@@QAEXH@Z
// FUNCTION: SHH 0x101a9a70 ?Allocate@?$TArray@PBUTStatisticsNode@TStatisticsManager@@@@CAPAPBUTStatisticsNode@TStatisticsManager@@H@Z
// FUNCTION: SHH 0x101a9d20 ?Erase@?$TArray@PAUTProfiler@@@@QAEXPAPAUTProfiler@@0@Z
// FUNCTION: SHH 0x101a9e00 ?Add@?$TArray@PAUIPickup@@@@QAEHABQAUIPickup@@@Z
// FUNCTION: SHH 0x101a9f60 ?SetAllocLength@?$TArray@PAUIPickup@@@@QAEXH@Z
// FUNCTION: SHH 0x101aa110 ?Erase@?$TArray@PAUTAIActionBase@@@@QAEXPAPAUTAIActionBase@@0@Z
// FUNCTION: SHH 0x101aa1f0 ?Erase@?$TArray@UTRectangle@@@@QAEXPAUTRectangle@@0@Z
// FUNCTION: SHH 0x101ab250 ?Erase@?$TArray@PAUTAIDebugMsg@@@@QAEXPAPAUTAIDebugMsg@@0@Z
// FUNCTION: SHH 0x101ab330 ?Erase@?$TArray@PAUTScriptDef@@@@QAEXPAPAUTScriptDef@@0@Z
// FUNCTION: SHH 0x101ab410 ?Erase@?$TArray@PAUTFXParticleTemplate@@@@QAEXPAPAUTFXParticleTemplate@@0@Z
// FUNCTION: SHH 0x101ab4f0 ?Erase@?$TArray@PBUTStatisticsNode@TStatisticsManager@@@@QAEXPAPBUTStatisticsNode@TStatisticsManager@@0@Z
// FUNCTION: SHH 0x101ab5d0 ?Allocate@?$TArray@UTVector2@@@@CAPAUTVector2@@H@Z
// FUNCTION: SHH 0x101ab620 ?Erase@?$TArray@PAUIPickup@@@@QAEXPAPAUIPickup@@0@Z
// FUNCTION: SHH 0x101ab700 ?Expand@?$TArray@PAUIPickup@@@@AAEXH@Z
// FUNCTION: SHH 0x101ab7a0 ?Allocate@?$TArray@PAUIPickup@@@@CAPAPAUIPickup@@H@Z
// FUNCTION: SHH 0x101ab7f0 ?MoveToNewBuffer@?$TArray@PAUIPickup@@@@AAEXXZ
// FUNCTION: SHH 0x101a1930 ??_E?$TArray@PBUTStatisticsNode@TStatisticsManager@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1019edc0 ??0?$TArray@UTProfRecord@@@@QAE@XZ
// FUNCTION: SHH 0x1019ee40 ?Clear@?$TArray@UTProfRecord@@@@QAEXXZ
// FUNCTION: SHH 0x1019eee0 ?OnHeapSwitch@?$TArray@UTProfRecord@@@@UAEXXZ
// FUNCTION: SHH 0x1019ef20 ?OnHeapReset@?$TArray@UTProfRecord@@@@UAEXXZ
// FUNCTION: SHH 0x1019f000 ?Add@?$TArray@UTProfRecord@@@@QAEHABUTProfRecord@@@Z
// FUNCTION: SHH 0x1019f160 ?Sort@?$TArray@UTProfRecord@@@@QAEXP6AHPBUTProfRecord@@0@Z@Z
// FUNCTION: SHH 0x1019f530 ??0?$TArray@UTFXHandleRecord@@@@QAE@XZ
// FUNCTION: SHH 0x1019f5b0 ?Clear@?$TArray@UTFXHandleRecord@@@@QAEXXZ
// FUNCTION: SHH 0x1019f650 ?OnHeapSwitch@?$TArray@UTFXHandleRecord@@@@UAEXXZ
// FUNCTION: SHH 0x1019f690 ?OnHeapReset@?$TArray@UTFXHandleRecord@@@@UAEXXZ
// FUNCTION: SHH 0x1019f770 ?Add@?$TArray@UTFXHandleRecord@@@@QAEHABUTFXHandleRecord@@@Z
// FUNCTION: SHH 0x1019f8f0 ?Sort@?$TArray@UTFXHandleRecord@@@@QAEXP6AHPBUTFXHandleRecord@@0@Z@Z
// FUNCTION: SHH 0x101a14c0 ??1?$TArray@UTProfRecord@@@@UAE@XZ
// FUNCTION: SHH 0x101a1760 ??1?$TArray@UTFXHandleRecord@@@@UAE@XZ
// FUNCTION: SHH 0x101a5670 ?At@?$TArray@UTProfRecord@@@@QAEAAUTProfRecord@@H@Z
// FUNCTION: SHH 0x101a5760 ?Sort@?$TArray@UTProfRecord@@@@QAEXHHP6AHPBUTProfRecord@@0@Z@Z
// FUNCTION: SHH 0x101a5870 ?Expand@?$TArray@UTProfRecord@@@@AAEXH@Z
// FUNCTION: SHH 0x101a5910 ?MoveToNewBuffer@?$TArray@UTProfRecord@@@@AAEXXZ
// FUNCTION: SHH 0x101a5c60 ?At@?$TArray@UTFXHandleRecord@@@@QAEAAUTFXHandleRecord@@H@Z
// FUNCTION: SHH 0x101a5d50 ?Sort@?$TArray@UTFXHandleRecord@@@@QAEXHHP6AHPBUTFXHandleRecord@@0@Z@Z
// FUNCTION: SHH 0x101a5e60 ?Expand@?$TArray@UTFXHandleRecord@@@@AAEXH@Z
// FUNCTION: SHH 0x101a5f00 ?MoveToNewBuffer@?$TArray@UTFXHandleRecord@@@@AAEXXZ
// FUNCTION: SHH 0x101a8b20 ?SetAllocLength@?$TArray@UTProfRecord@@@@QAEXH@Z
// FUNCTION: SHH 0x101a8d50 ?Allocate@?$TArray@UTProfRecord@@@@CAPAUTProfRecord@@H@Z
// FUNCTION: SHH 0x101a9020 ?SetAllocLength@?$TArray@UTFXHandleRecord@@@@QAEXH@Z
// FUNCTION: SHH 0x101a9270 ?Allocate@?$TArray@UTFXHandleRecord@@@@CAPAUTFXHandleRecord@@H@Z
// FUNCTION: SHH 0x101aaf40 ?Erase@?$TArray@UTProfRecord@@@@QAEXPAUTProfRecord@@0@Z
// FUNCTION: SHH 0x101ab140 ?Erase@?$TArray@UTFXHandleRecord@@@@QAEXPAUTFXHandleRecord@@0@Z
// FUNCTION: SHH 0x101a1480 ??_E?$TArray@UTProfRecord@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101a1720 ??_E?$TArray@UTFXHandleRecord@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1019b6d0 ?Add@?$TArray@PAUTProfiler@@@@QAEXABU1@@Z
// FUNCTION: SHH 0x101a2a10 ?Add@?$TArray@PAUIPickup@@@@QAEXABU1@@Z
// FUNCTION: SHH 0x1019cbf0 ??1?$TArray@UTColor@@@@UAE@XZ
// FUNCTION: SHH 0x1019cce0 ?Clear@?$TArray@UTColor@@@@QAEXXZ
// FUNCTION: SHH 0x1019cda0 ?OnHeapReset@?$TArray@UTColor@@@@UAEXXZ
// FUNCTION: SHH 0x1019ce60 ?Add@?$TArray@UTColor@@@@QAEHABUTColor@@@Z
// FUNCTION: SHH 0x1019cfe0 ??0?$TArray@PAUTBoneUpdatesPerCharacter@TConsoleDebugDisplayBoneUpdateInfo@@@@QAE@XZ
// FUNCTION: SHH 0x1019d060 ??1?$TArray@PAUTBoneUpdatesPerCharacter@TConsoleDebugDisplayBoneUpdateInfo@@@@UAE@XZ
// FUNCTION: SHH 0x1019d150 ?OnHeapSwitch@?$TArray@PAUTBoneUpdatesPerCharacter@TConsoleDebugDisplayBoneUpdateInfo@@@@UAEXXZ
// FUNCTION: SHH 0x1019d190 ?OnHeapReset@?$TArray@PAUTBoneUpdatesPerCharacter@TConsoleDebugDisplayBoneUpdateInfo@@@@UAEXXZ
// FUNCTION: SHH 0x1019d250 ?Add@?$TArray@PAUTBoneUpdatesPerCharacter@TConsoleDebugDisplayBoneUpdateInfo@@@@QAEHABQAUTBoneUpdatesPerCharacter@TConsoleDebugDisplayBoneUpdateInfo@@@Z
// FUNCTION: SHH 0x1019d3b0 ?Remove@?$TArray@UTNetworkInfo@@@@QAE_NH@Z
// FUNCTION: SHH 0x1019d420 ?Reset@?$TArray@UTTriggerInfo@@@@QAEXXZ
// FUNCTION: SHH 0x1019d500 ?Remove@?$TArray@UTTriggerInfo@@@@QAE_NH@Z
// FUNCTION: SHH 0x1019d570 ?Add@?$TArray@UTObject@TConsoleDebugDisplaySpawner@@@@QAEHABUTObject@TConsoleDebugDisplaySpawner@@@Z
// FUNCTION: SHH 0x1019d6d0 ?Remove@?$TArray@UTObject@TConsoleDebugDisplaySpawner@@@@QAE_NH@Z
// FUNCTION: SHH 0x1019d740 ?Clear@?$TArray@UTDamageInfo@TConsoleDebugDisplayDamage@@@@QAEXXZ
// FUNCTION: SHH 0x1019d7e0 ?Add@?$TArray@UTDamageInfo@TConsoleDebugDisplayDamage@@@@QAEHABUTDamageInfo@TConsoleDebugDisplayDamage@@@Z
// FUNCTION: SHH 0x1019d950 ?Remove@?$TArray@UTDamageInfo@TConsoleDebugDisplayDamage@@@@QAE_NH@Z
// FUNCTION: SHH 0x1019dac0 ?Clear@?$TArray@UTShowInfo@@@@QAEXXZ
// FUNCTION: SHH 0x1019db60 ?Add@?$TArray@UTShowInfo@@@@QAEHABUTShowInfo@@@Z
// FUNCTION: SHH 0x1019dcb0 ?Sort@?$TArray@UTShowInfo@@@@QAEXP6AHPBUTShowInfo@@0@Z@Z
// FUNCTION: SHH 0x1019dce0 ??0?$TArray@PAUTElement@TInteractiveConsoleDisplay@@@@QAE@XZ
// FUNCTION: SHH 0x1019dd60 ??1?$TArray@PAUTElement@TInteractiveConsoleDisplay@@@@UAE@XZ
// FUNCTION: SHH 0x1019de50 ?Reset@?$TArray@PAUTElement@TInteractiveConsoleDisplay@@@@QAEXXZ
// FUNCTION: SHH 0x1019df00 ?OnHeapSwitch@?$TArray@PAUTElement@TInteractiveConsoleDisplay@@@@UAEXXZ
// FUNCTION: SHH 0x1019df40 ?OnHeapReset@?$TArray@PAUTElement@TInteractiveConsoleDisplay@@@@UAEXXZ
// FUNCTION: SHH 0x1019e000 ?Add@?$TArray@PAUTElement@TInteractiveConsoleDisplay@@@@QAEHABQAUTElement@TInteractiveConsoleDisplay@@@Z
// FUNCTION: SHH 0x1019e160 ??0?$TArray@PAUTSoundDebugTextElement@TConsoleDebugDisplaySound@@@@QAE@XZ
// FUNCTION: SHH 0x1019e1e0 ??1?$TArray@PAUTSoundDebugTextElement@TConsoleDebugDisplaySound@@@@UAE@XZ
// FUNCTION: SHH 0x1019e2d0 ?OnHeapSwitch@?$TArray@PAUTSoundDebugTextElement@TConsoleDebugDisplaySound@@@@UAEXXZ
// FUNCTION: SHH 0x1019e310 ?OnHeapReset@?$TArray@PAUTSoundDebugTextElement@TConsoleDebugDisplaySound@@@@UAEXXZ
// FUNCTION: SHH 0x1019e3d0 ?Add@?$TArray@PAUTSoundDebugTextElement@TConsoleDebugDisplaySound@@@@QAEHABQAUTSoundDebugTextElement@TConsoleDebugDisplaySound@@@Z
// FUNCTION: SHH 0x1019e530 ?Sort@?$TArray@PAUTSoundDebugTextElement@TConsoleDebugDisplaySound@@@@QAEXP6AHPBQAUTSoundDebugTextElement@TConsoleDebugDisplaySound@@0@Z@Z
// FUNCTION: SHH 0x1019e560 ??0?$TArray@PAUTSoundDebugScrollableGroupElement@TConsoleDebugDisplaySound@@@@QAE@XZ
// FUNCTION: SHH 0x1019e5e0 ??1?$TArray@PAUTSoundDebugScrollableGroupElement@TConsoleDebugDisplaySound@@@@UAE@XZ
// FUNCTION: SHH 0x1019e6d0 ?Clear@?$TArray@PAUTSoundDebugScrollableGroupElement@TConsoleDebugDisplaySound@@@@QAEXXZ
// FUNCTION: SHH 0x1019e750 ?OnHeapSwitch@?$TArray@PAUTSoundDebugScrollableGroupElement@TConsoleDebugDisplaySound@@@@UAEXXZ
// FUNCTION: SHH 0x1019e790 ?OnHeapReset@?$TArray@PAUTSoundDebugScrollableGroupElement@TConsoleDebugDisplaySound@@@@UAEXXZ
// FUNCTION: SHH 0x1019e850 ?Add@?$TArray@PAUTSoundDebugScrollableGroupElement@TConsoleDebugDisplaySound@@@@QAEHABQAUTSoundDebugScrollableGroupElement@TConsoleDebugDisplaySound@@@Z
// FUNCTION: SHH 0x1019e9b0 ??1?$TArray@UTScriptTimer@@@@UAE@XZ
// FUNCTION: SHH 0x1019eac0 ?OnHeapSwitch@?$TArray@UTScriptTimer@@@@UAEXXZ
// FUNCTION: SHH 0x1019eb00 ?OnHeapReset@?$TArray@UTScriptTimer@@@@UAEXXZ
// FUNCTION: SHH 0x1019ebe0 ?Add@?$TArray@UTScriptTimer@@@@QAEHABUTScriptTimer@@@Z
// FUNCTION: SHH 0x1019ed90 ?Sort@?$TArray@UTScriptTimer@@@@QAEXP6AHPBUTScriptTimer@@0@Z@Z
// FUNCTION: SHH 0x1019f190 ??0?$TArray@UTCharTypeRecord@@@@QAE@XZ
// FUNCTION: SHH 0x1019f210 ?Clear@?$TArray@UTCharTypeRecord@@@@QAEXXZ
// FUNCTION: SHH 0x1019f2b0 ?OnHeapSwitch@?$TArray@UTCharTypeRecord@@@@UAEXXZ
// FUNCTION: SHH 0x1019f2f0 ?OnHeapReset@?$TArray@UTCharTypeRecord@@@@UAEXXZ
// FUNCTION: SHH 0x1019f3d0 ?Add@?$TArray@UTCharTypeRecord@@@@QAEHABUTCharTypeRecord@@@Z
// FUNCTION: SHH 0x101a0120 ??$rtti_cast@UTConsoleDebugDisplayRenderTime@@@@YAPAUTConsoleDebugDisplayRenderTime@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x101a0190 ??$rtti_cast@UTConsoleDebugDisplayTickTime@@@@YAPAUTConsoleDebugDisplayTickTime@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x101a0cf0 ??$ClearAndDelete@U?$TArray@PAUTSoundDebugTextElement@TConsoleDebugDisplaySound@@@@@@YAXAAU?$TArray@PAUTSoundDebugTextElement@TConsoleDebugDisplaySound@@@@@Z
// FUNCTION: SHH 0x101a0e30 ??1?$TArray@UTVector2@@@@UAE@XZ
// FUNCTION: SHH 0x101a0f60 ?OnHeapReset@?$TArray@UTVector2@@@@UAEXXZ
// FUNCTION: SHH 0x101a1610 ??1?$TArray@UTCharTypeRecord@@@@UAE@XZ
// FUNCTION: SHH 0x101a3360 ?MoveToNewBuffer@?$TArray@UTColor@@@@AAEXXZ
// FUNCTION: SHH 0x101a3410 ?At@?$TArray@PAUTBoneUpdatesPerCharacter@TConsoleDebugDisplayBoneUpdateInfo@@@@QAEAAPAUTBoneUpdatesPerCharacter@TConsoleDebugDisplayBoneUpdateInfo@@H@Z
// FUNCTION: SHH 0x101a3500 ?Expand@?$TArray@PAUTBoneUpdatesPerCharacter@TConsoleDebugDisplayBoneUpdateInfo@@@@AAEXH@Z
// FUNCTION: SHH 0x101a35a0 ?MoveToNewBuffer@?$TArray@PAUTBoneUpdatesPerCharacter@TConsoleDebugDisplayBoneUpdateInfo@@@@AAEXXZ
// FUNCTION: SHH 0x101a3650 ?At@?$TArray@UTNetworkInfo@@@@QAEAAUTNetworkInfo@@H@Z
// FUNCTION: SHH 0x101a3740 ?Add@?$TArray@UTNetworkInfo@@@@QAEHABUTNetworkInfo@@@Z
// FUNCTION: SHH 0x101a39a0 ?Erase@?$TArray@UTNetworkInfo@@@@QAEXPAUTNetworkInfo@@0@Z
// FUNCTION: SHH 0x101a3ab0 ??$Destroy@PAUTNetworkInfo@@@opt@@YAXPAUTNetworkInfo@@0@Z
// FUNCTION: SHH 0x101a3b20 ?At@?$TArray@UTTriggerInfo@@@@QAEAAUTTriggerInfo@@H@Z
// FUNCTION: SHH 0x101a3c10 ?Add@?$TArray@UTTriggerInfo@@@@QAEHABUTTriggerInfo@@@Z
// FUNCTION: SHH 0x101a3e00 ?Erase@?$TArray@UTTriggerInfo@@@@QAEXPAUTTriggerInfo@@0@Z
// FUNCTION: SHH 0x101a3f20 ?At@?$TArray@UTObject@TConsoleDebugDisplaySpawner@@@@QAEAAUTObject@TConsoleDebugDisplaySpawner@@H@Z
// FUNCTION: SHH 0x101a4010 ?Erase@?$TArray@UTObject@TConsoleDebugDisplaySpawner@@@@QAEXPAUTObject@TConsoleDebugDisplaySpawner@@0@Z
// FUNCTION: SHH 0x101a4110 ?Expand@?$TArray@UTObject@TConsoleDebugDisplaySpawner@@@@AAEXH@Z
// FUNCTION: SHH 0x101a41b0 ?MoveToNewBuffer@?$TArray@UTObject@TConsoleDebugDisplaySpawner@@@@AAEXXZ
// FUNCTION: SHH 0x101a4290 ?At@?$TArray@UTDamageInfo@TConsoleDebugDisplayDamage@@@@QAEAAUTDamageInfo@TConsoleDebugDisplayDamage@@H@Z
// FUNCTION: SHH 0x101a4380 ?Erase@?$TArray@UTDamageInfo@TConsoleDebugDisplayDamage@@@@QAEXPAUTDamageInfo@TConsoleDebugDisplayDamage@@0@Z
// FUNCTION: SHH 0x101a4490 ?Expand@?$TArray@UTDamageInfo@TConsoleDebugDisplayDamage@@@@AAEXH@Z
// FUNCTION: SHH 0x101a4530 ?MoveToNewBuffer@?$TArray@UTDamageInfo@TConsoleDebugDisplayDamage@@@@AAEXXZ
// FUNCTION: SHH 0x101a4610 ?At@?$TArray@UTShowInfo@@@@QAEAAUTShowInfo@@H@Z
// FUNCTION: SHH 0x101a4700 ?Sort@?$TArray@UTShowInfo@@@@QAEXHHP6AHPBUTShowInfo@@0@Z@Z
// FUNCTION: SHH 0x101a4810 ?Expand@?$TArray@UTShowInfo@@@@AAEXH@Z
// FUNCTION: SHH 0x101a48b0 ?MoveToNewBuffer@?$TArray@UTShowInfo@@@@AAEXXZ
// FUNCTION: SHH 0x101a4990 ?At@?$TArray@PAUTElement@TInteractiveConsoleDisplay@@@@QAEAAPAUTElement@TInteractiveConsoleDisplay@@H@Z
// FUNCTION: SHH 0x101a4a80 ?Expand@?$TArray@PAUTElement@TInteractiveConsoleDisplay@@@@AAEXH@Z
// FUNCTION: SHH 0x101a4b20 ?MoveToNewBuffer@?$TArray@PAUTElement@TInteractiveConsoleDisplay@@@@AAEXXZ
// FUNCTION: SHH 0x101a4bd0 ?Clear@?$TArray@PAUTSoundDebugTextElement@TConsoleDebugDisplaySound@@@@QAEXXZ
// FUNCTION: SHH 0x101a4c50 ?At@?$TArray@PAUTSoundDebugTextElement@TConsoleDebugDisplaySound@@@@QAEAAPAUTSoundDebugTextElement@TConsoleDebugDisplaySound@@H@Z
// FUNCTION: SHH 0x101a4d40 ?Sort@?$TArray@PAUTSoundDebugTextElement@TConsoleDebugDisplaySound@@@@QAEXHHP6AHPBQAUTSoundDebugTextElement@TConsoleDebugDisplaySound@@0@Z@Z
// FUNCTION: SHH 0x101a4e50 ?Expand@?$TArray@PAUTSoundDebugTextElement@TConsoleDebugDisplaySound@@@@AAEXH@Z
// FUNCTION: SHH 0x101a4ef0 ?MoveToNewBuffer@?$TArray@PAUTSoundDebugTextElement@TConsoleDebugDisplaySound@@@@AAEXXZ
// FUNCTION: SHH 0x101a4fa0 ?At@?$TArray@PAUTSoundDebugScrollableGroupElement@TConsoleDebugDisplaySound@@@@QAEAAPAUTSoundDebugScrollableGroupElement@TConsoleDebugDisplaySound@@H@Z
// FUNCTION: SHH 0x101a5090 ?Expand@?$TArray@PAUTSoundDebugScrollableGroupElement@TConsoleDebugDisplaySound@@@@AAEXH@Z
// FUNCTION: SHH 0x101a5130 ?MoveToNewBuffer@?$TArray@PAUTSoundDebugScrollableGroupElement@TConsoleDebugDisplaySound@@@@AAEXXZ
// FUNCTION: SHH 0x101a52d0 ?At@?$TArray@UTScriptTimer@@@@QAEAAUTScriptTimer@@H@Z
// FUNCTION: SHH 0x101a53c0 ?Sort@?$TArray@UTScriptTimer@@@@QAEXHHP6AHPBUTScriptTimer@@0@Z@Z
// FUNCTION: SHH 0x101a54d0 ?Expand@?$TArray@UTScriptTimer@@@@AAEXH@Z
// FUNCTION: SHH 0x101a5570 ?MoveToNewBuffer@?$TArray@UTScriptTimer@@@@AAEXXZ
// FUNCTION: SHH 0x101a59f0 ?At@?$TArray@UTCharTypeRecord@@@@QAEAAUTCharTypeRecord@@H@Z
// FUNCTION: SHH 0x101a5ae0 ?Expand@?$TArray@UTCharTypeRecord@@@@AAEXH@Z
// FUNCTION: SHH 0x101a5b80 ?MoveToNewBuffer@?$TArray@UTCharTypeRecord@@@@AAEXXZ
// FUNCTION: SHH 0x101a6ad0 ?Erase@?$TArray@UTVector2@@@@QAEXPAUTVector2@@0@Z
// FUNCTION: SHH 0x101a7490 ?SetAllocLength@?$TArray@UTColor@@@@QAEXH@Z
// FUNCTION: SHH 0x101a7690 ?SetAllocLength@?$TArray@PAUTBoneUpdatesPerCharacter@TConsoleDebugDisplayBoneUpdateInfo@@@@QAEXH@Z
// FUNCTION: SHH 0x101a7840 ?Allocate@?$TArray@PAUTBoneUpdatesPerCharacter@TConsoleDebugDisplayBoneUpdateInfo@@@@CAPAPAUTBoneUpdatesPerCharacter@TConsoleDebugDisplayBoneUpdateInfo@@H@Z
// FUNCTION: SHH 0x101a7890 ?Expand@?$TArray@UTNetworkInfo@@@@AAEXH@Z
// FUNCTION: SHH 0x101a7930 ?MoveToNewBuffer@?$TArray@UTNetworkInfo@@@@AAEXXZ
// FUNCTION: SHH 0x101a79b0 ?Expand@?$TArray@UTTriggerInfo@@@@AAEXH@Z
// FUNCTION: SHH 0x101a7a50 ?MoveToNewBuffer@?$TArray@UTTriggerInfo@@@@AAEXXZ
// FUNCTION: SHH 0x101a7ad0 ?SetAllocLength@?$TArray@UTObject@TConsoleDebugDisplaySpawner@@@@QAEXH@Z
// FUNCTION: SHH 0x101a7d00 ?Allocate@?$TArray@UTObject@TConsoleDebugDisplaySpawner@@@@CAPAUTObject@TConsoleDebugDisplaySpawner@@H@Z
// FUNCTION: SHH 0x101a7d50 ?SetAllocLength@?$TArray@UTDamageInfo@TConsoleDebugDisplayDamage@@@@QAEXH@Z
// FUNCTION: SHH 0x101a7f90 ?Allocate@?$TArray@UTDamageInfo@TConsoleDebugDisplayDamage@@@@CAPAUTDamageInfo@TConsoleDebugDisplayDamage@@H@Z
// FUNCTION: SHH 0x101a7fe0 ?SetAllocLength@?$TArray@UTShowInfo@@@@QAEXH@Z
// FUNCTION: SHH 0x101a8210 ?Allocate@?$TArray@UTShowInfo@@@@CAPAUTShowInfo@@H@Z
// FUNCTION: SHH 0x101a8260 ?SetAllocLength@?$TArray@PAUTElement@TInteractiveConsoleDisplay@@@@QAEXH@Z
// FUNCTION: SHH 0x101a8410 ?Allocate@?$TArray@PAUTElement@TInteractiveConsoleDisplay@@@@CAPAPAUTElement@TInteractiveConsoleDisplay@@H@Z
// FUNCTION: SHH 0x101a8460 ?SetAllocLength@?$TArray@PAUTSoundDebugTextElement@TConsoleDebugDisplaySound@@@@QAEXH@Z
// FUNCTION: SHH 0x101a8610 ?Allocate@?$TArray@PAUTSoundDebugTextElement@TConsoleDebugDisplaySound@@@@CAPAPAUTSoundDebugTextElement@TConsoleDebugDisplaySound@@H@Z
// FUNCTION: SHH 0x101a8660 ?SetAllocLength@?$TArray@PAUTSoundDebugScrollableGroupElement@TConsoleDebugDisplaySound@@@@QAEXH@Z
// FUNCTION: SHH 0x101a8810 ?Allocate@?$TArray@PAUTSoundDebugScrollableGroupElement@TConsoleDebugDisplaySound@@@@CAPAPAUTSoundDebugScrollableGroupElement@TConsoleDebugDisplaySound@@H@Z
// FUNCTION: SHH 0x101a8860 ?SetAllocLength@?$TArray@UTScriptTimer@@@@QAEXH@Z
// FUNCTION: SHH 0x101a8ad0 ?Allocate@?$TArray@UTScriptTimer@@@@CAPAUTScriptTimer@@H@Z
// FUNCTION: SHH 0x101a8da0 ?SetAllocLength@?$TArray@UTCharTypeRecord@@@@QAEXH@Z
// FUNCTION: SHH 0x101a8fd0 ?Allocate@?$TArray@UTCharTypeRecord@@@@CAPAUTCharTypeRecord@@H@Z
// FUNCTION: SHH 0x101a9ac0 ?SetAllocLength@?$TArray@UTVector2@@@@QAEXH@Z
// FUNCTION: SHH 0x101aa3c0 ?Erase@?$TArray@UTColor@@@@QAEXPAUTColor@@0@Z
// FUNCTION: SHH 0x101aa4a0 ?Erase@?$TArray@PAUTBoneUpdatesPerCharacter@TConsoleDebugDisplayBoneUpdateInfo@@@@QAEXPAPAUTBoneUpdatesPerCharacter@TConsoleDebugDisplayBoneUpdateInfo@@0@Z
// FUNCTION: SHH 0x101aa580 ?SetAllocLength@?$TArray@UTNetworkInfo@@@@QAEXH@Z
// FUNCTION: SHH 0x101aa6f0 ?Allocate@?$TArray@UTNetworkInfo@@@@CAPAUTNetworkInfo@@H@Z
// FUNCTION: SHH 0x101aa800 ?SetAllocLength@?$TArray@UTTriggerInfo@@@@QAEXH@Z
// FUNCTION: SHH 0x101aa960 ?Allocate@?$TArray@UTTriggerInfo@@@@CAPAUTTriggerInfo@@H@Z
// FUNCTION: SHH 0x101aaa70 ?Erase@?$TArray@UTShowInfo@@@@QAEXPAUTShowInfo@@0@Z
// FUNCTION: SHH 0x101aab80 ?Erase@?$TArray@PAUTElement@TInteractiveConsoleDisplay@@@@QAEXPAPAUTElement@TInteractiveConsoleDisplay@@0@Z
// FUNCTION: SHH 0x101aac60 ?Erase@?$TArray@PAUTSoundDebugTextElement@TConsoleDebugDisplaySound@@@@QAEXPAPAUTSoundDebugTextElement@TConsoleDebugDisplaySound@@0@Z
// FUNCTION: SHH 0x101aad40 ?Erase@?$TArray@PAUTSoundDebugScrollableGroupElement@TConsoleDebugDisplaySound@@@@QAEXPAPAUTSoundDebugScrollableGroupElement@TConsoleDebugDisplaySound@@0@Z
// FUNCTION: SHH 0x101aae20 ?Erase@?$TArray@UTScriptTimer@@@@QAEXPAUTScriptTimer@@0@Z
// FUNCTION: SHH 0x101ab040 ?Erase@?$TArray@UTCharTypeRecord@@@@QAEXPAUTCharTypeRecord@@0@Z
// FUNCTION: SHH 0x101aba40 ??0?$TArray@UTNetworkInfo@@@@QAE@XZ
// FUNCTION: SHH 0x101abac0 ?OnHeapSwitch@?$TArray@UTNetworkInfo@@@@UAEXXZ
// FUNCTION: SHH 0x101abb00 ?OnHeapReset@?$TArray@UTNetworkInfo@@@@UAEXXZ
// FUNCTION: SHH 0x101abc10 ??1?$TArray@UTNetworkInfo@@@@UAE@XZ
// FUNCTION: SHH 0x101abd10 ??0?$TArray@UTTriggerInfo@@@@QAE@XZ
// FUNCTION: SHH 0x101abd90 ?OnHeapSwitch@?$TArray@UTTriggerInfo@@@@UAEXXZ
// FUNCTION: SHH 0x101abdd0 ?OnHeapReset@?$TArray@UTTriggerInfo@@@@UAEXXZ
// FUNCTION: SHH 0x101abf00 ??1?$TArray@UTTriggerInfo@@@@UAE@XZ
// FUNCTION: SHH 0x101ac020 ??0?$TArray@UTDamageInfo@TConsoleDebugDisplayDamage@@@@QAE@XZ
// FUNCTION: SHH 0x101ac0a0 ?OnHeapSwitch@?$TArray@UTDamageInfo@TConsoleDebugDisplayDamage@@@@UAEXXZ
// FUNCTION: SHH 0x101ac0e0 ?OnHeapReset@?$TArray@UTDamageInfo@TConsoleDebugDisplayDamage@@@@UAEXXZ
// FUNCTION: SHH 0x101ac200 ??1?$TArray@UTDamageInfo@TConsoleDebugDisplayDamage@@@@UAE@XZ
// FUNCTION: SHH 0x101a1300 ??_G?$TArray@UTColor@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101a1340 ??_G?$TArray@PAUTBoneUpdatesPerCharacter@TConsoleDebugDisplayBoneUpdateInfo@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101a1380 ??_G?$TArray@PAUTElement@TInteractiveConsoleDisplay@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101a13c0 ??_G?$TArray@PAUTSoundDebugTextElement@TConsoleDebugDisplaySound@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101a1400 ??_G?$TArray@PAUTSoundDebugScrollableGroupElement@TConsoleDebugDisplaySound@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101a1440 ??_E?$TArray@UTScriptTimer@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101a15d0 ??_G?$TArray@UTCharTypeRecord@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101a1aa0 ??_G?$TArray@UTVector2@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101abbd0 ??_G?$TArray@UTNetworkInfo@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101abec0 ??_G?$TArray@UTTriggerInfo@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101ac1c0 ??_E?$TArray@UTDamageInfo@TConsoleDebugDisplayDamage@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101973f0 ??_GTConsoleDebugDisplay@@UAEPAXI@Z
// FUNCTION: SHH 0x10197440 ?GetTypeInfo@TConsoleDebugDisplayCollision@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10197470 ?IsTypeOf@TConsoleDebugDisplayCollision@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x101974f0 ?GetParentTypeInfo@TConsoleDebugDisplayCollision@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10197520 ?GetTypeName@TConsoleDebugDisplayCollision@@UAEPBDXZ
// FUNCTION: SHH 0x10197540 ??_GTConsoleDebugDisplayCollision@@UAEPAXI@Z
// FUNCTION: SHH 0x10197670 ?GetTypeInfo@TConsoleDebugDisplayActiveFX@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101976a0 ?IsTypeOf@TConsoleDebugDisplayActiveFX@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10197720 ?GetParentTypeInfo@TConsoleDebugDisplayActiveFX@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10197750 ?GetTypeName@TConsoleDebugDisplayActiveFX@@UAEPBDXZ
// FUNCTION: SHH 0x10197770 ??_ETConsoleDebugDisplayActiveFX@@UAEPAXI@Z
// FUNCTION: SHH 0x10197970 ?GetTypeInfo@TConsoleDebugDisplayUserInterface@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101979a0 ?IsTypeOf@TConsoleDebugDisplayUserInterface@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10197a20 ?GetParentTypeInfo@TConsoleDebugDisplayUserInterface@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10197a50 ?GetTypeName@TConsoleDebugDisplayUserInterface@@UAEPBDXZ
// FUNCTION: SHH 0x10197a70 ??_GTConsoleDebugDisplayUserInterface@@UAEPAXI@Z
// FUNCTION: SHH 0x10197b60 ?GetTypeInfo@TConsoleDebugDisplayInventory@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10197b90 ?IsTypeOf@TConsoleDebugDisplayInventory@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10197c10 ?GetParentTypeInfo@TConsoleDebugDisplayInventory@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10197c40 ?GetTypeName@TConsoleDebugDisplayInventory@@UAEPBDXZ
// FUNCTION: SHH 0x10197c60 ??_GTConsoleDebugDisplayInventory@@UAEPAXI@Z
// FUNCTION: SHH 0x10197e40 ?GetTypeInfo@TConsoleDebugDisplayTimer@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10197e70 ?IsTypeOf@TConsoleDebugDisplayTimer@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10197ef0 ?GetParentTypeInfo@TConsoleDebugDisplayTimer@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10197f20 ?GetTypeName@TConsoleDebugDisplayTimer@@UAEPBDXZ
// FUNCTION: SHH 0x10197f40 ??_GTConsoleDebugDisplayTimer@@UAEPAXI@Z
// FUNCTION: SHH 0x10197f80 ??1TConsoleDebugDisplayTimer@@UAE@XZ
// FUNCTION: SHH 0x10198130 ?GetTypeInfo@TConsoleDebugDisplayBoneUpdateInfo@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10198160 ?IsTypeOf@TConsoleDebugDisplayBoneUpdateInfo@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x101981e0 ?GetParentTypeInfo@TConsoleDebugDisplayBoneUpdateInfo@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10198210 ?GetTypeName@TConsoleDebugDisplayBoneUpdateInfo@@UAEPBDXZ
// FUNCTION: SHH 0x10198230 ??_GTConsoleDebugDisplayBoneUpdateInfo@@UAEPAXI@Z
// FUNCTION: SHH 0x101982d0 ?GetTypeInfo@TConsoleDebugDisplayNetwork@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10198300 ?IsTypeOf@TConsoleDebugDisplayNetwork@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10198380 ?GetParentTypeInfo@TConsoleDebugDisplayNetwork@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101983b0 ?GetTypeName@TConsoleDebugDisplayNetwork@@UAEPBDXZ
// FUNCTION: SHH 0x101983d0 ??_GTConsoleDebugDisplayNetwork@@UAEPAXI@Z
// FUNCTION: SHH 0x10198420 ??1TNetworkInfo@@QAE@XZ
// FUNCTION: SHH 0x10198440 ?GetTypeInfo@TConsoleDebugDisplayTrigger@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10198470 ?IsTypeOf@TConsoleDebugDisplayTrigger@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x101984f0 ?GetParentTypeInfo@TConsoleDebugDisplayTrigger@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10198520 ?GetTypeName@TConsoleDebugDisplayTrigger@@UAEPBDXZ
// FUNCTION: SHH 0x10198540 ??_GTConsoleDebugDisplayTrigger@@UAEPAXI@Z
// FUNCTION: SHH 0x101985e0 ??4TTriggerInfo@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x101986b0 ?GetTypeInfo@TConsoleDebugDisplayFuncTime@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x101986e0 ?IsTypeOf@TConsoleDebugDisplayFuncTime@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10198760 ?GetParentTypeInfo@TConsoleDebugDisplayFuncTime@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10198790 ?GetTypeName@TConsoleDebugDisplayFuncTime@@UAEPBDXZ
// FUNCTION: SHH 0x101987b0 ??_GTConsoleDebugDisplayFuncTime@@UAEPAXI@Z
// FUNCTION: SHH 0x10198840 ?GetTypeInfo@TConsoleDebugDisplayScriptFuncTime@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10198870 ?IsTypeOf@TConsoleDebugDisplayScriptFuncTime@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x101988f0 ?GetParentTypeInfo@TConsoleDebugDisplayScriptFuncTime@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10198920 ?GetTypeName@TConsoleDebugDisplayScriptFuncTime@@UAEPBDXZ
// FUNCTION: SHH 0x10198940 ??_GTConsoleDebugDisplayScriptFuncTime@@UAEPAXI@Z
// FUNCTION: SHH 0x101989d0 ?GetTypeInfo@TConsoleDebugDisplayGenericFuncTime@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10198a00 ?IsTypeOf@TConsoleDebugDisplayGenericFuncTime@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10198a80 ?GetParentTypeInfo@TConsoleDebugDisplayGenericFuncTime@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10198ab0 ?GetTypeName@TConsoleDebugDisplayGenericFuncTime@@UAEPBDXZ
// FUNCTION: SHH 0x10198ad0 ??_ETConsoleDebugDisplayGenericFuncTime@@UAEPAXI@Z
// FUNCTION: SHH 0x10198b60 ??1TStreamCinematicStatus@@QAE@XZ
// FUNCTION: SHH 0x10198b80 ?GetTypeInfo@TConsoleDebugDisplayMemory@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10198bb0 ?IsTypeOf@TConsoleDebugDisplayMemory@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10198c30 ?GetParentTypeInfo@TConsoleDebugDisplayMemory@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10198c60 ?GetTypeName@TConsoleDebugDisplayMemory@@UAEPBDXZ
// FUNCTION: SHH 0x10198c80 ??_GTConsoleDebugDisplayMemory@@UAEPAXI@Z
// FUNCTION: SHH 0x10198ce0 ?GetTypeInfo@TConsoleDebugDisplayStatistics@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10198d10 ?IsTypeOf@TConsoleDebugDisplayStatistics@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10198d90 ?GetParentTypeInfo@TConsoleDebugDisplayStatistics@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10198dc0 ?GetTypeName@TConsoleDebugDisplayStatistics@@UAEPBDXZ
// FUNCTION: SHH 0x10198de0 ??_ETConsoleDebugDisplayStatistics@@UAEPAXI@Z
// FUNCTION: SHH 0x10198e80 ??_ETConsoleDebugDisplayAnimatedCamera@@UAEPAXI@Z
// FUNCTION: SHH 0x10198f00 ??_ETElement@TInteractiveConsoleDisplay@@UAEPAXI@Z // Needs the retail constructor or destructor path that emits this compiler-generated function.
// FUNCTION: SHH 0x10198f40 ??_GTElementText@TInteractiveConsoleDisplay@@UAEPAXI@Z // Needs the retail constructor or destructor path that emits this compiler-generated function.
// FUNCTION: SHH 0x10198fe0 ??0TElementTextEdit@TInteractiveConsoleDisplay@@QAE@ABUTString@@0@Z // Needs the original member initializers and construction order.
// FUNCTION: SHH 0x10199090 ??1TElementText@TInteractiveConsoleDisplay@@UAE@XZ // Needs the original member lifetime and teardown. Its TickAndDraw (300 bytes) is not written yet, so the vtable would not be complete.
// FUNCTION: SHH 0x10199110 ??1TElementTextEdit@TInteractiveConsoleDisplay@@UAE@XZ // Needs the original member lifetime and teardown.
// FUNCTION: SHH 0x101991c0 ??_ETElementTextEdit@TInteractiveConsoleDisplay@@UAEPAXI@Z // Needs the retail constructor or destructor path that emits this compiler-generated function.
// FUNCTION: SHH 0x10199200 ??_ETElementVarEdit_Bool@TInteractiveConsoleDisplay@@UAEPAXI@Z // Needs the retail constructor or destructor path that emits this compiler-generated function.
// FUNCTION: SHH 0x10199250 ??_GTElementVarEdit_Float@TInteractiveConsoleDisplay@@UAEPAXI@Z // Needs the retail constructor or destructor path that emits this compiler-generated function.
// FUNCTION: SHH 0x101992a0 ??_ETElementVarEdit_Slong@TInteractiveConsoleDisplay@@UAEPAXI@Z // Needs the retail constructor or destructor path that emits this compiler-generated function.
// FUNCTION: SHH 0x101992f0 ??_ETElementVarEdit_Ulong@TInteractiveConsoleDisplay@@UAEPAXI@Z // Needs the retail constructor or destructor path that emits this compiler-generated function.
// FUNCTION: SHH 0x10199340 ??_GTElementVarEdit_TString@TInteractiveConsoleDisplay@@UAEPAXI@Z // Needs the retail constructor or destructor path that emits this compiler-generated function.
// FUNCTION: SHH 0x10199390 ??1TElementGroup@TInteractiveConsoleDisplay@@UAE@XZ // Needs the original member lifetime and teardown.
// FUNCTION: SHH 0x10199410 ??_GTElementGroup@TInteractiveConsoleDisplay@@UAEPAXI@Z // Needs the retail constructor or destructor path that emits this compiler-generated function.
// FUNCTION: SHH 0x101994b0 ??_ETElementVarEdit_TRGB@TInteractiveConsoleDisplay@@UAEPAXI@Z // Needs the retail constructor or destructor path that emits this compiler-generated function.
// FUNCTION: SHH 0x10199560 ??_ETElementList@TInteractiveConsoleDisplay@@UAEPAXI@Z // Needs the retail constructor or destructor path that emits this compiler-generated function.
// FUNCTION: SHH 0x101995a0 ??1TElementList@TInteractiveConsoleDisplay@@UAE@XZ // Needs the original member lifetime and teardown.
// FUNCTION: SHH 0x10199650 ??_GTElementCollapsibleGroup@TInteractiveConsoleDisplay@@UAEPAXI@Z // Needs the retail constructor or destructor path that emits this compiler-generated function.
// FUNCTION: SHH 0x10199700 ??_GTExampleConsoleDisplay@@UAEPAXI@Z // Needs the retail constructor or destructor path that emits this compiler-generated function.
// FUNCTION: SHH 0x10199740 ??0TInteractiveConsoleDisplay@@QAE@XZ // Needs the original member initializers and construction order.
// FUNCTION: SHH 0x10199850 ??1TInteractiveConsoleDisplay@@UAE@XZ // Needs the original member lifetime and teardown.
// FUNCTION: SHH 0x10199900 ??_GTInteractiveConsoleDisplay@@UAEPAXI@Z // Needs the retail constructor or destructor path that emits this compiler-generated function.
// FUNCTION: SHH 0x10199940 ??0TRndGammaRamp@@QAE@XZ
// FUNCTION: SHH 0x1019a370 ?GetTypeInfo@TConsoleDebugDisplaySound@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1019a3a0 ?IsTypeOf@TConsoleDebugDisplaySound@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x1019a420 ?GetParentTypeInfo@TConsoleDebugDisplaySound@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1019a450 ?GetTypeName@TConsoleDebugDisplaySound@@UAEPBDXZ
// FUNCTION: SHH 0x1019a470 ??_ETConsoleDebugDisplaySound@@UAEPAXI@Z
// FUNCTION: SHH 0x1019a520 ??_ETSoundDebugTextElement@TConsoleDebugDisplaySound@@UAEPAXI@Z
// FUNCTION: SHH 0x1019a5c0 ??_ETSoundDebugListElement@TConsoleDebugDisplaySound@@UAEPAXI@Z
// FUNCTION: SHH 0x1019a660 ??1TSoundDebugTextElement@TConsoleDebugDisplaySound@@UAE@XZ
// FUNCTION: SHH 0x1019a6d0 ??_ETSoundDebugGroupElement@TConsoleDebugDisplaySound@@UAEPAXI@Z
// FUNCTION: SHH 0x1019a710 ??_GTSoundDebugScrollableGroupElement@TConsoleDebugDisplaySound@@UAEPAXI@Z
// FUNCTION: SHH 0x1019a760 ??_ETSoundDebugCollapsibleGroupElement@TConsoleDebugDisplaySound@@UAEPAXI@Z
// FUNCTION: SHH 0x1019a7b0 ??_GTSoundDebugGeneralElement@TConsoleDebugDisplaySound@@UAEPAXI@Z
// FUNCTION: SHH 0x1019a850 ??_GTSoundDebugPreviewElement@TConsoleDebugDisplaySound@@UAEPAXI@Z
// FUNCTION: SHH 0x1019a8f0 ??_GTSoundDebugVUMeterElement@TConsoleDebugDisplaySound@@UAEPAXI@Z
// FUNCTION: SHH 0x1019a980 ??_GTSoundDebugReverbElement@TConsoleDebugDisplaySound@@UAEPAXI@Z
// FUNCTION: SHH 0x1019aa10 ??_GTSoundDebugHierarchyElement@TConsoleDebugDisplaySound@@UAEPAXI@Z
// FUNCTION: SHH 0x1019aa60 ??_ETSoundDebugCueElement@TConsoleDebugDisplaySound@@UAEPAXI@Z
// FUNCTION: SHH 0x1019ab00 ??_ETSoundDebugReverbPresetElement@TConsoleDebugDisplaySound@@UAEPAXI@Z
// FUNCTION: SHH 0x1019ab90 ??_GTSoundDebugCurrentReverbPresetElement@TConsoleDebugDisplaySound@@UAEPAXI@Z
// FUNCTION: SHH 0x1019ac20 ??_GTSoundDebugSettingsElement@TConsoleDebugDisplaySound@@UAEPAXI@Z
// FUNCTION: SHH 0x1019acd0 ??_GTSoundDebugConfigurationsElement@TConsoleDebugDisplaySound@@UAEPAXI@Z
// FUNCTION: SHH 0x1019ad80 ??_GTSoundDebugActiveSoundsElement@TConsoleDebugDisplaySound@@UAEPAXI@Z
// FUNCTION: SHH 0x1019bbd0 ??1?$TArraySorted@UTCinematicInfo@@PAUIObject@@@@QAE@XZ
// FUNCTION: SHH 0x1019fcf0 ??$rtti_cast@UIDirector@@@@YAPAUIDirector@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x101a0be0 ??$rtti_cast@UTCamComAnimatedCamera@@@@YAPAUTCamComAnimatedCamera@@PAUTRTTI@@@Z
// FUNCTION: SHH 0x101a6c50 ??0TTriggerInfo@@QAE@ABU0@@Z
// FUNCTION: SHH 0x101a6d60 ??1TTriggerInfo@@QAE@XZ
// FUNCTION: SHH 0x101a9c80 ??_GTTriggerInfo@@QAEPAXI@Z
// FUNCTION: SHH 0x101ac310 ??0TAnimCamPlayAttempt@@QAE@XZ
// FUNCTION: SHH 0x10197dd0 ??1TSleepStats@@QAE@XZ
// FUNCTION: SHH 0x10197df0 ??1TType@TSleepStats@@QAE@XZ
// FUNCTION: SHH 0x1019b8c0 ??0?$TArray@UTType@TSleepStats@@@@QAE@XZ
// FUNCTION: SHH 0x1019b940 ??1?$TArray@UTType@TSleepStats@@@@UAE@XZ
// FUNCTION: SHH 0x1019ba40 ?OnHeapSwitch@?$TArray@UTType@TSleepStats@@@@UAEXXZ
// FUNCTION: SHH 0x1019ba80 ?OnHeapReset@?$TArray@UTType@TSleepStats@@@@UAEXXZ
// FUNCTION: SHH 0x1019bd00 ??0?$TArray@UTColorString@@@@QAE@XZ
// FUNCTION: SHH 0x1019bd80 ??1?$TArray@UTColorString@@@@UAE@XZ
// FUNCTION: SHH 0x1019be80 ?OnHeapSwitch@?$TArray@UTColorString@@@@UAEXXZ
// FUNCTION: SHH 0x1019bec0 ?OnHeapReset@?$TArray@UTColorString@@@@UAEXXZ
// FUNCTION: SHH 0x101a11c0 ??_E?$TArray@UTType@TSleepStats@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101a1200 ??_G?$TArray@UTColorString@@@@UAEPAXI@Z
// FUNCTION: SHH 0x101a25f0 ?At@?$TArray@UTType@TSleepStats@@@@QAEAAUTType@TSleepStats@@H@Z
// FUNCTION: SHH 0x101a26e0 ??$Destroy@PAUTType@TSleepStats@@@opt@@YAXPAUTType@TSleepStats@@0@Z
// FUNCTION: SHH 0x101a2920 ?At@?$TArray@UTColorString@@@@QAEAAUTColorString@@H@Z
// FUNCTION: SHH 0x101a2740 ?At@?$TArray@UTCineEventInfo@@@@QBEABUTCineEventInfo@@H@Z
// FUNCTION: SHH 0x101a1ce0 ?At@?$TArray@UTAnimRef@TStyle@scripting@@@@QAEAAUTAnimRef@TStyle@scripting@@H@Z // Verify the record access against the retail template instance.
// FUNCTION: SHH 0x101a2140 ?At@?$TArray@UTAITrans@@@@QBEABUTAITrans@@H@Z // Verify the record access against the retail template instance.
// FUNCTION: SHH 0x101a73d0 ??$UninitializedCopy@PAUTRectangle@@PAU1@@opt@@YAXPAUTRectangle@@00@Z
// FUNCTION: SHH 0x101aa300 ??$Move@PAUTRectangle@@PAU1@@opt@@YAXPAUTRectangle@@00@Z
// FUNCTION: SHH 0x101aa740 ??$UninitializedCopy@PAUTNetworkInfo@@PAU1@@opt@@YAXPAUTNetworkInfo@@00@Z
// FUNCTION: SHH 0x101aa9b0 ??$UninitializedCopy@PAUTTriggerInfo@@PAU1@@opt@@YAXPAUTTriggerInfo@@00@Z
// FUNCTION: SHH 0x101ab8a0 ??$Move@PAUTTriggerInfo@@PAU1@@opt@@YAXPAUTTriggerInfo@@00@Z
// FUNCTION: SHH 0x101ab970 ??$MoveOpt@PAUTNetworkInfo@@PAU1@@detail@opt@@YAXPAUTNetworkInfo@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x1019ae30 ?IsSet@?$TBitField@$0BD@@@QBE_NI@Z
// FUNCTION: SHH 0x1019aeb0 ?Set@?$TBitField@$0EB@@@QAEXI@Z
// FUNCTION: SHH 0x1019af30 ?Unset@?$TBitField@$0EB@@@QAEXI@Z
// FUNCTION: SHH 0x101a0c50 ??$GetResource@UTRndTexture@@@TResourceManager@@QAEXAAU?$TResource@UTRndTexture@@@@ABUTFileName@@I@Z
// FUNCTION: SHH 0x101a2320 ?At@?$TArray@UTDebugLine@TAIBrain@@@@QAEAAUTDebugLine@TAIBrain@@H@Z
// FUNCTION: SHH 0x101a2aa0 ?At@?$TArray@UTAnimSlot@@@@QAEAAUTAnimSlot@@H@Z
// FUNCTION: SHH 0x101a2ed0 ?At@?$TArray@UTAIPathNode@@@@QBEABUTAIPathNode@@H@Z
// FUNCTION: SHH 0x10197ac0 ?GetName@TUIElement@_UI@@QBE?AUTIDString@@XZ
// FUNCTION: SHH 0x10197b10 ?GetCurrentInputFocus@TUIScreen@_UI@@QBE?AUTIDString@@XZ
// FUNCTION: SHH 0x1019bc00 ?Get@?$TArraySorted@UTCinematicInfo@@PAUIObject@@@@QBE?AUTCinematicInfo@@HAAPAUIObject@@@Z
