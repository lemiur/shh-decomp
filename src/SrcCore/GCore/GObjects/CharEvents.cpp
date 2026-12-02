#include "CharEvents.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "../GSound.h"
#include <string.h>












































void TCharEvent_LoadSound::Init(TCharEventManager* pParent) // STUB: SHH 0x10723140
{
	// statement

	// statement

	// statement

	// statement



	// statement
	// statement


	// statement


}



void TCharEvent_LoadSound::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10723280
{

}

















void TCharEvent_LoadFX::PreCache() // STUB: SHH 0x10723360
{
}




void TCharEvent_LoadFX::Init(TCharEventManager* pParent) // STUB: SHH 0x10723380
{
	// statement

	// statement
	// statement

	// statement


}



void TCharEvent_LoadFX::InitInLevel(TCharEventManager* pParent) // STUB: SHH 0x10723440
{
	// statement
	// statement


	// statement

	// statement

	// statement

	// statement


	// statement

	// statement


}



void TCharEvent_LoadFX::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10723610
{

	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
}
























TCharEvent_Sequence::TCharEvent_Sequence() // STUB: SHH 0x107236b0
{
}



TCharEvent_Sequence::~TCharEvent_Sequence() // STUB: SHH 0x10723740
{
	// statement
	// statement
	// statement
}



void TCharEvent_Sequence::Init(TCharEventManager* pParent) // STUB: SHH 0x10723820
{

	// statement
	// statement
	// statement

	// statement
	// statement

	// statement
}



void TCharEvent_Sequence::InitInLevel(TCharEventManager* pParent) // STUB: SHH 0x107238d0
{
	// statement
	// statement
}



