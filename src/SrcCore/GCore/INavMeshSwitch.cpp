// include: c:\slayer\PC
#include <Slayer\standard\TPropertySystem.h>
#include "INavMeshSwitch.h"
#include "InstanceManager.h"
#include "GObjects/GO.h"
#include <StdDynArray.hpp>

static const char* s_flagOpNames[] =
{
	"Set",
	"Unset",
	"Do Nothing", 0
};
#include "AIDatabase.h"
#include "AINavMeshFloodFiller.h"
#include "AIAStarFaceNodeNeighborCallbacks.h"
#include "AIAStarNavMeshFace.h"
#include "../../Slayer/Tools/HavokTools/GNavMesh/tnavmesh.h"
#include "../../Slayer/Tools/HavokTools/GNavMesh/nm_area.h"
#include "../../Slayer/Tools/HavokTools/GNavMesh/nm_face.h"
INSTANCE_IMPLEMENT(INavMeshSwitch, IAIHintRegion) // FUNCTION: SHH 0x106c5580 // FUNCTION: SHH 0x106c5590 // FUNCTION: SHH 0x106c55a0 // FUNCTION: SHH 0x106c55b0 // FUNCTION: SHH 0x106c55c0

static TIDString idsNone = TIDStringLiteral("[None]");
static TIDString idsEnabled = TIDStringLiteral("[Enabled]");
#include <Slayer\standard\StdBitField.h>







TArray<TIDString> INavMeshSwitch::s_dFlagNames; // GLOBAL: SHH 0x11a9eb90









// Starts without events, and does not apply them at level start by itself.
INavMeshSwitch::INavMeshSwitch() : m_bTriggerOnStartup(false) // FUNCTION: SHH 0x106c5600 // blocked: IAIHint.h is partial (owned by another lane), so member offsets after IAIHint differ
{
}








// Applies the "On Trigger" action of every event to the navigation mesh.
void INavMeshSwitch::Trigger() // FUNCTION: SHH 0x106c5680
{
	ApplySwitchEvents(true);
}








// Applies the "On UnTrigger" action of every event to the navigation mesh.
void INavMeshSwitch::UnTrigger() // FUNCTION: SHH 0x106c56a0
{
	ApplySwitchEvents(false);
}







// Collects the faces of the navigation mesh inside the region, which the events will change, and looks up the
// flag of each event. Triggers the switch at once if it is set to do so. The extra test of the first face
// compares with 0 instead of -1, so that face is kept even if it lies outside the region.
void INavMeshSwitch::InitInLevel() // FUNCTION: SHH 0x106c56c0
{
	Parent::InitInLevel();
	CacheNavMeshFlags();

	for (TNavMeshSwitchEvent* itEvent = m_dSwitchEvents.Begin(); itEvent != m_dSwitchEvents.End(); ++itEvent)
	{
		TNavMeshSwitchEvent& switchEvent = *itEvent;
		switchEvent.CacheFlagIndex(this, s_dFlagNames);
	}

	TBoundBox boundBox;
	GetAABB(boundBox);

	TAINavMeshFaceFloodFiller m_NavFaceSearch;
	TFaceNode_FloodFill_FaceInAIRegion m_AStarCallback_InRegion(&m_NavFaceSearch);

	TVector vGroundPos = Mtx_GetPosition();
	TCollision coll;
	IObject* pHitObject = 0;
	if (TGO::TestCollision_LineTrace(coll, vGroundPos + TVector(0.0f, 36.0f, 0.0f), vGroundPos + TVector(0.0f, -80.0f, 0.0f), 0.0f, 0xc, &pHitObject, 0))
	{
		vGroundPos = coll.contactPoint;
	}
	vGroundPos.y += 1.0f;

	m_AStarCallback_InRegion.SetRegion(this);
	m_NavFaceSearch.MapSetObject(this);
	m_NavFaceSearch.MapSetNeighborCallback(&m_AStarCallback_InRegion);
	m_NavFaceSearch.MapSetCallback(0, 0);

	TAIAStarNodeNavMeshFace* pFaceHead = m_NavFaceSearch.FloodFill(vGroundPos, 0.0f);
	TAIAStarNodeNavMeshFace* pWalk = pFaceHead;
	while (pWalk)
	{
		if (pWalk == pFaceHead)
		{
			if (!m_AStarCallback_InRegion.TestFace(m_NavFaceSearch.GetAStar(), TNavMesh::GetInstance(), boundBox, pWalk->m_FaceNode))
			{
				pWalk = static_cast<TAIAStarNodeNavMeshFace*>(pWalk->m_pNext);
				continue;
			}
		}
		m_dContainedFaces.Add(pWalk->m_FaceNode);
		pWalk = static_cast<TAIAStarNodeNavMeshFace*>(pWalk->m_pNext);
	}

	if (m_bTriggerOnStartup)
	{
		Trigger();
	}
}
































