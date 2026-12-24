#include "DialogueInput.h"
#include "GObjects/DialogueEngine.h"
#include "StdDynArray.hpp"
#include "ICharacter.h"
#include "GObjects/GameCharState.h"
// Name inferred from the dialogue hit checks.
#define DIALOGUE_HEAVY_HIT_DAMAGE 35.0
#include "AI.h"
#include "GObjects/GO.h"
#include "StdCollision.h"
float gOldVelLen; // GLOBAL: SHH 0x11a729e8
float gNewVelLen; // GLOBAL: SHH 0x11a729f4
bool gbBlockTTP; // GLOBAL: SHH 0x11a729f8
#include "GObjects/ILevelProperties.h"
#include "GObjects/ILetterBox.h"
#include "GObjects/ICinematicsManager.h"
#include "GObjects/ICutscene.h"
#include "GObjects/CommandManager.h"
#include "AITools.h"
#include "GObjects/CharScriptImplement.h"
#include "AIBrain.h"
#include "StdAssert.h"
#include "VariableOperationNames.h"
TTalker* gTalker; // GLOBAL: SHH 0x11a729f0
bool gbUse; // GLOBAL: SHH 0x11a729f9
ICharacter* gPlayer; // GLOBAL: SHH 0x11a729fc
bool bNoActionLevel = false; // GLOBAL: SHH 0x11a72a00
unsigned int gPlayedThisTick; // GLOBAL: SHH 0x11a729ec
struct TDialogueInputFuncTable
{
	int m_typeIndex;
	const char* m_name;
	bool (*m_f)(ICharacter*);
};
TDialogueInputFuncTable TDialogueEngine::TypeFuncTable[] = // GLOBAL: SHH 0x118e31b8
{
	{ -1, "DIE", TDialogueEngine::NoDialog },
	{ -1, "DWN", TDialogueEngine::NoDialog },
	{ -1, "PGH", TDialogueEngine::PGH },
	{ -1, "PGR", TDialogueEngine::PGR },
	{ -1, "PHH", TDialogueEngine::PHH },
	{ -1, "PHR", TDialogueEngine::PHR },
	{ -1, "FSE", TDialogueEngine::NoDialog },
	{ -1, "ANE", TDialogueEngine::NoDialog },
	{ -1, "FHE", TDialogueEngine::NoDialog },
	{ -1, "GPI", TDialogueEngine::NoDialog },
	{ -1, "KIL", TDialogueEngine::NoDialog },
	{ -1, "TTP", TDialogueEngine::NoDialog },
	{ -1, "BAT", TDialogueEngine::NoDialog },
	{ -1, "LSE", TDialogueEngine::NoDialog },
	{ -1, "TNT", TDialogueEngine::NoDialog },
	{ -1, "VCM", TDialogueEngine::NoDialog },
	{ -1, "REP", TDialogueEngine::NoDialog },
	{ -1, "AMB", TDialogueEngine::AMB },
	{ -1, "EHG", TDialogueEngine::NoDialog },
	{ -1, "EJP", TDialogueEngine::NoDialog },
	{ -1, "EBL", TDialogueEngine::NoDialog },
	{ -1, "EBH", TDialogueEngine::NoDialog },
};











// Rates how well a character and the player are placed for a conversation. The score is the distance plus two
// points for each degree that either of them faces away from the other, so lower is better. The player itself
// scores 0.
TTalker::TTalker(ICharacter* p, ICharacter* player) // FUNCTION: SHH 0x10145230
{
	m_pCharacter = p;
	m_offset = p->Mtx_GetPosition() - player->Mtx_GetPosition();

	if (p != player)
	{
		m_distance = m_offset.Length();
		m_offsetNormal = m_offset / m_distance;
		m_facingAngle = MACos(p->Mtx_GetWorld().rz ^ -m_offsetNormal) * 57.29578f;
		m_playerFacingAngle = MACos(player->Mtx_GetWorld().rz ^ m_offsetNormal) * 57.29578f;
		m_score = m_distance + m_facingAngle * 2.0f + m_playerFacingAngle * 2.0f;
	}
	else
	{
		m_distance = 0.0f;
		m_facingAngle = 0.0f;
		m_playerFacingAngle = 0.0f;
		m_score = 0.0f;
	}
}
// Returns true if the character is alive, not ghosted, has an active AI and a three-letter speaker tag.
bool TTalker::Valid(ICharacter* p, ICharacter* player) // FUNCTION: SHH 0x10145440
{
	return p && !p->Ghosted() && p->GetAI() && p->GetAI()->Enabled() && p->m_SpeakerTag.Length() == 3 && !p->m_health.isDead && !p->IsDeathInitiated();
}










































































