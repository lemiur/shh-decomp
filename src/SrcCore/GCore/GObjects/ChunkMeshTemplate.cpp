#include "ChunkMeshTemplate.h"
#include "../../../Slayer/Engine/eGraphics/Geometry/RndModel.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "InstanceManager.h"
#include "StdDynArray.hpp"

















// ChunkSystem::TEmittedMeshSettings::TEmittedMeshSettings() // STUB: SHH 0x10502a80 // Needs the retail control flow and member operations.
// {














// }

// void ChunkSystem::TEmittedMeshSettings::Prop_Serialize(TScriptDef* pScriptDef) // STUB: SHH 0x10502b80 // Needs the retail control flow and member operations.
// {





















// }

ChunkSystem::TChunkMeshTemplate::TChunkMeshTemplate() // FUNCTION: SHH 0x10502d70
{
	m_pMesh = 0;
	m_meshSpec.m_file.SetPath("");
	m_chunkMultiple = 1.0f;
	m_iSegment = -1;
	m_overrideMeshTemplate = false;

}

void ChunkSystem::TChunkMeshTemplate::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10502e20
{
	pScriptDef->Prop_AddMesh("Mesh File", m_meshSpec.m_file.GetPath(), m_meshSpec, 0);
	pScriptDef->Prop_AddFlt("Chunk Multiple", m_chunkMultiple, 0, 0.0f, 1.0e38f);
	m_chunkProps.Prop_Serialize(pScriptDef);
}

// void ChunkSystem::TChunkMeshTemplate::PreCache() // STUB: SHH 0x10502ea0 // Needs the retail control flow and member operations.
// {


// }

// void ChunkSystem::TChunkMeshTemplate::Cleanup() // STUB: SHH 0x10502ef0 // Needs the retail control flow and member operations.
// {


















// }

// bool ChunkSystem::TChunkMeshTemplate::Init() // STUB: SHH 0x10503040 // Needs the retail control flow and member operations.
// {




























































// }

// void ChunkSystem::TChunkMeshTemplate::SetupChunk(ChunkSystem::TChunk* chunk, IObject* source) const // STUB: SHH 0x105034a0 // Needs the retail control flow and member operations.
// {

// }

// void ChunkSystem::TChunkMeshTemplate::SetupChunk(ChunkSystem::TChunk* chunk, int meshIndex, IObject* source) const // STUB: SHH 0x105034e0 // Needs the retail control flow and member operations.
// {





// }

// ChunkSystem::TChunkMeshTemplate::TChunkMeshTemplate(const ChunkSystem::TEmittedMeshSettings& meshSettings) // STUB: SHH 0x10503530 // Needs the retail control flow and member operations.
// {











// }

void ChunkSystem::TChunkMeshTemplate::XML_Serialize(TXMLPropertyFormatter& f) // STUB: SHH 0x10503670 // The XML element calls still differ in inlining and emitted extent.
{
	f.XML_Attr("ChunkMultiple", m_chunkMultiple);
	f.XML_Element("mesh:MeshSpec", m_meshSpec, 0, "id");
	f.XML_Element("chunk:ChunkSetupProperties", m_chunkProps, 0, "id");
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10503c90 ??1TRndMeshEntry@@QAE@XZ
// FUNCTION: SHH 0x105044a0 ??_E?$TArray@UTRndMeshEntry@@@@UAEPAXI@Z
// STUB: SHH 0x10503b70 ?GetMeshEntries@TRndModel@@QBEXAAU?$TArray@UTRndMeshEntry@@@@@Z // The header body needs the mesh initialization caller that emits it.
// FUNCTION: SHH 0x10503cb0 ??0?$TArray@UTRndMeshEntry@@@@QAE@XZ
template TArray<TRndMeshEntry>::TArray();
// FUNCTION: SHH 0x10503d30 ??1?$TArray@UTRndMeshEntry@@@@UAE@XZ
template TArray<TRndMeshEntry>::~TArray();
// FUNCTION: SHH 0x10503e30 ?OnHeapSwitch@?$TArray@UTRndMeshEntry@@@@UAEXXZ
template void TArray<TRndMeshEntry>::OnHeapSwitch();
// FUNCTION: SHH 0x10503e70 ?OnHeapReset@?$TArray@UTRndMeshEntry@@@@UAEXXZ
template void TArray<TRndMeshEntry>::OnHeapReset();
// FUNCTION: SHH 0x10503f40 ?Add@?$TArray@UTRndMeshEntry@@@@QAEHABUTRndMeshEntry@@@Z
template int TArray<TRndMeshEntry>::Add(const TRndMeshEntry&);
// STUB: SHH 0x10504100 ??$XML_Element@UTGMMeshSpec@@@TXMLPropertyFormatter@@QAEXPBDAAUTGMMeshSpec@@00@Z // Needs the corresponding declaration, inline body or caller.
// STUB: SHH 0x10504240 ?XML_Serialize@TGMMeshSpec@@QAEXAAUTXMLPropertyFormatter@@@Z // Needs the corresponding declaration, inline body or caller.
// STUB: SHH 0x10504360 ??$XML_Element@UTChunkSetupProperties@ChunkSystem@@@TXMLPropertyFormatter@@QAEXPBDAAUTChunkSetupProperties@ChunkSystem@@00@Z // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x105044e0 ?At@?$TArray@UTRndMeshEntry@@@@QAEAAUTRndMeshEntry@@H@Z
template TRndMeshEntry& TArray<TRndMeshEntry>::At(int);
// FUNCTION: SHH 0x105045d0 ?Expand@?$TArray@UTRndMeshEntry@@@@AAEXH@Z
template void TArray<TRndMeshEntry>::Expand(int);
// FUNCTION: SHH 0x10504670 ?MoveToNewBuffer@?$TArray@UTRndMeshEntry@@@@AAEXXZ
template void TArray<TRndMeshEntry>::MoveToNewBuffer();
// FUNCTION: SHH 0x10504760 ??$Destroy@PAUTRndMeshEntry@@@opt@@YAXPAUTRndMeshEntry@@0@Z
// STUB: SHH 0x105047c0 ??$XML_Element@UTGMMeshSpec@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTGMMeshSpec@@11@Z // Needs the corresponding declaration, inline body or caller.
// STUB: SHH 0x10504a60 ??$XML_Element@UTChunkSetupProperties@ChunkSystem@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTChunkSetupProperties@ChunkSystem@@11@Z // Needs the corresponding declaration, inline body or caller.
// FUNCTION: SHH 0x10504d00 ?SetAllocLength@?$TArray@UTRndMeshEntry@@@@QAEXH@Z
template void TArray<TRndMeshEntry>::SetAllocLength(int);
// FUNCTION: SHH 0x10504ee0 ?Allocate@?$TArray@UTRndMeshEntry@@@@CAPAUTRndMeshEntry@@H@Z
template TRndMeshEntry* TArray<TRndMeshEntry>::Allocate(int);
// FUNCTION: SHH 0x10504f30 ?Erase@?$TArray@UTRndMeshEntry@@@@QAEXPAUTRndMeshEntry@@0@Z
template void TArray<TRndMeshEntry>::Erase(TRndMeshEntry*, TRndMeshEntry*);
// FUNCTION: SHH 0x10505030 ??$Move@PAUTRndMeshEntry@@PAU1@@opt@@YAXPAUTRndMeshEntry@@00@Z
