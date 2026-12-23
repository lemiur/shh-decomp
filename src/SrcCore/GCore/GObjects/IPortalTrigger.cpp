#include "RenderAPI.h"
#include "StdDynArray.hpp"
#include <Slayer\standard\TPropertySystem.h>
#include "IPortalTrigger.h"
#include "InstanceManager.h"
#include "StdSequenceOptimizers.hpp"
#include "TProperty.h"
#include "StdRtti.h"
#include "GO.h"
// include: c:\slayer\PC
void L_ConvertSeparators_MakeLowerCase(char* buffer);
TArray<TString> TSectorPortalEntry::s_dLevelSectorPortalList; // GLOBAL: SHH 0x11a932a8
#include "../../../Slayer/Engine/eGraphics/Scene/RndWorld.h"
#include "../../../Slayer/Engine/eGraphics/Scene/RndSector.h"
#include "../../../Slayer/Engine/eGraphics/Scene/RndPortal.h"
#include "../../../Slayer/StdGlobal/EGInterface.h"
#include "../../../Slayer/StdGlobal/StdGlobalStream.h"
TSectorPortalEntry::TSectorPortalEntry() : m_IsEnabled(true), m_SectorIndex(-1) // FUNCTION: SHH 0x102b3a80
{
}

// Exposes the portal's name, as a drop-down list of the level's portals when the editor is running.
void TSectorPortalEntry::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x102b3af0
{
	if (s_dLevelSectorPortalList.Length() == 0)
		s_dLevelSectorPortalList.Add(TString("<None>"));

	if (TGO::RunningEditor())
		pScriptDef->Prop_AddDynDrpStr("Portal", m_PortalName, 0, s_dLevelSectorPortalList);
	else
		pScriptDef->Prop_AddStr("Portal", m_PortalName, 0);
}




// Empties the list of portals that the editor offers to choose from.
void TSectorPortalEntry::ClearLevelSectorPortalList() // FUNCTION: SHH 0x102b3bc0 // Retail reserves additional stack space around the clear call.
{
	s_dLevelSectorPortalList.Clear();
}


// Adds a portal, named as "sector:portal", to the list that the editor offers to choose from.
void TSectorPortalEntry::AddLevelSectorPortal(const TString& sectorPortalIDString) // FUNCTION: SHH 0x102b3be0
{
	s_dLevelSectorPortalList.Add(sectorPortalIDString);
}


INSTANCE_IMPLEMENT(IPortalTrigger, IEntity) // FUNCTION: SHH 0x102b3c00 // FUNCTION: SHH 0x102b3c10 // FUNCTION: SHH 0x102b3c20 // FUNCTION: SHH 0x102b3c30 // FUNCTION: SHH 0x102b3c40

// Starts with an empty portal list.
IPortalTrigger::IPortalTrigger() // FUNCTION: SHH 0x102b3c80
{
}

// Nothing to release beyond the members.
IPortalTrigger::~IPortalTrigger() // FUNCTION: SHH 0x102b3ce0
{
}

// Names the icon that the editor draws for a portal trigger.
const char* IPortalTrigger::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x102b3d40
{
	return "PortalTrigger";
}

// Exposes the list of portals to switch on and off.
void IPortalTrigger::Prop_Serialize() // FUNCTION: SHH 0x102b3d50
{
	Parent::Prop_Serialize();

	TProperty* pProperty = GetClassScriptDef()->Prop_AddGrpList_("Portal List", m_dSectorPortalList, 256, 0, __FILE__, __LINE__);
	pProperty->nSlayEdPropType = 1;
	pProperty->SetHelpText("List of portals that will be triggered/untriggered.");
}


// Finds the listed portals in the level and switches them to their starting state, which is on.
void IPortalTrigger::InitInLevel() // FUNCTION: SHH 0x102b3dc0
{
	Parent::InitInLevel();

	LinkSectors();
	UpdatePortals();
}