// Links each automatic dialogue type to its index in the loaded database. Logs a warning for every type that
// the database does not have.
void TDialogueEngine::FixUpTypeJumpTable() // FUNCTION: SHH 0x101454f0
{
	for (int i = 0; i < sizeof(TypeFuncTable) / sizeof(TypeFuncTable[0]); i++)
	{
		int index = GetTypeIndex(TString(TypeFuncTable[i].m_name), -1);
		if (index >= 0)
			TypeFuncTable[i].m_typeIndex = index;
		else
			g_feedbackEngine.Add(TFeedbackEngine::E_FB_WARNING, "  ", TString((char*)"Unable to find type '%s' to map to function table pointer", TypeFuncTable[i].m_name));
	}
}





// Fills dTalkerList with the characters that can speak within 1000 units of the player, best placed for a
// conversation first. dList receives every character that can speak, at any distance.
void L_GetSortedTalkerList(ICharacter* player, TArray<IObject*>& dList, TArray<TTalker>& dTalkerList) // FUNCTION: SHH 0x101455f0
{
	TGO::List_GetNearObject(dList, TProximity(), 0x800000);
	for (int i = 0; i < dList.Length(); i++)
	{
		ICharacter* p = rtti_cast<ICharacter>(dList[i]);
		if (TTalker::Valid(p, player))
		{
			float distSquared = (p->Mtx_GetPosition() - player->Mtx_GetPosition()).LengthSquared();
			if (distSquared < 1000000.0)
			{
				TTalker newTalker(p, player);
				int j;
				for (j = 0; j < dTalkerList.Length(); j++)
				{
					if (newTalker.m_score < dTalkerList[j].m_score)
						break;
				}
				dTalkerList.InsertAtIndex(j, newTalker);
			}
		}
		else
		{
			dList.Remove(i);
			i--;
		}
	}
}

// Returns the character the player can talk to now, or null. The two must be close, face each other and usually
// see each other, and the character must have no enemy.
ICharacter* TDialogueEngine::GetTalkToCharacter(ICharacter* player) // FUNCTION: SHH 0x10145760
{
	TArray<TTalker> dTalkerList;
	TArray<IObject*> dList;
	L_GetSortedTalkerList(player, dList, dTalkerList);

	int index = GetTypeIndex(TString("TTP"), -1);
	if (index < 0)
		return 0;

	TDialogueType& t = Types[index];

	for (int i = 0; i < dTalkerList.Length(); i++)
	{
		TTalker& talker = dTalkerList[i];

		if (talker.m_pCharacter != player)
		{
			if (talker.m_distance < t.m_triggerRange)
			{
				if ((float)t.m_facing * 0.5 > talker.m_facingAngle)
				{
					if ((float)t.m_playerFacing * 0.5 > talker.m_playerFacingAngle)
					{
						if (!talker.m_pCharacter->GetEnemy(true))
						{
							if (!t.m_bLOS || PawnSeesPlayer(talker.m_pCharacter))
								return talker.m_pCharacter;
						}
					}
				}
			}
		}
	}

	return 0;
}

