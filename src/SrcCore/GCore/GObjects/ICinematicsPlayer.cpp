#include "ICinematicsPlayer.h"
#include "InstanceManager.h"
#include "GO.h"
#include "ICharacter.h"
#include "TCinematics.h"




INSTANCE_IMPLEMENT(ICinematicsPlayer, IEntity) // FUNCTION: SHH 0x1075cfe0 // FUNCTION: SHH 0x1075cff0 // FUNCTION: SHH 0x1075d000 // FUNCTION: SHH 0x1075d010 // FUNCTION: SHH 0x1075d020

ICinematicsPlayer::ICinematicsPlayer() // STUB: SHH 0x1075d060 // Needs the preview render, player state, or sequence metadata.
{
	const unsigned int MANAGERFLAG_UNK80000 = 0x80000;
	managerFlags |= MANAGERFLAG_UNK8 | MANAGERFLAG_UNK80 | MANAGERFLAG_UNK80000;
	m_applyAutoMinTween = true;
	m_saveMinTween = true;



}

ICinematicsPlayer::~ICinematicsPlayer() // FUNCTION: SHH 0x1075d0e0
{
	delete m_pCinematics;
	m_pCinematics = 0;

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

void ICinematicsPlayer::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1075d460
{
	Parent::Tick(params);
	if (m_pPlayer->Cine_GetState() == CINESTATE_STOP && m_pPlayer->m_pCinematics == m_pCinematics)
	{
		m_pPlayer->m_pCinematics = 0;
	}

}

CINESTATE ICinematicsPlayer::Cine_Play(CINESTATE nNewState, bool bRelative) // STUB: SHH 0x1075d4c0 // Needs the preview state transition and loading path.
{
	// Needs the preview state transition and loading path.
	return CINESTATE_STOP;















































}

void ICinematicsPlayer::Cine_Tick(float fElapsed) // FUNCTION: SHH 0x1075d630
{
	if (m_pPlayer && m_pPlayer->m_pCinematics == m_pCinematics && m_pPlayer->Cine_GetState() == CINESTATE_DIRECTOR_PLAYING)
	{
		m_pPlayer->Cine_Tick(fElapsed);
	}
	else
	{
		Parent::Cine_Tick(fElapsed);
	}
}

bool ICinematicsPlayer::Cine_IsPlaying() // FUNCTION: SHH 0x1075dba0
{
	return m_pPlayer ? m_pPlayer->Cine_IsPlaying() : 0;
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
