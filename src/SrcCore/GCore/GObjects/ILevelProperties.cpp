#include "StdString.h"
#include "StdDynArray.hpp"
#include "../IInstancePtr.hpp"
#include "IStreamGroup.h"
#include "ILevelProperties.h"
#include "StdMemory.h"
#include "InstanceManager.h"
#include "StdMem_Track.h"
struct TString;
struct TXMLSpecialFX;
struct TXMLEffectsGroup;
#include "StdArchive.h"
#include "../../../Slayer/Engine/eGraphics/Helpers/Rnd2DPrim.h"
#include "../../../Slayer/Engine/eGraphics/Scene/RndScene.h"
#include "XMLSpecialFXManager.h"
#include "TXMLPropertyFormatter.hpp"
#include "TXMLPropertyTextStream.hpp"
#include "TXMLPropertyBinaryStream.hpp"
#include "XMLDataLoader.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalParams.h"
#include "../../../Slayer/StdGlobal/StdGlobalResource.h"
#include "GO.h"








































// GLOBAL: SHH 0x11a95610
ILevelProperties* ILevelProperties::s_globalInstance;



inline TLevelPropertiesPersistent::TLevelPropertiesPersistent()
{

}

inline TLevelPropertiesPersistent::~TLevelPropertiesPersistent()
{
}










INSTANCE_IMPLEMENT(ILevelProperties, IInstance) // FUNCTION: SHH 0x1035c2b0 // FUNCTION: SHH 0x1035c2c0 // FUNCTION: SHH 0x1035c2d0 // FUNCTION: SHH 0x1035c2e0 // FUNCTION: SHH 0x1035c2f0




ILevelProperties::ILevelProperties() : clipDepth(16000.0f), m_defaultSpawnPointID(-1), m_sequentialExportID(0) // FUNCTION: SHH 0x1035c330
{
	m_pXactInfoReader = 0;
	managerFlags |= MANAGERFLAG_UNK8 | 0x800;

	m_postCinematic_Audio = 0;
	m_postCinematic_DelayTime = 0.0f;
	m_blendScreen.Set(0.0f, 1.0f, 1.0f, 1.0f);

	m_allowCharFade = true;
	m_noActionLevel = false;

	m_pReactionTable = 0;
	m_pProjectileTable = 0;
	m_pWeaponTable = 0;


	m_sceneAmbientColor.Set(0.0f, 0.0f, 0.0f);

	m_staticMeshAmbientColor.Set(0.0f, 0.0f, 0.0f);
	m_playerAmbientColor.Set(0.0f, 0.0f, 0.0f);
	m_dynamicMeshAmbientColor.Set(0.0f, 0.0f, 0.0f);
	m_characterAmbientColor.Set(0.1f, 0.1f, 0.1f);

	m_iSegmentPlayer = 0;
	m_segmentToLoad = 3;
	m_pForcedStreamGroup = (IStreamGroup*)0;
	m_EnableBloom = false;
	m_EnableWeather = false;
	m_HavokBroadPhaseSize = 118000.0f;
}



















void ILevelProperties::SerializeProperties(TArchive& aArchive) // FUNCTION: SHH 0x1035ca10
{

	if (!aArchive.IsReading())
	{
		++m_sequentialExportID;
	}
	IInstance::SerializeProperties(aArchive);
}




























































































































































































































void ILevelProperties::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1035db90
{














































































































































	if (m_blendScreen.a != 0.0)
		TRnd2DPrim::FullScreenRectangle(TColor(m_blendScreen), true, 0.0f, false, TRndScene::GetDefaultUI2DListID());
}
void ILevelProperties::UpdatePlayerSegment() // FUNCTION: SHH 0x1035dbf0
{
	IObject* pPlayer = TGO::GetPlayer();
	if (pPlayer)
	{
		// The PC build retains the segment lookup with the sector unavailable.
		int iSector = -1;
		if (iSector >= 0 && iSector < m_dSectorToStreamGroupList.Length())
		{
			int iSegment = m_dSectorToStreamGroupList[iSector];
			if (iSegment != -1)
				m_iSegmentPlayer = iSegment;
		}
	}
}
void ILevelProperties::Segment_SkipDebugDelay() // FUNCTION: SHH 0x1035dc60
{












}
void ILevelProperties::QueryStreamInfo(TArray<TString>& dString, TArray<bool>& dActive) // FUNCTION: SHH 0x1035dc70
{
}









































