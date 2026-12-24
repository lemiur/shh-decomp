#include "RenderAPI.h"
#include "StdDynArray.hpp"
#include "GameUI.h"
#include "GameExec.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/Engine/eGraphics/Helpers/RndFont.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd2DPrim.h"
#include "StdMem_util.h"
#include "TGCoreInterface.h"
#include "StdMemory.h"
#include "StdTimer.h"
#include "GObjects/GO.h"
#include "ICharacter.h"
#include "GObjects/CharScriptImplement.h"
#include "GObjects/GameCharState.h"
#include "ScriptCharacter.h"
#include "GObjects/TargetFinder.h"
#include "Manager_Object.h"
#include "StdRtti.h"
#include "CameraPriorityNames.h"
#include "CameraDebugModes.h"
struct TStatusBarColorSet
{
	TRGBA text;
	TRGBA border;
	TRGBA inner[2];
};
static int GetPolyDrawnCount(TProfilePoly& poly) // FUNCTION: SHH 0x1020b6d0 static GetPolyDrawnCount
{
	return 0;
}
// Returns the name of a memory budget group for display, or "?" for an unknown group.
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
#include "Manager_Time.h"
#include "GObjects/ICinematicsManager.h"
#include "GObjects/ICameraControl.h"





























// Copies the first 255 characters of the text. A text that long is left without a terminating zero, so keep it
// shorter. The caller sets the color, the time and the link to the next message.
TMessage::TMessage(const char* pMessage) // FUNCTION: SHH 0x1020aa70
{
	StrNCpy(message, pMessage, sizeof(message) - 1);
	treatAsGameplayText = false;
}
TMessage::~TMessage() // FUNCTION: SHH 0x1020aaf0
{
}

// Breaks the text into lines that fit the screen, nine at most plus a note, and returns their number.
int TMessage::Format() // FUNCTION: SHH 0x1020ab50
{
	dDisplay.Clear();

	float w, h;
	TRndDeviceManager::GetCanvasResolution(w, h, NULL);
	float scale = TRndFont::GetDesiredScaleX(NULL, 8);
	int charsPerLine = static_cast<int>((w - 20.0) / 8.0);

	int len = StrLen(message);
	if (len <= charsPerLine)
	{
		dDisplay.Add(message);
		return 1;
	}

	char* pStart = message;
	while (len > 0)
	{
		TString msg(pStart);
		if (msg.Length() > charsPerLine)
		{
			msg.SetLength(charsPerLine);
			const char* pSpace = *msg + msg.Length() - 1;
			while (pSpace != *msg && *pSpace != ' ')
				pSpace--;
			if (*pSpace == ' ')
				msg.SetLength(pSpace - *msg);
		}
		dDisplay.Add(msg);

		int used = msg.Length();
		while (pStart[used] == ' ')
			used++;
		pStart += used;
		len -= used;

		if (dDisplay.Length() > 8)
		{
			dDisplay.Add(TString("<More: truncated>"));
			break;
		}
	}

	return dDisplay.Length();
}





















// Starts with no messages, watches, reactions or frame rate history.
TGameInterface::TGameInterface() // FUNCTION: SHH 0x1020ad80
{
	pImmediate = NULL;
	pTimed = NULL;
	pWatch = NULL;
	nReaction = 0;
	frameQueueCount = 0;
	frameQueueMax = 0;
	frameQueueDisplayElapse = 1.0e38f;
	frameQueueDisplay_Full = frameQueueDisplay_Novsync = 0.0f;
	timerElapseFrameDisplay = timerElapseFrameCount = 0;
	clocksAtLastFrame = 0;
	Reset();
}
TGameInterface::~TGameInterface() // FUNCTION: SHH 0x1020aeb0
{
	Reset();
}
// Removes all messages, watches and performance warnings when a map is unloaded.
void TGameInterface::OnMapUnload() // FUNCTION: SHH 0x1020af30
{
	Reset();
}
// Deletes all watches and messages, and forgets the slow timers and the timer spikes.
void TGameInterface::Reset() // FUNCTION: SHH 0x1020af50
{
	while (pWatch)
	{
		TWatch* pNext = pWatch->pNext;
		delete pWatch;
		pWatch = pNext;
	}

	DeleteList(pTimed);
	DeleteList(pImmediate);
	pTimed = NULL;
	pImmediate = NULL;

	unsigned int i;
	for (i = 0; i < 4; i++)
	{
		m_pSlowestTimers[i] = NULL;
		m_pSlowestValues[i] = 0.0f;
	}
	m_showLowFPSTimer = 0.0f;
	m_showLowFPSDisplaySwap = 0.0f;
	m_numberOfElementsToShow = 0;
	for (i = 0; i < 4; i++)
	{
		m_pSpikeTimers[i] = NULL;
		m_pSpikeDisplayTimes[i] = 0.0f;
	}
}

















// Shows a message for the given time in seconds. While the showNoText setting is on, messages that are not
// marked as gameplay text are dropped.
void TGameInterface::Message_Timed(const char* message, float time, const TRGBA& color, bool treatAsGameplay) // FUNCTION: SHH 0x1020b0b0
{
	if (gGame && IStandard->base.pIF->pDynamicParams && IStandard->base.pIF->pDynamicParams->showNoText && !treatAsGameplay)
		return;

	TMessage* pMsg = new TMessage(message);
	pMsg->pNext = pTimed;
	pMsg->timeRemaining = time;
	pMsg->nLines = 0;
	pMsg->color = color;
	pMsg->treatAsGameplayText = treatAsGameplay;
	pTimed = pMsg;
}



