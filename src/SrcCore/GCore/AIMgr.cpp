#include "StdDynArray.hpp"
#include "AIMgr.h"
struct TAI;
// include: c:\slayer\PC
// FUNCTION: SHH 0x10606a50 ??0?$TArray@PAUTAI@@@@QAE@XZ
// FUNCTION: SHH 0x10606ad0 ?Reset@?$TArray@PAUTAI@@@@QAEXXZ
// FUNCTION: SHH 0x10606b80 ?OnHeapSwitch@?$TArray@PAUTAI@@@@UAEXXZ
// FUNCTION: SHH 0x10606bc0 ?OnHeapReset@?$TArray@PAUTAI@@@@UAEXXZ
// FUNCTION: SHH 0x10606c80 ?Add@?$TArray@PAUTAI@@@@QAEHABQAUTAI@@@Z
// FUNCTION: SHH 0x10606de0 ?Contains@?$TArray@PAUTAI@@@@QBE_NABQAUTAI@@@Z
// FUNCTION: SHH 0x10606e40 ??_E?$TArray@PAUTAI@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10606e80 ??1?$TArray@PAUTAI@@@@UAE@XZ
// FUNCTION: SHH 0x10606f70 ?At@?$TArray@PAUTAI@@@@QAEAAPAUTAI@@H@Z
// FUNCTION: SHH 0x10607060 ?Remove@?$TArray@PAUTAI@@@@QAE_NH@Z
// FUNCTION: SHH 0x106070d0 ?Idx@?$TArray@PAUTAI@@@@QBEHABQAUTAI@@@Z
// FUNCTION: SHH 0x10607130 ?Expand@?$TArray@PAUTAI@@@@AAEXH@Z
// FUNCTION: SHH 0x106071d0 ?MoveToNewBuffer@?$TArray@PAUTAI@@@@AAEXXZ
// FUNCTION: SHH 0x10607280 ?Erase@?$TArray@PAUTAI@@@@QAEXPAPAUTAI@@0@Z
// FUNCTION: SHH 0x10607360 ?SetAllocLength@?$TArray@PAUTAI@@@@QAEXH@Z
// FUNCTION: SHH 0x10607510 ?Allocate@?$TArray@PAUTAI@@@@CAPAPAUTAI@@H@Z

template TArray<TAI*>::TArray();
template void TArray<TAI*>::Reset();
template void TArray<TAI*>::OnHeapSwitch();
template void TArray<TAI*>::OnHeapReset();
template int TArray<TAI*>::Add(TAI* const&);
template bool TArray<TAI*>::Contains(TAI* const&)const ;
template TArray<TAI*>::~TArray();
template TAI*& TArray<TAI*>::At(int);
template bool TArray<TAI*>::Remove(int);
template int TArray<TAI*>::Idx(TAI* const&)const ;
template void TArray<TAI*>::Expand(int);
template void TArray<TAI*>::MoveToNewBuffer();
template void TArray<TAI*>::Erase(TAI**, TAI**);
template void TArray<TAI*>::SetAllocLength(int);
template TAI** TArray<TAI*>::Allocate(int);

#include "GObjects/AI.h"
#include "AIStimulusMgr.h"
#include "AINavMeshFloodFiller.h"
#include "AIDebug.h"
#include "AIDebugCommands.h"
#include "AIWorkingMemory.h"
#include "AISensorMgr.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
#include "AISquadMgr.h"
#include "AIPlanner.h"
#include "AIActionMgr.h"
#include "AIPathFinder.h"
#include "AIConditionMgr.h"
#include "AIDatabase.h"
#include "AITools.h"
#include "GO.h"
#include "GObjects/ICharacter.h"

TAITimeMgr::TAITimeMgr() // FUNCTION: SHH 0x10605510
{
	m_fAILastDelta = 0.0f;
	m_fAIElapsed = 0.0f;
}
TAITimeMgr::~TAITimeMgr() // FUNCTION: SHH 0x10605540
{
}










void TAITimeMgr::Tick(float fElapsed) // FUNCTION: SHH 0x10605550
{
	m_fAIElapsed += fElapsed;
	m_fAILastDelta = fElapsed;
}


#include "GObjects/TNavMeshRenderer.h"
#include "../../Slayer/Tools/HavokTools/GNavMesh/nm_pathnode.h"
#include "../../Slayer/Tools/HavokTools/GNavMesh/tnavmesh.h"

