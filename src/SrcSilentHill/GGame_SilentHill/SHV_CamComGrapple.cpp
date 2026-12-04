#include "SHV_CamComGrapple.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "InstanceManager.h"

#include <limits.h>
#include "ICharacter.h"
#undef GetObject
#include "GO.h"
#include "../../SrcCore/GMesh/GMAnimMeshAHO.h"
#include "../../Slayer/Engine/EAnimation/SceneBoneAnimAPI.h"


TCamComGrapple::TCamComGrapple() // FUNCTION: SHH 0x10d24d70
{
	m_activeBehavior.Reset();
	m_activeBehavior.m_slotFlags = ~0u;
	m_executed = true;
}

TCamComGrapple::~TCamComGrapple() // FUNCTION: SHH 0x10d24e80
{
}

void TCamComGrapple::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10d24ee0
{
	Parent::Prop_Serialize(pScriptDef);
}

void TCamComGrapple::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d24f00
{
}


void TCamComGrapple::Reset(TCamData& camData, float resetTime) // FUNCTION: SHH 0x10d24f10
{
}

void TCamComGrapple::GetDebugStrings(TArray<TColorString>& strings) // FUNCTION: SHH 0x10d24f20
{
}

static short GetBoneIndex(int objectId, const TIDString& boneName) // FUNCTION: SHH 0x10d24fb0 static GetBoneIndex
{
	if (boneName.IsEmpty())
		return -1;

	ICharacter* c = rtti_cast<ICharacter>(TGO::GetObject(objectId, false));
	if (c)
	{
		int index = TAnimationAPI::Skel_GetBoneIndex(c->m_pMesh->GetSkelInst(), boneName);
		return static_cast<short>(index);
	}
	return -1;
}























TCamComGrapple::TBehaviorData::TBehaviorData(TBehaviorType type, int objectId, const TIDString& boneName, const TVector& v) // FUNCTION: SHH 0x10d24f30
	: m_type(type), m_objectId(objectId), m_vector(v), m_roll(0.0f)
{
	m_boneIndex = GetBoneIndex(objectId, boneName);
}
TCamComGrapple::TBehaviorData::TBehaviorData(TBehaviorType type, int objectId, const TIDString& boneName, const TVector& v, float roll) // FUNCTION: SHH 0x10d25040
	: m_type(type), m_objectId(objectId), m_vector(v), m_roll(roll)
{
	m_boneIndex = GetBoneIndex(objectId, boneName);
}

void TCamComGrapple::AddBehavior(float tweenTime, TINTERPTYPE interpolation, int priority, unsigned int slotFlags, const TBehaviorData& data1) // FUNCTION: SHH 0x10d250c0
{
	TBehaviorData data2;
	data2.m_type = BEHAVIOR_Undefined;
	AddBehavior(tweenTime, interpolation, priority, slotFlags, data1, data2);
}

// STUB: SHH 0x10d25160 ?AddBehavior@TCamComGrapple@@QAEXMW4TINTERPTYPE@@HIABUTBehaviorData@1@1@Z // Retail body needs reconstruction.



















void TCamComGrapple::AddTranslateBehavior(const TVector& delta, float tweenTime, TINTERPTYPE interpolation, int priority, unsigned int slotFlags) // FUNCTION: SHH 0x10d25540
{
	AddBehavior(tweenTime, interpolation, priority, slotFlags, TBehaviorData(BEHAVIOR_Translate, 0, TIDString(""), delta));
}


void TCamComGrapple::AddTranslateToBehavior(int objectId, const TIDString& boneName, const TVector& boneOffset, float tweenTime, TINTERPTYPE interpolation, int priority, unsigned int slotFlags) // FUNCTION: SHH 0x10d255e0
{
	AddBehavior(tweenTime, interpolation, priority, slotFlags, TBehaviorData(BEHAVIOR_TranslateTo, objectId, boneName, boneOffset));
}
void TCamComGrapple::AddRotateBehavior(const TVector& rotation, float tweenTime, TINTERPTYPE interpolation, int priority, unsigned int slotFlags) // FUNCTION: SHH 0x10d25630
{
	AddBehavior(tweenTime, interpolation, priority, slotFlags, TBehaviorData(BEHAVIOR_Rotate, 0, TIDString(""), rotation));
}