// Shows a red warning for 5 seconds. It is dropped while the showNoText setting is on.
void TGameInterface::Message_Warning(const char* message) // FUNCTION: SHH 0x1020b1d0
{
	TRGBA color(1.0f, 1.0f, 0.0f, 0.0f);
	Message_Timed(message, 5.0f, color, false);
}

// Draws a labelled bar at the lower left of the screen; a higher position moves it up. The bar takes its second
// color at 20% or less. Bars that would leave the top of the screen are skipped.
void TGameInterface::DrawStatusBar(const char* label, int position, float current, float max, const TStatusBarColorSet& color) // FUNCTION: SHH 0x1020b230
{
	float w, h;
	TRndDeviceManager::GetCanvasResolution(w, h, NULL);
	int widthBlock = static_cast<int>(w * 0.2f);
	int heightBlock = static_cast<int>(h * 0.025f);
	int x1 = 16;
	int y1 = static_cast<int>(h - 16.0 - static_cast<float>((heightBlock + 6) * (position + 2)));
	int x2 = x1 + widthBlock;
	int y2 = y1 + heightBlock;
	if (y1 < 0)
		return;

	TRectangle rect;
	rect.x = static_cast<float>(x1);
	rect.y = static_cast<float>(y1);
	rect.width = static_cast<float>(x2 - x1 + 1);
	rect.height = static_cast<float>(y2 - y1 + 1);
	TRnd2DPrim::Rectangle(rect, false, TColor(color.border), true, 0.0f, false, -1);

	float scale = TRndFont::GetDesiredScaleX(NULL, 8);
	TRndFont::DrawASCIIString(rect.x + rect.width + 10.0, rect.y + (rect.height - 16.0f) / 2.0f, label, TColor(color.text), scale, scale, -1, -1);

	rect.x += 2.0;
	rect.y += 2.0;
	rect.width -= 4.0;
	rect.height -= 4.0;

	if (current < 0.0)
		current = 0.0f;
	float percent = current / max;
	rect.width = static_cast<float>(static_cast<int>(rect.width * percent));
	TRnd2DPrim::Rectangle(rect, true, TColor((percent <= 0.2f) ? color.inner[1] : color.inner[0]), true, 0.0f, false, -1);
}
// Draws the gameplay info text, if enabled, and the debug status lines. Nothing if showNoText is on.
void TGameInterface::DrawOverlayInfo() // FUNCTION: SHH 0x1020b4c0
{
	int nScenePoly;
	TOverlay overlay;
	TRndDeviceManager::GetCanvasResolution(overlay.w, overlay.h, NULL);
	overlay.leftY = static_cast<float>(IStandard->base.pIF->pDynamicParams->drawBorderY + 30);
	overlay.rightY = static_cast<float>(IStandard->base.pIF->pDynamicParams->drawBorderY + 30);

	nScenePoly = GetPolyDrawnCount(profileInfo.scene);

	float textureRatio[64];
	for (int i = 0; i < profileInfo.texture.nTextureUnit; i++)
	{
		float total = static_cast<float>(profileInfo.texture.totalMemTextureUnit[i] << 20);
		if (total != 0.0)
			textureRatio[i] = static_cast<float>(static_cast<double>(static_cast<float>(profileInfo.texture.frameMemTextureUnit[i])) / static_cast<double>(total));
		else
			textureRatio[i] = 0.0f;
	}

	if (!IStandard->base.pIF->pDynamicParams->showNoText)
	{
		if (gGame->m_dDisplayGameInfo.Length() && IStandard->base.pIF->pDynamicParams->showGameplayInfo)
		{
			DrawOverlay_Gameplay(gGame->m_dDisplayGameInfo[0]->GetBufPtr(), overlay);
		}

		DrawOverlay_Misc(false, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), overlay);
	}
}
void TGameInterface::BeginFrame(float elapsed) // FUNCTION: SHH 0x1020b6e0
{
	TMessage* pPrev;
	TMessage* pMsg;
	TMessage* pNextMessage;
	if (elapsed > 0.5)
		elapsed = 0.5f;

	if (elapsed != 0.0)
	{
		pPrev = NULL;
		pMsg = pTimed;
		while (pMsg)
		{
			if ((pMsg->timeRemaining -= elapsed) <= 0.0)
			{
				pNextMessage = pMsg->pNext;
				delete pMsg;
				if (pPrev)
					pPrev->pNext = pNextMessage;
				else
					pTimed = pNextMessage;
				pMsg = pNextMessage;
			}
			else
			{
				pPrev = pMsg;
				pMsg = pMsg->pNext;
			}
		}

		DeleteList(pImmediate);
	}
	float trueElapsed = TGO::Time_GetTrueElapsed();

	if (clocksAtLastFrame)
	{
		float fullElapsed = TTimerManager::GetClocksDeltaAndConvertMs(clocksAtLastFrame) * 0.001f;
		frameQueue_Novsync[frameQueueCount] = fullElapsed;
		frameQueue_Full[frameQueueCount] = fullElapsed;
		frameQueueCount++;
		if (frameQueueCount > frameQueueMax)
			frameQueueMax = frameQueueCount;
		frameQueueCount &= 15;

		timerElapseFrameCount++;
		frameQueueDisplayElapse += fullElapsed;

		static int s_frameCount = 0;
		if (frameQueueDisplayElapse >= 0.5 || ++s_frameCount > 60)
		{
			s_frameCount = 0;
			frameQueueDisplay_Full = 0.0f;
			frameQueueDisplay_Novsync = 0.0f;
			float totalTime = 0.0f;
			int numFrames = 0;
			int i;
			for (i = 0; i < frameQueueMax; i++)
			{
				int idx = (frameQueueCount - 1 - i) & 15;
				totalTime += frameQueue_Full[idx];
				if (frameQueue_Full[idx] != 0.0)
				{
					frameQueueDisplay_Full += 1.0 / frameQueue_Full[idx];
					frameQueueDisplay_Novsync += 1.0 / frameQueue_Novsync[idx];
					numFrames++;
					if (totalTime >= 2.0)
						break;
				}
			}

			if (numFrames)
			{
				float inv = 1.0 / static_cast<float>(numFrames);
				frameQueueDisplay_Full *= inv;
				frameQueueDisplay_Novsync *= inv;
			}
			else
			{
				frameQueueDisplay_Full = 0.0f;
				frameQueueDisplay_Novsync = 0.0f;
			}

			frameQueueDisplayElapse = 0.0f;
			timerElapseFrameDisplay = timerElapseFrameCount;
			timerElapseFrameCount = 0;
		}
	}

	clocksAtLastFrame = TTimerManager::GetClocks();

	if (elapsed != 0.0 || IStandard->base.pIF->pDynamicParams->timerUpdateWhileFrozen)
	{




		TTimerManager::PushGroup(__FILE__, __LINE__, TIMERCAT_DEBUG);
		TTimerManager::PushTimer(__FILE__, __LINE__, "ResetProfilers");

		TTimerManager::Update(-1);


		TTimerManager::PopTimer(__FILE__, __LINE__);
		TTimerManager::PopGroup(TIMERCAT_DEBUG);
	}




}
// Draws watches and messages and, if enabled, health bars for up to 3 enemies the player could target.
void TGameInterface::Render(bool drawHUD) // FUNCTION: SHH 0x1020bbe0
{
	if (!IStandard->base.pIF->pDynamicParams->showNoText)
	{
		if (drawHUD && gGame->GetGameState() == TGAMESTATE_GAME)
			Render_HUD();
		if (gGame->GetGameState() == TGAMESTATE_GAME) {} // R36: the original tests the state again with a body that compiles to nothing (X360 _d: line 441 loads it, 442-444 emit no code); the state compared is not recorded
		if (gGame->InMenuState())
			return;

		Render_Watches();
	}

	Render_Messages(IStandard->base.pIF->pDynamicParams->showNoText);

	if (IStandard->base.pIF->pDynamicParams->showNoText)
		return;

	ICharacter* pPlayer = static_cast<ICharacter*>(TGO::GetPlayer());
	if (IStandard->base.pIF->pDynamicParams->drawHealth && pPlayer && !IStandard->base.pIF->pDynamicParams->showNoText)
	{
		TArray<int> dHealthTargets;
		TTargetFinder* pTargetFinder = pPlayer->pScriptData->m_pTargetFinder;
		int count = pTargetFinder->NumProspects(0);
		for (int i = 0; i < count; i++)
		{
			dHealthTargets.Add(pTargetFinder->GetProspectId(0, i));
		}

		TStatusBarColorSet colors;
		colors.text.Set(1.0f, 0.0f, 1.0f, 0.0f);
		colors.border.Set(1.0f, 1.0f, 1.0f, 1.0f);
		colors.inner[0].Set(1.0f, 1.0f, 1.0f, 1.0f);
		colors.inner[1].Set(1.0f, 1.0f, 0.0f, 0.0f);

		ICharacter* pPlayerCharacter = static_cast<ICharacter*>(TGO::GetPlayer());
		int pos = 0;
		for (int i = 0; i < dHealthTargets.Length(); i++)
		{
			ICharacter* pCharacter = rtti_cast<ICharacter>(gGame->m_pManagerObject->ObjectById(dHealthTargets[i], false));
			if (!pCharacter)
				continue;

			if (++pos > 3)
				break;

			TRGBA color(1.0f, 1.0f, 1.0f, 1.0f);
			if (pCharacter->id == pPlayerCharacter->pScriptData->pState->pLocals->stalkTarget)
			{
				color.Set(1.0f, 1.0f, 1.0f, 0.0f);
			}
			else if (pos == 1)
			{
				color.Set(1.0f, 1.0f, 0.0f, 1.0f);
			}

			colors.border = color;
			colors.inner[0] = color;

			TCharState* pState = pCharacter->pScriptData->pState;
			DrawStatusBar(pCharacter->m_instanceName.ToCharPtr(), pos, pCharacter->Health_Get(), pCharacter->Health_GetMax(), colors);
		}
	}































}
// Stops displaying the watch for an address. Returns false if there is none.
bool TGameInterface::RemoveWatch(const void* pAddress) // FUNCTION: SHH 0x1020c180
{
	TWatch* pCur = pWatch;
	TWatch* pPrev = 0;
	while (pCur && pCur->pAddress != pAddress)
	{
		pPrev = pCur;
		pCur = pCur->pNext;
	}

	if (!pCur) return false;

	if (pPrev)
		pPrev->pNext = pCur->pNext;
	else
		pWatch = pCur->pNext;
	delete pCur;
	return true;
}
void TGameInterface::AddReaction(const TReactionDesc& desc) // FUNCTION: SHH 0x1020c230
{
	if (nReaction < 3)
		dReaction[nReaction++] = desc;
	else
	{
		for (int i = 0; i < 2; ++i)
			dReaction[i] = dReaction[i + 1];
		dReaction[2] = desc;
	}
}

