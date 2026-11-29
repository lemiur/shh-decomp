#include "FXStripTemplate.h"
#include "RndParticleInterface.h"
#include "../material/RndTexture.h"
#include "../../../StdGlobal/EGInterface.h"
#include "StdDynArray.hpp"
#include "StdArchive.h"
#include "StdFileName.h"











































TFXStripTemplate::TFXStripTemplate() // STUB: SHH 0x1101c9d0 // Recover modulation defaults and member initialization ordering.
	: m_useSimpleTextureNamingConventions(false), m_stripColor(TColor(255, 255, 255, 255)), m_uvScrollSpeed(0.0f, 0.0f), m_stripAlpha(1.0f),
	  m_fadeInTime(0.0f), m_fadeOutTime(0.0f), m_fadeInRatio(0.0f), m_fadeOutRatio(0.0f), m_texLength(0.0f), m_texFrameTime(0.2f),
	  m_endPointAlpha(0.0f), m_baseAlpha(1.0f), m_tipAlpha(1.0f), m_lifetime(0.0f), m_segLifetime(2.0f), m_textureFrames(0),
	  m_persistent(false), m_addMode(true), m_UseHeatHaze(false), m_lifetimeFade(true) {}
bool TFXStripTemplate::PreCache() // STUB: SHH 0x1101cc10 // Recover numbered texture discovery and the local TInline scope.
{
	bool found = false;
	if (m_useSimpleTextureNamingConventions)
	{
		TResource<TRndTexture> tex = IStandard->base.pIF->pParticleSynth->Texture_Precache(*m_texturePath, true);
		if (tex.IsPtrValid())
		{
			m_textures.Add(tex);
			found = true;
		}
	}
	else if (m_textures.IsEmpty())
	{
		if (!m_texturePath.IsEmpty())
		{
			struct TInline
			{
				static bool FoundTexture(TString& strTexture)
				{
					if (IStandard->base.pIF->Res()->QueryResourceExists(TFileName(strTexture, LOWERCASE), RESOURCETYPE_TEXTURE))
						return true;
					TString strPrependTexturePath("textures/%s", *strTexture);
					if (IStandard->base.pIF->Res()->QueryResourceExists(TFileName(strPrependTexturePath, LOWERCASE), RESOURCETYPE_TEXTURE))
					{
						strTexture = strPrependTexturePath;
						return true;
					}
					return false;
				}

				static void StripTextureNumber(TString& strTexture)
				{
					int length = strTexture.Length();
					for (int i = length - 1; i >= 0; --i)
					{
						if (strTexture[i] < '0' || strTexture[i] > '9')
						{
							length = i + 1;
							break;
						}
					}
					strTexture.SetLength(length);
				}
			};

			if (m_textureFrames)
			{
				TString texturePath(m_texturePath);
				TInline::StripTextureNumber(texturePath);
				for (int i = 0; i < m_textureFrames; ++i)
				{
					TString texture("%s%02d", *texturePath, i + 1);
					if (TInline::FoundTexture(texture))
					{
						TResource<TRndTexture> tex = IStandard->base.pIF->pParticleSynth->Texture_Precache(*texture, true);
						if (tex.IsPtrValid())
						{
							m_textures.Add(tex);
							found = true;
						}
					}
				}
			}
			else
			{
				TString texture(m_texturePath);
				if (TInline::FoundTexture(texture))
				{
					TResource<TRndTexture> tex = IStandard->base.pIF->pParticleSynth->Texture_Precache(*texture, true);
					if (tex.IsPtrValid())
					{
						m_textures.Add(tex);
						found = true;
					}
				}
			}
		}
	}
	else
		found = true;
	return found;
}
























bool TFXStripTemplate::GetBindingIndex(int& index, const char* bindName) const // FUNCTION: SHH 0x1101d0c0
{
	int i = 0;
	for (int count = GetBindingCount(); i < count; ++i)
	{
		if (StrICmp(bindName, GetBindingName(i)) == 0)
		{
			index = i;
			return true;
		}
	}
	return false;
}



void TFXStripTemplate::ClearTextures() // FUNCTION: SHH 0x1101d130
{
	m_textures.Clear();
}


















































