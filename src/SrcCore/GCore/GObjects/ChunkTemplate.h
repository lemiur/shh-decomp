#ifndef CHUNKTEMPLATE_H
#define CHUNKTEMPLATE_H

struct TScriptDef;

namespace ChunkSystem
{
struct TChunkTemplate
{
	TChunkTemplate();
	void Prop_Serialize(TScriptDef* pScriptDef);
	bool Init();
};
}

#endif
