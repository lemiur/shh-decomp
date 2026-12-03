#include "ICharacterGoto.h"
#include "InstanceManager.h"
#include "AI.h"




















INSTANCE_IMPLEMENT(ICharacterGoto, IAIHint) // FUNCTION: SHH 0x107541b0 // FUNCTION: SHH 0x107541c0 // FUNCTION: SHH 0x107541d0 // FUNCTION: SHH 0x107541e0 // FUNCTION: SHH 0x107541f0 // Script registration and instance size await matching.









































































ICharacterGoto::ICharacterGoto() // FUNCTION: SHH 0x10754230 // Array construction and member-initialization unwind states await matching.
	: m_bKillOffScreen(false), m_bWaitingForKill(false)
{
	m_bKill = false;
	m_pTriggeredWhenReached = static_cast<IObject*>(0);
	m_pNextPoint = static_cast<ICharacterGoto*>(0);

	m_taskFlags &= ~TASKFLAG_AllowAttacking;
	m_taskFlags &= ~TASKFLAG_CancelIfAttacked;
	m_nSkipAction = SKIP_NONE;
	m_bInitSkipLocation = true;
	managerFlags = MANAGERFLAG_UNK80;
	m_eHintType = HINTTYPE_CharacterGoto;
	m_bObeyFacing = false;
}
void ICharacterGoto::SerializeProperties(TArchive& aArchive) // FUNCTION: SHH 0x10754420 // The controller and base serialization calls await matching.
{
	controller.Serialize();
	IAIHint::SerializeProperties(aArchive);
}


































const char* ICharacterGoto::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x10754a00 // The sprite string referent awaits matching.
{
	return "CharacterGoto";
}



































TString ICharacterGoto::GetSequence() // FUNCTION: SHH 0x10754c50 // The controller's returned string awaits matching.
{
	return controller.GetSequence();
}










































































































































































void ICharacterGoto::Pausing(ICharacter* pCharacter) // FUNCTION: SHH 0x10755490 // The virtual TriggerWhenReached call awaits matching.
{
	TriggerWhenReached(pCharacter);
}



















void ICharacterGoto::HandleArrival(TAI* pAI) // FUNCTION: SHH 0x10755590 // The base arrival call awaits matching.
{
	IAIHint::HandleArrival(pAI);
}

void ICharacterGoto::HandleUseComplete(TAI* pAI) // STUB: SHH 0x107555b0 // The next-point instance-pointer expansion and virtual targets await matching.
{
	IAIHint::HandleUseComplete(pAI);

	OnReachedGoto(pAI->GetCharacter());

	if (m_pNextPoint)
		m_pNextPoint->TriggerCharacter(pAI->GetCharacter());
}



































































































ICharacter* ICharacterGoto::GetPrimaryCharacter() const // FUNCTION: SHH 0x10755870 // The array access and instance-pointer expansion await matching.
{
	if (m_dTaskCharacters.Length() > 0)
		return m_dTaskCharacters[0];

	return 0;
}





















































