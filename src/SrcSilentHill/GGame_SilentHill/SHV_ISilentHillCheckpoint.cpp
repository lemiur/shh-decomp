#include "SHV_ISilentHillCheckpoint.h"
#include "InstanceManager.h"
































INSTANCE_IMPLEMENT(ISilentHillCheckpoint, IPointSpawnPlayer) // FUNCTION: SHH 0x10e325a0 // FUNCTION: SHH 0x10e325b0 // FUNCTION: SHH 0x10e325c0 // FUNCTION: SHH 0x10e325d0 // FUNCTION: SHH 0x10e325e0








ISilentHillCheckpoint::ISilentHillCheckpoint() // FUNCTION: SHH 0x10e32620
{
	m_radius = 36.0f;
	m_height = 64.0f;
	m_bSilent = false;
	m_bSpawningPlayer = false;
	m_bTriggerOnlyOnce = true;
	m_bTriggered = false;
	m_bIgnoreBound = false;
	managerFlags |= MANAGERFLAG_UNK40;
}

// body not recovered: ISilentHillCheckpoint::Init (needs IPointSpawnPlayer::Init)

void ISilentHillCheckpoint::CreateBound() // STUB: SHH 0x10e326e0
{
	// blocked: body not recovered; unit vtables MISMATCH (IPointSpawnPlayer is partial in IPoint.h)

	// statement
}

void ISilentHillCheckpoint::Trigger() // STUB: SHH 0x10e328f0
{
	// blocked: body not recovered; unit vtables MISMATCH (IPointSpawnPlayer is partial in IPoint.h)

	// statement


	// statement

	// statement
}

void ISilentHillCheckpoint::Event_Touch(const TEventParams_Touch& params) // STUB: SHH 0x10e32940
{


	// blocked: body not recovered; unit vtables MISMATCH (IPointSpawnPlayer is partial in IPoint.h)


	// statement


	// statement


	// statement

	// statement
	// statement


	// statement


	// statement
}

// body not recovered: ISilentHillCheckpoint::SerializePersistentData

void ISilentHillCheckpoint::SendMessageToUserInterface() // FUNCTION: SHH 0x10e32a10
{
	// blocked: scores MATCH in match.exe; unit vtables MISMATCH (IPointSpawnPlayer is partial in IPoint.h), so it stays STUB



}

void ISilentHillCheckpoint::SaveCheckpoint() // STUB: SHH 0x10e32a20
{


	// blocked: body not recovered; unit vtables MISMATCH (IPointSpawnPlayer is partial in IPoint.h)
	// statement
	// statement


	// statement

	// statement
}

void ISilentHillCheckpoint::SpawnPlayer(ICharacter* pPlayer) // STUB: SHH 0x10e32b00
{
	// blocked: body not recovered; unit vtables MISMATCH (IPointSpawnPlayer is partial in IPoint.h)
}


void ISilentHillCheckpoint::Prop_Serialize() // STUB: SHH 0x10e32b30
{
	// blocked: body not recovered; unit vtables MISMATCH (IPointSpawnPlayer is partial in IPoint.h)
	// statement
	// statement
	// statement
	// statement
	// statement
}

void ISilentHillCheckpoint::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // STUB: SHH 0x10e32c60
{
	// blocked: body not recovered; unit vtables MISMATCH (IPointSpawnPlayer is partial in IPoint.h)

	// statement

	// statement
	// statement
}

// body not recovered: ISilentHillCheckpoint::SlayEd_QueryDrawSpriteID




INSTANCE_IMPLEMENT(ISilentHillSavePoint, ISilentHillCheckpoint) // FUNCTION: SHH 0x10e32e20 // FUNCTION: SHH 0x10e32e30 // FUNCTION: SHH 0x10e32e40 // FUNCTION: SHH 0x10e32e50 // FUNCTION: SHH 0x10e32e60


ISilentHillSavePoint::ISilentHillSavePoint() // STUB: SHH 0x10e32ea0
{
	// blocked: body not recovered; unit vtables MISMATCH (IPointSpawnPlayer is partial in IPoint.h)
}

void ISilentHillSavePoint::Prop_Serialize() // STUB: SHH 0x10e32ee0
{
	// blocked: body not recovered; unit vtables MISMATCH (IPointSpawnPlayer is partial in IPoint.h)




	// statement
	// statement

}