// Exposes the list of events, and whether they are applied at level start.
void INavMeshSwitch::Prop_Serialize() // FUNCTION: SHH 0x106c5bf0
{
	Parent::Prop_Serialize();

	GetClassScriptDef()->Prop_AddGrpList_("Events", m_dSwitchEvents, 256, 0, __FILE__, __LINE__)->SetHelpText("Events to occur when the INavMeshSwitch is triggered/untriggered.")->nSlayEdPropType = 1;
	GetClassScriptDef()->Prop_AddBool("Trigger Events On Startup", m_bTriggerOnStartup, 0)->SetHelpText("Trigger events on level start.");
}











// Sets or clears the flag of every valid event on all faces in the region. The special flag "[Enabled]" turns
// the faces themselves on or off.
void INavMeshSwitch::ApplySwitchEvents(bool bTriggered) // FUNCTION: SHH 0x106c5ca0
{

	TNavMeshSwitchEvent* itEvent;
	TNMFaceLocater* itFace;
	TNavMesh* pNavMesh = TNavMesh::GetInstance();
	ASSERT(pNavMesh);
	for (itEvent = m_dSwitchEvents.Begin(); itEvent != m_dSwitchEvents.End(); ++itEvent)
	{
		TNavMeshSwitchEvent& switchEvent = *itEvent;
		if (!switchEvent.m_bValid)
			continue;
		unsigned int eOp = bTriggered ? switchEvent.m_eOpOnTrigger : switchEvent.m_eOpOnUnTrigger;
		for (itFace = m_dContainedFaces.Begin(); itFace != m_dContainedFaces.End(); ++itFace)
		{
			if (switchEvent.m_nFlagIndex == 0x0fffffff)
			{
				TNMFace* pFace = pNavMesh->GetFace(*itFace);
				if (pFace)
				{
					switch (eOp)
					{
					case TNavMeshSwitchEvent::OP_Set:
						pFace->SetEnabled(true);
						break;
					case TNavMeshSwitchEvent::OP_Unset:
						pFace->SetEnabled(false);
						break;
					}
				}
			}
			else
			{
				TNMFaceAtr* pFaceAttr = pNavMesh->GetFaceAttribute(*itFace);
				if (pFaceAttr)
				{
					switch (eOp)
					{
					case TNavMeshSwitchEvent::OP_Set:
						pFaceAttr->m_Flags.Set(switchEvent.m_nFlagIndex);
						break;
					case TNavMeshSwitchEvent::OP_Unset:
						pFaceAttr->m_Flags.Unset(switchEvent.m_nFlagIndex);
						break;
					}
				}
			}
		}
	}
}













// Uses the containment region icon in the editor.
const char* INavMeshSwitch::SlayEd_QueryDrawSpriteID() // FUNCTION: SHH 0x106c5e80
{
	return "containment_region";
}








// Loads the names of the navigation mesh flags when the switch is set up in the editor.
void INavMeshSwitch::SlayEd_Init() // FUNCTION: SHH 0x106c5e90
{
	CacheNavMeshFlags();
}