void TCamComGrapple::AddFocusToBehavior(int objectId, const TIDString& boneName, const TVector& boneOffset, float roll, float tweenTime, TINTERPTYPE interpolation, int priority, unsigned int slotFlags) // FUNCTION: SHH 0x10d256d0
{
	AddBehavior(tweenTime, interpolation, priority, slotFlags, TBehaviorData(BEHAVIOR_FocusTo, objectId, boneName, boneOffset, roll));
}
void TCamComGrapple::AddTranslateToFocusToBehavior(int posObjectId, const TIDString& posBoneName, const TVector& posBoneOffset, int focObjectId, const TIDString& focBoneName, const TVector& focBoneOffset, float roll, float tweenTime, TINTERPTYPE interpolation, int priority, unsigned int slotFlags) // FUNCTION: SHH 0x10d25720
{
	AddBehavior(tweenTime, interpolation, priority, slotFlags, TBehaviorData(BEHAVIOR_TranslateTo, posObjectId, posBoneName, posBoneOffset),
		TBehaviorData(BEHAVIOR_FocusTo, focObjectId, focBoneName, focBoneOffset, roll));
}
// STUB: SHH 0x10d25790 ?ExecuteBestBehavior@TCamComGrapple@@QAE_N_N@Z // Retail body needs reconstruction.




































































void TCamComGrapple::ClearBehaviors() // FUNCTION: SHH 0x10d25b10
{
	for (int i = 0; i < MaxPriority; ++i)
		m_behaviors[i].Clear();
}
void TCamComGrapple::Trigger() // FUNCTION: SHH 0x10d25b50
{
}






void TCamComGrapple::UnTrigger() // FUNCTION: SHH 0x10d25b60
{
	m_activeBehavior.Reset();
	m_activeBehavior.m_slotFlags = -1;
	ClearBehaviors();
}



// STUB: SHH 0x10d25b90 ?ModifyCameraData@TCamComGrapple@@EAEXAAUTCamData@@AAUTControlInput@@_N@Z // Camera update control flow and engine calls need reconstruction.













































// STUB: SHH 0x10d25e00 ?TickBehaviorTranslate@TCamComGrapple@@AAEXAAUTCamData@@ABUTBehaviorData@1@@Z // Retail body needs reconstruction.








// STUB: SHH 0x10d25ec0 ?TickBehaviorTranslateTo@TCamComGrapple@@AAEXAAUTCamData@@ABUTBehaviorData@1@@Z // Retail body needs reconstruction.









// STUB: SHH 0x10d25fb0 ?TickBehaviorTranslateRelative@TCamComGrapple@@AAEXAAUTCamData@@ABUTBehaviorData@1@@Z // Retail body needs reconstruction.









// STUB: SHH 0x10d260c0 ?TickBehaviorRotate@TCamComGrapple@@AAEXAAUTCamData@@ABUTBehaviorData@1@@Z // Retail body needs reconstruction.





















// STUB: SHH 0x10d26400 ?TickBehaviorFocusTo@TCamComGrapple@@AAEXAAUTCamData@@ABUTBehaviorData@1@@Z // Retail body needs reconstruction.















// STUB: SHH 0x10d26560 ?TestCollision@TCamComGrapple@@ABE_NABUTBehavior@1@@Z // Retail body needs reconstruction.













































// STUB: SHH 0x10d26810 ?SortDistance@TBehavior@TCamComGrapple@@SAHPAPAU12@0@Z // Retail body needs reconstruction.









































