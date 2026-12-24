#include "RenderAPI.h"
#include "IMapTrigger.h"
#include "InstanceManager.h"
#include "GO.h"
#include "TInstRenderData.h"
#include "../../../Slayer/Standard/StdSimple.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd2DPrim.h"
#include "Scene/RndScene.h"
#include "../../../Slayer/StdAudio/Compat/TSoundAPI.h"
#include "XMLHeader.h"
#include "VariableOperationNames.h"














bool IMapTrigger::s_saveInventory;
bool IMapTrigger::s_mapWasCompleted;
bool IMapTrigger::s_mapWasFailed;



INSTANCE_IMPLEMENT(IMapTrigger, IEntity) // FUNCTION: SHH 0x104d9820 // FUNCTION: SHH 0x104d9830 // FUNCTION: SHH 0x104d9840 // FUNCTION: SHH 0x104d9850 // FUNCTION: SHH 0x104d9860
// Starts with a one second fade, no target spawn point and the unused inventory option off.
IMapTrigger::IMapTrigger() // FUNCTION: SHH 0x104d98a0
{
	m_fFadeTime = 1.0f;
	m_fFadeTimeLeft = -1.0f;
	m_targetSpawn = -1;
	m_bSaveInventory = false;
	m_readyToTransition = false;
	m_bObjectivesMustBeDone = false;


	Sleep_Allow(false);


}
// Starts with the given fade time, target map and spawn index. With mustComplete set, Trigger() does nothing.
IMapTrigger::IMapTrigger(float fadeTime, bool mustComplete, int spawnIndex, TString mapName) // FUNCTION: SHH 0x104d9960
{
	m_fFadeTime = fadeTime;
	m_bObjectivesMustBeDone = mustComplete;
	m_targetSpawn = spawnIndex;
	m_targetMap = mapName;
	m_bSaveInventory = false;
	m_fFadeTimeLeft = -1.0f;
	m_readyToTransition = false;

	Sleep_Allow(false);
}
// Nothing to release beyond the members.
IMapTrigger::~IMapTrigger() // FUNCTION: SHH 0x104d9a40
{
}
// Returns true once a map trigger or console command has ended the map, until the next map trigger is set up.
bool IMapTrigger::MapWasCompleted() // FUNCTION: SHH 0x104d9aa0
{
	return s_mapWasCompleted;
}
bool IMapTrigger::MapWasFailed() // FUNCTION: SHH 0x104d9ab0
{
	return s_mapWasFailed;
}
bool IMapTrigger::SaveInventory() // FUNCTION: SHH 0x104d9ac0
{
	return s_saveInventory;
}
// Clears the shared "map completed" flag when the level starts.
bool IMapTrigger::Init() // FUNCTION: SHH 0x104d9ad0
{
	if (!Parent::Init())
		return false;


	s_mapWasCompleted = false;

	return true;
}
// Exposes the fade time, target map, spawn index, objectives requirement and an unused inventory option.
void IMapTrigger::Prop_Serialize() // FUNCTION: SHH 0x104d9b00
{
	Parent::Prop_Serialize();

	GetScriptDef()->Prop_AddFlt("Fade Time", m_fFadeTime, 0, 0.0f, 100.0f)->SetHelpText("Seconds to fade out after being triggered.");

	GetScriptDef()->Prop_AddStr("Target map", m_targetMap, 0)->SetHelpText("If a game wants non-linear level traversal, this must name the map that is to be transitioned to");
	GetScriptDef()->Prop_AddInt("Target map spawn index", m_targetSpawn, 0, -1, 100)->SetHelpText("This must be set to allow for the target map field to be used");

	GetClassScriptDef()->Prop_AddBool("Require Objectives To Be Completed?", m_bObjectivesMustBeDone, 0)->SetHelpText("If this is set to TRUE, then this indexer will not trigger when all objectives are not complete.");
	GetScriptDef()->Prop_AddBool("Save Inventory", m_bSaveInventory, 0)->SetHelpText("If this is set to TRUE, the player's inventory will be saved to the start of the next map");
}
// Draws the map trigger icon in the level editor.
void IMapTrigger::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x104d9c50
{
	dList.Add(new TInstRenderDataSprite("MapTrigger", 32.0f));

	Parent::SlayEd_QueryDrawInfo(dList);
}



