#include <Slayer\standard\TPropertySystem.h>
#include "Slayer\standard\TPropertySystem.h"
#include "ISequencer.h"
#include "InstanceManager.h"
#include "TInstRenderData.h"
#include "GO.h"
#include <StdDynArray.hpp>
// include: c:\slayer\PC
static const char* s_dModeDesc[] =
{
	"Normal",
	"Single Random Event", 0
};

static void DrawSequencerLink(ISequencer_x* pFrom, IObject* pTo, TArray<TInstRenderData *>& dList);







INSTANCE_IMPLEMENT(ISequencer_x, IEntity) // FUNCTION: SHH 0x104dab90 // FUNCTION: SHH 0x104daba0 // FUNCTION: SHH 0x104dabb0 // FUNCTION: SHH 0x104dabc0 // FUNCTION: SHH 0x104dabd0
// Starts hidden and idle, set to play all its items once in order.
ISequencer_x::ISequencer_x() // FUNCTION: SHH 0x104dac10
{
	managerFlags |= MANAGERFLAG_UNK8;
	m_timerGroup = 0xf;
	initiated = false;
	pPreservePreviousTrigger = 0;
	m_nMode = 0;




	Sleep_Allow(false);

	IObject::Ghost();

	m_bLoop = false;
}
ISequencer_x::~ISequencer_x() // FUNCTION: SHH 0x104dad20
{
}
void ISequencer_x::InitInLevel() // FUNCTION: SHH 0x104dad80
{
	Parent::InitInLevel();

	for (int i = 0; i < dReference.Length(); i++)
	{
		dReference[i].pId_safe = dReference[i].pId.GetPtr() ? dReference[i].pId.GetPtr()->id : 0;
		for (int j = 0; j < dReference[i].dObjects.Length(); j++)
		{
			IObject* pObj = dReference[i].dObjects[j].GetPtr();
			if (pObj)
				dReference[i].dObjects_safe.Add(pObj->GetID());
		}
	}



	for (int i = 0; i < dReference.Length() - 1; i++)
	{
		for (int j = i + 1; j < dReference.Length(); j++)
		{
			if (dReference[i].time > dReference[j].time)
			{
				TSeqReference ref = dReference[i];
				dReference[i] = dReference[j];
				dReference[j] = ref;
			}
		}
	}
}
// Exposes the play mode, looping and the list of timed items, and hides the health settings.
void ISequencer_x::Prop_Serialize() // FUNCTION: SHH 0x104db0d0
{
	Parent::Prop_Serialize();
	GetClassScriptDef()->Prop_Show(&m_health, false);
	GetClassScriptDef()->Prop_AddDrp("Mode", (unsigned int&)m_nMode, 0, s_dModeDesc, 2);
	GetClassScriptDef()->Prop_AddBool("Loop", m_bLoop, 0);
	GetClassScriptDef()->Prop_AddGrpList_("Items", dReference, 32, 0, __FILE__, __LINE__);
}
// Fires the items whose time has come. When done, it starts over if looping, or else hides itself.
void ISequencer_x::Tick(const TGTickParams& params) // FUNCTION: SHH 0x104db1c0
{
	if (!initiated)
		return;

	int nCount = dReference.Length();
	TSeqReference* pRef = dReference.Data();
	elapsedSinceInit += params.elapsed;
	bool bDone = false;

	switch (m_nMode)
	{
	case 0:
		m_pPreviousTrigger = pPreservePreviousTrigger;
		while (iScanArray < nCount && elapsedSinceInit >= pRef[iScanArray].time)
		{
			TriggerSet(iScanArray);
			iScanArray++;
		}
		m_pPreviousTrigger = 0;
		if (iScanArray >= nCount)
		{
			if (m_bLoop)
			{
				elapsedSinceInit = 0.0f;
				iScanArray = 0;
			}
			else
			{
				bDone = true;
			}
		}
		break;

	case 1:
		if (elapsedSinceInit >= dReference[iScanArray].time)
		{
			TriggerSet(iScanArray);
			if (m_bLoop)
			{
				iScanArray = TGO::RandInt(dReference.Length());
				elapsedSinceInit = 0.0f;
			}
			else
			{
				bDone = true;
			}
		}
		break;
	}

	if (bDone)
	{
		initiated = false;
		Ghost();
	}
}
// Triggers or untriggers all objects of one item, then always triggers its extra single object.
void ISequencer_x::TriggerSet(int iScan) // FUNCTION: SHH 0x104db410
{
	TArray<IInstancePtr<IObject> >& dObjects = dReference[iScan].dObjects;
	TArray<int>& dObjects_safe = dReference.At(iScan).dObjects_safe;
	for (int i = 0; i < dObjects_safe.Length(); i++)
	{
		IObject* pObj = TGO::GetObject(dObjects_safe[i], true);
		if (pObj)
			SendTrigger(pObj, dReference[iScan].unTrigger);
	}

	if (dReference[iScan].pId && TGO::GetObject(dReference[iScan].pId_safe, false))
		SendTrigger(dReference[iScan].pId, false);
}
// Starts the sequence, or picks a random item in random mode. Ignored while it is already running.
void ISequencer_x::Trigger() // FUNCTION: SHH 0x104db560
{
	if (initiated)
		return;

	pPreservePreviousTrigger = m_pPreviousTrigger;
	initiated = true;
	iScanArray = 0;
	elapsedSinceInit = 0.0f;

	if (m_nMode == 1)
	{
		iScanArray = TGO::RandInt(dReference.Length());
	}
}
// Stops the sequence and hides the sequencer.
void ISequencer_x::UnTrigger() // FUNCTION: SHH 0x104db5f0
{
	initiated = false;
	Ghost();
}








