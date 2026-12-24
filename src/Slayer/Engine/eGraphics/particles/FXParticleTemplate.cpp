#include "RenderAPI.h"
#include "FXParticleTemplate.h"
#include "FXParticleSim.h"
#include "StdArchive.h"
#include "StdDynArray.hpp"
#include "StdMem_Helper.h"
#include "StdTimer.h"
#include "TModulator.h"
#include "StdAssert.h"
#include "../material/RndTexture.h"
#include "StdFile.h"
#include "StdSortedArray.h"
#include "TOptionsList.h"
#include "TOption.h"
#include "../../../StdGlobal/EGInterface.h"
#include "RndParticleInterface.h"
#include <string.h>






static unsigned __int64 s_particleProfileTimerStart;


int TFXParticleBasic::s_nFixedParticleCount = 0;
TFXParticleTemplate* TFXParticleTemplate::s_pGlobalList = 0; // GLOBAL: SHH 0x11dfd388
TArray<TString> TFXParticleLivingParams::m_strBlendModes;
TArray<TString> TFXParticleTemplate::m_strOrientMode;

TFXParticleBasic* TFXParticleBasic::s_pFixedParticlePool;
TFXParticleTemplate* TFXParticleTemplate::s_pTempPtr = 0;



// Defaults to white particles that live for 2 seconds and start at a random angle.
TFXParticleCreationParams::TFXParticleCreationParams() // FUNCTION: SHH 0x11013f00
{
	enum { MODULATE_RANGE = 2 };
	m_ColorTable[0].Set(255, 255, 255, 255);
	m_ColorTableCount = 1;
	m_ParticleLifespan = 2.0f;
	m_ColorStart.AddModMapper(MF_RANDOM, MODULATE_RANGE, 1.0f);
	m_SpinIncPos.SetAttribute(360.0f, 0.0f);
	m_SpinIncPos.AddModMapper(MF_RANDOM, MODULATE_RANGE, 1.0f);
	m_Intensity = 1.0f;
}
TFXParticleCreationParams::~TFXParticleCreationParams() // FUNCTION: SHH 0x11014090
{
}
// Reads or writes the start settings. For old files the colour count is guessed from the colour table.
void TFXParticleCreationParams::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x110140b0
{
	m_ParticleLifespan.Serialize(aArchive);
	m_Velocity.Serialize(aArchive);
	m_Direction.Serialize(aArchive);
	m_SpinIncPos.Serialize(aArchive);
	m_ColorStart.Serialize(aArchive);

	if (aArchive.version >= 0x9001D)
	{
		aArchive << m_ColorTableCount;
	}
	else
	{
		m_ColorTableCount = 1;
	}


	for (int i = 0; i < 8; ++i)
	{
		aArchive << m_ColorTable[i].b;
		aArchive << m_ColorTable[i].g;
		aArchive << m_ColorTable[i].r;
		aArchive << m_ColorTable[i].a;
	}

	if (aArchive.version >= 0xB0005)
	{
		aArchive << m_Intensity;
	}
	else
	{
		m_Intensity.m_fMaximum = 1.0f;
	}


	if (aArchive.IsReading() && aArchive.version < 0x9001D)
	{
		int nCount = 1;
		for (int i = 1; i < 8; ++i)
		{
			if (TColor(255, 255, 255, 255) == m_ColorTable[i])
			{
				bool bEnd = true;
				for (int j = i + 1; j < 8; ++j)
				{
					if (TColor(255, 255, 255, 255) != m_ColorTable[j])
					{
						bEnd = false;
					}
				}
				if (bEnd)
				{
					nCount = i;
					break;
				}
			}
		}
		m_ColorTableCount = nCount;
	}
}



// Defaults to additive blending, size 5, no weight and an opacity that rises and falls over the particle's
// life. The texture frame is picked at random, but the default range only holds frame 0.
TFXParticleLivingParams::TFXParticleLivingParams() // FUNCTION: SHH 0x110142f0
{
	m_bUseEndColor = false;
	m_EndColor.r = 0;
	m_EndColor.g = 0;
	m_EndColor.b = 0;
	m_Flags = 0x2000;
	m_BlendMode = 0;
	m_SpinOffset.Set(0.0f, 0.0f, 0.0f);
	m_Size.SetAttribute(5.0f, 4.0f);
	m_Alpha.AddModMapper(MF_TRIANGLE, 2, 1.0f);
	m_Weight.SetAttribute(0.0f, 0.0f);
	m_TextureFrame.SetAttribute(0.0f, 0.0f);
	m_TextureFrame.AddModMapper(MF_RANDOM, 2, 1.0f);


	m_normalMapScale = 1.0f;
	m_specularPower = 8.0f;
	m_parallaxScale = 1.0f;
	m_diffuseTint = TRGB(1.0f, 1.0f, 1.0f);
	m_specularTint = TRGB(0.0f, 0.0f, 0.0f);
	m_refractionScale = 0.0f;
}
// Nothing to release beyond the members.
TFXParticleLivingParams::~TFXParticleLivingParams() // FUNCTION: SHH 0x11014600
{
}
// Reads or writes the living settings. Files before 0xB000F have no light settings and lose flag 0x2000.
void TFXParticleLivingParams::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x11014610
{
	m_Alpha.Serialize(aArchive);
	m_Size.Serialize(aArchive);
	m_AspectRatio.Serialize(aArchive);
	m_SpinRate.Serialize(aArchive);
	m_Velocity.Serialize(aArchive);
	m_Weight.Serialize(aArchive);


	m_TextureFrame.Serialize(aArchive);
	m_TextureFrame.m_fMinimum = 0.0f;

	aArchive << m_EndColor.b;
	aArchive << m_EndColor.g;
	aArchive << m_EndColor.r;
	aArchive << m_EndColor.a;


	aArchive << m_SpinOffset.x;
	aArchive << m_SpinOffset.y;
	aArchive << m_bUseEndColor;

	if (aArchive.IsReading())
	{
		unsigned int ulRead;
		aArchive << ulRead;
		m_BlendMode = ulRead;
		aArchive << ulRead;
		m_Flags = ulRead;
	}
	else
	{
		unsigned int ulWrite;
		ulWrite = m_BlendMode;
		aArchive << ulWrite;
		ulWrite = m_Flags;
		aArchive << ulWrite;
	}


	if (aArchive.version >= 0xB000F)
	{
		aArchive << m_normalMapScale;
		aArchive << m_specularPower;
		aArchive << m_parallaxScale;
		aArchive << m_diffuseTint;
		aArchive << m_specularTint;


		if (aArchive.version >= 0xB0027)
		{
			aArchive << m_refractionScale;
		}
	}
	else
	{

		m_Flags &= ~0x2000;
	}
}

