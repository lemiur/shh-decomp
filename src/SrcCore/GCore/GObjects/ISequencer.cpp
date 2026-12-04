#include <Slayer\standard\TPropertySystem.h>
#include "../../../Slayer/standard/TPropertySystem.h"
#include "ISequencer.h"
#include "InstanceManager.h"
#include "TInstRenderData.h"
#include "GO.h"
#include <StdDynArray.hpp>
// include: c:\slayer\PC
static const char* s_szSequencerModes[2] =
{
	"Normal",
	"Single Random Event"
};

static void DrawSequencerLink(ISequencer_x* pFrom, IObject* pTo, TArray<TInstRenderData *>& dList);







INSTANCE_IMPLEMENT(ISequencer_x, IEntity) // FUNCTION: SHH 0x104dab90 // FUNCTION: SHH 0x104daba0 // FUNCTION: SHH 0x104dabb0 // FUNCTION: SHH 0x104dabc0 // FUNCTION: SHH 0x104dabd0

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
void ISequencer_x::InitInLevel() // STUB: SHH 0x104dad80 // The safe-ID collection and reference sort still differ.
{
	Parent::InitInLevel();

	for (int i = 0; i < dReference.Length(); i++)
	{
		dReference.At(i).pId_safe = dReference.At(i).pId.GetPtr() ? dReference.At(i).pId.GetPtr()->id : 0;
		for (int j = 0; j < dReference.At(i).dObjects.Length(); j++)
		{
			IObject* pObj = dReference.At(i).dObjects.At(j).GetPtr();
			if (pObj)
				dReference.At(i).dObjects_safe.Add(pObj->GetID());
		}
	}



	for (int i = 0; i < dReference.Length() - 1; i++)
	{
		for (int j = i + 1; j < dReference.Length(); j++)
		{
			if (dReference.At(i).time > dReference.At(j).time)
			{
				TSeqReference ref = dReference.At(i);
				dReference.At(i) = dReference.At(j);
				dReference.At(j) = ref;
			}
		}
	}
}

void ISequencer_x::Prop_Serialize() // STUB: SHH 0x104db0d0 // The property-list helper leaves the caller frame 0x40 bytes short.
{
	Parent::Prop_Serialize();
	GetClassScriptDef()->Prop_Show(&m_health, false);
	GetClassScriptDef()->Prop_AddDrp("Mode", (unsigned int&)m_nMode, 0, s_szSequencerModes, 2);
	GetClassScriptDef()->Prop_AddBool("Loop", m_bLoop, 0);
	GetClassScriptDef()->Prop_AddGrpList_("Items", dReference, 32, 0, __FILE__, __LINE__);
}

void ISequencer_x::Tick(const TGTickParams& params) // STUB: SHH 0x104db1c0 // Sequence completion flow and temporary placement still differ.
{
	if (!initiated)
		return;

	int nLength = dReference.Length();
	TSeqReference* pRef = dReference.Data();
	elapsedSinceInit += params.elapsed;
	bool bFinished = false;

	switch (m_nMode)
	{
	case 0:
		m_pPreviousTrigger = pPreservePreviousTrigger;
		while (iScanArray < nLength && elapsedSinceInit >= pRef[iScanArray].time)
		{
			TriggerSet(iScanArray);
			iScanArray++;
		}
		m_pPreviousTrigger = 0;
		if (iScanArray >= nLength)
		{
			if (m_bLoop)
			{
				elapsedSinceInit = 0.0f;
				iScanArray = 0;
			}
			else
			{
				bFinished = true;
			}
		}
		break;

	case 1:
		if (elapsedSinceInit >= dReference.At(iScanArray).time)
		{
			TriggerSet(iScanArray);
			if (m_bLoop)
			{
				iScanArray = TGO::RandInt(dReference.Length());
				elapsedSinceInit = 0.0f;
			}
			else
			{
				bFinished = true;
			}
		}
		break;
	}

	if (bFinished)
	{
		initiated = false;
		Ghost();
	}
}

void ISequencer_x::TriggerSet(int iScan) // STUB: SHH 0x104db410 // The linked-instance lookup expansion is shorter than retail.
{
	TArray<IInstancePtr<IObject> >& dObjects = dReference.At(iScan).dObjects;
	TArray<int>& dObjects_safe = dReference.At(iScan).dObjects_safe;
	for (int i = 0; i < dObjects_safe.Length(); i++)
	{
		IObject* pObj = TGO::GetObject(dObjects_safe.At(i), true);
		if (pObj)
			SendTrigger(pObj, dReference.At(iScan).unTrigger);
	}

	if (dReference.At(iScan).pId.GetPtr() && TGO::GetObject(dReference.At(iScan).pId_safe, false))
		SendTrigger(dReference.At(iScan).pId.GetPtr(), false);
}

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

