#include "gamemodules.h"
#include "../../Engine/eGraphics/Components/rndWeatherMgr.h"
#include "../../Standard/StdMem_Track.h"
#include "../../Standard/StdSimple.h"
#include "../../StdGlobal/EGInterface.h"
#include "../../StdGlobal/StdGlobalParams.h"
#include "../../StdGlobal/StdGlobalIDStringTable.h"







// GLOBAL: SHH 0x11df4fcc
int g_SelectedLanguage;



static TRndWeatherManager* s_pWeatherManager;












// STUB: SHH 0x10f6af70 // The map sequencer and shell interface call chain remain open. (void GAMEMODULES::GameInitMapSequence(float& elapse, unsigned int& flags))
























































void GAMEMODULES::GameInitString(float& elapse, unsigned int& flags) // STUB: SHH 0x10f6b390 // The PC strLanguage member is four bytes beyond the offset in the shared TStaticParams declaration.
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


void GAMEMODULES::GameInitWeatherSystem(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f6b540
{
	if (!s_pWeatherManager)
		s_pWeatherManager = new TRndWeatherManager;
	// statement


}


void GAMEMODULES::GameUnInitWeatherSystem(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f6b5d0
{
	delete s_pWeatherManager;
	s_pWeatherManager = 0;
}

void GAMEMODULES::GameUnInitString(float& elapse, unsigned int& flags) // FUNCTION: SHH 0x10f6b530
{
}