// Reads or writes the system lifespan, orientation mode and number of precalculated ticks. Skips two obsolete
// values in files up to version 0x90030.
void TFXParticleCommonParams::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x11014890
{
	if (aArchive.IsReading() && aArchive.version <= 0x90030)
	{
		float obsolete;
		aArchive << obsolete;
		aArchive << obsolete;
	}

	aArchive << m_SystemLifespan;
	aArchive << m_OrientMode;
	aArchive << m_PrecalcTicks;



}








// Starts with all counters and averages at zero.
TFXParticleTemplateProfile::TFXParticleTemplateProfile() // FUNCTION: SHH 0x11014920
{
	MemSet(this, 0, sizeof(*this));
}
// Clears this frame's counters and, if applyData is set, blends them into the running averages first.
void TFXParticleTemplateProfile::TrackFrame(bool applyData) // FUNCTION: SHH 0x11014940
{
	if (!applyData)
	{
		m_nTickCall = 0;
		m_nRenderCall = 0;
		m_nTickParticle = 0;
		m_nRenderParticle = 0;
		m_nEmitParticle = 0;
		m_nMillisecondTick = 0.0f;
		m_nMillisecondRender = 0.0f;
		m_nMillisecondEmit = 0.0f;
	}
	else
	{
		if (!m_nRenderCall && !m_nTickCall)
			++m_framesInactive;
		else
			m_framesInactive = 0;
		m_avgTickCall = static_cast<float>(m_nTickCall) * 0.1f + m_avgTickCall * 0.9f;
		m_nTickCall = 0;
		m_avgRenderCall = static_cast<float>(m_nRenderCall) * 0.1f + m_avgRenderCall * 0.9f;
		m_nRenderCall = 0;
		m_avgTickParticle = static_cast<float>(m_nTickParticle) * 0.1f + m_avgTickParticle * 0.9f;
		m_nTickParticle = 0;
		m_avgRenderParticle = static_cast<float>(m_nRenderParticle) * 0.1f + m_avgRenderParticle * 0.9f;
		m_nRenderParticle = 0;
		m_avgEmitParticle = static_cast<float>(m_nEmitParticle) * 0.1f + m_avgEmitParticle * 0.9f;
		m_nEmitParticle = 0;
		m_avgMillisecondTick = m_nMillisecondTick * 0.1f + m_avgMillisecondTick * 0.9f;
		m_nMillisecondTick = 0.0f;
		m_avgMillisecondRender = m_nMillisecondRender * 0.1f + m_avgMillisecondRender * 0.9f;
		m_nMillisecondRender = 0.0f;
		m_avgMillisecondEmit = m_nMillisecondEmit * 0.1f + m_avgMillisecondEmit * 0.9f;
		m_nMillisecondEmit = 0.0f;
	}
}
void TFXParticleTemplateProfile::BeginTick() // FUNCTION: SHH 0x11014bf0
{
	s_particleProfileTimerStart = TTimerManager::GetClocks();
}
// Adds the time since BeginTick and the number of living particles to this frame's totals.
void TFXParticleTemplateProfile::EndTick(int nParticle) // FUNCTION: SHH 0x11014c10
{
	m_nMillisecondTick += TTimerManager::GetClocksDeltaAndConvertMs(s_particleProfileTimerStart);
	++m_nTickCall;
	m_nTickParticle += nParticle;
}
// Starts the timer that EndRender reads. Ticking, rendering and emitting all share this one timer.
void TFXParticleTemplateProfile::BeginRender() // FUNCTION: SHH 0x11014c70
{
	s_particleProfileTimerStart = TTimerManager::GetClocks();
}
// Adds the time since BeginRender and the number of rendered particles to this frame's totals.
void TFXParticleTemplateProfile::EndRender(int nParticle) // FUNCTION: SHH 0x11014c90
{
	m_nMillisecondRender += TTimerManager::GetClocksDeltaAndConvertMs(s_particleProfileTimerStart);
	++m_nRenderCall;
	m_nRenderParticle += nParticle;
}
// Starts the shared timer before new particles are created.
void TFXParticleTemplateProfile::BeginEmit() // FUNCTION: SHH 0x11014cf0
{
	s_particleProfileTimerStart = TTimerManager::GetClocks();
}
// Adds the time since BeginEmit and the number of created particles to this frame's totals.
void TFXParticleTemplateProfile::EndEmit(int nParticle) // FUNCTION: SHH 0x11014d10
{
	m_nMillisecondEmit += TTimerManager::GetClocksDeltaAndConvertMs(s_particleProfileTimerStart);
	m_nEmitParticle += nParticle;
}
// Ends the profile frame of every particle template. Without applyData the counters are only cleared.
void TFXParticleTemplateProfile::TrackAll(bool applyData) // FUNCTION: SHH 0x11014d50
{
	for (TFXParticleTemplate* p = TFXParticleTemplate::s_pGlobalList; p; p = p->m_pNext)
	{
		p->m_profile.TrackFrame(applyData);
	}
}













