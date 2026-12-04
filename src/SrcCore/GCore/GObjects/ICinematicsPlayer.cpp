#include "ICinematicsPlayer.h"
#include "InstanceManager.h"
#include "GO.h"
#include "ICharacter.h"





INSTANCE_IMPLEMENT(ICinematicsPlayer, IEntity) // FUNCTION: SHH 0x1075cfe0 // FUNCTION: SHH 0x1075cff0 // FUNCTION: SHH 0x1075d000 // FUNCTION: SHH 0x1075d010 // FUNCTION: SHH 0x1075d020

ICinematicsPlayer::ICinematicsPlayer() // STUB: SHH 0x1075d060 // Needs the preview render, player state, or sequence metadata.
{
	const unsigned int MANAGERFLAG_UNK80000 = 0x80000;
	managerFlags |= MANAGERFLAG_UNK8 | MANAGERFLAG_UNK80 | MANAGERFLAG_UNK80000;
	m_applyAutoMinTween = true;
	m_saveMinTween = true;



}

ICinematicsPlayer::~ICinematicsPlayer() // STUB: SHH 0x1075d0e0 // Needs the preview render, player state, or sequence metadata.
{



}

bool ICinematicsPlayer::Init() // FUNCTION: SHH 0x1075d1b0
{
	m_pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	return m_pPlayer && Parent::Init();

}



















bool ICinematicsPlayer::Cine_IsEventTypeSupported(int nType) // STUB: SHH 0x1075d3f0 // Needs the event type restriction and actor delegation.
{
	// Needs the event type restriction and actor delegation.
	return false;

}

void ICinematicsPlayer::Tick(const TGTickParams& params) // STUB: SHH 0x1075d460 // Needs the preview render, player state, or sequence metadata.
{






}

CINESTATE ICinematicsPlayer::Cine_Play(CINESTATE nNewState, bool bRelative) // STUB: SHH 0x1075d4c0 // Needs the preview state transition and loading path.
{
	// Needs the preview state transition and loading path.
	return CINESTATE_STOP;















































}

void ICinematicsPlayer::Cine_Tick(float fElapsed) // STUB: SHH 0x1075d630 // Needs the preview render, player state, or sequence metadata.
{



}


bool ICinematicsPlayer::Cine_IsPlaying() // STUB: SHH 0x1075dba0 // Needs the preview render, player state, or sequence metadata.
{
	return m_pPlayer ? m_pPlayer->Cine_IsPlaying() : false;
}

void ICinematicsPlayer::GatherSequences(TSequenceUsageTracker* pSequences) // STUB: SHH 0x1075d6c0 // Needs the preview render, player state, or sequence metadata.
{








}





void ICinematicsPlayer::Prop_Serialize() // STUB: SHH 0x1075d720 // Needs the preview render, player state, or sequence metadata.
{










}

// STUB: SHH 0x1075d210 (no PDB evidence: ?SlayEd_QueryDrawInfo@ICinematicsPlayer@@UAEXAAU?$TArray@PAUTInstRenderData@@@@@Z) // Needs the preview render, player state, or sequence metadata.




// Compiler-generated in this object:
// FUNCTION: SHH 0x1075db60 ??_EICinematicsPlayer@@UAEPAXI@Z
// FUNCTION: SHH 0x1075df50 ??_E?$TScriptDefTemplate@UICinematicsPlayer@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1075dc00 ?CreateInstance@?$TScriptDefTemplate@UICinematicsPlayer@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x1075dd80 ?GetTypeInfo@?$TScriptDefTemplate@UICinematicsPlayer@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1075ddb0 ?CreateDefaultInstance@?$TScriptDefTemplate@UICinematicsPlayer@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x1075db40 ?GetAnimPreview@ICinematicsPlayer@@UAEPAUTAnimPreview@@XZ

void ICinematicsPlayer::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList)
{
	// Needs the editor preview draw list and model link.
}

int ICinematicsPlayer::SlayEd_Tick(float fElapsed) // FUNCTION: SHH 0x1075d7e0
{
	Parent::SlayEd_Tick(fElapsed);
	m_animPreview.Tick(fElapsed);
	return 0;
}
