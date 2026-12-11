// include: c:\slayer\PC
// include: c:\slayer\pc\slayer\stdglobal
#include <Slayer\standard\TPropertySystem.h>
#include <StdGlobalResource.h>
#include <limits.h>
#include "../../Slayer/StdGlobal/StdGlobalMovieSubtitles.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "IMovieTrigger.h"
#include "GObjects/InstanceManager.h"
#include "GObjects/IMesh.h"
#include "GObjects/GO.h"
#include "../../Slayer/Engine/eGraphics/MoviePlayer/RndPlaybackInterface.h"
#include "TProperty.h"
#include "StdRTTI.h"
#include "../../Slayer/StdAudio/Compat/TSoundAPI.h"
#include "GObjects/ICinematicsManager.h"
#include "../../Slayer/Engine/eGraphics/Scene/RndWorld.h"
#include "../../Slayer/Engine/eGraphics/Scene/RndSector.h"
#include "../../Slayer/Engine/eGraphics/Scene/RndScene.h"
#include "../../Slayer/Engine/eGraphics/Geometry/RndModel.hpp"
#include "../../Slayer/Engine/eGraphics/Geometry/RndIMM.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../Slayer/StdGlobal/StdGlobalLocalizedText.h"
#include "../../Slayer/StdGlobal/StdGlobalIDStringTable.h"
#include "TGCoreInterface.h"
#include "../GMesh/GMMesh.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
// flags: /D RND_EXTERNAL
struct TRTTI; struct TMovieMesh;
// GLOBAL: SHH 0x11a95aac
TArray<TString> s_MovieNames;
// FUNCTION: SHH 0x10378050 ??0?$TArray@UTLineEntry@TMovieSubtitleManager@@@@QAE@XZ
// FUNCTION: SHH 0x103780d0 ??1?$TArray@UTLineEntry@TMovieSubtitleManager@@@@UAE@XZ
// FUNCTION: SHH 0x103781d0 ?Clear@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@QAEXXZ
// FUNCTION: SHH 0x10378260 ?OnHeapSwitch@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@UAEXXZ
// FUNCTION: SHH 0x103782a0 ?OnHeapReset@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@UAEXXZ
// FUNCTION: SHH 0x10378680 ?At@?$TArray@UTLineEntry@TMovieSubtitleManager@@@@QAEAAUTLineEntry@TMovieSubtitleManager@@H@Z
// FUNCTION: SHH 0x10378770 ??$Destroy@PAUTLineEntry@TMovieSubtitleManager@@@opt@@YAXPAUTLineEntry@TMovieSubtitleManager@@0@Z
#include "GObjects/CommandManager.h"
template TArray<TMovieSubtitleManager::TLineEntry>::TArray();
template TArray<TMovieSubtitleManager::TLineEntry>::~TArray();
template void TArray<TMovieSubtitleManager::TLineEntry>::Clear();
template void TArray<TMovieSubtitleManager::TLineEntry>::OnHeapSwitch();
template void TArray<TMovieSubtitleManager::TLineEntry>::OnHeapReset();
template TMovieSubtitleManager::TLineEntry& TArray<TMovieSubtitleManager::TLineEntry>::At(int);
template void opt::Destroy<TMovieSubtitleManager::TLineEntry*>(TMovieSubtitleManager::TLineEntry*, TMovieSubtitleManager::TLineEntry*);
// FUNCTION: SHH 0x10378370 ??0?$TArray@UTMovieMesh@@@@QAE@XZ
template TArray<TMovieMesh>::TArray();
// FUNCTION: SHH 0x103783f0 ??1?$TArray@UTMovieMesh@@@@UAE@XZ
template TArray<TMovieMesh>::~TArray();
// FUNCTION: SHH 0x103784f0 ?OnHeapSwitch@?$TArray@UTMovieMesh@@@@UAEXXZ
template void TArray<TMovieMesh>::OnHeapSwitch();
// FUNCTION: SHH 0x10378530 ?OnHeapReset@?$TArray@UTMovieMesh@@@@UAEXXZ
template void TArray<TMovieMesh>::OnHeapReset();
// FUNCTION: SHH 0x103787e0 ?At@?$TArray@UTMovieMesh@@@@QAEAAUTMovieMesh@@H@Z
template TMovieMesh& TArray<TMovieMesh>::At(int);
// FUNCTION: SHH 0x103788d0 ??$Destroy@PAUTMovieMesh@@@opt@@YAXPAUTMovieMesh@@0@Z
template void opt::Destroy<TMovieMesh*>(TMovieMesh*, TMovieMesh*);
// FUNCTION: SHH 0x10379910 ?SetLength@?$TArray@UTMovieMesh@@@@QAEXHABUTMovieMesh@@@Z
template void TArray<TMovieMesh>::SetLength(int, TMovieMesh const&);
// FUNCTION: SHH 0x10379a50 ?Add@?$TArray@UTMovieMesh@@@@QAEHABUTMovieMesh@@@Z
template int TArray<TMovieMesh>::Add(TMovieMesh const&);
// FUNCTION: SHH 0x10379ca0 ?Remove@?$TArray@UTMovieMesh@@@@QAE_NH@Z
template bool TArray<TMovieMesh>::Remove(int);
// FUNCTION: SHH 0x10379e50 ?Erase@?$TArray@UTMovieMesh@@@@QAEXPAUTMovieMesh@@0@Z
template void TArray<TMovieMesh>::Erase(TMovieMesh*, TMovieMesh*);
// FUNCTION: SHH 0x10379f40 ?Expand@?$TArray@UTMovieMesh@@@@AAEXH@Z
template void TArray<TMovieMesh>::Expand(int);
// FUNCTION: SHH 0x10379fe0 ?MoveToNewBuffer@?$TArray@UTMovieMesh@@@@AAEXXZ
template void TArray<TMovieMesh>::MoveToNewBuffer();
// FUNCTION: SHH 0x1037a060 ?SetAllocLength@?$TArray@UTMovieMesh@@@@QAEXH@Z
template void TArray<TMovieMesh>::SetAllocLength(int);
// FUNCTION: SHH 0x1037a1d0 ?Allocate@?$TArray@UTMovieMesh@@@@CAPAUTMovieMesh@@H@Z
template TMovieMesh* TArray<TMovieMesh>::Allocate(int);
// FUNCTION: SHH 0x10378640 ??_E?$TArray@UTMovieMesh@@@@UAEPAXI@Z

