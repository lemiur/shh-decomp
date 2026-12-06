// include: c:\slayer\PC
#include "Slayer/standard/TPropertySystem.h"
#include "StdDynArray.hpp"
#include "../IInstancePtr.hpp"
#include "ICharacter.h"
#include "ITriggerForceTarget.h"
#include "ICharacterManager.h"
#include "IObject.h"
#include "GOTypes.h"
#include "StdSequenceOptimizers.hpp"
#include "TProperty.h"
#include "StdRTTI.h"
#include "GO.h"
#include "InstanceManager.h"
#include "StdMem_Track.h"
#include "StdMathTrig.h"
#include "StdSimple.h"
#include <limits.h>
#include "../SequenceUsageTracker.h"
#include "TInstRenderData.h"
#include "ICharacterGoto.h"
#include "../IContainmentRegion.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"
#include "GameCharState.h"
#include "../../GScriptCore/ScriptCharacter.h"
#include "IMessenger.h"
// GLOBAL: SHH 0x11a91a88
TLogEngine* g_logEventEngine;
// GLOBAL: SHH 0x11a91a8c
TLogEngine* g_logErrorEngine;
// GLOBAL: SHH 0x118e3d24
const char* g_strTriggerType[] = { "Trigger", "UnTrigger" };

// GLOBAL: SHH 0x118e3d40
const char* g_strEventType[] =
{
	"On Each Spawn",
	"On # Spawned",
	"On Exhausted",
	"On # Killed",
	"On All Killed",
	"On Each Killed",
};

// GLOBAL: SHH 0x118e3d30
const char* g_strTriggerCommand[] = { "Pause Spawn Engines", "Resume Spawn Engines", "Adjust 'Shutdown' Counts" };

// GLOBAL: SHH 0x118e3d5c
const char* g_strUnTriggerType[] = { "Destroy All and Reset \\ Restart", "Release All and Reset \\ Restart" };

// GLOBAL: SHH 0x118e3d08
const char* g_strStateType[] = { "Disabled", "Sleeping", "Ticking", "Trying", "Trying", "Spawning", NULL };





































TManagedCharacter::TManagedCharacter() // FUNCTION: SHH 0x102617a0
{
	m_pCharacter = static_cast<ICharacter*>(0);
	m_id = -1;
	m_score = 0.0f;
	m_engine = 0;
	m_template = 0;
	m_location = 0;
}






void TColorFlash::Set(TRGBA& color) // FUNCTION: SHH 0x10261850
{
	float n = color.r + color.g + color.b;
	float o = m_lastColor.r + m_lastColor.g + m_lastColor.b;
	if (n > o)
		m_lastColor = color;
	else
		m_lastColor += (color - m_lastColor) * 0.01f;
}






void TLogEngine::Add(TString string, bool bDumpToLogFile, IObject* pObject) // FUNCTION: SHH 0x10261910
{
	TLogEntry newEntry(string, TGO::GetTotalElapsedGameTime());
	m_dEntries.Add(newEntry);
	if (bDumpToLogFile)
		Warning(WARNING_LevelDesign, TString("[%s] [%s] %s", pObject ? pObject->m_instanceName.ToCharPtr() : "NULL", m_name.GetBufPtr(), string.GetBufPtr()));
}



void TLogEngine::GetColorStrings(TArray<TColorString>& dStrings, const TRGBA color, const int max, const float maxElapsed) // STUB: SHH 0x10261a70 // The color-string loop differs in the branch order of the starting-index clamp.
{
	float time = TGO::GetTotalElapsedGameTime();
	int nEntries = m_dEntries.Length();
	for (unsigned int i = max == 0 ? 0 : MMax(nEntries - max, 0); i < nEntries; ++i)
	{
		TLogEntry& entry = m_dEntries[i];
		if (maxElapsed == 0.0f || entry.m_timeAdded > time - maxElapsed)
			dStrings.Add(TColorString(color, entry.m_string));
	}
}






void TOddsEngine::RegisterOdds(float weight, int id) // FUNCTION: SHH 0x10261bc0
{
	TOddsEntry entry(weight, id);
	m_dOdds.Add(entry);
}



int TOddsEngine::GetRandomOddsId() // FUNCTION: SHH 0x10261bf0
{
	float rand = TGO::Rand(0.999f);
	for (unsigned int i = 0, max = m_dOdds.Length(); i < max; ++i)
	{
		if (rand < m_dOdds[i].m_weight)
			return m_dOdds[i].m_id;
	}
	return -1;
}

bool TOddsEngine::Init() // FUNCTION: SHH 0x10261c80
{
	float totalWeight = 0.0f;
	for (unsigned int i = 0, max = m_dOdds.Length(); i < max; ++i)
		totalWeight += m_dOdds[i].m_weight;

	// The original also normalizes a zero total.
	if (totalWeight >= 0.0f)
	{
		totalWeight = 1.0f / totalWeight;
		float addWeight = 0.0f;
		for (unsigned int i = 0, max = m_dOdds.Length(); i < max; ++i)
		{
			m_dOdds[i].m_weight = addWeight + m_dOdds[i].m_weight * totalWeight;
			addWeight += m_dOdds[i].m_weight;
		}
		return true;
	}
	return false;
}













TReceiveTriggerEvent::TReceiveTriggerEvent() // FUNCTION: SHH 0x10261dd0
{
	m_triggerType = TT_TRIGGER;
	m_pEventSender = static_cast<IObject*>(0);
	m_command = CMC_PAUSE_ENGINES;
	m_minActiveCount = 6;
	m_maxActiveCount = 10;
}



void TReceiveTriggerEvent::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10261e80
{
	pScriptDef->Prop_AddDrp("When Receiving....", reinterpret_cast<unsigned int&>(m_triggerType), 0, g_strTriggerType, sizeof(g_strTriggerType) / sizeof(g_strTriggerType[0]))->SetHelpText("Trigger type");
	pScriptDef->Prop_AddInstPtr("From this object....", m_pEventSender, 0)->SetHelpText("The object to listen for events from");
	pScriptDef->Prop_AddDrp("Perform this command....", reinterpret_cast<unsigned int&>(m_command), 0, g_strTriggerCommand, sizeof(g_strTriggerCommand) / sizeof(g_strTriggerCommand[0]))->SetHelpText("Trigger Command");

	if (pScriptDef->Prop_AddGrpBegin_(this, "Shutdown Command Settings", 0, __FILE__, __LINE__))
	{
		pScriptDef->Prop_AddInt("Minimum Active", m_minActiveCount, 0, 0, INT_MAX)->SetHelpText("[Only valid with 'Adjust shutdown' command] The minimum number of characters (including player) that must remain active (not shut down)");
		pScriptDef->Prop_AddInt("Maximum Active", m_maxActiveCount, 0, 0, INT_MAX)->SetHelpText("[Only valid with 'Adjust shutdown' command] The maximum number of characters (including player) allowed to remain active (not shut down).");
		pScriptDef->Prop_AddGrpEnd();
	}
}



bool TReceiveTriggerEvent::TestEvent(ICharacterManager* pManager, IObject* pEventSender, bool bTrigger) // FUNCTION: SHH 0x10261fb0
{
	if (pEventSender == m_pEventSender)
	{
		if ((bTrigger && m_triggerType == TT_TRIGGER) || (!bTrigger && m_triggerType == TT_UNTRIGGER))
		{
			pManager->ReceiveCommand(m_command, static_cast<float>(m_minActiveCount), static_cast<float>(m_maxActiveCount));
			return true;
		}
	}
	return false;
}

















TTriggerEvent::TTriggerEvent() // FUNCTION: SHH 0x10262030
{
	m_eventType = ET_SPAWN;
	m_triggerType = TT_TRIGGER;
	m_number = 0;
	m_pTriggerTarget = static_cast<IObject*>(0);
	m_bTriggered = false;
}



void TTriggerEvent::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x102620d0
{
	pScriptDef->Prop_AddInstPtr("Trigger Object", m_pTriggerTarget, 0)->SetHelpText("The object to trigger on this event")->nSlayEdPropType = 2;
	pScriptDef->Prop_AddDrp("Type", reinterpret_cast<unsigned int&>(m_triggerType), 0, g_strTriggerType, sizeof(g_strTriggerType) / sizeof(g_strTriggerType[0]))->SetHelpText("Trigger type");
	pScriptDef->Prop_AddDrp("Event", reinterpret_cast<unsigned int&>(m_eventType), 0, g_strEventType, sizeof(g_strEventType) / sizeof(g_strEventType[0]))->SetHelpText("Event type");
	pScriptDef->Prop_AddInt("Number", m_number, 0, 0, INT_MAX)->SetHelpText("Number for trigger types that require it.");
}



void TTriggerEvent::Validate(IObject* pObject) // FUNCTION: SHH 0x102621a0
{
	if (!m_pTriggerTarget)
		g_logErrorEngine->Add("    ERROR: Trigger target pointer is not set!", true, pObject);
	if (m_number == 0 && (m_eventType == ET_NSPAWN || m_eventType == ET_NKILLED))
		g_logErrorEngine->Add("    ERROR: Trigger type requires a non-zero 'number' setting!", true, pObject);
}





bool TTriggerEvent::TestTrigger(TTriggerThrottle& tt, bool bSpawned) // FUNCTION: SHH 0x10262230
{
	bool bTriggered = false;
	if (!m_bTriggered)
	{
		switch (m_eventType)
		{
		case ET_SPAWN:
			if (bSpawned)
			{
				bTriggered = Trigger();
				m_bTriggered = false;
			}
			break;
		case ET_NSPAWN:
			if (tt.NumSpawned() == m_number)
				bTriggered = Trigger();
			break;
		case ET_EXHAUSTED:
			if (tt.Exhausted())
				bTriggered = Trigger();
			break;
		case ET_KILLED:
			if (!bSpawned)
			{
				bTriggered = Trigger();
				m_bTriggered = false;
			}
			break;
		case ET_NKILLED:
			if (tt.NumKilled() == m_number)
				bTriggered = Trigger();
			break;
		case ET_ALLKILLED:
			if (tt.AllKilled())
				bTriggered = Trigger();
			break;
		}
	}
	return bTriggered;
}



bool TTriggerEvent::Trigger() // FUNCTION: SHH 0x10262380
{
	m_bTriggered = true;
	if (m_pTriggerTarget)
	{
		m_pTriggerTarget->SendTrigger(m_pTriggerTarget, m_triggerType == TT_UNTRIGGER);
		if (g_logEventEngine)
		{
			TString string("    %s: [%s] %s", m_triggerType == TT_UNTRIGGER ? "UNTRIGGER" : "TRIGGER", g_strEventType[m_eventType], m_pTriggerTarget->m_instanceName.ToCharPtr());
			g_logEventEngine->Add(string, false, 0);
		}
		return true;
	}
	return false;
}

















TTriggerThrottle::TTriggerThrottle() // FUNCTION: SHH 0x10262600
{
	m_maxToSpawn = 0;
	m_maxAliveAtOnce = 0;
	m_minSpawnTime = 0.0f;
	Reset();
}



void TTriggerThrottle::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10262680
{
	if (pScriptDef->Prop_AddGrpBegin_(this, "Throttle", 0, __FILE__, __LINE__))
	{
		pScriptDef->Prop_AddInt("Max to spawn", m_maxToSpawn, 0, 0, INT_MAX)->SetHelpText("Maximum to be spawned over time. 0 indicates unlimited.");
		pScriptDef->Prop_AddInt("Max Alive at Once", m_maxAliveAtOnce, 0, 0, INT_MAX)->SetHelpText("Maximum allowed alive at once. 0 indicates unlimited.");
		pScriptDef->Prop_AddFlt("Min Spawn Time", m_minSpawnTime, 0, 0.0f, 1.0e38f)->SetHelpText("Minimum amount of time that must elapse before spawn can occur again at this location.");
		pScriptDef->Prop_AddGrpEnd();
	}
	pScriptDef->Prop_AddGrpList_("Send Triggers", m_dEvents, 16, 0, __FILE__, __LINE__)->SetHelpText("A list of send trigger events");
}



void TTriggerThrottle::Validate(IObject* pObject) // FUNCTION: SHH 0x102627a0
{
	if (g_logErrorEngine)
	{
		for (unsigned int i = 0, max = m_dEvents.Length(); i < max; ++i)
			m_dEvents[i].Validate(pObject);
	}
}





void TTriggerThrottle::TestTriggers(bool bSpawned) // FUNCTION: SHH 0x10262800
{
	for (unsigned int i = 0, max = m_dEvents.Length(); i < max; ++i)
	{
		if (m_dEvents[i].TestTrigger(*this, bSpawned))
			++m_triggersSent;
	}
}

void TTriggerThrottle::IncSpawned() // FUNCTION: SHH 0x10262880
{
	m_lastSpawnTime = TGO::GetTotalElapsedGameTime();
	++m_spawned;
	TestTriggers(true);
}



void TTriggerThrottle::IncKilled() // FUNCTION: SHH 0x102628b0
{
	++m_killed;
	TestTriggers(false);
}



void TTriggerThrottle::Reset() // FUNCTION: SHH 0x102628e0
{
	m_lastSpawnTime = -1.0e38f;
	m_spawned = 0;
	m_killed = 0;
	m_triggersSent = 0;
	for (unsigned int i = 0, max = m_dEvents.Length(); i < max; ++i)
		m_dEvents[i].Reset();
}



bool TTriggerThrottle::TimeLocked() // FUNCTION: SHH 0x10262960
{
	return m_lastSpawnTime + m_minSpawnTime > TGO::GetTotalElapsedGameTime();
}



TString TTriggerThrottle::GetDebugString() // FUNCTION: SHH 0x102629a0
{
	return TString("<SPWN:%d:%d ALVE:%d:%d KILL:%d> <TRIG:%d:%d>", m_spawned, m_maxToSpawn, NumAlive(),
		m_maxAliveAtOnce, m_killed, m_triggersSent, m_dEvents.Length());
}



















TPostSpawnSettings::TPostSpawnSettings() // FUNCTION: SHH 0x10262a80
{
	m_iPrevHint = -1;
	m_iPrevRegion = -1;
	m_iPrevTargetTrigger = -1;
	m_bDelayContainmentUntilTriggered = false;
	m_pGoto = 0;
	m_pContainToRegion = 0;
}
void TPostSpawnSettings::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10262bd0
{
	if (pScriptDef->Prop_AddGrpBegin_(this, "Post Spawn Settings", 0, __FILE__, __LINE__))
	{
		pScriptDef->Prop_AddStr("Initial anim sequence", m_initialSequenceName, 0)->SetHelpText("The sequence to play when character spawned");
		pScriptDef->Prop_AddInstPtrList("Hint List", m_dRandomHints, 256, 0)->SetHelpText("On Spawn, characters will randomly select a destination hint from this list.");
		pScriptDef->Prop_AddInstPtrList("Containment Region List", m_dRandomContainRegions, 256, 0)->SetHelpText("On Spawn, characters will randomly select a containment region from this list.");
		pScriptDef->Prop_AddInstPtrList("Force Target Triggers", m_dRandomForceTargetTriggers, 256, 0)->SetHelpText("On Spawn, characters will randomly select an ITriggerForceTarget to activate.");
		pScriptDef->Prop_AddStr("Initial cinematic", m_initialCinematic, 0)->SetHelpText("The name of a cinematic to play when character spawned");
		pScriptDef->Prop_AddBool("Containment Requires Trigger", m_bDelayContainmentUntilTriggered, 0)->SetHelpText("If TRUE, character won't be contained until the IContainmentRegion is triggered.");
		pScriptDef->Prop_AddGrpEnd();
	}
}






bool TPostSpawnSettings::ValidSettings() // FUNCTION: SHH 0x10262d30
{
	if (m_dRandomHints.Length() > 0 && m_dRandomContainRegions.Length() > 0)
	{
		Warning(WARNING_LevelDesign, "TPostSpawnSettings can have assigned hints or containment regions, but not both.  See BillM");
		return false;
	}
	return true;
}







void TPostSpawnSettings::GatherSequences(TSequenceUsageTracker* pSequences) // FUNCTION: SHH 0x10262de0
{
	if (m_initialSequenceName.Length())
		pSequences->Mesh_InsertSequence(*m_initialSequenceName);
}



bool TPostSpawnSettings::InitSequence(ICharacter* pCharacter) // FUNCTION: SHH 0x10262e10
{

	if (m_initialSequenceName.Length())
	{


		ASSERT(pCharacter->pState);
		bool bResult = pCharacter->TriggerToSequence(0, m_initialSequenceName.GetBufPtr(), 0.0f, 0, false, 1.0f, false);


		if (!bResult && g_logErrorEngine)
		{
			TString string("    ERROR: Character '%s' could not be set to anim sequence '%s'", pCharacter->m_instanceName.ToCharPtr(), m_initialSequenceName.GetBufPtr());
			g_logErrorEngine->Add(string, true, 0);
		}

		return bResult;
	}
	return false;
}

bool TPostSpawnSettings::InitTriggerForcedTarget(ICharacter* pCharacter) // FUNCTION: SHH 0x10262f30
{
	if (!m_dRandomForceTargetTriggers.Length())
		return false;

	++m_iPrevTargetTrigger;
	if (m_iPrevTargetTrigger >= m_dRandomForceTargetTriggers.Length())
		m_iPrevTargetTrigger = 0;

	ITriggerForceTarget* pTrigger = m_dRandomForceTargetTriggers[m_iPrevTargetTrigger];
	if (pTrigger)
	{
		pTrigger->TriggerCharacter(pCharacter);
		return true;
	}
	return false;
}








bool TPostSpawnSettings::InitGoto(ICharacter* pCharacter) // FUNCTION: SHH 0x10262fd0
{
	if (!m_dRandomHints.Length())
		return false;
	TArray<unsigned int> dTried;
	dTried.Reserve(m_dRandomHints.Length());
	while (true)
	{
		if (dTried.Length() == m_dRandomHints.Length())
			return false;
		unsigned int index = TGO::RandInt(m_dRandomHints.Length());
		if (!dTried.Contains(index))
		{
			IAIHint* pHint = m_dRandomHints[index];
			if (pHint->ValidForCharacter(pCharacter))
			{
				dTried.Reset();
				pHint->TriggerCharacter(pCharacter);
				return true;
			}
			dTried.Add(index);
		}
	}
	return false;
}
















bool TPostSpawnSettings::InitCinematic(ICharacter* pCharacter) // FUNCTION: SHH 0x10263170
{
	if (m_initialCinematic.Length())
	{

		pCharacter->CinematicsTrigger(*m_initialCinematic, true, CINESTATE_PLAY);

		return true;
	}
	return false;
}


bool TPostSpawnSettings::InitContainToRegion(ICharacter* pCharacter) // FUNCTION: SHH 0x10263200
{
	if (!m_dRandomContainRegions.Length())
		return false;
	++m_iPrevRegion;
	if (m_iPrevRegion >= m_dRandomContainRegions.Length())
		m_iPrevRegion = 0;
	IContainmentRegion* pRegion = m_dRandomContainRegions[m_iPrevRegion];
	if (pRegion)
	{
		pRegion->AssignCharacter(pCharacter);
		if (!m_bDelayContainmentUntilTriggered && pRegion->IsEnabled())
			pRegion->Trigger();
		return true;
	}
	return false;
}





































TSpawnLocation::TSpawnLocation() // FUNCTION: SHH 0x10263900
{
	m_canSpawnOnscreen = false;
	m_bOnlyUseIfSpecific = false;
	m_mat.Identity();
	m_exclusiveCharacter = static_cast<ICharacter*>(0);
	m_specificTemplate = 0;
	m_bDisabled = false;
	m_nextClosestIndex = -1;
	m_distanceToPoint = 0.0f;
	m_spawnDistance = 0.0f;
	m_lastState = STE_NORMAL;
	m_numId = 0;
}



TSpawnLocation::~TSpawnLocation() // FUNCTION: SHH 0x10263a90
{
}



void TSpawnLocation::Init(ICharacterManager* pManager, int index) // FUNCTION: SHH 0x10263b30
{
	m_manager = pManager;
	m_errors.SetName(TString("Location %d", index));
	m_triggerThrottle.Validate(m_manager);
	if (m_exclusiveCharacter != NULL)
	{
		int templateIndex = m_manager->FindTemplateIndexUsingCharacter(m_exclusiveCharacter);
		if (templateIndex >= 0)
			m_specificTemplate = m_manager->GetTemplateUsingIndex(templateIndex);
		else
		{
			if (g_logErrorEngine)
			{
				TString string("    ERROR: Location 'ICharacterSpawnLocation_%d' Disabled. Could not find 'exclusive character' '%s' in the managers template list", m_numId, m_exclusiveCharacter->m_instanceName.ToCharPtr());
				g_logErrorEngine->Add(string, true, m_manager);
			}
			m_bDisabled = true;
			m_lastState = STE_DISABLED;
		}
	}
}








