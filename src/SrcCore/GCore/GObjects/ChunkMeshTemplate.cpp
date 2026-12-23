#include "RenderAPI.h"
#include "ChunkMeshTemplate.h"
#include "RndModel.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "Chunk.h"
#include "GO.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "ChunkSystem.h"
#include "StdMem_Track.h"
#include "../../GMesh/GMMesh.h"
#include "../../../Slayer/StdGlobal/StdGlobalStream.h"
enum { CHUNK_RANDOM_ORIENTATION = 2 };





// Defaults to a chunk that lives for about 10 seconds, fades out in about 3, has a random orientation and no
// speed of its own.
ChunkSystem::TEmittedMeshSettings::TEmittedMeshSettings() // FUNCTION: SHH 0x10502a80
{
	m_aMeshSpec.m_file.SetPath("");

	m_nSpawnPriority = 100;
	m_fEffectProbability = 0.0f;
	m_addBlendMode = false;

	m_fLifespan = 10.0f;
	m_fLifespanDeviation = 3.0f;
	m_fSpeed = 0.0f;
	m_fSpeedDeviation = 0.0f;
	m_bRandomizeOrientation = true;

	m_fFadeTime = 3.0f;
	m_fFadeTimeDeviation = 1.0f;
}
// Exposes the mesh, its spawn priority, and the lifespan, speed, fade and effect settings.
void ChunkSystem::TEmittedMeshSettings::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10502b80
{


	pScriptDef->Prop_AddMesh("Mesh File", m_aMeshSpec.m_file.GetPath(), m_aMeshSpec, 0);
	pScriptDef->Prop_AddInt("Spawn Priority", m_nSpawnPriority, 0, 0, 100)->SetHelpText("The relative likelyhood that when a mesh gets spawned it will be from this file, rather than from others in this list.");


	pScriptDef->Prop_AddBool("Add Blend Mode", m_addBlendMode, 0);
	pScriptDef->Prop_AddFlt("Effect Probability", m_fEffectProbability, 0, 0.0f, 1.0f)->SetHelpText("The probability that the effect will be applied to a given chunk.  1.0 is always, 0.0 is never.");


	pScriptDef->Prop_AddFlt("Lifespan", m_fLifespan, 0, 0.0f, 1.0e38f);
	pScriptDef->Prop_AddFlt("Lifespan Deviation", m_fLifespanDeviation, 0, 0.0f, 1.0e38f);

	pScriptDef->Prop_AddFlt("Speed", m_fSpeed, 0, 0.0f, 1.0e38f);
	pScriptDef->Prop_AddFlt("Speed Deviation", m_fSpeedDeviation, 0, 0.0f, 1.0e38f);

	pScriptDef->Prop_AddBool("Randomize Orientation", m_bRandomizeOrientation, 0)->SetHelpText("If true, the object will be spawned with a random orientation.  If false, it will appear as it did in the file.");


	pScriptDef->Prop_AddFlt("Fade Time", m_fFadeTime, 0, 0.0f, 1.0e38f);
	pScriptDef->Prop_AddFlt("Fade Time Deviation", m_fFadeTimeDeviation, 0, 0.0f, 1.0e38f);
}
// Starts without a mesh, with segment -1 and a chunk multiple of 1.
ChunkSystem::TChunkMeshTemplate::TChunkMeshTemplate() // FUNCTION: SHH 0x10502d70
{
	m_pMesh = 0;
	m_meshSpec.m_file.SetPath("");
	m_chunkMultiple = 1.0f;
	m_iSegment = -1;
	m_overrideMeshTemplate = false;

}
// Exposes the mesh file, the chunk multiple and the settings for each chunk.
void ChunkSystem::TChunkMeshTemplate::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10502e20
{
	pScriptDef->Prop_AddMesh("Mesh File", m_meshSpec.m_file.GetPath(), m_meshSpec, 0);
	pScriptDef->Prop_AddFlt("Chunk Multiple", m_chunkMultiple, 0, 0.0f, 1.0e38f);
	m_chunkProps.Prop_Serialize(pScriptDef);
}
// Preloads the mesh file and what the chunk settings need.
void ChunkSystem::TChunkMeshTemplate::PreCache() // FUNCTION: SHH 0x10502ea0
{
	TEInterface* pIF = IStandard->base.pIF; pIF->Res()->PreCache(m_meshSpec.m_file, RESOURCETYPE_MODEL, 0);
	m_chunkProps.PreCache();
}
// Releases the mesh and the chunk meshes loaded for the level; those in the global heap stay.
void ChunkSystem::TChunkMeshTemplate::Cleanup() // FUNCTION: SHH 0x10502ef0
{
	for (int i = m_chunkMeshes.Length() - 1; i >= 0; --i)
	{
		if (m_chunkMeshes[i] < 0)
			continue;

		const TCachedChunkMesh* pMesh = static_cast<IChunkSystemManager*>(IChunkSystemManager::GetSingleton())->GetChunkMesh(m_chunkMeshes[i]);
		if (pMesh && !Mem_DataIsInGlobalHeap(pMesh))
		{
			static_cast<IChunkSystemManager*>(IChunkSystemManager::GetSingleton())->ReleaseChunkMesh(m_chunkMeshes[i]);
			m_chunkMeshes.Remove(i);
		}
	}

	if (!Mem_DataIsInGlobalHeap(m_pMesh))
	{
		delete m_pMesh;
		m_pMesh = 0;
	}
}
// Loads the mesh file and registers each mesh in it as a chunk. False if no file is set or loading fails.
bool ChunkSystem::TChunkMeshTemplate::Init() // FUNCTION: SHH 0x10503040
{
	if (!StrLen(m_meshSpec.m_file.GetFile(REMOVE_EXT)))
		return false;

	if (m_pMesh)
		return true;

	IStandard->base.pIF->pRes->Push_DepartmentWarningCategory(WARNING_EnvironmentalArt);
	TGMMesh* pMesh = new TGMMesh();
	bool loaded = pMesh->Load(m_meshSpec);
	IStandard->base.pIF->pRes->Pop_DepartmentWarningCategory();

	if (!loaded)
	{
		delete pMesh;
		return false;
	}

	if (pMesh->m_pModel.CanBeStreamed())
	{
		TResource<TRndModel> pTemplate;
		TFileName fileName;
		m_meshSpec.GetResourceLockName(fileName);
		IStandard->base.pIF->pRes->GetResource(pTemplate, fileName.GetFile(REMOVE_EXT), RESOURCETYPE_MODEL);
		if (pTemplate.CanBeStreamed())
		{
			IStandard->base.pIF->pStreamMgr->RegisterInstanceCallback(pTemplate.m_pResBase, this, 0, IChunkSystemManager::StreamingCallbackLoad, IChunkSystemManager::StreamingCallbackActivate, IChunkSystemManager::StreamingCallbackDeactivate, IChunkSystemManager::StreamingCallbackUnload);
		}
	}

	if (pMesh->m_pModel.IsPtrValid())
	{
		TArray<TRndMeshEntry> entries;
		pMesh->m_pModel->GetMeshEntries(entries);
		TGMMeshSpec chunkSpec = m_meshSpec;
		int nEntries = entries.Length();
		for (int i = 0; i < nEntries; ++i)
		{
			TRndMeshEntry& entry = entries[i];
			int meshIdx = i; // NOTE: Original dead store recorded on PDB line 158 (R36).
			chunkSpec.m_baseMeshName = entry.name;
			int handle = static_cast<IChunkSystemManager*>(IChunkSystemManager::GetSingleton())->CacheChunkMesh(m_pMesh, chunkSpec, m_iSegment, false);
			if (handle != -1)
				m_chunkMeshes.Add(handle);
		}
	}

	m_pMesh = pMesh;
	return true;
}