// Builds the list of flag names that all switches share, once: "[None]", the names from the AI database and
// "[Enabled]". Then passes the names on to the events of this switch.
void INavMeshSwitch::CacheNavMeshFlags() // FUNCTION: SHH 0x106c5eb0
{
	if (s_dFlagNames.Length() <= 1)
	{
		TAIDB_NavMeshFlagsRecord* pNavMeshFlagsDB = TAIDatabaseMgr::GetInstance()->GetNavMeshFlagsRecord();
		s_dFlagNames.Add(idsNone);
		if (pNavMeshFlagsDB)
		{
			s_dFlagNames.Add(pNavMeshFlagsDB->m_dFaceFlagNames);
		}
		s_dFlagNames.Add(idsEnabled);
	}
	for (unsigned int iEvent = 0; iEvent < (unsigned int)m_dSwitchEvents.Length(); ++iEvent)
	{
		m_dSwitchEvents[iEvent].Refresh();
	}
}



















// Starts without a flag, doing nothing on trigger and untrigger. The event is invalid until CacheFlagIndex
// finds its flag.
INavMeshSwitch::TNavMeshSwitchEvent::TNavMeshSwitchEvent() : m_eOpOnTrigger(OP_DoNothing), m_eOpOnUnTrigger(OP_DoNothing), m_nFlagIndex(-1), m_bValid(false) // FUNCTION: SHH 0x106c5f50
{
}








// Exposes the flag to change, and whether triggering and untriggering set it, clear it or leave it alone.
void INavMeshSwitch::TNavMeshSwitchEvent::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x106c5fd0
{
	if (m_dFlagNames.Length() == 0)
		m_dFlagNames.Add(idsNone);

	pScriptDef->Prop_AddDataDrpIDStr("Flag Name", m_flagName, 0, m_dFlagNames)->SetHelpText("The flag to be switched on/off based on op.");
	pScriptDef->Prop_AddDrp("On Trigger", m_eOpOnTrigger, 0, s_flagOpNames, 3)->SetHelpText("The effect on the flag when INavMeshSwitch is Triggered.");
	pScriptDef->Prop_AddDrp("On UnTrigger", m_eOpOnUnTrigger, 0, s_flagOpNames, 3)->SetHelpText("The effect on the flag when INavMeshSwitch is UnTriggered.");
	Refresh();
}







// Looks up the index of the event's flag by its name. If there is no such flag, it warns the level designer,
// marks the event as invalid and returns false.
bool INavMeshSwitch::TNavMeshSwitchEvent::CacheFlagIndex(const INavMeshSwitch* pParentSwitch, const TArray<TIDString>& dFlags) // FUNCTION: SHH 0x106c60a0
{
	int nFlagIndex = 0; // original dead store kept by /Od; bytes require [ebp-0x10] = 0

	if (m_flagName == idsEnabled)
	{
		m_nFlagIndex = 0x0fffffff;
	}
	else
	{
		for (unsigned int i = 0; i < (unsigned int)dFlags.Length(); i++)
		{
			if (dFlags[i] == m_flagName)
			{
				m_nFlagIndex = i - 1;
				break;
			}
		}
	}

	if (m_nFlagIndex == -1)
	{
		Warning(WARNING_LevelDesign, TString("INavMeshSwitch %d does not have a valid flag specified.  This event will be ignored.", pParentSwitch->GetID()));
		m_bValid = false;
		return false;
	}

	m_bValid = true;
	return true;
}

















// Copies the shared flag names into the drop-down list of this event, once and only in the editor.
void INavMeshSwitch::TNavMeshSwitchEvent::Refresh() // FUNCTION: SHH 0x106c6300
{
	if (TGO::RunningEditor() && m_dFlagNames.Length() <= 1)
	{
		for (unsigned int i = 0; i < (unsigned int)s_dFlagNames.Length(); i++)
		{
			m_dFlagNames.Add(s_dFlagNames.At(i));
		}
	}
}

