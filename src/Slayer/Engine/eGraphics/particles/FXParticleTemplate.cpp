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












static unsigned __int64 gProfileStartClocks;

// GLOBAL: SHH 0x11dfd388
TFXParticleTemplate* TFXParticleTemplate::s_pGlobalList;
TFXParticleTemplate* TFXParticleTemplate::s_pTempPtr;
TArray<TString> TFXParticleTemplate::m_strOrientMode;
TArray<TString> TFXParticleLivingParams::m_strBlendModes;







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

TFXParticleLivingParams::~TFXParticleLivingParams() // FUNCTION: SHH 0x11014600
{
}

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









TFXParticleTemplateProfile::TFXParticleTemplateProfile() // FUNCTION: SHH 0x11014920
{
	MemSet(this, 0, sizeof(*this));
}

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
	gProfileStartClocks = TTimerManager::GetClocks();
}

void TFXParticleTemplateProfile::EndTick(int nParticle) // FUNCTION: SHH 0x11014c10
{
	m_nMillisecondTick += TTimerManager::GetClocksDeltaAndConvertMs(gProfileStartClocks);
	++m_nTickCall;
	m_nTickParticle += nParticle;
}

void TFXParticleTemplateProfile::BeginRender() // FUNCTION: SHH 0x11014c70
{
	gProfileStartClocks = TTimerManager::GetClocks();
}

void TFXParticleTemplateProfile::EndRender(int nParticle) // FUNCTION: SHH 0x11014c90
{
	m_nMillisecondRender += TTimerManager::GetClocksDeltaAndConvertMs(gProfileStartClocks);
	++m_nRenderCall;
	m_nRenderParticle += nParticle;
}

void TFXParticleTemplateProfile::BeginEmit() // FUNCTION: SHH 0x11014cf0
{
	gProfileStartClocks = TTimerManager::GetClocks();
}

void TFXParticleTemplateProfile::EndEmit(int nParticle) // FUNCTION: SHH 0x11014d10
{
	m_nMillisecondEmit += TTimerManager::GetClocksDeltaAndConvertMs(gProfileStartClocks);
	m_nEmitParticle += nParticle;
}

void TFXParticleTemplateProfile::TrackAll(bool applyData) // FUNCTION: SHH 0x11014d50
{
	for (TFXParticleTemplate* p = TFXParticleTemplate::s_pGlobalList; p; p = p->m_pNext)
	{
		p->m_profile.TrackFrame(applyData);
	}
}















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

void TFXParticleTemplate::Setup() // FUNCTION: SHH 0x11015120
{
	TResourceManager::RegisterAssetType(RESOURCETYPE_PARTICLE_TEMPLATE, false, ResourceSerialize, 0, ResourceFree, 0, Resource_GetDependencies, 0);
}

bool TFXParticleTemplate::PreCache() // STUB: SHH 0x11015150 // Texture precaching still needs the numbered-frame and companion-map asset lookup.
{











































































	return false;
}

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








int TFXParticleTemplate::SimulationCount() // FUNCTION: SHH 0x11015d80
{
	return TFXParticleSim::CountSims(m_Simulation);
}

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

void TFXParticleTemplate::ResourceFree(void* pData) // FUNCTION: SHH 0x110167d0
{
	delete static_cast<TFXParticleTemplate*>(pData);
}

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

// STUB: SHH 0x11016a30 (no PDB evidence: ?GetOptionsList@TFXParticleCreationParams@@QAEXAAUTOptionsList@@@Z) // The creation options need the canonical PC editor TOptionsList declarations.

// STUB: SHH 0x11016f20 (no PDB evidence: ?GetOptionsList@TFXParticleLivingParams@@QAEXAAUTOptionsList@@@Z) // The living options need the canonical PC editor TOptionsList declarations.

// STUB: SHH 0x11017e20 (no PDB evidence: ?GetOptionsList@TFXParticleTemplate@@UAEXAAUTOptionsList@@@Z) // The template options dispatcher still needs the PC editor field and group calls.

// STUB: SHH 0x11018620 (no PDB evidence: ?GetTemplateOptions@TFXParticleTemplate@@UAEXAAUTOptionsList@@@Z) // The template editor group still needs the canonical TOptionsList operation signatures.

// STUB: SHH 0x11018b30 (no PDB evidence: ?GetEmitterOptions@TFXParticleTemplate@@UAEXAAUTOptionsList@@@Z) // The emitter editor group still needs the canonical TOptionsList operation signatures.

// STUB: SHH 0x11018fb0 (no PDB evidence: ?GetParticleOptions@TFXParticleTemplate@@UAEXAAUTOptionsList@@@Z) // The particle editor group still needs the canonical TOptionsList operation signatures.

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

void TFXParticleTemplate::GetOptionsList(TOptionsList&)
{
}

void TFXParticleTemplate::GetTemplateOptions(TOptionsList&)
{
}

void TFXParticleTemplate::GetEmitterOptions(TOptionsList&)
{
}

void TFXParticleTemplate::GetParticleOptions(TOptionsList&)
{
}


// Out-of-line instances owned by this object.
// FUNCTION: SHH 0x1101c4c0 ??D?$TResource@UTRndTexture@@@@QAEAAUTRndTexture@@XZ
template TRndTexture& TResource<TRndTexture>::operator*();
// FUNCTION: SHH 0x1101c570 ?Add@?$TArraySorted@IH@@QAEHABHABI@Z
template int TArraySorted<unsigned int, int>::Add(const int&, const unsigned int&);
// FUNCTION: SHH 0x1101c740 ?SearchItemIndex@?$TArraySorted@IH@@QBEHABH@Z
template int TArraySorted<unsigned int, int>::SearchItemIndex(const int&) const;
// FUNCTION: SHH 0x1101c8a0 ?SearchItem@?$TArraySorted@IH@@IBEHABH@Z
template int TArraySorted<unsigned int, int>::SearchItem(const int&) const;
