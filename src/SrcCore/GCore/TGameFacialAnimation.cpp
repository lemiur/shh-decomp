#include <Slayer\standard\StdEmotion.h>
#include "TGameFacialAnimation.h"
#include "../../Slayer/Engine/EAnimation/SceneFacialAnimation.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "StdPhoneme.h"
#include "StdIDString.hpp"
#include "StdMap.h"
#include "GObjects/DialogueEngine.h"
#include "GObjects/GO.h"
#include "../GMesh/GMAnimMesh.h"
// GLOBAL: SHH 0x11aa4be8
TEmotionSystem TGameFacialAnimation::m_EmotionSystem;
enum { FACIAL_GROUP_MOUTH = 3, FACIAL_GROUP_HEAD = 4 };
// GLOBAL: SHH 0x11aa3be0
TPhonemeInfo TGameFacialAnimation::m_phonemeInfo[256];
#include "XMLDataLoader.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"
#include "StdTextReader.h"
#include <stdio.h>
static inline TEInterface* IEngine() { return IStandard->base.pIF; }
// include: c:\slayer\PC
#include "GSound.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"





































void TGameFacialAnimation::PreCache() // FUNCTION: SHH 0x10872eb0
{
	IEngine()->pRes->PreCache("VisemeMapping.csv", RESOURCETYPE_CSVFILE, 0);


	if (IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryResourceExists("EmotionSystem", RESOURCETYPE_BINARY_XML))

		IEngine()->pRes->PreCache("EmotionSystem", RESOURCETYPE_BINARY_XML, 0);

	else

		IEngine()->pRes->PreCache("EmotionSystem", RESOURCETYPE_XML, 0);

}


bool TGameFacialAnimation::InitData() // FUNCTION: SHH 0x10873070
{
	return InitPhonemeData() && InitEmotionSystem();
}




bool TGameFacialAnimation::InitPhonemeData() // FUNCTION: SHH 0x108730b0
{
	TString fileName("%s\\%s", "Animation\\FacialTables", "VisemeMapping.csv");
	TTextReaderParams readerParams(",", "'\"", " \t", "#");
	readerParams.bReturnSeparators = false;
	readerParams.bIgnoreEmptyLines = true;
	TResource<TTextReader> pText;
	IEngine()->pRes->GetResource(pText, fileName, RESOURCETYPE_CSVFILE);
	IEngine()->Res()->Lock(pText.m_pResBase, &readerParams);
	if (!pText.IsPtrValid() || !pText->m_bInitialized)
	{
		printf("ERROR: Couldn't load viseme map file '%s'\n", "VisemeMapping.csv");
		return false;
	}
	for (unsigned int i = 0; i < pText->nLines; ++i)
	{
		const char* phoneme = pText->GetLineString(i, 0);
		if (!phoneme)
			continue;
		if (StrLen(phoneme) == 1)
		{
			unsigned int phonemeIndex = phoneme[0];
			const char* viseme = pText->GetLineString(i, 3);
			if (!viseme)
				continue;
			unsigned int visemeIndex = AToI(viseme);
			if (visemeIndex >= 0 && visemeIndex <= 255)
				m_phonemeInfo[phonemeIndex].m_iFrame = static_cast<unsigned char>(visemeIndex);
			const char* visibility = pText->GetLineString(i, 6);
			if (!visibility)
				continue;
			unsigned int visibilityIndex = AToI(visibility);
			if (visibilityIndex >= 0 && visibilityIndex < PHNVIS_NUM)
				m_phonemeInfo[phonemeIndex].m_eVisibility = static_cast<ePhonemeVisibility>(visibilityIndex);
			const char* phnType = pText->GetLineString(i, 7);
			if (!phnType)
				continue;
			unsigned int phnTypeIndex = AToI(phnType);
			if (phnTypeIndex >= 0 && phnTypeIndex < PHNTYPE_NUM)
				m_phonemeInfo[phonemeIndex].m_eType = static_cast<ePhonemeType>(phnTypeIndex);
			const char* column = pText->GetLineString(i, 8);
			if (!column)
				continue;
			unsigned int columnIndex = AToI(column);
			if (columnIndex >= 0 && columnIndex < 7)
				m_phonemeInfo[phonemeIndex].m_iColumn = static_cast<unsigned char>(columnIndex);
			const char* consonant = pText->GetLineString(i, 9);
			if (!consonant)
				continue;
			unsigned int consonantIndex = AToI(consonant);
			if (consonantIndex >= 0 && consonantIndex < 2)
				m_phonemeInfo[phonemeIndex].m_bConsonant = (consonantIndex == 1);
			const char* secondFrame = pText->GetLineString(i, 10);
			if (!secondFrame)
				continue;
			unsigned int secondFrameIndex = AToI(secondFrame);
			if (secondFrameIndex >= 0 && secondFrameIndex < 255)
				m_phonemeInfo[phonemeIndex].m_iSecondFrame = static_cast<unsigned char>(secondFrameIndex);
			m_phonemeInfo[phonemeIndex].m_bInitialized = true;
		}
	}
	return true;
}




















































bool TGameFacialAnimation::InitEmotionSystem() // FUNCTION: SHH 0x108734e0
{
	TFileName filePath;



	if ((IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->enableBinaryXML && IStandard->base.pIF->pRes->QueryPath("EmotionSystem", RESOURCETYPE_BINARY_XML, filePath)) || IStandard->base.pIF->pRes->QueryPath("EmotionSystem", RESOURCETYPE_XML, filePath))
	{
		TXMLDataLoader::XML_Deserialize("EmotionSystem", m_EmotionSystem, filePath, true);
		m_EmotionSystem.Init();

		return true;
	}

	return false;
}



























TGameFacialAnimation::TGameFacialAnimation() // FUNCTION: SHH 0x108735e0
	: m_rampOutInTime(0.1f), m_rampOutInRecip(10.0f), m_rampElapsed(0.0f),
	  m_bCurMoodRampingOut(false), m_durationActive(false), m_durationRemaining(0.0f),
	  m_headTrackDuringGestures(false), m_vLookAtLocation(0.4f),
	  m_headTrackingTempDisableCountdown(0.0f),
	  m_dbgLoc_Mouth(5.0f),
	  m_dbgLoc_Eyelid(m_dbgLoc_Mouth, 5.0f, TDebugGraph_Locator_Relative::X_POS),
	  m_dbgLoc_Brows(m_dbgLoc_Eyelid, 5.0f, TDebugGraph_Locator_Relative::X_POS),
	  m_dbgLoc_Glance(m_dbgLoc_Brows, 5.0f, TDebugGraph_Locator_Relative::X_POS),
	  m_dbgLoc_Head(m_dbgLoc_Glance, 5.0f, TDebugGraph_Locator_Relative::X_POS),
	  m_dbgGraph_Mouth(m_dbgLoc_Mouth), m_dbgGraph_Eyelid(m_dbgLoc_Eyelid),
	  m_dbgGraph_Brows(m_dbgLoc_Brows), m_dbgGraph_Glance(m_dbgLoc_Glance),
	  m_dbgGraph_Head(m_dbgLoc_Head)
{
	m_owner = 0;
	m_pFacialAnimation = 0;
	m_bHandOnlyMode = false;
	m_expressionTimer = 0.0f;
	m_expressionIndex = 0;
	m_pPhonemeData = 0;
	m_fCurrentTime = 0.0f;
	m_iCurrentPhoneme = 0;
	m_iLastPhoneme = 0;
	m_iCurrentWord = 0;
	m_initialized = false;
	m_bInDipthong = false;
	m_fDipthongStart = 0.0f;
	m_bInCinematic = false;
	m_bIsTalking = false;
	m_pSound = 0;
	for (int i = 0; i < CHANNEL_COUNT; ++i)
	{
		m_bIsAnimationImportant[i] = false;
		m_groupIDs[i] = -1;
		m_groupOldIDs[i] = -1;
		m_bIsChannelSet[i] = false;
	}
	m_iEyeDartID = -1;
	m_bHeadTrackBlocked = false;
	m_bHeadTrackingEnabled = false;
	m_bHeadTrackingOn = false;
	m_bHasTarget = false;
	m_HeadPoseSelector.SetPoseCounts_2Axis(3, 3);
	m_HeadPoseResults.Reset();
	m_fTargetOutOfViewTween = 0.0f;
	m_vLookAtLocation.Reset(TVector(0.0f, 0.0f, 0.0f));
	m_hndSkelInstance = 0;
	m_iHeadIndex = -1;
	m_iSightIndex = -1;
	m_bHeadReturnsToCenterWhenBeyondAngle = false;
	m_fTalkTimer = 0.0f;
	m_bWobbleHead = true;
	m_fWobblePitch = 0.0f;
	m_fWobbleYaw = 0.0f;
	m_IntendedWobblePitch = 0.0f;
	m_WobblePitch = 0.0f;
	m_fPrevPitch = 0.0f;
	m_fPrevYaw = 0.0f;
}



















TGameFacialAnimation::~TGameFacialAnimation() // FUNCTION: SHH 0x10873df0
{
	delete m_pFacialAnimation;
	m_pFacialAnimation = 0;
}




bool TGameFacialAnimation::Init(TGMAnimMesh* owner, const char* EyeBalls, const char* EyeBrows, const char* Eyes, const char* Mouth, const char* Head) // FUNCTION: SHH 0x10873ea0
{
	if (owner && !m_initialized)
	{
		m_pFacialAnimation = TAnimationAPI::FacialAnimation_Init();
		m_owner = owner;
		m_initialized = m_owner->InitFacialAnimation(
			EyeBalls, EyeBrows, Eyes, Mouth, Head,
			&m_groupIDs[1], &m_groupIDs[0], &m_groupIDs[2], &m_groupIDs[3], &m_groupIDs[4],
			&m_groupOldIDs[1], &m_groupOldIDs[0], &m_groupOldIDs[2], &m_groupOldIDs[3], &m_groupOldIDs[4],
			&m_iEyeDartID);

		if (m_EmotionSystem.m_bInitialized)
		{
			m_CurrentMood = m_EmotionSystem.m_aFacialMoods.At(0);
			m_CurrentMood.Init();
			m_NextMood = m_EmotionSystem.m_aFacialMoods.At(0);
			m_NextMood.Init();
			m_durationActive = false;
			m_durationRemaining = 0.0f;
		}
		return true;
	}
	return false;
}