// Lets the player and nearby characters speak by themselves, except in cutscenes. In a level without action,
// while the letterbox is closed, it only checks if the player wants to skip.
void TDialogueEngine::DialogueInputTick(float deltaTime) // FUNCTION: SHH 0x10145990
{
	if (!m_bEnabled)
		return;

	gPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (!gPlayer || ICutscene::GetCurrent() || m_bSkipping)
		return;

	bNoActionLevel = false;
	ILevelProperties* pLevel = ILevelProperties::GetGlobalInstance();
	if (pLevel)
		bNoActionLevel = pLevel->m_noActionLevel;

	if (bNoActionLevel && static_cast<ILetterBox*>(ILetterBox::GetSingleton())->IsClosed())
	{
		if (static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->DoesUserWantToSkip())
			SkipDialog(true);
		return;
	}

	gbUse = static_cast<TCommandManager*>(TCommandManager::GetSingleton())->CommandOn(TGO::GetPlayer()->QueryInputStreamId(), 9, true, 0);
	gbBlockTTP = false;

	dQueryTalkerList.Clear();
	dQueryObjectList.Clear();
	L_GetSortedTalkerList(gPlayer, dQueryObjectList, dQueryTalkerList);

	float time = GetDialogueTime(false);

	for (int i = 0; i < dQueryTalkerList.Length(); i++)
	{
		ICharacter* p = dQueryTalkerList[i].m_pCharacter;
		if (time - p->DLG.LastSpeakTime > 0.2f)
		{
			gTalker = &dQueryTalkerList[i];
			TickCharacterDialogue(deltaTime, p);
		}
	}

	for (int i = 0; i < dQueryObjectList.Length(); i++)
	{
		ICharacter* p = rtti_cast<ICharacter>(dQueryObjectList[i]);
		p->DLG.OldHealth = p->Health_Get();
		p->DLG.OldEnemy = p->GetEnemy(true);
		p->DLG.OldCommand = p->DLG.Command;
		p->DLG.m_lastState = p->pState->GetCurrentStateId();
		p->DLG.m_lastCategory = p->pState->CurCategoryWithOverrides();
		p->DLG.m_lastHitDamage = 0.0f;
		p->DLG.m_wasDead = p->m_health.isDead || p->IsDeathInitiated();
		p->DLG.m_lastVelocity = p->GetVelocity();
		p->DLG.acquiredNewEnemy = 0;
	}
}

// Finds the first automatic dialogue type that fits the character's situation and tries to play a line of it. A
// type without any lines for this character is blocked for good.
void TDialogueEngine::TickCharacterDialogue(float deltaTime, ICharacter* p) // FUNCTION: SHH 0x10145cf0
{
	if (!VerifyCharacterTypeTableExists(p))
		return;

	if (p->DLG.m_bDisabled)
		return;

	TDialogueCharTable* typeTable = 0;
	TString LineToPlay;

	gOldVelLen = p->DLG.m_lastVelocity.Length();
	gNewVelLen = p->GetVelocity().Length();

	for (int i = 0; i < sizeof(TypeFuncTable) / sizeof(TypeFuncTable[0]); i++)
	{
		if (bNoActionLevel && StrCmp(TypeFuncTable[i].m_name, "TTP") != 0)
			continue;

		if (TypeFuncTable[i].m_typeIndex != -1)
		{
			TDialogueCharTable& ct = p->DLG.m_charTable[TypeFuncTable[i].m_typeIndex];
			if (!ct.m_bBlocked)
			{
				TDialogueType& t = Types[TypeFuncTable[i].m_typeIndex];

				if (p != gPlayer || t.m_bPlayerSays)
				{
					if (t.m_triggerRange == 0.0 || gTalker->m_distance < t.m_triggerRange)
					{
						if (t.m_facing == 360 || gTalker->m_facingAngle < (float)t.m_facing)
						{
							if (t.m_playerFacing == 360 || gTalker->m_playerFacingAngle < (float)t.m_playerFacing)
							{
								if (TypeFuncTable[i].m_f(p))
								{
									// Original unused local kept for /Od match (R36).
									TVector v = p->GetVelocity() - p->DLG.m_lastVelocity;
									if (CanCharacterPlayTypeIndex(p, TypeFuncTable[i].m_typeIndex, false))
									{
										if (!t.m_bLOS || p == gPlayer || PawnSeesPlayer(p))
										{
											typeTable = &ct;
											LineToPlay = t.m_name;
											break;
										}
									}
								}
							}
						}
					}
				}
			}
		}
	}

	if (LineToPlay.Length() > 0)
	{
		bool bTTP = StrNCmp(*LineToPlay, "TTP", 3) == 0;
		bool Success = false;

		{
			TString LineSpec;
			TString Dummy;
			int Len = CreateLineSpec(LineSpec, p, LineToPlay, Dummy, Dummy, Dummy);
			if (Len > 3)
			{
				g_feedbackEngine.Add(TFeedbackEngine::E_FB_INFO, "PLAY: ", TString((char*)"Actor:%s Linespec:%s *AUTO*", p->m_instanceName.ToCharPtr(), *LineSpec));

				int Index;
				int Matches = FindBestDialogLine(Index, p, LineSpec, Dummy, 1, 0, 0);

				if (Index < 0 && bTTP)
				{
					LineSpec = TString((char*)"%s%s%s", "TTP", *gPlayer->m_SpeakerTag, *p->m_SpeakerTag);
					Matches = FindBestDialogLine(Index, gPlayer, LineSpec, Dummy, 1, 0, 0);
				}

				if (Index >= 0)
				{
					bool bForceLetterBox = bTTP && bNoActionLevel && m_letterBoxLockCount == 0;
					if (bForceLetterBox)
						static_cast<ILetterBox*>(ILetterBox::GetSingleton())->Activate(true, 0.5f, 0.125f);

					int thread = StartLine(p, Index, -1, 0, false);
					if (thread)
					{
						if (bTTP && bNoActionLevel)
							SetThreadFlags(thread, 0x6000000);
						Success = true;
					}
					else if (bForceLetterBox)
					{
						static_cast<ILetterBox*>(ILetterBox::GetSingleton())->Activate(false, 0.5f, 0.125f);
					}
				}
				else if (Matches == 0)
				{
					g_feedbackEngine.Add(TFeedbackEngine::E_FB_WARNING, "  ", TString((char*)"No '%s' Type Lines exist for '%s'. Blocking forever...", *LineToPlay, p->GetScriptName()));
					typeTable->m_bBlocked = true;
				}
			}
		}

		if (!Success)
		{
			p->DLG.LastAttemptedSpeakTime = GetDialogueTime(false);
			typeTable->m_lastTimeAttempted = p->DLG.LastAttemptedSpeakTime;
			gbBlockTTP = gbUse && bTTP;
		}
	}
}







































































