#include "XMLHeader.h"
#include "ICinematicsPlayer.h"
#include "InstanceManager.h"
#include "GO.h"
#include "ICharacter.h"
#include "TCinematics.h"
#include "../SequenceUsageTracker.h"
#include "../TGCoreInterface.h"
#include "TInstRenderData.h"

INSTANCE_IMPLEMENT(ICinematicsPlayer, IEntity) // FUNCTION: SHH 0x1075cfe0 // FUNCTION: SHH 0x1075cff0 // FUNCTION: SHH 0x1075d000 // FUNCTION: SHH 0x1075d010 // FUNCTION: SHH 0x1075d020
// Starts with the minimum animation blend time applied, like a normal character.
ICinematicsPlayer::ICinematicsPlayer() // FUNCTION: SHH 0x1075d060
{

	managerFlags |= MANAGERFLAG_UNK8 | MANAGERFLAG_UNK80 | 0x80000;
	m_applyAutoMinTween = true;
	m_saveMinTween = true;



}
// Deletes the cinematics this stand-in owns.
ICinematicsPlayer::~ICinematicsPlayer() // FUNCTION: SHH 0x1075d0e0
{
	delete m_pCinematics;
	m_pCinematics = 0;

}
// Finds the player character that will act out the cinematics. Fails if there is no player yet.
bool ICinematicsPlayer::Init() // FUNCTION: SHH 0x1075d1b0
{
	m_pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	return m_pPlayer && Parent::Init();

}
// Shows the default player mesh in the editor, so that designers can see where the player will stand.
void ICinematicsPlayer::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x1075d210
{
	TFileName file;
	if (TGCoreInterface::GetGCoreInterface()->GetDefaultPlayerMeshPath(file))
	{
		dList.Add(new TInstRenderDataMesh(file.GetPath(), file.GetFile(REMOVE_EXT), false, 0));
		if (dList.Length() == 0)
			dList.Add(new TInstRenderDataDefault());
	}
	IObject::SlayEd_QueryDrawInfo(dList);
}





// Accepts the event types that need a character: animation, facial, extended facial, dialog, interpolation
// reset and ghost events, besides those that any object supports.
bool ICinematicsPlayer::Cine_IsEventTypeSupported(int nType) // FUNCTION: SHH 0x1075d3f0
{

	return nType == 0x4e27 || nType == 0x4e25 || nType == 0x4e24 || nType == 0x4e23 || nType == 0x4e26 || nType == 0x2711 || IObject::Cine_IsEventTypeSupported(nType);

}
// Takes its cinematics back from the player once the player has stopped playing them.
void ICinematicsPlayer::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1075d460
{
	Parent::Tick(params);
	if (m_pPlayer->Cine_GetState() == CINESTATE_STOP && m_pPlayer->m_pCinematics == m_pCinematics)
	{
		m_pPlayer->m_pCinematics = 0;
	}

}
// Lends its cinematics to the player character to play, or stops them and takes them back.
CINESTATE ICinematicsPlayer::Cine_Play(CINESTATE nNewState, bool bRelative) // FUNCTION: SHH 0x1075d4c0
{
	CINESTATE nReturn = CINESTATE_STOP;

	if (m_pPlayer)
	{
		switch (nNewState)
		{
		case CINESTATE_STOP:
			{
				if (m_pPlayer->m_pCinematics == m_pCinematics)
				{
					m_pPlayer->Cine_Play(CINESTATE_STOP, bRelative);
					m_pPlayer->m_pCinematics = 0;
					m_pPlayer->m_applyAutoMinTween = m_saveMinTween;
				}
			}
			break;

		case CINESTATE_PLAY:
		case CINESTATE_DIRECTOR_PLAYING:
			{
				if (m_pPlayer->m_pCinematics && m_pPlayer->m_pCinematics != m_pCinematics)
				{
					m_pPlayer->Cine_Play(CINESTATE_STOP, false);
				}

				m_pPlayer->m_pCinematics = m_pCinematics;
				nReturn = m_pPlayer->Cine_Play(nNewState, bRelative);
				m_saveMinTween = m_pPlayer->m_applyAutoMinTween;
				m_pPlayer->m_applyAutoMinTween = m_applyAutoMinTween;
			}
			break;
		}
	}

	return nReturn;
}
// Advances the player while a director is running these cinematics. Otherwise ticks this object's own.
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
// Returns true while the player character is playing any cinematic, not only one from this object.
inline bool ICinematicsPlayer::Cine_IsPlaying() // FUNCTION: SHH 0x1075dba0
{
	return m_pPlayer ? m_pPlayer->Cine_IsPlaying() : 0;
}
// Reports the animation sequences these cinematics use, counted against the player's mesh.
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



// Exposes the minimum blend time option. In the editor it also exposes the settings of the animation preview,
// which uses the default player script.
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
















// Compiler-generated in this object:
// FUNCTION: SHH 0x1075db60 ??_EICinematicsPlayer@@UAEPAXI@Z
// FUNCTION: SHH 0x1075df50 ??_E?$TScriptDefTemplate@UICinematicsPlayer@@@@UAEPAXI@Z
// FUNCTION: SHH 0x1075dc00 ?CreateInstance@?$TScriptDefTemplate@UICinematicsPlayer@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x1075dd80 ?GetTypeInfo@?$TScriptDefTemplate@UICinematicsPlayer@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1075ddb0 ?CreateDefaultInstance@?$TScriptDefTemplate@UICinematicsPlayer@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x1075db40 ?GetAnimPreview@ICinematicsPlayer@@UAEPAUTAnimPreview@@XZ
// Advances the animation preview in the editor.
int ICinematicsPlayer::SlayEd_Tick(float fElapsed) // FUNCTION: SHH 0x1075d7e0
{
	Parent::SlayEd_Tick(fElapsed);
	m_animPreview.Tick(fElapsed);
	return 0;
}
