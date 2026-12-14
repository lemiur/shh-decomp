#include "gameexec.h"
#include "StdFileName.h"
#include "StdDynArray.hpp"
#include "GObjects/ICameraControl.h"
TManager_Base* TManager_Base::s_pManager; // GLOBAL: SHH 0x11a91698
#include "../../Slayer/StdGlobal/EGInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalParams.h"
TStandardPersistent* TManager_Base::s_pPersistent; // GLOBAL: SHH 0x11a9169c
#include "GObjects/ICharacter.h"
#include "../GScriptCore/ScriptCharacter.h"
#include "Manager_Object.h"
#include "StdAssert.h"
#include "TGCoreInterface.h"
#include "../../Slayer/StdGlobal/StdGlobalResource.h"
#include "StdSimple.h"
#include "StdMemory.h"
#include "../GHavokPhysics/HavokCollisionSystem.h"
#include "../GHavokPhysics/HavokCharacterPhysics.h"
#include "GObjects/GO.h"
static inline TEInterface* IEngine() { return IStandard->base.pIF; }

















TStandardPersistent* TStandardPersistent::Get(bool required) // FUNCTION: SHH 0x1023c980
{
	if (required)
		ASSERTMSG(TManager_Base::s_pPersistent, "Required data pointer not valid!");
	return TManager_Base::s_pPersistent;
}


void TStandardPersistent::Create() // FUNCTION: SHH 0x1023ca20
{
	static TIDString idCameraManager(TIDStringLiteral("camera manager"));
	m_pCameraManager = ICameraControlManager::GetCameraControlManager();
	m_pCameraManager->id = gGame->m_pManagerObject->AllocSingularId();
	m_pCameraManager->m_instanceName = idCameraManager;

	IInstance::SetCameraTransform(&m_pCameraManager->Mtx_GetWorld());
}



void TStandardPersistent::Create(const TString& playerClass, int playerMesh) // FUNCTION: SHH 0x1023cb10
{
	Create();

	if (!TGO::DisableDefaultPlayerSpawn())
	{
		pCharacter = TGCoreInterface::GetGCoreInterface()->CreateCharacter(*playerClass);
		if (pCharacter)
		{
			static TIDString idPlayer1(TIDStringLiteral("Player1"));
			pCharacter->id = gGame->m_pManagerObject->AllocSingularId();
			pCharacter->m_instanceName = idPlayer1;
			pCharacter->Set_Mesh(playerMesh);
			pCharacter->UnGhost();
			pCharacter->inputId = 0;
			IInstance::SetPlayerTransform(&pCharacter->Mtx_GetWorld());
		}
		else
			gGame->m_bNoPlayer = true;
	}
	else
		gGame->m_bNoPlayer = true;
}

void TStandardPersistent::AddAndInit() // FUNCTION: SHH 0x1023cc90
{
	gGame->m_pManagerObject->Add_Persistent(m_pCameraManager, false, true);

	if (pCharacter)
	{
		Mem_PushCategory("Game Objects: Initialized", MEMORYGROUP_PROGRAMMING);
		if (!gGame->m_pManagerObject->Add_Persistent(pCharacter, false, true))
			Abort("Failed to initialize the primary character!");
		Mem_PopCategory("Game Objects: Initialized");

		pCharacter->m_bIsPlayer = true;
	}
}

void TStandardPersistent::PreCacheLevelSpecific() // FUNCTION: SHH 0x1023cd90
{
	if (m_pCameraManager)
		m_pCameraManager->PreCacheForLevelSpecificSingleton();

	if (pCharacter && pCharacter->m_script)
		pCharacter->m_script->PreCacheLevelSpecific();
}


void TStandardPersistent::InitLevelSpecific() // FUNCTION: SHH 0x1023cdf0
{
	if (pCharacter)
	{
		pCharacter->InitCharacterAndCombatBounds();

		if (pCharacter->m_script)
			pCharacter->m_script->InitLevelSpecific();

		TString mapName;
		TGO::Map_QueryName(mapName);
		if (StrICmp(*mapName, "shell") == 0)
		{
			if (pCharacter->GetPhysics() && pCharacter->GetPhysics()->GetCharacterProxy())
				pCharacter->GetPhysics()->GetCharacterProxy()->Disable();
		}
	}
}




TArray<IObject*> s_dTempObjects;

void TStandardPersistent::ReAddToLevel(TArray<IObject*>& dEntities) // FUNCTION: SHH 0x1023cf10
{
	for (unsigned int i = 0; i < dEntities.Length(); ++i)
	{
		if (!gGame->m_pManagerObject->QueryObjects().Contains(dEntities[i]))
		{
			gGame->m_pManagerObject->ReAdd_Persistent(dEntities[i]);
		}
	}
}

void TStandardPersistent::FinishLoad() // FUNCTION: SHH 0x1023cfa0
{
	gGame->BindPlayerToInputStream(static_cast<unsigned char>(IStandard->base.pIF->pDynamicParams->inputstream));
}

void TStandardPersistent::Singleton_OnMapEvent(const char* szMapName, unsigned int eEvent, unsigned int flags) // FUNCTION: SHH 0x1023cfd0 // Both virtual calls need byte and vtable verification.
{
	if (pCharacter)
	{
		pCharacter->Singleton_OnMapEvent(szMapName, static_cast<IObject::EMapEvent>(eEvent), flags);
	}

	if (m_pCameraManager)
	{
		m_pCameraManager->Singleton_OnMapEvent(szMapName, static_cast<IObject::EMapEvent>(eEvent), flags);
	}
}