void TGameFacialAnimation::InitHeadTracking(void* hndSkelInstance, int nSightJoint, int nHeadJoint, int nLeftShoulderJoint, int nRightShoulderJoint) // FUNCTION: SHH 0x10873ff0
{
	m_hndSkelInstance = hndSkelInstance;
	m_iHeadIndex = nHeadJoint;
	m_iSightIndex = nSightJoint;
	if (m_hndSkelInstance && m_iHeadIndex != -1 && m_iSightIndex != -1)
	{
		m_bHeadTrackingEnabled = true;
	}
	m_bHasTarget = false;
	m_bHeadTrackingOn = false;


}























void TGameFacialAnimation::Tick(float elapsed) // FUNCTION: SHH 0x10874070
{
	if (m_bInCinematic && !m_bHandOnlyMode && m_pFacialAnimation)
	{
		Log(TString("Switching to hand animation mode"));
		SwitchToHandAnimation(0.16f);
	}
	else if (!m_bInCinematic && m_bHandOnlyMode)
	{
		RestoreFromHandAnimation(0.1f);
		Log(TString("Leaving hand animation mode"));
	}



	if (m_bInCinematic && m_pPhonemeData)
	{
		m_pFacialAnimation->SetAEToFAEInterp(3, 1.0f, 0.18f);
		m_pFacialAnimation->SetAEToFAEInterp(4, 1.0f, 0.18f);
	}


	if (m_pFacialAnimation && m_initialized)
	{
		TickPhonemePlayback(elapsed);
		TickEmotion(elapsed);
		UpdateHeadBob(elapsed);
		TickHead(elapsed);
		if (m_pFacialAnimation)
			m_pFacialAnimation->Tick(elapsed);

		if (TGO::GetCamera() && m_bFacialDebug)
		{
			TMatrix4 mtx;
			TAnimationAPI::Skel_GetBoneTransformInWorldSpace(m_hndSkelInstance, m_iSightIndex, mtx);
			TVector TweenRepPos = mtx.rl + mtx.rx * 2.0f + mtx.ry * 20.0f;
			mtx.rl = TweenRepPos;
			m_dbgLoc_Mouth.UpdateMatrix(mtx);
			float MouthInterp = m_pFacialAnimation->GetAEToFAEInterp(3);
			float EyeInterp = m_pFacialAnimation->GetAEToFAEInterp(2);
			float HeadInterp = m_pFacialAnimation->GetAEToFAEInterp(4);

			m_dbgGraph_Mouth.RenderNormalizedValue(MouthInterp);
			m_dbgGraph_Eyelid.RenderNormalizedValue(EyeInterp);
			m_dbgGraph_Head.RenderNormalizedValue(HeadInterp);
		}
	}
}










































void TGameFacialAnimation::SwitchToHandAnimation(float tweenTime) // FUNCTION: SHH 0x108746e0
{
	m_savePrevInterp_Brows = -1.0f;
	m_savePrevInterp_Head = -1.0f;
	m_savePrevInterp_Glance = -1.0f;
	m_savePrevInterp_Eyelids = -1.0f;
	m_savePrevInterp_Mouth = -1.0f;
	m_savePrevInterp_Brows = m_pFacialAnimation->GetAEToFAEInterp(0);
	m_savePrevInterp_Glance = m_pFacialAnimation->GetAEToFAEInterp(1);
	m_savePrevInterp_Eyelids = m_pFacialAnimation->GetAEToFAEInterp(2);
	m_pFacialAnimation->SetAEToFAEInterp(0, 0.0f, tweenTime);
	m_pFacialAnimation->SetAEToFAEInterp(2, 0.0f, tweenTime);
	m_pFacialAnimation->SetAEToFAEInterp(1, 0.0f, tweenTime);
	if (!m_pPhonemeData)
	{
		m_savePrevInterp_Mouth = m_pFacialAnimation->GetAEToFAEInterp(3);
		m_pFacialAnimation->SetAEToFAEInterp(3, 0.0f, tweenTime);
	}
	m_bHandOnlyMode = true;
}









void TGameFacialAnimation::RestoreFromHandAnimation(float tweenTime) // FUNCTION: SHH 0x10874870
{
	if (m_savePrevInterp_Brows != -1.0f)
		m_pFacialAnimation->SetAEToFAEInterp(0, m_savePrevInterp_Brows, tweenTime);
	if (m_savePrevInterp_Head != -1.0f)
		m_pFacialAnimation->SetAEToFAEInterp(4, m_savePrevInterp_Head, tweenTime);
	if (m_savePrevInterp_Glance != -1.0f)
		m_pFacialAnimation->SetAEToFAEInterp(1, m_savePrevInterp_Glance, tweenTime);
	if (m_savePrevInterp_Eyelids != -1.0f)
		m_pFacialAnimation->SetAEToFAEInterp(2, m_savePrevInterp_Eyelids, tweenTime);
	if (m_savePrevInterp_Mouth != -1.0f)
		m_pFacialAnimation->SetAEToFAEInterp(3, m_savePrevInterp_Mouth, tweenTime);
	m_savePrevInterp_Brows = -1.0f;
	m_savePrevInterp_Head = -1.0f;
	m_savePrevInterp_Glance = -1.0f;
	m_savePrevInterp_Eyelids = -1.0f;
	m_savePrevInterp_Mouth = -1.0f;
	m_bHandOnlyMode = false;
}













void TGameFacialAnimation::TickPhonemePlayback(float elapsed) // FUNCTION: SHH 0x10874a40
{
	if (m_pPhonemeData)
	{
		if (m_pSound && !m_pSound->IsPlaying() && !m_pSound->IsPreparing() && m_pSound->GetElapsedTimeSincePlay() > 0.2f)
		{
			StopPhonemeData();
			return;
		}

		if (m_pSound && m_pSound->IsPlaying())
		{
			m_fCurrentTime = m_pSound->GetElapsedTimeSincePlay();

			if (m_fCurrentTime >= 0.0f)
			{
				m_owner->SetDirty();

				bool bForce = false;
				bool bNewWord = TickWord();
				bool bNewPhoneme = TickPhoneme();

				if (m_pPhonemeData)
				{
					if (bNewPhoneme || bNewWord || m_bInDipthong)
					{
						TPhoneme* pPhoneme = m_pPhonemeData->GetPhoneme(static_cast<unsigned short>(m_iCurrentPhoneme));
						float fNextTime = 0.0f;

						unsigned char iCurrentViseme = pPhoneme->m_viseme;
						ePhonemeType eCurrentType = m_phonemeInfo[iCurrentViseme].m_eType;
						ePhonemeVisibility eCurrentVisibility = m_phonemeInfo[iCurrentViseme].m_eVisibility;

						if (m_iCurrentPhoneme < m_pPhonemeData->GetPhonemeCount() - 1)
						{
							TPhoneme* pPhonemeNext = 0;
							pPhonemeNext = m_pPhonemeData->GetPhoneme(static_cast<unsigned short>(m_iCurrentPhoneme + 1));
							fNextTime = pPhonemeNext->GetTime();

							if (eCurrentVisibility == PHNVIS_VISIBLE && m_phonemeInfo[pPhonemeNext->m_viseme].m_eVisibility != PHNVIS_VISIBLE && m_iCurrentPhoneme < m_pPhonemeData->GetPhonemeCount() - 2 && pPhonemeNext->m_viseme != 'X' && pPhonemeNext->m_viseme != 'x')
							{
								TPhoneme* pPhonemeNextNext = m_pPhonemeData->GetPhoneme(static_cast<unsigned short>(m_iCurrentPhoneme + 2));
								fNextTime = pPhonemeNextNext->GetTime();
							}
						}

						if (m_bInDipthong)
						{
							float fChangeTime = static_cast<float>((fNextTime - m_fDipthongStart) / 3.0 + m_fDipthongStart);
							if (m_fCurrentTime < fChangeTime)
								return;
						}

						float fConstantTween = 0.05f;
						float fPctTween = 0.35f;
						float fTweenTime = 0.06f;

						if (m_phonemeInfo[iCurrentViseme].m_iColumn <= 1 && eCurrentType != PHNTYPE_GLIDE)
						{
							fConstantTween = 0.0f;
							fPctTween = 0.25f;
							bForce = true;
						}
						else if (eCurrentType == PHNTYPE_GLIDE && eCurrentVisibility == PHNVIS_BARELY && !bNewWord)
						{
							fConstantTween = 0.15f;
							fPctTween = 0.35f;
							fTweenTime = 0.078f;
						}
						else if (eCurrentVisibility == PHNVIS_INVISIBLE && !bNewWord)
						{
							fConstantTween = 0.2f;
							fPctTween = 0.35f;
							fTweenTime = 0.078f;
						}
						else if (iCurrentViseme == 'x' || iCurrentViseme == 'X')
						{
							fConstantTween = 0.2f;
							fPctTween = 0.35f;
							fTweenTime = 0.096f;
						}

						float fPhonemeLength = fNextTime - m_fCurrentTime;

						if (eCurrentType == PHNTYPE_DIPTHONG)
						{
							fPctTween = 0.16f;
							if (m_bInDipthong)
							{
								Set(3, m_phonemeInfo[iCurrentViseme].m_iSecondFrame, 0.05f, 0.0f, true);
								m_bInDipthong = false;
								return;
							}
							else
							{
								m_bInDipthong = true;
								m_fDipthongStart = m_fCurrentTime;
							}
						}
						else
						{
							m_bInDipthong = false;
						}

						if (fTweenTime >= 0.05f || bForce)
						{
							SetViseme(iCurrentViseme, fTweenTime);
						}
					}
				}
			}
		}
	}
}



























































