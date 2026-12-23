#include "ChunkTemplate.h"
#include <exception>









// The class is an empty shell without any data.
ChunkSystem::TChunkTemplate::TChunkTemplate() // FUNCTION: SHH 0x1050d060
{
}
// Has no settings to expose.
void ChunkSystem::TChunkTemplate::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x1050d070
{
}
// Has nothing to prepare; always returns true.
bool ChunkSystem::TChunkTemplate::Init() // FUNCTION: SHH 0x1050d080
{
	return true;
}