// Draws the sequencer's icon in the editor, with lines to all objects that its items trigger.
void ISequencer_x::SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x104db620 // The editor sprite's implicit string temporary awaits byte verification.
{
	for (int i = 0; i < dReference.Length(); i++)
	{
		TSeqReference& ref = dReference.At(i);
		for (int j = 0; j < ref.dObjects.Length(); j++)
		{
			DrawSequencerLink(this, ref.dObjects.At(j), dList);
		}
		DrawSequencerLink(this, ref.pId, dList);
	}
	dList.Add(new TInstRenderDataSprite("Sequencer", 32.0f));
	Parent::SlayEd_QueryDrawInfo(dList);
}
// Adds an editor line from the sequencer to one of its targets, if there is one.
static void DrawSequencerLink(ISequencer_x* pFrom, IObject* pTo, TArray<TInstRenderData *>& dList) // FUNCTION: SHH 0x104db7f0 static DrawSequencerLink
{
	if (pTo)
	{
		dList.Add(new TInstRenderDataLink(pFrom, pTo, TRGB(1.0f, 0.0f, 1.0f), true, 1.0f, false));
	}
}

// Compiler-generated and template instances in this object:
// FUNCTION: SHH 0x104dbe00 ??_GISequencer_x@@UAEPAXI@Z
// FUNCTION: SHH 0x104dbe40 ??0TSeqReference@ISequencer_x@@QAE@ABU01@@Z
// FUNCTION: SHH 0x104dbf10 ??1TSeqReference@ISequencer_x@@QAE@XZ
// FUNCTION: SHH 0x104dbf80 ??4TSeqReference@ISequencer_x@@QAEAAU01@ABU01@@Z
// FUNCTION: SHH 0x104dc010 ??0?$TArray@UTSeqReference@ISequencer_x@@@@QAE@XZ

// FUNCTION: SHH 0x104dc090 ??1?$TArray@UTSeqReference@ISequencer_x@@@@UAE@XZ

// FUNCTION: SHH 0x104dc190 ?OnHeapSwitch@?$TArray@UTSeqReference@ISequencer_x@@@@UAEXXZ

// FUNCTION: SHH 0x104dc1d0 ?OnHeapReset@?$TArray@UTSeqReference@ISequencer_x@@@@UAEXXZ

// FUNCTION: SHH 0x104dc2a0 ??_E?$TArray@UTSeqReference@ISequencer_x@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104dc2e0 ?At@?$TArray@UTSeqReference@ISequencer_x@@@@QAEAAUTSeqReference@ISequencer_x@@H@Z

// FUNCTION: SHH 0x104dc3d0 ??$Destroy@PAUTSeqReference@ISequencer_x@@@opt@@YAXPAUTSeqReference@ISequencer_x@@0@Z

// FUNCTION: SHH 0x104dc480 ??$Prop_AddGrpList__@UTSeqReference@ISequencer_x@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTSeqReference@ISequencer_x@@@@FG0H@Z
// FUNCTION: SHH 0x104dc970 ??1?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UAE@XZ

// FUNCTION: SHH 0x104dc990 ?GetTypeInfo@?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UBE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x104dc9c0 ?IsTypeOf@?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UBE_NUTTypeInfoPrim@@@Z

// FUNCTION: SHH 0x104dca40 ?GetParentTypeInfo@?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UBE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x104dca70 ?GetTypeName@?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UAEPBDXZ

// FUNCTION: SHH 0x104dca90 ?NewProperty@?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UBEPAUTProperty@@XZ

// FUNCTION: SHH 0x104dcb70 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UBEPAXQAXF@Z

// FUNCTION: SHH 0x104dcba0 ?GetValue@?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UBEPAUTSeqReference@ISequencer_x@@QAXF@Z

// FUNCTION: SHH 0x104dcc40 ?SetValue@?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UAEXPAXABQAUTSeqReference@ISequencer_x@@F@Z

// FUNCTION: SHH 0x104dcd70 ?SerializeList@?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@MAEXAAUTArchive@@PAX1@Z

// FUNCTION: SHH 0x104dcee0 ?SerializeItem@?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@MAEXAAUTArchive@@PAX1F@Z