void TFXStripTemplate::Serialize(TArchive& aArchive) // STUB: SHH 0x1101d150 // Recover versioned archive field and temporary lifetimes.
{
	m_uvScrollSpeed.Serialize(aArchive);
	m_stripAlpha.Serialize(aArchive);
	m_fadeInTime.Serialize(aArchive);
	m_fadeOutTime.Serialize(aArchive);
	m_fadeInRatio.Serialize(aArchive);
	m_fadeOutRatio.Serialize(aArchive);
	m_texLength.Serialize(aArchive);
	m_texFrameTime.Serialize(aArchive);
	m_endPointAlpha.Serialize(aArchive);
	m_baseAlpha.Serialize(aArchive);
	m_tipAlpha.Serialize(aArchive);
	aArchive << m_stripColor;
	aArchive << m_lifetime;
	aArchive << m_segLifetime;
	aArchive << m_textureFrames;
	aArchive << m_persistent;
	aArchive << m_addMode;
	aArchive << m_lifetimeFade;
	aArchive << m_texturePath;
	const unsigned int HeatHazeArchiveVersion = 0x9003c;
	if (aArchive.version >= HeatHazeArchiveVersion)
		aArchive << m_UseHeatHaze;
	else
		m_UseHeatHaze = false;

	int nBindCount = GetBindingCount();
	aArchive << nBindCount;
	TVector vSerializePosition;
	if (aArchive.IsReading())
	{
		if (nBindCount == GetBindingCount())
			for (int i = 0, count = nBindCount; i < count; ++i)
			{
				aArchive << vSerializePosition;
				SetDefaultBinding(i, vSerializePosition);
			}
	}
	else
	{
		for (int i = 0, count = nBindCount; i < count; ++i)
			if (GetDefaultBinding(i, vSerializePosition))
				aArchive << vSerializePosition;
	}

	// The PC build constructs a temporary deformer after processing the binding positions.
	TFXStripWaveDeformer m_deformer;
}














TFXStripTemplate& TFXStripTemplate::operator=(const TFXStripTemplate& aSource) // FUNCTION: SHH 0x1101d430
{
	Copy(aSource);
	return *this;
}



void TFXStripTemplate::Copy(const TFXStripTemplate& aSource) // FUNCTION: SHH 0x1101d450
{
	TFXTemplate::Copy(aSource);
	m_stripColor = aSource.m_stripColor;
	m_uvScrollSpeed = aSource.m_uvScrollSpeed;
	m_fadeInTime = aSource.m_fadeInTime;
	m_fadeOutTime = aSource.m_fadeOutTime;
	m_fadeInRatio = aSource.m_fadeInRatio;
	m_fadeOutRatio = aSource.m_fadeOutRatio;
	m_texLength = aSource.m_texLength;
	m_texFrameTime = aSource.m_texFrameTime;
	m_endPointAlpha = aSource.m_endPointAlpha;
	m_baseAlpha = aSource.m_baseAlpha;
	m_tipAlpha = aSource.m_tipAlpha;
	m_deformer = aSource.m_deformer;
	m_lifetime = aSource.m_lifetime;
	m_segLifetime = aSource.m_segLifetime;
	m_textureFrames = aSource.m_textureFrames;
	m_persistent = aSource.m_persistent;
	m_addMode = aSource.m_addMode;
	m_UseHeatHaze = aSource.m_UseHeatHaze;
	m_lifetimeFade = aSource.m_lifetimeFade;
	m_texturePath = aSource.m_texturePath;
}
void TFXStripTemplate::Setup() // FUNCTION: SHH 0x1101d660
{
	TResourceManager::RegisterAssetType(RESOURCETYPE_STRIPFX_TEMPLATE, false, 0, 0, ResourceFree, 0, 0, 0);
}


















