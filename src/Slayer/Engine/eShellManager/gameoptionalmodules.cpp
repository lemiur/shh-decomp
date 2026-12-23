#include "RenderAPI.h"
#include "gamemodules.h"
#include "../../Engine/eGraphics/Components/rndWeatherMgr.h"
#include "../../Standard/StdMem_Track.h"
#include "../../Standard/StdSimple.h"
#include "../../StdGlobal/EGInterface.h"
#include "../../StdGlobal/StdGlobalParams.h"
#include "../../StdGlobal/StdGlobalIDStringTable.h"
#include "StdGlobalResource.h"
#include "../../StdGlobal/StdMapSequencer.h"
#include "../../Standard/StdTextReader.h"
#include "StdDynArray.hpp"
#include "console/console.h"

// GLOBAL: SHH 0x11df4fcc
int g_SelectedLanguage;



static TRndWeatherManager* s_pWeatherManager = 0;
// Reads the mission list and applies the settings of the starting map, or of the menu if none is given.
void GAMEMODULES::GameInitMapSequence(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f6af70
{
	TTextReaderParams textParams("", "'\"", " \t", "#");
	textParams.bReturnSeparators = textParams.bReturnDelimiters = false;

	TString strFile;
	strFile.Set("%s\\MissionList", "GameInfo");

	TResource<TTextReader> pTextReader;
	IStandard->base.pIF->pRes->GetResource(pTextReader, *strFile, RESOURCETYPE_STANDARDTEXT);
	IStandard->base.pIF->Res()->Lock(pTextReader.m_pResBase, &textParams);

	TMapSequencer* pSeq = 0;
	if (pTextReader.IsPtrValid())
	{
		pSeq = new TMapSequencer(&(*pTextReader));
		IStandard->base.pIF->pMapSequencer = pSeq;
		IStandard->base.pIF->Res()->Unlock(pTextReader.m_pResBase, false, false);
	}

	if (pSeq && IStandard->base.pIF->pStaticParams->strLevelName.Length())
	{
		TString mapName = IStandard->base.pIF->pStaticParams->strLevelName;
		mapName.Path_GetName();
		if (pSeq->SetCurrentMap(mapName, IStandard->base.pIF->pStaticParams->spawnIndex))
		{
			TArray<TString> dList;
			pSeq->dEntry[pSeq->GetIndexOfCurrentMap()].mapParams.GetDelimited(dList, ' ', false);
			if (dList.Length())
			{
				IStandard->base.pIF->Console()->ParseCommandLine(dList);
			}
		}
	}
	else if (pSeq)
	{
		for (int i = 0; i < pSeq->dEntry.Length(); i++)
		{
			if (pSeq->dEntry[i].shell)
			{
				TArray<TString> dList;
				pSeq->dEntry[i].mapParams.GetDelimited(dList, ' ', false);
				if (dList.Length())
				{
					IStandard->base.pIF->Console()->ParseCommandLine(dList);
				}
				break;
			}
		}
	}
}
// Applies the selected language and loads the string table. Any language but English turns subtitles on.
void GAMEMODULES::GameInitString(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f6b390
{
	switch (g_SelectedLanguage)
	{
	case 0:
		IStandard->base.pIF->pStaticParams->strLanguage.Set("english");
		IStandard->base.pIF->pLanguageString = "";
		break;
	case 1: IStandard->base.pIF->pStaticParams->strLanguage.Set("french"); IStandard->base.pIF->pLanguageString = "_FRA"; IStandard->base.pIF->pDynamicParams->subTitles = true; break;
	case 2: IStandard->base.pIF->pStaticParams->strLanguage.Set("italian"); IStandard->base.pIF->pLanguageString = "_ITA"; IStandard->base.pIF->pDynamicParams->subTitles = true; break;
	case 3: IStandard->base.pIF->pStaticParams->strLanguage.Set("german"); IStandard->base.pIF->pLanguageString = "_GER"; IStandard->base.pIF->pDynamicParams->subTitles = true; break;
	case 4: IStandard->base.pIF->pStaticParams->strLanguage.Set("spanish"); IStandard->base.pIF->pLanguageString = "_SPA"; IStandard->base.pIF->pDynamicParams->subTitles = true; break;
	// statement
	// statement
	}
	TStringTable::Init();
}
// Does nothing; the string table is not released here.
void GAMEMODULES::GameUnInitString(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f6b530
{
}
// Creates the weather manager if it does not exist yet.
void GAMEMODULES::GameInitWeatherSystem(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f6b540
{
	if (!s_pWeatherManager)
		s_pWeatherManager = new TRndWeatherManager;
	// statement


}
// Deletes the weather manager.
void GAMEMODULES::GameUnInitWeatherSystem(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f6b5d0
{
	delete s_pWeatherManager;
	s_pWeatherManager = 0;
}

