// Finds the sector of each listed portal by the name before the colon, and asks for callbacks when a streamed
// sector is loaded or released. Badly named portals only cause a warning.
void IPortalTrigger::LinkSectors() // FUNCTION: SHH 0x102b3df0
{
	TResource<TRndWorld>& World = TRndWorld::GetWorld();
	if (!World.IsPtrValid())
		return;

	TRndWorld* pWorld = &*World;

	const TArray<TString>& dSectorNames = pWorld->GetSectorFileNames();

	enum { SECTOR_NAME_LENGTH = 256 };
	char SectorName[SECTOR_NAME_LENGTH];
	TIDString SectorString;

	for (int i = 0, Count = m_dSectorPortalList.Length(); i < Count; ++i)
	{
		TSectorPortalEntry& PortalEntry = m_dSectorPortalList[i];

		const char* pPortalName = StrChr(*PortalEntry.m_PortalName, ':');
		if (!pPortalName)
		{
			Warning(WARNING_LevelDesign, TString("IPortalTrigger %s is trying to use a portal that is named incorrectly. Portal name: \"%s\".", *m_instanceName.ToString(), *PortalEntry.m_PortalName));
			continue;
		}

		int SectorNameLength = pPortalName - *PortalEntry.m_PortalName;
		ASSERT(SectorNameLength < SECTOR_NAME_LENGTH);
		StrNCpy(SectorName, *PortalEntry.m_PortalName, SectorNameLength);
		SectorName[SectorNameLength] = '\0';


		L_ConvertSeparators_MakeLowerCase(SectorName);

		SectorString = TIDString(SectorName);

		for (int j = 0; j < pWorld->GetNumOfSectors(); ++j)
		{
			if (SectorString == TIDString(*dSectorNames[j]))
			{
				PortalEntry.m_PortalNameId = TIDString(pPortalName + 1);
				PortalEntry.m_SectorIndex = j;
				break;
			}
		}

		if (PortalEntry.m_SectorIndex != -1)
		{



			int streamGroup = IStandard->base.pIF->Stream()->GetStreamGroupIndexFromSectorName(SectorName);
			IStandard->base.pIF->Res()->BeginStreamGroup(streamGroup);

			TResource_Base* pRes = IStandard->base.pIF->pRes->FindResource(SectorString, 1);

			if (pRes && (pRes->m_flags & 0x20))
			{







				IStandard->base.pIF->pStreamMgr->RegisterInstanceCallback(pRes, this, NULL, StreamingCallbackLoad, StreamingCallbackActivate, StreamingCallbackDeactivate, StreamingCallbackUnload);
			}

			IStandard->base.pIF->Res()->EndStreamGroup();
		}
	}
}


// Switches each listed portal on or off according to its entry. Portals whose sector is not loaded are skipped.
void IPortalTrigger::UpdatePortals() // FUNCTION: SHH 0x102b43b0
{




	TResource<TRndWorld>& world = TRndWorld::GetWorld();


	if (!world.IsPtrValid())
		return;
	TRndWorld& rndWorld = *world;

	for (unsigned int i = 0; i < m_dSectorPortalList.Length(); i++)
	{

		TSectorPortalEntry& entry = m_dSectorPortalList.At(i);


		if (entry.m_SectorIndex == -1)
			continue;
		const TResource<TRndSector> Sector = rndWorld.GetSector(entry.m_SectorIndex, false);



		if (!Sector.IsPtrValid())
			continue;

		TRndPortal* pPortal = Sector.GetPtr()->GetPortal(entry.m_PortalNameId);
		if (pPortal) pPortal->SetActive(entry.m_IsEnabled);
	}
}


// Switches on all portals in the list.
void IPortalTrigger::Trigger() // FUNCTION: SHH 0x102b44f0
{

	for (unsigned int i = 0; i < m_dSectorPortalList.Length(); ++i)
	{
		TSectorPortalEntry& entry = m_dSectorPortalList.At(i);
		entry.m_IsEnabled = true;
	}

	UpdatePortals();
}

// Switches off all portals in the list.
void IPortalTrigger::UnTrigger() // FUNCTION: SHH 0x102b4550
{

	for (unsigned int i = 0; i < m_dSectorPortalList.Length(); ++i)
	{
		TSectorPortalEntry& entry = m_dSectorPortalList.At(i);
		entry.m_IsEnabled = false;
	}

	UpdatePortals();
}


// Does nothing when a sector's data has been loaded; the portals are updated on activation.
void IPortalTrigger::StreamingCallbackLoad(TResource_Base* pMasterResource, void* pThisInstance, void* pData) // FUNCTION: SHH 0x102b45b0
{
}


// Applies the on or off state again when a sector with listed portals becomes active.
void IPortalTrigger::StreamingCallbackActivate(TResource_Base* pMasterResource, void* pThisInstance, void* pData) // FUNCTION: SHH 0x102b45c0
{
	IPortalTrigger* pPortalTrigger = static_cast<IPortalTrigger*>(pThisInstance);
	ASSERT(pPortalTrigger);

	pPortalTrigger->UpdatePortals();
}


// Does nothing when a sector is deactivated.
void IPortalTrigger::StreamingCallbackDeactivate(TResource_Base* pMasterResource, void* pThisInstance, void* pData) // FUNCTION: SHH 0x102b4610
{
}