// Adds a watch that displays the string, integer or float at an address. The address must stay valid until the
// watch is removed. Returns false if it is already watched.
bool TGameInterface::InsertWatch(const void* address, int type, const TString& desc) // FUNCTION: SHH 0x1020c2e0
{
	for (TWatch* pCur = pWatch; pCur; pCur = pCur->pNext)
		if (pCur->pAddress == address) return false;
	TWatch* pNew = new TWatch;
	pNew->type = type;
	pNew->pAddress = (void*)address;
	pNew->desc = desc;
	pNew->pNext = pWatch;
	pWatch = pNew;
	return true;



}
void TGameInterface::Render_Messages(bool onlyGameplay) // FUNCTION: SHH 0x1020c3c0
{
	int nLinesTimed = 0;
	int nLinesImmediate = 0;
	TMessage* pScan;
	for (pScan = pTimed; pScan; pScan = pScan->pNext)
		nLinesTimed += pScan->Format();
	for (pScan = pImmediate; pScan; pScan = pScan->pNext)
		nLinesImmediate += pScan->Format();

	float w, h;
	TRndDeviceManager::GetCanvasResolution(w, h, NULL);
	int maximumRows = static_cast<int>((h - 20.0) / 16.0);
	int iRow = nLinesTimed + nLinesImmediate;
	if (iRow > maximumRows)
		iRow = maximumRows;
	int x = 10;
	int y = static_cast<int>(h - 10.0 - static_cast<float>(iRow * 16));
	float scale = TRndFont::GetDesiredScaleX(NULL, 8);
	TArray<TMessage*> dMessage;
	int j, i;
	if (!onlyGameplay)
	{
		for (pScan = pImmediate; pScan; pScan = pScan->pNext)
			dMessage.Add(pScan);
		for (j = dMessage.Length() - 1; j >= 0; j--)
		{
			pScan = dMessage[j];
			TRGBA color;
			if (pScan->color == TRGBA(-1.0f, 0.0f, 0.0f, 0.0f))
				color = TRGBA(1.0f, 1.0f, 0.0f, 1.0f);
			else
				color = pScan->color;
			for (i = 0; i < pScan->dDisplay.Length(); i++)
			{
				if (y > 0)
					TRndFont::DrawASCIIString(static_cast<float>(x), static_cast<float>(y), *pScan->dDisplay[i], TColor(color), scale, scale, -1, -1);
				y += 16;
			}
		}
		dMessage.Clear();
	}

	for (pScan = pTimed; pScan; pScan = pScan->pNext)
	{
		if (!onlyGameplay || pScan->treatAsGameplayText)
			dMessage.Add(pScan);
	}
	for (j = dMessage.Length() - 1; j >= 0; j--)
	{
		pScan = dMessage[j];
		TRGBA color;
		if (pScan->color == TRGBA(-1.0f, 0.0f, 0.0f, 0.0f))
			color = TRGBA(1.0f, 1.0f, 1.0f, 0.0f);
		else
			color = pScan->color;
		for (i = 0; i < pScan->dDisplay.Length(); i++)
		{
			if (y > 0)
				TRndFont::DrawASCIIString(static_cast<float>(x), static_cast<float>(y), *pScan->dDisplay[i], TColor(color), scale, scale, -1, -1);
			y += 16;
			if (static_cast<float>(y) > h)
				return;
		}
	}















}
void TGameInterface::Render_Watches() // FUNCTION: SHH 0x1020ca90
{
	TWatch* pW = pWatch;
	float w, h;
	TRndDeviceManager::GetCanvasResolution(w, h, NULL);
	int y = static_cast<int>(h - 10.0 - 16.0);
	int x = static_cast<int>(w - 10.0);
	int fontWidth = 8;
	int charHeight = 14;
	float scaleX = static_cast<float>(fontWidth) / 15.0;
	float scaleY = static_cast<float>(charHeight - 3) / 24.0;
	while (pW && y > 10)
	{
		TString message("(%s) ", *pW->desc);
		switch (pW->type)
		{
		case TWatch::type_string:
			message.Append(TString("%s", ((TString*)pW->pAddress)->GetBufPtr()));
			break;
		case TWatch::type_int:
			message.Append(TString("%d, 0x%X", *(int*)pW->pAddress, *(int*)pW->pAddress));
			break;
		case TWatch::type_float:
			message.Append(TString("%7.2f", *(float*)pW->pAddress));
			break;
		default:
			ASSERTMSG(0, "Unhandled");
			break;
		}
		TRndFont::DrawASCIIString(static_cast<float>(x - message.Length() * fontWidth), static_cast<float>(y), *message, TColor(255, 255, 255, 255), scaleX, scaleY, -1, -1);
		y -= 16;
		pW = pW->pNext;
	}
}
// Does nothing.
void TGameInterface::Render_HUD() // FUNCTION: SHH 0x1020cd80
{
	// The PC build's body is empty.
}

