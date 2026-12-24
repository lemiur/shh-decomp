#include "RenderAPI.h"
#include "FXStripTemplate.h"
#include "RndParticleInterface.h"
#include "../material/RndTexture.h"
#include "../../../StdGlobal/EGInterface.h"
#include "StdDynArray.hpp"
#include "StdArchive.h"
#include "StdFileName.h"









































// Defaults to a white, additive strip without a time limit, whose segments live for 2 seconds and fade out.
TFXStripTemplate::TFXStripTemplate() // FUNCTION: SHH 0x1101c9d0
	: m_useSimpleTextureNamingConventions(false), m_stripColor(TColor(0xFFFFFFFF)), m_uvScrollSpeed(0.0f, 0.0f), m_stripAlpha(1.0f),
	  m_fadeInTime(0.0f), m_fadeOutTime(0.0f), m_fadeInRatio(0.0f), m_fadeOutRatio(0.0f), m_texLength(0.0f), m_texFrameTime(0.2f),
	  m_endPointAlpha(0.0f), m_baseAlpha(1.0f), m_tipAlpha(1.0f), m_lifetime(0.0f), m_segLifetime(2.0f), m_textureFrames(0),
	  m_persistent(false), m_addMode(true), m_UseHeatHaze(false), m_lifetimeFade(true) {}