bool TGameFacialAnimation::TickPhoneme() // FUNCTION: SHH 0x10874f60
{
	bool bChanged = false;
	int iOld = m_iCurrentPhoneme;
	m_iLastPhoneme = iOld;
	int iNext = m_iCurrentPhoneme + 1;
	while (iNext >= m_pPhonemeData->GetPhonemeCount() || m_fCurrentTime >= m_pPhonemeData->GetPhoneme(static_cast<unsigned short>(iNext))->GetTime())
	{
		if (iNext >= m_pPhonemeData->GetPhonemeCount())
		{
			StopPhonemeData();
			return false;
		}
		bChanged = false;
		if (iNext < m_pPhonemeData->GetPhonemeCount() - 1 && m_iCurrentPhoneme >= 0)
		{
			TPhoneme* pCurrent = m_pPhonemeData->GetPhoneme(static_cast<unsigned short>(m_iCurrentPhoneme));
			TPhoneme* pTarget = m_pPhonemeData->GetPhoneme(static_cast<unsigned short>(iNext));
			unsigned char curPh = pCurrent->m_viseme;
			unsigned char nextVis = pTarget->m_viseme;
			ePhonemeType curType = m_phonemeInfo[curPh].m_eType;
			if (nextVis == 's' || nextVis == 'z')
			{
				if (iNext < m_pPhonemeData->GetPhonemeCount() - 2)
				{
					TPhoneme* afterPhoneme = m_pPhonemeData->GetPhoneme(static_cast<unsigned short>(iNext + 1));
					bool bConsonant = m_phonemeInfo[afterPhoneme->m_viseme].m_bConsonant;
					unsigned char col = m_phonemeInfo[afterPhoneme->m_viseme].m_iColumn;
					ePhonemeVisibility visibility = m_phonemeInfo[afterPhoneme->m_viseme].m_eVisibility;
					if (bConsonant && visibility == PHNVIS_VISIBLE && col > 1)
					{
						++iNext;
					}
				}
				bChanged = true;
			}
			else if (m_phonemeInfo[curPh].m_bConsonant && m_phonemeInfo[nextVis].m_bConsonant &&
				m_phonemeInfo[curPh].m_iColumn == m_phonemeInfo[nextVis].m_iColumn &&
				curPh != nextVis)
			{
				bChanged = false;
			}
			else if (m_phonemeInfo[nextVis].m_eVisibility == PHNVIS_VISIBLE ||
				m_phonemeInfo[nextVis].m_eType == PHNTYPE_GLIDE ||
				(curType != PHNTYPE_PLOSIVE && curType != PHNTYPE_FRICATIVE) ||
				!m_phonemeInfo[curPh].m_eVisibility != PHNVIS_VISIBLE || // Original quirk: !enum != 0 (PHNVIS_VISIBLE == 0)
				m_phonemeInfo[nextVis].m_eVisibility == PHNVIS_VISIBLE)
			{
				bChanged = true;
			}
		}
		else
		{
			bChanged = true;
		}
		m_iCurrentPhoneme = iNext;
		++iNext;
	}
	return bChanged;
}





bool TGameFacialAnimation::TickWord() // FUNCTION: SHH 0x108752d0
{
	bool bNewWord = false;
	int lastWordIndex = m_iCurrentWord; // RULE-EXCEPTION: R17, the original retains the starting word index.
	int nextWordIndex = m_iCurrentWord + 1;
	while (nextWordIndex < m_pPhonemeData->GetWordCount() && m_fCurrentTime >= m_pPhonemeData->GetWord(static_cast<unsigned short>(m_iCurrentWord))->GetFinishTime())
	{
		m_iCurrentWord = nextWordIndex;
		nextWordIndex++;
		bNewWord = true;
	}
	return bNewWord;



}




void TGameFacialAnimation::PlayPhonemeData(TPhonemeData* pPhonemeData, GSound* pSound) // FUNCTION: SHH 0x10875390
{
	if (m_pFacialAnimation)
	{



		m_pPhonemeData = pPhonemeData;
		m_pSound = pSound;

		m_pFacialAnimation->SetVisemePlaying(3, true);
		m_pFacialAnimation->SetAEToFAEInterp(3, 1.0f, 0.1f);



		m_iCurrentPhoneme = -1;
		m_iCurrentWord = 0;
		m_fCurrentTime = 0.0f;
		m_bInDipthong = false;
		m_fDipthongStart = 0.0f;


		if (!m_bInCinematic)
		{
			m_CurrentMood.m_bInDialogue = true;
			m_NextMood.m_bInDialogue = true;
		}
		m_owner->SetIsTalking(true);
	}
}


void TGameFacialAnimation::StopPhonemeData() // FUNCTION: SHH 0x10875480
{
	if (m_pFacialAnimation)
	{
		m_pSound = 0;
		m_pPhonemeData = 0;

		m_pFacialAnimation->SetVisemePlaying(3, false);

		m_pFacialAnimation->Set(3, 0, 0.2f, 1.0f, false);

		m_pFacialAnimation->SetAEToFAEInterp(3, 0.0f, 0.1f);

		m_CurrentMood.m_bInDialogue = false;
		m_NextMood.m_bInDialogue = false;
		m_owner->SetIsTalking(false);
		m_iCurrentPhoneme = -1;
		m_iLastPhoneme = -1;
	}
}




void TGameFacialAnimation::SetViseme(unsigned int visemeIndex, float tweenTime) // FUNCTION: SHH 0x10875560
{
	unsigned int frame = m_phonemeInfo[visemeIndex].m_iFrame;
	Set(FACIAL_GROUP_MOUTH, frame, tweenTime, 0.0f, true);
}






void TGameFacialAnimation::Set(unsigned int group, unsigned int frame, float interpTime, float duration, bool bIsViseme) // FUNCTION: SHH 0x108755a0
{
	if (m_pFacialAnimation && (!m_pPhonemeData || group != FACIAL_GROUP_MOUTH || (group == FACIAL_GROUP_MOUTH && bIsViseme)))
	{
		m_pFacialAnimation->Set(group, frame, interpTime, 1.0f, bIsViseme);
	}



}









void TGameFacialAnimation::UpdateAnimation() // FUNCTION: SHH 0x10875610
{
	if (m_pFacialAnimation && m_initialized)
	{
		unsigned int oldFrameIndex;
		unsigned int frameIndex;
		float oldInterp;
		float interp;
		float fBlendRatio;

		m_pFacialAnimation->GetFrameDetails(1, &oldFrameIndex, &frameIndex, &oldInterp, &interp);
		m_owner->PlayFacialAnimation(10, m_groupIDs[1], frameIndex * (1.0f / 60.0f), interp, m_groupOldIDs[1], oldFrameIndex * (1.0f / 60.0f), oldInterp * (1.0f - interp), m_pFacialAnimation->GetAEToFAEInterp(1), m_bIsAnimationImportant[1]);

		m_pFacialAnimation->GetFrameDetails(0, &oldFrameIndex, &frameIndex, &oldInterp, &interp);
		m_owner->PlayFacialAnimation(11, m_groupIDs[0], frameIndex * (1.0f / 60.0f), interp, m_groupOldIDs[0], oldFrameIndex * (1.0f / 60.0f), oldInterp * (1.0f - interp), m_pFacialAnimation->GetAEToFAEInterp(0), m_bIsAnimationImportant[0]);

		m_pFacialAnimation->GetFrameDetails(2, &oldFrameIndex, &frameIndex, &oldInterp, &interp);
		m_owner->PlayFacialAnimation(12, m_groupIDs[2], frameIndex * (1.0f / 60.0f), interp, m_groupOldIDs[2], oldFrameIndex * (1.0f / 60.0f), oldInterp * (1.0f - interp), m_pFacialAnimation->GetAEToFAEInterp(2), m_bIsAnimationImportant[2]);

		m_pFacialAnimation->GetFrameDetails(3, &oldFrameIndex, &frameIndex, &oldInterp, &interp);
		m_owner->PlayFacialAnimation(13, m_groupIDs[3], frameIndex * (1.0f / 60.0f), interp, m_groupOldIDs[3], oldFrameIndex * (1.0f / 60.0f), oldInterp * (1.0f - interp), m_pPhonemeData ? 1.0f : m_pFacialAnimation->GetAEToFAEInterp(3), m_bIsAnimationImportant[3] || m_pPhonemeData != 0);

		m_pFacialAnimation->GetFrameDetails(4, &oldFrameIndex, &frameIndex, &oldInterp, &interp);
		fBlendRatio = m_pFacialAnimation->GetAEToFAEInterp(4);
		if (!m_bHeadTrackingEnabled)
			m_fTargetOutOfViewTween = 0.0f;
		m_owner->UpdateHead(frameIndex * (1.0f / 60.0f), m_fTargetOutOfViewTween, oldFrameIndex * (1.0f / 60.0f), oldInterp, m_HeadPoseResults.fFrame * (1.0f / 60.0f), m_HeadPoseResults.fWeight, fBlendRatio, m_bIsAnimationImportant[2]);
	}
}













bool TGameFacialAnimation::GetDebugStrings(TArray<TString>& strings) // FUNCTION: SHH 0x10875af0
{

	if (m_pFacialAnimation)
	{
		const char* expressionName = "Normal";

		TDialogueEngine* pDialogueEngine = TGO::Interface_DialogueEngine();
		if (pDialogueEngine && m_expressionIndex > 0)
			expressionName = pDialogueEngine->GetExpressionName(m_expressionIndex);
		strings.Add(TString("EXPRESSION: %s", expressionName));

		return true;
	}

	return false;
}





void TGameFacialAnimation::SetExpressionIndex(unsigned int index, float duration, float interpTime) // FUNCTION: SHH 0x10875bb0
{
}








































void TGameFacialAnimation::SetExpression(const char* name, float duration, float interpTime) // FUNCTION: SHH 0x10875bc0
{
	if (m_pFacialAnimation && m_EmotionSystem.m_bInitialized && StrICmp(name, "") != 0)
	{
		unsigned short index = 0xFFFF;





		ASSERTMSG(name, TString("TGameFacialAnimation::SetExpression is being called with no name specified."));
		m_EmotionSystem.m_MoodNameToIndex.Get(TIDString(name), index);
		if (index < m_EmotionSystem.m_aFacialMoods.Length())
		{
			m_rampOutInTime = interpTime / 2.0f;
			if (m_rampOutInTime > 0.0f)
				m_rampOutInRecip = 1.0f / m_rampOutInTime;
			else
				m_rampOutInRecip = 0.0f;
			m_bCurMoodRampingOut = true;
			m_rampElapsed = 0.0f;
			m_NextMood = m_EmotionSystem.m_aFacialMoods[index];
			m_durationActive = duration > 0.0f;
			m_durationRemaining = duration;
		}
	}
}

void TGameFacialAnimation::PlaySequence(TString strSequence, unsigned char iSpeed) // FUNCTION: SHH 0x10875e10
{
	if (m_pFacialAnimation && m_EmotionSystem.m_bInitialized)
		m_CurrentMood.PlaySequence(m_EmotionSystem.GetSequenceByName(TIDString(strSequence)), iSpeed);
}


















