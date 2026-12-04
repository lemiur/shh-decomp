#include "ChunkProperties.h"
#include "GPhysicsData.h"
#include "InstanceManager.h"
#include "TXMLPropertyFormatter.hpp"
#include "IFXHandleManager.h"














ChunkSystem::TSharedPhysicsProperties::TSharedPhysicsProperties() // FUNCTION: SHH 0x105050f0
	: m_gravityScale(1.0f), m_frictionFactor(0.25f), m_class(PHYSICS_CLASS_PLAYER), m_responseType(RESP_Bounce)
{}









// void ChunkSystem::TSharedPhysicsProperties::Prop_Serialize(TScriptDef* pScriptDef) // STUB: SHH 0x10505140 // Needs the retail control flow and member operations.
// {




// }

// void ChunkSystem::TSharedPhysicsProperties::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x105051e0 // Needs the retail control flow and member operations.
// {
















// }

ChunkSystem::TPhysicsProperties::TPhysicsProperties() // FUNCTION: SHH 0x105054a0
{
	Reset();
}

void ChunkSystem::TPhysicsProperties::Reset() // FUNCTION: SHH 0x105054c0
{
	m_mass = 10.0f;
}

void ChunkSystem::TPhysicsProperties::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x105054e0
{
	pScriptDef->Prop_AddFlt("Mass", m_mass, 0, 0.0f, 1.0e38f);
}

void ChunkSystem::TPhysicsProperties::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10505520
{
	f.XML_Attr("Mass", m_mass);
	if (f.XML_IsReading() && m_mass < 0.0)
		m_mass = 0.0f;
}
void ChunkSystem::TChunkEffectProperties::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10505590
{
	pScriptDef->Prop_AddDrpIDStr("FX ID", m_fxId, 0, IFXHandleManager::GetStringTable()->GetIDList())->SetHelpText("This refers to a group with the IDS_FX key in the fx_strings file.")->nSlayEdPropType = 3;
	pScriptDef->Prop_AddFlt("Lifetime", m_lifetime, 0, 0.0f, 1.0e38f)->SetHelpText("Time the effect will last. 0 = until the chunk dies");
}
// }

// void ChunkSystem::TChunkEffectProperties::PreCache() // STUB: SHH 0x10505620 // Needs the retail control flow and member operations.
// {











// }

void ChunkSystem::TChunkEffectProperties::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10505770
{
	f.XML_Attr("FX", m_fxId);
	f.XML_Attr("FXLifeTime", m_lifetime);
}












// ChunkSystem::TChunkSetupProperties::TChunkSetupProperties() // STUB: SHH 0x105057b0 // Needs the retail control flow and member operations.
// {
// }

bool ChunkSystem::TChunkSetupProperties::Init() // FUNCTION: SHH 0x10505940
{
	return true;
}

// void ChunkSystem::TChunkSetupProperties::Prop_Serialize(TScriptDef* pScriptDef) // STUB: SHH 0x10505950 // Needs the retail control flow and member operations.
// {




















// }

// void ChunkSystem::TChunkSetupProperties::SetupChunk(ChunkSystem::TChunk* chunk, IObject* source) const // STUB: SHH 0x10505cc0 // Needs the retail control flow and member operations.
// {


















































// }

void ChunkSystem::TChunkSetupProperties::PreCache() // FUNCTION: SHH 0x10506580
{
	m_effectProps.PreCache();
	m_collideEffectProps.PreCache();
}

// void ChunkSystem::TChunkSetupProperties::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x105065b0 // Needs the retail control flow and member operations.
// {











































// }
// STUB: SHH 0x10506f20 ??$XML_Element@UTChunkEffectProperties@ChunkSystem@@@TXMLPropertyFormatter@@QAEXPBDAAUTChunkEffectProperties@ChunkSystem@@00@Z // Needs the corresponding declaration, inline body or caller.
// STUB: SHH 0x10507060 ??$XML_Element@UTChunkEffectProperties@ChunkSystem@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTChunkEffectProperties@ChunkSystem@@11@Z // Needs the corresponding declaration, inline body or caller.