TAISquadMgr* TAIMgr::s_pSquadMgr = 0;
TAIPlanner* TAIMgr::s_pPlanner = 0;
TAIStimulusMgr* TAIMgr::s_pStimulusMgr = 0;
TAIWorkingMemory* TAIMgr::s_pWorkingMemoryCentral = 0;
TAITimeMgr* TAIMgr::s_pTimeMgr = 0;
TAIActionMgr* TAIMgr::s_pActionMgr = 0;
TAIPathFinder* TAIMgr::s_pPathFinder = 0;
TNavMeshRenderer* TAIMgr::s_pNavMeshRenderer = 0;
TArray<TAI*>* TAIMgr::s_pdRegisteredAIs = 0;
int TAIMgr::s_iNextAIToProcess = 0;
static TArray<IObject*>* s_pCharacterCache = 0;
















void TAIMgr::InitializeAI() // FUNCTION: SHH 0x10605590
{


	if (!s_pPlanner)
	{
		s_pPlanner = new TAIPlanner;
	}

	if (!s_pStimulusMgr)
	{
		s_pStimulusMgr = new TAIStimulusMgr;
	}

	if (!s_pTimeMgr)
	{
		s_pTimeMgr = new TAITimeMgr;
	}

	if (!s_pWorkingMemoryCentral)
	{
		s_pWorkingMemoryCentral = new TAIWorkingMemory;
	}

	if (!s_pdRegisteredAIs)
	{
		s_pdRegisteredAIs = new TArray<TAI*>;
	}

	if (!s_pActionMgr)
	{
		s_pActionMgr = new TAIActionMgr;
	}
	if (!s_pPathFinder)
	{
		s_pPathFinder = new TAIPathFinder;
	}
	if (!s_pSquadMgr)
	{
		s_pSquadMgr = new TAISquadMgr;
	}

	if (!s_pCharacterCache)
	{
		s_pCharacterCache = new TArray<IObject*>;
	}


	if (!s_pNavMeshRenderer)
	{
		s_pNavMeshRenderer = new TNavMeshRenderer;
	}




	s_pActionMgr->InitAIActionMgr();
	s_pPlanner->InitAIPlanner();
	s_pSquadMgr->Initialize();

	TAIConditionMgr::GetInstance()->InitializeConditions();
	TAIDebugMgr::Initialize(100, "AI_DebugLog.txt");

	TAIDebugCommandMgr::GetInstance();

}

void TAIMgr::TerminateAI() // FUNCTION: SHH 0x106059a0
{

	delete s_pCharacterCache;
	s_pCharacterCache = 0;


	delete s_pPlanner;
	s_pPlanner = 0;


	delete s_pStimulusMgr;
	s_pStimulusMgr = 0;


	delete s_pTimeMgr;
	s_pTimeMgr = 0;


	delete s_pWorkingMemoryCentral;
	s_pWorkingMemoryCentral = 0;


	delete s_pActionMgr;
	s_pActionMgr = 0;


	delete s_pdRegisteredAIs;
	s_pdRegisteredAIs = 0;


	delete s_pPathFinder;
	s_pPathFinder = 0;


	delete s_pSquadMgr;
	s_pSquadMgr = 0;


	delete s_pNavMeshRenderer;



	TAIConditionMgr::GetInstance()->Destroy();
	TAIDebugMgr::Cleanup();
	TAIDatabaseMgr::Destroy();
}










void TAIMgr::WorldPreStart() // FUNCTION: SHH 0x10605c40
{


	s_pStimulusMgr->TermStimulusMgr();
	s_pWorkingMemoryCentral->ResetWorkingMemory();
	s_pdRegisteredAIs->Reset();
	s_pCharacterCache->Reset();
	s_pPathFinder->Reset();
	s_pPlanner->Reset();
	s_pSquadMgr->DeleteSquads();
}









void TAIMgr::WorldPostStart() // FUNCTION: SHH 0x10605ca0
{
	s_pWorkingMemoryCentral->ResetWorkingMemory();
	s_pStimulusMgr->InitStimulusMgr();
	s_pSquadMgr->Initialize();
	s_pPathFinder->Initialize();

	IObject* pPlayer = TGO::GetPlayer();





	if (pPlayer)
		s_pStimulusMgr->AddSensingObject(static_cast<ICharacter*>(pPlayer)->GetAI());



	if (!TNMPathNodeManager::AlreadyGeneratedList())
	{
		TNMPathNodeManager::GeneratePathNodeList();
	}

	s_pNavMeshRenderer->Initialize(TNavMesh::GetSingleton());
}