void TSpawnLocation::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10263cd0
{
	pScriptDef->Prop_AddInstPtr("Exclusive character template", m_exclusiveCharacter, 0)->SetHelpText("The *only* character you want to spawn from this location. Link to a character that is linked to by one of the creature templates owend by the manager. None means any character will be used.");
	pScriptDef->Prop_AddBool("Can Spawn Onscreen", m_canSpawnOnscreen, 0)->SetHelpText("Whether characters can spawn from this location, even if it is within the view frustrum");
	pScriptDef->Prop_AddBool("Only use if 'Specific' Listed", m_bOnlyUseIfSpecific, 0)->SetHelpText("Only use this location if included in the 'Specific Locations' list in the Spawn Engine trying to use it. Engines without any entries in its 'Specific Locations' list ignore it.");
	pScriptDef->Prop_AddFlt("Min Spawn Distance", m_spawnDistance, 0, 0.0f, 100000.0f)->SetHelpText("Only allow this spawn location if the player is further away than this distnace.");
	m_triggerThrottle.Prop_Serialize(pScriptDef);
	m_postSpawnSettings.Prop_Serialize(pScriptDef);
	pScriptDef->Prop_AddTfm("World Matrix", m_mat, 2);
	pScriptDef->Prop_AddInt("Number ID", m_numId, 2, INT_MIN, INT_MAX);
	pScriptDef->Prop_AddInstPtr("Triggered when spawned", m_pTriggerWhenSpawned, 0);
}






bool TSpawnLocation::TestTemplate(TCharacterTemplate* pTemplate, bool bOnlyUseExclusiveCharacter, bool bSpawnOnscreenOK) // STUB: SHH 0x10263e30 // Code agrees except the radius MMax: retail has the if/else body (an extra jmp), StdMathTrig.h has a ternary; with MathMax (if/else) retail still copies the result into radius before the call and ours passes the return slot.
{
	if (m_bDisabled)
		return false;
	if ((m_exclusiveCharacter != NULL || bOnlyUseExclusiveCharacter) && m_specificTemplate != pTemplate)
		return false;
	if (m_spawnDistance > 0.0)
	{
		IObject* pPlayer = TGO::GetPlayer();
		float distanceSquared = (pPlayer->Mtx_GetPosition() - m_mat.rl).LengthSquared();
		if (m_spawnDistance * m_spawnDistance > distanceSquared)
			return false;
	}
	if (!bSpawnOnscreenOK && !m_canSpawnOnscreen)
	{
		ICharacter* pCharacter = pTemplate->m_pCharacter;
		TVector center(m_mat.rl);
		float halfHeight = pCharacter->GetDefaultHeight() * 0.5;
		center.y += halfHeight;
		float radius = MMax(halfHeight, pCharacter->GetDefaultRadius());
		return !TGO::InViewFrustum(center, radius);
	}
	return true;
}














float TSpawnLocation::CalcDistanceToPoint(TVector& pos) // FUNCTION: SHH 0x10264020
{
	m_distanceToPoint = (pos - m_mat.GetTranslation()).Length();
	m_distanceToPoint *= 1.0f + TGO::Rand(1.0f);
	return m_distanceToPoint;
}




void TSpawnLocation::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10264090
{
	m_colorFlash.Set(g_spawnDebugColors[m_lastState]);
	TString string("%s - <ERR:%d> %s [ICharacterSpawnLocation_%d]", m_errors.m_name.GetBufPtr(), m_errors.NumEntries(), *m_triggerThrottle.GetDebugString(), m_numId);
	dStrings.Add(TColorString(m_colorFlash.Get(), string));
	m_errors.GetColorStrings(dStrings, g_colorRed, 0, 0.0f);
	if (!m_bDisabled)
		m_lastState = STE_NORMAL;
}



















TCharacterTemplate::TCharacterTemplate() // FUNCTION: SHH 0x102643d0
{
	m_pCharacter = static_cast<ICharacter*>(0);
	m_pTemplateData = 0;
	m_nTemplateSize = 0;
	m_nRuntimeID = TTypeInfoPrim();
	m_bDisabled = false;
	m_lastState = STE_NORMAL;
	Reset();
}




TCharacterTemplate::~TCharacterTemplate() // FUNCTION: SHH 0x10264530
{
	if (m_pTemplateData)
	{
		delete[] m_pTemplateData;
		m_pTemplateData = 0;
	}
}



void TCharacterTemplate::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10264610
{
	pScriptDef->Prop_AddInstPtr("Character", m_pCharacter, 0)->SetHelpText("Link with the character you want to use as a template")->nSlayEdPropType = 2;
	m_triggerThrottle.Prop_Serialize(pScriptDef);
	m_postSpawnSettings.Prop_Serialize(pScriptDef);
}



void TCharacterTemplate::SerializeProperties(TArchive& aArchive) // FUNCTION: SHH 0x10264670
{
	// Character template data was added in archive version 0x90037.
	if (aArchive.version >= 0x90037)
	{
		if (!aArchive.IsReading())
		{
			if (m_pTemplateData)
			{
				delete[] m_pTemplateData;
				m_pTemplateData = 0;
				m_nTemplateSize = 0;
			}

			if (m_pCharacter)
				m_pTemplateData = TInstanceManager::GetInstanceData(m_pCharacter, m_nTemplateSize);
		}

		aArchive << m_nTemplateSize;
		if (aArchive.IsReading())
		{
			if (m_pTemplateData)
				delete[] m_pTemplateData;
			m_pTemplateData = new unsigned char[m_nTemplateSize];
		}
		aArchive.Serialize(m_pTemplateData, m_nTemplateSize);
	}
}







bool TCharacterTemplate::Init(ICharacterManager* pManager, int index) // FUNCTION: SHH 0x102647d0
{
	m_manager = pManager;
	m_errors.SetName(TString("Template %d", index));
	m_triggerThrottle.Validate(m_manager);
	if (m_pCharacter && !m_pCharacter->Disabled())
	{
		if (m_pTemplateData == NULL)
			m_pTemplateData = TInstanceManager::GetInstanceData(m_pCharacter, m_nTemplateSize);
		m_nRuntimeID = m_pCharacter->GetTypeInfo();
		return true;
	}
	if (g_logErrorEngine)
	{
		TString string("    ERROR: Template Disabled. There was a problem initializing the character '%s'.", m_pCharacter ? m_pCharacter->m_instanceName.ToCharPtr() : "NULL");
		g_logErrorEngine->Add(string, true, m_manager);
	}
	m_bDisabled = true;
	m_lastState = STE_DISABLED;
	return false;
}







void TCharacterTemplate::PreCache() // FUNCTION: SHH 0x102649d0
{
	if (m_pCharacter)
		m_pCharacter->PreCache();
}



ICharacter* TCharacterTemplate::Spawn(TSpawnLocation* pLocation) // FUNCTION: SHH 0x10264a10
{
	int iStreamGroup = IObject::GetStreamGroupIndexForObject(m_manager);
	IStandard->base.pIF->pRes->BeginStreamGroup(iStreamGroup);
	m_lastState = STE_SPAWN;
	ICharacter* pCharacter = rtti_cast<ICharacter>(TGO::Object_SpawnBegin(m_nRuntimeID));
	TInstanceManager::SetInstanceData(pCharacter, m_pTemplateData, m_nTemplateSize);
	pCharacter->SetID(-1);
	TGO::Object_SpawnEnd(pCharacter, 0, pLocation->m_mat, true);
	if (pLocation->m_pTriggerWhenSpawned)
		pCharacter->m_pTriggerWhenSpawned = pLocation->m_pTriggerWhenSpawned;
	pCharacter->Dynamic_Spawn(m_pCharacter);
	m_manager->SendTrigger(pCharacter, false);
	IStandard->base.pIF->pRes->EndStreamGroup();
	return pCharacter;
}










void TCharacterTemplate::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10264b60
{
	m_colorFlash.Set(g_spawnDebugColors[m_lastState]);
	TString string("%s - <ERR:%d> %s [%s]", m_errors.m_name.GetBufPtr(), m_errors.NumEntries(), *m_triggerThrottle.GetDebugString(), m_pCharacter ? m_pCharacter->m_instanceName.ToCharPtr() : "NULL");
	dStrings.Add(TColorString(m_colorFlash.Get(), string));
	m_errors.GetColorStrings(dStrings, g_colorRed, 0, 0.0f);
	if (!m_bDisabled)
		m_lastState = STE_NORMAL;
}






















TSpawnEngine::TSpawnEngine() // FUNCTION: SHH 0x10264f00
{
	m_startDelay = 0.0f;
	m_minElapsedTime = 0.0f;
	m_maxElapsedTime = 2.0f;
	m_numberToSpawnFirst = 1;
	m_numberToSpawnSubsequent = 1;
	m_bOnlySpawnEveryTrigger = false;
	m_nextLocationWeight = 0.0f;
	m_randomLocationWeight = 50.0f;
	m_closestLocationWeight = 50.0f;
	m_onlyUseExclusiveCharacter = false;
	m_nextTemplateWeight = 0.0f;
	m_randomTemplateWeight = 100.0f;
	m_specificLocationCount = 0;
	m_bDisabled = false;
	Reset();
}








TSpawnEngine::~TSpawnEngine() // FUNCTION: SHH 0x10265100
{
}



void TSpawnEngine::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10265240
{




	if (pScriptDef->Prop_AddGrpBegin_(this, "Timing", 0, __FILE__, __LINE__))
	{
		pScriptDef->Prop_AddFlt("Start Delay", m_startDelay, 0, 0.0f, 1.0e38f)->SetHelpText("Amount of time to delay from when character manager is first triggered before being active");
		pScriptDef->Prop_AddFlt("Min elapsed time", m_minElapsedTime, 0, 0.0f, 1.0e38f)->SetHelpText("Minimum amount of time that must elapse before spawn occurs");
		pScriptDef->Prop_AddFlt("Max elapsed time", m_maxElapsedTime, 0, 0.0f, 1.0e38f)->SetHelpText("Maximum amount of time that can elapse before spawn occurs");
		pScriptDef->Prop_AddGrpEnd();
	}

	if (pScriptDef->Prop_AddGrpBegin_(this, "Quantity", 0, __FILE__, __LINE__))
	{
		pScriptDef->Prop_AddInt("Number to spawn first", m_numberToSpawnFirst, 0, 0, INT_MAX)->SetHelpText("Number to spawn the first time timers allow");
		pScriptDef->Prop_AddInt("Number to spawn subsequent", m_numberToSpawnSubsequent, 0, 0, INT_MAX)->SetHelpText("Number to spawn on subsequent times timers allow (allows spawn flow rather than single burst)");
		pScriptDef->Prop_AddGrpEnd();
	}

	if (pScriptDef->Prop_AddGrpBegin_(this, "Receive Triggers", 0, __FILE__, __LINE__))
	{
		pScriptDef->Prop_AddBool("Only Spawn Every Trigger", m_bOnlySpawnEveryTrigger, 0)->SetHelpText("Only execute a spawn every time a trigger event is received");
		pScriptDef->Prop_AddInstPtrList("Specific Trigger Senders", m_dSpecificTriggerSenders, 20, 0)->SetHelpText("A list of objects to listen for sending trigger/untrigger to the manager to turn this engine on and off, or release a spawn. If the manager receives a trigger event from one of these objects, it passes it through to this engine and ignores it itself.");
		pScriptDef->Prop_AddGrpEnd();
	}

	if (pScriptDef->Prop_AddGrpBegin_(this, "Spawn Location", 0, __FILE__, __LINE__))
	{
		pScriptDef->Prop_AddFlt("Next Location Weight", m_nextLocationWeight, 0, 0.0f, 100.0f)->SetHelpText("How likely to use the next location in series");
		pScriptDef->Prop_AddFlt("Random Location Weight", m_randomLocationWeight, 0, 0.0f, 100.0f)->SetHelpText("How likely to use a random location");
		pScriptDef->Prop_AddFlt("Closest Location Weight", m_closestLocationWeight, 0, 0.0f, 100.0f)->SetHelpText("How likely to use the closest location to player");
		pScriptDef->Prop_AddInstPtrList("Specific Locations", m_dSpecificCharacterLocations, 30, 0, ICharacterSpawnLocation::GetRTTI())->SetHelpText("An optional list of specific ICharacterSpawnLocations to use instead of the global list of locations. The ICharacterSpawnLocations must also be linked to the manager as valid spawn locations.");
		pScriptDef->Prop_AddBool("Only use 'Exclusive Character' locations", m_onlyUseExclusiveCharacter, 0)->SetHelpText("Whether this engine will only use ICharacterSpawnLocations where the 'Exclusive Character' setting is valid");
		pScriptDef->Prop_AddGrpEnd();
	}

	if (pScriptDef->Prop_AddGrpBegin_(this, "Character Template", 0, __FILE__, __LINE__))
	{
		pScriptDef->Prop_AddFlt("Next Character Weight", m_nextTemplateWeight, 0, 0.0f, 100.0f)->SetHelpText("How likely to use the next character template in series");
		pScriptDef->Prop_AddFlt("Random Template Weight", m_randomTemplateWeight, 0, 0.0f, 100.0f)->SetHelpText("How likely to use a random template");
		pScriptDef->Prop_AddInstPtrList("Specific Characters", m_dSpecificCharacters, 20, 0, ICharacter::GetRTTI())->SetHelpText("An optional list of specific ICharacters to use as opposed to the global list. The character must also be linked to from one of the character templates.");
		pScriptDef->Prop_AddGrpEnd();
	}
	m_triggerThrottle.Prop_Serialize(pScriptDef);
	m_postSpawnSettings.Prop_Serialize(pScriptDef);
	pScriptDef->Prop_AddIntList("Specific Location Indices", m_dSpecificLocationIndices, 30, 2, INT_MIN, INT_MAX);
	pScriptDef->Prop_AddInt("Specific Location Count", m_specificLocationCount, 2, INT_MIN, INT_MAX);
}


void TSpawnEngine::Init(ICharacterManager* pManager, int index) // FUNCTION: SHH 0x10265820
{

	m_manager = pManager;
	m_errors.SetName(TString("Spawn Engine %d", index));

	m_triggerThrottle.Validate(m_manager);

	if (!m_dSpecificCharacters.IsEmpty())
	{
		for (unsigned int i = 0, max = m_dSpecificCharacters.Length(); i < max; ++i)
		{
			ICharacter* pCharacter = m_dSpecificCharacters[i];
			int index = m_manager->FindTemplateIndexUsingCharacter(pCharacter);

			if (index != -1)
			{

				m_dSpecificTemplateIndices.Add(index);
			}
			else if (g_logErrorEngine)
			{
				TString string("    ERROR: Unable to find 'Specific Character' '%s' in template list. Removing it.", pCharacter ? pCharacter->m_instanceName.ToCharPtr() : "NULL");
				g_logErrorEngine->Add(string, true, m_manager);
			}
		}
	}

	if (g_logErrorEngine && m_specificLocationCount != m_dSpecificLocationIndices.Length())
		g_logErrorEngine->Add("    ERROR: Unable to find all 'Specific Locations' specified. Check links from spawn locations to the manager.", true, m_manager);

	m_locationOdds.RegisterOdds(m_randomLocationWeight, 0);
	m_locationOdds.RegisterOdds(m_nextLocationWeight, 1);
	m_locationOdds.RegisterOdds(m_closestLocationWeight, 2);
	if (!m_locationOdds.Init())
	{

		if (g_logErrorEngine)
			g_logErrorEngine->Add("    ERROR: Weights for location randomizer are bad. Check at least one is non-zero. Ideally, they should all add up tp 100.0f (100/%)", true, m_manager);

		m_bDisabled = true;
	}

	m_characterOdds.RegisterOdds(m_randomTemplateWeight, 0);
	m_characterOdds.RegisterOdds(m_nextTemplateWeight, 1);
	if (!m_characterOdds.Init())
	{

		if (g_logErrorEngine)
			g_logErrorEngine->Add("    ERROR: Weights for template randomizer are bad. Check at least one is non-zero. Ideally, they should all add up tp 100.0f (100/%)", true, m_manager);

		m_bDisabled = true;
	}

}


void TSpawnEngine::ConvertLocationPointersToIndices(ICharacterSpawnLocation* object, int index) // FUNCTION: SHH 0x10265b50
{
	unsigned int count = m_dSpecificCharacterLocations.Length();
	m_specificLocationCount = count;
	if (count > 0)
	{
		for (unsigned int i = 0; i < count; ++i)
		{
			if (m_dSpecificCharacterLocations[i] == object)
				m_dSpecificLocationIndices.Add(index);
		}
	}
}


void TSpawnEngine::Reset() // FUNCTION: SHH 0x10265be0
{
	m_nextSpawnTime = m_startDelay;
	m_lastUsedLocationIndex = -1;
	m_lastUsedTemplateIndex = -1;
	m_triggerThrottle.Reset();
	m_deferred = 0;
	m_lastState = STE_NORMAL;
	m_triggerReceivedCount = 0;
	m_bTriggered = false;
}



void TSpawnEngine::Tick(float totalElapsed, bool bJustUpdateState) // FUNCTION: SHH 0x10265c60
{
	m_lastState = m_bDisabled ? STE_DISABLED : (!m_bTriggered ? STE_UNTRIGGERED : (m_deferred ? STE_DEFERRING : STE_NORMAL));

	if (m_bTriggered && !m_bDisabled && !bJustUpdateState && !m_triggerThrottle.Blocked() && totalElapsed >= m_nextSpawnTime)
	{
		if (m_deferred > 0 || !m_bOnlySpawnEveryTrigger || m_triggerReceivedCount > 0)
		{
			if (m_deferred == 0 && m_triggerReceivedCount > 0)
				--m_triggerReceivedCount;

			bool bFirstTime = totalElapsed == 0.0f;
			unsigned int numToSpawn = bFirstTime ? m_numberToSpawnFirst : (m_deferred > 0 ? m_deferred : m_numberToSpawnSubsequent);
			if (m_deferred > 0)
				m_deferred -= numToSpawn;
			m_deferred += Spawn(bFirstTime, numToSpawn);
			if (m_deferred > 0)
				m_nextSpawnTime = totalElapsed + 0.1f + TGO::Rand(0.1f);
			else
				m_nextSpawnTime = totalElapsed + TGO::RandInRange(m_minElapsedTime, m_maxElapsedTime);
		}
	}
}













bool TSpawnEngine::IsTriggerValid(IObject* pSender) // FUNCTION: SHH 0x10265e90
{
	unsigned int count = m_dSpecificTriggerSenders.Length();
	if (!count)
		return true;
	for (unsigned int i = 0; i < count; ++i)
	{
		if (m_dSpecificTriggerSenders[i] == pSender)
			return true;
	}
	return false;
}

bool TSpawnEngine::Trigger(IObject* pSender) // FUNCTION: SHH 0x10265f10
{
	if (IsTriggerValid(pSender))
	{
		m_bTriggered = true;
		++m_triggerReceivedCount;
		return !m_dSpecificTriggerSenders.IsEmpty();
	}
	return false;
}



bool TSpawnEngine::UnTrigger(IObject* pSender) // FUNCTION: SHH 0x10265f80
{
	if (IsTriggerValid(pSender))
	{
		m_bTriggered = false;
		return !m_dSpecificTriggerSenders.IsEmpty();
	}
	return false;
}



int TSpawnEngine::NumLocations() // FUNCTION: SHH 0x10265fd0
{
	if (m_dSpecificLocationIndices.IsEmpty())
		return m_manager->NumLocations();
	else
		return m_dSpecificLocationIndices.Length();
}



TSpawnLocation* TSpawnEngine::GetLocationUsingIndex(int index) // FUNCTION: SHH 0x10266030
{
	if (!m_dSpecificLocationIndices.IsEmpty())
		index = m_dSpecificLocationIndices[index];
	return m_manager->GetLocationUsingIndex(index);
}



int TSpawnEngine::NumTemplates() // FUNCTION: SHH 0x10266090
{
	if (m_dSpecificTemplateIndices.IsEmpty())
		return m_manager->NumTemplates();
	else
		return m_dSpecificTemplateIndices.Length();
}



TCharacterTemplate* TSpawnEngine::GetTemplateUsingIndex(int index) // FUNCTION: SHH 0x102660f0
{
	if (!m_dSpecificTemplateIndices.IsEmpty())
		index = m_dSpecificTemplateIndices[index];
	return m_manager->GetTemplateUsingIndex(index);
}



int TSpawnEngine::FindClosest(int closest) // FUNCTION: SHH 0x10266150
{
	while (true)
	{
		for (unsigned int i = 0, max = m_dSpecificLocationIndices.Length(); i < max; ++i)
		{
			if (m_dSpecificLocationIndices[i] == closest)
				return i;
		}
		closest = m_manager->GetNextClosestLocationIndex(closest);
	}
	return -1;
}

int TSpawnEngine::SortLocationsByDistanceToPlayer() // FUNCTION: SHH 0x10266200
{
	int closest = m_manager->SortLocationsByDistanceToPlayer();
	if (!m_dSpecificLocationIndices.IsEmpty())
		closest = FindClosest(closest);
	return closest;
}



int TSpawnEngine::GetNextClosestLocationIndex(int currentIndex) // FUNCTION: SHH 0x10266250
{
	if (m_dSpecificLocationIndices.IsEmpty())
		return m_manager->GetNextClosestLocationIndex(currentIndex);
	int closest = m_manager->GetNextClosestLocationIndex(m_dSpecificLocationIndices[currentIndex]);
	return FindClosest(closest);
}



static inline int WrapIndex(int value, int total)
{
	return (value % total) + (((value >= 0) - 1) & total);
}