// Starts a conversation ("TTP") line between the talker and the player. In a level without action it also
// closes the letterbox, takes over the camera and moves the player to 60 units from the talker. With
// testIfAvailable set, it only reports whether there is a line to play.
bool TDialogueEngine::InitiateCinematicTTP(ICharacter* pTalker, bool testIfAvailable) // FUNCTION: SHH 0x101463e0
{
	ASSERTMSG(pTalker, TErrorString("Invalid ptr InitiateCinematicTTP()"));
	if (!pTalker)
		return false;

	gPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	if (!gPlayer)
		return false;

	ILevelProperties* pLevel = ILevelProperties::GetGlobalInstance();
	bNoActionLevel = pLevel && pLevel->m_noActionLevel;

	bool Success = false;
	TString LineSpec;
	TString Dummy;
	int Len = CreateLineSpec(LineSpec, pTalker, "TTP", Dummy, Dummy, Dummy);
	if (Len > 3)
	{
		int Index;
		int Matches = FindBestDialogLine(Index, pTalker, LineSpec, Dummy, 1, 0, 0);

		if (Index < 0)
		{
			LineSpec = TString((char*)"%s%s%s", "TTP", *gPlayer->m_SpeakerTag, *pTalker->m_SpeakerTag);
			Matches = FindBestDialogLine(Index, gPlayer, LineSpec, Dummy, 1, 0, 0);
		}

		if (testIfAvailable)
			return Matches > 0 && Index >= 0;

		if (Index >= 0)
		{
			ICutscene::SetLastCutSceneWasSkipped(false);
			bool bForceLetterBox = bNoActionLevel && m_letterBoxLockCount == 0;
			if (bForceLetterBox)
				static_cast<ILetterBox*>(ILetterBox::GetSingleton())->Activate(true, 0.5f, 0.125f);

			int thread = StartLine(pTalker, Index, -1, 0, false);
			if (thread)
			{
				if (bNoActionLevel)
				{
					TVector target = pTalker->Mtx_GetPosition() + (gPlayer->Mtx_GetPosition() - pTalker->Mtx_GetPosition()).Normal() * 60.0f;
					target -= gPlayer->Mtx_GetPosition();
					target.y = 0.0f;
					gPlayer->pScriptData->physical.queuedMotion += target;
					SetThreadFlags(thread, 0x6000000);
				}
				Success = true;
			}
			else if (bForceLetterBox)
			{
				static_cast<ILetterBox*>(ILetterBox::GetSingleton())->Activate(false, 0.5f, 0.125f);
			}
		}
	}

	return Success;
}