void TStandardPersistent::GetPersistedEntities(TArray<IObject*>& dPersistentEntities) // FUNCTION: SHH 0x1023d040
{
	enum { SPAWNCATEGORY_PERSISTENT = 1 };
	TArray<IObject*>& dObjects = gGame->m_pManagerObject->QueryObjects();
	for (unsigned int i = 0; i < dObjects.Length(); ++i)
	{
		IObject* pObj = dObjects.At(i);
		if (pObj->managerFlags & MANAGERFLAG_SINGLETON)
			continue;
		if (pObj && pObj->spawnCategory == SPAWNCATEGORY_PERSISTENT)
			dPersistentEntities.Add(pObj);
	}
}



























TManager_Base::TManager_Base(TGameStatus* pStatus) // FUNCTION: SHH 0x1023d0d0
{
	m_pGameStatus = pStatus;

	if (gGame)
		gGame->m_dManager.Add(this);


}
TManager_Base::~TManager_Base() // FUNCTION: SHH 0x1023d120
{
}

void TManager_Base::CreatePersistent(const TString& playerName, int playerMesh) // FUNCTION: SHH 0x1023d140
{
	ASSERT(!s_pPersistent);

	s_pPersistent = new TStandardPersistent;
	s_pPersistent->Create(playerName, playerMesh == -1 ? gGame->m_initMesh : playerMesh);
}
void TManager_Base::CreatePersistent_CameraOnly() // FUNCTION: SHH 0x1023d240
{
	ASSERT(!s_pPersistent);
	s_pPersistent = new TStandardPersistent;
	s_pPersistent->Create();
}
void TManager_Base::RemovePersistent() // FUNCTION: SHH 0x1023d320
{
	delete s_pPersistent;
	s_pPersistent = 0;
}







bool TManager_Base::ConvertMapName(const TString& inputName, TFileName& outputName) // FUNCTION: SHH 0x1023d380
{
	TArray<TFileName> foundMatches;
	TFileName fileName(inputName);

	if (IEngine()->pRes->_Legacy_QueryResourceLocations(fileName, RESOURCETYPE_SLAYEDSCENE, foundMatches))
	{
		if (foundMatches.Length() >= 2)
		{
			TFileName search(TString("levels\\%s", *inputName));
			if (IStandard->base.pIF->pRes->QueryResourceExists(search, RESOURCETYPE_SLAYEDSCENE))
			{
				Warning(WARNING_LevelDesign, TString("A total of '%d' versions of this map exist in your \\levels directory.  Using the one located at '%s'", foundMatches.Length(), search.GetFullFilePath()));
				outputName = search;
			}
			else
			{
				Abort(TErrorString("You have more than one match for mission name '%s' in your \\levels folder - please delete all but one or else be specific as to the location of the one you want", *inputName));
				outputName = foundMatches[0];
			}
		}
		else
			outputName = foundMatches[0];

		return true;
	}

	return false;
}















void TManager_Base::Game_SetManager(TManager_Base* pValue) // FUNCTION: SHH 0x1023d6a0
{
	s_pManager = pValue;
}
TManager_Base* TManager_Base::Game_GetManager() // FUNCTION: SHH 0x1023d6b0
{
	return s_pManager;
}

// FUNCTION: SHH 0x1023db60 ??_ETManager_Base@@UAEPAXI@Z

// FUNCTION: SHH 0x1023de50 ??1?$TArray@UTFileName@@@@UAE@XZ
// FUNCTION: SHH 0x1023df80 ?OnHeapSwitch@?$TArray@UTFileName@@@@UAEXXZ
// FUNCTION: SHH 0x1023dfc0 ?OnHeapReset@?$TArray@UTFileName@@@@UAEXXZ
// FUNCTION: SHH 0x1023e100 ??_G?$TArray@UTFileName@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1023e140 ?At@?$TArray@UTFileName@@@@QAEAAUTFileName@@H@Z

template TArray<TFileName>::~TArray();
template void TArray<TFileName>::OnHeapSwitch();
template void TArray<TFileName>::OnHeapReset();
template TFileName& TArray<TFileName>::At(int);

// FUNCTION: SHH 0x1023dba0 ??0?$TArray@UTPair@TStandardPersistent@@@@QAE@XZ
template TArray<TStandardPersistent::TPair>::TArray();
// FUNCTION: SHH 0x1023dc20 ??1?$TArray@UTPair@TStandardPersistent@@@@UAE@XZ
template TArray<TStandardPersistent::TPair>::~TArray();
// FUNCTION: SHH 0x1023dd30 ?OnHeapSwitch@?$TArray@UTPair@TStandardPersistent@@@@UAEXXZ
template void TArray<TStandardPersistent::TPair>::OnHeapSwitch();
// FUNCTION: SHH 0x1023dd70 ?OnHeapReset@?$TArray@UTPair@TStandardPersistent@@@@UAEXXZ
template void TArray<TStandardPersistent::TPair>::OnHeapReset();
// FUNCTION: SHH 0x1023e0c0 ??_E?$TArray@UTPair@TStandardPersistent@@@@UAEPAXI@Z