// FUNCTION: SHH 0x10378c50 ??1?$TProperty_GroupList@UTMovieMesh@@@@UAE@XZ
template TProperty_GroupList<TMovieMesh>::~TProperty_GroupList();
// FUNCTION: SHH 0x10378d00 ?GetTypeInfo@?$TProperty_GroupList@UTMovieMesh@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TMovieMesh>::GetTypeInfo()const ;
// FUNCTION: SHH 0x10378d30 ?IsTypeOf@?$TProperty_GroupList@UTMovieMesh@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TMovieMesh>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x10378db0 ?GetParentTypeInfo@?$TProperty_GroupList@UTMovieMesh@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TMovieMesh>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x10378de0 ?GetTypeName@?$TProperty_GroupList@UTMovieMesh@@@@UAEPBDXZ
template char const* TProperty_GroupList<TMovieMesh>::GetTypeName();
// FUNCTION: SHH 0x10378e00 ?NewProperty@?$TProperty_GroupList@UTMovieMesh@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TMovieMesh>::NewProperty()const ;
// FUNCTION: SHH 0x10378ee0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTMovieMesh@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TMovieMesh>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x10378f10 ?GetValue@?$TProperty_GroupList@UTMovieMesh@@@@UBEPAUTMovieMesh@@QAXF@Z
template TMovieMesh* TProperty_GroupList<TMovieMesh>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x10378fb0 ?SetValue@?$TProperty_GroupList@UTMovieMesh@@@@UAEXPAXABQAUTMovieMesh@@F@Z
template void TProperty_GroupList<TMovieMesh>::SetValue(void*, TMovieMesh* const&, short);
// FUNCTION: SHH 0x103790c0 ?SerializeList@?$TProperty_GroupList@UTMovieMesh@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TMovieMesh>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x10379220 ?SerializeItem@?$TProperty_GroupList@UTMovieMesh@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TMovieMesh>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10379280 ?ConstrainItem@?$TProperty_GroupList@UTMovieMesh@@@@MAEXPAXF@Z
template void TProperty_GroupList<TMovieMesh>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x103792c0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMovieMesh@@@@UTMovieMesh@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TMovieMesh>, TMovieMesh, TProperty_GroupInterface, TMovieMesh*>::NewProperty()const ;
// FUNCTION: SHH 0x10379370 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMovieMesh@@@@UTMovieMesh@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TMovieMesh>, TMovieMesh, TProperty_GroupInterface, TMovieMesh*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10379450 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMovieMesh@@@@UTMovieMesh@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TMovieMesh>, TMovieMesh, TProperty_GroupInterface, TMovieMesh*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10379490 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMovieMesh@@@@UTMovieMesh@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TMovieMesh>, TMovieMesh, TProperty_GroupInterface, TMovieMesh*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x103794d0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMovieMesh@@@@UTMovieMesh@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TMovieMesh>, TMovieMesh, TProperty_GroupInterface, TMovieMesh*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10379530 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMovieMesh@@@@UTMovieMesh@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TMovieMesh>, TMovieMesh, TProperty_GroupInterface, TMovieMesh*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x103795b0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMovieMesh@@@@UTMovieMesh@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TMovieMesh>, TMovieMesh, TProperty_GroupInterface, TMovieMesh*>::Constrain(void*, short);
// FUNCTION: SHH 0x10379660 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMovieMesh@@@@UTMovieMesh@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTMovieMesh@@@@QAX@Z
template TArray<TMovieMesh>& TPropertyTemplateBase<TProperty_GroupList<TMovieMesh>, TMovieMesh, TProperty_GroupInterface, TMovieMesh*>::GetList(void* const)const ;
// FUNCTION: SHH 0x103796c0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMovieMesh@@@@UTMovieMesh@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTMovieMesh@@QAXF@Z
template TMovieMesh& TPropertyTemplateBase<TProperty_GroupList<TMovieMesh>, TMovieMesh, TProperty_GroupInterface, TMovieMesh*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x10379780 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMovieMesh@@@@UTMovieMesh@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TMovieMesh>, TMovieMesh, TProperty_GroupInterface, TMovieMesh*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x10379d10 ??$rtti_cast@U?$TProperty_GroupList@UTMovieMesh@@@@@@YAPAU?$TProperty_GroupList@UTMovieMesh@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TMovieMesh>* rtti_cast<TProperty_GroupList<TMovieMesh> >(TRTTI*);
// FUNCTION: SHH 0x10379800 ??_E?$TProperty_GroupList@UTMovieMesh@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10378600 ??_E?$TArray@UTLineEntry@TMovieSubtitleManager@@@@UAEPAXI@Z