// Gives a new chunk a random mesh from the file, and applies the chunk settings.
void ChunkSystem::TChunkMeshTemplate::SetupChunk(ChunkSystem::TChunk* chunk, IObject* source) const // FUNCTION: SHH 0x105034a0
{
	SetupChunk(chunk, TGO::RandInt(m_chunkMeshes.Length()), source);
}
// Gives a new chunk the mesh with this index and applies the chunk settings.
void ChunkSystem::TChunkMeshTemplate::SetupChunk(ChunkSystem::TChunk* chunk, int meshIndex, IObject* source) const // FUNCTION: SHH 0x105034e0
{
	int meshHandle = m_chunkMeshes[meshIndex];
	if (meshHandle == -1)
		return;
	chunk->AssignMesh(meshHandle);
	m_chunkProps.SetupChunk(chunk, source);
}
// Copies an emitter's mesh settings; priority, blend mode and effect probability are left out.
ChunkSystem::TChunkMeshTemplate::TChunkMeshTemplate(const ChunkSystem::TEmittedMeshSettings& meshSettings) // FUNCTION: SHH 0x10503530
{
	m_pMesh = 0;
	m_meshSpec.m_file.SetPath("");
	m_chunkMultiple = 1.0f;
	m_meshSpec = meshSettings.m_aMeshSpec;
	m_chunkProps.m_lifespan = meshSettings.m_fLifespan;
	m_chunkProps.m_lifespanDeviation = meshSettings.m_fLifespanDeviation;
	m_chunkProps.m_speed = meshSettings.m_fSpeed;
	m_chunkProps.m_speedDeviation = meshSettings.m_fSpeedDeviation;
	m_chunkProps.m_fadeTime = meshSettings.m_fFadeTime;
	m_chunkProps.m_fadeDeviation = meshSettings.m_fFadeTimeDeviation;
	m_chunkProps.m_chunkFlags |= meshSettings.m_bRandomizeOrientation ? CHUNK_RANDOM_ORIENTATION : 0;
}
// Reads or writes the chunk multiple, the mesh and the chunk settings.
void ChunkSystem::TChunkMeshTemplate::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10503670
{
	f.XML_Attr("ChunkMultiple", m_chunkMultiple);
	f.XML_Element("mesh:MeshSpec", m_meshSpec, 0, "id");
	f.XML_Element("chunk:ChunkSetupProperties", m_chunkProps, 0, "id");
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x10503c90 ??1TRndMeshEntry@@QAE@XZ
// FUNCTION: SHH 0x105044a0 ??_E?$TArray@UTRndMeshEntry@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10503b70 ?GetMeshEntries@TRndModel@@QBEXAAU?$TArray@UTRndMeshEntry@@@@@Z
// FUNCTION: SHH 0x10503cb0 ??0?$TArray@UTRndMeshEntry@@@@QAE@XZ

// FUNCTION: SHH 0x10503d30 ??1?$TArray@UTRndMeshEntry@@@@UAE@XZ

// FUNCTION: SHH 0x10503e30 ?OnHeapSwitch@?$TArray@UTRndMeshEntry@@@@UAEXXZ

// FUNCTION: SHH 0x10503e70 ?OnHeapReset@?$TArray@UTRndMeshEntry@@@@UAEXXZ

// FUNCTION: SHH 0x10503f40 ?Add@?$TArray@UTRndMeshEntry@@@@QAEHABUTRndMeshEntry@@@Z

// FUNCTION: SHH 0x10504100 ??$XML_Element@UTGMMeshSpec@@@TXMLPropertyFormatter@@QAEXPBDAAUTGMMeshSpec@@00@Z

// FUNCTION: SHH 0x10504360 ??$XML_Element@UTChunkSetupProperties@ChunkSystem@@@TXMLPropertyFormatter@@QAEXPBDAAUTChunkSetupProperties@ChunkSystem@@00@Z
// FUNCTION: SHH 0x105044e0 ?At@?$TArray@UTRndMeshEntry@@@@QAEAAUTRndMeshEntry@@H@Z

// FUNCTION: SHH 0x105045d0 ?Expand@?$TArray@UTRndMeshEntry@@@@AAEXH@Z

// FUNCTION: SHH 0x10504670 ?MoveToNewBuffer@?$TArray@UTRndMeshEntry@@@@AAEXXZ

// FUNCTION: SHH 0x10504760 ??$Destroy@PAUTRndMeshEntry@@@opt@@YAXPAUTRndMeshEntry@@0@Z
// FUNCTION: SHH 0x105047c0 ??$XML_Element@UTGMMeshSpec@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTGMMeshSpec@@11@Z
// FUNCTION: SHH 0x10504a60 ??$XML_Element@UTChunkSetupProperties@ChunkSystem@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAUTChunkSetupProperties@ChunkSystem@@11@Z
// FUNCTION: SHH 0x10504d00 ?SetAllocLength@?$TArray@UTRndMeshEntry@@@@QAEXH@Z

// FUNCTION: SHH 0x10504ee0 ?Allocate@?$TArray@UTRndMeshEntry@@@@CAPAUTRndMeshEntry@@H@Z

// FUNCTION: SHH 0x10504f30 ?Erase@?$TArray@UTRndMeshEntry@@@@QAEXPAUTRndMeshEntry@@0@Z

// FUNCTION: SHH 0x10505030 ??$Move@PAUTRndMeshEntry@@PAU1@@opt@@YAXPAUTRndMeshEntry@@00@Z
// Reads or writes the mesh file name; writing leaves out the path and the extension.
inline void TGMMeshSpec::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10504240
{
	if (f.XML_IsReading())
	{
		TString strMeshName;
		f.XML_Attr("MeshName", strMeshName);
		m_file.SetFile(strMeshName);
		m_file.SetPath(strMeshName);
	}
	else
	{
		TString strMeshName(m_file.GetFile(REMOVE_EXT));
		f.XML_Attr("MeshName", strMeshName);
	}
}