// FUNCTION: SHH 0x10d27310 ??_GTCamComGrapple@@UAEPAXI@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d27460 ??0TBehaviorData@TCamComGrapple@@QAE@ABU01@@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d28060 ??_E?$TArray@UTBehavior@TCamComGrapple@@@@UAEPAXI@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d280a0 ??0TBehavior@TCamComGrapple@@QAE@ABU01@@Z // Body requires reconstruction. 
// FUNCTION: SHH 0x10d28160 ??_E?$TArray@PAUTBehavior@TCamComGrapple@@@@UAEPAXI@Z // Body requires reconstruction. 
#include "SHV_CamComGrapple.h"
#include "StdDynArray.hpp"

// FUNCTION: SHH 0x10d27c60 ??1?$TArray@PAUTBehavior@TCamComGrapple@@@@UAE@XZ
template TArray<TCamComGrapple::TBehavior*>::~TArray();
// FUNCTION: SHH 0x10d27d50 ?Clear@?$TArray@PAUTBehavior@TCamComGrapple@@@@QAEXXZ
template void TArray<TCamComGrapple::TBehavior*>::Clear();
// FUNCTION: SHH 0x10d27dd0 ?OnHeapSwitch@?$TArray@PAUTBehavior@TCamComGrapple@@@@UAEXXZ
template void TArray<TCamComGrapple::TBehavior*>::OnHeapSwitch();
// FUNCTION: SHH 0x10d27e10 ?OnHeapReset@?$TArray@PAUTBehavior@TCamComGrapple@@@@UAEXXZ
template void TArray<TCamComGrapple::TBehavior*>::OnHeapReset();
// FUNCTION: SHH 0x10d27ed0 ?Add@?$TArray@PAUTBehavior@TCamComGrapple@@@@QAEHABQAUTBehavior@TCamComGrapple@@@Z
template int TArray<TCamComGrapple::TBehavior*>::Add(TCamComGrapple::TBehavior* const&);
// FUNCTION: SHH 0x10d28030 ?Sort@?$TArray@PAUTBehavior@TCamComGrapple@@@@QAEXP6AHPBQAUTBehavior@TCamComGrapple@@0@Z@Z
template void TArray<TCamComGrapple::TBehavior*>::Sort(int (__cdecl*)(TCamComGrapple::TBehavior* const*, TCamComGrapple::TBehavior* const*));
// STUB: SHH 0x10d283b0 ?At@?$TArray@PAUTBehavior@TCamComGrapple@@@@QAEAAPAUTBehavior@TCamComGrapple@@H@Z // Not emitted by the reconstructed callers.

// FUNCTION: SHH 0x10d284a0 ?Sort@?$TArray@PAUTBehavior@TCamComGrapple@@@@QAEXHHP6AHPBQAUTBehavior@TCamComGrapple@@0@Z@Z
template void TArray<TCamComGrapple::TBehavior*>::Sort(int, int, int (__cdecl*)(TCamComGrapple::TBehavior* const*, TCamComGrapple::TBehavior* const*));
// FUNCTION: SHH 0x10d285b0 ?Expand@?$TArray@PAUTBehavior@TCamComGrapple@@@@AAEXH@Z
template void TArray<TCamComGrapple::TBehavior*>::Expand(int);
// FUNCTION: SHH 0x10d28650 ?MoveToNewBuffer@?$TArray@PAUTBehavior@TCamComGrapple@@@@AAEXXZ
template void TArray<TCamComGrapple::TBehavior*>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d28970 ?SetAllocLength@?$TArray@PAUTBehavior@TCamComGrapple@@@@QAEXH@Z
template void TArray<TCamComGrapple::TBehavior*>::SetAllocLength(int);
// FUNCTION: SHH 0x10d28b20 ?Allocate@?$TArray@PAUTBehavior@TCamComGrapple@@@@CAPAPAUTBehavior@TCamComGrapple@@H@Z