INSTANCE_IMPLEMENT(IMovieTrigger, ITrigger) // FUNCTION: SHH 0x10373910 // FUNCTION: SHH 0x10373920 // FUNCTION: SHH 0x10373930 // FUNCTION: SHH 0x10373940 // FUNCTION: SHH 0x10373950

TMovieMesh::TMovieMesh() // FUNCTION: SHH 0x10373990
{
	m_textureIndex = 0;
	if (TGO::RunningEditor())
		m_dMeshNameList.Add("None");
}

void TMovieMesh::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10373c70
{
	TProperty* pProperty = NULL;
	pProperty = pScriptDef->Prop_AddInstPtr("Mesh", m_pMesh, 0);
	pProperty->nSlayEdPropType = 2;
	pProperty->SetHelpText("Mesh to use for material blending.");
	pProperty = pScriptDef->Prop_AddComp("Scene Mesh", m_SceneMeshName, 0, esctModel);
	pProperty->nSlayEdPropType = 2;
	pProperty->SetHelpText("The names of the meshes in the scene file.");
	pProperty = pScriptDef->Prop_AddInt("Texture Index", m_textureIndex, 0, 0, 9);
	pProperty->SetHelpText("The index of the texture to replace with the movie.");
	if (TGO::RunningEditor())
	{
		pProperty = pScriptDef->Prop_AddDataDrpStrList("Mesh Names", m_dSubMeshList, 256, 0, m_dMeshNameList);
	}
	else
	{
		pScriptDef->Prop_AddStrList("Mesh Names", m_dSubMeshList, 256, 0);
	}
}

bool TMovieMesh::Setup() // FUNCTION: SHH 0x10373d80
{
	TResource<TRndModel> pRndModel;
	if (m_pMesh && m_SceneMeshName.Length())
		return false;

	m_dSubMesh.Clear();

	unsigned short meshIndex;

	if (m_pMesh)
	{
		if (m_pMesh->Mesh())
			pRndModel = m_pMesh->Mesh()->m_pModel;

		if (pRndModel.IsResourceValid())
		{
			if (m_dSubMeshList.Length())
			{
				for (int i = 0, listLength = m_dSubMeshList.Length(); i < listLength; ++i)
				{
					if (pRndModel->GetMesh(TIDString(m_dSubMeshList[i]), meshIndex))
					{
						m_dSubMesh.Add(pRndModel->GetMesh(meshIndex));
					}
				}
			}
			else
			{
				for (int i = 0, listLength = pRndModel->GetNumMeshes(); i < listLength; ++i)
				{
					m_dSubMesh.Add(pRndModel->GetMesh(i));
				}
			}
		}
	}
	else if (m_SceneMeshName.Length() && TRndWorld::GetWorld().IsPtrValid())
	{
		int indexofColon = m_SceneMeshName.FindNext(":", 0, false);
		TString sectorName = m_SceneMeshName.Mid(0, indexofColon);
		TString meshName = m_SceneMeshName.Mid(indexofColon + 1, m_SceneMeshName.Length() - indexofColon - 1);

		TResource<TRndSector> pSector = TRndWorld::GetWorld()->GetSectorByName(TIDString(sectorName));
		if (pSector.IsPtrValid())
		{
			for (int i = 0, listLength = pSector->GetModelCount(); i < listLength; ++i)
			{
				pRndModel = pSector->GetModel(i);
				if (pRndModel.IsPtrValid() && pRndModel->GetMesh(TIDString(meshName), meshIndex))
				{
					m_dSubMesh.Add(pRndModel->GetMesh(meshIndex));
					break;
				}
			}
		}
	}

	if (m_dSubMesh.Length() == 0)
		return false;
	return true;
}