// Returns true if a line fits the arguments and passes its own tests. A line that is playing may still block
// it.
bool TDialogueEngine::IsDialogueLineValid(IObject* Actor, const TString& Type, const TString& Tag, const TString& ListenerTag, const TString& SpeakerTag, const TString& LineID) // FUNCTION: SHH 0x10146ad0
{
	TString LineSpec;
	TString Dummy;
	int Len = CreateLineSpec(LineSpec, Actor, Type, ListenerTag, SpeakerTag, LineID);
	if (Len > 3)
	{
		int Index;
		int Matches = FindBestDialogLine(Index, Actor, LineSpec, Tag, 0, 0, 0);
		return Matches > 0 && Index >= 0;
	}
	return false;
}






























// Tells the camera adaptor that a dialogue begins. Always returns true.
bool TDialogueEngine::PostInitiateCinematicTTP() // FUNCTION: SHH 0x10146bd0 // The virtual camera adaptor call needs byte verification.
{


	m_cameraAdaptor->OnBeginDialogue();
	return true;
}
// Never lets a dialogue type start by itself.
bool TDialogueEngine::NoDialog(ICharacter* p) // FUNCTION: SHH 0x10146c00
{
	return false;
}



// Always returns false: the "DWN" type never starts by itself.
bool TDialogueEngine::DWN(ICharacter* p) // FUNCTION: SHH 0x10146c10
{
	return false;
}


// Returns true after a heavy hit (35 damage or more) to the middle or lower body.
bool TDialogueEngine::PGH(ICharacter* p) // FUNCTION: SHH 0x10146c20
{
	return p->DLG.m_lastHitDamage >= DIALOGUE_HEAVY_HIT_DAMAGE && (p->DLG.m_lastHitZone == HZ_Middle || p->DLG.m_lastHitZone == HZ_Low);
}


// Returns true after a light hit (less than 35 damage) to the middle or lower body.
bool TDialogueEngine::PGR(ICharacter* p) // FUNCTION: SHH 0x10146c70
{
	return p->DLG.m_lastHitDamage > 0.0 && p->DLG.m_lastHitDamage < DIALOGUE_HEAVY_HIT_DAMAGE && (p->DLG.m_lastHitZone == HZ_Middle || p->DLG.m_lastHitZone == HZ_Low);
}


// Returns true after a heavy hit (35 damage or more) to the head.
bool TDialogueEngine::PHH(ICharacter* p) // FUNCTION: SHH 0x10146ce0
{
	return p->DLG.m_lastHitDamage >= DIALOGUE_HEAVY_HIT_DAMAGE && p->DLG.m_lastHitZone == HZ_Head;
}


// Returns true after a light hit (less than 35 damage) to the head.
bool TDialogueEngine::PHR(ICharacter* p) // FUNCTION: SHH 0x10146d20
{
	return p->DLG.m_lastHitDamage > 0.0 && p->DLG.m_lastHitDamage < DIALOGUE_HEAVY_HIT_DAMAGE && p->DLG.m_lastHitZone == HZ_Head;
}


// Always returns false: the "DIE" type never starts by itself.
bool TDialogueEngine::DIE(ICharacter* p) // FUNCTION: SHH 0x10146d80
{
	return false;
}

// Returns true, in one of five cases, when the enemy of a character friendly to the player has just ended an
// attack. The type table does not use this test.
bool TDialogueEngine::VCM(ICharacter* p) // FUNCTION: SHH 0x10146d90
{
	ICharacter* pEnemy = p->GetEnemy(false);
	return pEnemy && TGO::Rand(100.0f) <= 20.0 && !TAITools::ShouldAttack(p->GetAI(), TGO::GetPlayer()->GetID(), true) && pEnemy->DLG.m_lastCategory.IsSet(7) && !pEnemy->pState->IsCurCategory(7);
}