void TCharEvent_Sequence::FrameTick(int tick, TCharEventManager* pParent) // STUB: SHH 0x10723930
{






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



void TCharEvent_Sequence::OnEnter(TCharEventManager* pParent) // STUB: SHH 0x10723a70
{
	// statement
	// statement
	// statement
}



void TCharEvent_Sequence::OnExit(TCharEventManager* pParent) // STUB: SHH 0x10723b00
{
	// statement
	// statement
	// statement
}



TCharEvent_TickEvent* TCharTickEventController::operator()(TXMLPropertyFormatter& f, const char* name) const // STUB: SHH 0x10727830
{
	if (_stricmp(name, "CharEvent_AICounterOffer") == 0) return new TCharEvent_AICounterOffer();
	if (_stricmp(name, "CharEvent_ChangeVelocity") == 0) return new TCharEvent_ChangeVelocity();
	if (_stricmp(name, "CharEvent_AINotifySound") == 0) return new TCharEvent_AINotifySound();
	if (_stricmp(name, "CharEvent_ExecuteScript") == 0) return new TCharEvent_ExecuteScript();
	if (_stricmp(name, "CharEvent_ItemCollision") == 0) return new TCharEvent_ItemCollision();
	if (_stricmp(name, "CharEvent_StopFootstep") == 0) return new TCharEvent_StopFootstep();
	if (_stricmp(name, "CharEvent_ChangeHealth") == 0) return new TCharEvent_ChangeHealth();
	if (_stricmp(name, "CharEvent_SetAnimSpeed") == 0) return new TCharEvent_SetAnimSpeed();
	if (_stricmp(name, "CharEvent_TriggerFX") == 0) return new TCharEvent_TriggerFX();
	if (_stricmp(name, "CharEvent_StopSound") == 0) return new TCharEvent_StopSound();
	if (_stricmp(name, "CharEvent_PlaySound") == 0) return new TCharEvent_PlaySound();
	if (_stricmp(name, "CharEvent_Footstep") == 0) return new TCharEvent_Footstep();
	return 0;
}



void TCharEvent_Sequence::InGameSequenceEditorDeleteEvent(TCharEvent_TickEvent* pOldEvent) // STUB: SHH 0x10723b90
{
	// statement



	// statement

	// statement
	// statement
}

void TCharEvent_Sequence::InGameSequenceEditorRequestReSort() // STUB: SHH 0x10723c10
{
	// statement
}

void TCharEvent_Sequence::InGameSequenceEditorAddEvent(TCharEvent_TickEvent* pNewEvent) // STUB: SHH 0x10723c30
{
	// statement
	// statement
	// statement
}



void TCharEvent_Sequence::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10723c70
{

	// statement
	// statement

	// statement
}



void TCharEvent_TickEvent::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10723ce0
{






	// statement
	// statement
	// statement
	// statement

	// statement
	// statement
	// statement
}





void TCharEvent_PlaySound::Event_Trigger(TCharEventManager* pParent) // STUB: SHH 0x10723e00
{
	// statement

	// statement


	// statement

	// statement

	// statement
	// statement


	// statement

	// statement


}



void TCharEvent_PlaySound::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10723f70
{
	// statement

	// statement
	// statement
	// statement
	// statement
	// statement
}





void TCharEvent_AINotifySound::Event_Trigger(TCharEventManager* pParent) // STUB: SHH 0x10723ff0
{


	// statement






	// statement

	// statement
	// statement


	// statement
	// statement











	// statement

	// statement
}



void TCharEvent_AINotifySound::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10724100
{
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

void TCharEvent_AINotifySound::TXMLMoveCondition::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10724320
{





	// statement
	// statement
	// statement

	// statement
	// statement


	// statement

	// statement



	// statement


}




void TCharEvent_StopSound::Event_Trigger(TCharEventManager* pParent) // STUB: SHH 0x10724410
{
	// statement
	// statement
}



void TCharEvent_StopSound::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10724450
{
	// statement
	// statement
}





TCharEvent_Footstep::TCharEvent_Footstep() // STUB: SHH 0x10724490
{
}



void TCharEvent_Footstep::Event_Trigger(TCharEventManager* pParent) // STUB: SHH 0x10724560
{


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



void TCharEvent_Footstep::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10724800
{
	// statement

	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
}




void TCharEvent_StopFootstep::Event_Trigger(TCharEventManager* pParent) // STUB: SHH 0x107248b0
{
	// statement
	// statement
}



void TCharEvent_StopFootstep::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10724920
{
	// statement
	// statement
}




void TCharEvent_TriggerFX::Event_Trigger(TCharEventManager* pParent) // STUB: SHH 0x10724960
{
	// statement

	// statement
	// statement

	// statement

}



void TCharEvent_TriggerFX::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x107249d0
{
	// statement
	// statement




	// statement
	// statement

	// statement

	// statement

	// statement




}




void TCharEvent_ExecuteScript::Event_Trigger(TCharEventManager* pParent) // STUB: SHH 0x10724a90
{
	// statement
	// statement
}



void TCharEvent_ExecuteScript::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10724b20
{
	// statement
	// statement
	// statement
}





TCharEvent_ItemCollision::TCharEvent_ItemCollision() // STUB: SHH 0x10724b70
{
}



void TCharEvent_ItemCollision::Event_Trigger(TCharEventManager* pParent) // STUB: SHH 0x10724c00
{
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



void TCharEvent_ItemCollision::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10724d20
{
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
	// statement
}





TCharEvent_ChangeVelocity::TCharEvent_ChangeVelocity() // STUB: SHH 0x10724dd0
{
}



void TCharEvent_ChangeVelocity::Event_Trigger(TCharEventManager* pParent) // STUB: SHH 0x10724e70
{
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



void TCharEvent_ChangeVelocity::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10725050
{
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




void TCharEvent_ChangeHealth::Event_Trigger(TCharEventManager* pParent) // STUB: SHH 0x10725120
{
}




void TCharEvent_ChangeHealth::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10725160
{
	// statement
	// statement
}





TCharEvent_SetAnimSpeed::TCharEvent_SetAnimSpeed() // STUB: SHH 0x107251a0
{
}



void TCharEvent_SetAnimSpeed::Event_Trigger(TCharEventManager* pParent) // STUB: SHH 0x10725200
{
}




void TCharEvent_SetAnimSpeed::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10725240
{
	// statement
	// statement
}





TCharEvent_AICounterOffer::TCharEvent_AICounterOffer() // STUB: SHH 0x10725280
{
}



void TCharEvent_AICounterOffer::Event_Trigger(TCharEventManager* pParent) // STUB: SHH 0x10725310
{
	// statement
	// statement
}



void TCharEvent_AICounterOffer::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10725390
{
	// statement
	// statement
	// statement
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10725f20 ??_ETCharEvent_Sequence@@UAEPAXI@Z
// FUNCTION: SHH 0x107260e0 ??_ETCharEvent_TickEvent@@UAEPAXI@Z
// FUNCTION: SHH 0x10726120 ??1TCharEvent_TickEvent@@UAE@XZ
// FUNCTION: SHH 0x10726260 ??_ETCharEvent_Footstep@@UAEPAXI@Z
// FUNCTION: SHH 0x107262a0 ??1TCharEvent_Footstep@@UAE@XZ
// FUNCTION: SHH 0x10726460 ??_ETCharEvent_ItemCollision@@UAEPAXI@Z
// FUNCTION: SHH 0x107265c0 ??_ETCharEvent_ChangeVelocity@@UAEPAXI@Z
// FUNCTION: SHH 0x10726720 ??_GTCharEvent_SetAnimSpeed@@UAEPAXI@Z
// FUNCTION: SHH 0x10726880 ??_GTCharEvent_AICounterOffer@@UAEPAXI@Z
// FUNCTION: SHH 0x107271d0 ??_E?$TArray@PAUTCharEvent_TickEvent@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10728310 ??_GTCharEvent_PlaySound@@UAEPAXI@Z
// FUNCTION: SHH 0x107285c0 ??_ETCharEvent_AINotifySound@@UAEPAXI@Z
// FUNCTION: SHH 0x10728600 ??1TCharEvent_AINotifySound@@UAE@XZ
// FUNCTION: SHH 0x10728850 ??_GTCharEvent_StopSound@@UAEPAXI@Z
// FUNCTION: SHH 0x10728a90 ??_GTCharEvent_StopFootstep@@UAEPAXI@Z
// FUNCTION: SHH 0x10728cf0 ??_ETCharEvent_TriggerFX@@UAEPAXI@Z
// FUNCTION: SHH 0x10728eb0 ??_ETCharEvent_ExecuteScript@@UAEPAXI@Z
// FUNCTION: SHH 0x10729050 ??_GTCharEvent_ChangeHealth@@UAEPAXI@Z
// FUNCTION: SHH 0x10729320 ??_E?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10729f40 ??1TXMLMoveCondition@TCharEvent_AINotifySound@@QAE@XZ
// FUNCTION: SHH 0x1072a570 ??0TXMLMoveCondition@TCharEvent_AINotifySound@@QAE@ABU01@@Z
// FUNCTION: SHH 0x1072ab00 ??4TXMLMoveCondition@TCharEvent_AINotifySound@@QAEAAU01@ABU01@@Z


// FUNCTION: SHH 0x10727630 ?At@?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@QAEAAUTXMLMoveCondition@TCharEvent_AINotifySound@@H@Z
template TCharEvent_AINotifySound::TXMLMoveCondition& TArray<TCharEvent_AINotifySound::TXMLMoveCondition>::At(int);
// FUNCTION: SHH 0x10729090 ??0?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@QAE@XZ
template TArray<TCharEvent_AINotifySound::TXMLMoveCondition>::TArray();
// FUNCTION: SHH 0x10729110 ??1?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@UAE@XZ
template TArray<TCharEvent_AINotifySound::TXMLMoveCondition>::~TArray();
// FUNCTION: SHH 0x10729210 ?OnHeapSwitch@?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@UAEXXZ
template void TArray<TCharEvent_AINotifySound::TXMLMoveCondition>::OnHeapSwitch();
// FUNCTION: SHH 0x10729250 ?OnHeapReset@?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@UAEXXZ
template void TArray<TCharEvent_AINotifySound::TXMLMoveCondition>::OnHeapReset();
// FUNCTION: SHH 0x10729360 ??$Destroy@PAUTXMLMoveCondition@TCharEvent_AINotifySound@@@opt@@YAXPAUTXMLMoveCondition@TCharEvent_AINotifySound@@0@Z
template void opt::Destroy<TCharEvent_AINotifySound::TXMLMoveCondition*>(TCharEvent_AINotifySound::TXMLMoveCondition*, TCharEvent_AINotifySound::TXMLMoveCondition*);
// FUNCTION: SHH 0x107299b0 ??$XML_ElementList@UTXMLMoveCondition@TCharEvent_AINotifySound@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@H@Z
template void TXMLPropertyTextStreamReader::XML_ElementList<TCharEvent_AINotifySound::TXMLMoveCondition>(TXMLPropertyFormatter&, char const*, TArray<TCharEvent_AINotifySound::TXMLMoveCondition>&, int);
// FUNCTION: SHH 0x10729b80 ??$XML_ElementList@UTXMLMoveCondition@TCharEvent_AINotifySound@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@H@Z
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TCharEvent_AINotifySound::TXMLMoveCondition>(TXMLPropertyFormatter&, char const*, TArray<TCharEvent_AINotifySound::TXMLMoveCondition>&, int);
// FUNCTION: SHH 0x10729ce0 ??$XML_ElementList@UTXMLMoveCondition@TCharEvent_AINotifySound@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@H@Z
template void TXMLPropertyTextStreamWriter::XML_ElementList<TCharEvent_AINotifySound::TXMLMoveCondition>(TXMLPropertyFormatter&, char const*, TArray<TCharEvent_AINotifySound::TXMLMoveCondition>&, int);
// FUNCTION: SHH 0x10729eb0 ??$XML_ElementList@UTXMLMoveCondition@TCharEvent_AINotifySound@@@TXMLPropertyBinaryStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@H@Z
template void TXMLPropertyBinaryStreamWriter::XML_ElementList<TCharEvent_AINotifySound::TXMLMoveCondition>(TXMLPropertyFormatter&, char const*, TArray<TCharEvent_AINotifySound::TXMLMoveCondition>&, int);
// FUNCTION: SHH 0x1072a290 ?SetLength@?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@QAEXHABUTXMLMoveCondition@TCharEvent_AINotifySound@@@Z
template void TArray<TCharEvent_AINotifySound::TXMLMoveCondition>::SetLength(int, TCharEvent_AINotifySound::TXMLMoveCondition const&);
// FUNCTION: SHH 0x1072a620 ?Add@?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@QAEHABUTXMLMoveCondition@TCharEvent_AINotifySound@@@Z
template int TArray<TCharEvent_AINotifySound::TXMLMoveCondition>::Add(TCharEvent_AINotifySound::TXMLMoveCondition const&);
// FUNCTION: SHH 0x1072a800 ?Erase@?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@QAEXPAUTXMLMoveCondition@TCharEvent_AINotifySound@@0@Z
template void TArray<TCharEvent_AINotifySound::TXMLMoveCondition>::Erase(TCharEvent_AINotifySound::TXMLMoveCondition*, TCharEvent_AINotifySound::TXMLMoveCondition*);
// FUNCTION: SHH 0x1072a8f0 ?SetAllocLength@?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@QAEXH@Z
template void TArray<TCharEvent_AINotifySound::TXMLMoveCondition>::SetAllocLength(int);
// FUNCTION: SHH 0x1072aa60 ?Expand@?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@AAEXH@Z
template void TArray<TCharEvent_AINotifySound::TXMLMoveCondition>::Expand(int);
// FUNCTION: SHH 0x1072ab60 ?Allocate@?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@CAPAUTXMLMoveCondition@TCharEvent_AINotifySound@@H@Z
template TCharEvent_AINotifySound::TXMLMoveCondition* TArray<TCharEvent_AINotifySound::TXMLMoveCondition>::Allocate(int);
// FUNCTION: SHH 0x1072abb0 ?MoveToNewBuffer@?$TArray@UTXMLMoveCondition@TCharEvent_AINotifySound@@@@AAEXXZ
template void TArray<TCharEvent_AINotifySound::TXMLMoveCondition>::MoveToNewBuffer();