// Compiler-generated and template instances in this object:
// FUNCTION: SHH 0x106c6810 ??_GINavMeshSwitch@@UAEPAXI@Z // The incomplete IAIHint base shifts the deleting destructor unwind references.
// FUNCTION: SHH 0x106c6a50 ??0?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@QAE@XZ

// FUNCTION: SHH 0x106c6ad0 ??1?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UAE@XZ

// FUNCTION: SHH 0x106c6bd0 ?OnHeapSwitch@?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UAEXXZ

// FUNCTION: SHH 0x106c6c10 ?OnHeapReset@?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UAEXXZ

// FUNCTION: SHH 0x106c6ce0 ??_G?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106c6d20 ?At@?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@QAEAAUTNavMeshSwitchEvent@INavMeshSwitch@@H@Z

// FUNCTION: SHH 0x106c6e10 ??$Destroy@PAUTNavMeshSwitchEvent@INavMeshSwitch@@@opt@@YAXPAUTNavMeshSwitchEvent@INavMeshSwitch@@0@Z

// FUNCTION: SHH 0x106c6ec0 ??$Prop_AddGrpList__@UTNavMeshSwitchEvent@INavMeshSwitch@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@FG0H@Z
// FUNCTION: SHH 0x106c7220 ??1?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UAE@XZ

// FUNCTION: SHH 0x106c7240 ??1TNavMeshSwitchEvent@INavMeshSwitch@@QAE@XZ
// FUNCTION: SHH 0x106c72b0 ?GetTypeInfo@?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UBE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x106c72e0 ?IsTypeOf@?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UBE_NUTTypeInfoPrim@@@Z

// FUNCTION: SHH 0x106c7360 ?GetParentTypeInfo@?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UBE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x106c7390 ?GetTypeName@?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UAEPBDXZ

// FUNCTION: SHH 0x106c73b0 ?NewProperty@?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UBEPAUTProperty@@XZ

// FUNCTION: SHH 0x106c7490 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UBEPAXQAXF@Z

// FUNCTION: SHH 0x106c74c0 ?GetValue@?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UBEPAUTNavMeshSwitchEvent@INavMeshSwitch@@QAXF@Z

// FUNCTION: SHH 0x106c7560 ?SetValue@?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UAEXPAXABQAUTNavMeshSwitchEvent@INavMeshSwitch@@F@Z

// FUNCTION: SHH 0x106c7660 ?SerializeList@?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@MAEXAAUTArchive@@PAX1@Z

// FUNCTION: SHH 0x106c77a0 ?SerializeItem@?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@MAEXAAUTArchive@@PAX1F@Z

// FUNCTION: SHH 0x106c7800 ?ConstrainItem@?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@MAEXPAXF@Z

// FUNCTION: SHH 0x106c7840 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UTNavMeshSwitchEvent@INavMeshSwitch@@UTProperty_GroupInterface@@PAU23@@@UBEPAUTProperty@@XZ

// FUNCTION: SHH 0x106c78f0 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UTNavMeshSwitchEvent@INavMeshSwitch@@UTProperty_GroupInterface@@PAU23@@@UAEHQAX0@Z

// FUNCTION: SHH 0x106c79c0 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UTNavMeshSwitchEvent@INavMeshSwitch@@UTProperty_GroupInterface@@PAU23@@@UAEXQAXF@Z

// FUNCTION: SHH 0x106c7a00 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UTNavMeshSwitchEvent@INavMeshSwitch@@UTProperty_GroupInterface@@PAU23@@@UBEHQAX@Z

// FUNCTION: SHH 0x106c7a40 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UTNavMeshSwitchEvent@INavMeshSwitch@@UTProperty_GroupInterface@@PAU23@@@UAEXPAX0F@Z

// FUNCTION: SHH 0x106c7aa0 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UTNavMeshSwitchEvent@INavMeshSwitch@@UTProperty_GroupInterface@@PAU23@@@UAEXAAUTArchive@@PAX1F@Z