IMovieTrigger::IMovieTrigger() // FUNCTION: SHH 0x10374340
	: m_pMovieInterface(0)
	, m_pTriggerWhenFinished(0)
	, m_firstFrame(1)
	, m_lastFrame(-1)
	, m_bKeepMovieInMemory(false)
	, m_bLooping(true)
	, m_bFullScreen(false)
	, m_bPlayBehindUI(true)
	, m_bSceneStateChanged(false)
	, m_bAllowSkipMovie(false)
{
	managerFlags |= 0x400;
	m_pMovieTexture = TResource<TRndTexture>();
	m_pMovieTexture.Allocate(0, RESOURCETYPE_TEXTURE);
	m_endFadeInTime = 0.5f;
	m_endFadeOutTime = 0.5f;
	m_bFadeOnEnd = false;
	m_startFadeInTime = 0.5f;
	m_startFadeOutTime = 0.5f;
	m_bFadeOnStart = false;
	m_bIsFadingOnStart = false;
	m_startFadeColor = TRGBA::Black();
	m_endFadeColor = TRGBA::Black();
	m_stoppedOnce = false;
	m_numHoldFadeInTicks = 1;
	m_numHoldFadeOutTicks = 1;
	m_fadingInTicks = -1;
	m_bIsFadingOnEnd = false;
}

void IMovieTrigger::PreCache() // FUNCTION: SHH 0x10374680
{
}

void IMovieTrigger::Object_Remove() // FUNCTION: SHH 0x103747b0
{
	IObject::Object_Remove();
	if (IsMoviePlaying())
		StopMovie();
	if (IsMovieLoaded())
		UnloadMovie();
	m_pMovieTexture.Free(true);
}

void IMovieTrigger::UnloadMovie() // FUNCTION: SHH 0x10375a20
{
	if (IsMovieLoaded())
	{
		TRndPlaybackInterface::Free(m_pMovieInterface);
		m_pMovieInterface = 0;
	}
}

bool IMovieTrigger::IsMovieLoaded() const // FUNCTION: SHH 0x10375a60
{
	return m_pMovieInterface != 0;
}

void IMovieTrigger::PauseMovie() // FUNCTION: SHH 0x10375d50
{
	if (IsMovieLoaded())
		m_pMovieInterface->Pause();
}

void IMovieTrigger::ResumeMovie() // FUNCTION: SHH 0x10375d90
{
	if (IsMovieLoaded())
		m_pMovieInterface->Play();
}

bool IMovieTrigger::IsMoviePlaying() const // FUNCTION: SHH 0x10375dd0
{
	if (m_pMovieInterface)
		return m_pMovieInterface->IsPlaying();
	return false;
}

bool IMovieTrigger::IsMovieFinished() const // FUNCTION: SHH 0x10375e10
{
	if (!IsMovieLoaded())
		return true;
	if (m_bLooping == true)
		return false;
	if (m_lastFrame == (int)m_pMovieInterface->GetCurrentFrameNumber())
		return true;
	if (m_pMovieInterface->GetNumFrames() == m_pMovieInterface->GetCurrentFrameNumber())
		return true;
	return false;
}

void IMovieTrigger::Trigger() // FUNCTION: SHH 0x10374810
{
	Parent::Trigger();
	if (m_bFadeOnStart)
	{
		SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);
		m_bIsFadingOnStart = true;
		m_fadingInTicks = m_numHoldFadeInTicks;
		TRGBA fadeColor(m_startFadeColor);
		static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->GetFader().SetUpFade(m_startFadeInTime, fadeColor);
	}
	else
		PlayMovie();
}
void IMovieTrigger::UnTrigger() // FUNCTION: SHH 0x103748e0
{
	Parent::UnTrigger();
	if (m_bFadeOnEnd)
	{
		SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);
		m_bIsFadingOnEnd = true;
		m_fadingInTicks = m_numHoldFadeOutTicks;
		TRGBA fadeColor(m_endFadeColor);
		static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->GetFader().SetUpFade(m_endFadeInTime, fadeColor);
	}
	else
	{
		StopMovie();
		if (m_pTriggerWhenFinished)
			GlobalSendTrigger(m_pTriggerWhenFinished, false, 0, 0, 0, 0);
		SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
	}
}



















bool IMovieTrigger::Init() // FUNCTION: SHH 0x10374690
{
	if (!Parent::Init())
		return false;

	if (IsKeptInMemory())
	{
		if (IsFullScreen())
			Warning(WARNING_LevelDesign, TString("IMovieTrigger with ID: %d is set as Full Screen and Kept in Memory.  This could be wasting a lot of memory.", GetID()));
		LoadMovie();
	}
	return true;
}










void IMovieTrigger::QueryMessages(TArray<TString>& dMessageList) // FUNCTION: SHH 0x10374d90
{
	dMessageList.Add("PlayMovie");
	dMessageList.Add("StopMovie");
	dMessageList.Add("PauseMovie");
	dMessageList.Add("ResumeMovie");
}