bool TFXStripTemplate::PreCache() // FUNCTION: SHH 0x1101cc10
{
	bool found = false;
	if (m_useSimpleTextureNamingConventions)
	{
		TResource<TRndTexture> tex = TParticleSynthInterface::GetInterface()->Texture_Precache(*m_texturePath, true);
		if (tex.IsPtrValid())
		{
			m_textures.Add(tex);
			found = true;
		}
	}
	else
	{
		struct TInline
		{
			static bool FoundTexture(TString& strTexture)
			{
				if (IStandard->base.pIF->Res()->QueryResourceExists(strTexture, RESOURCETYPE_TEXTURE))
					return true;
				TString strPrependTexturePath("textures\\%s", *strTexture);
				if (IStandard->base.pIF->Res()->QueryResourceExists(strPrependTexturePath, RESOURCETYPE_TEXTURE))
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

		if (m_textures.IsEmpty())
		{
			if (!m_texturePath.IsEmpty())
			{
				if (m_textureFrames)
				{
					TString texturePath(m_texturePath);
					TInline::StripTextureNumber(texturePath);
					for (int i = 0; i < m_textureFrames; ++i)
					{
						TString texture("%s%02d", *texturePath, i + 1);
						if (TInline::FoundTexture(texture))
						{
							TResource<TRndTexture> tex = TParticleSynthInterface::GetInterface()->Texture_Precache(*texture, true);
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
						TResource<TRndTexture> tex = TParticleSynthInterface::GetInterface()->Texture_Precache(*texture, true);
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
	}
	return found;
}






















// Finds a binding (a named attachment point of the strip) by name, ignoring case. No strip type defines
// bindings, so this always returns false and leaves index unchanged.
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


// Forgets the loaded textures, so that PreCache can load them again.
void TFXStripTemplate::ClearTextures() // FUNCTION: SHH 0x1101d130
{
	m_textures.Clear();
}















































// Reads or writes the strip settings and the default position of each binding. When reading, the positions are
// skipped if their number does not match this strip. The wave deformer is not stored, and heat haze is off in
// files before version 0x9003C.
void TFXStripTemplate::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x1101d150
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
	if (aArchive.version >= 0x9003c)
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













// Copies the settings of another strip template; see Copy for what is left out.
TFXStripTemplate& TFXStripTemplate::operator=(const TFXStripTemplate& aSource) // FUNCTION: SHH 0x1101d430
{
	Copy(aSource);
	return *this;
}

// Copies the strip settings. The strip opacity, the simple texture naming flag and the loaded textures are not
// copied.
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

















// Deletes a strip template for the resource manager.
void TFXStripTemplate::ResourceFree(void* pData) // FUNCTION: SHH 0x1101d680
{
	delete static_cast<TFXStripTemplate*>(pData);
}

// Compiler-generated in this object:
// FUNCTION: SHH 0x1101db90 ??_GTFXStripTemplate@@UAEPAXI@Z
// FUNCTION: SHH 0x1101dbd0 ??4TFXModTexUVAttribute@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x1101cf00 ?FoundTexture@TInline@?9??PreCache@TFXStripTemplate@@UAE_NXZ@SA_NAAUTString@@@Z
// FUNCTION: SHH 0x1101d040 ?StripTextureNumber@TInline@?9??PreCache@TFXStripTemplate@@UAE_NXZ@SAXAAUTString@@@Z
// FUNCTION: SHH 0x1101d9f0 ??0TFXModMapper@@QAE@XZ
// FUNCTION: SHH 0x1101da50 ??0TFXModAttribute@@QAE@M@Z
// FUNCTION: SHH 0x1101daf0 ?GetTypeInfo@TFXStripTemplate@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1101db20 ?GetParentTypeInfo@TFXStripTemplate@@UBE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x1101db50 ?GetTypeName@TFXStripTemplate@@UAEPBDXZ
// FUNCTION: SHH 0x1101db70 ?CreateInstance@TFXStripTemplate@@UBEPAUTFXStripInstance@@AAU?$TResource@UTFXStripTemplate@@@@@Z
// FUNCTION: SHH 0x1101dc10 ??4?$TArray@UTStripFXSineWave@@@@QAEAAU0@ABU0@@Z // The array assignment's helper stack frame differs from retail.
// FUNCTION: SHH 0x1101dcf0 ??0?$TArray@U?$TResource@UTRndTexture@@@@@@QAE@XZ
// FUNCTION: SHH 0x1101dd70 ?Clear@?$TArray@U?$TResource@UTRndTexture@@@@@@QAEXXZ
// FUNCTION: SHH 0x1101de10 ?Add@?$TArray@U?$TResource@UTRndTexture@@@@@@QAEHABU?$TResource@UTRndTexture@@@@@Z
// FUNCTION: SHH 0x1101df60 ?Reset@?$TArray@UTStripFXSineWave@@@@QAEXXZ
// FUNCTION: SHH 0x1101e030 ?Add@?$TArray@UTStripFXSineWave@@@@QAEXABU1@@Z // The range Add helper's inline stack frame differs.
// FUNCTION: SHH 0x1101e0c0 ?Add@?$TArray@UTStripFXSineWave@@@@QAEHABUTStripFXSineWave@@@Z
// FUNCTION: SHH 0x1101e270 ?Erase@?$TArray@UTStripFXSineWave@@@@QAEXPAUTStripFXSineWave@@0@Z
// FUNCTION: SHH 0x1101e390 ?Expand@?$TArray@U?$TResource@UTRndTexture@@@@@@AAEXH@Z
// FUNCTION: SHH 0x1101e430 ?MoveToNewBuffer@?$TArray@U?$TResource@UTRndTexture@@@@@@AAEXXZ
// FUNCTION: SHH 0x1101e500 ?Expand@?$TArray@UTStripFXSineWave@@@@AAEXH@Z
// FUNCTION: SHH 0x1101e5a0 ?MoveToNewBuffer@?$TArray@UTStripFXSineWave@@@@AAEXXZ
// FUNCTION: SHH 0x1101e6a0 ??$Add@PBUTStripFXSineWave@@@?$TArray@UTStripFXSineWave@@@@QAEXPBUTStripFXSineWave@@0@Z
// FUNCTION: SHH 0x1101e6e0 ?SetAllocLength@?$TArray@U?$TResource@UTRndTexture@@@@@@QAEXH@Z
// FUNCTION: SHH 0x1101e900 ?Allocate@?$TArray@U?$TResource@UTRndTexture@@@@@@CAPAU?$TResource@UTRndTexture@@@@H@Z
// FUNCTION: SHH 0x1101e950 ?SetAllocLength@?$TArray@UTStripFXSineWave@@@@QAEXH@Z
// FUNCTION: SHH 0x1101ebc0 ?Allocate@?$TArray@UTStripFXSineWave@@@@CAPAUTStripFXSineWave@@H@Z
// FUNCTION: SHH 0x1101ec10 ?Erase@?$TArray@U?$TResource@UTRndTexture@@@@@@QAEXPAU?$TResource@UTRndTexture@@@@0@Z