void TFXStripTemplate::ResourceFree(void* pData) // FUNCTION: SHH 0x1101d680
{
	delete static_cast<TFXStripTemplate*>(pData);
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x1101db90 ??_GTFXStripTemplate@@UAEPAXI@Z
// FUNCTION: SHH 0x1101dbd0 ??4TFXModTexUVAttribute@@QAEAAU0@ABU0@@Z
// STUB: SHH 0x1101cf00 ?FoundTexture@TInline@?9??PreCache@TFXStripTemplate@@UAE_NXZ@SA_NAAUTString@@@Z // The local TInline scope number differs from retail.
// STUB: SHH 0x1101d040 ?StripTextureNumber@TInline@?9??PreCache@TFXStripTemplate@@UAE_NXZ@SAXAAUTString@@@Z // The local TInline scope number differs from retail.
// FUNCTION: SHH 0x1101d9f0 ??0TFXModMapper@@QAE@XZ
// STUB: SHH 0x1101da50 ??0TFXModAttribute@@QAE@M@Z // Recover the modulation attribute initializer's retail shape.
// FUNCTION: SHH 0x1101daf0 ?GetTypeInfo@TFXStripTemplate@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1101db20 ?GetParentTypeInfo@TFXStripTemplate@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1101db50 ?GetTypeName@TFXStripTemplate@@UAEPBDXZ
// FUNCTION: SHH 0x1101db70 ?CreateInstance@TFXStripTemplate@@UBEPAUTFXStripInstance@@AAU?$TResource@UTFXStripTemplate@@@@@Z
// STUB: SHH 0x1101dc10 ??4?$TArray@UTStripFXSineWave@@@@QAEAAU0@ABU0@@Z // The array assignment's helper stack frame differs from retail.
// FUNCTION: SHH 0x1101dcf0 ??0?$TArray@U?$TResource@UTRndTexture@@@@@@QAE@XZ
// FUNCTION: SHH 0x1101dd70 ?Clear@?$TArray@U?$TResource@UTRndTexture@@@@@@QAEXXZ
// STUB: SHH 0x1101de10 ?Add@?$TArray@U?$TResource@UTRndTexture@@@@@@QAEHABU?$TResource@UTRndTexture@@@@@Z // Recover array growth and resource construction.
// STUB: SHH 0x1101df60 ?Reset@?$TArray@UTStripFXSineWave@@@@QAEXXZ // The array reset's allocator helper stack frame differs.
// STUB: SHH 0x1101e030 ?Add@?$TArray@UTStripFXSineWave@@@@QAEXABU1@@Z // The range Add helper's inline stack frame differs.
// STUB: SHH 0x1101e0c0 ?Add@?$TArray@UTStripFXSineWave@@@@QAEHABUTStripFXSineWave@@@Z // Recover array growth and sine-wave element construction.
// FUNCTION: SHH 0x1101e270 ?Erase@?$TArray@UTStripFXSineWave@@@@QAEXPAUTStripFXSineWave@@0@Z
// FUNCTION: SHH 0x1101e390 ?Expand@?$TArray@U?$TResource@UTRndTexture@@@@@@AAEXH@Z
// FUNCTION: SHH 0x1101e430 ?MoveToNewBuffer@?$TArray@U?$TResource@UTRndTexture@@@@@@AAEXXZ
// FUNCTION: SHH 0x1101e500 ?Expand@?$TArray@UTStripFXSineWave@@@@AAEXH@Z
// FUNCTION: SHH 0x1101e5a0 ?MoveToNewBuffer@?$TArray@UTStripFXSineWave@@@@AAEXXZ
// FUNCTION: SHH 0x1101e6a0 ??$Add@PBUTStripFXSineWave@@@?$TArray@UTStripFXSineWave@@@@QAEXPBUTStripFXSineWave@@0@Z
// STUB: SHH 0x1101e6e0 ?SetAllocLength@?$TArray@U?$TResource@UTRndTexture@@@@@@QAEXH@Z // Recover resource-array resizing and cleanup.
// STUB: SHH 0x1101e900 ?Allocate@?$TArray@U?$TResource@UTRndTexture@@@@@@CAPAU?$TResource@UTRndTexture@@@@H@Z // Recover the allocator wrapper used for texture resource storage.
// STUB: SHH 0x1101e950 ?SetAllocLength@?$TArray@UTStripFXSineWave@@@@QAEXH@Z // Recover sine-wave array resizing and cleanup.
// STUB: SHH 0x1101ebc0 ?Allocate@?$TArray@UTStripFXSineWave@@@@CAPAUTStripFXSineWave@@H@Z // Recover the allocator wrapper used for sine-wave storage.
// FUNCTION: SHH 0x1101ec10 ?Erase@?$TArray@U?$TResource@UTRndTexture@@@@@@QAEXPAU?$TResource@UTRndTexture@@@@0@Z