void IMovieTrigger::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10374e80
{
	Parent::Tick(params);

	if (m_bFadeOnEnd)
	{
		if (IsMoviePlaying())
		{
			float fFrameRate = m_pMovieInterface->GetFrameRate();
			float fEndTime = m_pMovieInterface->GetNumFrames() / fFrameRate;
			float fCurrentTime = m_pMovieInterface->GetCurrentFrameNumber() / fFrameRate;

			if (fEndTime - fCurrentTime <= m_endFadeInTime && !m_bIsFadingOnEnd && !m_bLooping)
			{
				TRGBA fadeColor(m_endFadeColor);
				static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->GetFader().SetUpFade(m_endFadeOutTime, fadeColor);
				m_bIsFadingOnEnd = true;
				m_fadingInTicks = m_numHoldFadeOutTicks;
			}
		}

		if (m_fadingInTicks >= 0 && !static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->GetFader().IsFading())
		{
			if (m_fadingInTicks == 0)
			{
				TRGBA fadeColor(m_endFadeColor);
				fadeColor.a = 0.0f;
				static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->GetFader().SetUpFade(m_endFadeInTime, fadeColor);
				m_fadingInTicks = -1;
				m_bIsFadingOnEnd = false;

				if (!m_stoppedOnce)
				{
					StopMovie();
					if (m_pTriggerWhenFinished)
						GlobalSendTrigger(m_pTriggerWhenFinished, false, 0, 0, 0, 0);
					SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
				}
			}
			else
			{
				--m_fadingInTicks;
			}
		}
	}

	if (m_bIsFadingOnStart)
	{
		if (m_fadingInTicks >= 0 && !static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->GetFader().IsFading())
		{
			if (m_fadingInTicks == 0)
			{
				PlayMovie();
				TRGBA fadeColor(m_startFadeColor);
				fadeColor.a = 0.0f;
				static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->GetFader().SetUpFade(m_endFadeInTime, fadeColor);
				m_fadingInTicks = -1;
				m_bIsFadingOnStart = false;
			}
			else
			{
				--m_fadingInTicks;
			}
		}
	}

	if (!IsMovieLoaded())
		return;

	if (IsMoviePlaying() && m_pMovieInterface)
		m_pMovieInterface->SetVolumeAllTracks(IStandard->base.pIF->pDynamicParams->soundVolumeFX);

	if (IsMovieFinished() && !m_bFadeOnEnd)
	{
		StopMovie();
		if (m_pTriggerWhenFinished)
			GlobalSendTrigger(m_pTriggerWhenFinished, false, 0, 0, 0, 0);
		return;
	}

	if (m_pMovieInterface->IsPaused())
		return;

	m_elapsedTime += params.elapsed;

	if (m_dSubtitleLines.Length() && m_currentSubtitle < m_dSubtitleLines.Length())
	{
		if (m_elapsedTime > m_dSubtitleLines[m_currentSubtitle].m_startTime)
		{
			TMovieSubtitleManager::TLineEntry& thisLine = m_dSubtitleLines[m_currentSubtitle];
			TGCoreInterface::GetGCoreInterface()->DisplayDialogText(0,
				IStandard->base.pIF->pStringTable->GetLocalText(TIDString(IStandard->base.pIF->pMovieSubtitleManager->String(thisLine.m_speaker)), 0),
				IStandard->base.pIF->pStringTable->GetLocalText(thisLine.m_stringID, 0),
				0, 0, 0, thisLine.m_duration);
			++m_currentSubtitle;
		}
	}

	if (CheckUserInput())
	{
		UnTrigger();
		return;
	}

	if (m_bLooping == true && m_lastFrame == (int)m_pMovieInterface->GetCurrentFrameNumber())
	{
		m_pMovieInterface->Seek((unsigned int)m_firstFrame);
	}

	if (!IsFullScreen())
		UpdateMeshListFromMovie();
	else
		TRndPlaybackInterface::GetFullscreenQuadGeometry()->AddToRenderList(TRndScene::GetDefaultUI2DListID(), -1);
}








void IMovieTrigger::LoadMovie() // FUNCTION: SHH 0x103759a0
{
	if (!IsMovieLoaded())
	{
		m_pMovieInterface = TRndPlaybackInterface::LoadMovie(*m_movieName, m_bFullScreen, m_bPlayBehindUI);
		bool bSoundEnabled = !!TSoundAPI::GetSingleton()->GetContext();
		m_pMovieInterface->SetSoundEnabled(bSoundEnabled);
	}
}































#include "../../Slayer/Engine/eGraphics/Scene/RndScene.h"

void IMovieTrigger::StopMovie() // FUNCTION: SHH 0x10375ca0
{
	m_stoppedOnce = true;







	if (m_bSceneStateChanged)
	{

		TRndScene::RestoreAllActiveLists();
		TRndScene::SetActive(TRndScene::Get3DDebugList(), true);
		TRndScene::SetActive(TRndScene::Get2DDebugList(), true);
		TRndScene::SetActive(TRndScene::GetDefaultUI2DListID(), true);
		TRndScene::SetActive(TRndScene::GetDefaultUI3DListID(), true);
		TRndScene::SetActive(TRndScene::GetDefaultUI2DPost3DListID(), true);
		m_bSceneStateChanged = false;
		TGO::ResumeFreezeState();
	}
	if (!IsKeptInMemory())
	{
		UnloadMovie();
	}
}
















































#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"