void ISilentHillSavePoint::Tick(const TGTickParams& params) // STUB: SHH 0x10e32f40
{
	// blocked: body not recovered; unit vtables MISMATCH (IPointSpawnPlayer is partial in IPoint.h)

	// statement


	// statement


	// statement


	// statement




	// statement



	// statement

	// statement


	// statement





	// statement

	// statement



	// statement

	// statement

	// statement
	// statement


	// statement

	// statement





	// statement

}

void ISilentHillSavePoint::Event_Touch(const TEventParams_Touch& params) // STUB: SHH 0x10e33110
{
	// blocked: body not recovered; unit vtables MISMATCH (IPointSpawnPlayer is partial in IPoint.h)

	// statement


	// statement


	// statement


	// statement
}

void ISilentHillSavePoint::Event_UnTouch(const TEventParams_UnTouch& params) // STUB: SHH 0x10e33170
{


	// blocked: body not recovered; unit vtables MISMATCH (IPointSpawnPlayer is partial in IPoint.h)


	// statement
}

void ISilentHillSavePoint::Activate() // STUB: SHH 0x10e331a0
{
	// blocked: body not recovered; unit vtables MISMATCH (IPointSpawnPlayer is partial in IPoint.h)

	// statement
}

void ISilentHillSavePoint::Deactivate() // STUB: SHH 0x10e33290
{
	// blocked: body not recovered; unit vtables MISMATCH (IPointSpawnPlayer is partial in IPoint.h)

	// statement
}

// body not recovered: ISilentHillSavePoint::IsActive

void ISilentHillSavePoint::LaunchSaveScreen() // STUB: SHH 0x10e33370
{
	// blocked: body not recovered; unit vtables MISMATCH (IPointSpawnPlayer is partial in IPoint.h)
}

// body not recovered: ISilentHillSavePoint::SlayEd_QueryDrawSpriteID




INSTANCE_IMPLEMENT(ISilentHillGameOver, IEntity) // FUNCTION: SHH 0x10e333a0 // FUNCTION: SHH 0x10e333b0 // FUNCTION: SHH 0x10e333c0 // FUNCTION: SHH 0x10e333d0 // FUNCTION: SHH 0x10e333e0

void ISilentHillGameOver::Trigger() // STUB: SHH 0x10e33420
{
	// blocked: body not recovered; unit vtables MISMATCH (IPointSpawnPlayer is partial in IPoint.h)
	// statement
}

void ISilentHillGameOver::Prop_Serialize() // STUB: SHH 0x10e33450
{
	// blocked: body not recovered; unit vtables MISMATCH (IPointSpawnPlayer is partial in IPoint.h)
	// statement
}

const char* ISilentHillGameOver::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10e334b0
{
	return "game_over";
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10e339d0 ??_GISilentHillCheckpoint@@UAEPAXI@Z
// FUNCTION: SHH 0x10e33bc0 ??_EISilentHillSavePoint@@UAEPAXI@Z
// FUNCTION: SHH 0x10e33fc0 ??_E?$TScriptDefTemplate@UISilentHillCheckpoint@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e34360 ??_E?$TScriptDefTemplate@UISilentHillSavePoint@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e34850 ??_E?$TScriptDefTemplate@UISilentHillGameOver@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10e348a0 ??_GISilentHillGameOver@@UAEPAXI@Z

// FUNCTION: SHH 0x10e33c70 ?CreateInstance@?$TScriptDefTemplate@UISilentHillCheckpoint@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillCheckpoint>::CreateInstance();
// FUNCTION: SHH 0x10e33df0 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillCheckpoint@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ISilentHillCheckpoint>::GetTypeInfo();
// FUNCTION: SHH 0x10e33e20 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillCheckpoint@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillCheckpoint>::CreateDefaultInstance();
// FUNCTION: SHH 0x10e34010 ?CreateInstance@?$TScriptDefTemplate@UISilentHillSavePoint@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillSavePoint>::CreateInstance();
// FUNCTION: SHH 0x10e34190 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillSavePoint@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ISilentHillSavePoint>::GetTypeInfo();
// FUNCTION: SHH 0x10e341c0 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillSavePoint@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillSavePoint>::CreateDefaultInstance();
// FUNCTION: SHH 0x10e343b0 ?CreateInstance@?$TScriptDefTemplate@UISilentHillGameOver@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillGameOver>::CreateInstance();
// FUNCTION: SHH 0x10e34530 ?GetTypeInfo@?$TScriptDefTemplate@UISilentHillGameOver@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ISilentHillGameOver>::GetTypeInfo();
// FUNCTION: SHH 0x10e34560 ?CreateDefaultInstance@?$TScriptDefTemplate@UISilentHillGameOver@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISilentHillGameOver>::CreateDefaultInstance();
