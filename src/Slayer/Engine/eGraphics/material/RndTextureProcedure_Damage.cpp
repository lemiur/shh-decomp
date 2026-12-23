#include "RenderAPI.h"
#include "RndTextureProcedure_Damage.h"
#include "RndDynamicTextureManager.h"
#include "StdDynArray.hpp"
#include "../../../Standard/StdMem_Track.h"
#include "TXMLPropertyFormatter.hpp"
























// Starts without splats or textures, set to the alpha method, which draws damage into one channel of a mask
// texture.
TRndTextureProcedure_Damage::TRndTextureProcedure_Damage()
	: TRndTextureProcedure(TYPE_DAMAGE, 1, TIDString("UnNamed")), readUint(0), m_BlitMethod(ALPHA_DAMAGE_METHOD), m_pOriginalDestinationTexture(0), m_pResultRenderTarget(0), m_NumOfSplatsRendered(0), m_NumOfSplatTextures(0), m_ppSplatTexturePalette(0) // FUNCTION: SHH 0x11077bf0
{

	m_pProcedureOutputData = new TRndTextureProcedureData;

}

// Frees the splat texture table and gives the result texture back to the texture manager. The output data
// object is not freed.
TRndTextureProcedure_Damage::~TRndTextureProcedure_Damage() // FUNCTION: SHH 0x11077da0
{
	if (m_ppSplatTexturePalette)
		delete[] m_ppSplatTexturePalette;

	if (m_pOriginalDestinationTexture)
		TRndDynamicTextureManager::ReleaseTexture(m_pOriginalDestinationTexture);

	if (m_pResultRenderTarget)
		TRndDynamicTextureManager::ReleaseTexture(m_pResultRenderTarget);
}

// Creates a copy with the same settings, textures and splats. The textures are shared with the original, not
// duplicated.
TRndTextureProcedure* TRndTextureProcedure_Damage::CreateInstance() const // FUNCTION: SHH 0x11077ea0
{
	TRndTextureProcedure_Damage* pNewProcedure = new TRndTextureProcedure_Damage;


	CopyBase(this, pNewProcedure);


	pNewProcedure->m_BlitMethod = m_BlitMethod;
	pNewProcedure->m_pOriginalDestinationTexture = m_pOriginalDestinationTexture;
	pNewProcedure->m_OriginalDestinationTextureChannel = m_OriginalDestinationTextureChannel;
	pNewProcedure->m_pResultRenderTarget = m_pResultRenderTarget;
	pNewProcedure->m_NumOfSplatsRendered = m_NumOfSplatsRendered;
	pNewProcedure->m_NumOfSplatTextures = m_NumOfSplatTextures;

	for (TSList<SplatState>::iterator iter = m_SplatData.begin(); iter != m_SplatData.end(); ++iter)
	{
		const SplatState* pSplatState = &*iter; // R36: The original takes the address of VC8's iterator temporary for the immediate copy.
		pNewProcedure->AddSplat(*pSplatState);
	}

	pNewProcedure->m_ppSplatTexturePalette = new TRndDynamicTexture*[m_NumOfSplatTextures];
	for (unsigned int i = 0; i < m_NumOfSplatTextures; ++i)
		pNewProcedure->m_ppSplatTexturePalette[i] = m_ppSplatTexturePalette[i];

	return pNewProcedure;
}









// Returns the blit method for "ALPHA_DAMAGE_METHOD" or "DIFFUSE_DAMAGE_METHOD". Any other name asserts and
// gives DAMAGE_PROCEDURE_NUM_BLIT_TYPES.
TRndTextureProcedure_Damage::BlitMethod TRndTextureProcedure_Damage::GetBlitTypeFromString(const char* pString) const // FUNCTION: SHH 0x110780a0
{

	static const char* pBlitStrings[] =
	{
		"ALPHA_DAMAGE_METHOD",
		"DIFFUSE_DAMAGE_METHOD",
		"$$NULL$$"
	};
	TString str(pString);
	for (unsigned int i = 0; i < DAMAGE_PROCEDURE_NUM_BLIT_TYPES; ++i)
	{
		if (str == pBlitStrings[i])
			return static_cast<BlitMethod>(i);
	}

	ASSERTMSG(FALSE, "Invalid blit type specified!");
	return DAMAGE_PROCEDURE_NUM_BLIT_TYPES;
}

