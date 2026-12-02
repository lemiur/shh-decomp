#ifndef CHUNKSYSTEM_H
#define CHUNKSYSTEM_H
// home: c:\slayer\main\srccore\gcore\gobjects\chunksystem.h
#include "ChunkMeshTemplate.h"


namespace ChunkSystem
{

struct TXMLChunk
{
	ChunkSystem::TChunkMeshTemplate m_template;
	ChunkSystem::TPhysicsProperties m_physicsProps;
	ChunkSystem::TSharedPhysicsProperties m_sharedPhysicsProps;
	void XML_Serialize(TXMLPropertyFormatter& f); // chunksystem.cpp:399
	bool Init(); // chunksystem.cpp:406
	void PreCache(); // chunksystem.cpp:411
	void OnMapUnload(); // chunksystem.cpp:416
};

}

#endif