// Returns true at random, 5 times in 100, if the character may make ambient remarks and no cutscene is running.
bool TDialogueEngine::AMB(ICharacter* p) // FUNCTION: SHH 0x10146e60
{
	if (TGO::Rand(100.0f) <= 5.0 && !TGO::Cine_IsCutsceneRunning())
	{
		return p->CanPlayAmbientDialogue();
	}
	else
		return false;
}




// Always returns false: the "REP" type never starts by itself.
bool TDialogueEngine::REP(ICharacter* p) // FUNCTION: SHH 0x10146eb0
{
	return false;
}

// Returns true when the character has just got a new enemy that is still alive. The type table does not use
// this test.
bool TDialogueEngine::ANE(ICharacter* p) // FUNCTION: SHH 0x10146ec0
{
	return p->GetEnemy(true) && p->DLG.OldEnemy != p->GetEnemy(true) && !p->GetEnemy(true)->m_health.isDead && !p->GetEnemy(true)->IsDeathInitiated();
}


// Always returns false: the "FSE" type never starts by itself.
bool TDialogueEngine::FSE(ICharacter* p) // FUNCTION: SHH 0x10146f60
{
	return false;
}






// Always returns false: the "FHE" type never starts by itself.
bool TDialogueEngine::FHE(ICharacter* p) // FUNCTION: SHH 0x10146f70
{
	return false;
}






// Returns true when the character has just started an attack and has an enemy. The type table does not use this
// test.
bool TDialogueEngine::BAT(ICharacter* p) // FUNCTION: SHH 0x10146f80
{
	// The flag name is inferred from the battle dialogue transition.
	enum { BATTLE_CATEGORY = 7 };
	return p->GetEnemy(false) && p->pState->IsCurCategory(BATTLE_CATEGORY) && !p->DLG.m_lastCategory.IsSet(BATTLE_CATEGORY);
}
// Returns true when an alert character has just lost the living player as its enemy. Not in the type table.
bool TDialogueEngine::LSE(ICharacter* p) // FUNCTION: SHH 0x10146ff0
{
	return !p->GetEnemy(true) && p->DLG.OldEnemy == gPlayer && !gPlayer->m_health.isDead && !gPlayer->IsDeathInitiated() && p->GetAI()->GetBrain()->Get_Awareness() == AWARE_Alert;
}


// Always returns false: the "TNT" type never starts by itself.
bool TDialogueEngine::TNT(ICharacter* p) // FUNCTION: SHH 0x10147080
{
	return false;
}


















// Always returns false: a "TTP" conversation is never started by this test.
bool TDialogueEngine::TTP(ICharacter* p) // FUNCTION: SHH 0x10147090
{
	return false;
}














// Always returns false: the "GPI" type never starts by itself.
bool TDialogueEngine::GPI(ICharacter* p) // FUNCTION: SHH 0x101470a0
{
	return false;
}


// Returns true once when the player is dead and this character was the player's enemy. The type table does not
// use this test.
bool TDialogueEngine::KIL(ICharacter* p) // FUNCTION: SHH 0x101470b0
{
	if (p->DLG.OldCommand != "KIL" && (gPlayer->m_health.isDead || gPlayer->IsDeathInitiated()) && p == gPlayer->GetEnemy(false))
	{
		p->DLG.Command = "KIL";
		return true;
	}
	return false;
}

// Returns true when the character is suddenly thrown upwards while in the air. It ignores 4 cases in 10 at
// random. The type table does not use this test.
bool TDialogueEngine::EJP(ICharacter* p) // FUNCTION: SHH 0x10147130
{
	if (TGO::Rand(1.0f) < 0.4f)
		return false;
	return p->pState->IsCurCategory(9) && p->GetVelocity().y > 0.0 && p->GetVelocity().y - p->DLG.m_lastVelocity.y > 50.0;
}