bool IMovieTrigger::CheckUserInput() const // FUNCTION: SHH 0x10375eb0
{

	if (!m_bAllowSkipMovie)
	{
		return false;
	}

	if (m_bIsFadingOnEnd)
	{
		return false;
	}
	unsigned char inputStream = static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream);
	// Command IDs from the Xbox 360 symbols.
	enum { COMMAND_SKIP_CUTSCENE = 0x45, COMMAND_UI_START = 0x30 };
	if (TGO::GetButton(COMMAND_SKIP_CUTSCENE, inputStream, false))
	{
		static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IgnoreCommandUntilRelease(inputStream, COMMAND_UI_START, true);
		return true;
	}

	return false;
}



















#include "../../Slayer/StdOS/PC/pcStdFile.h"

void IMovieTrigger::SlayEd_Init() // FUNCTION: SHH 0x103760f0
{


	s_MovieNames.Clear();

	TString movieFolder("Movies\\*.bik");
	TArray<TRefFile *> refs;

	if (Dir_Find(refs, movieFolder, true, false, false) == true)
	{
		for (int i = 0, numRefs = refs.Length(); i < numRefs; ++i)
		{
			TString movieName(refs[i]->name);
			movieName.Path_StripExt();
			s_MovieNames.Add(movieName);
		}
	}
}

















void IMovieTrigger::Prop_Serialize() // FUNCTION: SHH 0x10376220
{
	ITrigger::Prop_Serialize();
	TScriptDef* pDef = GetClassScriptDef();
	TProperty* pProperty = NULL;
	if (s_MovieNames.IsEmpty())
		s_MovieNames.Add(TString("None"));
	pProperty = pDef->Prop_AddDynDrpStr("Movie", m_movieName, 0, s_MovieNames);
	pProperty->SetHelpText("The file name of the movie from the Movies folder.");
	pProperty = pDef->Prop_AddInt("First Frame", m_firstFrame, 0, INT_MIN, INT_MAX);
	pProperty->SetHelpText("The number of the first frame of the movie to play.");
	pProperty = pDef->Prop_AddInt("Last Frame", m_lastFrame, 0, INT_MIN, INT_MAX);
	pProperty->SetHelpText("The number of the last frame of the movie to play.");
	pProperty = pDef->Prop_AddBool("Looping", m_bLooping, 0);
	pProperty->SetHelpText("Should this movie loop until Untriggered.");
	pProperty = pDef->Prop_AddBool("Keep in Memory", m_bKeepMovieInMemory, 0);
	pProperty->SetHelpText("If set to true, this movie will be loaded at startup and kept active in memory the whole level.  This should be used for small resolution, repeatedly played movies to avoid a hiccup in the frame rate.  Avoid using it on large resolution movies.  The length of the movie does not matter.");
	pProperty = pDef->Prop_AddBool("Full Screen", m_bFullScreen, 0);
	pProperty->SetHelpText("Should this movie play Full Screen.");
	pProperty = pDef->Prop_AddBool("Play Behind UI", m_bPlayBehindUI, 0);
	pProperty->SetHelpText("Should this movie play behind the User Interface.");
	pProperty = pDef->Prop_AddBool("Allow Skip Movie", m_bAllowSkipMovie, 0);
	pProperty->SetHelpText("Is the player allowed to skip the movie.");
	pProperty = pDef->Prop_AddInstPtr("Trigger When Finished", m_pTriggerWhenFinished, 0);
	pProperty->nSlayEdPropType = 2;
	pProperty->SetHelpText("The object to trigger when the movie finishes.");
	pProperty = pDef->Prop_AddGrpList_("Linked Meshes", m_dMovieMeshList, 256, 0, __FILE__, __LINE__);
	pProperty->nSlayEdPropType = 2;
	pProperty->SetHelpText("List of linked Meshes.");
	pProperty = pDef->Prop_AddBool("Fade On Start", m_bFadeOnStart, 0)->SetHelpText("Set to true if you want to fade out of the game and back into this movie");
	pProperty = pDef->Prop_AddClr("Start Fade Color", m_startFadeColor, 0)->SetHelpText("On Trigger, the color to fade to while the game is running");
	pProperty = pDef->Prop_AddFlt("Start Fade In Time", m_startFadeInTime, 0, -1e38f, 1e38f)->SetHelpText("On Trigger, the time it takes to reach the solid color");
	pProperty = pDef->Prop_AddInt("Hold Fade In Ticks", m_numHoldFadeInTicks, 0, 0, INT_MAX)->SetHelpText("On Trigger, the number of frames to hold the solid color");
	pProperty = pDef->Prop_AddFlt("Start Fade Out Time", m_startFadeOutTime, 0, -1e38f, 1e38f)->SetHelpText("On Trigger, once the solid color is done being held, the time it takes to fade into the movie");
	pProperty = pDef->Prop_AddBool("Fade On End", m_bFadeOnEnd, 0)->SetHelpText("Set to true if you want to fade out from the movie back into the game");
	pProperty = pDef->Prop_AddClr("End Fade Color", m_endFadeColor, 0)->SetHelpText("The color to fade to while the movie is ending");
	pProperty = pDef->Prop_AddFlt("End Fade In Time", m_endFadeInTime, 0, -1e38f, 1e38f)->SetHelpText("The time it takes to reach the solid color while the movie is ending");
	pProperty = pDef->Prop_AddInt("Hold Fade Out Ticks", m_numHoldFadeOutTicks, 0, 0, INT_MAX)->SetHelpText("The number of frames to hold the solid color before fading back into the game (We use this to hide ugly frames that are needed to get the player and world back in order before we see the game again)");
	pProperty = pDef->Prop_AddFlt("End Fade Out Time", m_endFadeOutTime, 0, -1e38f, 1e38f)->SetHelpText("Once the solid color is done being held, the time it takes to fade back into the game");
}