void TGameFacialAnimation::TickEmotion(float elapsed) // FUNCTION: SHH 0x10875ed0
{
	if (m_EmotionSystem.m_bInitialized && m_pFacialAnimation)
	{
		float emoWeightMod = 1.0f;
		if (m_durationActive)
		{
			m_durationRemaining -= elapsed;
			if (m_durationRemaining <= 0.0f)
			{
				m_NextMood = m_EmotionSystem.m_aFacialMoods.At(0);
				if (m_rampOutInTime == 0.0f)
				{
					m_rampOutInTime = 0.25f;
					m_rampOutInRecip = 2.0f;
				}
				m_bCurMoodRampingOut = true;
				m_rampElapsed = 0.0f;
				m_durationActive = false;
				m_durationRemaining = 0.0f;
			}
		}
		m_rampElapsed += elapsed;
		if (m_bCurMoodRampingOut)
		{
			if (m_rampElapsed >= m_rampOutInTime)
			{
				m_bCurMoodRampingOut = false;
				m_rampElapsed = 0.0f;
				m_CurrentMood = m_NextMood;
				m_CurrentMood.Init();
			}
			else
			{
				emoWeightMod = 1.0f;
				if (m_rampOutInTime != 0.0f)
				{
					float a = m_rampElapsed * m_rampOutInRecip;
					if (a > 1.0f)
						a = 1.0f;
					emoWeightMod = 1.0f - a;
				}
			}
		}
		else
		{
			emoWeightMod = 1.0f;
			if (m_rampOutInTime != 0.0f)
			{
				float a = m_rampElapsed * m_rampOutInRecip;
				if (a > 1.0f)
					a = 1.0f;
				emoWeightMod = a;
			}
		}
		m_CurrentMood.Tick(elapsed);
		if (!m_bInCinematic)
		{
			for (int i = 0; i < 5; ++i)
			{
				if ((m_CurrentMood.m_iNewPoses & (1 << i)) && (i != 3 || (i == 3 && !m_pPhonemeData)))
				{
					m_bIsChannelSet[i] = true;
					m_pFacialAnimation->SetAEToFAEInterp(i, 1.0f, 0.18f);
					m_pFacialAnimation->Set(i, static_cast<unsigned int>(m_CurrentMood.GetPoseFrame(static_cast<short>(i))), m_CurrentMood.GetPoseTweenTime(static_cast<short>(i)), 1.0f, false);
				}
				m_bIsAnimationImportant[i] = m_CurrentMood.IsAnimationImportant(static_cast<unsigned short>(i));
				if (!(m_CurrentMood.m_iChannelStatus & (1 << i)) && (i != 3 || (i == 3 && !m_pPhonemeData)))
				{
					m_bIsChannelSet[i] = false;
					if (i != 4)
						m_pFacialAnimation->SetAEToFAEInterp(i, 0.0f, 0.18f);
					m_pFacialAnimation->Set(i, 0, 0.16f, 1.0f, false);
				}
			}
		}
	}
}



















































void TGameFacialAnimation::EnableHeadTracking() // FUNCTION: SHH 0x10876370
{
	m_bHeadTrackingEnabled = true;
}

void TGameFacialAnimation::DisableHeadTracking() // FUNCTION: SHH 0x10876390
{
	if (m_bHeadTrackingEnabled)
	{
		m_bHeadTrackingEnabled = false;
		m_pFacialAnimation->Set(FACIAL_GROUP_HEAD, 0, 0.0f, 1.0f, false);
		m_pFacialAnimation->SetAEToFAEInterp(FACIAL_GROUP_HEAD, 0.0f, 0.26f);
	}
}


void TGameFacialAnimation::UpdateHeadBob(float elapsed) // FUNCTION: SHH 0x10876400
{
	bool bDoIt = false;
	float fTime = TGO::GetTotalElapsedGameTime();
	if (m_iCurrentPhoneme != m_iLastPhoneme && fTime > m_fTalkTimer && m_bWobbleHead)
		bDoIt = true;
	if (bDoIt)
	{
		m_IntendedWobblePitch = TGO::RandInRange(-0.15f, 0.15f);
		m_fTalkTimer = TGO::RandInRange(0.1f, 0.5f) + fTime;
	}
	else if (m_iCurrentPhoneme == -1)
	{
		m_IntendedWobblePitch = 0.0f;
	}
	if (m_IntendedWobblePitch != m_fWobblePitch)
	{
		float fPrevDiff = MAbs(m_fWobblePitch - m_IntendedWobblePitch);
		if (fPrevDiff < 0.001f)
			m_fWobblePitch = m_IntendedWobblePitch;
		else
			m_fWobblePitch += (m_IntendedWobblePitch * elapsed) / 0.2f;
	}
	m_fWobbleYaw = 0.0f;
}























void TGameFacialAnimation::UpdateHeadTrackLookAtLocation(TVector& vLookAtPosition) // FUNCTION: SHH 0x108765d0
{
	if (!m_bHeadTrackingEnabled || !m_pFacialAnimation)
	{
		return;
	}
	if (!m_bHasTarget)
	{
		m_vLookAtLocation.Reset(vLookAtPosition);
		m_bHeadTrackingOn = true;
		m_bHasTarget = true;
		m_pFacialAnimation->SetAEToFAEInterp(FACIAL_GROUP_HEAD, 1.0f, 0.2f);
	}
	else
	{
		m_vLookAtLocation.SetTarget(vLookAtPosition);
	}

}
void GetFrameAndWeight(TVector& LocalVecToTarget, float& fFrame, float& fWeight);
void TGameFacialAnimation::TickHead(float elapsed) // FUNCTION: SHH 0x10876670
{
	if (m_headTrackingTempDisableCountdown > 0.0f)
	{
		m_headTrackingTempDisableCountdown -= elapsed;
		m_fTargetOutOfViewTween -= elapsed / 0.48f;
		m_fTargetOutOfViewTween = MClamp(m_fTargetOutOfViewTween, 0.0f, 1.0f);

		if (m_headTrackingTempDisableCountdown < 0.0f)
		{
			m_headTrackingTempDisableCountdown = 0.0f;
			m_fHeadTrackTween = 0.0f;
			m_fTargetOutOfViewTween = 0.0f;
		}
	}

	if (m_bHeadTrackingEnabled && m_headTrackingTempDisableCountdown == 0.0f)
	{
		m_vLookAtLocation.Elapse(elapsed);

		TVector vLookAtLocal(0.0f, 0.0f, 1.0f);
		TMatrix4 tmSight;
		TMatrix4 tmHead;
		TMatrix4 tmSightInv(true);







		if (m_hndSkelInstance && m_iHeadIndex != -1 && m_iSightIndex != -1 && !m_vLookAtLocation.Elapse(0.0f).IsZero())
		{
			TAnimationAPI::Skel_GetBoneTransformInWorldSpace(m_hndSkelInstance, m_iSightIndex, tmSight);
			TAnimationAPI::Skel_GetBoneTransformInWorldSpace(m_hndSkelInstance, m_iHeadIndex, tmHead);


			tmSight.rl = tmHead.rl;

			Matrix4Inverse(&tmSightInv, &tmSight);








			if (m_bHeadTrackDebug)
			{


				TRnd3DPrim::Line(tmSight.rl, tmSight.rl + tmSight.rz * 12.0f, 0.04f, g_colorCyan, false, -1);

				if (m_bHeadTrackingOn)
				{
					TRnd3DPrim::Line(tmSight.rl, m_vLookAtLocation.Elapse(0.0f), 0.04f, g_colorWhite, false, -1);
				}
			}



			Matrix4Transform(&vLookAtLocal, &tmSightInv, &m_vLookAtLocation.Elapse(0.0f));
			vLookAtLocal.Normalize();
		}
		else
		{

			m_HeadPoseResults.fFrame = 0.0f;
			m_HeadPoseResults.fWeight = 0.0f;
			return;
		}

		bool bTargetInCapableRange = true;











		TPoseSelector::TPoseResults NewHeadPoseResults;
		GetFrameAndWeight(vLookAtLocal, NewHeadPoseResults.fFrame, NewHeadPoseResults.fWeight);

		m_HeadPoseResults.fFrame = NewHeadPoseResults.fFrame;
		m_HeadPoseResults.fWeight = NewHeadPoseResults.fWeight;

		if (!bTargetInCapableRange || !m_bHeadTrackingOn || m_bHeadTrackBlocked)
		{
			m_fTargetOutOfViewTween -= elapsed / 0.48f;
			m_fTargetOutOfViewTween = MClamp(m_fTargetOutOfViewTween, 0.0f, 1.0f);
		}
		else
		{
			m_fTargetOutOfViewTween += elapsed / 0.48f;
			m_fTargetOutOfViewTween = MClamp(m_fTargetOutOfViewTween, 0.0f, 1.0f);
		}

		if (m_fHeadTrackTween < 1.0f)
		{
			m_fHeadTrackTween += elapsed / 0.48f;
			m_fHeadTrackTween = MClamp(m_fHeadTrackTween, 0.0f, 1.0f);
		}
		else
		{
			m_fHeadTrackTween = 1.0f;
		}


		if (m_bHeadTrackDebug)
		{
			TVector TweenRepPos = tmSight.rl + tmSight.rx * 2.0f + tmSight.ry * 2.0f;
			TRnd3DPrim::Line(TweenRepPos, TweenRepPos + tmSight.ry * m_fTargetOutOfViewTween * 12.0f, 1.0f, g_colorRed, false, -1);
			TweenRepPos += tmSight.rx * 2.0f;
			TRnd3DPrim::Line(TweenRepPos, TweenRepPos + tmSight.ry * m_fHeadTrackTween * 12.0f, 1.0f, g_colorGreen, false, -1);


			TVector CenterRepPos = tmSight.rl + tmSight.rz * 12.0f;
			TVector PoseRepPos = CenterRepPos;
			TRGBA colorBlueA(0.4f, g_colorBlue.r, g_colorBlue.g, g_colorBlue.b);
			TRGBA colorRedA(0.4f, g_colorRed.r, g_colorRed.g, g_colorRed.b);
			TRnd3DPrim::Sphere(PoseRepPos, 1.0f, colorBlueA, 4, 4, false, false, -1);

			TVector LowerPosRepPos = PoseRepPos + tmSight.rx * 20.0f + tmSight.ry * -12.0f;
			PoseRepPos += tmSight.rx * -20.0f + tmSight.ry * 12.0f;
			TVector vStep = tmSight.rx * 40.0f / (m_HeadPoseSelector.GetPosesCountHoriz() - 1.0f);
			int TopRt = m_HeadPoseSelector.GetPosesCountHoriz() + m_HeadPoseSelector.GetPosesCountVert() - 1;
			for (int i = 0; i < m_HeadPoseSelector.GetPosesCountHoriz(); i++)
			{
				TRnd3DPrim::Sphere(PoseRepPos, 1.0f, colorBlueA, 4, 4, false, false, -1);
				TRnd3DPrim::Sphere(LowerPosRepPos, 1.0f, colorBlueA, 4, 4, false, false, -1);


				if (m_HeadPoseResults.fFrame > 1.0f && i + 1.0f <= m_HeadPoseResults.fFrame && m_HeadPoseResults.fFrame <= i + 2.0f && i < m_HeadPoseSelector.GetPosesCountHoriz() - 1.0f)
				{
					float PartialPos = m_HeadPoseResults.fFrame - (i + 1.0f);
					TVector FramePos = PoseRepPos + vStep * PartialPos;
					TRnd3DPrim::Sphere(FramePos, 1.0f, colorRedA, 4, 4, false, false, -1);
					TRnd3DPrim::Line(CenterRepPos, FramePos, 0.06f, colorRedA, false, -1);
					TRnd3DPrim::Line(CenterRepPos, CenterRepPos + (FramePos - CenterRepPos) * m_HeadPoseResults.fWeight, 0.07f, g_colorRed, false, -1);
				}

				if ((float)TopRt + i <= m_HeadPoseResults.fFrame && m_HeadPoseResults.fFrame <= (float)TopRt + i + 1.0f && i < m_HeadPoseSelector.GetPosesCountHoriz() - 1)
				{
					float PartialPos = m_HeadPoseResults.fFrame - ((float)TopRt + i);
					TVector FramePos = LowerPosRepPos - vStep * PartialPos;
					TRnd3DPrim::Sphere(FramePos, 1.0f, colorRedA, 4, 4, false, false, -1);
					TRnd3DPrim::Line(CenterRepPos, FramePos, 0.06f, colorRedA, false, -1);
					TRnd3DPrim::Line(CenterRepPos, CenterRepPos + (FramePos - CenterRepPos) * m_HeadPoseResults.fWeight, 0.07f, g_colorRed, false, -1);
				}

				LowerPosRepPos -= vStep;
				PoseRepPos += vStep;
			}
			LowerPosRepPos += vStep;
			PoseRepPos -= vStep;

			vStep = tmSight.ry * -24.0f / (m_HeadPoseSelector.GetPosesCountVert() - 1.0f);
			int BottomRt = m_HeadPoseSelector.GetPosesCountHoriz();
			for (int i = BottomRt; i < TopRt; i++)
			{
				if (i > BottomRt && i < TopRt)
				{
					TRnd3DPrim::Sphere(PoseRepPos, 1.0f, colorBlueA, 4, 4, false, false, -1);
					TRnd3DPrim::Sphere(LowerPosRepPos, 1.0f, colorBlueA, 4, 4, false, false, -1);
				}


				if (m_HeadPoseResults.fFrame >= i && m_HeadPoseResults.fFrame <= i + 1.0f && i < TopRt)
				{
					float PartialPos = m_HeadPoseResults.fFrame - i;
					TVector FramePos = PoseRepPos + vStep * PartialPos;
					TRnd3DPrim::Sphere(FramePos, 1.0f, colorRedA, 4, 4, false, false, -1);
					TRnd3DPrim::Line(CenterRepPos, FramePos, 0.06f, colorRedA, false, -1);
					TRnd3DPrim::Line(CenterRepPos, CenterRepPos + (FramePos - CenterRepPos) * m_HeadPoseResults.fWeight, 0.07f, g_colorRed, false, -1);
				}
				if (i < TopRt && (float)TopRt + i <= m_HeadPoseResults.fFrame && m_HeadPoseResults.fFrame <= (float)TopRt + i + 1.0f)
				{
					float PartialPos = m_HeadPoseResults.fFrame - ((float)TopRt + i);
					TVector FramePos = LowerPosRepPos - vStep * PartialPos;
					TRnd3DPrim::Sphere(FramePos, 1.0f, colorRedA, 4, 4, false, false, -1);
					TRnd3DPrim::Line(CenterRepPos, FramePos, 0.06f, colorRedA, false, -1);
					TRnd3DPrim::Line(CenterRepPos, CenterRepPos + (FramePos - CenterRepPos) * m_HeadPoseResults.fWeight, 0.07f, g_colorRed, false, -1);
				}

				LowerPosRepPos -= vStep;
				PoseRepPos += vStep;
			}
		}

	}
	else
	{
		if (m_fHeadTrackTween > 0.0f)
		{
			m_fHeadTrackTween -= elapsed / 0.48f;
			m_fHeadTrackTween = MClamp(m_fHeadTrackTween, 0.0f, 1.0f);
		}
		else
		{
			m_fHeadTrackTween = 0.0f;
			m_HeadPoseResults.Reset();
		}
	}
}