void ISequencer_x::UnTrigger() // FUNCTION: SHH 0x104db5f0
{
	initiated = false;
	Ghost();
}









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
template TArray<ISequencer_x::TSeqReference>::TArray();
// FUNCTION: SHH 0x104dc090 ??1?$TArray@UTSeqReference@ISequencer_x@@@@UAE@XZ
template TArray<ISequencer_x::TSeqReference>::~TArray();
// FUNCTION: SHH 0x104dc190 ?OnHeapSwitch@?$TArray@UTSeqReference@ISequencer_x@@@@UAEXXZ
template void TArray<ISequencer_x::TSeqReference>::OnHeapSwitch();
// FUNCTION: SHH 0x104dc1d0 ?OnHeapReset@?$TArray@UTSeqReference@ISequencer_x@@@@UAEXXZ
template void TArray<ISequencer_x::TSeqReference>::OnHeapReset();
// FUNCTION: SHH 0x104dc2a0 ??_E?$TArray@UTSeqReference@ISequencer_x@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104dc2e0 ?At@?$TArray@UTSeqReference@ISequencer_x@@@@QAEAAUTSeqReference@ISequencer_x@@H@Z
template ISequencer_x::TSeqReference& TArray<ISequencer_x::TSeqReference>::At(int);
// FUNCTION: SHH 0x104dc3d0 ??$Destroy@PAUTSeqReference@ISequencer_x@@@opt@@YAXPAUTSeqReference@ISequencer_x@@0@Z
template void opt::Destroy<ISequencer_x::TSeqReference*>(ISequencer_x::TSeqReference*, ISequencer_x::TSeqReference*);
// FUNCTION: SHH 0x104dc480 ??$Prop_AddGrpList__@UTSeqReference@ISequencer_x@@UTScriptDef@@@TPropertySystem@@IAEPAUTProperty@@PBDAAU?$TArray@UTSeqReference@ISequencer_x@@@@FG0H@Z
// FUNCTION: SHH 0x104dc970 ??1?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UAE@XZ
template TProperty_GroupList<ISequencer_x::TSeqReference>::~TProperty_GroupList();
// FUNCTION: SHH 0x104dc990 ?GetTypeInfo@?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<ISequencer_x::TSeqReference>::GetTypeInfo() const;
// FUNCTION: SHH 0x104dc9c0 ?IsTypeOf@?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UBE_NUTTypeInfoPrim@@@Z
template bool TProperty_GroupList<ISequencer_x::TSeqReference>::IsTypeOf(TTypeInfoPrim) const;
// FUNCTION: SHH 0x104dca40 ?GetParentTypeInfo@?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UBE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TProperty_GroupList<ISequencer_x::TSeqReference>::GetParentTypeInfo() const;
// FUNCTION: SHH 0x104dca70 ?GetTypeName@?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UAEPBDXZ
template char const* TProperty_GroupList<ISequencer_x::TSeqReference>::GetTypeName();
// FUNCTION: SHH 0x104dca90 ?NewProperty@?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UBEPAUTProperty@@XZ
template TProperty* TProperty_GroupList<ISequencer_x::TSeqReference>::NewProperty() const;
// FUNCTION: SHH 0x104dcb70 ?GetPropertyDataPtrForItem@?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UBEPAXQAXF@Z
template void* TProperty_GroupList<ISequencer_x::TSeqReference>::GetPropertyDataPtrForItem(void* const, short) const;
// FUNCTION: SHH 0x104dcba0 ?GetValue@?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UBEPAUTSeqReference@ISequencer_x@@QAXF@Z
template ISequencer_x::TSeqReference* TProperty_GroupList<ISequencer_x::TSeqReference>::GetValue(void* const, short) const;
// FUNCTION: SHH 0x104dcc40 ?SetValue@?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UAEXPAXABQAUTSeqReference@ISequencer_x@@F@Z
template void TProperty_GroupList<ISequencer_x::TSeqReference>::SetValue(void*, ISequencer_x::TSeqReference* const&, short);
// FUNCTION: SHH 0x104dcd70 ?SerializeList@?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@MAEXAAUTArchive@@PAX1@Z
template void TProperty_GroupList<ISequencer_x::TSeqReference>::SerializeList(TArchive&, void*, void*);
// FUNCTION: SHH 0x104dcee0 ?SerializeItem@?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@MAEXAAUTArchive@@PAX1F@Z
template void TProperty_GroupList<ISequencer_x::TSeqReference>::SerializeItem(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x104dcf40 ?ConstrainItem@?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@MAEXPAXF@Z
template void TProperty_GroupList<ISequencer_x::TSeqReference>::ConstrainItem(void*, short);
// FUNCTION: SHH 0x104dcf80 ?NewProperty@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UTSeqReference@ISequencer_x@@UTProperty_GroupInterface@@PAU23@@@UBEPAUTProperty@@XZ
template TProperty* TPropertyTemplateBase<TProperty_GroupList<ISequencer_x::TSeqReference>, ISequencer_x::TSeqReference, TProperty_GroupInterface, ISequencer_x::TSeqReference*>::NewProperty() const;
// FUNCTION: SHH 0x104dd030 ?AddItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UTSeqReference@ISequencer_x@@UTProperty_GroupInterface@@PAU23@@@UAEHQAX0@Z
template int TPropertyTemplateBase<TProperty_GroupList<ISequencer_x::TSeqReference>, ISequencer_x::TSeqReference, TProperty_GroupInterface, ISequencer_x::TSeqReference*>::AddItem(void* const, void* const);
// FUNCTION: SHH 0x104dd130 ?RemoveItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UTSeqReference@ISequencer_x@@UTProperty_GroupInterface@@PAU23@@@UAEXQAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<ISequencer_x::TSeqReference>, ISequencer_x::TSeqReference, TProperty_GroupInterface, ISequencer_x::TSeqReference*>::RemoveItem(void* const, short);
// FUNCTION: SHH 0x104dd170 ?GetListLength@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UTSeqReference@ISequencer_x@@UTProperty_GroupInterface@@PAU23@@@UBEHQAX@Z
template int TPropertyTemplateBase<TProperty_GroupList<ISequencer_x::TSeqReference>, ISequencer_x::TSeqReference, TProperty_GroupInterface, ISequencer_x::TSeqReference*>::GetListLength(void* const) const;
// FUNCTION: SHH 0x104dd1b0 ?SetToDefault@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UTSeqReference@ISequencer_x@@UTProperty_GroupInterface@@PAU23@@@UAEXPAX0F@Z
template void TPropertyTemplateBase<TProperty_GroupList<ISequencer_x::TSeqReference>, ISequencer_x::TSeqReference, TProperty_GroupInterface, ISequencer_x::TSeqReference*>::SetToDefault(void*, void*, short);
// FUNCTION: SHH 0x104dd210 ?Serialize@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UTSeqReference@ISequencer_x@@UTProperty_GroupInterface@@PAU23@@@UAEXAAUTArchive@@PAX1F@Z
template void TPropertyTemplateBase<TProperty_GroupList<ISequencer_x::TSeqReference>, ISequencer_x::TSeqReference, TProperty_GroupInterface, ISequencer_x::TSeqReference*>::Serialize(TArchive&, void*, void*, short);
// FUNCTION: SHH 0x104dd290 ?Constrain@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UTSeqReference@ISequencer_x@@UTProperty_GroupInterface@@PAU23@@@UAEXPAXF@Z
template void TPropertyTemplateBase<TProperty_GroupList<ISequencer_x::TSeqReference>, ISequencer_x::TSeqReference, TProperty_GroupInterface, ISequencer_x::TSeqReference*>::Constrain(void*, short);
// FUNCTION: SHH 0x104dd340 ?GetList@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UTSeqReference@ISequencer_x@@UTProperty_GroupInterface@@PAU23@@@MBEAAU?$TArray@UTSeqReference@ISequencer_x@@@@QAX@Z
template TArray<ISequencer_x::TSeqReference>& TPropertyTemplateBase<TProperty_GroupList<ISequencer_x::TSeqReference>, ISequencer_x::TSeqReference, TProperty_GroupInterface, ISequencer_x::TSeqReference*>::GetList(void* const) const;
// FUNCTION: SHH 0x104dd3a0 ?GetData@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UTSeqReference@ISequencer_x@@UTProperty_GroupInterface@@PAU23@@@MBEAAUTSeqReference@ISequencer_x@@QAXF@Z
template ISequencer_x::TSeqReference& TPropertyTemplateBase<TProperty_GroupList<ISequencer_x::TSeqReference>, ISequencer_x::TSeqReference, TProperty_GroupInterface, ISequencer_x::TSeqReference*>::GetData(void* const, short) const;
// FUNCTION: SHH 0x104dd460 ?IsEqualItem@?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UTSeqReference@ISequencer_x@@UTProperty_GroupInterface@@PAU23@@@MAE_NPAXPAUTProperty@@00F@Z
template bool TPropertyTemplateBase<TProperty_GroupList<ISequencer_x::TSeqReference>, ISequencer_x::TSeqReference, TProperty_GroupInterface, ISequencer_x::TSeqReference*>::IsEqualItem(void*, TProperty*, void*, void*, short);
// FUNCTION: SHH 0x104dd4e0 ??_G?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UAEPAXI@Z
// FUNCTION: SHH 0x104dd520 ??_G?$TPropertyTemplateBase@U?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@UTSeqReference@ISequencer_x@@UTProperty_GroupInterface@@PAU23@@@UAEPAXI@Z
// FUNCTION: SHH 0x104dd560 ?SetLength@?$TArray@UTSeqReference@ISequencer_x@@@@QAEXHABUTSeqReference@ISequencer_x@@@Z
template void TArray<ISequencer_x::TSeqReference>::SetLength(int, ISequencer_x::TSeqReference const&);
// FUNCTION: SHH 0x104dd6a0 ?Add@?$TArray@UTSeqReference@ISequencer_x@@@@QAEHABUTSeqReference@ISequencer_x@@@Z
template int TArray<ISequencer_x::TSeqReference>::Add(ISequencer_x::TSeqReference const&);
// FUNCTION: SHH 0x104dd8e0 ?Remove@?$TArray@UTSeqReference@ISequencer_x@@@@QAE_NH@Z
template bool TArray<ISequencer_x::TSeqReference>::Remove(int);
// FUNCTION: SHH 0x104dd950 ??$rtti_cast@U?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@@@YAPAU?$TProperty_GroupList@UTSeqReference@ISequencer_x@@@@PAUTRTTI@@@Z
template TProperty_GroupList<ISequencer_x::TSeqReference>* rtti_cast<TProperty_GroupList<ISequencer_x::TSeqReference> >(TRTTI*);
// FUNCTION: SHH 0x104dd9c0 ?Erase@?$TArray@UTSeqReference@ISequencer_x@@@@QAEXPAUTSeqReference@ISequencer_x@@0@Z
template void TArray<ISequencer_x::TSeqReference>::Erase(ISequencer_x::TSeqReference*, ISequencer_x::TSeqReference*);
// FUNCTION: SHH 0x104ddab0 ?Expand@?$TArray@UTSeqReference@ISequencer_x@@@@AAEXH@Z
template void TArray<ISequencer_x::TSeqReference>::Expand(int);
// FUNCTION: SHH 0x104ddb50 ?MoveToNewBuffer@?$TArray@UTSeqReference@ISequencer_x@@@@AAEXXZ
template void TArray<ISequencer_x::TSeqReference>::MoveToNewBuffer();
// FUNCTION: SHH 0x104ddbd0 ?SetAllocLength@?$TArray@UTSeqReference@ISequencer_x@@@@QAEXH@Z
template void TArray<ISequencer_x::TSeqReference>::SetAllocLength(int);
// FUNCTION: SHH 0x104ddd40 ?Allocate@?$TArray@UTSeqReference@ISequencer_x@@@@CAPAUTSeqReference@ISequencer_x@@H@Z
template ISequencer_x::TSeqReference* TArray<ISequencer_x::TSeqReference>::Allocate(int);
// FUNCTION: SHH 0x104ddd90 ??$UninitializedCopy@PAUTSeqReference@ISequencer_x@@PAU12@@opt@@YAXPAUTSeqReference@ISequencer_x@@00@Z
// FUNCTION: SHH 0x104dde50 ??$MoveOpt@PAUTSeqReference@ISequencer_x@@PAU12@@detail@opt@@YAXPAUTSeqReference@ISequencer_x@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x104ddf40 ?CreateInstance@?$TScriptDefTemplate@UISequencer_x@@@@UAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISequencer_x>::CreateInstance();
// FUNCTION: SHH 0x104de0c0 ?GetTypeInfo@?$TScriptDefTemplate@UISequencer_x@@@@UAE?AUTTypeInfoPrim@@XZ
template TTypeInfoPrim TScriptDefTemplate<ISequencer_x>::GetTypeInfo();
// FUNCTION: SHH 0x104de0f0 ?CreateDefaultInstance@?$TScriptDefTemplate@UISequencer_x@@@@MAEPAUIInstance@@XZ
template IInstance* TScriptDefTemplate<ISequencer_x>::CreateDefaultInstance();
// FUNCTION: SHH 0x104de290 ??_E?$TScriptDefTemplate@UISequencer_x@@@@UAEPAXI@Z