// Does nothing when a sector is unloaded.
void IPortalTrigger::StreamingCallbackUnload(TResource_Base* pMasterResource, void* pThisInstance, void* pData) // FUNCTION: SHH 0x102b4620
{
}













struct TArchive;
struct TProperty;
struct TRTTI;

struct TSectorPortalEntry;

// FUNCTION: SHH 0x102b4a70 ??0?$TArray@UTSectorPortalEntry@@@@QAE@XZ

// FUNCTION: SHH 0x102b4af0 ??1?$TArray@UTSectorPortalEntry@@@@UAE@XZ

// FUNCTION: SHH 0x102b4bf0 ?OnHeapSwitch@?$TArray@UTSectorPortalEntry@@@@UAEXXZ

// FUNCTION: SHH 0x102b4c30 ?OnHeapReset@?$TArray@UTSectorPortalEntry@@@@UAEXXZ

// FUNCTION: SHH 0x102b4d40 ?At@?$TArray@UTSectorPortalEntry@@@@QAEAAUTSectorPortalEntry@@H@Z

// FUNCTION: SHH 0x102b4e30 ??$Destroy@PAUTSectorPortalEntry@@@opt@@YAXPAUTSectorPortalEntry@@0@Z

// FUNCTION: SHH 0x102b5e70 ?SetLength@?$TArray@UTSectorPortalEntry@@@@QAEXHABUTSectorPortalEntry@@@Z

// FUNCTION: SHH 0x102b5fb0 ?Add@?$TArray@UTSectorPortalEntry@@@@QAEHABUTSectorPortalEntry@@@Z

// FUNCTION: SHH 0x102b6190 ?Remove@?$TArray@UTSectorPortalEntry@@@@QAE_NH@Z

// FUNCTION: SHH 0x102b62f0 ?Erase@?$TArray@UTSectorPortalEntry@@@@QAEXPAUTSectorPortalEntry@@0@Z

// FUNCTION: SHH 0x102b63e0 ?Expand@?$TArray@UTSectorPortalEntry@@@@AAEXH@Z

// FUNCTION: SHH 0x102b6480 ?MoveToNewBuffer@?$TArray@UTSectorPortalEntry@@@@AAEXXZ

// FUNCTION: SHH 0x102b6500 ?SetAllocLength@?$TArray@UTSectorPortalEntry@@@@QAEXH@Z

// FUNCTION: SHH 0x102b6670 ?Allocate@?$TArray@UTSectorPortalEntry@@@@CAPAUTSectorPortalEntry@@H@Z

// FUNCTION: SHH 0x102b4d00 ??_G?$TArray@UTSectorPortalEntry@@@@UAEPAXI@Z

// FUNCTION: SHH 0x102b5240 ??1?$TProperty_GroupList@UTSectorPortalEntry@@@@UAE@XZ

// FUNCTION: SHH 0x102b52d0 ?GetTypeInfo@?$TProperty_GroupList@UTSectorPortalEntry@@@@UBE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x102b5300 ?IsTypeOf@?$TProperty_GroupList@UTSectorPortalEntry@@@@UBE_NUTTypeInfoPrim@@@Z

// FUNCTION: SHH 0x102b5380 ?GetParentTypeInfo@?$TProperty_GroupList@UTSectorPortalEntry@@@@UBE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x102b53b0 ?GetTypeName@?$TProperty_GroupList@UTSectorPortalEntry@@@@UAEPBDXZ

// FUNCTION: SHH 0x102b53d0 ?NewProperty@?$TProperty_GroupList@UTSectorPortalEntry@@@@UBEPAUTProperty@@XZ

// FUNCTION: SHH 0x102b54b0 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTSectorPortalEntry@@@@UBEPAXQAXF@Z

// FUNCTION: SHH 0x102b54e0 ?GetValue@?$TProperty_GroupList@UTSectorPortalEntry@@@@UBEPAUTSectorPortalEntry@@QAXF@Z

// FUNCTION: SHH 0x102b5580 ?SetValue@?$TProperty_GroupList@UTSectorPortalEntry@@@@UAEXPAXABQAUTSectorPortalEntry@@F@Z

// FUNCTION: SHH 0x102b5680 ?SerializeList@?$TProperty_GroupList@UTSectorPortalEntry@@@@MAEXAAUTArchive@@PAX1@Z

// FUNCTION: SHH 0x102b57c0 ?SerializeItem@?$TProperty_GroupList@UTSectorPortalEntry@@@@MAEXAAUTArchive@@PAX1F@Z

