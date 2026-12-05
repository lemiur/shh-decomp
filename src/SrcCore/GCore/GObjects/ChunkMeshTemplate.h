#ifndef CHUNKMESHTEMPLATE_H
#define CHUNKMESHTEMPLATE_H
// home: c:\slayer\main\srccore\gcore\gobjects\chunkmeshtemplate.h
#include "ChunkProperties.h"
#include "../../GMesh/GMMeshSpec.h"
#include "StdDynArray.h"

struct TGMMesh;
namespace ChunkSystem { struct TEmittedMeshSettings; }

namespace ChunkSystem
{

struct TChunkMeshTemplate
{
	TChunkMeshTemplate(); // chunkmeshtemplate.cpp:67
	TChunkMeshTemplate(const ChunkSystem::TEmittedMeshSettings& meshSettings); // chunkmeshtemplate.cpp:190
	void Prop_Serialize(TScriptDef* pScriptDef); // chunkmeshtemplate.cpp:77
	bool Init(); // chunkmeshtemplate.cpp:112
	void PreCache(); // chunkmeshtemplate.cpp:84
	void SetupChunk(ChunkSystem::TChunk* chunk, IObject* source) const; // chunkmeshtemplate.cpp:176
	void SetupChunk(ChunkSystem::TChunk* chunk, int meshIndex, IObject* source) const; // chunkmeshtemplate.cpp:181
	void SetSegment(int iSegment) { m_iSegment = iSegment; } // chunkmeshtemplate.h:62
	void SetMeshSpec(const TGMMeshSpec& meshSpec) { m_meshSpec = meshSpec; } // chunkmeshtemplate.h:63
	void SetChunkMultiple(float);
	void Cleanup(); // chunkmeshtemplate.cpp:90
	ChunkSystem::TChunkSetupProperties& GetChunkProps() { return m_chunkProps; } // chunkmeshtemplate.h:67
	int GetNumMeshes() const { return m_chunkMeshes.Length(); } // chunkmeshtemplate.h:68
	TGMMeshSpec& GetMeshSpec() { return m_meshSpec; } // chunkmeshtemplate.h:69
	bool m_overrideMeshTemplate;
	void XML_Serialize(TXMLPropertyFormatter& f); // chunkmeshtemplate.cpp:205
	int m_iSegment;
	float m_chunkMultiple;
	TGMMeshSpec m_meshSpec;
	ChunkSystem::TChunkSetupProperties m_chunkProps;
	TArray<int> m_chunkMeshes;
	TGMMesh* m_pMesh;
};

}

namespace ChunkSystem
{
struct TEmittedMeshSettings
{
	TEmittedMeshSettings();
	void Prop_Serialize(TScriptDef* pScriptDef);

	TGMMeshSpec m_aMeshSpec;
	int m_nSpawnPriority;
	float m_fEffectProbability;
	TArray<int> m_dMeshHandle;
	bool m_addBlendMode;
	float m_fLifespan;
	float m_fLifespanDeviation;
	float m_fSpeed;
	float m_fSpeedDeviation;
	bool m_bRandomizeOrientation;
	float m_fFadeTime;
	float m_fFadeTimeDeviation;
};
}

#endif