// Reads or writes the blit method, the splat textures, and the texture and channel to damage.
void TRndTextureProcedure_Damage::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x110781b0
{




	TRndTextureProcedure::XML_Serialize(f);








	f.XML_ChildValue("BlitMethod", readString1);
	if (f.XML_IsReading())
		m_BlitMethod = GetBlitTypeFromString(*readString1);

	f.XML_ChildValueList("SplatTexture", textureNames);



	if (f.XML_IsReading())
	{
		m_NumOfSplatTextures = textureNames.Length();
		m_ppSplatTexturePalette = new TRndDynamicTexture*[m_NumOfSplatTextures];
		for (unsigned int i = 0; i < m_NumOfSplatTextures; ++i)

			m_ppSplatTexturePalette[i] = TRndDynamicTextureManager::LoadExternalTexture(*textureNames[i]);
	}



	f.XML_ChildValue("DestinationTexture", readString2);
	if (f.XML_IsReading())
		m_pOriginalDestinationTexture = TRndDynamicTextureManager::LoadExternalTexture(*readString2);

	f.XML_ChildValue("DestinationMaskTextureChannelIndex", readUint);
	ASSERTMSG(( 0 <= readUint ) && ( readUint < 4 ), "Invalid channel index! This should be between 0 - 3, representing R=0 G=1 B=2 A=3");
	if (f.XML_IsReading())
	{
		m_OriginalDestinationTextureChannel = static_cast<TRndDynamicTextureMaskChannel>(readUint);
		m_pResultRenderTarget = m_pOriginalDestinationTexture;
		ClearSplats();
	}










}



// Does nothing.
void TRndTextureProcedure_Damage::SynchronizeForMultithreadingInternal() // FUNCTION: SHH 0x11078460
{



}

// Returns the index of the texture that holds a splat; the alpha method packs four splats into each one.
unsigned int TRndTextureProcedure_Damage::GetSplatTextureIndex(unsigned int index) const // FUNCTION: SHH 0x11078470
{
	if (m_BlitMethod == ALPHA_DAMAGE_METHOD)

		return index / RND_PROCTEXTUREMASKCHANNEL_NUMTYPES;

	else

		return index;

}


// Queues a splat, which the next ExecuteUpdate() draws into the damage texture.
void TRndTextureProcedure_Damage::AddSplat(const TRndTextureProcedure_Damage::SplatState& splat) // FUNCTION: SHH 0x110784a0
{
	ASSERTMSG(GetSplatTextureIndex( splat.SplatTextureIndex )< m_NumOfSplatTextures, "Invalid splat texture index!");

	m_SplatData.PushBack(splat);
}


// Forgets all splats. The next ExecuteUpdate() starts again from the undamaged texture.
void TRndTextureProcedure_Damage::ClearSplats() // FUNCTION: SHH 0x11078560
{

	m_SplatData.Clear();


	m_NumOfSplatsRendered = 0;
}