void TGameFacialAnimation::HeadTrackOn() // FUNCTION: SHH 0x10877db0
{
	m_bHeadTrackingOn = true;
}

void TGameFacialAnimation::HeadTrackOff() // FUNCTION: SHH 0x10877dd0
{
	m_bHeadTrackingOn = false;
}

void TGameFacialAnimation::SetHeadTrackBlocked(bool bBlocked) // FUNCTION: SHH 0x10877df0
{
	m_bHeadTrackBlocked = bBlocked;
}

void TGameFacialAnimation::HeadTrackingTempDisable(float seconds) // FUNCTION: SHH 0x10877e10
{
	m_headTrackingTempDisableCountdown = seconds;
	m_fTargetOutOfViewTween = 1.0f;
}

// FUNCTION: SHH 0x10877e40 static ValidateName

// FUNCTION: SHH 0x10879d90 ??0?$TArray@UTEmotionSystem_Expression@@@@QAE@XZ
// FUNCTION: SHH 0x1087a100 ?Get@?$TMap@UTIDString@@G@@QBE_NABUTIDString@@AAG@Z
// FUNCTION: SHH 0x10879ff0 ?OnHeapSwitch@?$TArray@UTEmotionSystem_Expression@@@@UAEXXZ
// FUNCTION: SHH 0x1087b400 ?At@?$TArray@UTEmotionSystem_FacialMood@@@@QAEAAUTEmotionSystem_FacialMood@@H@Z
// FUNCTION: SHH 0x1087bfc0 ?Expand@?$TArray@UTEmotionSystem_Expression@@@@AAEXH@Z
// FUNCTION: SHH 0x1087c060 ?MoveToNewBuffer@?$TArray@UTEmotionSystem_Expression@@@@AAEXXZ
// FUNCTION: SHH 0x1087c140 ??$Add@PBUTEmotionSystem_Expression@@@?$TArray@UTEmotionSystem_Expression@@@@QAEXPBUTEmotionSystem_Expression@@0@Z
// FUNCTION: SHH 0x1087c9f0 ?Allocate@?$TArray@UTEmotionSystem_Expression@@@@CAPAUTEmotionSystem_Expression@@H@Z
// FUNCTION: SHH 0x1087cad0 ?Reset@?$TArray@UTEmotionSystem_FacialSequence@@@@QAEXXZ
// FUNCTION: SHH 0x1087cb90 ??$Destroy@PAUTEmotionSystem_FacialSequence@@@opt@@YAXPAUTEmotionSystem_FacialSequence@@0@Z
// FUNCTION: SHH 0x1087cc40 ??1?$TArray@UTEmotionSystem_Pose@@@@UAE@XZ
// FUNCTION: SHH 0x1087cd50 ?OnHeapSwitch@?$TArray@UTEmotionSystem_Pose@@@@UAEXXZ
// FUNCTION: SHH 0x1087cd90 ?OnHeapReset@?$TArray@UTEmotionSystem_Pose@@@@UAEXXZ
// FUNCTION: SHH 0x1087ce70 ??_G?$TArray@UTEmotionSystem_Pose@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1087cf40 ?Add@?$TArray@UTEmotionSystem_FacialSequence@@@@QAEHABUTEmotionSystem_FacialSequence@@@Z
// FUNCTION: SHH 0x1087d210 ??0?$TArray@UTEmotionSystem_Pose@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1087d2e0 ?Erase@?$TArray@UTEmotionSystem_FacialSequence@@@@QAEXPAUTEmotionSystem_FacialSequence@@0@Z
// FUNCTION: SHH 0x1087d3f0 ?SetAllocLength@?$TArray@UTEmotionSystem_FacialSequence@@@@QAEXH@Z
// FUNCTION: SHH 0x1087d560 ?Expand@?$TArray@UTEmotionSystem_FacialSequence@@@@AAEXH@Z
// FUNCTION: SHH 0x1087d7c0 ?Add@?$TArray@UTEmotionSystem_FacialMood@@@@QAEHABUTEmotionSystem_FacialMood@@@Z
// FUNCTION: SHH 0x1087db20 ??0?$TArray@UTEmotionSystem_Expression@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1087dcf0 ?SetAllocLength@?$TArray@UTEmotionSystem_FacialMood@@@@QAEXH@Z
// FUNCTION: SHH 0x1087de70 ?Expand@?$TArray@UTEmotionSystem_FacialMood@@@@AAEXH@Z
// FUNCTION: SHH 0x1087e660 ??0?$TArray@UTEmotionSystem_Pose@@@@QAE@XZ
// FUNCTION: SHH 0x1087eda0 ?At@?$TArray@UTEmotionSystem_FacialSequence@@@@QAEAAUTEmotionSystem_FacialSequence@@H@Z
// FUNCTION: SHH 0x108800f0 ?SetLength@?$TArray@UTEmotionSystem_Expression@@@@QAEXHABUTEmotionSystem_Expression@@@Z
// FUNCTION: SHH 0x10880200 ?SetLength@?$TArray@UTEmotionSystem_Pose@@@@QAEXHABUTEmotionSystem_Pose@@@Z
// FUNCTION: SHH 0x10880310 ?SetLength@?$TArray@UTEmotionSystem_FacialSequence@@@@QAEXHABUTEmotionSystem_FacialSequence@@@Z
// FUNCTION: SHH 0x10880490 ?SetLength@?$TArray@UTEmotionSystem_FacialMood@@@@QAEXHABUTEmotionSystem_FacialMood@@@Z
// FUNCTION: SHH 0x108805e0 ?At@?$TArray@UTEmotionSystem_Expression@@@@QAEAAUTEmotionSystem_Expression@@H@Z
// FUNCTION: SHH 0x108806d0 ?At@?$TArray@UTEmotionSystem_Pose@@@@QAEAAUTEmotionSystem_Pose@@H@Z
// FUNCTION: SHH 0x108807c0 ?Add@?$TArray@UTEmotionSystem_Pose@@@@QAEHABUTEmotionSystem_Pose@@@Z
// FUNCTION: SHH 0x10880930 ?Erase@?$TArray@UTEmotionSystem_Pose@@@@QAEXPAUTEmotionSystem_Pose@@0@Z
// FUNCTION: SHH 0x10880a40 ?SetAllocLength@?$TArray@UTEmotionSystem_Pose@@@@QAEXH@Z
// FUNCTION: SHH 0x10880c80 ?Expand@?$TArray@UTEmotionSystem_Pose@@@@AAEXH@Z
// FUNCTION: SHH 0x10881030 ?Allocate@?$TArray@UTEmotionSystem_Pose@@@@CAPAUTEmotionSystem_Pose@@H@Z
// FUNCTION: SHH 0x10881080 ?MoveToNewBuffer@?$TArray@UTEmotionSystem_Pose@@@@AAEXXZ
// FUNCTION: SHH 0x10881160 ??$Add@PBG@?$TArray@G@@QAEXPBG0@Z
// FUNCTION: SHH 0x108811a0 ?Allocate@?$TArray@UTEmotionSystem_FacialSequence@@@@CAPAUTEmotionSystem_FacialSequence@@H@Z
// FUNCTION: SHH 0x108811f0 ?MoveToNewBuffer@?$TArray@UTEmotionSystem_FacialSequence@@@@AAEXXZ
// FUNCTION: SHH 0x10881270 ??$Add@PBUTEmotionSystem_FacialSequence@@@?$TArray@UTEmotionSystem_FacialSequence@@@@QAEXPBUTEmotionSystem_FacialSequence@@0@Z
// FUNCTION: SHH 0x108813b0 ?Allocate@?$TArray@UTEmotionSystem_FacialMood@@@@CAPAUTEmotionSystem_FacialMood@@H@Z
// FUNCTION: SHH 0x10881400 ?MoveToNewBuffer@?$TArray@UTEmotionSystem_FacialMood@@@@AAEXXZ
// FUNCTION: SHH 0x10881480 ??$Add@PBUTEmotionSystem_FacialMood@@@?$TArray@UTEmotionSystem_FacialMood@@@@QAEXPBUTEmotionSystem_FacialMood@@0@Z
// FUNCTION: SHH 0x108818d0 ?Reset@?$TArray@UTEmotionSystem_Pose@@@@QAEXXZ
// FUNCTION: SHH 0x108819a0 ??$Add@PBUTEmotionSystem_Pose@@@?$TArray@UTEmotionSystem_Pose@@@@QAEXPBUTEmotionSystem_Pose@@0@Z
// FUNCTION: SHH 0x108819e0 ?Add@?$TArray@G@@QAEHABG@Z
// FUNCTION: SHH 0x10882080 ?Expand@?$TArray@G@@AAEXH@Z
// FUNCTION: SHH 0x10882120 ?Allocate@?$TArray@G@@CAPAGH@Z
// FUNCTION: SHH 0x10882350 ??0?$TArray@UTEmotionSystem_FacialSequence@@@@QAE@XZ
// FUNCTION: SHH 0x108823d0 ??1?$TArray@UTEmotionSystem_FacialSequence@@@@UAE@XZ
// FUNCTION: SHH 0x108824d0 ?OnHeapSwitch@?$TArray@UTEmotionSystem_FacialSequence@@@@UAEXXZ
// FUNCTION: SHH 0x10882510 ?OnHeapReset@?$TArray@UTEmotionSystem_FacialSequence@@@@UAEXXZ
// FUNCTION: SHH 0x108825e0 ??0?$TArray@UTEmotionSystem_FacialMood@@@@QAE@XZ
// FUNCTION: SHH 0x10882660 ?OnHeapSwitch@?$TArray@UTEmotionSystem_FacialMood@@@@UAEXXZ
// FUNCTION: SHH 0x10882770 ??_E?$TArray@UTEmotionSystem_FacialSequence@@@@UAEPAXI@Z
// FUNCTION: SHH 0x108827b0 ??_G?$TArray@UTEmotionSystem_FacialMood@@@@UAEPAXI@Z
// FUNCTION: SHH 0x108827f0 ??1?$TArray@UTEmotionSystem_FacialMood@@@@UAE@XZ