// FUNCTION: SHH 0x102b5820 ?ConstrainItem@?$TProperty_GroupList@UTSectorPortalEntry@@@@MAEXPAXF@Z

// FUNCTION: SHH 0x102b5860 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSectorPortalEntry@@@@UTSectorPortalEntry@@UTProperty_GroupInterface@@PAU2@@@UBEPAUTProperty@@XZ

// FUNCTION: SHH 0x102b5910 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSectorPortalEntry@@@@UTSectorPortalEntry@@UTProperty_GroupInterface@@PAU2@@@UAEHQAX0@Z

// FUNCTION: SHH 0x102b59e0 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSectorPortalEntry@@@@UTSectorPortalEntry@@UTProperty_GroupInterface@@PAU2@@@UAEXQAXF@Z

// FUNCTION: SHH 0x102b5a20 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSectorPortalEntry@@@@UTSectorPortalEntry@@UTProperty_GroupInterface@@PAU2@@@UBEHQAX@Z

// FUNCTION: SHH 0x102b5a60 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSectorPortalEntry@@@@UTSectorPortalEntry@@UTProperty_GroupInterface@@PAU2@@@UAEXPAX0F@Z

// FUNCTION: SHH 0x102b5ac0 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSectorPortalEntry@@@@UTSectorPortalEntry@@UTProperty_GroupInterface@@PAU2@@@UAEXAAUTArchive@@PAX1F@Z

// FUNCTION: SHH 0x102b5b40 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSectorPortalEntry@@@@UTSectorPortalEntry@@UTProperty_GroupInterface@@PAU2@@@UAEXPAXF@Z

// FUNCTION: SHH 0x102b5bf0 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSectorPortalEntry@@@@UTSectorPortalEntry@@UTProperty_GroupInterface@@PAU2@@@MBEAAU?$TArray@UTSectorPortalEntry@@@@QAX@Z

// FUNCTION: SHH 0x102b5c50 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSectorPortalEntry@@@@UTSectorPortalEntry@@UTProperty_GroupInterface@@PAU2@@@MBEAAUTSectorPortalEntry@@QAXF@Z

// FUNCTION: SHH 0x102b5d10 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSectorPortalEntry@@@@UTSectorPortalEntry@@UTProperty_GroupInterface@@PAU2@@@MAE_NPAXPAUTProperty@@00F@Z

// FUNCTION: SHH 0x102b6200 ??$rtti_cast@U?$TProperty_GroupList@UTSectorPortalEntry@@@@@@YAPAU?$TProperty_GroupList@UTSectorPortalEntry@@@@PAUTRTTI@@@Z


// FUNCTION: SHH 0x102b5d90 ??_G?$TProperty_GroupList@UTSectorPortalEntry@@@@UAEPAXI@Z

// FUNCTION: SHH 0x102b5260 ??1TSectorPortalEntry@@QAE@XZ
// FUNCTION: SHH 0x102b5dd0 ??4TSectorPortalEntry@@QAEAAU0@ABU0@@Z
// FUNCTION: SHH 0x102b5e30 ??_E?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSectorPortalEntry@@@@UTSectorPortalEntry@@UTProperty_GroupInterface@@PAU2@@@UAEPAXI@Z
// FUNCTION: SHH 0x102b6270 ??0TSectorPortalEntry@@QAE@ABU0@@Z
// FUNCTION: SHH 0x102b66c0 ??$UninitializedCopy@PAUTSectorPortalEntry@@PAU1@@opt@@YAXPAUTSectorPortalEntry@@00@Z
// FUNCTION: SHH 0x102b6780 ??$MoveOpt@PAUTSectorPortalEntry@@PAU1@@detail@opt@@YAXPAUTSectorPortalEntry@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x102b6870 ?CreateInstance@?$TScriptDefTemplate@UIPortalTrigger@@@@UAEPAUIInstance@@XZ
// FUNCTION: SHH 0x102b69f0 ?GetTypeInfo@?$TScriptDefTemplate@UIPortalTrigger@@@@UAE?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH 0x102b6a20 ?CreateDefaultInstance@?$TScriptDefTemplate@UIPortalTrigger@@@@MAEPAUIInstance@@XZ
// FUNCTION: SHH 0x102b6bc0 ??_E?$TScriptDefTemplate@UIPortalTrigger@@@@UAEPAXI@Z

// FUNCTION: SHH 0x102b4a30 ??_EIPortalTrigger@@UAEPAXI@Z
// FUNCTION: SHH 0x102b4ee0 ??$Prop_AddGrpList__@UTSectorPortalEntry@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTSectorPortalEntry@@@@FG0H@Z