TRGBA ILevelProperties::QueryBufferClearColor(const TRGB* fogColor) // FUNCTION: SHH 0x1035dc80
{
	if (!fogColor)
		return TRGBA(1.0f, 0.0f, 0.0f, 0.0f);

	return TRGBA(1.0f, (float)((double)fogColor->r * fogColor->r), (float)((double)fogColor->g * fogColor->g), (float)((double)fogColor->b * fogColor->b));
}


TArray<TString>& ILevelProperties::GetXMLEffectsList() // FUNCTION: SHH 0x1035dd70
{
	return TPersistentData<TLevelPropertiesPersistent>::Get_(__FILE__, __LINE__).m_xmlEffectsList;
}

void ParseXMLFile(TString filename, TArray<TString>& effects) // STUB: SHH 0x1035cb90 // The PC static-parameter layout and the XML data-loader instantiation still need verification.
{
	TFileName file(filename, LOWERCASE);
	TFileName filePath;
	if (!(IStandard->base.pIF->pStaticParams &&
		IStandard->base.pIF->pStaticParams->enableBinaryXML &&
		IStandard->base.pIF->Res()->QueryPath(file.GetFile(REMOVE_EXT), RESOURCETYPE_BINARY_XML, filePath)) &&
		!IStandard->base.pIF->Res()->QueryPath(file.GetFile(REMOVE_EXT), RESOURCETYPE_XML, filePath))
		return;

	TXMLEffectsGroupManager groups;
	TXMLDataLoader::XML_Deserialize("SpecialFX", groups, filePath, true);
	for (int i = groups.m_effectsGroup.Length() - 1; i >= 0; --i)
	{
		if (groups.m_effectsGroup[i]->m_name == TString(TTriggerableEffectsList::XML_GetName()))
		{
			for (int j = groups.m_effectsGroup[i]->m_effects.Length() - 1; j >= 0; --j)
			{
				const char* pTypeName = TXMLSpecialFXManager::GetEffectGroupNameByType(groups.m_effectsGroup[i]->m_effects[j]->GetType());
				if (pTypeName)
				{
					TString effectName("%s:%s", pTypeName, *groups.m_effectsGroup[i]->m_effects[j]->m_name);
					effects.AddUnique(effectName);
				}
			}
		}
	}
}