// STUB: SHH 0x10754450 ?Prop_Serialize@ICharacterGoto@@UAEXXZ // The character-goto behavior, property bindings or generated body needs retail verification.
// STUB: SHH 0x10754590 ?SlayEd_QueryDrawInfo@ICharacterGoto@@UAEXAAU?$TArray@PAUTInstRenderData@@@@@Z // The character-goto behavior, property bindings or generated body needs retail verification.
// STUB: SHH 0x10754a10 ?Init@ICharacterGoto@@UAE_NXZ // The character-goto behavior, property bindings or generated body needs retail verification.
// STUB: SHH 0x10754bb0 ?AddFactoryCharacter@ICharacterGoto@@UAEXPAUICharacter@@@Z // The character-goto behavior, property bindings or generated body needs retail verification.
// STUB: SHH 0x10754c90 ?TriggerCharacter@ICharacterGoto@@UAEXPAUICharacter@@@Z // The character-goto behavior, property bindings or generated body needs retail verification.
// STUB: SHH 0x10754d10 ?Trigger@ICharacterGoto@@UAEXXZ // The character-goto behavior, property bindings or generated body needs retail verification.
// STUB: SHH 0x10754db0 ?Activate@ICharacterGoto@@UAE_NPAUICharacter@@@Z // The character-goto behavior, property bindings or generated body needs retail verification.
// STUB: SHH 0x10754e70 ?ResetOneTimeEvents@ICharacterGoto@@UAEXPAUICharacter@@@Z // The character-goto behavior, property bindings or generated body needs retail verification.
// STUB: SHH 0x10754f50 ?Deactivate@ICharacterGoto@@UAE_NPAUICharacter@@@Z // The character-goto behavior, property bindings or generated body needs retail verification.
// STUB: SHH 0x10754fd0 ?UnTrigger@ICharacterGoto@@UAEXXZ // The character-goto behavior, property bindings or generated body needs retail verification.
// STUB: SHH 0x10755060 ?Tick@ICharacterGoto@@UAEXABUTGTickParams@@@Z // The character-goto behavior, property bindings or generated body needs retail verification.
// STUB: SHH 0x10755200 ?SkipLocation@ICharacterGoto@@UAE?AUTMatrix4@@PAUICharacter@@@Z // The character-goto behavior, property bindings or generated body needs retail verification.
// STUB: SHH 0x10755370 ?StopMoving@ICharacterGoto@@UAEXPAUICharacter@@@Z // The character-goto behavior, property bindings or generated body needs retail verification.
// STUB: SHH 0x107554c0 ?TriggerWhenReached@ICharacterGoto@@UAEXPAUICharacter@@@Z // The character-goto behavior, property bindings or generated body needs retail verification.
// STUB: SHH 0x10755630 ?OnReachedGoto@ICharacterGoto@@UAEXPAUICharacter@@@Z // The character-goto behavior, property bindings or generated body needs retail verification.
// STUB: SHH 0x107558c0 ?OnSkip@ICharacterGoto@@UAEXPAUICharacter@@@Z // The character-goto behavior, property bindings or generated body needs retail verification.
// STUB: SHH 0x10755980 ?GetDebugWatchInfo@ICharacterGoto@@UAE_NAAU?$TArray@UTWatchText@@@@IAAUTVector@@@Z // The character-goto behavior, property bindings or generated body needs retail verification.
// STUB: SHH 0x10755ab0 ?GatherSequences@ICharacterGoto@@UAEXPAUTSequenceUsageTracker@@@Z // The character-goto behavior, property bindings or generated body needs retail verification.
// FUNCTION: SHH 0x10756420 ??_EICharacterGoto@@UAEPAXI@Z // The character-goto behavior, property bindings or generated body needs retail verification.
// FUNCTION: SHH 0x10756460 ??1ICharacterGoto@@UAE@XZ // The character-goto behavior, property bindings or generated body needs retail verification.
// STUB: SHH 0x10756580 ?FindItem@?$TArray@U?$IInstancePtr@UICharacter@@@@@@QBE_NABU?$IInstancePtr@UICharacter@@@@AAH@Z
template bool TArray<IInstancePtr<ICharacter> >::FindItem(const IInstancePtr<ICharacter>&, int&) const;
// STUB: SHH 0x10756620 ??$Prop_AddInstPtr@UICharacterGoto@@@TScriptDef@@QAEPAUTProperty@@PBDAAU?$IInstancePtr@UICharacterGoto@@@@G@Z // The character-goto behavior, property bindings or generated body needs retail verification.
// FUNCTION: SHH 0x107566e0 ?CreateInstance@?$TScriptDefTemplate@UICharacterGoto@@@@UAEPAUIInstance@@XZ // The character-goto behavior, property bindings or generated body needs retail verification.
// FUNCTION: SHH 0x10756860 ?GetTypeInfo@?$TScriptDefTemplate@UICharacterGoto@@@@UAE?AUTTypeInfoPrim@@XZ // The character-goto behavior, property bindings or generated body needs retail verification.
// FUNCTION: SHH 0x10756890 ?CreateDefaultInstance@?$TScriptDefTemplate@UICharacterGoto@@@@MAEPAUIInstance@@XZ // The character-goto behavior, property bindings or generated body needs retail verification.
// FUNCTION: SHH 0x10756a30 ??_G?$TScriptDefTemplate@UICharacterGoto@@@@UAEPAXI@Z // The character-goto behavior, property bindings or generated body needs retail verification.
