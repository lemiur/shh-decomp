#include "ICinematicsPlayer.h"
#include "InstanceManager.h"
#include "GO.h"
#include "ICharacter.h"
#include "TCinematics.h"

#include "../SequenceUsageTracker.h"
#include "../TGCoreInterface.h"

INSTANCE_IMPLEMENT(ICinematicsPlayer, IEntity) // FUNCTION: SHH 0x1075cfe0 // FUNCTION: SHH 0x1075cff0 // FUNCTION: SHH 0x1075d000 // FUNCTION: SHH 0x1075d010 // FUNCTION: SHH 0x1075d020

ICinematicsPlayer::ICinematicsPlayer() // FUNCTION: SHH 0x1075d060
{

	managerFlags |= MANAGERFLAG_UNK8 | MANAGERFLAG_UNK80 | 0x80000;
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



















bool ICinematicsPlayer::Cine_IsEventTypeSupported(int nType) // FUNCTION: SHH 0x1075d3f0
{

	return nType == 0x4e27 || nType == 0x4e25 || nType == 0x4e24 || nType == 0x4e23 || nType == 0x4e26 || nType == 0x2711 || IObject::Cine_IsEventTypeSupported(nType);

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

void ICinematicsPlayer::GatherSequences(TSequenceUsageTracker* pSequences) // FUNCTION: SHH 0x1075d6c0
{
	IObject::GatherSequences(pSequences);
	if (m_pCinematics && TGO::GetPlayer())
	{
		pSequences->Mesh_Begin((ICharacter*)TGO::GetPlayer());
		m_pCinematics->GatherSequences(pSequences);
		pSequences->Mesh_End();
	}

}





void ICinematicsPlayer::Prop_Serialize() // FUNCTION: SHH 0x1075d720
{
	IObject::Prop_Serialize();
	GetClassScriptDef()->Prop_AddBool("Apply min anim tween?", m_applyAutoMinTween, 0);

	if (TGO::RunningEditor())
	{
		TString script;
		if (TGCoreInterface::GetGCoreInterface()->GetDefaultPlayerScript(script))
			m_animPreview.Prop_Serialize(GetClassScriptDef(), script);
	}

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