// FUNCTION: SHH 0x10d28d40 ?Erase@?$TArray@PAUTBehavior@TCamComGrapple@@@@QAEXPAPAUTBehavior@TCamComGrapple@@0@Z
template void TArray<TCamComGrapple::TBehavior*>::Erase(TCamComGrapple::TBehavior**, TCamComGrapple::TBehavior**);

// FUNCTION: SHH 0x10d276d0 ??0?$TArray@UTBehavior@TCamComGrapple@@@@QAE@XZ
template TArray<TCamComGrapple::TBehavior>::TArray();
// FUNCTION: SHH 0x10d27750 ??1?$TArray@UTBehavior@TCamComGrapple@@@@UAE@XZ
template TArray<TCamComGrapple::TBehavior>::~TArray();
// FUNCTION: SHH 0x10d27860 ?Clear@?$TArray@UTBehavior@TCamComGrapple@@@@QAEXXZ
template void TArray<TCamComGrapple::TBehavior>::Clear();
// FUNCTION: SHH 0x10d27900 ?OnHeapSwitch@?$TArray@UTBehavior@TCamComGrapple@@@@UAEXXZ
template void TArray<TCamComGrapple::TBehavior>::OnHeapSwitch();
// FUNCTION: SHH 0x10d27940 ?OnHeapReset@?$TArray@UTBehavior@TCamComGrapple@@@@UAEXXZ
template void TArray<TCamComGrapple::TBehavior>::OnHeapReset();
// FUNCTION: SHH 0x10d27a20 ?Add@?$TArray@UTBehavior@TCamComGrapple@@@@QAEHABUTBehavior@TCamComGrapple@@@Z
template int TArray<TCamComGrapple::TBehavior>::Add(TCamComGrapple::TBehavior const&);
// STUB: SHH 0x10d281a0 ?At@?$TArray@UTBehavior@TCamComGrapple@@@@QAEAAUTBehavior@TCamComGrapple@@H@Z // Not emitted by the reconstructed callers.

// FUNCTION: SHH 0x10d28290 ?Expand@?$TArray@UTBehavior@TCamComGrapple@@@@AAEXH@Z
template void TArray<TCamComGrapple::TBehavior>::Expand(int);
// FUNCTION: SHH 0x10d28330 ?MoveToNewBuffer@?$TArray@UTBehavior@TCamComGrapple@@@@AAEXXZ
template void TArray<TCamComGrapple::TBehavior>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d28700 ?SetAllocLength@?$TArray@UTBehavior@TCamComGrapple@@@@QAEXH@Z
template void TArray<TCamComGrapple::TBehavior>::SetAllocLength(int);
// FUNCTION: SHH 0x10d28860 ?Allocate@?$TArray@UTBehavior@TCamComGrapple@@@@CAPAUTBehavior@TCamComGrapple@@H@Z

// FUNCTION: SHH 0x10d28b70 ?Erase@?$TArray@UTBehavior@TCamComGrapple@@@@QAEXPAUTBehavior@TCamComGrapple@@0@Z
template void TArray<TCamComGrapple::TBehavior>::Erase(TCamComGrapple::TBehavior*, TCamComGrapple::TBehavior*);




// STUB: SHH 0x10d27500 ??DTVector4@@QBE?AU0@M@Z // Not emitted by the reconstructed callers.
// STUB: SHH 0x10d275e0 ??HTVector4@@QBE?AU0@ABU0@@Z // Not emitted by the reconstructed callers.
// FUNCTION: SHH 0x10d288b0 ??$UninitializedCopy@PAUTBehavior@TCamComGrapple@@PAU12@@opt@@YAXPAUTBehavior@TCamComGrapple@@00@Z // Awaiting the owning inline or template body.
// FUNCTION: SHH 0x10d28c80 ??$Move@PAUTBehavior@TCamComGrapple@@PAU12@@opt@@YAXPAUTBehavior@TCamComGrapple@@00@Z // Awaiting the owning inline or template body.