// Deletes all messages of a list and leaves the list empty.
void TGameInterface::DeleteList(TMessage*& pList) // FUNCTION: SHH 0x1020cd90
{
	while (pList)
	{
		TMessage* pNext = pList->pNext;
		delete pList;
		pList = pNext;
	}
}

// Shows timers that spike above 5 times their average and, below 30 FPS, up to four of the slowest timers.
void TGameInterface::DrawSpikeWarnings() // FUNCTION: SHH 0x1020ce00
{
	int x = 0;
	int y = 0;
	int displayWidth;
	int drawSpikeTimerCount;
	char display[256];
	int timersIndex;
	TRectangle safeRect;
	TRnd2DPrim::GetSafeRect(safeRect, false);
	int displayHeight = static_cast<int>(TRndFont::GetHeight(NULL, 0.5f));
	TTimerManagerContext* pTimer = TTimerManager::GetTimerContext();
	TTimer* pTimerChild;
	int index;

	for (index = 0; index < 16; index++)
	{
		for (pTimerChild = pTimer->dGroup[index].pChild; pTimerChild; pTimerChild = pTimerChild->pSibling)
		{
			if (pTimerChild->enabled && pTimerChild->results.aveTime > 2.0 && pTimerChild->results.aveTime * 5.0 < pTimerChild->results.time)
			{
				bool timerAlreadyExists = false;
				for (timersIndex = 0; timersIndex < 4; timersIndex++)
				{
					if (m_pSpikeTimers[timersIndex] && pTimerChild == m_pSpikeTimers[timersIndex] && m_pSpikeDisplayTimes[timersIndex] > TGO::GetTotalElapsedGameTime())
					{
						timerAlreadyExists = true;
						break;
					}
				}

				if (!timerAlreadyExists)
				{
					bool roomToInsert = false;
					for (timersIndex = 0; timersIndex < 4; timersIndex++)
					{
						if (!m_pSpikeTimers[timersIndex] || TGO::GetTotalElapsedGameTime() >= m_pSpikeDisplayTimes[timersIndex])
						{
							m_pSpikeTimers[timersIndex] = NULL;
							roomToInsert = true;
						}
					}
					if (!roomToInsert)
						break;

					int writeIndex = 0;
					int readIndex = writeIndex;
					while (readIndex < 4)
					{
						if (m_pSpikeDisplayTimes[readIndex] != 0.0)
						{
							if (writeIndex != readIndex)
							{
								m_pSpikeTimers[writeIndex] = m_pSpikeTimers[readIndex];
								m_pSpikeDisplayTimes[writeIndex] = m_pSpikeDisplayTimes[readIndex];
								m_pSpikeValues[writeIndex] = m_pSpikeValues[readIndex];
							}
							writeIndex++;
						}
						readIndex++;
					}

					for (writeIndex = 0; writeIndex < 4; writeIndex++)
					{
						if (!m_pSpikeTimers[writeIndex] || (pTimerChild->results.time > m_pSpikeValues[writeIndex] && m_pSpikeValues[writeIndex] == TGO::GetTotalElapsedGameTime() + 5.0f))
							break;
					}
					if (writeIndex < 4)
					{
						for (readIndex = 3; readIndex > writeIndex; readIndex--)
						{
							m_pSpikeTimers[readIndex] = m_pSpikeTimers[readIndex - 1];
							m_pSpikeDisplayTimes[readIndex] = m_pSpikeDisplayTimes[readIndex - 1];
							m_pSpikeValues[readIndex] = m_pSpikeValues[readIndex - 1];
						}
						m_pSpikeTimers[writeIndex] = pTimerChild;
						m_pSpikeDisplayTimes[writeIndex] = TGO::GetTotalElapsedGameTime() + 5.0;
						m_pSpikeValues[writeIndex] = pTimerChild->results.time;
					}
				}
			}
		}
	}

	drawSpikeTimerCount = 0;
	for (timersIndex = 0; timersIndex < 4; timersIndex++)
	{
		if (m_pSpikeTimers[timersIndex] && m_pSpikeTimers[timersIndex]->enabled && m_pSpikeDisplayTimes[timersIndex] > TGO::GetTotalElapsedGameTime())
			drawSpikeTimerCount++;
	}

	displayWidth = static_cast<int>(TRndFont::GetASCIIStringWidth(NULL, "100.0->100.0 BigFatLongString", 0.5f));
	x = static_cast<int>(safeRect.x + safeRect.width - static_cast<float>(displayWidth));
	if (drawSpikeTimerCount > 0)
	{
		y = static_cast<int>(safeRect.y);
		TRndFont::DrawASCIIString(static_cast<float>(x), static_cast<float>(y), "SPIKES", TColor(255, 0, 255, 0), 0.5f, 0.5f, -1, -1);
		int arrayIndex;
		int drawIndex = 1;
		for (arrayIndex = 0; arrayIndex < 4; arrayIndex++)
		{
			if (m_pSpikeTimers[arrayIndex] && m_pSpikeTimers[arrayIndex]->enabled && m_pSpikeDisplayTimes[arrayIndex] > TGO::GetTotalElapsedGameTime())
			{
				sprintf(display, "%5.2f->%5.2f %s", m_pSpikeTimers[arrayIndex]->results.aveTime, m_pSpikeValues[arrayIndex], m_pSpikeTimers[arrayIndex]->desc);
				TRndFont::DrawASCIIString(static_cast<float>(x + 5), static_cast<float>(y + displayHeight * drawIndex++ + 2), display, TColor(255, 0, 255, 0), 0.5f, 0.5f, -1, -1);
			}
		}
	}

	if (gGame->m_pUI->frameQueueDisplay_Full < 30.0)
	{
		if (TGO::GetTotalElapsedGameTime() > m_showLowFPSTimer)
		{
			m_showLowFPSDisplaySwap = 0.0f;
			m_numberOfElementsToShow = 0;
		}
		m_showLowFPSTimer = TGO::GetTotalElapsedGameTime() + 3.0;
	}

	if (m_showLowFPSTimer != 0.0 && m_showLowFPSTimer > TGO::GetTotalElapsedGameTime())
	{
		int numberToShow;
		if (TGO::GetTotalElapsedGameTime() > m_showLowFPSDisplaySwap)
		{
			m_showLowFPSDisplaySwap = TGO::GetTotalElapsedGameTime() + 1.0;
			int timersIndex;
			for (timersIndex = 0; timersIndex < 4; timersIndex++)
				m_pSlowestTimers[timersIndex] = NULL;
			TTimerManagerContext* pTimer = TTimerManager::GetTimerContext();
			int index;
			int timersIndex2;
			for (index = 0; index < 16; index++)
			{
				for (pTimerChild = pTimer->dGroup[index].pChild; pTimerChild; pTimerChild = pTimerChild->pSibling)
				{
					if (pTimerChild->enabled)
					{
						for (timersIndex = 0; timersIndex < 4; timersIndex++)
						{
							if (!m_pSlowestTimers[timersIndex] || m_pSlowestTimers[timersIndex]->results.time < pTimerChild->results.time)
							{
								for (timersIndex2 = 3; timersIndex2 > timersIndex; timersIndex2--)
								{
									m_pSlowestTimers[timersIndex2] = m_pSlowestTimers[timersIndex2 - 1];
									m_pSlowestValues[timersIndex2] = m_pSlowestValues[timersIndex2 - 1];
								}
								m_pSlowestTimers[timersIndex] = pTimerChild;
								m_pSlowestValues[timersIndex] = pTimerChild->results.time;
								break;
							}
						}
					}
				}
			}
			m_lowFPSTimeTotal = 0.0f;
			m_numberOfElementsToShow = 0;
			timersIndex = 0;
			numberToShow = 0;
			for (; timersIndex < 4 && pTimer->root.results.time * 0.25 > m_lowFPSTimeTotal; timersIndex++)
			{
				if (m_pSlowestTimers[timersIndex] && m_pSlowestTimers[timersIndex]->enabled)
				{
					m_lowFPSTimeTotal += m_pSlowestTimers[timersIndex]->results.time;
					m_numberOfElementsToShow++;
					m_lowFPSRootTimer = pTimer->root.results.time;
				}
			}
		}

		if (m_numberOfElementsToShow > 0)
		{
			y += displayHeight * 5 + 12;
			if (TGO::IsGameFrozen())
			{
				sprintf(display, "%2.1f FPS, %2.1f%% spent in:", m_frozenFPS, (m_lowFPSTimeTotal * 100.0) / m_lowFPSRootTimer);
			}
			else
			{
				sprintf(display, "%2.1f FPS, %2.1f%% spent in:", gGame->m_pUI->frameQueueDisplay_Full, (m_lowFPSTimeTotal * 100.0) / m_lowFPSRootTimer);
				m_frozenFPS = gGame->m_pUI->frameQueueDisplay_Full;
			}
			TRndFont::DrawASCIIString(static_cast<float>(x), static_cast<float>(y), display, TColor(255, 0, 255, 0), 0.5f, 0.5f, -1, -1);
			for (timersIndex = 0; timersIndex < m_numberOfElementsToShow; timersIndex++)
			{
				if (m_pSlowestTimers[timersIndex] && m_pSlowestTimers[timersIndex]->enabled)
				{
					sprintf(display, "%5.2f %s", m_pSlowestValues[timersIndex], m_pSlowestTimers[timersIndex]->desc);
					TRndFont::DrawASCIIString(static_cast<float>(x + 5), static_cast<float>(y + (timersIndex + 1) * displayHeight + 2), display, TColor(255, 0, 255, 0), 0.5f, 0.5f, -1, -1);
				}
			}
		}
	}











































}