// FUNCTION: SHH 0x1035eb60 ?Contains@?$TArray@UTString@@@@QBE_NABUTString@@@Z
// FUNCTION: SHH 0x1035ec00 ??0?$TArray@U?$IInstancePtr@UIStreamGroup@@@@@@QAE@XZ
// FUNCTION: SHH 0x1035ec80 ??1?$TArray@U?$IInstancePtr@UIStreamGroup@@@@@@UAE@XZ
// FUNCTION: SHH 0x1035edb0 ?OnHeapSwitch@?$TArray@U?$IInstancePtr@UIStreamGroup@@@@@@UAEXXZ
// FUNCTION: SHH 0x1035edf0 ?OnHeapReset@?$TArray@U?$IInstancePtr@UIStreamGroup@@@@@@UAEXXZ
// FUNCTION: SHH 0x1035eef0 ??0?$TArray@F@@QAE@XZ
// FUNCTION: SHH 0x1035ef70 ??1?$TArray@F@@UAE@XZ
// FUNCTION: SHH 0x1035f060 ?OnHeapSwitch@?$TArray@F@@UAEXXZ
// FUNCTION: SHH 0x1035f0a0 ?OnHeapReset@?$TArray@F@@UAEXXZ
// FUNCTION: SHH 0x1035f160 ??1?$TArray@PAUTXMLSpecialFX@@@@UAE@XZ
// FUNCTION: SHH 0x1035f250 ?Clear@?$TArray@PAUTXMLSpecialFX@@@@QAEXXZ
// FUNCTION: SHH 0x1035f2d0 ?OnHeapSwitch@?$TArray@PAUTXMLSpecialFX@@@@UAEXXZ
// FUNCTION: SHH 0x1035f310 ?OnHeapReset@?$TArray@PAUTXMLSpecialFX@@@@UAEXXZ
// FUNCTION: SHH 0x1035f3d0 ??0?$TArray@PAUTXMLEffectsGroup@@@@QAE@XZ
// FUNCTION: SHH 0x1035f450 ??1?$TArray@PAUTXMLEffectsGroup@@@@UAE@XZ
// FUNCTION: SHH 0x1035f540 ?Clear@?$TArray@PAUTXMLEffectsGroup@@@@QAEXXZ
// FUNCTION: SHH 0x1035f5c0 ?OnHeapSwitch@?$TArray@PAUTXMLEffectsGroup@@@@UAEXXZ
// FUNCTION: SHH 0x1035f600 ?OnHeapReset@?$TArray@PAUTXMLEffectsGroup@@@@UAEXXZ
// FUNCTION: SHH 0x10360480 ??_E?$TArray@U?$IInstancePtr@UIStreamGroup@@@@@@UAEPAXI@Z
// FUNCTION: SHH 0x103604c0 ??_G?$TArray@F@@UAEPAXI@Z
// FUNCTION: SHH 0x10360500 ??_E?$TArray@PAUTXMLSpecialFX@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10360540 ??_G?$TArray@PAUTXMLEffectsGroup@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10360580 ?At@?$TArray@PAUTXMLSpecialFX@@@@QAEAAPAUTXMLSpecialFX@@H@Z
// FUNCTION: SHH 0x10360670 ?At@?$TArray@PAUTXMLEffectsGroup@@@@QAEAAPAUTXMLEffectsGroup@@H@Z
// FUNCTION: SHH 0x10361280 ?Add@?$TArray@PAUTXMLEffectsGroup@@@@QAEHABQAUTXMLEffectsGroup@@@Z
// FUNCTION: SHH 0x10361870 ?Reset@?$TArray@PAUTXMLEffectsGroup@@@@QAEXXZ
// FUNCTION: SHH 0x103619b0 ?Erase@?$TArray@PAUTXMLEffectsGroup@@@@QAEXPAPAUTXMLEffectsGroup@@0@Z
// FUNCTION: SHH 0x10361a90 ?Expand@?$TArray@PAUTXMLEffectsGroup@@@@AAEXH@Z
// FUNCTION: SHH 0x10361b30 ?MoveToNewBuffer@?$TArray@PAUTXMLEffectsGroup@@@@AAEXXZ
// FUNCTION: SHH 0x10362280 ??0?$TArray@PAUTXMLSpecialFX@@@@QAE@XZ
// FUNCTION: SHH 0x10371200 ?Add@?$TArray@PAUTXMLSpecialFX@@@@QAEHABQAUTXMLSpecialFX@@@Z
// FUNCTION: SHH 0x10371360 ?Expand@?$TArray@PAUTXMLSpecialFX@@@@AAEXH@Z
// FUNCTION: SHH 0x10371400 ?MoveToNewBuffer@?$TArray@PAUTXMLSpecialFX@@@@AAEXXZ
// FUNCTION: SHH 0x103715a0 ?SetAllocLength@?$TArray@PAUTXMLSpecialFX@@@@QAEXH@Z
// FUNCTION: SHH 0x10371750 ?Allocate@?$TArray@PAUTXMLSpecialFX@@@@CAPAPAUTXMLSpecialFX@@H@Z
// FUNCTION: SHH 0x103717a0 ?SetAllocLength@?$TArray@PAUTXMLEffectsGroup@@@@QAEXH@Z
// FUNCTION: SHH 0x10371950 ?Allocate@?$TArray@PAUTXMLEffectsGroup@@@@CAPAPAUTXMLEffectsGroup@@H@Z
// FUNCTION: SHH 0x103719a0 ??$Add@PBQAUTXMLEffectsGroup@@@?$TArray@PAUTXMLEffectsGroup@@@@QAEXPBQAUTXMLEffectsGroup@@0@Z
// FUNCTION: SHH 0x10371d50 ?Erase@?$TArray@PAUTXMLSpecialFX@@@@QAEXPAPAUTXMLSpecialFX@@0@Z