// FUNCTION: SHH 0x106c7b20 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UTNavMeshSwitchEvent@INavMeshSwitch@@UTProperty_GroupInterface@@PAU23@@@UAEXPAXF@Z

// FUNCTION: SHH 0x106c7bd0 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UTNavMeshSwitchEvent@INavMeshSwitch@@UTProperty_GroupInterface@@PAU23@@@MBEAAU?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@QAX@Z

// FUNCTION: SHH 0x106c7c30 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UTNavMeshSwitchEvent@INavMeshSwitch@@UTProperty_GroupInterface@@PAU23@@@MBEAAUTNavMeshSwitchEvent@INavMeshSwitch@@QAXF@Z

// FUNCTION: SHH 0x106c7cf0 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UTNavMeshSwitchEvent@INavMeshSwitch@@UTProperty_GroupInterface@@PAU23@@@MAE_NPAXPAUTProperty@@00F@Z

// FUNCTION: SHH 0x106c7d70 ??_E?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106c7db0 ??4TNavMeshSwitchEvent@INavMeshSwitch@@QAEAAU01@ABU01@@Z
// FUNCTION: SHH 0x106c7e30 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@UTNavMeshSwitchEvent@INavMeshSwitch@@UTProperty_GroupInterface@@PAU23@@@UAEPAXI@Z
// FUNCTION: SHH 0x106c7e70 ?SetLength@?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@QAEXHABUTNavMeshSwitchEvent@INavMeshSwitch@@@Z

// FUNCTION: SHH 0x106c7fb0 ?Add@?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@QAEHABUTNavMeshSwitchEvent@INavMeshSwitch@@@Z

// FUNCTION: SHH 0x106c81f0 ?Remove@?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@QAE_NH@Z

// FUNCTION: SHH 0x106c8260 ??$rtti_cast@U?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@@@YAPAU?$TProperty_GroupList@UTNavMeshSwitchEvent@INavMeshSwitch@@@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x106c82d0 ??0TNavMeshSwitchEvent@INavMeshSwitch@@QAE@ABU01@@Z
// FUNCTION: SHH 0x106c83a0 ?Erase@?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@QAEXPAUTNavMeshSwitchEvent@INavMeshSwitch@@0@Z

// FUNCTION: SHH 0x106c8480 ?Expand@?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@AAEXH@Z

// FUNCTION: SHH 0x106c8520 ?MoveToNewBuffer@?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@AAEXXZ

// FUNCTION: SHH 0x106c85a0 ?SetAllocLength@?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@QAEXH@Z

// FUNCTION: SHH 0x106c8710 ?Allocate@?$TArray@UTNavMeshSwitchEvent@INavMeshSwitch@@@@CAPAUTNavMeshSwitchEvent@INavMeshSwitch@@H@Z

// FUNCTION: SHH 0x106c8760 ??$UninitializedCopy@PAUTNavMeshSwitchEvent@INavMeshSwitch@@PAU12@@opt@@YAXPAUTNavMeshSwitchEvent@INavMeshSwitch@@00@Z
// FUNCTION: SHH 0x106c8820 ??$MoveOpt@PAUTNavMeshSwitchEvent@INavMeshSwitch@@PAU12@@detail@opt@@YAXPAUTNavMeshSwitchEvent@INavMeshSwitch@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x106c8910 ?CreateInstance@?$TScriptDefTemplate@UINavMeshSwitch@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x106c8a90 ?GetTypeInfo@?$TScriptDefTemplate@UINavMeshSwitch@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x106c8ac0 ?CreateDefaultInstance@?$TScriptDefTemplate@UINavMeshSwitch@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x106c8c60 ??_G?$TScriptDefTemplate@UINavMeshSwitch@@@@UAEPAXI@Z
// FUNCTION: SHH 0x106c69c0 ?Unset@?@@@@QAEXI@Z