// FUNCTION: SHH 0x104dcf40 ?ConstrainItem@?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@MAEXPAXF@Z

// FUNCTION: SHH 0x104dcf80 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UTSeqReference@ISequencer_x@@UTProperty_GroupInterface@@PAU23@@@UBEPAUTProperty@@XZ

// FUNCTION: SHH 0x104dd030 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UTSeqReference@ISequencer_x@@UTProperty_GroupInterface@@PAU23@@@UAEHQAX0@Z

// FUNCTION: SHH 0x104dd130 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UTSeqReference@ISequencer_x@@UTProperty_GroupInterface@@PAU23@@@UAEXQAXF@Z

// FUNCTION: SHH 0x104dd170 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UTSeqReference@ISequencer_x@@UTProperty_GroupInterface@@PAU23@@@UBEHQAX@Z

// FUNCTION: SHH 0x104dd1b0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UTSeqReference@ISequencer_x@@UTProperty_GroupInterface@@PAU23@@@UAEXPAX0F@Z

// FUNCTION: SHH 0x104dd210 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UTSeqReference@ISequencer_x@@UTProperty_GroupInterface@@PAU23@@@UAEXAAUTArchive@@PAX1F@Z

// FUNCTION: SHH 0x104dd290 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UTSeqReference@ISequencer_x@@UTProperty_GroupInterface@@PAU23@@@UAEXPAXF@Z

// FUNCTION: SHH 0x104dd340 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UTSeqReference@ISequencer_x@@UTProperty_GroupInterface@@PAU23@@@MBEAAU?$TArray@UTSeqReference@ISequencer_x@@@@QAX@Z

// FUNCTION: SHH 0x104dd3a0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UTSeqReference@ISequencer_x@@UTProperty_GroupInterface@@PAU23@@@MBEAAUTSeqReference@ISequencer_x@@QAXF@Z

// FUNCTION: SHH 0x104dd460 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UTSeqReference@ISequencer_x@@UTProperty_GroupInterface@@PAU23@@@MAE_NPAXPAUTProperty@@00F@Z

// FUNCTION: SHH 0x104dd4e0 ??_G?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104dd520 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UTSeqReference@ISequencer_x@@UTProperty_GroupInterface@@PAU23@@@UAEPAXI@Z
// FUNCTION: SHH 0x104dd560 ?SetLength@?$TArray@UTSeqReference@ISequencer_x@@@@QAEXHABUTSeqReference@ISequencer_x@@@Z

// FUNCTION: SHH 0x104dd6a0 ?Add@?$TArray@UTSeqReference@ISequencer_x@@@@QAEHABUTSeqReference@ISequencer_x@@@Z

// FUNCTION: SHH 0x104dd8e0 ?Remove@?$TArray@UTSeqReference@ISequencer_x@@@@QAE_NH@Z

// FUNCTION: SHH 0x104dd950 ??$rtti_cast@U?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@@@YAPAU?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@PAUTRTTI@@@Z

// FUNCTION: SHH 0x104dd9c0 ?Erase@?$TArray@UTSeqReference@ISequencer_x@@@@QAEXPAUTSeqReference@ISequencer_x@@0@Z

// FUNCTION: SHH 0x104ddab0 ?Expand@?$TArray@UTSeqReference@ISequencer_x@@@@AAEXH@Z

// FUNCTION: SHH 0x104ddb50 ?MoveToNewBuffer@?$TArray@UTSeqReference@ISequencer_x@@@@AAEXXZ

// FUNCTION: SHH 0x104ddbd0 ?SetAllocLength@?$TArray@UTSeqReference@ISequencer_x@@@@QAEXH@Z

// FUNCTION: SHH 0x104ddd40 ?Allocate@?$TArray@UTSeqReference@ISequencer_x@@@@CAPAUTSeqReference@ISequencer_x@@H@Z

// FUNCTION: SHH 0x104ddd90 ??$UninitializedCopy@PAUTSeqReference@ISequencer_x@@PAU12@@opt@@YAXPAUTSeqReference@ISequencer_x@@00@Z
// FUNCTION: SHH 0x104dde50 ??$MoveOpt@PAUTSeqReference@ISequencer_x@@PAU12@@detail@opt@@YAXPAUTSeqReference@ISequencer_x@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x104ddf40 ?CreateInstance@?$TScriptDefTemplate@UISequencer_x@@@@UAEPAUIInstance@@XZ

// FUNCTION: SHH 0x104de0c0 ?GetTypeInfo@?$TScriptDefTemplate@UISequencer_x@@@@UAE?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH 0x104de0f0 ?CreateDefaultInstance@?$TScriptDefTemplate@UISequencer_x@@@@MAEPAUIInstance@@XZ

// FUNCTION: SHH 0x104de290 ??_E?$TScriptDefTemplate@UISequencer_x@@@@UAEPAXI@Z