// Adds the template to the global list used for profiling and sets the default normal and height maps. The
// third template created is also stored in s_pTempPtr, which nothing reads.
TFXParticleTemplate::TFXParticleTemplate() // FUNCTION: SHH 0x11014d90
	: m_TextureFrameWidth(1), m_TextureFrameHeight(1)
{
	m_miscRenderFlags = 0;
	static int templateCount;
	++templateCount;
	if (templateCount == 3)
	{
		s_pTempPtr = this;
	}
	m_pNext = s_pGlobalList;
	m_pPrev = 0;
	if (s_pGlobalList)
	{
		s_pGlobalList->m_pPrev = this;
	}
	s_pGlobalList = this;
	m_Simulation = 0;
	m_bEnableLightBlooming = false;
	m_normalMapName = TString("defaultpart_n");
	m_heightMapName = TString("defaultpart_s");







}
// Removes the template from the global list. Its simulations are not deleted.
TFXParticleTemplate::~TFXParticleTemplate() // FUNCTION: SHH 0x11014fd0
{

	if (m_pNext)
	{
		m_pNext->m_pPrev = m_pPrev;
	}

	ASSERT((m_pPrev == NULL) == (s_pGlobalList == this));
	if (m_pPrev)
	{
		m_pPrev->m_pNext = m_pNext;
	}
	else
	{
		s_pGlobalList = m_pNext;
	}



}
// Registers the load, free and dependency functions for particle templates with the resource manager.
void TFXParticleTemplate::Setup() // FUNCTION: SHH 0x11015120
{
	TResourceManager::RegisterAssetType(RESOURCETYPE_PARTICLE_TEMPLATE, false, ResourceSerialize, 0, ResourceFree, 0, Resource_GetDependencies, 0);
}
// Loads the textures the template uses; a missing one becomes the placeholder texture. Always returns true.
bool TFXParticleTemplate::PreCache() // FUNCTION: SHH 0x11015150
{
	m_TextureName.Path_GetName();
	IStandard->base.pIF->Res()->PreCache(m_TextureName, RESOURCETYPE_TEXTURE, 0);
	m_hndTexture = TParticleSynthInterface::GetInterface()->Texture_Precache(*m_TextureName, true);

	if (!m_hndTexture.IsPtrValid())
	{
		static TArraySorted<unsigned int, int> s_aFailedTextureIDArray;
		TIDString strTextureName(TString("%s%s", *m_Description, *m_TextureName));
		unsigned int nID = static_cast<unsigned int>(strTextureName.ToUlong());
		if (!s_aFailedTextureIDArray.Contains(nID))
		{
			s_aFailedTextureIDArray.Add(nID, nID);
			Warning(WARNING_FXArt, TString("TFXParticleTemplate (%s) unable to load Texture '%s'", *m_Description, *m_TextureName));
		}
	}

	if (m_ParticleParams.m_Flags & 0x1000)
	{
		m_normalMapName.Path_GetName();
		m_hndNormalTexture = TParticleSynthInterface::GetInterface()->Texture_Precache(*m_normalMapName, true);

		if (!m_hndNormalTexture.IsPtrValid())
		{
			static TArraySorted<unsigned int, int> s_aFailedTextureIDArray;
			TIDString strTextureName(TString("%s%s", *m_Description, *m_normalMapName));
			unsigned int nID = static_cast<unsigned int>(strTextureName.ToUlong());
			if (!s_aFailedTextureIDArray.Contains(nID))
			{
				s_aFailedTextureIDArray.Add(nID, nID);
				Warning(WARNING_FXArt, TString("TFXParticleTemplate (%s) unable to load Texture '%s'", *m_Description, *m_normalMapName));
			}
		}
	}
	else
	{
		m_hndNormalTexture = 0;
	}

	if (m_ParticleParams.m_Flags & 0x800)
	{
		m_heightMapName.Path_GetName();
		m_hndHeightTexture = TParticleSynthInterface::GetInterface()->Texture_Precache(*m_heightMapName, true);

		if (!m_hndHeightTexture.IsPtrValid())
		{
			static TArraySorted<unsigned int, int> s_aFailedTextureIDArray;
			// Original bug: passes *m_hndHeightTexture (TRndTexture by value) instead of *m_heightMapName.
			TIDString strTextureName(TString("%s%s", *m_Description, *m_hndHeightTexture));
			unsigned int nID = static_cast<unsigned int>(strTextureName.ToUlong());
			if (!s_aFailedTextureIDArray.Contains(nID))
			{
				s_aFailedTextureIDArray.Add(nID, nID);
				Warning(WARNING_FXArt, TString("TFXParticleTemplate (%s) unable to load Texture '%s'", *m_Description, *m_hndHeightTexture));
			}
		}
	}
	else
	{
		m_hndHeightTexture = 0;
	}















	return true;
}
// Copies the settings. The simulation chain is shared; loaded textures and frame layout are not copied.
void TFXParticleTemplate::operator=(const TFXParticleTemplate& CopyFrom) // FUNCTION: SHH 0x11015b00
{
	TFXTemplate::Copy(CopyFrom);
	m_Description.Set("%s", *CopyFrom.m_Description);
	m_CommonParams = CopyFrom.m_CommonParams;
	m_Emitter = CopyFrom.m_Emitter;
	m_CreationParams = CopyFrom.m_CreationParams;
	m_ParticleParams = CopyFrom.m_ParticleParams;
	m_TextureName.Set("%s", *CopyFrom.m_TextureName);
	m_normalMapName.Set("%s", *CopyFrom.m_normalMapName);
	m_heightMapName.Set("%s", *CopyFrom.m_heightMapName);
	m_Simulation = CopyFrom.m_Simulation;
	m_bEnableLightBlooming = CopyFrom.m_bEnableLightBlooming;
}
// Adds a simulation to the end of the template's chain. Always returns true.
bool TFXParticleTemplate::AddSimulation(TFXParticleSim* pNewSim) // FUNCTION: SHH 0x11015c40
{
	ASSERT(pNewSim);

	bool bResult = true;
	if (m_Simulation)
	{
		TFXParticleSim* pSim = m_Simulation;
		while (pSim->Next())
		{
			pSim = pSim->Next();
		}
		pSim->SetNext(pNewSim);
	}
	else
	{
		m_Simulation = pNewSim;
	}

	return bResult;
}



