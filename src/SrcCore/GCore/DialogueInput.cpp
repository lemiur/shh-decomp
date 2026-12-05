#include "DialogueInput.h"
#include "GObjects/DialogueEngine.h"
#include "StdDynArray.hpp"
#include "GObjects/ICharacter.h"
#include "GObjects/GameCharState.h"
// Name inferred from the dialogue hit checks.
static const double DIALOGUE_HEAVY_HIT_DAMAGE = 35.0;
#include "GObjects/AI.h"
#include "GObjects/GO.h"
#include "StdCollision.h"
float gOldVelLen; // GLOBAL: SHH 0x11a729e8
float gNewVelLen; // GLOBAL: SHH 0x11a729f4
ICharacter* gPlayer; // GLOBAL: SHH 0x11a729fc




























































TTalker::TTalker(ICharacter* p, ICharacter* player) // STUB: SHH 0x10145230 // Retail calls TVector::Length out of line.
{
	m_pCharacter = p;
	m_offset = p->Mtx_GetPosition() - player->Mtx_GetPosition();

	if (p != player)
	{
		static const float degreesPerRadian = 57.29578f;
		m_distance = m_offset.Length();
		m_offsetNormal = m_offset / m_distance;
		m_facingAngle = MACos(p->Mtx_GetWorld().rz ^ -m_offsetNormal) * degreesPerRadian;
		m_playerFacingAngle = MACos(player->Mtx_GetWorld().rz ^ m_offsetNormal) * degreesPerRadian;
		m_score = m_distance + m_facingAngle * 2.0 + m_playerFacingAngle * 2.0;
	}
	else
	{
		m_distance = 0.0f;
		m_facingAngle = 0.0f;
		m_playerFacingAngle = 0.0f;
		m_score = 0.0f;
	}
}

bool TTalker::Valid(ICharacter* p, ICharacter* player) // FUNCTION: SHH 0x10145440
{
	return p && !p->Ghosted() && p->GetAI() && p->GetAI()->Enabled() && p->m_SpeakerTag.Length() == 3 && !p->m_health.isDead && !p->IsDeathInitiated();
}


































































































































































































































































































































































































































































































































bool TDialogueEngine::PostInitiateCinematicTTP() // FUNCTION: SHH 0x10146bd0 // The virtual camera adaptor call needs byte verification.
{


	m_cameraAdaptor->OnBeginDialogue();
	return true;
}

bool TDialogueEngine::NoDialog(ICharacter* p) // FUNCTION: SHH 0x10146c00
{
	return false;
}




bool TDialogueEngine::DWN(ICharacter* p) // FUNCTION: SHH 0x10146c10
{
	return false;
}



bool TDialogueEngine::PGH(ICharacter* p) // FUNCTION: SHH 0x10146c20
{
	return p->DLG.m_lastHitDamage >= DIALOGUE_HEAVY_HIT_DAMAGE && (p->DLG.m_lastHitZone == HZ_Middle || p->DLG.m_lastHitZone == HZ_Low);
}



bool TDialogueEngine::PGR(ICharacter* p) // FUNCTION: SHH 0x10146c70
{
	return p->DLG.m_lastHitDamage > 0.0 && p->DLG.m_lastHitDamage < DIALOGUE_HEAVY_HIT_DAMAGE && (p->DLG.m_lastHitZone == HZ_Middle || p->DLG.m_lastHitZone == HZ_Low);
}



bool TDialogueEngine::PHH(ICharacter* p) // FUNCTION: SHH 0x10146ce0
{
	return p->DLG.m_lastHitDamage >= DIALOGUE_HEAVY_HIT_DAMAGE && p->DLG.m_lastHitZone == HZ_Head;
}



bool TDialogueEngine::PHR(ICharacter* p) // FUNCTION: SHH 0x10146d20
{
	return p->DLG.m_lastHitDamage > 0.0 && p->DLG.m_lastHitDamage < DIALOGUE_HEAVY_HIT_DAMAGE && p->DLG.m_lastHitZone == HZ_Head;
}



bool TDialogueEngine::DIE(ICharacter* p) // FUNCTION: SHH 0x10146d80
{
	return false;
}











bool TDialogueEngine::AMB(ICharacter* p) // FUNCTION: SHH 0x10146e60
{
	if (TGO::Rand(100.0f) <= 5.0 && !TGO::Cine_IsCutsceneRunning())
	{
		return p->CanPlayAmbientDialogue();
	}
	else
		return false;
}





bool TDialogueEngine::REP(ICharacter* p) // FUNCTION: SHH 0x10146eb0
{
	return false;
}











bool TDialogueEngine::FSE(ICharacter* p) // FUNCTION: SHH 0x10146f60
{
	return false;
}







bool TDialogueEngine::FHE(ICharacter* p) // FUNCTION: SHH 0x10146f70
{
	return false;
}