// Returns true when a fast character has suddenly almost stopped. It ignores 4 cases in 10 at random. The type
// table does not use this test.
bool TDialogueEngine::EHG(ICharacter* p) // FUNCTION: SHH 0x101471d0
{
	if (TGO::Rand(1.0f) < 0.4f)
		return false;

	return gOldVelLen > 200.0 && gNewVelLen < 40.0;
}


// Always returns false: the "EBL" type never starts by itself.
bool TDialogueEngine::EBL(ICharacter* p) // FUNCTION: SHH 0x10147240
{
	return false;
}


















// Returns true when the character has just been knocked down or suspended, is suddenly thrown upwards, or stops
// abruptly from high speed. It ignores 2 cases in 10 at random. The type table does not use this test.
bool TDialogueEngine::EBH(ICharacter* p) // FUNCTION: SHH 0x10147250
{
	if (TGO::Rand(1.0f) < 0.2f)
		return false;

	return (p->pState->IsCurCategory(10) && !p->DLG.m_lastCategory.IsSet(10))
		|| (p->pState->IsCurCategory(14) && !p->DLG.m_lastCategory.IsSet(14))
		|| (p->pState->IsCurCategory(17) && !p->DLG.m_lastCategory.IsSet(17))
		|| (p->pState->IsCurCategory(9) && p->GetVelocity().y > 0.0 && p->GetVelocity().y - p->DLG.m_lastVelocity.y > 50.0)
		|| (gOldVelLen > 200.0 && gNewVelLen < 40.0);
}


// Returns true if no scene or keyframed object is between the eyes of the character and of the player.
bool TDialogueEngine::PawnSeesPlayer(ICharacter* p) // FUNCTION: SHH 0x101473d0
{
	TCollision first;
	return !TGO::TestCollision_LineTrace(first, TGO::GetEyeLocation(p), TGO::GetEyeLocation(gPlayer), 0.0f, 0x0c, 0, 0);
}



// FUNCTION: SHH 0x10148520 ??0TTalker@@QAE@ABU0@@Z



struct IObject;

// FUNCTION: SHH 0x10147dc0 ?Clear@?$TArray@PAUIObject@@@@QAEXXZ
// FUNCTION: SHH 0x10147e40 ?Remove@?$TArray@PAUIObject@@@@QAE_NH@Z




// FUNCTION: SHH 0x10147eb0 ??0?$TArray@UTTalker@@@@QAE@XZ

// FUNCTION: SHH 0x10147f30 ?Clear@?$TArray@UTTalker@@@@QAEXXZ

// FUNCTION: SHH 0x10147fd0 ?InsertAtIndex@?$TArray@UTTalker@@@@QAEXHABUTTalker@@@Z

// FUNCTION: SHH 0x101480d0 ?At@?$TArray@UTTalker@@@@QAEAAUTTalker@@H@Z

// FUNCTION: SHH 0x10148610 ?Expand@?$TArray@UTTalker@@@@AAEXH@Z

// FUNCTION: SHH 0x101486b0 ?MoveToNewBuffer@?$TArray@UTTalker@@@@AAEXXZ

// FUNCTION: SHH 0x101487f0 ?SetAllocLength@?$TArray@UTTalker@@@@QAEXH@Z

// FUNCTION: SHH 0x10148950 ?Allocate@?$TArray@UTTalker@@@@CAPAUTTalker@@H@Z

// FUNCTION: SHH 0x10148a60 ?Erase@?$TArray@UTTalker@@@@QAEXPAUTTalker@@0@Z

// FUNCTION: SHH 0x101481c0 ?Insert@?$TArray@UTTalker@@@@QAEPAUTTalker@@PAU2@ABU2@@Z

// FUNCTION: SHH 0x10148730 ??$MoveBackwards@PAUTTalker@@PAU1@@opt@@YAXPAUTTalker@@00@Z

// FUNCTION: SHH 0x101489a0 ??$UninitializedCopy@PAUTTalker@@PAU1@@opt@@YAXPAUTTalker@@00@Z

// FUNCTION: SHH 0x10148b60 ??$Move@PAUTTalker@@PAU1@@opt@@YAXPAUTTalker@@00@Z


// FUNCTION: SHH 0x10147cb0 ??0TCollision@@QAE@XZ