// Draws the splats added since the last update on top of the damage so far. Each one is drawn into another
// 512x512 texture, which then replaces the previous result; the original texture is never changed. The result
// cannot be fetched, because the procedure has no output slots.
void TRndTextureProcedure_Damage::ExecuteUpdate() // FUNCTION: SHH 0x11078590
{

	TSList<SplatState>& splatData = m_SplatData;




	if (m_NumOfSplatsRendered == 0)
	{

		if (m_pResultRenderTarget)
		{
			TRndDynamicTextureManager::ReleaseTexture(m_pResultRenderTarget);
		}


		m_pResultRenderTarget = m_pOriginalDestinationTexture;
		m_pProcedureOutputData->SetTexture(m_pResultRenderTarget);
	}


	if (m_NumOfSplatsRendered < splatData.Length())
	{

		TSList<SplatState>::iterator iter = splatData.begin();
		for (unsigned int i = 0; i < m_NumOfSplatsRendered; ++i)
			++iter;


		for (; iter != splatData.end(); ++iter)
		{

			const SplatState& splat = *iter;



			TRndDynamicTexture* pResultTexture = TRndDynamicTextureManager::AcquireTextureExclusive(RND_PROCTEXTURE_FORMAT_8BITINTEGER_512x512, m_pResultRenderTarget);


			if (splat.DoGeometricSplat)
			{

				TRndTextureOperator_RenderImmToTexture::RenderImmToTextureBlitInfo blitInfo;
				blitInfo.PtrCamera = splat.PtrCamera;
				blitInfo.PtrImmGeometry = splat.PtrImmGeometry;
				blitInfo.PtrDiffuseTexture = m_ppSplatTexturePalette[GetSplatTextureIndex(splat.SplatTextureIndex)];
				blitInfo.PtrSourceTexture = m_pResultRenderTarget;
				blitInfo.PtrResultTexture = pResultTexture;
				blitInfo.BlendAmount = splat.BlendAmount;







				if (m_BlitMethod == ALPHA_DAMAGE_METHOD)
				{


					if (blitInfo.PtrSourceTexture == m_pOriginalDestinationTexture)
					{
						blitInfo.PtrSourceTexture->SetMaskChannel(m_OriginalDestinationTextureChannel);
					}


					blitInfo.AlphaMaskBlit = true;
					blitInfo.SourceReadMask = blitInfo.PtrSourceTexture->GetMaskChannel();
					blitInfo.ResultRenderWriteMask = blitInfo.PtrResultTexture->GetMaskChannel();


					MemCpy(blitInfo.DiffuseReadMask, splat.DiffuseMask, sizeof(blitInfo.DiffuseReadMask));
				}


				m_RenderImmToTextureOperator.SetupBlit(blitInfo);
				m_RenderImmToTextureOperator.Execute();
			}


			else
			{

				TRndTextureOperator_BlendBlit::BlitInfo blitInfo;
				blitInfo.PtrSrcReadTexture = m_ppSplatTexturePalette[GetSplatTextureIndex(splat.SplatTextureIndex)];
				blitInfo.PtrDestReadTexture = m_pResultRenderTarget;
				blitInfo.PtrResultRenderTarget = pResultTexture;
				blitInfo.Source = splat.Source;
				blitInfo.Destination = splat.Destination;
				blitInfo.BlendAmount = splat.BlendAmount;
				blitInfo.TextureFormat = RND_PROCTEXTURE_FORMAT_8BITINTEGER_512x512;


				if (m_BlitMethod == ALPHA_DAMAGE_METHOD)
				{


					if (blitInfo.PtrDestReadTexture == m_pOriginalDestinationTexture)
					{
						blitInfo.PtrDestReadTexture->SetMaskChannel(m_OriginalDestinationTextureChannel);
					}


					TRndDynamicTextureMaskChannel channel = (TRndDynamicTextureMaskChannel)(splat.SplatTextureIndex % RND_PROCTEXTUREMASKCHANNEL_NUMTYPES);
					blitInfo.PtrSrcReadTexture->SetMaskChannel(channel);


					blitInfo.AlphaMaskBlit = true;
					blitInfo.SourceReadMask = blitInfo.PtrSrcReadTexture->GetMaskChannel();
					blitInfo.DestinationReadMask = blitInfo.PtrDestReadTexture->GetMaskChannel();
					blitInfo.ResultRenderWriteMask = blitInfo.PtrResultRenderTarget->GetMaskChannel();
				}


				m_BlendBlitOperator.SetupBlit(blitInfo);
				m_BlendBlitOperator.Execute();
			}


			TRndDynamicTextureManager::ReleaseTexture(m_pResultRenderTarget);


			m_pResultRenderTarget = pResultTexture;
		}


		m_NumOfSplatsRendered = splatData.Length();
	}

}


// Compiler-generated in this object:
// FUNCTION: SHH 0x11078f60 ??_GTRndTextureProcedureData@@UAEPAXI@Z
// FUNCTION: SHH 0x11079020 ??_GTRndTextureProcedure_Damage@@UAEPAXI@Z
// FUNCTION: SHH 0x11079060 ??0SplatState@TRndTextureProcedure_Damage@@QAE@ABU01@@Z

// FUNCTION: SHH 0x11079180 ??1?$TSList@USplatState@TRndTextureProcedure_Damage@@@@QAE@XZ
// FUNCTION: SHH 0x110791a0 ?Clear@?$TSList@USplatState@TRndTextureProcedure_Damage@@@@QAEXXZ
// FUNCTION: SHH 0x11079210 ?PushBack@?$TSList@USplatState@TRndTextureProcedure_Damage@@@@QAEXABUSplatState@TRndTextureProcedure_Damage@@@Z