template TArray<TEmotionSystem_Expression>::TArray();
template void TArray<TEmotionSystem_Expression>::OnHeapSwitch();
template TEmotionSystem_FacialMood& TArray<TEmotionSystem_FacialMood>::At(int);
template void TArray<TEmotionSystem_Expression>::Expand(int);
template void TArray<TEmotionSystem_Expression>::MoveToNewBuffer();
template void TArray<TEmotionSystem_Expression>::Add<TEmotionSystem_Expression const*>(TEmotionSystem_Expression const*, TEmotionSystem_Expression const*);
template TEmotionSystem_Expression* TArray<TEmotionSystem_Expression>::Allocate(int);
template void TArray<TEmotionSystem_FacialSequence>::Reset();
template void opt::Destroy<TEmotionSystem_FacialSequence*>(TEmotionSystem_FacialSequence*, TEmotionSystem_FacialSequence*);
template TArray<TEmotionSystem_Pose>::~TArray();
template void TArray<TEmotionSystem_Pose>::OnHeapSwitch();
template void TArray<TEmotionSystem_Pose>::OnHeapReset();
template int TArray<TEmotionSystem_FacialSequence>::Add(TEmotionSystem_FacialSequence const&);
template TArray<TEmotionSystem_Pose>::TArray(TArray<TEmotionSystem_Pose> const&);
template void TArray<TEmotionSystem_FacialSequence>::Erase(TEmotionSystem_FacialSequence*, TEmotionSystem_FacialSequence*);
template void TArray<TEmotionSystem_FacialSequence>::SetAllocLength(int);
template void TArray<TEmotionSystem_FacialSequence>::Expand(int);
template int TArray<TEmotionSystem_FacialMood>::Add(TEmotionSystem_FacialMood const&);
template TArray<TEmotionSystem_Expression>::TArray(TArray<TEmotionSystem_Expression> const&);
template void TArray<TEmotionSystem_FacialMood>::SetAllocLength(int);
template void TArray<TEmotionSystem_FacialMood>::Expand(int);
template TArray<TEmotionSystem_Pose>::TArray();
template TEmotionSystem_FacialSequence& TArray<TEmotionSystem_FacialSequence>::At(int);
template void TArray<TEmotionSystem_Expression>::SetLength(int, TEmotionSystem_Expression const&);
template void TArray<TEmotionSystem_Pose>::SetLength(int, TEmotionSystem_Pose const&);
template void TArray<TEmotionSystem_FacialSequence>::SetLength(int, TEmotionSystem_FacialSequence const&);
template void TArray<TEmotionSystem_FacialMood>::SetLength(int, TEmotionSystem_FacialMood const&);
template TEmotionSystem_Expression& TArray<TEmotionSystem_Expression>::At(int);
template TEmotionSystem_Pose& TArray<TEmotionSystem_Pose>::At(int);
template int TArray<TEmotionSystem_Pose>::Add(TEmotionSystem_Pose const&);
template void TArray<TEmotionSystem_Pose>::Erase(TEmotionSystem_Pose*, TEmotionSystem_Pose*);
template void TArray<TEmotionSystem_Pose>::SetAllocLength(int);
template void TArray<TEmotionSystem_Pose>::Expand(int);
template TEmotionSystem_Pose* TArray<TEmotionSystem_Pose>::Allocate(int);
template void TArray<TEmotionSystem_Pose>::MoveToNewBuffer();
template void TArray<unsigned short>::Add<unsigned short const*>(unsigned short const*, unsigned short const*);
template TEmotionSystem_FacialSequence* TArray<TEmotionSystem_FacialSequence>::Allocate(int);
template void TArray<TEmotionSystem_FacialSequence>::MoveToNewBuffer();
template void TArray<TEmotionSystem_FacialSequence>::Add<TEmotionSystem_FacialSequence const*>(TEmotionSystem_FacialSequence const*, TEmotionSystem_FacialSequence const*);
template TEmotionSystem_FacialMood* TArray<TEmotionSystem_FacialMood>::Allocate(int);
template void TArray<TEmotionSystem_FacialMood>::MoveToNewBuffer();
template void TArray<TEmotionSystem_FacialMood>::Add<TEmotionSystem_FacialMood const*>(TEmotionSystem_FacialMood const*, TEmotionSystem_FacialMood const*);
template void TArray<TEmotionSystem_Pose>::Reset();
template void TArray<TEmotionSystem_Pose>::Add<TEmotionSystem_Pose const*>(TEmotionSystem_Pose const*, TEmotionSystem_Pose const*);
template int TArray<unsigned short>::Add(unsigned short const&);
template void TArray<unsigned short>::Expand(int);
template unsigned short* TArray<unsigned short>::Allocate(int);
template TArray<TEmotionSystem_FacialSequence>::TArray();
template TArray<TEmotionSystem_FacialSequence>::~TArray();
template void TArray<TEmotionSystem_FacialSequence>::OnHeapSwitch();
template void TArray<TEmotionSystem_FacialSequence>::OnHeapReset();
template TArray<TEmotionSystem_FacialMood>::TArray();
template void TArray<TEmotionSystem_FacialMood>::OnHeapSwitch();
template TArray<TEmotionSystem_FacialMood>::~TArray();
// FUNCTION: SHH 0x1087b0a0 ?Add@?$TArray@UTEmotionSystem_Expression@@@@QAEXABU1@@Z
template void TArray<TEmotionSystem_Expression>::Add(TArray<TEmotionSystem_Expression> const&);
// FUNCTION: SHH 0x1087ca40 ?Add@?$TArray@G@@QAEXABU1@@Z
template void TArray<unsigned short>::Add(TArray<unsigned short> const&);
// FUNCTION: SHH 0x1087ceb0 ?Add@?$TArray@UTEmotionSystem_FacialSequence@@@@QAEXABU1@@Z
template void TArray<TEmotionSystem_FacialSequence>::Add(TArray<TEmotionSystem_FacialSequence> const&);
// FUNCTION: SHH 0x1087d720 ?Add@?$TArray@UTEmotionSystem_FacialMood@@@@QAEXABU1@@Z
template void TArray<TEmotionSystem_FacialMood>::Add(TArray<TEmotionSystem_FacialMood> const&);
// FUNCTION: SHH 0x10880fa0 ?Add@?$TArray@UTEmotionSystem_Pose@@@@QAEXABU1@@Z
template void TArray<TEmotionSystem_Pose>::Add(TArray<TEmotionSystem_Pose> const&);
// FUNCTION: SHH 0x1087c180 ??4?$TArray@UTEmotionSystem_FacialSequence@@@@QAEAAU0@ABU0@@Z
template TArray<TEmotionSystem_FacialSequence>& TArray<TEmotionSystem_FacialSequence>::operator=(TArray<TEmotionSystem_FacialSequence> const&);
// FUNCTION: SHH 0x10880ec0 ??4?$TArray@UTEmotionSystem_Pose@@@@QAEAAU0@ABU0@@Z
template TArray<TEmotionSystem_Pose>& TArray<TEmotionSystem_Pose>::operator=(TArray<TEmotionSystem_Pose> const&);