const char* IMovieTrigger::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10376ac0
{
	return "movieplayer";
}

#include "../../Slayer/Engine/eGraphics/Geometry/RndModel.hpp"
#include "../../Slayer/Engine/eGraphics/Geometry/RndMesh.h"
#include "../../Slayer/Engine/eGraphics/VisualHints/RndVisualHint_Texture.h"
#include "GObjects/IMessenger.h"
#include "GObjects/TInstRenderData.h"

static inline TEInterface* IEngine() { return IStandard->base.pIF; }

void TMovieMesh::SlayEd_QueryDrawInfo() // FUNCTION: SHH 0x10373a60
{
	m_dMeshNameList.Clear();
	if (m_pMesh)
	{
		TGMMeshSpec* pMeshSpec = 0;
		TGMMesh* pMesh = 0;
		TRndModel* pRndModel = 0;
		m_pMesh->Mesh_Get(pMeshSpec, pMesh);
		if (pMeshSpec)
		{
			pRndModel = (TRndModel*)IEngine()->Res()->Lock(pMeshSpec->m_file.GetFile(REMOVE_EXT), RESOURCETYPE_MODEL, 0);
		}
		if (pRndModel)
		{
			for (int i = 0, numMeshes = pRndModel->GetNumMeshes(); i < numMeshes; ++i)
			{
				TRndMeshStatic* pSub = pRndModel->GetMesh(i);
				m_dMeshNameList.Add(pSub->GetName());
			}
			IEngine()->Res()->Unlock(pRndModel);
		}
	}
	if (m_dMeshNameList.IsEmpty())
		m_dMeshNameList.Add("None");
}

void IMovieTrigger::ReceiveMessage(TTriggerMessage* pMessage) // FUNCTION: SHH 0x10374a00
{
	if (pMessage->m_tag == TIDStringLiteral("PlayMovie"))
	{
		PlayMovie();
	}
	else if (pMessage->m_tag == TIDStringLiteral("StopMovie"))
	{
		StopMovie();
		if (m_pTriggerWhenFinished)
			GlobalSendTrigger(m_pTriggerWhenFinished, false, 0, false, 0, false);
		SetManagerFlags(managerFlags & ~MANAGERFLAG_UNK8);
	}
	else if (pMessage->m_tag == TIDStringLiteral("PauseMovie"))
	{
		PauseMovie();
	}
	else if (pMessage->m_tag == TIDStringLiteral("ResumeMovie"))
	{
		ResumeMovie();
	}
}

bool IMovieTrigger::SetupMeshList() // FUNCTION: SHH 0x10375760
{
	for (int i = 0, len = m_dMovieMeshList.Length(); i < len; ++i)
	{
		if (!m_dMovieMeshList[i].Setup())
		{
			if (m_dMovieMeshList[i].m_pMesh && m_dMovieMeshList[i].m_SceneMeshName.Length())
			{
				Warning(WARNING_LevelDesign, TString("IMovieTrigger %d has both a linked object and a sector name, this is a faulty setup.", GetID()));
				return false;
			}
			if (!m_dMovieMeshList[i].m_dSubMesh.Length())
			{
				Warning(WARNING_LevelDesign, TString("IMovieTrigger %d has a faulty setup."));
				return false;
			}
		}
	}
	return true;
}

void IMovieTrigger::PlayMovie() // FUNCTION: SHH 0x10375a80
{
	m_stoppedOnce = false;
	if (!IsMovieLoaded())
		LoadMovie();
	if (!IsMovieLoaded())
		return;
	if (!IsFullScreen() && !SetupMeshList())
		return;
	SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);
	m_pMovieInterface->Loop(m_bLooping);
	if (m_firstFrame != 1)
		m_pMovieInterface->Seek((unsigned int)m_firstFrame);
	if (IsFullScreen() && !m_bSceneStateChanged)
	{
		TRndScene::DisableAllActiveLists();
		TRndScene::SetActive(TRndScene::Get3DDebugList(), true);
		TRndScene::SetActive(TRndScene::Get2DDebugList(), true);
		TRndScene::SetActive(TRndScene::GetDefaultUI2DListID(), true);
		TRndScene::SetActive(TRndScene::GetDefaultUI3DListID(), true);
		TRndScene::SetActive(TRndScene::GetDefaultUI2DPost3DListID(), true);
		m_bSceneStateChanged = true;
		TGO::OverrideFreezeState(true, false, false, false);
	}
	m_elapsedTime = 0.0f;
	m_currentSubtitle = 0;
	m_dSubtitleLines.Clear();
	if (IStandard->base.pIF->pMovieSubtitleManager)
		IStandard->base.pIF->pMovieSubtitleManager->Query(*m_movieName, m_dSubtitleLines);
	m_pMovieInterface->SetVolumeAllTracks(IStandard->base.pIF->pDynamicParams->soundVolumeFX);
	m_pMovieInterface->Play();
}