// Starts the change to the target map and turns on god mode. The screen, HUD and sound fade out first, unless
// the fade time is 0. Does nothing when the player is dead. A trigger that requires finished objectives never
// works, because it always returns here.
void IMapTrigger::Trigger() // FUNCTION: SHH 0x104d9d70
{


	if (TGO::GetPlayer() && TGO::GetPlayer()->m_health.current <= 0.0)
		return;


	if (m_bObjectivesMustBeDone)
	{





		return;
	}




	IStandard->base.pIF->pDynamicParams->godMode = true;

	SetManagerFlags(managerFlags | MANAGERFLAG_UNK8);

	if (IStandard->base.pIF->pStaticParams->screenFadeTime != 0.0)
	{
		m_fFadeTime = IStandard->base.pIF->pStaticParams->screenFadeTime;
	}
	m_fHudAlphaSaved = IStandard->base.pIF->pDynamicParams->fHUDAlpha;



	if (m_fFadeTime > 0.0)
	{
		m_fFadeTimeLeft = m_fFadeTime;
		TGO::EnableHUD(false);
	}
	else
		DoMapChange();
}
inline int L_HexCharToNumber(char ch) // FUNCTION: SHH 0x104da780
{
	if (ch >= '0' && ch <= '9')
		return ch - '0';
	if (ch >= 'a' && ch <= 'f')
		return ch - 'a' + 10;
	if (ch >= 'A' && ch <= 'F')
		return ch - 'A' + 10;
	return 0;
}
void IMapTrigger::TickFade(float fPercent) // FUNCTION: SHH 0x104d9e80
{

	TRGBA color(fPercent, 0.0f, 0.0f, 0.0f);

	if (IStandard->base.pIF->pStaticParams->screenFadeColor.Length() == 6)
	{
		const char* hex = IStandard->base.pIF->pStaticParams->screenFadeColor.GetBufPtr();
		int r = (L_HexCharToNumber(hex[0]) << 4) + L_HexCharToNumber(hex[1]);
		int g = (L_HexCharToNumber(hex[2]) << 4) + L_HexCharToNumber(hex[3]);
		int b = (L_HexCharToNumber(hex[4]) << 4) + L_HexCharToNumber(hex[5]);
		color.r = (float)r / 255.0;
		color.g = (float)g / 255.0;
		color.b = (float)b / 255.0;
	}

	TRnd2DPrim::FullScreenRectangle(color, true, 0.0f, false, TRndScene::GetDefaultUI2DListID());
	IStandard->base.pIF->pDynamicParams->fHUDAlpha = (1.0f - fPercent) * m_fHudAlphaSaved;

	TSoundAPI::GetSingleton()->SetMasterVolume(1.0 - fPercent);
}
void IMapTrigger::Tick(const TGTickParams& params) // FUNCTION: SHH 0x104da050
{
	Parent::Tick(params);

	if (m_fFadeTimeLeft > 0.0 || m_readyToTransition)
	{
		m_fFadeTimeLeft -= params.elapsed;

		if (m_fFadeTimeLeft < 0.0)
		{
			m_readyToTransition = true;
			m_fFadeTimeLeft = 0.0f;
		}

		TickFade(m_readyToTransition ? 1.0 : (m_fFadeTime - m_fFadeTimeLeft) / m_fFadeTime);
	}

	if (m_readyToTransition)
	{

		IStandard->base.pIF->pDynamicParams->fHUDAlpha = m_fHudAlphaSaved;

		DoMapChange();
	}

}
void IMapTrigger::DoMapChange() // FUNCTION: SHH 0x104da190
{
	TString NextMapName;

	if (m_targetMap.IsEmpty())
		TGO::Map_QueryName(NextMapName);
	else
		NextMapName = m_targetMap;

	s_mapWasCompleted = true;
	s_saveInventory = m_bSaveInventory;
	TickFade(1.0f);

	IStandard->base.pIF->pStaticParams->spawnIndex = m_targetSpawn;

	if (!TGO::Map_Set(TParamsMapSet(*NextMapName, m_targetSpawn)))

		TGO::UIMessage(*TString("IMapIndexer triggered, but current map %s does not have a load target", *NextMapName), true, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);

}

// Compiler-generated in this object:
// FUNCTION: SHH 0x104da740 ??_EIMapTrigger@@UAEPAXI@Z
// FUNCTION: SHH 0x104dab40 ??_E?$TScriptDefTemplate@UIMapTrigger@@@@UAEPAXI@Z