void TAIMgr::OnMapUnload() // FUNCTION: SHH 0x10605d30
{
	TAINavMeshFaceFloodFiller::OnMapUnload();
	TAINavMeshFloodFiller::OnMapUnload();
	TAIDebugMgr::OnMapUnload();

	TAIDebugCommandMgr::GetInstance()->ClearPrimitives();
}










void TAIMgr::Save() // FUNCTION: SHH 0x10605d60
{

}

void TAIMgr::Load() // FUNCTION: SHH 0x10605d70
{

}

void TAIMgr::UpdateDebugLevel() // FUNCTION: SHH 0x10605d80
{

	unsigned int debugLevel = AIDEBUG_FLAG_OFF;

	unsigned int renderFlags = AIDEBUGRND_NONE;

	if (IStandard->base.pIF->pDynamicParams->aiDebugGeneral)

		debugLevel |= AIDEBUG_FLAG_SHOWGENERAL;

	if (IStandard->base.pIF->pDynamicParams->aiDebugActions)

		debugLevel |= AIDEBUG_FLAG_SHOWACTIONS;

	if (IStandard->base.pIF->pDynamicParams->aiDebugGoals)

		debugLevel |= AIDEBUG_FLAG_SHOWGOALS;

	if (IStandard->base.pIF->pDynamicParams->aiDebugPlanning)

		debugLevel |= AIDEBUG_FLAG_SHOWPLANNING;

	if (IStandard->base.pIF->pDynamicParams->aiDebugTargeting)

		debugLevel |= AIDEBUG_FLAG_SHOWTARGETING;

	if (IStandard->base.pIF->pDynamicParams->aiDebugSensing)

		debugLevel |= AIDEBUG_FLAG_SHOWSENSING;

	if (IStandard->base.pIF->pDynamicParams->aiDebugAstar)

		debugLevel |= AIDEBUG_FLAG_SHOWASTAR;

	if (IStandard->base.pIF->pDynamicParams->aiDebugDialog)

		debugLevel |= AIDEBUG_FLAG_DEBUGDIALOG;

	if (IStandard->base.pIF->pDynamicParams->aiDebugHints)
		renderFlags |= AIDEBUGRND_SHOWHINTS;








	TAIDebugMgr::m_nDebugLevelFlags = debugLevel;
	TAIDebugMgr::m_nRenderDebugFlags = renderFlags;
	TAIDebugMgr::Update();
}











void TAIMgr::Tick(float fElapsed) // FUNCTION: SHH 0x10605ec0
{



	UpdateDebugLevel();






	Mem_PushCategory("AI", MEMORYGROUP_PROGRAMMING);

	TTimerManager::PushGroup(__FILE__, __LINE__, TIMERCAT_AI);
	TTimerManager::PushTimer(__FILE__, __LINE__, "AI_MgrTick");

	s_pTimeMgr->Tick(fElapsed);





	TTimerManager::PushTimer(__FILE__, __LINE__, "AI_CharStimulus");
	UpdateAICharacterStimuli();
	TTimerManager::PopTimer(__FILE__, __LINE__);



	TTimerManager::PushTimer(__FILE__, __LINE__, "AI_StimMgr");
	s_pStimulusMgr->Update();
	TTimerManager::PopTimer(__FILE__, __LINE__);



	TTimerManager::PushTimer(__FILE__, __LINE__, "AI_Sensors");
	UpdateAISensors();
	TTimerManager::PopTimer(__FILE__, __LINE__);



	TTimerManager::PushTimer(__FILE__, __LINE__, "AI_Squads");
	s_pSquadMgr->Update();
	TTimerManager::PopTimer(__FILE__, __LINE__);



	CollectGarbage();

	TTimerManager::PopTimer(__FILE__, __LINE__);

	TTimerManager::PopGroup(TIMERCAT_AI);

	Mem_PopCategory("AI");
}