// Removes a simulation from the template's chain and deletes it. Returns false if it is not in the chain.
bool TFXParticleTemplate::DeleteSimulation(TFXParticleSim* pDeleteSim) // FUNCTION: SHH 0x11015cd0
{
	bool bSuccess = false;
	TFXParticleSim* pSim = m_Simulation;
	TFXParticleSim* pPrev = 0;
	bool bFound = false;
	while (pSim)
	{
		if (pDeleteSim == pSim)
		{
			bFound = true;
			break;
		}
		pPrev = pSim;
		pSim = pSim->Next();
	}
	if (bFound && pSim)
	{
		if (!pPrev)
		{
			m_Simulation = m_Simulation->Next();
		}
		else
		{
			pPrev->SetNext(pSim->Next());
		}
		bSuccess = TFXParticleSim::DeleteSim(pSim);
	}

	return bSuccess;
}







// Returns the number of simulations in the template's chain.
int TFXParticleTemplate::SimulationCount() // FUNCTION: SHH 0x11015d80
{
	return TFXParticleSim::CountSims(m_Simulation);
}
// Reads or writes the template and corrects values of old versions. Writing also lists the textures used.
void TFXParticleTemplate::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x11015da0
{
	if (aArchive.IsFileEIFF() || !aArchive.IsReading())
	{
		aArchive.BeginEIFFMode();
		aArchive.ChunkBegin("PTMC", -1, 0xff, false);
	}
	else if (aArchive.IsReading())
	{
		aArchive << aArchive.version;
	}

	aArchive << m_Description;
	aArchive << m_TextureName;

	if (aArchive.version >= 0xb000d)
	{
		aArchive << m_normalMapName;
		aArchive << m_heightMapName;
	}

	aArchive << m_bEnableLightBlooming;

	m_CommonParams.Serialize(aArchive);
	m_CreationParams.Serialize(aArchive);
	m_ParticleParams.Serialize(aArchive);
	m_Emitter.Serialize(aArchive);

	if (m_CommonParams.m_SystemLifespan <= 0.0)
	{
		Warning(WARNING_FXArt, TString("Warning: Particle Template %s has a system lifetime of 0!", GetName()));
	}

	if (aArchive.IsReading())
	{
		TFXParticleSim::DeleteAllSims(m_Simulation);
		TFXParticleSim* pSim = 0;
		int nCount;
		aArchive << nCount;






		ASSERTMSG(nCount < 32, TString("TFXParticleTemplate::Serialize() - Attempting to serialize in more than 32 simulations!  This is probably corrupt data, \n(else remove this assert in a case where there ARE more than 32 simulations!"));
		for (int i = 0; i < nCount; ++i)
		{
			TFXParticleSim::SerializeSim(aArchive, pSim);
			if (pSim)
			{
				AddSimulation(pSim);
			}
		}

		if (aArchive.version < 0x90020 && m_CommonParams.m_OrientMode == 2)
		{
			m_ParticleParams.m_Size.GetMaxField() *= 2.0;
			m_ParticleParams.m_Size.GetMinField() *= 2.0;
		}

		if (aArchive.version < 0x90036 && m_CommonParams.m_OrientMode == 0)
		{
			m_CreationParams.m_SpinIncPos.SetMinimum((float)(m_CreationParams.m_SpinIncPos.GetMinimum() + 180.0));
			m_CreationParams.m_SpinIncPos.SetMaximum((float)(m_CreationParams.m_SpinIncPos.GetMaximum() + 180.0));
		}

		m_TextureFrameHeight = 1;
		if (aArchive.version >= 0xb0021)
		{
			aArchive << m_TextureFrameHeight;
		}

		m_TextureFrameWidth = static_cast<int>(m_ParticleParams.m_TextureFrame.GetMaximum() / m_TextureFrameHeight);
		if (m_TextureFrameWidth % m_TextureFrameHeight != 0)
		{
			m_TextureFrameWidth++;
		}
	}
	else
	{
		int nCount = TFXParticleSim::CountSims(m_Simulation);
		aArchive << nCount;
		for (TFXParticleSim* pSim = m_Simulation; pSim; pSim = pSim->Next())
		{
			TFXParticleSim::SerializeSim(aArchive, pSim);
		}
		aArchive << m_TextureFrameHeight;
	}

	if (aArchive.IsFileEIFF())
	{
		aArchive.ChunkEnd("PTMC");
		if (!aArchive.IsReading())
		{
			aArchive.ChunkBegin("DPND", -1, 0xff, false);
			unsigned int numDependencies = 0;
			if (m_TextureName.Length())
			{
				numDependencies++;
			}
			if (m_normalMapName.Length())
			{
				numDependencies++;
			}
			if (m_heightMapName.Length())
			{
				numDependencies++;
			}
			aArchive << numDependencies;
			unsigned short resourceType = RESOURCETYPE_TEXTURE;
			unsigned int filenameLength = 0;
			if (m_TextureName.Length())
			{
				aArchive << resourceType;
				TString filename = m_TextureName;
				filename.Path_GetName();
				filenameLength = strlen(*filename) + 1;
				aArchive << filenameLength;
				aArchive.Serialize((void*)*filename, filenameLength);
			}
			if (m_normalMapName.Length())
			{
				aArchive << resourceType;
				TString filename = m_normalMapName;
				filename.Path_GetName();
				filenameLength = strlen(*filename) + 1;
				aArchive << filenameLength;
				aArchive.Serialize((void*)*filename, filenameLength);
			}
			if (m_heightMapName.Length())
			{
				aArchive << resourceType;
				TString filename = m_heightMapName;
				filename.Path_GetName();
				filenameLength = strlen(*filename) + 1;
				aArchive << filenameLength;
				aArchive.Serialize((void*)*filename, filenameLength);
			}
			aArchive.ChunkEnd("DPND");
		}
		aArchive.EndEIFFMode();
	}



























}
// Loads a template for the resource manager. Warns about an old format from 2500 bytes upwards.
void* TFXParticleTemplate::ResourceSerialize(TArchive& aArchive, int archiveLength, const TFileName& filename, void* pAppData) // FUNCTION: SHH 0x11016620
{
	Mem_PushCategory("Particles", MEMORYGROUP_FX_UI);


	TFXParticleTemplate* pDst = new TFXParticleTemplate();

	if (archiveLength >= 2500)
	{






		pDst->Serialize(aArchive);
		Warning(WARNING_FXArt, TString("WARNING: Loaded an old-style particle template (%s)", filename.GetFullPath(APPEND_SEPARATOR)));
	}
	else
	{
		pDst->Serialize(aArchive);
	}



	Mem_PopCategory("Particles");

	pDst->m_Description.Empty();
	pDst->m_TextureName.ReplaceCharacter(':', '\\');
	pDst->m_normalMapName.ReplaceCharacter(':', '\\');
	pDst->m_heightMapName.ReplaceCharacter(':', '\\');

	return pDst;
}
// Deletes a particle template for the resource manager.
void TFXParticleTemplate::ResourceFree(void* pData) // FUNCTION: SHH 0x110167d0
{
	delete static_cast<TFXParticleTemplate*>(pData);
}
// Lists the textures a template file needs without loading it. Finds none before version 0xB0015.
void TFXParticleTemplate::Resource_GetDependencies(TArchiveReadFile& archive, TArray<TFileDependency>& fileDependencies) // FUNCTION: SHH 0x11016810
{

	if (archive.IsFileEIFF())
	{
		archive.BeginEIFFMode();
		if (archive.version >= 0xB0015)
		{
			archive.ChunkBegin("PTMC", -1, 255, false);
			archive.ChunkEnd("PTMC");
			archive.ChunkBegin("DPND", -1, 255, false);
			unsigned int numDependencies = 0;
			archive << numDependencies;
			for (unsigned int i = 0; i < numDependencies; ++i)
			{
				unsigned short resourceType = 0xffff;
				archive << resourceType;
				char nameBuf[1024];
				unsigned int nameLength = 0;
				archive << nameLength;
				archive.Serialize(nameBuf, nameLength);
				TFileDependency& dependency = fileDependencies.AddAndGet(TFileDependency());
				dependency.m_iStreamGroup = -1;
				dependency.m_iFileType = resourceType;
				dependency.m_strFileName = TIDString(nameBuf);
			}
			archive.ChunkEnd("DPND");
		}
		archive.EndEIFFMode();
	}












}
// Exposes lifespan, start angle, velocity, direction and intensity of new particles to the editor.
void TFXParticleCreationParams::GetOptionsList(TOptionsList& options) // FUNCTION: SHH 0x11016a30
{
	options.Opt_AddMod("Particle Lifespan", m_ParticleLifespan, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"The number of seconds an individual particle will live.");
	options.Opt_AddMod("Spin Position", m_SpinIncPos, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"The angle in the particle's spin at which it will start.");
	options.Opt_AddMod("Velocity", m_Velocity, -1.0e38f, 1.0e38f, "%0.2f", 0);

	options.Opt_AddGroupPush("Direction", 0)->SetHelpText(
		"The initial direction of the particle.");
	options.Opt_AddMod("X", m_Direction.x, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"The initial direction of the particle.");
	options.Opt_AddMod("Y", m_Direction.y, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"The initial direction of the particle.");
	options.Opt_AddMod("Z", m_Direction.z, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"The initial direction of the particle.");
	options.Opt_AddGroupPop("Direction", 0);

	options.Opt_AddMod("Intensity", m_Intensity, -1.0e38f, 1.0e38f, "%0.2f", 0);
}
// Exposes size, blending, lighting, spin, weight and behaviour flags of living particles to the editor.
void TFXParticleLivingParams::GetOptionsList(TOptionsList& options) // FUNCTION: SHH 0x11016f20
{
	if (m_strBlendModes.Length() == 0)
	{
		m_strBlendModes.Add("Additive");
		m_strBlendModes.Add("Average");
	}

	options.Opt_AddGroupPush("Visual", 0)->SetHelpText(
		"Options that affect the way a particle looks during its life.");
	options.Opt_AddMod("Size", m_Size, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"The size of each particle.");
	options.Opt_AddAspectRatioMod("Aspect Ratio", m_AspectRatio, 0)->SetHelpText(
		"The aspect ratio of each particle.");
	options.Opt_AddIntDropList("Blend Mode", reinterpret_cast<int&>(m_BlendMode), m_strBlendModes, 0)->SetHelpText(
		"How to blend overlapping particles.  Additive will make them get brighter as they overlap.  Average will have them retain their color.");
	options.Opt_AddMod("Alpha", m_Alpha, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"The opacity of each particle.");
	options.Opt_AddFloat("Normal Map Scale", m_normalMapScale, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"!!!!FILL THIS OUT!!!!");
	options.Opt_AddFloat("Specular Power", m_specularPower, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"!!!!FILL THIS OUT!!!!");
	options.Opt_AddFloat("Parallax Scale", m_parallaxScale, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"!!!!FILL THIS OUT!!!!");

	options.Opt_AddGroupPush("Colors", 0);
	options.Opt_AddRGBA("Diffuse Light Tint", reinterpret_cast<TRGBA&>(m_diffuseTint), 0)->SetHelpText(
		"!!!!FILL THIS OUT!!!!");
	options.Opt_AddRGBA("Specular Light Tint", reinterpret_cast<TRGBA&>(m_specularTint), 0)->SetHelpText(
		"!!!!FILL THIS OUT!!!!");
	options.Opt_AddGroupPop("Colors", 0);

	options.Opt_AddGroupPop("Visual", 0);

	options.Opt_AddGroupPush("Movement", 0);
	options.Opt_AddSpinOffset("Spin Offset", m_SpinOffset, &m_Size.m_fMaximum, &m_AspectRatio.m_fMaximum, 0)->SetHelpText(
		"The vector to offset each particle's rotation by.");
	options.Opt_AddMod("Spin Rate", m_SpinRate, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"The number of degrees each particle should spin per second.");
	options.Opt_AddMod("Velocity", m_Velocity, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"The particle's velocity.  This is only valid when Directly Control Velocity is enabled.");
	options.Opt_AddMod("Weight", m_Weight, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"The amount of force gravity should exert on each particle.  This can be set negative for upward motion.");
	options.Opt_AddGroupPop("Movement", 0);

	options.Opt_AddGroupPush("Options", 0);
	options.Opt_AddFlagBit("Alternate Spin Direction", m_Flags, 1, 0)->SetHelpText(
		"When enabled, each new particle spawned will spin the opposite direction of the last.");
	options.Opt_AddFlagBit("Directly Control Velocity", m_Flags, 2, 0)->SetHelpText(
		"When enabled, each particle will directly control its own velocity as opposed to allowing the emitter to determine that.");
	options.Opt_AddFlagBit("Depth-Sort Particles", m_Flags, 4, 0)->SetHelpText(
		"When enabled, these particles will be depth-sorted among the other particles in the group.  This will slow down performance.");
	options.Opt_AddFlagBit("Control Starting Direction", m_Flags, 8, 0)->SetHelpText(
		"!!!FILL THIS OUT!!!");
	options.Opt_AddFlagBit("Attach Particles to Emitter", m_Flags, 0x10, 0)->SetHelpText(
		"When this is enabled, all previously spawned particles will move if the emitter moves.");
	options.Opt_AddFlagBit("Emission-Based Size", m_Flags, 0x20, 0)->SetHelpText(
		"!!!FILL THIS OUT!!!");
	options.Opt_AddFlagBit("Emission-Based Texture Frame", m_Flags, 0x40, 0)->SetHelpText(
		"!!!FILL THIS OUT!!!");
	options.Opt_AddFlagBit("Normal = Velocity", m_Flags, 0x80, 0);
	options.Opt_AddFlagBit("Normal = Emitter Velocity", m_Flags, 0x200, 0);
	options.Opt_AddFlagBit("Start Immediately", m_Flags, 0x100, 0);
	options.Opt_AddFlagBit("Creation Orientation Lock", m_Flags, 0x400, 0);
	options.Opt_AddFlagBit("Volumetric Rendering", m_Flags, 0x800, 0);
	options.Opt_AddFlagBit("Normal-Mapped Rendering", m_Flags, 0x1000, 0);
	options.Opt_AddFlagBit("Locally Sectored", m_Flags, 0x2000, 0);
	options.Opt_AddGroupPop("Options", 0);
}
// Exposes most settings in one list, but not the colour gradient, refraction or texture frame height.
void TFXParticleTemplate::GetOptionsList(TOptionsList& options) // FUNCTION: SHH 0x11017e20
{
	if (m_strOrientMode.Length() == 0)
	{
		m_strOrientMode.Add("Billboard");
		m_strOrientMode.Add("Velocity Aligned");
		m_strOrientMode.Add("Normal Aligned");
	}

	options.Opt_AddGroupPush("System Properties", 0)->SetHelpText(
		"Properties that affect how the entire system starts and stops.");
	options.Opt_AddFloat("System Lifespan", m_CommonParams.m_SystemLifespan, 0.0f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"The total number of seconds the entire system will live.");
	options.Opt_AddInteger("Precalculate Ticks", m_CommonParams.m_PrecalcTicks, 0, 0x7fffffff, 0)->SetHelpText(
		"The total number of ticks the system must pre-process before it starts.");
	options.Opt_AddGroupPop("System Properties", 0);

	options.Opt_AddGroupPush("Emission", 0)->SetHelpText(
		"Properties that affect the emitter and how particles are emitted.");
	m_Emitter.GetOptionsList(options);
	options.Opt_AddGroupPop("Emission", 0);

	options.Opt_AddGroupPush("Starting Properties", 0)->SetHelpText(
		"Properties that are set when a new particle is born.");
	m_CreationParams.GetOptionsList(options);
	options.Opt_AddGroupPop("Starting Properties", 0);

	options.Opt_AddGroupPush("Living Properties", 0)->SetHelpText(
		"Properties that change over the course of a particle's life.");
	m_ParticleParams.GetOptionsList(options);
	options.Opt_AddGroupPop("Living Properties", 0);

	options.Opt_AddGroupPush("Textures", 0)->SetHelpText(
		"The textures used for rendering the particles.");
	options.Opt_AddIntDropList("Orient Mode", reinterpret_cast<int&>(m_CommonParams.m_OrientMode), m_strOrientMode, 0)->SetHelpText(
		"The particle orientation mode.  Billboard means camera-facing.  Velocity means camera-facing, but the particle follows its velocity.  Normal-aligned means the polygon's normal follows the velocity.");
	options.Opt_AddImage("Texture", m_TextureName, ".", 0)->SetHelpText(
		"The texture used on each particle.");
	options.Opt_AddMod("Frame", m_ParticleParams.m_TextureFrame, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"The current frame in the texture.");
	options.Opt_AddImage("Height Map", m_heightMapName, ".", 0)->SetHelpText(
		"The texture to use as the height map.");
	options.Opt_AddImage("Normal Map", m_normalMapName, ".", 0)->SetHelpText(
		"The texture to use as the normal map.");
	options.Opt_AddGroupPop("Textures", 0);
}
// Exposes system lifespan, precalculated ticks, depth sorting and orientation to the editor.
void TFXParticleTemplate::GetTemplateOptions(TOptionsList& options) // FUNCTION: SHH 0x11018620
{
	if (m_strOrientMode.Length() == 0)
	{
		m_strOrientMode.Add("Billboard");
		m_strOrientMode.Add("Velocity Aligned");
		m_strOrientMode.Add("Normal Aligned");
	}

	options.Opt_AddGroupPush("System Properties", 0)->SetHelpText(
		"Properties that affect how the entire system starts and stops.");
	options.Opt_AddFloat("System Lifespan", m_CommonParams.m_SystemLifespan, 0.0f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"The total number of seconds the entire system will live.");
	options.Opt_AddInteger("Precalculate Ticks", m_CommonParams.m_PrecalcTicks, 0, 0x7fffffff, 0)->SetHelpText(
		"The total number of ticks the system must instantly pre-process before it renders.");
	options.Opt_AddGroupPop("System Properties", 0);

	options.Opt_AddFlagBit("Depth-Sort Particles", m_ParticleParams.m_Flags, 4, 0)->SetHelpText(
		"When enabled, these particles will be depth-sorted among the other particles in the group.  This will slow down performance.");
	options.Opt_AddFlagBit("Locally Sectored", m_ParticleParams.m_Flags, 0x2000, 0)->SetHelpText(
		"???");

	options.Opt_AddGroupPush("Orientation", 0);
	options.Opt_AddIntDropList("Orient Mode", reinterpret_cast<int&>(m_CommonParams.m_OrientMode), m_strOrientMode, 0)->SetHelpText(
		"The particle orientation mode.  Billboard means camera-facing.  Velocity means camera-facing, but the particle rotates in the screen-relative direction it is moving.  Normal-aligned means the polygon's normal follows the velocity.");
	options.Opt_AddFlagBit("Normal = Velocity", m_ParticleParams.m_Flags, 0x80, 0)->SetHelpText(
		"When orientation is normal-aligned, this sets the normal of the particle to dynamically follow the direction of travel.");
	options.Opt_AddFlagBit("Normal = Emitter Velocity", m_ParticleParams.m_Flags, 0x200, 0);
	options.Opt_AddFlagBit("Creation Orientation Lock", m_ParticleParams.m_Flags, 0x400, 0)->SetHelpText(
		"When enabled, the particle's orientation is locked to what it was when it was emitted.");
	options.Opt_AddGroupPop("Orientation", 0);
}
// Exposes the emitter settings; the start direction appears only when its flag is on.
void TFXParticleTemplate::GetEmitterOptions(TOptionsList& options) // FUNCTION: SHH 0x11018b30
{
	m_Emitter.GetEmitterOptionsList(options);

	options.Opt_AddFlagBit("Attach Particles to Emitter", m_ParticleParams.m_Flags, 0x10, 0)->SetHelpText(
		"When this is enabled, all previously spawned particles will move with the emitter.");

	int nFlags = 0;
	options.Opt_AddFlagBit("Control Starting Direction", m_ParticleParams.m_Flags, 8, 0)->SetHelpText(
		"When enabled, the initial direction will override other directional parameters specified in the emitter.");

	if ((m_ParticleParams.m_Flags & 8) > 0)
	{
		options.Opt_AddGroupPush("Direction", nFlags)->SetHelpText(
			"The initial direction of the particle.  This is only visible when Control Starting Direction is enabled.");
		options.Opt_AddMod("X", m_CreationParams.m_Direction.x, -1.0e38f, 1.0e38f, "%0.2f", nFlags)->SetHelpText(
			"The initial direction of the particle.  This is only visible when Control Starting Direction is enabled.");
		options.Opt_AddMod("Y", m_CreationParams.m_Direction.y, -1.0e38f, 1.0e38f, "%0.2f", nFlags)->SetHelpText(
			"The initial direction of the particle.  This is only visible when Control Starting Direction is enabled.");
		options.Opt_AddMod("Z", m_CreationParams.m_Direction.z, -1.0e38f, 1.0e38f, "%0.2f", nFlags)->SetHelpText(
			"The initial direction of the particle.  This is only visible when Control Starting Direction is enabled.");
		options.Opt_AddGroupPop("Direction", nFlags);
	}

	options.Opt_AddGroupPush("Options", 0);
	m_Emitter.GetFlagOptionsList(options);
	options.Opt_AddFlagBit("Start Immediately", m_ParticleParams.m_Flags, 0x100, 0)->SetHelpText(
		"???");
	options.Opt_AddGroupPop("Options", 0);
}
// Exposes movement, textures, colour and lighting to the editor. Removes folders from the texture names.
void TFXParticleTemplate::GetParticleOptions(TOptionsList& options) // FUNCTION: SHH 0x11018fb0
{
	if (m_ParticleParams.m_strBlendModes.Length() == 0)
	{
		m_ParticleParams.m_strBlendModes.Add("Additive");
		m_ParticleParams.m_strBlendModes.Add("Average");
	}

	options.Opt_AddGroupPush("Movement/Scale", 0);
	options.Opt_AddMod("Particle Lifespan", m_CreationParams.m_ParticleLifespan, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"The number of seconds an individual particle will live.");
	options.Opt_AddMod("Size", m_ParticleParams.m_Size, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"The size of each particle.");
	options.Opt_AddFlagBit("Emission-Based Size", m_ParticleParams.m_Flags, 0x20, 0)->SetHelpText(
		"When enabled, particles are locked to having the size they emitted with.");
	options.Opt_AddAspectRatioMod("Aspect Ratio", m_ParticleParams.m_AspectRatio, 0)->SetHelpText(
		"The aspect ratio of each particle.");
	options.Opt_AddFlagBit("Directly Control Velocity", m_ParticleParams.m_Flags, 2, 0)->SetHelpText(
		"When enabled, each particle will directly control its own velocity as opposed to allowing the emitter to determine that.");
	if ((m_ParticleParams.m_Flags & 2) > 0)
	{
		options.Opt_AddMod("Velocity", m_ParticleParams.m_Velocity, -1.0e38f, 1.0e38f, "%0.2f", 0);
	}
	else
	{
		options.Opt_AddMod("Velocity", m_CreationParams.m_Velocity, -1.0e38f, 1.0e38f, "%0.2f", 0);
	}
	options.Opt_AddMod("Weight", m_ParticleParams.m_Weight, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"The amount of force gravity should exert on each particle.  This can be set negative for upward motion.");
	options.Opt_AddMod("Spin Position", m_CreationParams.m_SpinIncPos, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"The angle in the particle's spin at which it will start.");
	options.Opt_AddMod("Spin Rate", m_ParticleParams.m_SpinRate, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"The number of degrees each particle should spin per second.");
	options.Opt_AddSpinOffset("Spin Offset", m_ParticleParams.m_SpinOffset, &m_ParticleParams.m_Size.m_fMaximum, &m_ParticleParams.m_AspectRatio.m_fMaximum, 0)->SetHelpText(
		"The location, relative to the particle's center, upon which the particle uses to spin around.");
	options.Opt_AddFlagBit("Alternate Spin Direction", m_ParticleParams.m_Flags, 1, 0)->SetHelpText(
		"When enabled, each new particle spawned will spin the opposite direction of the last.");
	options.Opt_AddGroupPop("Movement/Scale", 0);

	options.Opt_AddGroupPush("Textures", 0);
	m_TextureName.Path_GetName();
	TFileName fileName;
	IStandard->base.pIF->Res()->QueryPath(*m_TextureName, RESOURCETYPE_TEXTURE, fileName);
	TOption_Image* pOption = static_cast<TOption_Image*>(options.Opt_AddImage("Diffuse Map", m_TextureName, fileName.GetFullPath(APPEND_SEPARATOR), 0)->SetHelpText(
		"The texture used on each particle."));
	m_normalMapName.Path_GetName();
	IStandard->base.pIF->Res()->QueryPath(*m_normalMapName, RESOURCETYPE_TEXTURE, fileName);
	pOption = static_cast<TOption_Image*>(options.Opt_AddImage("Normal Map", m_normalMapName, fileName.GetFullPath(APPEND_SEPARATOR), 0)->SetHelpText(
		"The texture to use as the normal map."));
	options.Opt_AddFloat("Normal Map Scale", m_ParticleParams.m_normalMapScale, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"???");
	m_heightMapName.Path_GetName();
	IStandard->base.pIF->Res()->QueryPath(*m_heightMapName, RESOURCETYPE_TEXTURE, fileName);
	pOption = options.Opt_AddImage("Height Map", m_heightMapName, fileName.GetFullPath(APPEND_SEPARATOR), 0);
	pOption->SetHelpText("The texture to use as the height map.");
	pOption->m_bUseRelativePath = false;
	options.Opt_AddFloat("Parallax Scale", m_ParticleParams.m_parallaxScale, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"???");
	options.Opt_AddMod("Frame", m_ParticleParams.m_TextureFrame, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"The current frame in the texture.");
	options.Opt_AddInteger("Texture Frame Height", m_TextureFrameHeight, static_cast<int>(0x80000002), 0x7fffffff, 0)->SetHelpText(
		"The height of the texture in frames");
	options.Opt_AddFlagBit("Emission-Based Texture Frame", m_ParticleParams.m_Flags, 0x40, 0)->SetHelpText(
		"The texture frame chosen at emission-time is held for the lifetime of each particle.");
	options.Opt_AddIntDropList("Blend Mode", reinterpret_cast<int&>(m_ParticleParams.m_BlendMode), m_ParticleParams.m_strBlendModes, 0)->SetHelpText(
		"How to blend overlapping particles.  Additive will make them get brighter as they overlap.  Average will have them retain their color.");
	options.Opt_AddColorGradient("Color", m_CreationParams.m_ColorTable, &m_CreationParams.m_ColorTableCount, &m_ParticleParams.m_bUseEndColor, &m_ParticleParams.m_EndColor, 0)->SetHelpText(
		"The color gradient to apply to the texture over its lifetime and the range of colors to choose from when creating new particles.");
	options.Opt_AddMod("Alpha", m_ParticleParams.m_Alpha, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"The opacity of each particle.");
	options.Opt_AddFlagBit("Render Refracted", m_ParticleParams.m_Flags, 0x8000, 0);
	options.Opt_AddFloat("Refraction Scale", m_ParticleParams.m_refractionScale, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"???");
	options.Opt_AddGroupPop("Textures", 0);

	options.Opt_AddGroupPush("Lighting", 0);
	options.Opt_AddFloat("Specular Power", m_ParticleParams.m_specularPower, -1.0e38f, 1.0e38f, "%0.2f", 0)->SetHelpText(
		"???");
	// Original stores the returned option pointers into locals without using them further.
	TOption_RGB* pSpecOpt = options.Opt_AddColor("Specular Light Tint", m_ParticleParams.m_specularTint, 0);
	TOption_RGB* pDiffOpt = options.Opt_AddColor("Diffuse Light Tint", m_ParticleParams.m_diffuseTint, 0);
	options.Opt_AddFlagBit("Affected By Lights", m_ParticleParams.m_Flags, 0x1000, 0);
	options.Opt_AddFlagBit("Local Light Is Sunlight", m_ParticleParams.m_Flags, 0x4000, 0);
	options.Opt_AddFlagBit("Volumetric Rendering", m_ParticleParams.m_Flags, 0x800, 0);
	options.Opt_AddMod("Intensity", m_CreationParams.m_Intensity, -1.0e38f, 1.0e38f, "%0.2f", 0);
	options.Opt_AddGroupPop("Lighting", 0);
}
// Copies the velocity to the setting that the "Directly Control Velocity" flag selects.
void TFXParticleTemplate::SwapVelocity() // FUNCTION: SHH 0x1101a3c0
{
	enum { USE_CREATION_VELOCITY = 2 };
	if ((m_ParticleParams.m_Flags & USE_CREATION_VELOCITY) > 0)
	{
		m_ParticleParams.m_Velocity = m_CreationParams.m_Velocity;
	}
	else
	{
		m_CreationParams.m_Velocity = m_ParticleParams.m_Velocity;
	}
}
// Works out the frames per texture row. The rounding can be wrong: 8 frames in 4 rows give 3, not 2.
void TFXParticleTemplate::ResetTextureWidth() // FUNCTION: SHH 0x1101a410
{
	float frameCount = m_ParticleParams.m_TextureFrame.m_fMaximum;
	m_TextureFrameWidth = static_cast<int>(frameCount / m_TextureFrameHeight);
	if (m_TextureFrameWidth % m_TextureFrameHeight)
	{
		++m_TextureFrameWidth;
	}
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1101bf90 ??_ETFXParticleTemplate@@UAEPAXI@Z
// FUNCTION: SHH 0x1101bfd0 ??4TFXParticleEmitterObject@@QAEAAV0@ABV0@@Z
// FUNCTION: SHH 0x1101c0b0 ??4TFXParticleCreationParams@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1101c1b0 ??4TFXParticleLivingParams@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1101c3b0 ??4TFXParticleEmitter@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1101c460 ??4TFXModVectorAttribute@@QAEAAU0@ABU0@@Z



// Out-of-line instances owned by this object.
// FUNCTION: SHH 0x1101c4c0 ??D?$TResource@UTRndTexture@@@@QAEAAUTRndTexture@@XZ

// FUNCTION: SHH 0x1101c570 ?Add@?$TArraySorted@IH@@QAEHABHABI@Z

// FUNCTION: SHH 0x1101c740 ?SearchItemIndex@?$TArraySorted@IH@@QBEHABH@Z

// FUNCTION: SHH 0x1101c8a0 ?SearchItem@?$TArraySorted@IH@@IBEHABH@Z