bool TDialogueEngine::BAT(ICharacter* p) // FUNCTION: SHH 0x10146f80
{
	// The flag name is inferred from the battle dialogue transition.
	enum { BATTLE_CATEGORY = 7 };
	return p->GetEnemy(false) && p->pState->IsCurCategory(BATTLE_CATEGORY) && !p->DLG.m_lastCategory.IsSet(BATTLE_CATEGORY);
}








bool TDialogueEngine::TNT(ICharacter* p) // FUNCTION: SHH 0x10147080
{
	return false;
}



















bool TDialogueEngine::TTP(ICharacter* p) // FUNCTION: SHH 0x10147090
{
	return false;
}















bool TDialogueEngine::GPI(ICharacter* p) // FUNCTION: SHH 0x101470a0
{
	return false;
}




bool TDialogueEngine::KIL(ICharacter* p) // FUNCTION: SHH 0x101470b0
{
	if (p->DLG.OldCommand != "KIL" && (gPlayer->m_health.isDead || gPlayer->IsDeathInitiated()) && p == gPlayer->GetEnemy(false))
	{
		p->DLG.Command = "KIL";
		return true;
	}
	return false;
}












bool TDialogueEngine::EHG(ICharacter* p) // FUNCTION: SHH 0x101471d0
{
	if (TGO::Rand(1.0f) < 0.4f)
		return false;

	return gOldVelLen > 200.0 && gNewVelLen < 40.0;
}



bool TDialogueEngine::EBL(ICharacter* p) // FUNCTION: SHH 0x10147240
{
	return false;
}



































bool TDialogueEngine::PawnSeesPlayer(ICharacter* p) // FUNCTION: SHH 0x101473d0
{
	TCollision first;
	return !TGO::TestCollision_LineTrace(first, TGO::GetEyeLocation(p), TGO::GetEyeLocation(gPlayer), 0.0f, 0x0c, 0, 0);
}



// FUNCTION: SHH 0x10148520 ??0TTalker@@QAE@ABU0@@Z



struct IObject;

// FUNCTION: SHH 0x10147dc0 ?Clear@?$TArray@PAUIObject@@@@QAEXXZ
// FUNCTION: SHH 0x10147e40 ?Remove@?$TArray@PAUIObject@@@@QAE_NH@Z

template void TArray<IObject*>::Clear();
template bool TArray<IObject*>::Remove(int);

// FUNCTION: SHH 0x10147eb0 ??0?$TArray@UTTalker@@@@QAE@XZ
template TArray<TTalker>::TArray();
// FUNCTION: SHH 0x10147f30 ?Clear@?$TArray@UTTalker@@@@QAEXXZ
template void TArray<TTalker>::Clear();
// FUNCTION: SHH 0x10147fd0 ?InsertAtIndex@?$TArray@UTTalker@@@@QAEXHABUTTalker@@@Z
template void TArray<TTalker>::InsertAtIndex(int, TTalker const&);
// FUNCTION: SHH 0x101480d0 ?At@?$TArray@UTTalker@@@@QAEAAUTTalker@@H@Z
template TTalker& TArray<TTalker>::At(int);
// FUNCTION: SHH 0x10148610 ?Expand@?$TArray@UTTalker@@@@AAEXH@Z
template void TArray<TTalker>::Expand(int);
// FUNCTION: SHH 0x101486b0 ?MoveToNewBuffer@?$TArray@UTTalker@@@@AAEXXZ
template void TArray<TTalker>::MoveToNewBuffer();
// STUB: SHH 0x101487f0 ?SetAllocLength@?$TArray@UTTalker@@@@QAEXH@Z
template void TArray<TTalker>::SetAllocLength(int);
// FUNCTION: SHH 0x10148950 ?Allocate@?$TArray@UTTalker@@@@CAPAUTTalker@@H@Z
template TTalker* TArray<TTalker>::Allocate(int);
// FUNCTION: SHH 0x10148a60 ?Erase@?$TArray@UTTalker@@@@QAEXPAUTTalker@@0@Z
template void TArray<TTalker>::Erase(TTalker*, TTalker*);
// FUNCTION: SHH 0x101481c0 ?Insert@?$TArray@UTTalker@@@@QAEPAUTTalker@@PAU2@ABU2@@Z
template TTalker* TArray<TTalker>::Insert(TTalker*, const TTalker&);
// FUNCTION: SHH 0x10148730 ??$MoveBackwards@PAUTTalker@@PAU1@@opt@@YAXPAUTTalker@@00@Z
template void opt::MoveBackwards<TTalker*, TTalker*>(TTalker*, TTalker*, TTalker*);
// FUNCTION: SHH 0x101489a0 ??$UninitializedCopy@PAUTTalker@@PAU1@@opt@@YAXPAUTTalker@@00@Z
template void opt::UninitializedCopy<TTalker*, TTalker*>(TTalker*, TTalker*, TTalker*);
// FUNCTION: SHH 0x10148b60 ??$Move@PAUTTalker@@PAU1@@opt@@YAXPAUTTalker@@00@Z
template void opt::Move<TTalker*, TTalker*>(TTalker*, TTalker*, TTalker*);

// FUNCTION: SHH 0x10147cb0 ??0TCollision@@QAE@XZ