int TSpawnEngine::Spawn(bool bFirstTime, unsigned int numToSpawn) // FUNCTION: SHH 0x10266310
{
	int deferred = 0;
	for (unsigned int i = 0; i < numToSpawn; ++i)
	{
		int charOdds = m_characterOdds.GetRandomOddsId();
		switch (charOdds)
		{
		case 0:
			m_lastUsedTemplateIndex = TGO::RandInt(NumTemplates());
			break;
		default:
			m_lastUsedTemplateIndex = WrapIndex(m_lastUsedTemplateIndex + 1, NumTemplates());
			break;
		}
		int locSelect = m_locationOdds.GetRandomOddsId();
		switch (locSelect)
		{
		case 0:
			m_lastUsedLocationIndex = TGO::RandInt(NumLocations());
			break;
		case 2:
			m_lastUsedLocationIndex = SortLocationsByDistanceToPlayer();
			break;
		default:
			m_lastUsedLocationIndex = WrapIndex(m_lastUsedLocationIndex + 1, NumLocations());
			break;
		}
		TCharacterTemplate* pTemplate = NULL;
		TSpawnLocation* pSpawnLocation = NULL;
		int tmplIndex = m_lastUsedTemplateIndex;
		do
		{
			pTemplate = GetTemplateUsingIndex(tmplIndex);
			if (!pTemplate->Blocked())
			{
				int locIndex = m_lastUsedLocationIndex;
				do
				{
					pSpawnLocation = GetLocationUsingIndex(locIndex);
					if (!pSpawnLocation->Blocked(!m_dSpecificLocationIndices.IsEmpty()) && pSpawnLocation->TestTemplate(pTemplate, m_onlyUseExclusiveCharacter, bFirstTime))
					{
						ICharacter* pChar = pTemplate->Spawn(pSpawnLocation);
						g_logErrorEngine = &pSpawnLocation->m_errors;
						if (!pSpawnLocation->InitSequence(pChar))
						{
							g_logErrorEngine = &pTemplate->m_errors;
							if (!pTemplate->InitSequence(pChar))
							{
								g_logErrorEngine = &m_errors;
								InitSequence(pChar);
							}
						}
						g_logErrorEngine = &m_errors;
						if (!pSpawnLocation->InitGoto(pChar))
						{
							if (!pTemplate->InitGoto(pChar))
								InitGoto(pChar);
						}
						if (!pSpawnLocation->InitCinematic(pChar))
						{
							if (!pTemplate->InitCinematic(pChar))
								InitCinematic(pChar);
						}
						if (!pSpawnLocation->InitContainToRegion(pChar))
						{
							if (!pTemplate->InitContainToRegion(pChar))
								InitContainToRegion(pChar);
						}
						InitTriggerForcedTarget(pChar);
						m_manager->AddCharacter(pChar, pTemplate, pSpawnLocation, this);
						if (m_manager->UnTriggered())
							return 0;
						m_lastUsedTemplateIndex = tmplIndex;
						m_lastUsedLocationIndex = locIndex;
						m_lastState = STE_SPAWN;
						goto spawned;
					}
					if (locSelect == 2)
						locIndex = GetNextClosestLocationIndex(locIndex);
					else
						locIndex = WrapIndex(locIndex + 1, NumLocations());
				} while (locIndex != m_lastUsedLocationIndex);
			}
			tmplIndex = WrapIndex(tmplIndex + 1, NumTemplates());
		} while (tmplIndex != m_lastUsedTemplateIndex);
		if (m_lastState != STE_SPAWN)
			m_lastState = STE_DEFFERED;
		deferred++;
spawned:;
	}
	return deferred;
}






























void TSpawnEngine::GetDebugStrings(TArray<TColorString>& dStrings) // STUB: SHH 0x102667b0 // Code agrees; the MathMax temporaries swap: retail puts the return slot above the materialised time argument, ours the reverse.
{

	m_colorFlash.Set(g_spawnDebugColors[m_lastState]);
	TString tempString("%s - [%.2f] <ERR:%d> %s [%s]", m_errors.m_name.GetBufPtr(), MathMax(0.0f, m_nextSpawnTime - m_manager->GetTotalElapsed()), m_errors.NumEntries(), *m_triggerThrottle.GetDebugString(), g_strStateType[m_lastState]);
	dStrings.Add(TColorString(m_colorFlash.Get(), tempString));
	m_errors.GetColorStrings(dStrings, g_colorRed, 0, 0.0f);

}































INSTANCE_IMPLEMENT(ICharacterSpawnLocation, IEntity) // FUNCTION: SHH 0x10266f40 // FUNCTION: SHH 0x10266f50 // FUNCTION: SHH 0x10266f60 // FUNCTION: SHH 0x10266f70 // FUNCTION: SHH 0x10266f80




ICharacterSpawnLocation::ICharacterSpawnLocation() // FUNCTION: SHH 0x10266fc0
{
	m_manager = static_cast<ICharacterManager*>(0);
	m_sectorLocked = false;
}






ICharacterSpawnLocation::~ICharacterSpawnLocation() // FUNCTION: SHH 0x10267080
{
}



bool ICharacterSpawnLocation::Init() // FUNCTION: SHH 0x102670e0
{




	ASSERTMSG(NULL, TString("A ICharacterSpawnLocation is attempting to initialize. This should have been stripped at export. See Gary."));
	return false;
}

void ICharacterSpawnLocation::Prop_Serialize() // FUNCTION: SHH 0x102671b0
{
	TScriptDef* pScriptDef = GetClassScriptDef();
	pScriptDef->Prop_AddInstPtr("Character Manager", m_manager, 0)->SetHelpText("This must be linked to a ICharacterManager");
	m_data.Prop_Serialize(pScriptDef);
	IEntity::Prop_Serialize();
}















void ICharacterSpawnLocation::AddDataToManager() // FUNCTION: SHH 0x10267730
{
	ICharacterManager* pManager = rtti_cast<ICharacterManager>(m_manager.GetPtr());




	ASSERTMSG(pManager != NULL, TString("The ICharacterSpawnLocation '%s' does not point to a manager.", m_instanceName.ToCharPtr()));
	if (pManager)
	{
		m_data.m_mat = Mtx_GetWorld();
		m_data.m_numId = id;
		pManager->AddSpawnLocation(this, m_data);
	}
}


INSTANCE_IMPLEMENT(ICharacterManager, IEntity) // FUNCTION: SHH 0x10267880 // FUNCTION: SHH 0x10267890 // FUNCTION: SHH 0x102678a0 // FUNCTION: SHH 0x102678b0 // FUNCTION: SHH 0x102678c0



ICharacterManager::ICharacterManager() // FUNCTION: SHH 0x10267900
{
	m_bCanSleep = false;
	m_bTriggered = false;
	m_bUnTriggered = false;
	m_bExecuting = false;
	m_bEnginesPaused = false;
	m_elapsed = 0.0f;
	m_minActiveCount = 6;
	m_maxActiveCount = 10;
	m_bSortedLocationsThisTick = false;
	m_closestLocationIndex = 0;
	m_UnTriggerType = UTT_RELEASE_RESET;
	m_bPaused = false;
	m_messageRecieved = 3;
	m_timerGroup = 3;
}







ICharacterManager::~ICharacterManager() // FUNCTION: SHH 0x10267ab0
{
}



void ICharacterManager::GatherSequences(TSequenceUsageTracker* pSequences) // FUNCTION: SHH 0x10267bf0
{
	IEntity::GatherSequences(pSequences);

	for (int i = 0; i < m_dCharacterTemplates.Length(); ++i)
	{
		if (!m_dCharacterTemplates[i].m_pCharacter)
			continue;

		pSequences->Mesh_Begin(m_dCharacterTemplates[i].m_pCharacter);
		m_dCharacterTemplates[i].m_postSpawnSettings.GatherSequences(pSequences);

		for (int i = 0; i < m_dSpawnLocations.Length(); ++i)
			m_dSpawnLocations[i].m_postSpawnSettings.GatherSequences(pSequences);
		for (int i = 0; i < m_dSpawnEngines.Length(); ++i)
			m_dSpawnEngines[i].m_postSpawnSettings.GatherSequences(pSequences);

		pSequences->Mesh_End();
	}
}



bool ICharacterManager::Init() // FUNCTION: SHH 0x10267d60
{
	m_errors.SetName("Manager");
	m_events.SetName("Manager");

	for (int i = 0, max = m_dCharacterTemplates.Length(); i < max; ++i)
	{
		TCharacterTemplate& t = m_dCharacterTemplates[i];
		if (t.m_pCharacter)
		{
			t.m_pCharacter->GetScriptDef()->SetPersistent(true);
			t.m_pCharacter->m_templateForCharacterManager = true;
		}
	}

	bool bValid = true;
	for (int i = 0; i < m_dSpawnEngines.Length(); ++i)
	{
		if (!m_dSpawnEngines[i].m_postSpawnSettings.ValidSettings())
			bValid = false;
	}
	for (int i = 0; i < m_dCharacterTemplates.Length(); ++i)
	{
		if (!m_dCharacterTemplates[i].m_postSpawnSettings.ValidSettings())
			bValid = false;
	}

	bValid &= Parent::Init();
	return bValid;
}












void ICharacterManager::SerializeProperties(TArchive& aArchive) // FUNCTION: SHH 0x10267f60
{
	IEntity::SerializeProperties(aArchive);
	for (int i = 0, max = m_dCharacterTemplates.Length(); i < max; ++i)
		m_dCharacterTemplates[i].SerializeProperties(aArchive);
}



void ICharacterManager::ReceiveMessage(TTriggerMessage* pMessage) // FUNCTION: SHH 0x10267fc0
{
	TIDString pauseMessage("Pause Managed Characters");
	if (pMessage->m_tag == pauseMessage)
	{
		OnMessagePause();
		return;
	}
	TIDString resetMessage("Reset Managed Characters");
	if (pMessage->m_tag == resetMessage)
	{
		OnMessageReset();
		return;
	}
	TIDString destroyMessage("Destroy Managed Characters");
	if (pMessage->m_tag == destroyMessage)
	{
		OnMessageDestroy();
		return;
	}
	TIDString restartMessage("Restart Managed Characters");
	if (pMessage->m_tag == restartMessage)
	{
		OnMessageRestart();
	}
}


void ICharacterManager::QueryMessages(TArray<TString>& dMessageList) // FUNCTION: SHH 0x10268320
{
	dMessageList.Add("Pause Managed Characters");
	dMessageList.Add("Reset Managed Characters");
	dMessageList.Add("Destroy Managed Characters");
	dMessageList.Add("Restart Managed Characters");
}


void ICharacterManager::OnMessageRestart() // FUNCTION: SHH 0x10268410
{
	m_bPaused = false;
	if (m_messageRecieved == 3 && m_bTriggered)
		return;

	if (EnablerEnabled())
	{
		if (!m_bTriggered)
		{

			Reset();
			m_elapsed = 0.0f;
			m_bTriggered = true;
			m_bUnTriggered = false;

			SetManagerFlags(managerFlags | 8);
		}


		bool bTriggered = false;
		for (unsigned int i = 0, max = m_dReceiveTriggerEvents.Length(); i < max; ++i)
			bTriggered |= m_dReceiveTriggerEvents[i].TestEvent(this, m_pPreviousTrigger, true);
		for (unsigned int i = 0, max = m_dSpawnEngines.Length(); i < max; ++i)
			bTriggered |= m_dSpawnEngines[i].Trigger(m_pPreviousTrigger);
	}
	m_messageRecieved = 3;
}


void ICharacterManager::OnMessagePause() // FUNCTION: SHH 0x102685b0
{
	m_messageRecieved = 0;
	m_bPaused = true;
}


void ICharacterManager::OnMessageReset() // FUNCTION: SHH 0x102685e0
{
	if (m_bTriggered)
	{
		bool bTriggered = false;

		if (!m_bUnTriggered)
		{
			for (unsigned int i = 0, max = m_dReceiveTriggerEvents.Length(); i < max; ++i)
				bTriggered |= m_dReceiveTriggerEvents[i].TestEvent(this, m_pPreviousTrigger, false);
			for (unsigned int i = 0, max = m_dSpawnEngines.Length(); i < max; ++i)
				bTriggered |= m_dSpawnEngines[i].UnTrigger(m_pPreviousTrigger);
		}

		if (!bTriggered)
		{

			m_bUnTriggered = true;


			if (!m_bExecuting)
			{

				m_bTriggered = false;
				SetManagerFlags(managerFlags & ~8);

				for (int i = 0, num = m_dManagedCharacters.Length(); i < num; ++i)
				{
					TManagedCharacter& managedChar = m_dManagedCharacters[i];
					ICharacter* pChar = rtti_cast<ICharacter>(TGO::GetObject(managedChar.m_id, false));
					if (pChar)
					{
						pChar->SetHordeManager(0);
						pChar->HordeManage(false);
					}
				}
				m_dManagedCharacters.Clear();
			}
		}
	}
	m_messageRecieved = 1;
}


void ICharacterManager::OnMessageDestroy() // FUNCTION: SHH 0x102687e0
{
	if (m_bTriggered)
	{
		bool bTriggered = false;

		if (!m_bUnTriggered)
		{
			for (unsigned int i = 0, max = m_dReceiveTriggerEvents.Length(); i < max; ++i)
				bTriggered |= m_dReceiveTriggerEvents[i].TestEvent(this, m_pPreviousTrigger, false);
			for (unsigned int i = 0, max = m_dSpawnEngines.Length(); i < max; ++i)
				bTriggered |= m_dSpawnEngines[i].UnTrigger(m_pPreviousTrigger);
		}

		if (!bTriggered)
		{

			m_bUnTriggered = true;


			if (!m_bExecuting)
			{

				m_bTriggered = false;
				SetManagerFlags(managerFlags & ~8);

				for (int i = 0, num = m_dManagedCharacters.Length(); i < num; ++i)
				{
					TManagedCharacter& managedChar = m_dManagedCharacters[i];
					ICharacter* pChar = rtti_cast<ICharacter>(TGO::GetObject(managedChar.m_id, false));
					if (pChar)
					{
						pChar->SetHordeManager(0);
						pChar->HordeManage(false);
						TGO::Object_Delete(pChar);
					}
				}
				m_dManagedCharacters.Clear();
			}
		}
	}
	m_messageRecieved = 2;
}


void ICharacterManager::InitInLevel() // FUNCTION: SHH 0x102689e0
{
	g_logEventEngine = &m_events;

	for (int i = 0, max = m_dCharacterTemplates.Length(); i < max; ++i)
	{
		g_logErrorEngine = &m_dCharacterTemplates[i].m_errors;
		m_dCharacterTemplates[i].Init(this, i);
	}

	for (int i = 0, max = m_dSpawnLocations.Length(); i < max; ++i)
	{
		g_logErrorEngine = &m_dSpawnLocations[i].m_errors;
		m_dSpawnLocations[i].Init(this, i);
	}

	for (int i = 0, max = m_dSpawnEngines.Length(); i < max; ++i)
	{
		g_logErrorEngine = &m_dSpawnEngines[i].m_errors;
		m_dSpawnEngines[i].Init(this, i);
	}

	g_logErrorEngine = &m_errors;
	if (g_logErrorEngine)
	{
		if (m_dCharacterTemplates.IsEmpty())
			g_logErrorEngine->Add("    ERROR: There are no templates specified!", true, this);
		if (m_dSpawnLocations.IsEmpty())
			g_logErrorEngine->Add("    ERROR: There are no locations specified!", true, this);
		if (m_dSpawnEngines.IsEmpty())
			g_logErrorEngine->Add("    ERROR: There are no spawn engines specified!", true, this);
	}

	Parent::InitInLevel();
}







void ICharacterManager::PreCache() // FUNCTION: SHH 0x10268c10
{
	for (int i = 0; i < m_dCharacterTemplates.Length(); ++i)
		m_dCharacterTemplates[i].PreCache();
}





void ICharacterManager::Reset() // FUNCTION: SHH 0x10268c60
{
	for (unsigned int i = 0, max = m_dSpawnEngines.Length(); i < max; ++i)
		m_dSpawnEngines[i].Reset();
	for (unsigned int i = 0, max = m_dCharacterTemplates.Length(); i < max; ++i)
		m_dCharacterTemplates[i].Reset();
	for (unsigned int i = 0, max = m_dSpawnLocations.Length(); i < max; ++i)
		m_dSpawnLocations[i].Reset();
	m_triggerThrottle.Reset();
	m_dManagedCharacters.Clear();
}










void ICharacterManager::Prop_Serialize() // STUB: SHH 0x10268d70 // The code agrees; retail reserves 356 more frame bytes (0x664) around the four group-list registrations.
{
	TScriptDef* pScriptDef = GetClassScriptDef();

	pScriptDef->Prop_AddDrp("UnTrigger\\Trigger Again Behavior?", reinterpret_cast<unsigned int&>(m_UnTriggerType), 0, g_strUnTriggerType, sizeof(g_strUnTriggerType) / sizeof(g_strUnTriggerType[0]))->SetHelpText("What to do when untriggered \\ then also potentially triggered again afterwards.");





	if (pScriptDef->Prop_AddGrpBegin_(this, "Shutdown Manager", 0, __FILE__, __LINE__))
	{
		pScriptDef->Prop_AddInt("Minimum Active", m_minActiveCount, 0, 0, INT_MAX)->SetHelpText("The minimum number of characters (including player) that must remain active (not shut down)");
		pScriptDef->Prop_AddInt("Maximum Active", m_maxActiveCount, 0, 0, INT_MAX)->SetHelpText("The maximum number of characters (including player) allowed to remain active (not shut down).");
		pScriptDef->Prop_AddGrpEnd();
	}

	pScriptDef->Prop_AddGrpList_("Character templates", m_dCharacterTemplates, 16, 0, __FILE__, __LINE__);

	pScriptDef->Prop_AddGrpList_("Spawn Engines", m_dSpawnEngines, 30, 0, __FILE__, __LINE__);

	m_triggerThrottle.Prop_Serialize(pScriptDef);

	pScriptDef->Prop_AddGrpList_("Receive Trigger Commands", m_dReceiveTriggerEvents, 8, 0, __FILE__, __LINE__)->SetHelpText("A list of commands to process when triggered or untriggered by certain objects.");


	pScriptDef->Prop_AddGrpList_("Spawn Locations", m_dSpawnLocations, 50, 6, __FILE__, __LINE__);
	Parent::Prop_Serialize();
}
















void ICharacterManager::Tick(const TGTickParams& params) // FUNCTION: SHH 0x10269100
{
	if (m_bTriggered && !m_bPaused)
	{
		m_bExecuting = true;
		m_bSortedLocationsThisTick = false;

		for (unsigned int i = 0, max = m_dSpawnEngines.Length(); i < max; ++i)
			m_dSpawnEngines[i].Tick(m_elapsed, Blocked() || m_bUnTriggered || m_bEnginesPaused ? true : false);

		if (!m_bUnTriggered)
		{
			UpdateList();
			ShutdownList();
		}

		m_elapsed += params.elapsed;
		m_bExecuting = false;
		if (m_bUnTriggered)
			UnTrigger();
	}
}







int ICharacterManager::FindCharacter(int id) // FUNCTION: SHH 0x10269250
{
	for (unsigned int i = 0, max = m_dManagedCharacters.Length(); i < max; ++i)
	{
		if (id == m_dManagedCharacters[i].m_id)
			return i;
	}
	return -1;
}

void ICharacterManager::AddCharacter(ICharacter* pCharacter, TCharacterTemplate* pTemplate, TSpawnLocation* pLocation, TSpawnEngine* pEngine) // FUNCTION: SHH 0x102692c0
{
	int id = pCharacter->GetID();
	int index = FindCharacter(id);
	if (index < 0)
	{
		TManagedCharacter c;
		c.m_pCharacter = pCharacter;
		c.m_id = id;
		c.m_template = pTemplate;
		c.m_engine = pEngine;
		c.m_location = pLocation;
		m_dManagedCharacters.Add(c);

		pEngine->IncSpawned();
		pTemplate->IncSpawned();
		pLocation->IncSpawned();
		pLocation->m_lastState = STE_SPAWN;
		m_triggerThrottle.IncSpawned();
		pCharacter->SetHordeManager(this);

		if (g_logEventEngine)
			g_logEventEngine->Add(TString("SPAWN:%.2f [Engine:%d Template:%d Location:%d] '%s'", m_elapsed, FindEngineIndex(pEngine), FindTemplateIndex(pTemplate), FindLocationIndex(pLocation), pTemplate->m_pCharacter->m_instanceName.ToCharPtr()), false, 0);
	}
}



void ICharacterManager::RemoveCharacter(unsigned int index) // FUNCTION: SHH 0x10269460
{
	TManagedCharacter& c = m_dManagedCharacters[index];
	c.m_engine->IncKilled();
	c.m_template->IncKilled();
	c.m_location->IncKilled();
	IncKilled();
	m_dManagedCharacters.Remove(index);
}




void ICharacterManager::GetSpawnedCharacters(TArray<unsigned int>& dChars) // FUNCTION: SHH 0x102694f0
{
	for (unsigned int i = 0, max = m_dManagedCharacters.Length(); i < max; ++i)
		dChars.Add(static_cast<unsigned int>(m_dManagedCharacters[i].m_id));
}




void ICharacterManager::ClearSpawnLocations() // FUNCTION: SHH 0x10269560
{
	m_dSpawnLocations.Clear();
	for (unsigned int i = 0, max = m_dSpawnEngines.Length(); i < max; ++i)
		m_dSpawnEngines[i].ClearSpecificSpawnLocations();
}




void ICharacterManager::AddSpawnLocation(ICharacterSpawnLocation* object, TSpawnLocation& location) // FUNCTION: SHH 0x102695d0
{
	int index = m_dSpawnLocations.Add(location);
	for (unsigned int i = 0, max = m_dSpawnEngines.Length(); i < max; ++i)
		m_dSpawnEngines[i].ConvertLocationPointersToIndices(object, index);
}