// FUNCTION: SHH 0x10879b60 ??1?$TArray@UTRotTransStore@TFacialAnimationGroup@@@@UAE@XZ
template TArray<TFacialAnimationGroup::TRotTransStore>::~TArray();
// FUNCTION: SHH 0x10879c70 ?OnHeapSwitch@?$TArray@UTRotTransStore@TFacialAnimationGroup@@@@UAEXXZ
template void TArray<TFacialAnimationGroup::TRotTransStore>::OnHeapSwitch();
// FUNCTION: SHH 0x10879cb0 ?OnHeapReset@?$TArray@UTRotTransStore@TFacialAnimationGroup@@@@UAEXXZ
template void TArray<TFacialAnimationGroup::TRotTransStore>::OnHeapReset();
// FUNCTION: SHH 0x10879e10 ??1?$TArray@UTEmotionSystem_Expression@@@@UAE@XZ
template TArray<TEmotionSystem_Expression>::~TArray();
// FUNCTION: SHH 0x10879f10 ??4?$TArray@UTEmotionSystem_Expression@@@@QAEAAU0@ABU0@@Z
template TArray<TEmotionSystem_Expression>& TArray<TEmotionSystem_Expression>::operator=(TArray<TEmotionSystem_Expression> const&);
// FUNCTION: SHH 0x1087a030 ?OnHeapReset@?$TArray@UTEmotionSystem_Expression@@@@UAEXXZ
template void TArray<TEmotionSystem_Expression>::OnHeapReset();
// FUNCTION: SHH 0x1087af60 ??_G?$TArray@UTRotTransStore@TFacialAnimationGroup@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1087afa0 ??_G?$TArray@UTEmotionSystem_Expression@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1087afe0 ?Reset@?$TArray@UTEmotionSystem_Expression@@@@QAEXXZ
template void TArray<TEmotionSystem_Expression>::Reset();
// FUNCTION: SHH 0x1087b130 ?Add@?$TArray@UTEmotionSystem_Expression@@@@QAEHABUTEmotionSystem_Expression@@@Z
template int TArray<TEmotionSystem_Expression>::Add(TEmotionSystem_Expression const&);
// FUNCTION: SHH 0x1087b2c0 ?Erase@?$TArray@UTEmotionSystem_Expression@@@@QAEXPAUTEmotionSystem_Expression@@0@Z
template void TArray<TEmotionSystem_Expression>::Erase(TEmotionSystem_Expression*, TEmotionSystem_Expression*);
// FUNCTION: SHH 0x1087b3a0 ??$Destroy@PAUTEmotionSystem_Expression@@@opt@@YAXPAUTEmotionSystem_Expression@@0@Z
template void opt::Destroy<TEmotionSystem_Expression*>(TEmotionSystem_Expression*, TEmotionSystem_Expression*);
// FUNCTION: SHH 0x1087c260 ??4?$TArray@UTEmotionSystem_FacialMood@@@@QAEAAU0@ABU0@@Z
template TArray<TEmotionSystem_FacialMood>& TArray<TEmotionSystem_FacialMood>::operator=(TArray<TEmotionSystem_FacialMood> const&);
// FUNCTION: SHH 0x1087c820 ?SetAllocLength@?$TArray@UTEmotionSystem_Expression@@@@QAEXH@Z
template void TArray<TEmotionSystem_Expression>::SetAllocLength(int);
// FUNCTION: SHH 0x1087d600 ?Reset@?$TArray@UTEmotionSystem_FacialMood@@@@QAEXXZ
template void TArray<TEmotionSystem_FacialMood>::Reset();
// FUNCTION: SHH 0x1087d6c0 ??$Destroy@PAUTEmotionSystem_FacialMood@@@opt@@YAXPAUTEmotionSystem_FacialMood@@0@Z
template void opt::Destroy<TEmotionSystem_FacialMood*>(TEmotionSystem_FacialMood*, TEmotionSystem_FacialMood*);
// FUNCTION: SHH 0x1087dbf0 ?Erase@?$TArray@UTEmotionSystem_FacialMood@@@@QAEXPAUTEmotionSystem_FacialMood@@0@Z
template void TArray<TEmotionSystem_FacialMood>::Erase(TEmotionSystem_FacialMood*, TEmotionSystem_FacialMood*);
// STUB: SHH 0x1087e3b0 ??$XML_ElementList@UTEmotionSystem_FacialSequence@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTEmotionSystem_FacialSequence@@@@H@Z // The reader reserves eight more stack bytes than retail around the declined FindChild call. // /Ob1 tree: one more IL unit in each of TXMLPropertyTextStreamReader::XML_Attr and TXMLPropertyTextStreamWriter::XML_Attr (TXMLPropertyTextStream.hpp, measured with one probe store in each body) gives retail's frame in all six FacialSequence/FacialMood XML_ElementList stubs at once; no code-free spelling found (parentheses, explicit <T>, this->, return 1/TRUE tried; a qualified TXMLPropertyTextStream::GetCurrentNode() adds it in the reader only)
template void TXMLPropertyTextStreamReader::XML_ElementList<TEmotionSystem_FacialSequence>(TXMLPropertyFormatter&, char const*, TArray<TEmotionSystem_FacialSequence>&, int);
// FUNCTION: SHH 0x1087e980 ??$XML_ElementList@UTEmotionSystem_Pose@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTEmotionSystem_Pose@@@@H@Z // Open. The pose text reader still differs around the temporary pose and loop setup.
template void TXMLPropertyTextStreamReader::XML_ElementList<TEmotionSystem_Pose>(TXMLPropertyFormatter&, char const*, TArray<TEmotionSystem_Pose>&, int);
// FUNCTION: SHH 0x1087eae0 ??$XML_ElementList@UTEmotionSystem_Pose@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTEmotionSystem_Pose@@@@H@Z // Open. The binary pose reader still differs around the temporary pose and length handling.
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TEmotionSystem_Pose>(TXMLPropertyFormatter&, char const*, TArray<TEmotionSystem_Pose>&, int);
// FUNCTION: SHH 0x1087ebd0 ??$XML_ElementList@UTEmotionSystem_Pose@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTEmotionSystem_Pose@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TEmotionSystem_Pose>(TXMLPropertyFormatter&, char const*, TArray<TEmotionSystem_Pose>&, int);
// STUB: SHH 0x1087ee90 ??$XML_ElementList@UTEmotionSystem_FacialSequence@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTEmotionSystem_FacialSequence@@@@H@Z // The binary reader emits the same instructions with sixteen extra stack bytes. // /Ob1 tree: one more IL unit in each of TXMLPropertyTextStreamReader::XML_Attr and TXMLPropertyTextStreamWriter::XML_Attr (TXMLPropertyTextStream.hpp, measured with one probe store in each body) gives retail's frame in all six FacialSequence/FacialMood XML_ElementList stubs at once; no code-free spelling found (parentheses, explicit <T>, this->, return 1/TRUE tried; a qualified TXMLPropertyTextStream::GetCurrentNode() adds it in the reader only)
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TEmotionSystem_FacialSequence>(TXMLPropertyFormatter&, char const*, TArray<TEmotionSystem_FacialSequence>&, int);
// STUB: SHH 0x1087f010 ??$XML_ElementList@UTEmotionSystem_FacialSequence@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTEmotionSystem_FacialSequence@@@@H@Z // The text writer emits the same instructions with eight extra stack bytes. // /Ob1 tree: one more IL unit in each of TXMLPropertyTextStreamReader::XML_Attr and TXMLPropertyTextStreamWriter::XML_Attr (TXMLPropertyTextStream.hpp, measured with one probe store in each body) gives retail's frame in all six FacialSequence/FacialMood XML_ElementList stubs at once; no code-free spelling found (parentheses, explicit <T>, this->, return 1/TRUE tried; a qualified TXMLPropertyTextStream::GetCurrentNode() adds it in the reader only)
template void TXMLPropertyTextStreamWriter::XML_ElementList<TEmotionSystem_FacialSequence>(TXMLPropertyFormatter&, char const*, TArray<TEmotionSystem_FacialSequence>&, int);
// FUNCTION: SHH 0x1087f230 ??$XML_ElementList@UTEmotionSystem_FacialSequence@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTEmotionSystem_FacialSequence@@@@H@Z
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TEmotionSystem_FacialSequence>(TXMLPropertyFormatter&, char const*, TArray<TEmotionSystem_FacialSequence>&, int);
// STUB: SHH 0x1087f300 ??$XML_ElementList@UTEmotionSystem_FacialMood@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTEmotionSystem_FacialMood@@@@H@Z // The reader reserves eight more stack bytes than retail around the declined FindChild call. // /Ob1 tree: one more IL unit in each of TXMLPropertyTextStreamReader::XML_Attr and TXMLPropertyTextStreamWriter::XML_Attr (TXMLPropertyTextStream.hpp, measured with one probe store in each body) gives retail's frame in all six FacialSequence/FacialMood XML_ElementList stubs at once; no code-free spelling found (parentheses, explicit <T>, this->, return 1/TRUE tried; a qualified TXMLPropertyTextStream::GetCurrentNode() adds it in the reader only)
template void TXMLPropertyTextStreamReader::XML_ElementList<TEmotionSystem_FacialMood>(TXMLPropertyFormatter&, char const*, TArray<TEmotionSystem_FacialMood>&, int);
// FUNCTION: SHH 0x1087f7a0 ??$XML_ElementList@UTEmotionSystem_Expression@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTEmotionSystem_Expression@@@@H@Z // Open. The expression text reader has the retail call set. The traversal still uses different temporary slots.
template void TXMLPropertyTextStreamReader::XML_ElementList<TEmotionSystem_Expression>(TXMLPropertyFormatter&, char const*, TArray<TEmotionSystem_Expression>&, int);
// FUNCTION: SHH 0x1087f960 ??$XML_ElementList@UTEmotionSystem_Expression@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTEmotionSystem_Expression@@@@H@Z // Open. The binary expression reader still differs in loop setup and inline lifetime handling.
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TEmotionSystem_Expression>(TXMLPropertyFormatter&, char const*, TArray<TEmotionSystem_Expression>&, int);
// FUNCTION: SHH 0x1087faa0 ??$XML_ElementList@UTEmotionSystem_Expression@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTEmotionSystem_Expression@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TEmotionSystem_Expression>(TXMLPropertyFormatter&, char const*, TArray<TEmotionSystem_Expression>&, int);
// STUB: SHH 0x1087fc70 ??$XML_ElementList@UTEmotionSystem_FacialMood@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTEmotionSystem_FacialMood@@@@H@Z // The binary reader emits the same instructions with sixteen extra stack bytes. // /Ob1 tree: one more IL unit in each of TXMLPropertyTextStreamReader::XML_Attr and TXMLPropertyTextStreamWriter::XML_Attr (TXMLPropertyTextStream.hpp, measured with one probe store in each body) gives retail's frame in all six FacialSequence/FacialMood XML_ElementList stubs at once; no code-free spelling found (parentheses, explicit <T>, this->, return 1/TRUE tried; a qualified TXMLPropertyTextStream::GetCurrentNode() adds it in the reader only)
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TEmotionSystem_FacialMood>(TXMLPropertyFormatter&, char const*, TArray<TEmotionSystem_FacialMood>&, int);
// STUB: SHH 0x1087fdf0 ??$XML_ElementList@UTEmotionSystem_FacialMood@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTEmotionSystem_FacialMood@@@@H@Z // The text writer emits the same instructions with eight extra stack bytes. // /Ob1 tree: one more IL unit in each of TXMLPropertyTextStreamReader::XML_Attr and TXMLPropertyTextStreamWriter::XML_Attr (TXMLPropertyTextStream.hpp, measured with one probe store in each body) gives retail's frame in all six FacialSequence/FacialMood XML_ElementList stubs at once; no code-free spelling found (parentheses, explicit <T>, this->, return 1/TRUE tried; a qualified TXMLPropertyTextStream::GetCurrentNode() adds it in the reader only)
template void TXMLPropertyTextStreamWriter::XML_ElementList<TEmotionSystem_FacialMood>(TXMLPropertyFormatter&, char const*, TArray<TEmotionSystem_FacialMood>&, int);
// FUNCTION: SHH 0x10880010 ??$XML_ElementList@UTEmotionSystem_FacialMood@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTEmotionSystem_FacialMood@@@@H@Z
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TEmotionSystem_FacialMood>(TXMLPropertyFormatter&, char const*, TArray<TEmotionSystem_FacialMood>&, int);
// FUNCTION: SHH 0x10881b30 ?SetAllocLength@?$TArray@G@@QAEXH@Z // Open. The unsigned-short array capacity change still expands a trivial element operation differently.
template void TArray<unsigned short>::SetAllocLength(int);
// FUNCTION: SHH 0x10881fa0 ?Erase@?$TArray@G@@QAEXPAG0@Z // Open. The unsigned-short range erase still emits a differing trivial element path.
template void TArray<unsigned short>::Erase(unsigned short*, unsigned short*);
// FUNCTION: SHH 0x10882170 ?MoveToNewBuffer@?$TArray@G@@AAEXXZ // Open. The unsigned-short buffer move still emits a differing trivial element path.
template void TArray<unsigned short>::MoveToNewBuffer();
// FUNCTION: SHH 0x108826a0 ?OnHeapReset@?$TArray@UTEmotionSystem_FacialMood@@@@UAEXXZ
template void TArray<TEmotionSystem_FacialMood>::OnHeapReset();