void TAIMgr::UpdateAICharacterStimuli() // FUNCTION: SHH 0x10606010 // retail stores 1 into an unused dword local at the end of the if (!pRecord) block (X360 line 488); its name and type are not known
{


	s_pCharacterCache->Reserve(64);
	s_pCharacterCache->Clear();
	IObject::Object_QueryList(*s_pCharacterCache, ICharacter::GetClassScriptDef(), true);



	for (int i = 0; i < s_pCharacterCache->Length(); i++)
	{
		ICharacter* pCharacter = static_cast<ICharacter*>((*s_pCharacterCache)[i]);
		TAIStimulusRecord* pRecord = GetStimulusMgr()->GetStimulusRecord(STIMTYPE_CharacterVisible, pCharacter->id);



		if (!pCharacter->Ghosted() && !TAITools::CharacterIsDead(pCharacter))
		{

			if (!pRecord)
			{

				TAIStimulusRecordCreateStruct createStruct(STIMTYPE_CharacterVisible, pCharacter->Mtx_GetPosition(), pCharacter->id);
				createStruct.m_hStimulusTarget = pCharacter->id;
				createStruct.m_hStimulusSource = pCharacter->id;
				createStruct.m_dwDynamicPosFlags = TAIStimulusRecord::DYNAMICPOS_TrackTarget;

				unsigned int stimulusID = GetStimulusMgr()->RegisterStimulus(createStruct);
				pRecord = GetStimulusMgr()->GetStimulusRecord(stimulusID);
				{ int __aiDebugHook = 1; } // RULE-EXCEPTION: R17, X360 Slayer_d.pdb records an unused __aiDebugHook local here
			}
		}
		else if (pRecord)
		{
			s_pStimulusMgr->RemoveStimulus(pRecord->m_stimulusID);
		}
	}
}























void TAIMgr::UpdateAISensors() // FUNCTION: SHH 0x10606200
{






	TAI* pAI = 0;




	int iCurrentAI = 0;





	if (!s_pdRegisteredAIs)
		return;

	if (s_pdRegisteredAIs->Length() <= 0)
		return;












	TArray<TAI*>& dRegisteredAIs = *s_pdRegisteredAIs;
	if (s_iNextAIToProcess >= dRegisteredAIs.Length())
		s_iNextAIToProcess = 0;





	while (s_iNextAIToProcess != 0 && iCurrentAI != s_iNextAIToProcess)
		++iCurrentAI;


	int iFirstAI = iCurrentAI;
	bool bLooped = false;

	bool bUpdateDistributedSensors = true;



	while (!bLooped)
	{
		pAI = dRegisteredAIs[iCurrentAI];



		if (iCurrentAI + 1 >= dRegisteredAIs.Length())
			iCurrentAI = 0;
		else
			++iCurrentAI;

		if (iCurrentAI == iFirstAI)
			bLooped = true;



		if (!pAI->IsSensing())
			continue;

		if (pAI->GetSensorMgr()->UpdateSensors(bUpdateDistributedSensors))
		{
			s_iNextAIToProcess = iCurrentAI;
			bUpdateDistributedSensors = false;
		}
	}



}









void TAIMgr::CollectGarbage() // FUNCTION: SHH 0x10606320
{
	TAI* pAI = 0;

	ASSERT(s_pWorkingMemoryCentral);
	ASSERT(s_pdRegisteredAIs);



	s_pWorkingMemoryCentral->CollectGarbage();



	for (int i = 0; i < s_pdRegisteredAIs->Length(); ++i)
	{
		pAI = (*s_pdRegisteredAIs)[i];
		if (pAI)
		{
			pAI->GetWorkingMemory()->CollectGarbage();
		}
	}
}








bool TAIMgr::RegisterAI(TAI* pAI) // FUNCTION: SHH 0x10606400
{


	if (!pAI || !pAI->m_pCharacter)
		return false;



	if (!s_pdRegisteredAIs->Contains(pAI))
	{
		s_pdRegisteredAIs->Add(pAI);



		if (s_pStimulusMgr)

			s_pStimulusMgr->AddSensingObject(pAI);


		return true;
	}

	return false;
}


bool TAIMgr::UnregisterAI(TAI* pAI) // FUNCTION: SHH 0x10606460
{
	if (s_pdRegisteredAIs->Contains(pAI))
	{
		s_pdRegisteredAIs->RemoveItem(pAI);



		if (s_pStimulusMgr)

			s_pStimulusMgr->RemoveSensingObject(pAI);


		return true;
	}

	return false;
}




// FUNCTION: SHH 0x106068b0 ?GetInstance@TAIDebugCommandMgr@@SAPAU1@XZ