TSpawnLocation* ICharacterManager::GetLocationUsingIndex(int index) // FUNCTION: SHH 0x10269650
{
	return &m_dSpawnLocations[index];
}



int ICharacterManager::SortLocationsByDistanceToPlayer() // FUNCTION: SHH 0x10269680
{
	if (!m_bSortedLocationsThisTick)
	{
		TVector playerPos = TGO::GetPlayer()->Mtx_GetPosition();
		float closestDistance = 1.0e38f;

		for (unsigned int i = 0, max = m_dSpawnLocations.Length(); i < max; ++i)
		{
			float distance = m_dSpawnLocations[i].CalcDistanceToPoint(playerPos);
			if (distance < closestDistance)
			{
				closestDistance = distance;
				m_closestLocationIndex = i;
			}
		}

		for (unsigned int i = 0, max = m_dSpawnLocations.Length(); i < max; ++i)
		{
			TSpawnLocation& location = m_dSpawnLocations[i];
			location.SetClosestIndex(m_closestLocationIndex);
			float distance = location.GetDistanceToPoint();
			closestDistance = 1.0e38f;
			for (unsigned int j = 0; j < max; ++j)
			{
				if (i != j)
				{
					float otherDistance = m_dSpawnLocations[j].GetDistanceToPoint();
					if (otherDistance > distance && otherDistance < closestDistance)
					{
						closestDistance = otherDistance;
						location.SetClosestIndex(j);
					}
				}
			}
		}

		m_bSortedLocationsThisTick = true;
	}

	return m_closestLocationIndex;
}




int ICharacterManager::FindTemplateIndexUsingCharacter(ICharacter* pCharacter) // FUNCTION: SHH 0x102698c0
{
	for (unsigned int i = 0, max = m_dCharacterTemplates.Length(); i < max; ++i)
	{
		if (m_dCharacterTemplates[i].m_pCharacter == pCharacter)
			return i;
	}
	return -1;
}


TCharacterTemplate* ICharacterManager::GetTemplateUsingIndex(int index) // FUNCTION: SHH 0x10269940
{
	return &m_dCharacterTemplates[index];
}



int ICharacterManager::FindTemplateIndex(TCharacterTemplate* pTemplate) // FUNCTION: SHH 0x10269970
{
	for (unsigned int i = 0, max = m_dCharacterTemplates.Length(); i < max; ++i)
	{
		if (&m_dCharacterTemplates[i] == pTemplate)
			return i;
	}
	return -1;
}

int ICharacterManager::FindLocationIndex(TSpawnLocation* pLocation) // FUNCTION: SHH 0x102699d0
{
	for (unsigned int i = 0, max = m_dSpawnLocations.Length(); i < max; ++i)
	{
		if (&m_dSpawnLocations[i] == pLocation)
			return i;
	}
	return -1;
}

int ICharacterManager::FindEngineIndex(TSpawnEngine* pEngine) // FUNCTION: SHH 0x10269a30
{
	for (unsigned int i = 0, max = m_dSpawnEngines.Length(); i < max; ++i)
	{
		if (&m_dSpawnEngines[i] == pEngine)
			return i;
	}
	return -1;
}

void ICharacterManager::Trigger() // FUNCTION: SHH 0x10269a90
{
	OnMessageRestart();
}



void ICharacterManager::UnTrigger() // FUNCTION: SHH 0x10269ab0
{
	if (m_UnTriggerType == UTT_DESTROY_RESET)
		OnMessageDestroy();
	else
		OnMessageReset();
}



void ICharacterManager::ReceiveCommand(ECharManCommand command, float minActive, float maxActive) // FUNCTION: SHH 0x10269ae0
{
	switch (command)
	{
	case CMC_PAUSE_ENGINES:
		m_bEnginesPaused = true;
		break;
	case CMC_RESUME_ENGINES:
		m_bEnginesPaused = false;
		break;
	case CMC_ADJUST_SHUTDOWN:
		m_minActiveCount = static_cast<int>(minActive);
		m_maxActiveCount = static_cast<int>(maxActive);
		break;
	}
}




void ICharacterManager::UpdateList() // FUNCTION: SHH 0x10269b40
{
	bool bResort = false;

	for (int i = m_dManagedCharacters.Length() - 1; i >= 0; --i)
	{
		TManagedCharacter& managedChar = m_dManagedCharacters[i];
		ICharacter* pChar = rtti_cast<ICharacter>(TGO::GetObject(managedChar.m_id, false));

		if (pChar && !pChar->IsDeathInitiated())
		{


			float newScore = ScoreCharacter(pChar);
			float change = (newScore - managedChar.m_score) / newScore;
			if (change < -0.05f || change > 0.05f)
				bResort = true;
			managedChar.m_score = newScore;
		}
		else
		{

			RemoveCharacter(i);
		}
	}



	if (bResort)
	{
		for (int i = 0, max = m_dManagedCharacters.Length(); i < max; ++i)
		{
			for (int j = i + 1; j < max; ++j)
			{
				if (m_dManagedCharacters[i].m_score > m_dManagedCharacters[j].m_score)
				{
					TManagedCharacter temp = m_dManagedCharacters[i];
					m_dManagedCharacters[i] = m_dManagedCharacters[j];
					m_dManagedCharacters[j] = temp;
				}
			}
		}
	}
}


float ICharacterManager::ScoreCharacter(ICharacter* pCharacter) // FUNCTION: SHH 0x10269e60
{
	float score = 0.0f;

	if (!pCharacter->pState->IsCurCategory(12) || pCharacter->m_script->IsTweening(0))
		return score;

	float distance = (pCharacter->Mtx_GetPosition() - TGO::GetPlayer()->Mtx_GetPosition()).Length();
	if (distance < 100.0)
		return score;

	score += MathMin(50.0f, distance * 0.05f);

	if (GetAverageVelocity().LengthSquared() < 10.0)
		score += 20.0;

	if (!TGO::WasRenderedThisFrame(pCharacter))
		score += 10.0;

	return score;
}
















void ICharacterManager::Ghost() // FUNCTION: SHH 0x1026a020
{
	for (unsigned int i = 0, n = m_dManagedCharacters.Length(); i < n; ++i)
	{
		TManagedCharacter& managedChar = m_dManagedCharacters[i];
		ICharacter* pChar = managedChar.m_pCharacter;
		if (pChar)
			pChar->Ghost();
	}
}








void ICharacterManager::UnGhost() // FUNCTION: SHH 0x1026a0a0
{
	for (unsigned int i = 0, n = m_dManagedCharacters.Length(); i < n; ++i)
	{
		TManagedCharacter& managedChar = m_dManagedCharacters[i];
		ICharacter* pChar = managedChar.m_pCharacter;
		if (pChar)
			pChar->UnGhost();
	}
}









void ICharacterManager::ShutdownList() // FUNCTION: SHH 0x1026a120
{
	for (int i = 0, num = m_dManagedCharacters.Length(); i < num; ++i)
	{
		bool bShutdown = false;
		TManagedCharacter& managedChar = m_dManagedCharacters[i];

		if (i >= m_maxActiveCount)
		{
			bShutdown = true;
		}
		else
		if (i >= m_minActiveCount)
		{

			bShutdown = managedChar.m_score > 0.0;
		}
		managedChar.m_pCharacter->HordeManage(bShutdown);
	}
}



void ICharacterManager::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x1026a1e0
{

	TString tempString("%s - <ERR:%d> %s", m_instanceName.ToCharPtr(), m_errors.NumEntries(), *m_triggerThrottle.GetDebugString());
	dStrings.Add(TColorString(tempString));
	m_errors.GetColorStrings(dStrings, g_colorRed, 0, 0.0f);
	dStrings.Add(TColorString("--- ENGINES ---"));
	for (int i = 0, max = m_dSpawnEngines.Length(); i < max; ++i)
		m_dSpawnEngines[i].GetDebugStrings(dStrings);
	dStrings.Add(TColorString("--- TEMPLATES ---"));
	for (int i = 0, max = m_dCharacterTemplates.Length(); i < max; ++i)
		m_dCharacterTemplates[i].GetDebugStrings(dStrings);
	dStrings.Add(TColorString("--- LOCATIONS ---"));
	for (int i = 0, max = m_dSpawnLocations.Length(); i < max; ++i)
		m_dSpawnLocations[i].GetDebugStrings(dStrings);
	dStrings.Add(TColorString("--- EVENTS ---"));
	m_events.GetColorStrings(dStrings, g_colorWhite, 8, 20.0f);
	dStrings.Add(TColorString("--------------"));

}











void TTriggerEvent::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, IObject* pObject) // FUNCTION: SHH 0x102624b0
{
	dList.Add(new TInstRenderDataLink(pObject, m_pTriggerTarget, TRGB(0.7f, 0.7f, 0.0f), true, 1.0f, false));
}

void TTriggerThrottle::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, IObject* pObject) // FUNCTION: SHH 0x10262a20
{
	for (unsigned int i = 0, max = m_dEvents.Length(); i < max; ++i)
		m_dEvents[i].SlayEd_QueryDrawInfo(dList, pObject);
}

void TSpawnLocation::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, IObject* pObject) // FUNCTION: SHH 0x10264260
{
	dList.Add(new TInstRenderDataLink(pObject, m_exclusiveCharacter, TRGB(0.7f, 0.0f, 0.0f), true, 1.0f, false));
	m_triggerThrottle.SlayEd_QueryDrawInfo(dList, pObject);
	m_postSpawnSettings.SlayEd_QueryDrawInfo(dList, pObject);
}

void TCharacterTemplate::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, IObject* pObject) // FUNCTION: SHH 0x10264d60
{
	dList.Add(new TInstRenderDataLink(pObject, m_pCharacter, TRGB(0.7f, 0.0f, 0.0f), true, 1.0f, false));
	if (m_pCharacter != NULL)
	{
		m_triggerThrottle.SlayEd_QueryDrawInfo(dList, m_pCharacter);
		m_postSpawnSettings.SlayEd_QueryDrawInfo(dList, m_pCharacter);
	}
}

void ICharacterManager::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10268f30
{
	dList.Add(new TInstRenderDataSprite("CharacterManager", 32.0f));
	for (unsigned int i = 0, max = m_dSpawnEngines.Length(); i < max; ++i)
		m_dSpawnEngines[i].SlayEd_QueryDrawInfo(dList, this, m_dSpawnEngines.Length(), i);
	for (unsigned int i = 0, max = m_dCharacterTemplates.Length(); i < max; ++i)
		m_dCharacterTemplates[i].SlayEd_QueryDrawInfo(dList, this);
	IEntity::SlayEd_QueryDrawInfo(dList);
}



void TPostSpawnSettings::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, IObject* pObject) // FUNCTION: SHH 0x102632d0
{
	dList.Add(new TInstRenderDataLink(pObject, m_pGoto, TRGB(0.0f, 0.7f, 0.7f), true, 1.0f, false));
	dList.Add(new TInstRenderDataLink(pObject, m_pContainToRegion, TRGB(0.0f, 0.7f, 0.7f), true, 1.0f, false));
	for (unsigned int i = 0; i < m_dRandomHints.Length(); ++i)
		dList.Add(new TInstRenderDataLink(pObject, m_dRandomHints[i], TRGB(1.0f, 1.0f, 0.0f), true, 1.0f, false));
	for (unsigned int i = 0; i < m_dRandomContainRegions.Length(); ++i)
		dList.Add(new TInstRenderDataLink(pObject, m_dRandomContainRegions[i], TRGB(0.0f, 1.0f, 1.0f), true, 1.0f, false));
}
void TSpawnEngine::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList, IObject* pObject, int count, int index) // FUNCTION: SHH 0x102669e0
{
	for (unsigned int i = 0, max = m_dSpecificTriggerSenders.Length(); i < max; ++i)
		dList.Add(new TInstRenderDataLink(pObject, m_dSpecificTriggerSenders[i], TRGB(0.7f, 0.7f, 0.0f), true, 1.0f, false));
	for (unsigned int i = 0, max = m_dSpecificCharacterLocations.Length(); i < max; ++i)
		dList.Add(new TInstRenderDataLink(pObject, m_dSpecificCharacterLocations[i], TRGB(0.0f, 0.0f, 0.7f), true, 1.0f, false));
	for (unsigned int i = 0, max = m_dSpecificCharacters.Length(); i < max; ++i)
		dList.Add(new TInstRenderDataLink(pObject, m_dSpecificCharacters[i], TRGB(0.7f, 0.0f, 0.0f), true, 1.0f, false));
	m_triggerThrottle.SlayEd_QueryDrawInfo(dList, pObject);
	m_postSpawnSettings.SlayEd_QueryDrawInfo(dList, pObject);
}

void ICharacterSpawnLocation::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x10267210
{
	dList.Add(new TInstRenderDataSprite("Spawner", 32.0f));
	dList.Add(new TInstRenderDataDirection(TInstRenderDataDirection::showDir_all));
	dList.Add(new TInstRenderDataCylinder(TVector(0.0f, 0.0f, 0.0f), TVector(0.0f, 60.0f, 0.0f), 10.0f, 4, false));
	dList.Add(new TInstRenderDataLink(this, m_manager, TRGB(0.5f, 0.5f, 0.7f), true, 1.0f, false));
	m_data.SlayEd_QueryDrawInfo(dList, this);
}