// Adds up the memory of each group and compares it with the budget, but never draws a warning.
void TGameInterface::DrawBudgetWarnings() // FUNCTION: SHH 0x1020dbe0
{
	enum { MaxMemCategoryNum = 256 };
	const TMemoryCategory* dCategory[MaxMemCategoryNum];
	unsigned int nCategory = 0;
	int debugBytesPerAlloc;
	const TMemoryCategory* pCat = Mem_QueryCategory(debugBytesPerAlloc);
	while (pCat)
	{
		ASSERTMSG(nCategory <= MaxMemCategoryNum, "Out of memory categories!");
		dCategory[nCategory] = pCat;
		nCategory++;
		pCat = pCat->pNext;
	}
	float perMegabyte = 1.0f / (1024.0f * 1024.0f);
	float pBudget[MEMORYGROUP_MAX];
	TGCoreInterface::GetGCoreInterface()->QueryMemoryBudgets(pBudget, false, false);
	for (int i = 0; i < MEMORYGROUP_MAX; i++)
	{
		if (pBudget[i] > 0.0)
		{
			int total = 0;
			for (int j = 0; j < (int)nCategory; j++)
			{
				pCat = dCategory[j];
				if (pCat->current && pCat->group == i)
				{
					total += pCat->current;
				}
			}
			if (static_cast<float>(total) * perMegabyte > pBudget[i])
			{
				char msg[256];
				StrCpy(msg, GetBudgetMemoryGroupName((TMemoryGroup)i));
			}
		}
	}
}
// Draws the gameplay info text in white near the top left, broken into lines between words.
void TGameInterface::DrawOverlay_Gameplay(const char* string, TGameInterface::TOverlay& overlay) // FUNCTION: SHH 0x1020df10
{
	float ScreenWidth, ScreenHeight;
	TRndDeviceManager::GetCanvasResolution(ScreenWidth, ScreenHeight, 0);

	const float ScaleX = 0.75f;
	const float ScaleY = 0.75f;
	const int charWidth = (int)(ScaleX * 15.0);
	const int charHeight = (int)(TRndFont::GetHeight(0, ScaleY) + 0.5);
	const int UpperLeftX = 0;
	const int UpperLeftY = 20;
	const int LineSpacing = 1;
	const int ScreenBorderWidthL = 60;
	const int ScreenBorderWidthR = 150;
	const int ScreenBorderHeight = 40;
	const int WindowBorderWidth = 10;
	const int WindowBorderHeight = 10;

	TRectangle InfoWindowRect(UpperLeftX, UpperLeftY, overlay.w, overlay.h);

	if (InfoWindowRect.x < ScreenBorderWidthL)
		InfoWindowRect.x = ScreenBorderWidthL;
	if (InfoWindowRect.y < ScreenBorderHeight)
		InfoWindowRect.y = ScreenBorderHeight;
	if (InfoWindowRect.x + InfoWindowRect.width >= ScreenWidth - ScreenBorderWidthR)
		InfoWindowRect.width = ScreenWidth - ScreenBorderWidthR - InfoWindowRect.x;
	if (InfoWindowRect.y + InfoWindowRect.height >= ScreenHeight - ScreenBorderHeight)
		InfoWindowRect.height = ScreenHeight - ScreenBorderHeight - InfoWindowRect.y;

	TRectangle InfoTextRect(InfoWindowRect.x + WindowBorderWidth, InfoWindowRect.y + WindowBorderHeight, InfoWindowRect.width - 2 * WindowBorderWidth, InfoWindowRect.height - 2 * WindowBorderHeight);

	const int charsPerLine = (int)(InfoTextRect.width / (float)charWidth);
	int MaxWidth = 0;
	int Height = -LineSpacing;
	TArray<TString> dDisplay;
	char temp[1024];
	const char* pSrc = string;
	int length = StrLen(string);
	while (length)
	{
		Height += charHeight + LineSpacing;
		while (length && (*pSrc == ' ' || *pSrc == '\n'))
		{
			length--;
			pSrc++;
		}

		int useLength = 0;
		bool newLine = false;
		for (useLength = 0; useLength < length && useLength < charsPerLine; useLength++)
		{
			if (pSrc[useLength] == '\n' || pSrc[useLength] == '\r')
			{
				useLength++;
				newLine = true;
				break;
			}
		}
		if (!newLine && useLength != length)
		{
			int i;
			for (i = useLength - 1; i >= 0; i--)
			{
				if (pSrc[i] == ' ')
					break;
			}
			if (i > 0)
				useLength = i;
		}

		MemCpy(temp, pSrc, useLength);
		temp[useLength] = 0;
		dDisplay.Add(TString(temp));
		if (useLength + 1 > MaxWidth)
			MaxWidth = useLength + 1;

		pSrc += useLength;
		length -= useLength;
	}

	if ((float)Height <= InfoTextRect.height)
	{
		InfoTextRect.height = (float)Height;
		InfoWindowRect.height = InfoTextRect.height + 2 * WindowBorderHeight;
	}
	else
	{
		InfoTextRect.height = (float)Height;
		InfoWindowRect.height = InfoTextRect.height + 2 * WindowBorderHeight;
		if (InfoWindowRect.y + InfoWindowRect.height >= ScreenHeight - ScreenBorderHeight)
			InfoWindowRect.height = ScreenHeight - ScreenBorderHeight - InfoWindowRect.y;
		InfoTextRect.height = InfoWindowRect.height - WindowBorderHeight;
	}

	int ActualWidth = MaxWidth * charWidth;
	if (InfoTextRect.width > (float)ActualWidth)
	{
		InfoTextRect.width = (float)ActualWidth;
		InfoWindowRect.width = InfoTextRect.width + 2 * WindowBorderWidth;
	}

	int TextY = (int)InfoTextRect.y;
	TColor textColor(255, 255, 255, 255);
	for (int i = 0; i < dDisplay.Length(); i++)
	{
		TRndFont::DrawASCIIString(InfoTextRect.x, (float)TextY + 50.0, dDisplay[i].GetBufPtr(), textColor, ScaleX, ScaleY, -1, -1);
		TextY += charHeight + LineSpacing;
	}
}


















