template bool TArray<TString>::Contains(TString const&)const ;
template TArray<IInstancePtr<IStreamGroup> >::TArray();
template TArray<IInstancePtr<IStreamGroup> >::~TArray();
template void TArray<IInstancePtr<IStreamGroup> >::OnHeapSwitch();
template void TArray<IInstancePtr<IStreamGroup> >::OnHeapReset();
template TArray<short>::TArray();
template TArray<short>::~TArray();
template void TArray<short>::OnHeapSwitch();
template void TArray<short>::OnHeapReset();
template TArray<TXMLSpecialFX*>::~TArray();
template void TArray<TXMLSpecialFX*>::Clear();
template void TArray<TXMLSpecialFX*>::OnHeapSwitch();
template void TArray<TXMLSpecialFX*>::OnHeapReset();
template TArray<TXMLEffectsGroup*>::TArray();
template TArray<TXMLEffectsGroup*>::~TArray();
template void TArray<TXMLEffectsGroup*>::Clear();
template void TArray<TXMLEffectsGroup*>::OnHeapSwitch();
template void TArray<TXMLEffectsGroup*>::OnHeapReset();
template TXMLSpecialFX*& TArray<TXMLSpecialFX*>::At(int);
template TXMLEffectsGroup*& TArray<TXMLEffectsGroup*>::At(int);
template int TArray<TXMLEffectsGroup*>::Add(TXMLEffectsGroup* const&);
template void TArray<TXMLEffectsGroup*>::Reset();
template void TArray<TXMLEffectsGroup*>::Erase(TXMLEffectsGroup**, TXMLEffectsGroup**);
template void TArray<TXMLEffectsGroup*>::Expand(int);
template void TArray<TXMLEffectsGroup*>::MoveToNewBuffer();
template TArray<TXMLSpecialFX*>::TArray();
template int TArray<TXMLSpecialFX*>::Add(TXMLSpecialFX* const&);
template void TArray<TXMLSpecialFX*>::Expand(int);
template void TArray<TXMLSpecialFX*>::MoveToNewBuffer();
template void TArray<TXMLSpecialFX*>::SetAllocLength(int);
template TXMLSpecialFX** TArray<TXMLSpecialFX*>::Allocate(int);
template void TArray<TXMLEffectsGroup*>::SetAllocLength(int);
template TXMLEffectsGroup** TArray<TXMLEffectsGroup*>::Allocate(int);
template void TArray<TXMLEffectsGroup*>::Add<TXMLEffectsGroup* const*>(TXMLEffectsGroup* const*, TXMLEffectsGroup* const*);
template void TArray<TXMLSpecialFX*>::Erase(TXMLSpecialFX**, TXMLSpecialFX**);
// FUNCTION: SHH 0x10361920 ?Add@?$TArray@PAUTXMLEffectsGroup@@@@QAEXABU1@@Z
template void TArray<TXMLEffectsGroup*>::Add(TArray<TXMLEffectsGroup*> const&);
// FUNCTION: SHH 0x103611a0 ??4?$TArray@PAUTXMLEffectsGroup@@@@QAEAAU0@ABU0@@Z
template TArray<TXMLEffectsGroup*>& TArray<TXMLEffectsGroup*>::operator=(TArray<TXMLEffectsGroup*> const&);

// FUNCTION: SHH 0x10371ed0 ?Init@?$TPersistentData@UTLevelPropertiesPersistent@@@@SA_NXZ
template bool TPersistentData<TLevelPropertiesPersistent>::Init();
// FUNCTION: SHH 0x10371fb0 ?Deinit@?$TPersistentData@UTLevelPropertiesPersistent@@@@SA_NXZ
template bool TPersistentData<TLevelPropertiesPersistent>::Deinit();
// FUNCTION: SHH 0x10372040 ?CreateInstance@?$TScriptDefTemplate@UILevelProperties@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ILevelProperties>::CreateInstance();
// FUNCTION: SHH 0x103721c0 ?GetTypeInfo@?$TScriptDefTemplate@UILevelProperties@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ILevelProperties>::GetTypeInfo();
// FUNCTION: SHH 0x103721f0 ?CreateDefaultInstance@?$TScriptDefTemplate@UILevelProperties@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ILevelProperties>::CreateDefaultInstance();
// FUNCTION: SHH 0x10372390
// FUNCTION: SHH 0x1035e910

// STUB: SHH 0x10361d40
template void TXMLPropertyFormatter::XML_ElementInstanceList(const TXMLEffectsGroupList&, TArray<TXMLEffectsGroup*>&, int);
// STUB: SHH 0x10361ea0
template void TXMLPropertyTextStreamReader::XML_ElementInstanceList(TXMLPropertyFormatter&, const TXMLEffectsGroupList&, TArray<TXMLEffectsGroup*>&, int);
// STUB: SHH 0x10362300
template void TXMLPropertyFormatter::XML_ElementInstanceList(const TXMLSpecialFXGroupList&, TArray<TXMLSpecialFX*>&, int);
// FUNCTION: SHH 0x10362460
template void TXMLPropertyTextStreamReader::XML_ElementInstanceList(TXMLPropertyFormatter&, const TXMLSpecialFXGroupList&, TArray<TXMLSpecialFX*>&, int);