// FUNCTION: SHH 0x1026cc20 ??1TLogEntry@TLogEngine@@QAE@XZ
// FUNCTION: SHH 0x1026cff0 ??_EICharacterSpawnLocation@@UAEPAXI@Z
// FUNCTION: SHH 0x1026d030 ?GetTypeInfo@TInstRenderDataDirection@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1026d060 ?IsTypeOf@TInstRenderDataDirection@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x1026d0e0 ?GetParentTypeInfo@TInstRenderDataDirection@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1026d110 ?GetTypeName@TInstRenderDataDirection@@UAEPBDXZ
// FUNCTION: SHH 0x1026d130 ??_GTInstRenderDataDirection@@UAEPAXI@Z
// FUNCTION: SHH 0x1026d180 ?GetTypeInfo@TInstRenderDataSprite@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1026d1b0 ?IsTypeOf@TInstRenderDataSprite@@UBE_NUTTypeInfoPrim@@@Z
// FUNCTION: SHH 0x1026d230 ?GetParentTypeInfo@TInstRenderDataSprite@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1026d260 ?GetTypeName@TInstRenderDataSprite@@UAEPBDXZ
// FUNCTION: SHH 0x1026d280 ??_ETInstRenderDataSprite@@UAEPAXI@Z
// FUNCTION: SHH 0x1026d430 ??_GICharacterManager@@UAEPAXI@Z
// FUNCTION: SHH 0x1026d480 ?AllocateTickData@IObject@@AAEXXZ
// FUNCTION: SHH 0x1026d530 ?Reset@?$TArray@I@@QAEXXZ
template void TArray<unsigned int>::Reset();
// FUNCTION: SHH 0x1026d5e0 ?Contains@?$TArray@I@@QBE_NABI@Z
template bool TArray<unsigned int>::Contains(unsigned int const&)const ;
// FUNCTION: SHH 0x1026d640 ??0?$TArray@U?$IInstancePtr@UIAIHint@@@@@@QAE@XZ
template TArray<IInstancePtr<IAIHint> >::TArray();
// FUNCTION: SHH 0x1026d6c0 ??1?$TArray@U?$IInstancePtr@UIAIHint@@@@@@UAE@XZ
template TArray<IInstancePtr<IAIHint> >::~TArray();
// FUNCTION: SHH 0x1026d7f0 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIAIHint@@@@@@UAEXXZ
template void TArray<IInstancePtr<IAIHint> >::OnHeapSwitch();
// FUNCTION: SHH 0x1026d830 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIAIHint@@@@@@UAEXXZ
template void TArray<IInstancePtr<IAIHint> >::OnHeapReset();
// FUNCTION: SHH 0x1026d930 ??0?$TArray@U?$IInstancePtr@UICharacter@@@@@@QAE@XZ
template TArray<IInstancePtr<ICharacter> >::TArray();
// FUNCTION: SHH 0x1026d9b0 ??1?$TArray@U?$IInstancePtr@UICharacter@@@@@@UAE@XZ
template TArray<IInstancePtr<ICharacter> >::~TArray();
// FUNCTION: SHH 0x1026dae0 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UICharacter@@@@@@UAEXXZ
template void TArray<IInstancePtr<ICharacter> >::OnHeapSwitch();
// FUNCTION: SHH 0x1026db20 ?OnHeapReset@?$TArray@U?$IInstancePtr@UICharacter@@@@@@UAEXXZ
template void TArray<IInstancePtr<ICharacter> >::OnHeapReset();
// FUNCTION: SHH 0x1026dc20 ??0?$TArray@UTLogEntry@TLogEngine@@@@QAE@XZ
template TArray<TLogEngine::TLogEntry>::TArray();
// FUNCTION: SHH 0x1026dca0 ??1?$TArray@UTLogEntry@TLogEngine@@@@UAE@XZ
template TArray<TLogEngine::TLogEntry>::~TArray();
// FUNCTION: SHH 0x1026dda0 ?OnHeapSwitch@?$TArray@UTLogEntry@TLogEngine@@@@UAEXXZ
template void TArray<TLogEngine::TLogEntry>::OnHeapSwitch();
// FUNCTION: SHH 0x1026dde0 ?OnHeapReset@?$TArray@UTLogEntry@TLogEngine@@@@UAEXXZ
template void TArray<TLogEngine::TLogEntry>::OnHeapReset();
// FUNCTION: SHH 0x1026deb0 ?Add@?$TArray@UTLogEntry@TLogEngine@@@@QAEHABUTLogEntry@TLogEngine@@@Z
template int TArray<TLogEngine::TLogEntry>::Add(TLogEngine::TLogEntry const&);
// FUNCTION: SHH 0x1026e0b0 ??0?$TArray@UTOddsEntry@TOddsEngine@@@@QAE@XZ
template TArray<TOddsEngine::TOddsEntry>::TArray();
// FUNCTION: SHH 0x1026e130 ??1?$TArray@UTOddsEntry@TOddsEngine@@@@UAE@XZ
template TArray<TOddsEngine::TOddsEntry>::~TArray();
// FUNCTION: SHH 0x1026e240 ?OnHeapSwitch@?$TArray@UTOddsEntry@TOddsEngine@@@@UAEXXZ
template void TArray<TOddsEngine::TOddsEntry>::OnHeapSwitch();
// FUNCTION: SHH 0x1026e280 ?OnHeapReset@?$TArray@UTOddsEntry@TOddsEngine@@@@UAEXXZ
template void TArray<TOddsEngine::TOddsEntry>::OnHeapReset();
// FUNCTION: SHH 0x1026e360 ?Add@?$TArray@UTOddsEntry@TOddsEngine@@@@QAEHABUTOddsEntry@TOddsEngine@@@Z
template int TArray<TOddsEngine::TOddsEntry>::Add(TOddsEngine::TOddsEntry const&);
// FUNCTION: SHH 0x1026e4c0 ??1?$IInstancePtr@UICharacterGoto@@@@QAE@XZ
template IInstancePtr<ICharacterGoto>::~IInstancePtr();
// FUNCTION: SHH 0x1026e4d0 ??1?$IInstancePtr@UIContainmentRegion@@@@QAE@XZ
template IInstancePtr<IContainmentRegion>::~IInstancePtr();
// FUNCTION: SHH 0x1026e4e0 ??0?$TArray@U?$IInstancePtr@UIContainmentRegion@@@@@@QAE@XZ
template TArray<IInstancePtr<IContainmentRegion> >::TArray();
// FUNCTION: SHH 0x1026e560 ??1?$TArray@U?$IInstancePtr@UIContainmentRegion@@@@@@UAE@XZ
template TArray<IInstancePtr<IContainmentRegion> >::~TArray();
// FUNCTION: SHH 0x1026e690 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIContainmentRegion@@@@@@UAEXXZ
template void TArray<IInstancePtr<IContainmentRegion> >::OnHeapSwitch();
// FUNCTION: SHH 0x1026e6d0 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIContainmentRegion@@@@@@UAEXXZ
template void TArray<IInstancePtr<IContainmentRegion> >::OnHeapReset();
// FUNCTION: SHH 0x1026e7d0 ??0?$TArray@U?$IInstancePtr@UITriggerForceTarget@@@@@@QAE@XZ
template TArray<IInstancePtr<ITriggerForceTarget> >::TArray();
// FUNCTION: SHH 0x1026e850 ??1?$TArray@U?$IInstancePtr@UITriggerForceTarget@@@@@@UAE@XZ
template TArray<IInstancePtr<ITriggerForceTarget> >::~TArray();
// FUNCTION: SHH 0x1026e980 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UITriggerForceTarget@@@@@@UAEXXZ
template void TArray<IInstancePtr<ITriggerForceTarget> >::OnHeapSwitch();
// FUNCTION: SHH 0x1026e9c0 ?OnHeapReset@?$TArray@U?$IInstancePtr@UITriggerForceTarget@@@@@@UAEXXZ
template void TArray<IInstancePtr<ITriggerForceTarget> >::OnHeapReset();
// FUNCTION: SHH 0x1026eac0 ??0?$TArray@UTTriggerEvent@@@@QAE@XZ
template TArray<TTriggerEvent>::TArray();
// FUNCTION: SHH 0x1026eb40 ??1?$TArray@UTTriggerEvent@@@@UAE@XZ
template TArray<TTriggerEvent>::~TArray();
// FUNCTION: SHH 0x1026ec70 ?OnHeapSwitch@?$TArray@UTTriggerEvent@@@@UAEXXZ
template void TArray<TTriggerEvent>::OnHeapSwitch();
// FUNCTION: SHH 0x1026ecb0 ?OnHeapReset@?$TArray@UTTriggerEvent@@@@UAEXXZ
template void TArray<TTriggerEvent>::OnHeapReset();
// FUNCTION: SHH 0x1026edb0 ??0?$TArray@U?$IInstancePtr@UICharacterSpawnLocation@@@@@@QAE@XZ
template TArray<IInstancePtr<ICharacterSpawnLocation> >::TArray();
// FUNCTION: SHH 0x1026ee30 ??1?$TArray@U?$IInstancePtr@UICharacterSpawnLocation@@@@@@UAE@XZ
template TArray<IInstancePtr<ICharacterSpawnLocation> >::~TArray();
// FUNCTION: SHH 0x1026ef60 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UICharacterSpawnLocation@@@@@@UAEXXZ
template void TArray<IInstancePtr<ICharacterSpawnLocation> >::OnHeapSwitch();
// FUNCTION: SHH 0x1026efa0 ?OnHeapReset@?$TArray@U?$IInstancePtr@UICharacterSpawnLocation@@@@@@UAEXXZ
template void TArray<IInstancePtr<ICharacterSpawnLocation> >::OnHeapReset();
// FUNCTION: SHH 0x1026f0a0 ??0?$TArray@UTSpawnEngine@@@@QAE@XZ
template TArray<TSpawnEngine>::TArray();
// FUNCTION: SHH 0x1026f120 ??1?$TArray@UTSpawnEngine@@@@UAE@XZ
template TArray<TSpawnEngine>::~TArray();
// FUNCTION: SHH 0x1026f220 ?OnHeapSwitch@?$TArray@UTSpawnEngine@@@@UAEXXZ
template void TArray<TSpawnEngine>::OnHeapSwitch();
// FUNCTION: SHH 0x1026f260 ?OnHeapReset@?$TArray@UTSpawnEngine@@@@UAEXXZ
template void TArray<TSpawnEngine>::OnHeapReset();
// FUNCTION: SHH 0x1026f330 ??0?$TArray@UTSpawnLocation@@@@QAE@XZ
template TArray<TSpawnLocation>::TArray();
// FUNCTION: SHH 0x1026f3b0 ??1?$TArray@UTSpawnLocation@@@@UAE@XZ
template TArray<TSpawnLocation>::~TArray();
// FUNCTION: SHH 0x1026f4b0 ?Clear@?$TArray@UTSpawnLocation@@@@QAEXXZ
template void TArray<TSpawnLocation>::Clear();
// FUNCTION: SHH 0x1026f540 ?OnHeapSwitch@?$TArray@UTSpawnLocation@@@@UAEXXZ
template void TArray<TSpawnLocation>::OnHeapSwitch();
// FUNCTION: SHH 0x1026f580 ?OnHeapReset@?$TArray@UTSpawnLocation@@@@UAEXXZ
template void TArray<TSpawnLocation>::OnHeapReset();
// FUNCTION: SHH 0x1026f650 ?Add@?$TArray@UTSpawnLocation@@@@QAEHABUTSpawnLocation@@@Z
template int TArray<TSpawnLocation>::Add(TSpawnLocation const&);
// FUNCTION: SHH 0x1026f8b0 ??0?$TArray@UTCharacterTemplate@@@@QAE@XZ
template TArray<TCharacterTemplate>::TArray();
// FUNCTION: SHH 0x1026f930 ??1?$TArray@UTCharacterTemplate@@@@UAE@XZ
template TArray<TCharacterTemplate>::~TArray();
// FUNCTION: SHH 0x1026fa30 ?OnHeapSwitch@?$TArray@UTCharacterTemplate@@@@UAEXXZ
template void TArray<TCharacterTemplate>::OnHeapSwitch();
// FUNCTION: SHH 0x1026fa70 ?OnHeapReset@?$TArray@UTCharacterTemplate@@@@UAEXXZ
template void TArray<TCharacterTemplate>::OnHeapReset();
// FUNCTION: SHH 0x1026fb40 ??0?$TArray@UTManagedCharacter@@@@QAE@XZ
template TArray<TManagedCharacter>::TArray();
// FUNCTION: SHH 0x1026fbc0 ??1?$TArray@UTManagedCharacter@@@@UAE@XZ
template TArray<TManagedCharacter>::~TArray();
// FUNCTION: SHH 0x1026fcf0 ?Clear@?$TArray@UTManagedCharacter@@@@QAEXXZ
template void TArray<TManagedCharacter>::Clear();
// FUNCTION: SHH 0x1026fdb0 ?OnHeapSwitch@?$TArray@UTManagedCharacter@@@@UAEXXZ
template void TArray<TManagedCharacter>::OnHeapSwitch();
// FUNCTION: SHH 0x1026fdf0 ?OnHeapReset@?$TArray@UTManagedCharacter@@@@UAEXXZ
template void TArray<TManagedCharacter>::OnHeapReset();
// FUNCTION: SHH 0x1026fef0 ?Add@?$TArray@UTManagedCharacter@@@@QAEHABUTManagedCharacter@@@Z
template int TArray<TManagedCharacter>::Add(TManagedCharacter const&);
// FUNCTION: SHH 0x10270160 ?Remove@?$TArray@UTManagedCharacter@@@@QAE_NH@Z
template bool TArray<TManagedCharacter>::Remove(int);
// FUNCTION: SHH 0x102701d0 ??0?$TArray@UTReceiveTriggerEvent@@@@QAE@XZ
template TArray<TReceiveTriggerEvent>::TArray();
// FUNCTION: SHH 0x10270250 ??1?$TArray@UTReceiveTriggerEvent@@@@UAE@XZ
template TArray<TReceiveTriggerEvent>::~TArray();
// FUNCTION: SHH 0x10270380 ?OnHeapSwitch@?$TArray@UTReceiveTriggerEvent@@@@UAEXXZ
template void TArray<TReceiveTriggerEvent>::OnHeapSwitch();
// FUNCTION: SHH 0x102703c0 ?OnHeapReset@?$TArray@UTReceiveTriggerEvent@@@@UAEXXZ
template void TArray<TReceiveTriggerEvent>::OnHeapReset();
// FUNCTION: SHH 0x102704c0 ??1?$IInstancePtr@UICharacterManager@@@@QAE@XZ
template IInstancePtr<ICharacterManager>::~IInstancePtr();
// FUNCTION: SHH 0x102704d0 ??$Prop_AddInstPtrList@UIAIHint@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$TArray@U?$IInstancePtr@UIAIHint@@@@@@FG@Z
// FUNCTION: SHH 0x10270590 ??$Prop_AddInstPtrList@UIContainmentRegion@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$TArray@U?$IInstancePtr@UIContainmentRegion@@@@@@FG@Z
// FUNCTION: SHH 0x10270650 ??$Prop_AddInstPtrList@UITriggerForceTarget@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$TArray@U?$IInstancePtr@UITriggerForceTarget@@@@@@FG@Z
template TProperty* TScriptDef::Prop_AddInstPtrList<ITriggerForceTarget>(const char*, TArray<IInstancePtr<ITriggerForceTarget> >&, short, unsigned short);
// FUNCTION: SHH 0x10270710 ??$Prop_AddInstPtrList@UIObject@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$TArray@U?$IInstancePtr@UIObject@@@@@@FG@Z
template TProperty* TScriptDef::Prop_AddInstPtrList<IObject>(const char*, TArray<IInstancePtr<IObject> >&, short, unsigned short);
// FUNCTION: SHH 0x102707d0 ??$Prop_AddInstPtr@UICharacterManager@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UICharacterManager@@@@G@Z
template TProperty* TScriptDef::Prop_AddInstPtr<ICharacterManager>(const char*, IInstancePtr<ICharacterManager>&, unsigned short);
// FUNCTION: SHH 0x10270890 ??_E?$TArray@U?$IInstancePtr@UIAIHint@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x102708d0 ??_E?$TArray@U?$IInstancePtr@UICharacter@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10270910 ??_G?$TArray@UTLogEntry@TLogEngine@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10270950 ??_G?$TArray@UTOddsEntry@TOddsEngine@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10270990 ??_E?$TArray@U?$IInstancePtr@UIContainmentRegion@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x102709d0 ??_G?$TArray@U?$IInstancePtr@UITriggerForceTarget@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10270a10 ??_G?$TArray@UTTriggerEvent@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10270a50 ??_G?$TArray@U?$IInstancePtr@UICharacterSpawnLocation@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10270a90 ??_E?$TArray@UTSpawnEngine@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10270ad0 ??_G?$TArray@UTSpawnLocation@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10270b10 ??0TSpawnLocation@@QAE@ABU0@@Z // The compiler-generated aligned spawn-location copy differs in its exception unwind funclet.
// FUNCTION: SHH 0x10270d60 ??_E?$TArray@UTCharacterTemplate@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10270da0 ??_E?$TArray@UTManagedCharacter@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10270de0 ??_E?$TArray@UTReceiveTriggerEvent@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10270e20 ??0TTriggerThrottle@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10270ec0 ??0TPostSpawnSettings@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10271000 ??0?$TArray@U?$IInstancePtr@UIAIHint@@@@@@QAE@ABU0@@Z
template TArray<IInstancePtr<IAIHint> >::TArray(TArray<IInstancePtr<IAIHint> > const&);
// FUNCTION: SHH 0x102710d0 ?At@?$TArray@U?$IInstancePtr@UIAIHint@@@@@@QAEAAU?$IInstancePtr@UIAIHint@@@@H@Z
template IInstancePtr<IAIHint>& TArray<IInstancePtr<IAIHint> >::At(int);
// FUNCTION: SHH 0x102711c0 ?At@?$TArray@U?$IInstancePtr@UICharacter@@@@@@QAEAAU?$IInstancePtr@UICharacter@@@@H@Z
template IInstancePtr<ICharacter>& TArray<IInstancePtr<ICharacter> >::At(int);
// FUNCTION: SHH 0x102712b0 ??0?$TArray@UTLogEntry@TLogEngine@@@@QAE@ABU0@@Z
template TArray<TLogEngine::TLogEntry>::TArray(TArray<TLogEngine::TLogEntry> const&);
// FUNCTION: SHH 0x10271380 ?At@?$TArray@UTLogEntry@TLogEngine@@@@QAEAAUTLogEntry@TLogEngine@@H@Z
template TLogEngine::TLogEntry& TArray<TLogEngine::TLogEntry>::At(int);
// FUNCTION: SHH 0x10271470 ?Expand@?$TArray@UTLogEntry@TLogEngine@@@@AAEXH@Z
template void TArray<TLogEngine::TLogEntry>::Expand(int);
// FUNCTION: SHH 0x10271510 ?MoveToNewBuffer@?$TArray@UTLogEntry@TLogEngine@@@@AAEXXZ
template void TArray<TLogEngine::TLogEntry>::MoveToNewBuffer();
// FUNCTION: SHH 0x10271590 ??$Destroy@PAUTLogEntry@TLogEngine@@@opt@@YAXPAUTLogEntry@TLogEngine@@0@Z
template void opt::Destroy<TLogEngine::TLogEntry*>(TLogEngine::TLogEntry*, TLogEngine::TLogEntry*);
// FUNCTION: SHH 0x102715f0 ?At@?$TArray@UTOddsEntry@TOddsEngine@@@@QAEAAUTOddsEntry@TOddsEngine@@H@Z
template TOddsEngine::TOddsEntry& TArray<TOddsEngine::TOddsEntry>::At(int);
// FUNCTION: SHH 0x102716e0 ?Expand@?$TArray@UTOddsEntry@TOddsEngine@@@@AAEXH@Z
template void TArray<TOddsEngine::TOddsEntry>::Expand(int);
// FUNCTION: SHH 0x10271780 ?MoveToNewBuffer@?$TArray@UTOddsEntry@TOddsEngine@@@@AAEXXZ
template void TArray<TOddsEngine::TOddsEntry>::MoveToNewBuffer();
// FUNCTION: SHH 0x10271860 ??0?$TArray@U?$IInstancePtr@UIContainmentRegion@@@@@@QAE@ABU0@@Z
template TArray<IInstancePtr<IContainmentRegion> >::TArray(TArray<IInstancePtr<IContainmentRegion> > const&);
// FUNCTION: SHH 0x10271930 ?At@?$TArray@U?$IInstancePtr@UIContainmentRegion@@@@@@QAEAAU?$IInstancePtr@UIContainmentRegion@@@@H@Z
template IInstancePtr<IContainmentRegion>& TArray<IInstancePtr<IContainmentRegion> >::At(int);
// FUNCTION: SHH 0x10271a20 ??0?$TArray@U?$IInstancePtr@UITriggerForceTarget@@@@@@QAE@ABU0@@Z
template TArray<IInstancePtr<ITriggerForceTarget> >::TArray(TArray<IInstancePtr<ITriggerForceTarget> > const&);
// FUNCTION: SHH 0x10271af0 ?At@?$TArray@U?$IInstancePtr@UITriggerForceTarget@@@@@@QAEAAU?$IInstancePtr@UITriggerForceTarget@@@@H@Z
template IInstancePtr<ITriggerForceTarget>& TArray<IInstancePtr<ITriggerForceTarget> >::At(int);
// FUNCTION: SHH 0x10271be0 ??0?$TArray@UTTriggerEvent@@@@QAE@ABU0@@Z
template TArray<TTriggerEvent>::TArray(TArray<TTriggerEvent> const&);
// FUNCTION: SHH 0x10271cb0 ?At@?$TArray@UTTriggerEvent@@@@QAEAAUTTriggerEvent@@H@Z
template TTriggerEvent& TArray<TTriggerEvent>::At(int);
// FUNCTION: SHH 0x10271da0 ?At@?$TArray@U?$IInstancePtr@UICharacterSpawnLocation@@@@@@QAEAAU?$IInstancePtr@UICharacterSpawnLocation@@@@H@Z
template IInstancePtr<ICharacterSpawnLocation>& TArray<IInstancePtr<ICharacterSpawnLocation> >::At(int);
// FUNCTION: SHH 0x10271e90 ?At@?$TArray@UTSpawnEngine@@@@QAEAAUTSpawnEngine@@H@Z
template TSpawnEngine& TArray<TSpawnEngine>::At(int);
// FUNCTION: SHH 0x10271f90 ??$Destroy@PAUTSpawnEngine@@@opt@@YAXPAUTSpawnEngine@@0@Z
template void opt::Destroy<TSpawnEngine*>(TSpawnEngine*, TSpawnEngine*);
// FUNCTION: SHH 0x10271ff0 ?At@?$TArray@UTSpawnLocation@@@@QAEAAUTSpawnLocation@@H@Z
template TSpawnLocation& TArray<TSpawnLocation>::At(int);
// FUNCTION: SHH 0x102720f0 ?Expand@?$TArray@UTSpawnLocation@@@@AAEXH@Z
template void TArray<TSpawnLocation>::Expand(int);
// FUNCTION: SHH 0x10272190 ?MoveToNewBuffer@?$TArray@UTSpawnLocation@@@@AAEXXZ // The aligned spawn-location element move needs the original inline copy stack allocation.
template void TArray<TSpawnLocation>::MoveToNewBuffer();
// FUNCTION: SHH 0x10272210 ??$Destroy@PAUTSpawnLocation@@@opt@@YAXPAUTSpawnLocation@@0@Z
template void opt::Destroy<TSpawnLocation*>(TSpawnLocation*, TSpawnLocation*);
// FUNCTION: SHH 0x10272270 ?At@?$TArray@UTCharacterTemplate@@@@QAEAAUTCharacterTemplate@@H@Z
template TCharacterTemplate& TArray<TCharacterTemplate>::At(int);
// FUNCTION: SHH 0x10272370 ??$Destroy@PAUTCharacterTemplate@@@opt@@YAXPAUTCharacterTemplate@@0@Z
template void opt::Destroy<TCharacterTemplate*>(TCharacterTemplate*, TCharacterTemplate*);
// FUNCTION: SHH 0x102723d0 ?At@?$TArray@UTManagedCharacter@@@@QAEAAUTManagedCharacter@@H@Z
template TManagedCharacter& TArray<TManagedCharacter>::At(int);
// FUNCTION: SHH 0x102724c0 ?Erase@?$TArray@UTManagedCharacter@@@@QAEXPAUTManagedCharacter@@0@Z
template void TArray<TManagedCharacter>::Erase(TManagedCharacter*, TManagedCharacter*);
// FUNCTION: SHH 0x102725e0 ??4TManagedCharacter@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10272650 ?Expand@?$TArray@UTManagedCharacter@@@@AAEXH@Z
template void TArray<TManagedCharacter>::Expand(int);
// FUNCTION: SHH 0x102726f0 ?MoveToNewBuffer@?$TArray@UTManagedCharacter@@@@AAEXXZ
template void TArray<TManagedCharacter>::MoveToNewBuffer();
// FUNCTION: SHH 0x10272770 ?At@?$TArray@UTReceiveTriggerEvent@@@@QAEAAUTReceiveTriggerEvent@@H@Z
template TReceiveTriggerEvent& TArray<TReceiveTriggerEvent>::At(int);
// FUNCTION: SHH 0x10272860 ??$Prop_AddGrpList__@UTTriggerEvent@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTTriggerEvent@@@@FG0H@Z
// FUNCTION: SHH 0x10272b80 ??$Prop_AddGrpList__@UTCharacterTemplate@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTCharacterTemplate@@@@FG0H@Z
// FUNCTION: SHH 0x10272ea0 ??$Prop_AddGrpList__@UTSpawnEngine@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTSpawnEngine@@@@FG0H@Z
// FUNCTION: SHH 0x102731c0 ??$Prop_AddGrpList__@UTReceiveTriggerEvent@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTReceiveTriggerEvent@@@@FG0H@Z
// FUNCTION: SHH 0x102734e0 ??$Prop_AddGrpList__@UTSpawnLocation@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTSpawnLocation@@@@FG0H@Z
// FUNCTION: SHH 0x102738a0 ??1?$TProperty_GroupList@UTTriggerEvent@@@@UAE@XZ
template TProperty_GroupList<TTriggerEvent>::~TProperty_GroupList();
// FUNCTION: SHH 0x102738c0 ??1?$TProperty_GroupList@UTCharacterTemplate@@@@UAE@XZ
template TProperty_GroupList<TCharacterTemplate>::~TProperty_GroupList();
// FUNCTION: SHH 0x102738e0 ??1?$TProperty_GroupList@UTSpawnEngine@@@@UAE@XZ
template TProperty_GroupList<TSpawnEngine>::~TProperty_GroupList();
// FUNCTION: SHH 0x10273900 ??1?$TProperty_GroupList@UTReceiveTriggerEvent@@@@UAE@XZ
template TProperty_GroupList<TReceiveTriggerEvent>::~TProperty_GroupList();
// FUNCTION: SHH 0x10273920 ??1?$TProperty_GroupList@UTSpawnLocation@@@@UAE@XZ
template TProperty_GroupList<TSpawnLocation>::~TProperty_GroupList();
// FUNCTION: SHH 0x10273940 ?GetTypeInfo@?$TProperty_GroupList@UTTriggerEvent@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TTriggerEvent>::GetTypeInfo()const ;
// FUNCTION: SHH 0x10273970 ?IsTypeOf@?$TProperty_GroupList@UTTriggerEvent@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TTriggerEvent>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x102739f0 ?GetParentTypeInfo@?$TProperty_GroupList@UTTriggerEvent@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TTriggerEvent>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x10273a20 ?GetTypeName@?$TProperty_GroupList@UTTriggerEvent@@@@UAEPBDXZ
template char const* TProperty_GroupList<TTriggerEvent>::GetTypeName();
// FUNCTION: SHH 0x10273a40 ?NewProperty@?$TProperty_GroupList@UTTriggerEvent@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TTriggerEvent>::NewProperty()const ;
// FUNCTION: SHH 0x10273b20 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTTriggerEvent@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TTriggerEvent>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x10273b50 ?GetValue@?$TProperty_GroupList@UTTriggerEvent@@@@UBEPAUTTriggerEvent@@QAXF@Z
template TTriggerEvent* TProperty_GroupList<TTriggerEvent>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x10273bf0 ?SetValue@?$TProperty_GroupList@UTTriggerEvent@@@@UAEXPAXABQAUTTriggerEvent@@F@Z
template void TProperty_GroupList<TTriggerEvent>::SetValue(void*, TTriggerEvent* const&, short);
// FUNCTION: SHH 0x10273d10 ?SerializeList@?$TProperty_GroupList@UTTriggerEvent@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TTriggerEvent>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x10273e30 ?SerializeItem@?$TProperty_GroupList@UTTriggerEvent@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TTriggerEvent>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10273e90 ?ConstrainItem@?$TProperty_GroupList@UTTriggerEvent@@@@MAEXPAXF@Z
template void TProperty_GroupList<TTriggerEvent>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x10273ed0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTriggerEvent@@@@UTTriggerEvent@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TTriggerEvent>, TTriggerEvent, TProperty_GroupInterface, TTriggerEvent*>::NewProperty()const ;
// FUNCTION: SHH 0x10273f80 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTriggerEvent@@@@UTTriggerEvent@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TTriggerEvent>, TTriggerEvent, TProperty_GroupInterface, TTriggerEvent*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10274030 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTriggerEvent@@@@UTTriggerEvent@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TTriggerEvent>, TTriggerEvent, TProperty_GroupInterface, TTriggerEvent*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10274070 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTriggerEvent@@@@UTTriggerEvent@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TTriggerEvent>, TTriggerEvent, TProperty_GroupInterface, TTriggerEvent*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x102740b0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTriggerEvent@@@@UTTriggerEvent@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TTriggerEvent>, TTriggerEvent, TProperty_GroupInterface, TTriggerEvent*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10274110 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTriggerEvent@@@@UTTriggerEvent@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TTriggerEvent>, TTriggerEvent, TProperty_GroupInterface, TTriggerEvent*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10274190 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTriggerEvent@@@@UTTriggerEvent@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TTriggerEvent>, TTriggerEvent, TProperty_GroupInterface, TTriggerEvent*>::Constrain(void*, short);
// FUNCTION: SHH 0x10274240 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTriggerEvent@@@@UTTriggerEvent@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTTriggerEvent@@@@QAX@Z
template TArray<TTriggerEvent>& TPropertyTemplateBase<TProperty_GroupList<TTriggerEvent>, TTriggerEvent, TProperty_GroupInterface, TTriggerEvent*>::GetList(void* const)const ;
// FUNCTION: SHH 0x102742a0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTriggerEvent@@@@UTTriggerEvent@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTTriggerEvent@@QAXF@Z
template TTriggerEvent& TPropertyTemplateBase<TProperty_GroupList<TTriggerEvent>, TTriggerEvent, TProperty_GroupInterface, TTriggerEvent*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x10274360 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTriggerEvent@@@@UTTriggerEvent@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TTriggerEvent>, TTriggerEvent, TProperty_GroupInterface, TTriggerEvent*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x102743e0 ?GetTypeInfo@?$TProperty_GroupList@UTCharacterTemplate@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TCharacterTemplate>::GetTypeInfo()const ;
// FUNCTION: SHH 0x10274410 ?IsTypeOf@?$TProperty_GroupList@UTCharacterTemplate@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TCharacterTemplate>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x10274490 ?GetParentTypeInfo@?$TProperty_GroupList@UTCharacterTemplate@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TCharacterTemplate>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x102744c0 ?GetTypeName@?$TProperty_GroupList@UTCharacterTemplate@@@@UAEPBDXZ
template char const* TProperty_GroupList<TCharacterTemplate>::GetTypeName();
// FUNCTION: SHH 0x102744e0 ?NewProperty@?$TProperty_GroupList@UTCharacterTemplate@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TCharacterTemplate>::NewProperty()const ;
// FUNCTION: SHH 0x102745c0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTCharacterTemplate@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TCharacterTemplate>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x102745f0 ?GetValue@?$TProperty_GroupList@UTCharacterTemplate@@@@UBEPAUTCharacterTemplate@@QAXF@Z
template TCharacterTemplate* TProperty_GroupList<TCharacterTemplate>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x10274690 ?SetValue@?$TProperty_GroupList@UTCharacterTemplate@@@@UAEXPAXABQAUTCharacterTemplate@@F@Z
template void TProperty_GroupList<TCharacterTemplate>::SetValue(void*, TCharacterTemplate* const&, short);
// FUNCTION: SHH 0x102747c0 ?SerializeList@?$TProperty_GroupList@UTCharacterTemplate@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TCharacterTemplate>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x10274920 ?SerializeItem@?$TProperty_GroupList@UTCharacterTemplate@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TCharacterTemplate>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10274980 ?ConstrainItem@?$TProperty_GroupList@UTCharacterTemplate@@@@MAEXPAXF@Z
template void TProperty_GroupList<TCharacterTemplate>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x102749c0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCharacterTemplate@@@@UTCharacterTemplate@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TCharacterTemplate>, TCharacterTemplate, TProperty_GroupInterface, TCharacterTemplate*>::NewProperty()const ;
// FUNCTION: SHH 0x10274a70 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCharacterTemplate@@@@UTCharacterTemplate@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TCharacterTemplate>, TCharacterTemplate, TProperty_GroupInterface, TCharacterTemplate*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10274b60 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCharacterTemplate@@@@UTCharacterTemplate@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TCharacterTemplate>, TCharacterTemplate, TProperty_GroupInterface, TCharacterTemplate*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10274ba0 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCharacterTemplate@@@@UTCharacterTemplate@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TCharacterTemplate>, TCharacterTemplate, TProperty_GroupInterface, TCharacterTemplate*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x10274be0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCharacterTemplate@@@@UTCharacterTemplate@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TCharacterTemplate>, TCharacterTemplate, TProperty_GroupInterface, TCharacterTemplate*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10274c40 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCharacterTemplate@@@@UTCharacterTemplate@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TCharacterTemplate>, TCharacterTemplate, TProperty_GroupInterface, TCharacterTemplate*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10274cc0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCharacterTemplate@@@@UTCharacterTemplate@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TCharacterTemplate>, TCharacterTemplate, TProperty_GroupInterface, TCharacterTemplate*>::Constrain(void*, short);
// FUNCTION: SHH 0x10274d70 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCharacterTemplate@@@@UTCharacterTemplate@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTCharacterTemplate@@@@QAX@Z
template TArray<TCharacterTemplate>& TPropertyTemplateBase<TProperty_GroupList<TCharacterTemplate>, TCharacterTemplate, TProperty_GroupInterface, TCharacterTemplate*>::GetList(void* const)const ;
// FUNCTION: SHH 0x10274dd0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCharacterTemplate@@@@UTCharacterTemplate@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTCharacterTemplate@@QAXF@Z
template TCharacterTemplate& TPropertyTemplateBase<TProperty_GroupList<TCharacterTemplate>, TCharacterTemplate, TProperty_GroupInterface, TCharacterTemplate*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x10274e90 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCharacterTemplate@@@@UTCharacterTemplate@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TCharacterTemplate>, TCharacterTemplate, TProperty_GroupInterface, TCharacterTemplate*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x10274f10 ?GetTypeInfo@?$TProperty_GroupList@UTSpawnEngine@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TSpawnEngine>::GetTypeInfo()const ;
// FUNCTION: SHH 0x10274f40 ?IsTypeOf@?$TProperty_GroupList@UTSpawnEngine@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TSpawnEngine>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x10274fc0 ?GetParentTypeInfo@?$TProperty_GroupList@UTSpawnEngine@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TSpawnEngine>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x10274ff0 ?GetTypeName@?$TProperty_GroupList@UTSpawnEngine@@@@UAEPBDXZ
template char const* TProperty_GroupList<TSpawnEngine>::GetTypeName();
// FUNCTION: SHH 0x10275010 ?NewProperty@?$TProperty_GroupList@UTSpawnEngine@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TSpawnEngine>::NewProperty()const ;
// FUNCTION: SHH 0x102750f0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTSpawnEngine@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TSpawnEngine>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x10275120 ?GetValue@?$TProperty_GroupList@UTSpawnEngine@@@@UBEPAUTSpawnEngine@@QAXF@Z
template TSpawnEngine* TProperty_GroupList<TSpawnEngine>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x102751c0 ?SetValue@?$TProperty_GroupList@UTSpawnEngine@@@@UAEXPAXABQAUTSpawnEngine@@F@Z
template void TProperty_GroupList<TSpawnEngine>::SetValue(void*, TSpawnEngine* const&, short);
// FUNCTION: SHH 0x102752f0 ?SerializeList@?$TProperty_GroupList@UTSpawnEngine@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TSpawnEngine>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x10275450 ?SerializeItem@?$TProperty_GroupList@UTSpawnEngine@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TSpawnEngine>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x102754b0 ?ConstrainItem@?$TProperty_GroupList@UTSpawnEngine@@@@MAEXPAXF@Z
template void TProperty_GroupList<TSpawnEngine>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x102754f0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSpawnEngine@@@@UTSpawnEngine@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TSpawnEngine>, TSpawnEngine, TProperty_GroupInterface, TSpawnEngine*>::NewProperty()const ;
// FUNCTION: SHH 0x102755a0 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSpawnEngine@@@@UTSpawnEngine@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TSpawnEngine>, TSpawnEngine, TProperty_GroupInterface, TSpawnEngine*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10275690 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSpawnEngine@@@@UTSpawnEngine@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TSpawnEngine>, TSpawnEngine, TProperty_GroupInterface, TSpawnEngine*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x102756d0 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSpawnEngine@@@@UTSpawnEngine@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TSpawnEngine>, TSpawnEngine, TProperty_GroupInterface, TSpawnEngine*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x10275710 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSpawnEngine@@@@UTSpawnEngine@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TSpawnEngine>, TSpawnEngine, TProperty_GroupInterface, TSpawnEngine*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10275770 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSpawnEngine@@@@UTSpawnEngine@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TSpawnEngine>, TSpawnEngine, TProperty_GroupInterface, TSpawnEngine*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x102757f0 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSpawnEngine@@@@UTSpawnEngine@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TSpawnEngine>, TSpawnEngine, TProperty_GroupInterface, TSpawnEngine*>::Constrain(void*, short);
// FUNCTION: SHH 0x102758a0 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSpawnEngine@@@@UTSpawnEngine@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTSpawnEngine@@@@QAX@Z
template TArray<TSpawnEngine>& TPropertyTemplateBase<TProperty_GroupList<TSpawnEngine>, TSpawnEngine, TProperty_GroupInterface, TSpawnEngine*>::GetList(void* const)const ;
// FUNCTION: SHH 0x10275900 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSpawnEngine@@@@UTSpawnEngine@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTSpawnEngine@@QAXF@Z
template TSpawnEngine& TPropertyTemplateBase<TProperty_GroupList<TSpawnEngine>, TSpawnEngine, TProperty_GroupInterface, TSpawnEngine*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x102759c0 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSpawnEngine@@@@UTSpawnEngine@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TSpawnEngine>, TSpawnEngine, TProperty_GroupInterface, TSpawnEngine*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x10275a40 ?GetTypeInfo@?$TProperty_GroupList@UTReceiveTriggerEvent@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TReceiveTriggerEvent>::GetTypeInfo()const ;
// FUNCTION: SHH 0x10275a70 ?IsTypeOf@?$TProperty_GroupList@UTReceiveTriggerEvent@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TReceiveTriggerEvent>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x10275af0 ?GetParentTypeInfo@?$TProperty_GroupList@UTReceiveTriggerEvent@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TReceiveTriggerEvent>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x10275b20 ?GetTypeName@?$TProperty_GroupList@UTReceiveTriggerEvent@@@@UAEPBDXZ
template char const* TProperty_GroupList<TReceiveTriggerEvent>::GetTypeName();
// FUNCTION: SHH 0x10275b40 ?NewProperty@?$TProperty_GroupList@UTReceiveTriggerEvent@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TReceiveTriggerEvent>::NewProperty()const ;
// FUNCTION: SHH 0x10275c20 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTReceiveTriggerEvent@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TReceiveTriggerEvent>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x10275c50 ?GetValue@?$TProperty_GroupList@UTReceiveTriggerEvent@@@@UBEPAUTReceiveTriggerEvent@@QAXF@Z
template TReceiveTriggerEvent* TProperty_GroupList<TReceiveTriggerEvent>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x10275cf0 ?SetValue@?$TProperty_GroupList@UTReceiveTriggerEvent@@@@UAEXPAXABQAUTReceiveTriggerEvent@@F@Z
template void TProperty_GroupList<TReceiveTriggerEvent>::SetValue(void*, TReceiveTriggerEvent* const&, short);
// FUNCTION: SHH 0x10275e10 ?SerializeList@?$TProperty_GroupList@UTReceiveTriggerEvent@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TReceiveTriggerEvent>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x10275f30 ?SerializeItem@?$TProperty_GroupList@UTReceiveTriggerEvent@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TReceiveTriggerEvent>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10275f90 ?ConstrainItem@?$TProperty_GroupList@UTReceiveTriggerEvent@@@@MAEXPAXF@Z
template void TProperty_GroupList<TReceiveTriggerEvent>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x10275fd0 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTReceiveTriggerEvent@@@@UTReceiveTriggerEvent@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TReceiveTriggerEvent>, TReceiveTriggerEvent, TProperty_GroupInterface, TReceiveTriggerEvent*>::NewProperty()const ;
// FUNCTION: SHH 0x10276080 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTReceiveTriggerEvent@@@@UTReceiveTriggerEvent@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TReceiveTriggerEvent>, TReceiveTriggerEvent, TProperty_GroupInterface, TReceiveTriggerEvent*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10276130 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTReceiveTriggerEvent@@@@UTReceiveTriggerEvent@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TReceiveTriggerEvent>, TReceiveTriggerEvent, TProperty_GroupInterface, TReceiveTriggerEvent*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10276170 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTReceiveTriggerEvent@@@@UTReceiveTriggerEvent@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TReceiveTriggerEvent>, TReceiveTriggerEvent, TProperty_GroupInterface, TReceiveTriggerEvent*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x102761b0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTReceiveTriggerEvent@@@@UTReceiveTriggerEvent@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TReceiveTriggerEvent>, TReceiveTriggerEvent, TProperty_GroupInterface, TReceiveTriggerEvent*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10276210 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTReceiveTriggerEvent@@@@UTReceiveTriggerEvent@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TReceiveTriggerEvent>, TReceiveTriggerEvent, TProperty_GroupInterface, TReceiveTriggerEvent*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10276290 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTReceiveTriggerEvent@@@@UTReceiveTriggerEvent@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TReceiveTriggerEvent>, TReceiveTriggerEvent, TProperty_GroupInterface, TReceiveTriggerEvent*>::Constrain(void*, short);
// FUNCTION: SHH 0x10276340 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTReceiveTriggerEvent@@@@UTReceiveTriggerEvent@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTReceiveTriggerEvent@@@@QAX@Z
template TArray<TReceiveTriggerEvent>& TPropertyTemplateBase<TProperty_GroupList<TReceiveTriggerEvent>, TReceiveTriggerEvent, TProperty_GroupInterface, TReceiveTriggerEvent*>::GetList(void* const)const ;
// FUNCTION: SHH 0x102763a0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTReceiveTriggerEvent@@@@UTReceiveTriggerEvent@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTReceiveTriggerEvent@@QAXF@Z
template TReceiveTriggerEvent& TPropertyTemplateBase<TProperty_GroupList<TReceiveTriggerEvent>, TReceiveTriggerEvent, TProperty_GroupInterface, TReceiveTriggerEvent*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x10276460 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTReceiveTriggerEvent@@@@UTReceiveTriggerEvent@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TReceiveTriggerEvent>, TReceiveTriggerEvent, TProperty_GroupInterface, TReceiveTriggerEvent*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x102764e0 ?GetTypeInfo@?$TProperty_GroupList@UTSpawnLocation@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TSpawnLocation>::GetTypeInfo()const ;
// FUNCTION: SHH 0x10276510 ?IsTypeOf@?$TProperty_GroupList@UTSpawnLocation@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<TSpawnLocation>::IsTypeOf(TTypeInfoPrim)const ;
// FUNCTION: SHH 0x10276590 ?GetParentTypeInfo@?$TProperty_GroupList@UTSpawnLocation@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<TSpawnLocation>::GetParentTypeInfo()const ;
// FUNCTION: SHH 0x102765c0 ?GetTypeName@?$TProperty_GroupList@UTSpawnLocation@@@@UAEPBDXZ
template char const* TProperty_GroupList<TSpawnLocation>::GetTypeName();
// FUNCTION: SHH 0x102765e0 ?NewProperty@?$TProperty_GroupList@UTSpawnLocation@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<TSpawnLocation>::NewProperty()const ;
// FUNCTION: SHH 0x102766c0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTSpawnLocation@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<TSpawnLocation>::GetPropertyDataPtrForItem(void* const, short)const ;
// FUNCTION: SHH 0x102766f0 ?GetValue@?$TProperty_GroupList@UTSpawnLocation@@@@UBEPAUTSpawnLocation@@QAXF@Z
template TSpawnLocation* TProperty_GroupList<TSpawnLocation>::GetValue(void* const, short)const ;
// FUNCTION: SHH 0x10276790 ?SetValue@?$TProperty_GroupList@UTSpawnLocation@@@@UAEXPAXABQAUTSpawnLocation@@F@Z
template void TProperty_GroupList<TSpawnLocation>::SetValue(void*, TSpawnLocation* const&, short);
// FUNCTION: SHH 0x102768d0 ?SerializeList@?$TProperty_GroupList@UTSpawnLocation@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<TSpawnLocation>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x10276a60 ?SerializeItem@?$TProperty_GroupList@UTSpawnLocation@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<TSpawnLocation>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10276ac0 ?ConstrainItem@?$TProperty_GroupList@UTSpawnLocation@@@@MAEXPAXF@Z
template void TProperty_GroupList<TSpawnLocation>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x10276b00 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSpawnLocation@@@@UTSpawnLocation@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<TSpawnLocation>, TSpawnLocation, TProperty_GroupInterface, TSpawnLocation*>::NewProperty()const ;
// FUNCTION: SHH 0x10276bb0 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSpawnLocation@@@@UTSpawnLocation@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<TSpawnLocation>, TSpawnLocation, TProperty_GroupInterface, TSpawnLocation*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x10276cb0 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSpawnLocation@@@@UTSpawnLocation@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TSpawnLocation>, TSpawnLocation, TProperty_GroupInterface, TSpawnLocation*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x10276cf0 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSpawnLocation@@@@UTSpawnLocation@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<TSpawnLocation>, TSpawnLocation, TProperty_GroupInterface, TSpawnLocation*>::GetListLength(void* const)const ;
// FUNCTION: SHH 0x10276d30 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSpawnLocation@@@@UTSpawnLocation@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TSpawnLocation>, TSpawnLocation, TProperty_GroupInterface, TSpawnLocation*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x10276d90 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSpawnLocation@@@@UTSpawnLocation@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<TSpawnLocation>, TSpawnLocation, TProperty_GroupInterface, TSpawnLocation*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x10276e10 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSpawnLocation@@@@UTSpawnLocation@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<TSpawnLocation>, TSpawnLocation, TProperty_GroupInterface, TSpawnLocation*>::Constrain(void*, short);
// FUNCTION: SHH 0x10276ec0 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSpawnLocation@@@@UTSpawnLocation@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTSpawnLocation@@@@QAX@Z
template TArray<TSpawnLocation>& TPropertyTemplateBase<TProperty_GroupList<TSpawnLocation>, TSpawnLocation, TProperty_GroupInterface, TSpawnLocation*>::GetList(void* const)const ;
// FUNCTION: SHH 0x10276f20 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSpawnLocation@@@@UTSpawnLocation@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTSpawnLocation@@QAXF@Z
template TSpawnLocation& TPropertyTemplateBase<TProperty_GroupList<TSpawnLocation>, TSpawnLocation, TProperty_GroupInterface, TSpawnLocation*>::GetData(void* const, short)const ;
// FUNCTION: SHH 0x10276fe0 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSpawnLocation@@@@UTSpawnLocation@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<TSpawnLocation>, TSpawnLocation, TProperty_GroupInterface, TSpawnLocation*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x10277060 ??_E?$TProperty_GroupList@UTTriggerEvent@@@@UAEPAXI@Z
// FUNCTION: SHH 0x102770a0 ??_G?$TProperty_GroupList@UTCharacterTemplate@@@@UAEPAXI@Z
// FUNCTION: SHH 0x102770e0 ??4TCharacterTemplate@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10277240 ??_E?$TProperty_GroupList@UTSpawnEngine@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10277280 ??4TSpawnEngine@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x102775a0 ??_E?$TProperty_GroupList@UTReceiveTriggerEvent@@@@UAEPAXI@Z
// FUNCTION: SHH 0x102775e0 ??_G?$TProperty_GroupList@UTSpawnLocation@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10277620 ??4TSpawnLocation@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10277800 ??4TTriggerThrottle@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x102778a0 ??4TPostSpawnSettings@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x10277990 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTTriggerEvent@@@@UTTriggerEvent@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x102779d0 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTCharacterTemplate@@@@UTCharacterTemplate@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x10277a10 ??_E?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSpawnEngine@@@@UTSpawnEngine@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x10277a50 ??_E?$TPropertyTemplateBase@U?$TProperty_GroupList@UTReceiveTriggerEvent@@@@UTReceiveTriggerEvent@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x10277a90 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSpawnLocation@@@@UTSpawnLocation@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x10277ad0 ??4?$TArray@H@@QAEAAU0@ABU0@@Z
template TArray<int>& TArray<int>::operator=(TArray<int> const&);
// FUNCTION: SHH 0x10277bb0 ??4?$TArray@U?$IInstancePtr@UIAIHint@@@@@@QAEAAU0@ABU0@@Z
template TArray<IInstancePtr<IAIHint> >& TArray<IInstancePtr<IAIHint> >::operator=(TArray<IInstancePtr<IAIHint> > const&);
// FUNCTION: SHH 0x10277c90 ?Add@?$TArray@U?$IInstancePtr@UIAIHint@@@@@@QAEXABU1@@Z
template void TArray<IInstancePtr<IAIHint> >::Add(TArray<IInstancePtr<IAIHint> > const&);
// FUNCTION: SHH 0x10277d20 ??4?$TArray@U?$IInstancePtr@UICharacter@@@@@@QAEAAU0@ABU0@@Z
template TArray<IInstancePtr<ICharacter> >& TArray<IInstancePtr<ICharacter> >::operator=(TArray<IInstancePtr<ICharacter> > const&);
// FUNCTION: SHH 0x10277e00 ??4?$TArray@UTLogEntry@TLogEngine@@@@QAEAAU0@ABU0@@Z
template TArray<TLogEngine::TLogEntry>& TArray<TLogEngine::TLogEntry>::operator=(TArray<TLogEngine::TLogEntry> const&);
// FUNCTION: SHH 0x10277ee0 ?Add@?$TArray@UTLogEntry@TLogEngine@@@@QAEXABU1@@Z
template void TArray<TLogEngine::TLogEntry>::Add(TArray<TLogEngine::TLogEntry> const&);
// FUNCTION: SHH 0x10277f70 ?SetAllocLength@?$TArray@UTLogEntry@TLogEngine@@@@QAEXH@Z
template void TArray<TLogEngine::TLogEntry>::SetAllocLength(int);
// FUNCTION: SHH 0x102780e0 ?Allocate@?$TArray@UTLogEntry@TLogEngine@@@@CAPAUTLogEntry@TLogEngine@@H@Z
template TLogEngine::TLogEntry* TArray<TLogEngine::TLogEntry>::Allocate(int);
// FUNCTION: SHH 0x10278130 ??$UninitializedCopy@PAUTLogEntry@TLogEngine@@PAU12@@opt@@YAXPAUTLogEntry@TLogEngine@@00@Z
template void opt::UninitializedCopy<TLogEngine::TLogEntry*, TLogEngine::TLogEntry*>(TLogEngine::TLogEntry*, TLogEngine::TLogEntry*, TLogEngine::TLogEntry*);
// FUNCTION: SHH 0x10278200 ??4?$TArray@UTOddsEntry@TOddsEngine@@@@QAEAAU0@ABU0@@Z
template TArray<TOddsEngine::TOddsEntry>& TArray<TOddsEngine::TOddsEntry>::operator=(TArray<TOddsEngine::TOddsEntry> const&);
// FUNCTION: SHH 0x102782e0 ?SetAllocLength@?$TArray@UTOddsEntry@TOddsEngine@@@@QAEXH@Z
template void TArray<TOddsEngine::TOddsEntry>::SetAllocLength(int);
// FUNCTION: SHH 0x10278510 ?Allocate@?$TArray@UTOddsEntry@TOddsEngine@@@@CAPAUTOddsEntry@TOddsEngine@@H@Z
template TOddsEngine::TOddsEntry* TArray<TOddsEngine::TOddsEntry>::Allocate(int);
// FUNCTION: SHH 0x10278560 ??4?$TArray@U?$IInstancePtr@UIContainmentRegion@@@@@@QAEAAU0@ABU0@@Z
template TArray<IInstancePtr<IContainmentRegion> >& TArray<IInstancePtr<IContainmentRegion> >::operator=(TArray<IInstancePtr<IContainmentRegion> > const&);
// FUNCTION: SHH 0x10278640 ?Add@?$TArray@U?$IInstancePtr@UIContainmentRegion@@@@@@QAEXABU1@@Z
template void TArray<IInstancePtr<IContainmentRegion> >::Add(TArray<IInstancePtr<IContainmentRegion> > const&);
// FUNCTION: SHH 0x102786d0 ??4?$TArray@U?$IInstancePtr@UITriggerForceTarget@@@@@@QAEAAU0@ABU0@@Z
template TArray<IInstancePtr<ITriggerForceTarget> >& TArray<IInstancePtr<ITriggerForceTarget> >::operator=(TArray<IInstancePtr<ITriggerForceTarget> > const&);
// FUNCTION: SHH 0x102787b0 ?Add@?$TArray@U?$IInstancePtr@UITriggerForceTarget@@@@@@QAEXABU1@@Z
template void TArray<IInstancePtr<ITriggerForceTarget> >::Add(TArray<IInstancePtr<ITriggerForceTarget> > const&);
// FUNCTION: SHH 0x10278840 ??4?$TArray@UTTriggerEvent@@@@QAEAAU0@ABU0@@Z
template TArray<TTriggerEvent>& TArray<TTriggerEvent>::operator=(TArray<TTriggerEvent> const&);
// FUNCTION: SHH 0x10278920 ?SetLength@?$TArray@UTTriggerEvent@@@@QAEXHABUTTriggerEvent@@@Z
template void TArray<TTriggerEvent>::SetLength(int, TTriggerEvent const&);
// FUNCTION: SHH 0x10278a70 ?Add@?$TArray@UTTriggerEvent@@@@QAEXABU1@@Z
template void TArray<TTriggerEvent>::Add(TArray<TTriggerEvent> const&);
// FUNCTION: SHH 0x10278b00 ?Add@?$TArray@UTTriggerEvent@@@@QAEHABUTTriggerEvent@@@Z
template int TArray<TTriggerEvent>::Add(TTriggerEvent const&);
// FUNCTION: SHH 0x10278d40 ?Remove@?$TArray@UTTriggerEvent@@@@QAE_NH@Z
template bool TArray<TTriggerEvent>::Remove(int);
// FUNCTION: SHH 0x10278db0 ??4?$TArray@U?$IInstancePtr@UICharacterSpawnLocation@@@@@@QAEAAU0@ABU0@@Z
template TArray<IInstancePtr<ICharacterSpawnLocation> >& TArray<IInstancePtr<ICharacterSpawnLocation> >::operator=(TArray<IInstancePtr<ICharacterSpawnLocation> > const&);
// FUNCTION: SHH 0x10278e90 ?SetLength@?$TArray@UTSpawnEngine@@@@QAEXHABUTSpawnEngine@@@Z
template void TArray<TSpawnEngine>::SetLength(int, TSpawnEngine const&);
// FUNCTION: SHH 0x10278fe0 ?Add@?$TArray@UTSpawnEngine@@@@QAEHABUTSpawnEngine@@@Z
template int TArray<TSpawnEngine>::Add(TSpawnEngine const&);
// FUNCTION: SHH 0x10279250 ?Remove@?$TArray@UTSpawnEngine@@@@QAE_NH@Z
template bool TArray<TSpawnEngine>::Remove(int);
// FUNCTION: SHH 0x102792c0 ?SetLength@?$TArray@UTSpawnLocation@@@@QAEXHABUTSpawnLocation@@@Z // The aligned spawn-location fill has a differing exception unwind funclet.
template void TArray<TSpawnLocation>::SetLength(int, TSpawnLocation const&);
// FUNCTION: SHH 0x10279410 ?Remove@?$TArray@UTSpawnLocation@@@@QAE_NH@Z
template bool TArray<TSpawnLocation>::Remove(int);
// FUNCTION: SHH 0x10279480 ?SetAllocLength@?$TArray@UTSpawnLocation@@@@QAEXH@Z
template void TArray<TSpawnLocation>::SetAllocLength(int);
// FUNCTION: SHH 0x10279600 ?Allocate@?$TArray@UTSpawnLocation@@@@CAPAUTSpawnLocation@@H@Z
template TSpawnLocation* TArray<TSpawnLocation>::Allocate(int);
// FUNCTION: SHH 0x10279650 ??$UninitializedCopy@PAUTSpawnLocation@@PAU1@@opt@@YAXPAUTSpawnLocation@@00@Z // The aligned spawn-location copy loop has a differing exception unwind funclet.
template void opt::UninitializedCopy<TSpawnLocation*, TSpawnLocation*>(TSpawnLocation*, TSpawnLocation*, TSpawnLocation*);
// FUNCTION: SHH 0x10279720 ?SetLength@?$TArray@UTCharacterTemplate@@@@QAEXHABUTCharacterTemplate@@@Z
template void TArray<TCharacterTemplate>::SetLength(int, TCharacterTemplate const&);
// FUNCTION: SHH 0x10279870 ?Add@?$TArray@UTCharacterTemplate@@@@QAEHABUTCharacterTemplate@@@Z
template int TArray<TCharacterTemplate>::Add(TCharacterTemplate const&);
// FUNCTION: SHH 0x10279ae0 ?Remove@?$TArray@UTCharacterTemplate@@@@QAE_NH@Z
template bool TArray<TCharacterTemplate>::Remove(int);
// FUNCTION: SHH 0x10279b50 ?SetAllocLength@?$TArray@UTManagedCharacter@@@@QAEXH@Z
template void TArray<TManagedCharacter>::SetAllocLength(int);
// FUNCTION: SHH 0x10279cb0 ?Allocate@?$TArray@UTManagedCharacter@@@@CAPAUTManagedCharacter@@H@Z
template TManagedCharacter* TArray<TManagedCharacter>::Allocate(int);
// FUNCTION: SHH 0x10279d00 ??$UninitializedCopy@PAUTManagedCharacter@@PAU1@@opt@@YAXPAUTManagedCharacter@@00@Z
template void opt::UninitializedCopy<TManagedCharacter*, TManagedCharacter*>(TManagedCharacter*, TManagedCharacter*, TManagedCharacter*);
// FUNCTION: SHH 0x10279dc0 ??0TManagedCharacter@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10279e30 ?SetLength@?$TArray@UTReceiveTriggerEvent@@@@QAEXHABUTReceiveTriggerEvent@@@Z
template void TArray<TReceiveTriggerEvent>::SetLength(int, TReceiveTriggerEvent const&);
// FUNCTION: SHH 0x10279f90 ?Add@?$TArray@UTReceiveTriggerEvent@@@@QAEHABUTReceiveTriggerEvent@@@Z
template int TArray<TReceiveTriggerEvent>::Add(TReceiveTriggerEvent const&);
// FUNCTION: SHH 0x1027a1e0 ?Remove@?$TArray@UTReceiveTriggerEvent@@@@QAE_NH@Z
template bool TArray<TReceiveTriggerEvent>::Remove(int);
// FUNCTION: SHH 0x1027a250 ??$rtti_cast@U?$TProperty_GroupList@UTTriggerEvent@@@@@@YAPAU?$TProperty_GroupList@UTTriggerEvent@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TTriggerEvent>* rtti_cast<TProperty_GroupList<TTriggerEvent> >(TRTTI*);
// FUNCTION: SHH 0x1027a2c0 ??$rtti_cast@U?$TProperty_GroupList@UTCharacterTemplate@@@@@@YAPAU?$TProperty_GroupList@UTCharacterTemplate@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TCharacterTemplate>* rtti_cast<TProperty_GroupList<TCharacterTemplate> >(TRTTI*);
// FUNCTION: SHH 0x1027a330 ??$rtti_cast@U?$TProperty_GroupList@UTSpawnEngine@@@@@@YAPAU?$TProperty_GroupList@UTSpawnEngine@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TSpawnEngine>* rtti_cast<TProperty_GroupList<TSpawnEngine> >(TRTTI*);
// FUNCTION: SHH 0x1027a3a0 ??$rtti_cast@U?$TProperty_GroupList@UTReceiveTriggerEvent@@@@@@YAPAU?$TProperty_GroupList@UTReceiveTriggerEvent@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TReceiveTriggerEvent>* rtti_cast<TProperty_GroupList<TReceiveTriggerEvent> >(TRTTI*);
// FUNCTION: SHH 0x1027a410 ??$rtti_cast@U?$TProperty_GroupList@UTSpawnLocation@@@@@@YAPAU?$TProperty_GroupList@UTSpawnLocation@@@@PAUTRTTI@@@Z
template TProperty_GroupList<TSpawnLocation>* rtti_cast<TProperty_GroupList<TSpawnLocation> >(TRTTI*);
// FUNCTION: SHH 0x1027a480 ??0TSpawnEngine@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1027a840 ??0TCharacterTemplate@@QAE@ABU0@@Z
// FUNCTION: SHH 0x1027aa10 ??0?$TArray@U?$IInstancePtr@UIObject@@@@@@QAE@ABU0@@Z
template TArray<IInstancePtr<IObject> >::TArray(TArray<IInstancePtr<IObject> > const&);
// FUNCTION: SHH 0x1027aae0 ??0?$TArray@H@@QAE@ABU0@@Z
template TArray<int>::TArray(TArray<int> const&);
// FUNCTION: SHH 0x1027abb0 ?Reset@?$TArray@H@@QAEXXZ
template void TArray<int>::Reset();
// FUNCTION: SHH 0x1027ac60 ?Add@?$TArray@H@@QAEXABU1@@Z
template void TArray<int>::Add(TArray<int> const&);
// FUNCTION: SHH 0x1027acf0 ?Reset@?$TArray@U?$IInstancePtr@UIAIHint@@@@@@QAEXXZ
template void TArray<IInstancePtr<IAIHint> >::Reset();
// FUNCTION: SHH 0x1027ade0 ?Add@?$TArray@U?$IInstancePtr@UIAIHint@@@@@@QAEHABU?$IInstancePtr@UIAIHint@@@@@Z
template int TArray<IInstancePtr<IAIHint> >::Add(IInstancePtr<IAIHint> const&);
// FUNCTION: SHH 0x1027af80 ?Erase@?$TArray@U?$IInstancePtr@UIAIHint@@@@@@QAEXPAU?$IInstancePtr@UIAIHint@@@@0@Z
template void TArray<IInstancePtr<IAIHint> >::Erase(IInstancePtr<IAIHint>*, IInstancePtr<IAIHint>*);
// FUNCTION: SHH 0x1027b0a0 ??$Add@PBU?$IInstancePtr@UIAIHint@@@@@?$TArray@U?$IInstancePtr@UIAIHint@@@@@@QAEXPBU?$IInstancePtr@UIAIHint@@@@0@Z
template void TArray<IInstancePtr<IAIHint> >::Add<IInstancePtr<IAIHint> const*>(IInstancePtr<IAIHint> const*, IInstancePtr<IAIHint> const*);
// FUNCTION: SHH 0x1027b0e0 ??1?$IInstancePtr@UIAIHint@@@@QAE@XZ
template IInstancePtr<IAIHint>::~IInstancePtr();
// FUNCTION: SHH 0x1027b0f0 ??0?$TArray@U?$IInstancePtr@UICharacter@@@@@@QAE@ABU0@@Z
template TArray<IInstancePtr<ICharacter> >::TArray(TArray<IInstancePtr<ICharacter> > const&);
// FUNCTION: SHH 0x1027b1c0 ?Reset@?$TArray@U?$IInstancePtr@UICharacter@@@@@@QAEXXZ
template void TArray<IInstancePtr<ICharacter> >::Reset();
// FUNCTION: SHH 0x1027b2b0 ?Add@?$TArray@U?$IInstancePtr@UICharacter@@@@@@QAEXABU1@@Z
template void TArray<IInstancePtr<ICharacter> >::Add(TArray<IInstancePtr<ICharacter> > const&);
// FUNCTION: SHH 0x1027b340 ?Add@?$TArray@U?$IInstancePtr@UICharacter@@@@@@QAEHABU?$IInstancePtr@UICharacter@@@@@Z
template int TArray<IInstancePtr<ICharacter> >::Add(IInstancePtr<ICharacter> const&);
// FUNCTION: SHH 0x1027b4e0 ?Erase@?$TArray@U?$IInstancePtr@UICharacter@@@@@@QAEXPAU?$IInstancePtr@UICharacter@@@@0@Z
template void TArray<IInstancePtr<ICharacter> >::Erase(IInstancePtr<ICharacter>*, IInstancePtr<ICharacter>*);
// FUNCTION: SHH 0x1027b600 ?Reset@?$TArray@UTLogEntry@TLogEngine@@@@QAEXXZ
template void TArray<TLogEngine::TLogEntry>::Reset();
// FUNCTION: SHH 0x1027b6c0 ?Erase@?$TArray@UTLogEntry@TLogEngine@@@@QAEXPAUTLogEntry@TLogEngine@@0@Z
template void TArray<TLogEngine::TLogEntry>::Erase(TLogEngine::TLogEntry*, TLogEngine::TLogEntry*);
// FUNCTION: SHH 0x1027b7b0 ??$Add@PBUTLogEntry@TLogEngine@@@?$TArray@UTLogEntry@TLogEngine@@@@QAEXPBUTLogEntry@TLogEngine@@0@Z
template void TArray<TLogEngine::TLogEntry>::Add<TLogEngine::TLogEntry const*>(TLogEngine::TLogEntry const*, TLogEngine::TLogEntry const*);
// FUNCTION: SHH 0x1027b7f0 ??0?$TArray@UTOddsEntry@TOddsEngine@@@@QAE@ABU0@@Z
template TArray<TOddsEngine::TOddsEntry>::TArray(TArray<TOddsEngine::TOddsEntry> const&);
// FUNCTION: SHH 0x1027b8c0 ?Reset@?$TArray@UTOddsEntry@TOddsEngine@@@@QAEXXZ
template void TArray<TOddsEngine::TOddsEntry>::Reset();
// FUNCTION: SHH 0x1027b990 ?Add@?$TArray@UTOddsEntry@TOddsEngine@@@@QAEXABU1@@Z
template void TArray<TOddsEngine::TOddsEntry>::Add(TArray<TOddsEngine::TOddsEntry> const&);
// FUNCTION: SHH 0x1027ba20 ?Erase@?$TArray@UTOddsEntry@TOddsEngine@@@@QAEXPAUTOddsEntry@TOddsEngine@@0@Z
template void TArray<TOddsEngine::TOddsEntry>::Erase(TOddsEngine::TOddsEntry*, TOddsEngine::TOddsEntry*);
// FUNCTION: SHH 0x1027bb20 ?Reset@?$TArray@U?$IInstancePtr@UIContainmentRegion@@@@@@QAEXXZ
template void TArray<IInstancePtr<IContainmentRegion> >::Reset();
// FUNCTION: SHH 0x1027bc10 ?Add@?$TArray@U?$IInstancePtr@UIContainmentRegion@@@@@@QAEHABU?$IInstancePtr@UIContainmentRegion@@@@@Z
template int TArray<IInstancePtr<IContainmentRegion> >::Add(IInstancePtr<IContainmentRegion> const&);
// FUNCTION: SHH 0x1027bdb0 ?Erase@?$TArray@U?$IInstancePtr@UIContainmentRegion@@@@@@QAEXPAU?$IInstancePtr@UIContainmentRegion@@@@0@Z
template void TArray<IInstancePtr<IContainmentRegion> >::Erase(IInstancePtr<IContainmentRegion>*, IInstancePtr<IContainmentRegion>*);
// FUNCTION: SHH 0x1027bed0 ??$Add@PBU?$IInstancePtr@UIContainmentRegion@@@@@?$TArray@U?$IInstancePtr@UIContainmentRegion@@@@@@QAEXPBU?$IInstancePtr@UIContainmentRegion@@@@0@Z
template void TArray<IInstancePtr<IContainmentRegion> >::Add<IInstancePtr<IContainmentRegion> const*>(IInstancePtr<IContainmentRegion> const*, IInstancePtr<IContainmentRegion> const*);
// FUNCTION: SHH 0x1027bf10 ?Reset@?$TArray@U?$IInstancePtr@UITriggerForceTarget@@@@@@QAEXXZ
template void TArray<IInstancePtr<ITriggerForceTarget> >::Reset();
// FUNCTION: SHH 0x1027c000 ?Add@?$TArray@U?$IInstancePtr@UITriggerForceTarget@@@@@@QAEHABU?$IInstancePtr@UITriggerForceTarget@@@@@Z
template int TArray<IInstancePtr<ITriggerForceTarget> >::Add(IInstancePtr<ITriggerForceTarget> const&);
// FUNCTION: SHH 0x1027c1a0 ?Erase@?$TArray@U?$IInstancePtr@UITriggerForceTarget@@@@@@QAEXPAU?$IInstancePtr@UITriggerForceTarget@@@@0@Z
template void TArray<IInstancePtr<ITriggerForceTarget> >::Erase(IInstancePtr<ITriggerForceTarget>*, IInstancePtr<ITriggerForceTarget>*);
// FUNCTION: SHH 0x1027c2c0 ??$Add@PBU?$IInstancePtr@UITriggerForceTarget@@@@@?$TArray@U?$IInstancePtr@UITriggerForceTarget@@@@@@QAEXPBU?$IInstancePtr@UITriggerForceTarget@@@@0@Z
template void TArray<IInstancePtr<ITriggerForceTarget> >::Add<IInstancePtr<ITriggerForceTarget> const*>(IInstancePtr<ITriggerForceTarget> const*, IInstancePtr<ITriggerForceTarget> const*);
// FUNCTION: SHH 0x1027c300 ??1?$IInstancePtr@UITriggerForceTarget@@@@QAE@XZ
template IInstancePtr<ITriggerForceTarget>::~IInstancePtr();
// FUNCTION: SHH 0x1027c310 ?Reset@?$TArray@UTTriggerEvent@@@@QAEXXZ
template void TArray<TTriggerEvent>::Reset();
// FUNCTION: SHH 0x1027c400 ?Erase@?$TArray@UTTriggerEvent@@@@QAEXPAUTTriggerEvent@@0@Z
template void TArray<TTriggerEvent>::Erase(TTriggerEvent*, TTriggerEvent*);
// FUNCTION: SHH 0x1027c560 ?Expand@?$TArray@UTTriggerEvent@@@@AAEXH@Z
template void TArray<TTriggerEvent>::Expand(int);
// FUNCTION: SHH 0x1027c600 ?MoveToNewBuffer@?$TArray@UTTriggerEvent@@@@AAEXXZ
template void TArray<TTriggerEvent>::MoveToNewBuffer();
// FUNCTION: SHH 0x1027c6c0 ??$Add@PBUTTriggerEvent@@@?$TArray@UTTriggerEvent@@@@QAEXPBUTTriggerEvent@@0@Z
template void TArray<TTriggerEvent>::Add<TTriggerEvent const*>(TTriggerEvent const*, TTriggerEvent const*);
// FUNCTION: SHH 0x1027c700 ??0?$TArray@U?$IInstancePtr@UICharacterSpawnLocation@@@@@@QAE@ABU0@@Z
template TArray<IInstancePtr<ICharacterSpawnLocation> >::TArray(TArray<IInstancePtr<ICharacterSpawnLocation> > const&);
// FUNCTION: SHH 0x1027c7d0 ?Reset@?$TArray@U?$IInstancePtr@UICharacterSpawnLocation@@@@@@QAEXXZ
template void TArray<IInstancePtr<ICharacterSpawnLocation> >::Reset();
// FUNCTION: SHH 0x1027c8c0 ?Add@?$TArray@U?$IInstancePtr@UICharacterSpawnLocation@@@@@@QAEXABU1@@Z
template void TArray<IInstancePtr<ICharacterSpawnLocation> >::Add(TArray<IInstancePtr<ICharacterSpawnLocation> > const&);
// FUNCTION: SHH 0x1027c950 ?Add@?$TArray@U?$IInstancePtr@UICharacterSpawnLocation@@@@@@QAEHABU?$IInstancePtr@UICharacterSpawnLocation@@@@@Z
template int TArray<IInstancePtr<ICharacterSpawnLocation> >::Add(IInstancePtr<ICharacterSpawnLocation> const&);
// FUNCTION: SHH 0x1027caf0 ?Erase@?$TArray@U?$IInstancePtr@UICharacterSpawnLocation@@@@@@QAEXPAU?$IInstancePtr@UICharacterSpawnLocation@@@@0@Z
template void TArray<IInstancePtr<ICharacterSpawnLocation> >::Erase(IInstancePtr<ICharacterSpawnLocation>*, IInstancePtr<ICharacterSpawnLocation>*);
// FUNCTION: SHH 0x1027cc10 ??1?$IInstancePtr@UICharacterSpawnLocation@@@@QAE@XZ
template IInstancePtr<ICharacterSpawnLocation>::~IInstancePtr();
// FUNCTION: SHH 0x1027cc20 ?Erase@?$TArray@UTSpawnEngine@@@@QAEXPAUTSpawnEngine@@0@Z
template void TArray<TSpawnEngine>::Erase(TSpawnEngine*, TSpawnEngine*);
// FUNCTION: SHH 0x1027cd20 ?Expand@?$TArray@UTSpawnEngine@@@@AAEXH@Z
template void TArray<TSpawnEngine>::Expand(int);
// FUNCTION: SHH 0x1027cdc0 ?MoveToNewBuffer@?$TArray@UTSpawnEngine@@@@AAEXXZ
template void TArray<TSpawnEngine>::MoveToNewBuffer();
// FUNCTION: SHH 0x1027ce40 ?Erase@?$TArray@UTSpawnLocation@@@@QAEXPAUTSpawnLocation@@0@Z
template void TArray<TSpawnLocation>::Erase(TSpawnLocation*, TSpawnLocation*);
// FUNCTION: SHH 0x1027cf40 ?Erase@?$TArray@UTCharacterTemplate@@@@QAEXPAUTCharacterTemplate@@0@Z
template void TArray<TCharacterTemplate>::Erase(TCharacterTemplate*, TCharacterTemplate*);
// FUNCTION: SHH 0x1027d040 ?Expand@?$TArray@UTCharacterTemplate@@@@AAEXH@Z
template void TArray<TCharacterTemplate>::Expand(int);
// FUNCTION: SHH 0x1027d0e0 ?MoveToNewBuffer@?$TArray@UTCharacterTemplate@@@@AAEXXZ
template void TArray<TCharacterTemplate>::MoveToNewBuffer();
// FUNCTION: SHH 0x1027d160 ??$Move@PAUTManagedCharacter@@PAU1@@opt@@YAXPAUTManagedCharacter@@00@Z
template void opt::Move<TManagedCharacter*, TManagedCharacter*>(TManagedCharacter*, TManagedCharacter*, TManagedCharacter*);
// FUNCTION: SHH 0x1027d240 ?Erase@?$TArray@UTReceiveTriggerEvent@@@@QAEXPAUTReceiveTriggerEvent@@0@Z
template void TArray<TReceiveTriggerEvent>::Erase(TReceiveTriggerEvent*, TReceiveTriggerEvent*);
// FUNCTION: SHH 0x1027d3a0 ?Expand@?$TArray@UTReceiveTriggerEvent@@@@AAEXH@Z
template void TArray<TReceiveTriggerEvent>::Expand(int);
// FUNCTION: SHH 0x1027d440 ?MoveToNewBuffer@?$TArray@UTReceiveTriggerEvent@@@@AAEXXZ
template void TArray<TReceiveTriggerEvent>::MoveToNewBuffer();
// FUNCTION: SHH 0x1027d500 ??$Add@PBH@?$TArray@H@@QAEXPBH0@Z
template void TArray<int>::Add<int const*>(int const*, int const*);
// FUNCTION: SHH 0x1027d540 ?SetAllocLength@?$TArray@U?$IInstancePtr@UIAIHint@@@@@@QAEXH@Z
template void TArray<IInstancePtr<IAIHint> >::SetAllocLength(int);
// FUNCTION: SHH 0x1027d710 ?Expand@?$TArray@U?$IInstancePtr@UIAIHint@@@@@@AAEXH@Z
template void TArray<IInstancePtr<IAIHint> >::Expand(int);
// FUNCTION: SHH 0x1027d7b0 ?MoveToNewBuffer@?$TArray@U?$IInstancePtr@UIAIHint@@@@@@AAEXXZ
template void TArray<IInstancePtr<IAIHint> >::MoveToNewBuffer();
// FUNCTION: SHH 0x1027d890 ?Expand@?$TArray@U?$IInstancePtr@UICharacter@@@@@@AAEXH@Z
template void TArray<IInstancePtr<ICharacter> >::Expand(int);
// FUNCTION: SHH 0x1027d930 ?MoveToNewBuffer@?$TArray@U?$IInstancePtr@UICharacter@@@@@@AAEXXZ
template void TArray<IInstancePtr<ICharacter> >::MoveToNewBuffer();
// FUNCTION: SHH 0x1027da10 ??$Add@PBU?$IInstancePtr@UICharacter@@@@@?$TArray@U?$IInstancePtr@UICharacter@@@@@@QAEXPBU?$IInstancePtr@UICharacter@@@@0@Z
template void TArray<IInstancePtr<ICharacter> >::Add<IInstancePtr<ICharacter> const*>(IInstancePtr<ICharacter> const*, IInstancePtr<ICharacter> const*);
// FUNCTION: SHH 0x1027da50 ??$MoveOpt@PAUTLogEntry@TLogEngine@@PAU12@@detail@opt@@YAXPAUTLogEntry@TLogEngine@@00U?$IsPODTag@$0A@@01@@Z
template void opt::detail::MoveOpt<TLogEngine::TLogEntry*, TLogEngine::TLogEntry*>(TLogEngine::TLogEntry*, TLogEngine::TLogEntry*, TLogEngine::TLogEntry*, opt::detail::IsPODTag<false>);
// FUNCTION: SHH 0x1027db30 ??$Add@PBUTOddsEntry@TOddsEngine@@@?$TArray@UTOddsEntry@TOddsEngine@@@@QAEXPBUTOddsEntry@TOddsEngine@@0@Z
template void TArray<TOddsEngine::TOddsEntry>::Add<TOddsEngine::TOddsEntry const*>(TOddsEngine::TOddsEntry const*, TOddsEngine::TOddsEntry const*);
// FUNCTION: SHH 0x1027db70 ?SetAllocLength@?$TArray@U?$IInstancePtr@UIContainmentRegion@@@@@@QAEXH@Z
template void TArray<IInstancePtr<IContainmentRegion> >::SetAllocLength(int);
// FUNCTION: SHH 0x1027dd40 ?Expand@?$TArray@U?$IInstancePtr@UIContainmentRegion@@@@@@AAEXH@Z
template void TArray<IInstancePtr<IContainmentRegion> >::Expand(int);
// FUNCTION: SHH 0x1027dde0 ?MoveToNewBuffer@?$TArray@U?$IInstancePtr@UIContainmentRegion@@@@@@AAEXXZ
template void TArray<IInstancePtr<IContainmentRegion> >::MoveToNewBuffer();
// FUNCTION: SHH 0x1027dec0 ?SetAllocLength@?$TArray@U?$IInstancePtr@UITriggerForceTarget@@@@@@QAEXH@Z
template void TArray<IInstancePtr<ITriggerForceTarget> >::SetAllocLength(int);
// FUNCTION: SHH 0x1027e090 ?Expand@?$TArray@U?$IInstancePtr@UITriggerForceTarget@@@@@@AAEXH@Z
template void TArray<IInstancePtr<ITriggerForceTarget> >::Expand(int);
// FUNCTION: SHH 0x1027e130 ?MoveToNewBuffer@?$TArray@U?$IInstancePtr@UITriggerForceTarget@@@@@@AAEXXZ
template void TArray<IInstancePtr<ITriggerForceTarget> >::MoveToNewBuffer();
// FUNCTION: SHH 0x1027e210 ?SetAllocLength@?$TArray@UTTriggerEvent@@@@QAEXH@Z
template void TArray<TTriggerEvent>::SetAllocLength(int);
// FUNCTION: SHH 0x1027e3b0 ?Allocate@?$TArray@UTTriggerEvent@@@@CAPAUTTriggerEvent@@H@Z
template TTriggerEvent* TArray<TTriggerEvent>::Allocate(int);
// FUNCTION: SHH 0x1027e400 ?Expand@?$TArray@U?$IInstancePtr@UICharacterSpawnLocation@@@@@@AAEXH@Z
template void TArray<IInstancePtr<ICharacterSpawnLocation> >::Expand(int);
// FUNCTION: SHH 0x1027e4a0 ?MoveToNewBuffer@?$TArray@U?$IInstancePtr@UICharacterSpawnLocation@@@@@@AAEXXZ
template void TArray<IInstancePtr<ICharacterSpawnLocation> >::MoveToNewBuffer();
// FUNCTION: SHH 0x1027e580 ??$Add@PBU?$IInstancePtr@UICharacterSpawnLocation@@@@@?$TArray@U?$IInstancePtr@UICharacterSpawnLocation@@@@@@QAEXPBU?$IInstancePtr@UICharacterSpawnLocation@@@@0@Z
template void TArray<IInstancePtr<ICharacterSpawnLocation> >::Add<IInstancePtr<ICharacterSpawnLocation> const*>(IInstancePtr<ICharacterSpawnLocation> const*, IInstancePtr<ICharacterSpawnLocation> const*);
// FUNCTION: SHH 0x1027e5c0 ?SetAllocLength@?$TArray@UTSpawnEngine@@@@QAEXH@Z
template void TArray<TSpawnEngine>::SetAllocLength(int);
// FUNCTION: SHH 0x1027e740 ?Allocate@?$TArray@UTSpawnEngine@@@@CAPAUTSpawnEngine@@H@Z
template TSpawnEngine* TArray<TSpawnEngine>::Allocate(int);
// FUNCTION: SHH 0x1027e790 ??$UninitializedCopy@PAUTSpawnEngine@@PAU1@@opt@@YAXPAUTSpawnEngine@@00@Z
template void opt::UninitializedCopy<TSpawnEngine*, TSpawnEngine*>(TSpawnEngine*, TSpawnEngine*, TSpawnEngine*);
// FUNCTION: SHH 0x1027e860 ??$MoveOpt@PAUTSpawnLocation@@PAU1@@detail@opt@@YAXPAUTSpawnLocation@@00U?$IsPODTag@$0A@@01@@Z // The aligned spawn-location element move still differs in its temporary layout.
template void opt::detail::MoveOpt<TSpawnLocation*, TSpawnLocation*>(TSpawnLocation*, TSpawnLocation*, TSpawnLocation*, opt::detail::IsPODTag<false>);
// FUNCTION: SHH 0x1027e930 ?SetAllocLength@?$TArray@UTCharacterTemplate@@@@QAEXH@Z
template void TArray<TCharacterTemplate>::SetAllocLength(int);
// FUNCTION: SHH 0x1027eab0 ?Allocate@?$TArray@UTCharacterTemplate@@@@CAPAUTCharacterTemplate@@H@Z
template TCharacterTemplate* TArray<TCharacterTemplate>::Allocate(int);
// FUNCTION: SHH 0x1027eb00 ??$UninitializedCopy@PAUTCharacterTemplate@@PAU1@@opt@@YAXPAUTCharacterTemplate@@00@Z
template void opt::UninitializedCopy<TCharacterTemplate*, TCharacterTemplate*>(TCharacterTemplate*, TCharacterTemplate*, TCharacterTemplate*);
// FUNCTION: SHH 0x1027ebd0 ?SetAllocLength@?$TArray@UTReceiveTriggerEvent@@@@QAEXH@Z
template void TArray<TReceiveTriggerEvent>::SetAllocLength(int);
// FUNCTION: SHH 0x1027ed70 ?Allocate@?$TArray@UTReceiveTriggerEvent@@@@CAPAUTReceiveTriggerEvent@@H@Z
template TReceiveTriggerEvent* TArray<TReceiveTriggerEvent>::Allocate(int);
// FUNCTION: SHH 0x1027edc0 ?Allocate@?$TArray@U?$IInstancePtr@UIAIHint@@@@@@CAPAU?$IInstancePtr@UIAIHint@@@@H@Z
template IInstancePtr<IAIHint>* TArray<IInstancePtr<IAIHint> >::Allocate(int);
// FUNCTION: SHH 0x1027ee10 ??$Move@PAU?$IInstancePtr@UIAIHint@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIAIHint@@@@00@Z
template void opt::Move<IInstancePtr<IAIHint>*, IInstancePtr<IAIHint>*>(IInstancePtr<IAIHint>*, IInstancePtr<IAIHint>*, IInstancePtr<IAIHint>*);
// FUNCTION: SHH 0x1027eeb0 ?SetAllocLength@?$TArray@U?$IInstancePtr@UICharacter@@@@@@QAEXH@Z
template void TArray<IInstancePtr<ICharacter> >::SetAllocLength(int);
// FUNCTION: SHH 0x1027f080 ?Allocate@?$TArray@U?$IInstancePtr@UICharacter@@@@@@CAPAU?$IInstancePtr@UICharacter@@@@H@Z
template IInstancePtr<ICharacter>* TArray<IInstancePtr<ICharacter> >::Allocate(int);
// FUNCTION: SHH 0x1027f0d0 ?Allocate@?$TArray@U?$IInstancePtr@UIContainmentRegion@@@@@@CAPAU?$IInstancePtr@UIContainmentRegion@@@@H@Z
template IInstancePtr<IContainmentRegion>* TArray<IInstancePtr<IContainmentRegion> >::Allocate(int);
// FUNCTION: SHH 0x1027f120 ??$Move@PAU?$IInstancePtr@UIContainmentRegion@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UIContainmentRegion@@@@00@Z
template void opt::Move<IInstancePtr<IContainmentRegion>*, IInstancePtr<IContainmentRegion>*>(IInstancePtr<IContainmentRegion>*, IInstancePtr<IContainmentRegion>*, IInstancePtr<IContainmentRegion>*);
// FUNCTION: SHH 0x1027f1c0 ?Allocate@?$TArray@U?$IInstancePtr@UITriggerForceTarget@@@@@@CAPAU?$IInstancePtr@UITriggerForceTarget@@@@H@Z
template IInstancePtr<ITriggerForceTarget>* TArray<IInstancePtr<ITriggerForceTarget> >::Allocate(int);
// FUNCTION: SHH 0x1027f210 ??$Move@PAU?$IInstancePtr@UITriggerForceTarget@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UITriggerForceTarget@@@@00@Z
template void opt::Move<IInstancePtr<ITriggerForceTarget>*, IInstancePtr<ITriggerForceTarget>*>(IInstancePtr<ITriggerForceTarget>*, IInstancePtr<ITriggerForceTarget>*, IInstancePtr<ITriggerForceTarget>*);
// FUNCTION: SHH 0x1027f2b0 ??$Move@PAUTTriggerEvent@@PAU1@@opt@@YAXPAUTTriggerEvent@@00@Z
template void opt::Move<TTriggerEvent*, TTriggerEvent*>(TTriggerEvent*, TTriggerEvent*, TTriggerEvent*);
// FUNCTION: SHH 0x1027f330 ?SetAllocLength@?$TArray@U?$IInstancePtr@UICharacterSpawnLocation@@@@@@QAEXH@Z
template void TArray<IInstancePtr<ICharacterSpawnLocation> >::SetAllocLength(int);
// FUNCTION: SHH 0x1027f500 ?Allocate@?$TArray@U?$IInstancePtr@UICharacterSpawnLocation@@@@@@CAPAU?$IInstancePtr@UICharacterSpawnLocation@@@@H@Z
template IInstancePtr<ICharacterSpawnLocation>* TArray<IInstancePtr<ICharacterSpawnLocation> >::Allocate(int);
// FUNCTION: SHH 0x1027f550 ??$Move@PAUTReceiveTriggerEvent@@PAU1@@opt@@YAXPAUTReceiveTriggerEvent@@00@Z
template void opt::Move<TReceiveTriggerEvent*, TReceiveTriggerEvent*>(TReceiveTriggerEvent*, TReceiveTriggerEvent*, TReceiveTriggerEvent*);
// FUNCTION: SHH 0x1027f5d0 ??$Move@PAU?$IInstancePtr@UICharacter@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UICharacter@@@@00@Z
template void opt::Move<IInstancePtr<ICharacter>*, IInstancePtr<ICharacter>*>(IInstancePtr<ICharacter>*, IInstancePtr<ICharacter>*, IInstancePtr<ICharacter>*);
// FUNCTION: SHH 0x1027f670 ??$placement_new@UTTriggerEvent@@U1@@@YAPAUTTriggerEvent@@PAXABU0@@Z
template TTriggerEvent* placement_new<TTriggerEvent, TTriggerEvent>(void*, const TTriggerEvent&);
// FUNCTION: SHH 0x1027f700 ??$Move@PAU?$IInstancePtr@UICharacterSpawnLocation@@@@PAU1@@opt@@YAXPAU?$IInstancePtr@UICharacterSpawnLocation@@@@00@Z
template void opt::Move<IInstancePtr<ICharacterSpawnLocation>*, IInstancePtr<ICharacterSpawnLocation>*>(IInstancePtr<ICharacterSpawnLocation>*, IInstancePtr<ICharacterSpawnLocation>*, IInstancePtr<ICharacterSpawnLocation>*);
// FUNCTION: SHH 0x1027f7a0 ??$MoveOpt@PAUTSpawnEngine@@PAU1@@detail@opt@@YAXPAUTSpawnEngine@@00U?$IsPODTag@$0A@@01@@Z
template void opt::detail::MoveOpt<TSpawnEngine*, TSpawnEngine*>(TSpawnEngine*, TSpawnEngine*, TSpawnEngine*, opt::detail::IsPODTag<false>);
// FUNCTION: SHH 0x1027f870 ??$MoveOpt@PAUTCharacterTemplate@@PAU1@@detail@opt@@YAXPAUTCharacterTemplate@@00U?$IsPODTag@$0A@@01@@Z
template void opt::detail::MoveOpt<TCharacterTemplate*, TCharacterTemplate*>(TCharacterTemplate*, TCharacterTemplate*, TCharacterTemplate*, opt::detail::IsPODTag<false>);
// FUNCTION: SHH 0x1027f940 ??$placement_new@UTReceiveTriggerEvent@@U1@@@YAPAUTReceiveTriggerEvent@@PAXABU0@@Z
template TReceiveTriggerEvent* placement_new<TReceiveTriggerEvent, TReceiveTriggerEvent>(void*, const TReceiveTriggerEvent&);
// FUNCTION: SHH 0x1027f9d0 ?CreateInstance@?$TScriptDefTemplate@UICharacterSpawnLocation@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ICharacterSpawnLocation>::CreateInstance();
// FUNCTION: SHH 0x1027fb50 ?GetTypeInfo@?$TScriptDefTemplate@UICharacterSpawnLocation@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ICharacterSpawnLocation>::GetTypeInfo();
// FUNCTION: SHH 0x1027fb80 ?CreateDefaultInstance@?$TScriptDefTemplate@UICharacterSpawnLocation@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ICharacterSpawnLocation>::CreateDefaultInstance();
// FUNCTION: SHH 0x1027fd20 ??_G?$TScriptDefTemplate@UICharacterSpawnLocation@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1027fd70 ?CreateInstance@?$TScriptDefTemplate@UICharacterManager@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ICharacterManager>::CreateInstance();
// FUNCTION: SHH 0x1027fef0 ?GetTypeInfo@?$TScriptDefTemplate@UICharacterManager@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ICharacterManager>::GetTypeInfo();
// FUNCTION: SHH 0x1027ff20 ?CreateDefaultInstance@?$TScriptDefTemplate@UICharacterManager@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ICharacterManager>::CreateDefaultInstance();
// FUNCTION: SHH 0x102800c0 ??_G?$TScriptDefTemplate@UICharacterManager@@@@UAEPAXI@Z