// Draws the debug status lines at the right edge: the frame rate, timer spikes, the time scale, the camera
// mode, and which cheats and debug switches are on. The "left" argument is not used.
void TGameInterface::DrawOverlay_Misc(bool left, const TRGBA& color, TGameInterface::TOverlay& overlay) // FUNCTION: SHH 0x1020e670
{
	if (IStandard->base.pIF->pDynamicParams->drawFPS)
	{
		char buffer[256];
		sprintf(buffer, "FPS : %6.2f", gGame->m_pUI->frameQueueDisplay_Full);
		DrawOverlay_String(buffer, color, false, overlay, 0, true);
		if (gGame->m_pUI->frameQueueDisplay_Full != gGame->m_pUI->frameQueueDisplay_Novsync)
		{
			char buffer[256];
			sprintf(buffer, "(novsync) : %6.2f", gGame->m_pUI->frameQueueDisplay_Novsync);
			DrawOverlay_String(buffer, color, false, overlay, 0, false);
		}
	}

	if (TGO::GetTotalElapsedGameTime() > 1.0f)
	{
		DrawSpikeWarnings();
		DrawBudgetWarnings();
	}

	if (gGame->m_pManagerTime->QueryApplyTimescale() != 1.0f)
		DrawOverlay_String(TString("Timescale: %.2f", gGame->m_pManagerTime->QueryApplyTimescale()).GetBufPtr(), color, false, overlay, 0, false);

	if (IStandard->base.pIF->pDynamicParams->testDynamicLight)
		DrawOverlay_String("Test dyn light <Alt-L>", color, false, overlay, 0, false);

	if (IStandard->base.pIF->pDynamicParams->flagDebug)
		DrawOverlay_String("[flag debug]", color, false, overlay, 0, false);

	if (!IStandard->base.pIF->pDynamicParams->gravity)
		DrawOverlay_String("Gravity off", color, false, overlay, 0, false);

	if (!IStandard->base.pIF->pDynamicParams->chunkPhysics)
		DrawOverlay_String("Chunk physics off", color, false, overlay, 0, false);

	if (!IStandard->base.pIF->pDynamicParams->conRenderOptions.particles)
		DrawOverlay_String("Particles off <Alt-P>", color, false, overlay, 0, false);

	if (IStandard->base.pIF->pDynamicParams->aiDisabled)
		DrawOverlay_String("AI Disabled <Ctrl-B>", color, false, overlay, 0, false);

	if (IStandard->base.pIF->pDynamicParams->armageddon)
		DrawOverlay_String("Armageddon", color, false, overlay, 0, false);

	if (IStandard->base.pIF->pDynamicParams->godMode)
		DrawOverlay_String("God Mode", color, false, overlay, 0, false);

	if (IStandard->base.pIF->pDynamicParams->deathMode)
		DrawOverlay_String("You are Walking Death", color, false, overlay, 0, false);

	if (IStandard->base.pIF->pDynamicParams->everythingEquipable)
		DrawOverlay_String("Everything Equippable", color, false, overlay, 0, false);

	if (IStandard->base.pIF->pDynamicParams->ffAllCinematics)
		DrawOverlay_String("All Cinematics FF", color, false, overlay, 0, false);

	if (IStandard->base.pIF->pDynamicParams->noMusic)
		DrawOverlay_String("Music disabled", color, false, overlay, 0, false);

	if (!TGO::PlayCinematics())
		DrawOverlay_String("Cinematics disabled", color, false, overlay, 0, false);

	if (((ICinematicsManager*)ICinematicsManager::GetSingleton())->IsPaused())
		DrawOverlay_String("Cinematics paused", color, false, overlay, 0, false);

	if (TGO::PlayerOnly())
		DrawOverlay_String("Player only", color, false, overlay, 0, false);

	if (TGO::Interface_MasterCamera())
	{
		if (TGO::Interface_MasterCamera()->Debug_IsCameraLocked())
			DrawOverlay_String("Camera LOCKED for debug <Ctrl-H>", color, false, overlay, 0, false);
		if (TGO::Interface_MasterCamera()->IsCameraLocked())
			DrawOverlay_String("Camera LOCKED by game", color, false, overlay, 0, false);
		if (TGO::Interface_MasterCamera()->Debug_GetCameraModeName())
			DrawOverlay_String(TGO::Interface_MasterCamera()->Debug_GetCameraModeName(), color, false, overlay, 0, false);
	}
}