// FUNCTION: SHH 0x108797b0 ??1TEmotionSystem_FacialMood@@QAE@XZ
// FUNCTION: SHH 0x10879840 ??1TFacialAnimationGroup@@QAE@XZ
// FUNCTION: SHH 0x10879860 ??4TEmotionSystem_FacialMood@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10879990 ??4TEmotionSystem_Expression@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1087d1b0 ??1TEmotionSystem_FacialSequence@@QAE@XZ
// FUNCTION: SHH 0x1087da30 ??0TEmotionSystem_FacialMood@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10880e10 ??$Move@PAUTEmotionSystem_Expression@@PAU1@@opt@@YAXPAUTEmotionSystem_Expression@@00@Z
// FUNCTION: SHH 0x108812b0 ??$UninitializedCopy@PAUTEmotionSystem_FacialSequence@@PAU1@@opt@@YAXPAUTEmotionSystem_FacialSequence@@00@Z
// FUNCTION: SHH 0x108814c0 ??$UninitializedCopy@PAUTEmotionSystem_FacialMood@@PAU1@@opt@@YAXPAUTEmotionSystem_FacialMood@@00@Z
// FUNCTION: SHH 0x10881ce0 ??$MoveOpt@PAUTEmotionSystem_FacialSequence@@PAU1@@detail@opt@@YAXPAUTEmotionSystem_FacialSequence@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10881e00 ??$MoveOpt@PAUTEmotionSystem_FacialMood@@PAU1@@detail@opt@@YAXPAUTEmotionSystem_FacialMood@@00U?$IsPODTag@$0A@@01@@Z

// FUNCTION: SHH 0x108822f0 ??1?$TMap@UTIDString@@G@@QAE@XZ
template TMap<TIDString, unsigned short>::~TMap();

// FUNCTION: SHH 0x1087c7c0 ??4?$TMap@UTIDString@@G@@QAEAAU0@ABU0@@Z
template TMap<TIDString, unsigned short>& TMap<TIDString, unsigned short>::operator=(TMap<TIDString, unsigned short> const&);
// STUB: SHH 0x10881590 ??$Serialize@UTEmotionSystem@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTEmotionSystem@@AAUTArchive@@@Z // The inline root serializer reserves sixty-eight more stack bytes than retail.
template void TXMLPropertyTextStreamWriter::Serialize<TEmotionSystem>(TXMLPropertyFormatter&, char const*, TEmotionSystem&, TArchive&);

void TGameFacialAnimation::GetExpressionList(TArray<const char*>& names) // FUNCTION: SHH 0x10876340
{
	TDialogueEngine* pDialogueEngine = TGO::Interface_DialogueEngine();
	if (pDialogueEngine)
		pDialogueEngine->GetExpressionList(names);
}

// FUNCTION: SHH 0x10879390 ??0TRGBA@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1087e0d0 ??$XML_ElementList@UTEmotionSystem_FacialSequence@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTEmotionSystem_FacialSequence@@@@H@Z
// FUNCTION: SHH 0x1087e240 ??$XML_ElementList@UTEmotionSystem_FacialMood@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTEmotionSystem_FacialMood@@@@H@Z
// FUNCTION: SHH 0x1087e6e0 ??$XML_ElementList@UTEmotionSystem_Pose@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTEmotionSystem_Pose@@@@H@Z
// FUNCTION: SHH 0x1087f4f0 ??$XML_ElementList@UTEmotionSystem_Expression@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTEmotionSystem_Expression@@@@H@Z
// FUNCTION: SHH 0x108828f0 ??1TEmotionSystem@@QAE@XZ
// FUNCTION: SHH 0x1087b500 ??$Res_DeserializeBinary@UTEmotionSystem@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
#include "XMLDataLoader.hpp"
template void* TXMLDataLoader::Res_DeserializeBinary<TEmotionSystem>(TArchive&, int, TFileName const&, void*);
// FUNCTION: SHH 0x1087ba10 ??$Res_DeserializeText@UTEmotionSystem@@@TXMLDataLoader@@SAPAXAAUTArchive@@HABUTFileName@@PAX@Z
template void* TXMLDataLoader::Res_DeserializeText<TEmotionSystem>(TArchive&, int, TFileName const&, void*);
// STUB: SHH 0x1087c340 ??$XML_DeserializeBinary@UTEmotionSystem@@@TXMLPropertyArchiveHandler@@QAE_NAAUTEmotionSystem@@AAUTArchive@@@Z // The inline formatter still differs in its stack reservation and instruction layout.
template bool TXMLPropertyArchiveHandler::XML_DeserializeBinary<TEmotionSystem>(TEmotionSystem&, TArchive&);
// FUNCTION: SHH 0x1087c590 ??$XML_DeserializeText@UTEmotionSystem@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTEmotionSystem@@AAUTArchive@@HPAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TEmotionSystem>(char const*, TEmotionSystem&, TArchive&, int, TSaxParserInterface*);
// STUB: SHH 0x1087c6c0 ??$XML_SerializeBinary@UTEmotionSystem@@@TXMLPropertyArchiveHandler@@QAE_NAAUTEmotionSystem@@AAUTArchive@@@Z // The inline formatter reserves 16 more bytes than retail.
template bool TXMLPropertyArchiveHandler::XML_SerializeBinary<TEmotionSystem>(TEmotionSystem&, TArchive&);
// STUB: SHH 0x1087df10 ??$Serialize@UTEmotionSystem@@@TXMLPropertyFormatter@@AAEXPBDAAUTEmotionSystem@@AAUTArchive@@@Z // The text writer's inline reservation leaves the formatter frame 16 bytes too large.
template void TXMLPropertyFormatter::Serialize<TEmotionSystem>(char const*, TEmotionSystem&, TArchive&);
// FUNCTION: SHH 0x10880d20 ??$XML_DeserializeText@UTEmotionSystem@@@TXMLPropertyArchiveHandler@@QAE_NPBDAAUTEmotionSystem@@AAUTTextReader@@PAUTSaxParserInterface@@@Z
template bool TXMLPropertyArchiveHandler::XML_DeserializeText<TEmotionSystem>(char const*, TEmotionSystem&, TTextReader&, TSaxParserInterface*);
// FUNCTION: SHH 0x10881740 ??$Deserialize@UTEmotionSystem@@@TXMLPropertyFormatter@@AAEXPBDAAUTEmotionSystem@@PBUTXMLPropNodeLink@@@Z
template void TXMLPropertyFormatter::Deserialize<TEmotionSystem>(char const*, TEmotionSystem&, TXMLPropNodeLink const*);
// STUB: SHH 0x10881ed0 ??$Deserialize@UTEmotionSystem@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTEmotionSystem@@PBUTXMLPropNodeLink@@@Z // The inline root serializer reserves sixty-eight more stack bytes than retail.
template void TXMLPropertyTextStreamReader::Deserialize<TEmotionSystem>(TXMLPropertyFormatter&, char const*, TEmotionSystem&, TXMLPropNodeLink const*);
// FUNCTION: SHH 0x1087a1a0 ??$XML_Deserialize@UTEmotionSystem@@@TXMLDataLoader@@SA_NPBDAAUTEmotionSystem@@ABUTFileName@@_N@Z
// FUNCTION: SHH 0x1087b6a0 ??$XML_DeserializeDelegate@UTEmotionSystem@@@TXMLDataLoader@@SA_NPBDAAUTEmotionSystem@@ABUTFileName@@IP6APAXAAUTArchive@@H2PAX@Z@Z
// FUNCTION: SHH 0x1087bbd0 ??$XML_SerializeBinaryOnlyIfNeeded@UTEmotionSystem@@@TXMLDataLoader@@SAXAAUTEmotionSystem@@ABUTFileName@@I@Z
// FUNCTION: SHH 0x1087bf30 ??4TEmotionSystem@@QAEAAU0@ABU0@@Z