void IMovieTrigger::UpdateMeshListFromMovie() // FUNCTION: SHH 0x10375f30
{
	if (!IsMovieLoaded())
		return;
	if (IsFullScreen())
		return;
	m_pMovieTexture.SetPtr(m_pMovieInterface->GetCurrentFrame());
	for (int i = 0, len = m_dMovieMeshList.Length(); i < len; ++i)
	{
		for (int j = 0, subLen = m_dMovieMeshList[i].m_dSubMesh.Length(); j < subLen; ++j)
		{
			TResource<TRndMaterial> mat;
			m_dMovieMeshList[i].m_dSubMesh[j]->VisualHint_Texture(m_pMovieTexture, mat, m_dMovieMeshList[i].m_textureIndex, false);
		}
	}
}

void IMovieTrigger::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x10376730
{
	ITrigger::SlayEd_QueryDrawInfo(dList);
	for (int i = 0, len = m_dMovieMeshList.Length(); i < len; ++i)
		m_dMovieMeshList[i].SlayEd_QueryDrawInfo();
	if (m_pTriggerWhenFinished)
		dList.Add(new TInstRenderDataLink(this, m_pTriggerWhenFinished, TRGB(0.0f, 0.0f, 1.0f), true, 1.0f, false));
	for (int i = 0, len = m_dMovieMeshList.Length(); i < len; ++i)
	{
		if (m_dMovieMeshList[i].m_pMesh)
			dList.Add(new TInstRenderDataLink(this, m_dMovieMeshList[i].m_pMesh, TRGB(0.0f, 1.0f, 0.0f), true, 1.0f, false));
	}
}

// FUNCTION: SHH 0x10377960 ??0TRndVisualHintP_Texture@@QAE@AAU?$TResource@UTRndTexture@@@@I_N@Z
// FUNCTION: SHH 0x10377a60 ?Duplicate@TRndVisualHintP_Texture@@MAEPAUTRndVisualHint@@XZ
// FUNCTION: SHH 0x10377b10 ??_GTRndVisualHintP_Texture@@UAEPAXI@Z
// FUNCTION: SHH 0x10377b60 ??3TRndVisualHintT_Texture@@SAXPAX@Z
// FUNCTION: SHH 0x10377b70 ?Duplicate@TRndVisualHintT_Texture@@MAEPAUTRndVisualHint@@XZ
// FUNCTION: SHH 0x10377c30 ??_ETRndVisualHintT_Texture@@UAEPAXI@Z
// FUNCTION: SHH 0x10377c70 ?Allocate@?$TResource@UTRndTexture@@@@QAE_NPAUTRndTexture@@W4RESOURCETYPE@@@Z

// FUNCTION: SHH 0x10377740 ?WaitTriggerDelayEnded@ITrigger@@UAEXXZ
// FUNCTION: SHH 0x10377750 ?GetTypeInfo@IMovieTrigger@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10377780 ?IsTypeOf@IMovieTrigger@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x10377820 ?GetParentTypeInfo@IMovieTrigger@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x10377850 ?GetTypeName@IMovieTrigger@@UAEPBDXZ
// FUNCTION: SHH 0x10377870 ?IsEditorType@IMovieTrigger@@UBE_NXZ
// FUNCTION: SHH 0x10377880 ??_GIMovieTrigger@@UAEPAXI@Z
// FUNCTION: SHH 0x103778c0 ??1IMovieTrigger@@UAE@XZ
// FUNCTION: SHH 0x1037a3a0 ?CreateInstance@?$TScriptDefTemplate@UIMovieTrigger@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x1037a520 ?GetTypeInfo@?$TScriptDefTemplate@UIMovieTrigger@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1037a550 ?CreateDefaultInstance@?$TScriptDefTemplate@UIMovieTrigger@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x1037a6f0 ??_E?$TScriptDefTemplate@UIMovieTrigger@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10378930 ??$Prop_AddGrpList__@UTMovieMesh@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTMovieMesh@@@@FG0H@Z
// FUNCTION: SHH 0x10378c70 ??1TMovieMesh@@QAE@XZ
// FUNCTION: SHH 0x10379840 ??4TMovieMesh@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x103798d0 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTMovieMesh@@@@UTMovieMesh@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x10379d80 ??0TMovieMesh@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1037a220 ??$UninitializedCopy@PAUTMovieMesh@@PAU1@@opt@@YAXPAUTMovieMesh@@00@Z
// FUNCTION: SHH 0x1037a2e0 ??$MoveOpt@PAUTMovieMesh@@PAU1@@detail@opt@@YAXPAUTMovieMesh@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10377db0 ?Free@?$TResource@UTRndTexture@@@@QAE_N_N@Z
template bool TResource<TRndTexture>::Free(bool);