// Draws a line of debug text at the left or right edge of the screen and moves that side's position down for
// the next line. The drawScreenText setting scales the text, and 0 hides it. Large text is 1.4 times bigger.
void TGameInterface::DrawOverlay_String(const char* value, const TRGBA& color, bool leftSide, TGameInterface::TOverlay& overlay, int indent, bool large) // FUNCTION: SHH 0x1020ec30
{
	float scale = IStandard->base.pIF->pDynamicParams->drawScreenText;
	if (scale == 0.0)
		return;

	if (large)
		scale *= 1.4f;

	float yScale, xScale;
	xScale = scale * 8.0 / 15.0;
	yScale = scale * 12.0 / 24.0;

	if (leftSide)
	{
		TRndFont::DrawASCIIString(static_cast<float>(IStandard->base.pIF->pDynamicParams->drawBorderX + indent * 8 + 30), overlay.leftY, value, TColor(color), xScale, yScale, -1, -1);
		overlay.leftY += static_cast<float>(static_cast<int>(scale * 16.0));
	}
	else
	{
		int w = static_cast<int>(TRndFont::GetASCIIStringWidth(NULL, value, xScale));
		TRndFont::DrawASCIIString(overlay.w - 30.0 - static_cast<float>(IStandard->base.pIF->pDynamicParams->drawBorderX) - static_cast<float>(w) - static_cast<float>(indent * 8), overlay.rightY, value, TColor(color), xScale, yScale, -1, -1);
		overlay.rightY += static_cast<float>(static_cast<int>(scale * 16.0));
	}
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x10210390 ??1TReactionDescDetailed@@QAE@XZ
// FUNCTION: SHH 0x10210490 ??1TReactionDesc@@QAE@XZ
// FUNCTION: SHH 0x10210540 ??4TReactionDesc@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10210650 ??1?$TArray@PAUTMessage@@@@UAE@XZ
// FUNCTION: SHH 0x10210740 ?Clear@?$TArray@PAUTMessage@@@@QAEXXZ
// FUNCTION: SHH 0x102107c0 ?OnHeapSwitch@?$TArray@PAUTMessage@@@@UAEXXZ
// FUNCTION: SHH 0x10210800 ?OnHeapReset@?$TArray@PAUTMessage@@@@UAEXXZ
// FUNCTION: SHH 0x102108c0 ?Add@?$TArray@PAUTMessage@@@@QAEHABQAUTMessage@@@Z
// FUNCTION: SHH 0x10210a20 ??_E?$TArray@PAUTMessage@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10210a60 ?At@?$TArray@PAUTString@@@@QAEAAPAUTString@@H@Z
// FUNCTION: SHH 0x10210c40 ?At@?$TArray@PAUTMessage@@@@QAEAAPAUTMessage@@H@Z
// FUNCTION: SHH 0x10210d30 ?Expand@?$TArray@PAUTMessage@@@@AAEXH@Z
// FUNCTION: SHH 0x10210dd0 ?MoveToNewBuffer@?$TArray@PAUTMessage@@@@AAEXXZ
// FUNCTION: SHH 0x10210e80 ?SetAllocLength@?$TArray@PAUTMessage@@@@QAEXH@Z
// FUNCTION: SHH 0x10211030 ?Allocate@?$TArray@PAUTMessage@@@@CAPAPAUTMessage@@H@Z
// FUNCTION: SHH 0x10211080 ?Erase@?$TArray@PAUTMessage@@@@QAEXPAPAUTMessage@@0@Z














#include "TargetFinder.h"
// FUNCTION: SHH 0x10210b50 ?At@?$TArray@UTGTargetProspect@@@@QBEABUTGTargetProspect@@H@Z

